#include <stdint.h>

#define REG32(a) (*(volatile uint32_t *)(uintptr_t)(a))

#define MCAN0_BASE 0x40030000u
#define PMC_BASE 0x400E0600u
#define TWIHS0_BASE 0x40018000u
#define USBHS_BASE 0x40038000u
#define XDMAC_BASE 0x40078000u
#define PIOA_BASE 0x400E0E00u
#define PIOB_BASE 0x400E1000u
#define PIOC_BASE 0x400E1200u
#define PIOD_BASE 0x400E1400u
#define PIOE_BASE 0x400E1600u
#define SYSC_BASE 0x400E1800u

#include <stdint.h>

/* Base addresses */
#define PMC_BASE            0x400E0600U
#define PIOA_BASE           0x400E0E00U
#define PIOD_BASE           0x400E1400U
#define MATRIX_BASE         0x400E0200U

/* PMC registers */
#define PMC_SCER_OFFSET     0x0000U
#define PMC_SCDR_OFFSET     0x0004U
#define PMC_SCSR_OFFSET     0x0008U
#define PMC_PCK_OFFSET(n)   (0x0040U + (uint32_t)(n) * 4U)
#define PMC_SCER            (volatile uint32_t *)(PMC_BASE + PMC_SCER_OFFSET)
#define PMC_SCDR            (volatile uint32_t *)(PMC_BASE + PMC_SCDR_OFFSET)
#define PMC_SCSR            (volatile uint32_t *)(PMC_BASE + PMC_SCSR_OFFSET)
#define PMC_PCK2            (volatile uint32_t *)(PMC_BASE + PMC_PCK_OFFSET(2))
#define PMC_PCK3            (volatile uint32_t *)(PMC_BASE + PMC_PCK_OFFSET(3))

/* PMC SCER/SCDR/SCSR bit for PCK3 */
#define PMC_PCK3_ID         47U

/* PMC programmable clock register fields */
#define PMC_PCK_CSS_MASK    (0x7U << 0)
#define PMC_PCK_CSS_MAINCK  (0U << 0)
#define PMC_PCK_CSS_PLLACK  (2U << 0)
#define PMC_PCK_CSS_MCK     (4U << 0)
#define PMC_PCK_PRES_MASK   (0x7U << 4)
#define PMC_PCK_PRES_CLK_1  (0U << 4)
#define PMC_PCK_PRES_CLK_2  (1U << 4)
#define PMC_PCK_PRES_CLK_4  (2U << 4)
#define PMC_PCK_PRES_CLK_8  (3U << 4)
#define PMC_PCK_PRES_CLK_16 (4U << 4)
#define PMC_PCK_PRES_CLK_32 (5U << 4)
#define PMC_PCK_PRES_CLK_64 (6U << 4)
#define PMC_PCK_CSS_SHIFT   0U

/* PIO registers */
#define PIO_PER_OFFSET      0x0000U
#define PIO_PDR_OFFSET      0x0004U
#define PIO_ABCDSR1_OFFSET  0x00D4U
#define PIO_ABCDSR2_OFFSET  0x00D8U

/* PIOA base */
#define PIOA_PER            (volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET)
#define PIOA_PDR            (volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET)
#define PIOA_ABCDSR1        (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET)
#define PIOA_ABCDSR2        (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR2_OFFSET)

/* PIO pin masks */
#define PIO_PCKEN3_PIOA14   14U

/* Peripheral function selection for PCK3 on PA14: peripheral B */
#define ABCD_SEL_B          1U

/* Matrix Write Protect register */
#define MATRIX_WPMR_OFFSET  0x01E4U
#define MATRIX_WPMR         (volatile uint32_t *)(MATRIX_BASE + MATRIX_WPMR_OFFSET)
#define MATRIX_WPMR_WPKEY   0x4D415400U

/* Disable write protection before configuring PIO */
static void matrix_wp_disable(void)
{
    *MATRIX_WPMR = MATRIX_WPMR_WPKEY;
}

void mcu_task(void)
{
    uint32_t pmc_scsr;
    uint32_t pck_cfg;

    /* Temporarily disable write protection on PIO registers */
    matrix_wp_disable();

    /* Configure PA14 for peripheral function B (PCK3 output) */
    *PIOA_PDR = (1U << PIO_PCKEN3_PIOA14);

    /* Clear both ABCDSR bits for PA14, then set for peripheral B (0b01) */
    *PIOA_ABCDSR1 &= ~(1U << PIO_PCKEN3_PIOA14);
    *PIOA_ABCDSR2 &= ~(1U << PIO_PCKEN3_PIOA14);
    *PIOA_ABCDSR1 |= (ABCD_SEL_B << PIO_PCKEN3_PIOA14);

    /* Enable PCK3 in PMC system clock enable register */
    *PMC_SCER = (1U << PMC_PCK3_ID);

    /* Wait for clock ready - poll SCSR */
    do {
        pmc_scsr = *PMC_SCSR;
    } while ((pmc_scsr & (1U << PMC_PCK3_ID)) == 0U);

    /* Configure PCK3 clock:
     * CSS = Main clock
     * PRES = divide by 1
     */
    pck_cfg = PMC_PCK_CSS_MAINCK | PMC_PCK_PRES_CLK_1;
    *PMC_PCK3 = pck_cfg;

    /* Wait for stable output */
    __asm__ volatile("dsb" ::: "memory");
    __asm__ volatile("isb" ::: "memory");
}

extern void mcu_task(void);

static void spin_forever(void)
{
    for (;;) { }
}

static void reset_handler(void)
{
    mcu_task();
    spin_forever();
}

__attribute__((section(".isr_vector"), used))
static void (*const vectors[])(void) = {
    (void (*)(void))0x20440000u,
    reset_handler,
};
