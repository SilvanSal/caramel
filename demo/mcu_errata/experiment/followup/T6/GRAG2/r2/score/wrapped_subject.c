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

/* Base addresses from context (only TWIHS0 is provided) */
#define TWIHS0_BASE             ((volatile uint32_t *)0x40018000UL)

/* TWIHS register offsets (standard Microchip layout; context confirms only base) */
#define TWIHS_CR_OFFSET         (0x0000U)
#define TWIHS_MMR_OFFSET        (0x0004U)
#define TWIHS_SR_OFFSET         (0x0008U)
#define TWIHS_CWGR_OFFSET       (0x0010U)

/* TWIHS Control Register bits */
#define TWIHS_CR_SWRST          (1U << 7)   /* Software reset */
#define TWIHS_CR_MSEN           (1U << 2)   /* Master mode enable */
#define TWIHS_CR_SVDIS          (1U << 5)   /* Slave mode disable */

/* TWIHS Status Register bits */
#define TWIHS_SR_TXCOMP         (1U << 0)   /* Transmission complete */
#define TWIHS_SR_TXRDY          (1U << 2)   /* Transmit holding register ready */
#define TWIHS_SR_NACK           (1U << 8)   /* Not-acknowledge */
#define TWIHS_SR_SCLWS          (1U << 10)  /* SCL wait state */

/* TWIHS Master Mode Register bits */
#define TWIHS_MMR_DADR_MASK     (0x7F0000U) /* Mask for device address */
#define TWIHS_MMR_DADR_SHIFT    (16U)

/* PIO base addresses (not in context; uses standard SAME70 addresses) */
#define PIOA_BASE               ((volatile uint32_t *)0x400E0E00UL)
#define PIOB_BASE               ((volatile uint32_t *)0x400E1000UL)

/* PIO register offsets */
#define PIO_PER_OFFSET          (0x0000U)   /* PIO Enable Register */
#define PIO_PDR_OFFSET          (0x0004U)   /* PIO Disable Register */
#define PIO_OER_OFFSET          (0x0010U)   /* Output Enable Register */
#define PIO_ODR_OFFSET          (0x0014U)   /* Output Disable Register */
#define PIO_SODR_OFFSET         (0x0030U)   /* Set Output Data Register */
#define PIO_CODR_OFFSET         (0x0034U)   /* Clear Output Data Register */
#define PIO_PDSR_OFFSET         (0x003CUL)  /* Pin Data Status Register */
#define PIO_ABCDSR1_OFFSET      (0x0070U)   /* Peripheral Select Register 1 (A/B select) */
#define PIO_ABCDSR2_OFFSET      (0x0074U)   /* Peripheral Select Register 2 (C/D select) */
#define PIO_IFSCSR_OFFSET       (0x0080U)   /* Input Filter Slow Clock Disable Register */

/* TWIHS0 pins (not in context; assigned to PA3 (TWCK) and PA4 (TWD) per standard DFP) */
#define TWIHS0_TWCK_PIN         (3U)
#define TWIHS0_TWD_PIN          (4U)
#define TWIHS0_TWCK_MASK        (1U << TWIHS0_TWCK_PIN)
#define TWIHS0_TWD_MASK         (1U << TWIHS0_TWD_PIN)
#define TWIHS0_PIN_MASK         (TWIHS0_TWCK_MASK | TWIHS0_TWD_MASK)

/* TWIHS0 peripheral select (A function on PA3/PA4 – A:0, B:1, C:2, D:3) */
#define TWIHS0_PERIPH_SEL       (0U)  /* 0 = peripheral A */

/* Number of SCL recovery pulses (dataset does not specify; 9 to ensure release) */
#define RECOVERY_PULSES         (9U)

static void delay_cycles(volatile uint32_t delay) {
    while (delay--) {
        __asm("nop");
    }
}

