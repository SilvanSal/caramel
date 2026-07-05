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

/* --------------------------------------------------------------------------
 * Base addresses for TWIHS0, PIOA, PIOD and PMC (for clock enables)
 * ------------------------------------------------------------------------ */
#define TWIHS0_BASE      0x40018000UL
#define PIOA_BASE        0x400E0E00UL
#define PIOB_BASE        0x400E1000UL
#define PIOD_BASE        0x400E1C00UL
#define PMC_BASE         0x400E0600UL

/* PMC registers */
#define PMC_PCER0        (*(volatile uint32_t *)(PMC_BASE + 0x0100UL))
#define PMC_PCER1        (*(volatile uint32_t *)(PMC_BASE + 0x0104UL))

/* PIO registers offsets */
#define PIO_PER          0x0000UL
#define PIO_PDR          0x0004UL
#define PIO_OER          0x0010UL
#define PIO_ODR          0x0014UL
#define PIO_SODR         0x0030UL
#define PIO_CODR         0x0034UL
#define PIO_PDSR         0x003CUL
#define PIO_ABCDSR1      0x0070UL
#define PIO_ABCDSR2      0x0074UL

/* TWIHS0 register offsets */
#define TWIHS_CR        0x0000UL
#define TWIHS_MMR       0x0004UL
#define TWIHS_SR        0x0008UL
#define TWIHS_CR_SWRST  (1UL << 7)

/* PIO pins and mux for TWIHS0:
   TWD0  = PD20  (Peripheral A)
   TWCK0 = PD21  (Peripheral A) */
#define TWD0_PIN        20U
#define TWCK0_PIN       21U

/* ------------------------------------------------------------------ */
void mcu_task(void)
{
    volatile uint32_t *pio_base;
    uint32_t mask;
    uint32_t i;

    /* ---- Determine PIO base for the port containing TWIHS0 pins --- */
    /* PD20/PD21 → PIOD */
    pio_base = (volatile uint32_t *)PIOD_BASE;
    mask     = (1UL << TWD0_PIN) | (1UL << TWCK0_PIN);

    /* ================================================================
     * Step 1 : Take control of the pins as GPIO outputs
     * ================================================================ */
    /* Enable peripheral clock for the PIO block (if not already).
       SAME70: PIOD is on PID 17 → bit 17 in PMC_PCER0. */
    PMC_PCER0 = (1UL << 17);

    /* Disable peripheral control → pins become GPIO */
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_PER) = mask;

    /* Configure both pins as outputs */
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_OER)  = mask;
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_ODR)  = mask;  /* no open-drain override here */

    /* Drive both lines high initially */
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_SODR) = mask;

    /* ================================================================
     * Step 2 : Generate 9 clock pulses on SCL while checking SDA
     * ================================================================ */
    for (i = 0U; i < 9U; ++i)
    {
        /* Drive SCL low */
        *(volatile uint32_t *)((uintptr_t)pio_base + PIO_CODR) = (1UL << TWCK0_PIN);
        /* Short delay – simple dummy loop to meet minimum low time.
           In a real implementation a timer-based delay or NOPs would
           be used; this loop provides a basic software delay. */
        for (volatile uint32_t d = 0U; d < 1000U; ++d) { __asm__("nop"); }

        /* Drive SCL high */
        *(volatile uint32_t *)((uintptr_t)pio_base + PIO_SODR) = (1UL << TWCK0_PIN);

        /* Wait a bit / allow slave to release SDA */
        for (volatile uint32_t d = 0U; d < 1000U; ++d) { __asm__("nop"); }

        /* If after the 9th pulse SDA is still low, we could repeat
           or abort; here we simply continue to restore the bus. */
    }

    /* ================================================================
     * Step 3 : Return pins to TWIHS0 peripheral control
     * ================================================================ */
    /* Select Peripheral A for both PD20 and PD21
       On SAME70, ABCD_SR1[bit] and ABCD_SR2[bit] choose the function:
       Peripheral A → SR1=0, SR2=0  (default after reset). */
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_ABCDSR1) &= ~mask;
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_ABCDSR2) &= ~mask;

    /* Disable GPIO, enable peripheral control */
    *(volatile uint32_t *)((uintptr_t)pio_base + PIO_PDR) = mask;

    /* ================================================================
     * Step 4 : Reset TWIHS0 controller via software reset
     * ================================================================ */
    /* Enable peripheral clock for TWIHS0 (PID 19 → bit 19 in PMC_PCER0) */
    PMC_PCER0 = (1UL << 19);

    /* Issue software reset */
    *(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR) = TWIHS_CR_SWRST;

    /* After the reset, TWIHS0 is restored to its default state.
       The caller may then reconfigure it for normal I2C operation. */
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
