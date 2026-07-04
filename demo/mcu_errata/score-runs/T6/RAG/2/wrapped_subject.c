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

/* Base addresses (SAM E70/S70/V70/V71) */
#define TWIHS0_BASE      0x40018000u
#define PIOA_BASE        0x400E0E00u
#define PMC_BASE         0x400E0600u

/* PMC register offsets */
#define PMC_PCER0_OFFSET 0x0010u

/* PIOA register offsets */
#define PIO_MSKR_OFFSET  0x0070u
#define PIO_CFGR_OFFSET  0x0074u
#define PIO_ODSR_OFFSET  0x0038u
#define PIO_PDSR_OFFSET  0x003Cu

/* TWIHS0 register offsets */
#define TWIHS_CR_OFFSET   0x0000u
#define TWIHS_MMR_OFFSET  0x0004u
#define TWIHS_SR_OFFSET   0x0008u
#define TWIHS_CWGR_OFFSET 0x0010u

/* TWIHS_CR bits */
#define TWIHS_CR_START  (1u << 0)
#define TWIHS_CR_STOP   (1u << 1)
#define TWIHS_CR_MSEN   (1u << 2)
#define TWIHS_CR_MSDIS  (1u << 3)
#define TWIHS_CR_SVEN   (1u << 4)
#define TWIHS_CR_SVDIS  (1u << 5)
#define TWIHS_CR_CLEAR  (1u << 6)

/* TWIHS_MMR bits */
#define TWIHS_MMR_IADRSZ_Pos 8u
#define TWIHS_MMR_DADR_Pos   16u

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP (1u << 0)
#define TWIHS_SR_CLDONE (1u << 6)
#define TWIHS_SR_BUSFREE (1u << 11)

/* TWIHS_CWGR bits */
#define TWIHS_CWGR_CKDIV_Pos 16u

/* PIO port A pin assignments for TWIHS0 (TWD0=PA3, TWCK0=PA4) */
#define TWD0_PIN   3u
#define TWCK0_PIN  4u

/* Masks for PIOA registers */
#define TWD0_MASK  (1u << TWD0_PIN)
#define TWCK0_MASK (1u << TWCK0_PIN)
#define TWIHS0_PIO_MASK (TWD0_MASK | TWCK0_MASK)

/* PIO_CFGR bitfield offsets */
#define PIO_CFGR_FUNC_Pos    0u
#define PIO_CFGR_DIR_Pos     8u
#define PIO_CFGR_PUEN_Pos    9u
#define PIO_CFGR_PDEN_Pos    10u

/* Cast helpers */
#define REG32(addr) (*(volatile uint32_t *)(addr))

static void pmc_enable_peripheral(uint32_t periph_id)
{
    REG32(PMC_BASE + PMC_PCER0_OFFSET) = (1u << periph_id);
}

static void pio_set_pin_od(uint32_t pio_base, uint32_t mask, uint32_t level)
{
    REG32(pio_base + PIO_MSKR_OFFSET) = mask;
    if (level) {
        REG32(pio_base + PIO_ODSR_OFFSET) = mask;
    } else {
        REG32(pio_base + PIO_ODSR_OFFSET) = 0u;
    }
}

static uint32_t pio_get_pdsr(uint32_t pio_base, uint32_t mask)
{
    return REG32(pio_base + PIO_PDSR_OFFSET) & mask;
}

static void pio_set_gpio_output(uint32_t pio_base, uint32_t mask)
{
    REG32(pio_base + PIO_MSKR_OFFSET) = mask;
    /* Configure pin as output, disable pull-up and pull-down */
    REG32(pio_base + PIO_CFGR_OFFSET) = (0u << PIO_CFGR_FUNC_Pos) |
                                        (1u << PIO_CFGR_DIR_Pos);
}

static void pio_set_peripheral_b(uint32_t pio_base, uint32_t mask)
{
    REG32(pio_base + PIO_MSKR_OFFSET) = mask;
    /* Peripheral function B */
    REG32(pio_base + PIO_CFGR_OFFSET) = (1u << PIO_CFGR_FUNC_Pos);
}

