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

/* ========================================================================
 * Assumptions flagged per CARAMEL coverage note:
 *   - TWCK  = PA4 (PIOA bit 4)  -- Assumption
 *   - TWD   = PA3 (PIOA bit 3)  -- Assumption
 *   - PIOA base = 0x400E0E00    -- Assumption
 *   - PMC base  = 0x400E0600    -- Assumption (to enable PIOA clock)
 * These values are typical for SAM E70 Xplained / SAME70Q21 but are
 * not supplied in the bound claims.  Adjust for your board if needed.
 * ======================================================================== */

/* ---- MMIO base addresses (from product map p.51 / assumptions) ---- */
#define TWIHS0_BASE     0x40018000u   /* p.51 */
#define PIOA_BASE       0x400E0E00u   /* Assumption */
#define PMC_BASE        0x400E0600u   /* Assumption */

/* ---- PMC register offset (assumed common layout) ---- */
#define PMC_PCER0       (PMC_BASE + 0x10u)     /* Peripheral Clock Enable 0 */
/* PIOA peripheral ID = 10 (ID_PIOA on SAM E70) -- Assumption */
#define PMC_PIOA_BIT    10u                    /* Assumption */

/* ---- PIO register offsets (from claims p.338-p.339) ---- */
#define PIO_PER         0x00u   /* PIO Enable */
#define PIO_PDR         0x04u   /* PIO Disable */
#define PIO_OER         0x10u   /* Output Enable */
#define PIO_ODR         0x14u   /* Output Disable */
#define PIO_SODR        0x30u   /* Set Output Data */
#define PIO_CODR        0x34u   /* Clear Output Data */
#define PIO_ABCDSR0     0x70u   /* Peripheral Select 0 */
#define PIO_ABCDSR1     0x74u   /* Peripheral Select 1 */
#define PIO_PDSR        0x3Cu   /* Pin Data Status (for input read) */

/* ---- TWIHS register offsets (from claims p.1094-p.1096) ---- */
#define TWIHS_CR        0x00u   /* Control Register (write-only) */
#define TWIHS_SR        0x08u   /* Status Register */
/* CR bits */
#define TWIHS_CR_MSEN   (1u << 2)
#define TWIHS_CR_MSDIS  (1u << 3)
#define TWIHS_CR_SWRST  (1u << 7)
#define TWIHS_CR_CLEAR  (1u << 15)      /* Do not use during bus busy (bound claim p.30) */

/* ---- Pin definitions (Assumptions) ---- */
#define TWIHS0_TWCK_PIN     4u   /* PA4 -- Assumption */
#define TWIHS0_TWD_PIN      3u   /* PA3 -- Assumption */

/* ---- Peripheral select macros (ABC select for peripheral A/B/C/D) ----
 * In PIO_ABCDSR0/1, each pin uses 2 bits (0=A, 1=B, 2=C, 3=D).
 * For PA4 and PA3:
 *   - TWIHS0 is typically on Peripheral A (0x0). Assumption.
 * We must clear both selects and leave 0 for A. */
#define TWIHS0_PERIPH_SEL   0u   /* 0 = Peripheral A -- Assumption */

/* Helper to access a 32-bit register */
#define MMIO32(addr)        (*(volatile uint32_t *)(addr))

/* ---- Forward prototypes for local helpers ---- */
static void twi_disable(uint32_t base);
static void pio_configure_scl_as_gpio(void);
static void pio_generate_nine_clock_pulses(void);
static void pio_restore_scl_peripheral(void);
static void twi_reset_and_enable(uint32_t base);

/* ================================================================= */
void mcu_task(void)
{
    /* 1. Disable TWIHS0 master mode and issue SW reset (p.1094-p.1096).
     *    After SWRST, wait for reset completion if needed; we simply
     *    proceed.  Claim p.30: Do not use CLEAR while busy. */
    twi_disable(TWIHS0_BASE);

    /* 2. Reconfigure TWCK (SCL) as GPIO output (claims p.338-p.339). */
    pio_configure_scl_as_gpio();

    /* 3. Generate nine clock pulses on SCL to free the slave that may
     *    be holding SDA low (bound claim p.30). */
    pio_generate_nine_clock_pulses();

    /* 4. Restore TWCK to peripheral control so TWIHS0 owns it again. */
    pio_restore_scl_peripheral();

    /* 5. Reset TWIHS0 once more and re-enable master mode. */
    twi_reset_and_enable(TWIHS0_BASE);
}