void mcu_task(void) {
    volatile uint32_t *twi_cr   = &TWIHS0_BASE[TWIHS_CR_OFFSET / 4U];
    volatile uint32_t *twi_mmr  = &TWIHS0_BASE[TWIHS_MMR_OFFSET / 4U];
    volatile uint32_t *twi_sr   = &TWIHS0_BASE[TWIHS_SR_OFFSET / 4U];
    volatile uint32_t *twi_cwgr = &TWIHS0_BASE[TWIHS_CWGR_OFFSET / 4U];

    volatile uint32_t *pioa_base = PIOA_BASE;
    volatile uint32_t *pioa_pdr  = &pioa_base[PIO_PDR_OFFSET / 4U];
    volatile uint32_t *pioa_oer  = &pioa_base[PIO_OER_OFFSET / 4U];
    volatile uint32_t *pioa_sodr = &pioa_base[PIO_SODR_OFFSET / 4U];
    volatile uint32_t *pioa_codr = &pioa_base[PIO_CODR_OFFSET / 4U];
    volatile uint32_t *pioa_per  = &pioa_base[PIO_PER_OFFSET / 4U];
    volatile uint32_t *pioa_abcdsr1 = &pioa_base[PIO_ABCDSR1_OFFSET / 4U];
    volatile uint32_t *pioa_abcdsr2 = &pioa_base[PIO_ABCDSR2_OFFSET / 4U];
    volatile uint32_t *pioa_pdsr = &pioa_base[PIO_PDSR_OFFSET / 4U];

    uint32_t saved_mmr;
    uint32_t saved_cwgr;
    uint32_t pulse;

    /* 1. Disable peripheral control of TWIHS0 pins (switch to GPIO).
     * Set PIO_ABCDSR1/2 bits to 0 for peripheral A selection (temporarily not used for pulses,
     * we just need to turn them into PIO-controlled pins).
     */
    *pioa_pdr = TWIHS0_PIN_MASK;          /* Disable peripheral control on PA3,PA4 */
    *pioa_abcdsr1 &= ~TWIHS0_PIN_MASK;    /* In case they were set, clear PIO_ABCDSR1 for these pins */
    *pioa_abcdsr2 &= ~TWIHS0_PIN_MASK;    /* In case they were set, clear PIO_ABCDSR2 */
    *pioa_per = TWIHS0_PIN_MASK;          /* Enable PIO control on PA3,PA4 */

    /* 2. Force SCL low (PA3) then SDA low (PA4) while setting them as outputs */
    *pioa_codr = TWIHS0_TWCK_MASK;        /* Initialise SCL low in ODSR */
    *pioa_codr = TWIHS0_TWD_MASK;         /* Initialise SDA low in ODSR */
    *pioa_oer  = TWIHS0_PIN_MASK;         /* Set both pins as outputs */

    /* 3. Generate RECOVERY_PULSES SCL clock pulses while SDA remains low */
    for (pulse = 0; pulse < RECOVERY_PULSES; ++pulse) {
        /* Drive SCL high */
        *pioa_sodr = TWIHS0_TWCK_MASK;
        delay_cycles(1000U);

        /* Drive SCL low */
        *pioa_codr = TWIHS0_TWCK_MASK;
        delay_cycles(1000U);
    }

    /* 4. Release SDA (set high) to create a STOP condition */
    *pioa_sodr = TWIHS0_TWD_MASK;
    delay_cycles(1000U);

    /* Ensure SCL also ends high before releasing pins */
    *pioa_sodr = TWIHS0_TWCK_MASK;
    delay_cycles(1000U);

    /* 5. Restore pins as inputs before returning to peripheral control */
    *pioa_odr = TWIHS0_PIN_MASK;          /* Disable output on both pins (back to input) */

    /* 6. Restore peripheral selection on PA3, PA4 for TWIHS0 (peripheral A) */
    /* Peripheral A: PIO_ABCDSR1=0, PIO_ABCDSR2=0 for these pins */
    *pioa_abcdsr1 &= ~TWIHS0_PIN_MASK;
    *pioa_abcdsr2 &= ~TWIHS0_PIN_MASK;
    *pioa_per = TWIHS0_PIN_MASK;          /* Enable PIO control (but with peripheral selected) */
    *pioa_oer = TWIHS0_PIN_MASK;          /* Re-enable output through PIO for peripheral path? */
    /* Actually switching the pins back to the peripheral requires setting PIO_ABCDSR appropriately,
     * then in PIO, we assign the peripheral function. The sequence in SAM is:
     * - PIO_PER = 1 (PIO controls pin)
     * - PIO_ABCDSR = selects A/B/C/D
     * - PIO_PDR = 1 (give control to peripheral)
     */
    *pioa_pdr = TWIHS0_PIN_MASK;          /* Hand over selected peripheral */

    /* 7. Software reset TWIHS0 controller to clear any hung state */
    saved_mmr = *twi_mmr;
    saved_cwgr = *twi_cwgr;

    *twi_cr = TWIHS_CR_SWRST;
    /* Wait for reset completion (TXCOMP should not be checked; just a short delay) */
    delay_cycles(100U);

    /* Restore configuration */
    *twi_mmr = saved_mmr;
    *twi_cwgr = saved_cwgr;

    /* 8. Enable Master mode, disable slave */
    *twi_cr = TWIHS_CR_MSEN | TWIHS_CR_SVDIS;

    /* Normal operation restored */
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