void mcu_task(void)
{
    volatile uint32_t dummy;
    volatile uint32_t sr;
    uint32_t saved_mmr;
    uint32_t saved_cwgr;
    uint32_t i;

    /* PMC: enable peripheral clock for PIOA (id 11) and TWIHS0 (id 19) */
    pmc_enable_peripheral(11u);
    pmc_enable_peripheral(19u);

    /*
     * Step 1: Save TWIHS configuration registers that we might later restore.
     * The critical ones are MMR (host mode address setup) and CWGR (clock).
     */
    saved_mmr  = REG32(TWIHS0_BASE + TWIHS_MMR_OFFSET);
    saved_cwgr = REG32(TWIHS0_BASE + TWIHS_CWGR_OFFSET);

    /*
     * Step 2: Disable TWIHS host and client modes.  A bus clear is only
     * reliable when the controller is in a known idle state.  For revision A
     * silicon the hardware CLEAR bit has errata when bus is busy, so we
     * execute a manual recovery instead.
     */
    REG32(TWIHS0_BASE + TWIHS_CR_OFFSET) = TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;

    /*
     * Step 3: Take control of both TWD and TWCK pins as GPIO outputs.
     * TWIHS0 pins on port A: TWD0 = PA3, TWCK0 = PA4.
     * Configure them as outputs, drive TWCK low initially.
     */
    pio_set_gpio_output(PIOA_BASE, TWIHS0_PIO_MASK);
    /* Drive both lines low to start the recovery sequence */
    pio_set_pin_od(PIOA_BASE, TWCK0_MASK, 0u);
    pio_set_pin_od(PIOA_BASE, TWD0_MASK, 0u);

    /*
     * Step 4: Toggle TWCK up to 9 times while checking TWD level after each
     * rising edge.  This emulates a master sending clock pulses until the
     * slave releases SDA.  Per I2C spec, 9 clocks guarantee the slave's
     * transaction is flushed and SDA should be released.
     */
    for (i = 0u; i < 9u; i++) {
        /* Short delay: ~50 cycles in a tight loop should be enough
           for a standard 100 kHz / 400 kHz bus on a 300 MHz MCU */
        for (volatile uint32_t d = 0u; d < 50u; d++) { asm volatile(""); }

        /* Release TWCK (high) */
        pio_set_pin_od(PIOA_BASE, TWCK0_MASK, 1u);

        /* Small delay for line to rise */
        for (volatile uint32_t d = 0u; d < 20u; d++) { asm volatile(""); }

        /* Check if SDA is high */
        if (pio_get_pdsr(PIOA_BASE, TWD0_MASK) != 0u) {
            /* SDA released, we can stop pulsing the clock */
            break;
        }

        /* Drive TWCK low again */
        pio_set_pin_od(PIOA_BASE, TWCK0_MASK, 0u);
    }

    /*
     * Step 5: Generate a STOP condition to reset the bus state.
     * Ensure TWCK is high, then pull SDA high with TWCK high.
     */
    pio_set_pin_od(PIOA_BASE, TWCK0_MASK, 1u);
    for (volatile uint32_t d = 0u; d < 20u; d++) { asm volatile(""); }
    pio_set_pin_od(PIOA_BASE, TWD0_MASK, 1u);

    /* Extra delay to ensure devices see the STOP */
    for (volatile uint32_t d = 0u; d < 100u; d++) { asm volatile(""); }

    /*
     * Step 6: Restore pins to peripheral function B (TWIHS) and re-enable
     * TWIHS host mode.
     */
    pio_set_peripheral_b(PIOA_BASE, TWIHS0_PIO_MASK);

    /*
     * Step 7: Reconfigure TWIHS registers and enable host mode.
     * We must enable the controller, wait for bus-free condition, then
     * issue a STOP using the hardware to ensure the internal state machine
     * is clean.
     */
    REG32(TWIHS0_BASE + TWIHS_MMR_OFFSET)  = saved_mmr;
    REG32(TWIHS0_BASE + TWIHS_CWGR_OFFSET) = saved_cwgr;

    /* Enable host mode */
    REG32(TWIHS0_BASE + TWIHS_CR_OFFSET) = TWIHS_CR_MSEN;

    /* Wait for hardware to see bus free */
    do {
        sr = REG32(TWIHS0_BASE + TWIHS_SR_OFFSET);
    } while ((sr & TWIHS_SR_BUSFREE) == 0u);

    /* Issue a STOP to put the bus in a known idle state */
    REG32(TWIHS0_BASE + TWIHS_CR_OFFSET) = TWIHS_CR_STOP;

    /* Wait for TXCOMP to ensure the STOP was taken */
    do {
        sr = REG32(TWIHS0_BASE + TWIHS_SR_OFFSET);
    } while ((sr & TWIHS_SR_TXCOMP) == 0u);

    /*
     * TWIHS0 is now recovered and ready for normal host operation.
     */
    (void)dummy;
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