/* ----------------------------------------------------------------- */
static void twi_disable(uint32_t base)
{
    /* Disable master mode, issue SW reset (p.1094-p.1096).
     * Avoid CLEAR because bus may be busy (bound claim p.30). */
    MMIO32(base + TWIHS_CR) = TWIHS_CR_MSDIS;
    MMIO32(base + TWIHS_CR) = TWIHS_CR_SWRST;
}

/* ----------------------------------------------------------------- */
static void pio_configure_scl_as_gpio(void)
{
    /* Enable PIOA clock (PMC).  Assumption: ID_PIOA = 10. */
    MMIO32(PMC_PCER0) = (1u << PMC_PIOA_BIT);

    /* Control SCL pin (PA4) by the PIO controller: disable peripheral,
     * enable PIO (PIO_PER). (p.338-p.339) */
    MMIO32(PIOA_BASE + PIO_PER) = (1u << TWIHS0_TWCK_PIN);

    /* Make SCL an output (p.338-p.339) */
    MMIO32(PIOA_BASE + PIO_OER) = (1u << TWIHS0_TWCK_PIN);

    /* Ensure peripheral select is cleared (set to 0 = Peripheral A) -
     * this step is not strictly necessary after PER but makes intent clear. */
    MMIO32(PIOA_BASE + PIO_ABCDSR0) &= ~(0x3u << (2u * TWIHS0_TWCK_PIN));
    MMIO32(PIOA_BASE + PIO_ABCDSR1) &= ~(0x3u << (2u * TWIHS0_TWCK_PIN));
}

/* ----------------------------------------------------------------- */
static void pio_generate_nine_clock_pulses(void)
{
    /* Generate 9 clock pulses on SCL by toggling the output data
     * (PIO_SODR / PIO_CODR) (p.338-p.339).  Simple software delay
     * without volatile is sufficient for recovery; real implementations
     * may need a timing loop depending on bus speed. */
    const uint32_t scl_mask = (1u << TWIHS0_TWCK_PIN);
    for (int i = 0; i < 9; ++i) {
        /* SCL low */
        MMIO32(PIOA_BASE + PIO_CODR) = scl_mask;
        /* Simple delay -- adjust as needed for target I2C speed */
        for (volatile int d = 0; d < 1000; ++d) { }

        /* SCL high */
        MMIO32(PIOA_BASE + PIO_SODR) = scl_mask;
        for (volatile int d = 0; d < 1000; ++d) { }
    }

    /* Leave SCL high after the pulses. */
    MMIO32(PIOA_BASE + PIO_SODR) = scl_mask;
}

/* ----------------------------------------------------------------- */
static void pio_restore_scl_peripheral(void)
{
    /* Disable PIO for SCL so the peripheral (TWIHS0) owns the line.
     * PIO_PDR gives control back to the peripheral (p.338-p.339). */
    MMIO32(PIOA_BASE + PIO_PDR) = (1u << TWIHS0_TWCK_PIN);

    /* Also set peripheral select to A for TWCK (just to be safe). */
    MMIO32(PIOA_BASE + PIO_ABCDSR0) &= ~(0x3u << (2u * TWIHS0_TWCK_PIN));
    MMIO32(PIOA_BASE + PIO_ABCDSR1) &= ~(0x3u << (2u * TWIHS0_TWCK_PIN));
}

/* ----------------------------------------------------------------- */
static void twi_reset_and_enable(uint32_t base)
{
    /* Issue SW reset then enable master mode (p.1094-p.1096). */
    MMIO32(base + TWIHS_CR) = TWIHS_CR_SWRST;
    /* Wait briefly for reset completion (simple volatile loop). */
    for (volatile int d = 0; d < 1000; ++d) { }

    MMIO32(base + TWIHS_CR) = TWIHS_CR_MSEN;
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
