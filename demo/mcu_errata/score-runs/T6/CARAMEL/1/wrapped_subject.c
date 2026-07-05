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

/* Base addresses from memory map (p51) */
#define TWIHS0_BASE     0x40018000u

/* TWIHS register offsets */
#define TWIHS_CR_OFFSET 0x0000u
#define TWIHS_SR_OFFSET 0x0004u

/* TWIHS_CR bits (p1094-p1096) */
#define TWIHS_CR_SWRST  (1u << 7)
#define TWIHS_CR_MSDIS  (1u << 3)
#define TWIHS_CR_MSEN   (1u << 2)

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP (1u << 0)
#define TWIHS_SR_TXRDY  (1u << 1)
#define TWIHS_SR_RXRDY  (1u << 2)
#define TWIHS_SR_NACK   (1u << 8)

/*
 * Assumption: TWIHS0 TWCK is mapped to PA4, TWD is mapped to PA3.
 * This is the standard mapping for SAM E70/S70/V70/V71 Xplained boards.
 * If device uses different pins, adjust PIO_BASE, PIO_MASK_TWCK, PIO_MASK_TWD,
 * and PIO_ABCDSR_BIT accordingly.
 */
#define PIO_BASE        0x400E0E00u  /* PIOA base, assumed */
#define PIO_MASK_TWCK   (1u << 4)    /* PA4, assumed */
#define PIO_MASK_TWD    (1u << 3)    /* PA3, assumed */

/* PIO register offsets */
#define PIO_PER_OFFSET      0x0000u
#define PIO_PDR_OFFSET      0x0004u
#define PIO_OER_OFFSET      0x0010u
#define PIO_ODR_OFFSET      0x0014u
#define PIO_SODR_OFFSET     0x0030u
#define PIO_CODR_OFFSET     0x0034u
#define PIO_ODSR_OFFSET     0x0038u
#define PIO_PDSR_OFFSET     0x003Cu
#define PIO_ABCDSR1_OFFSET  0x0074u
#define PIO_ABCDSR2_OFFSET  0x0078u

/*
 * Assumption: Peripheral function for TWIHS0 on PA3/PA4 is 'A' (ABCDSR1/ABCDSR2 bit = 0).
 * On SAM E70 Xplained, TWIHS0 uses peripheral A on these pins (ABCDSR1 and ABCDSR2 bits both 0).
 * We clear the bits explicitly below to select peripheral A.
 */
#define PIO_ABCDSR_TWCK_BIT PIO_MASK_TWCK
#define PIO_ABCDSR_TWD_BIT  PIO_MASK_TWD

/* Helper macros for MMIO */
#define MMIO32(addr) (*(volatile uint32_t*)(addr))

static void delay_loops(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

/*
 * Generate nine clock pulses on TWCK pin configured as GPIO output.
 * Slave should release SDA by the 9th clock, per I2C spec.
 */
static void generate_nine_clock_pulses(uint32_t pio_base, uint32_t twck_mask) {
    for (int i = 0; i < 9; i++) {
        /* Drive TWCK low */
        MMIO32(pio_base + PIO_CODR_OFFSET) = twck_mask;
        /* Delay: half period (assume ~100kHz, so ~5us low). Use roughly calibrated delay. */
        delay_loops(200);

        /* Drive TWCK high */
        MMIO32(pio_base + PIO_SODR_OFFSET) = twck_mask;
        delay_loops(200);
    }
    /* Ensure TWCK ends low as required by TWIHS (some controllers expect this before start). */
    MMIO32(pio_base + PIO_CODR_OFFSET) = twck_mask;
    delay_loops(100);
}

void mcu_task(void) {
    uint32_t twi_base = TWIHS0_BASE;
    uint32_t pio_base = PIO_BASE;

    /*
     * Step 1: Disable master mode and issue software reset for TWIHS0.
     * The CLEAR bit should not be used here due to revision-A erratum (p30).
     * We use SWRST to reset the TWIHS internal state.
     */
    MMIO32(twi_base + TWIHS_CR_OFFSET) = TWIHS_CR_MSDIS | TWIHS_CR_SWRST;

    /* Small delay after reset */
    for (volatile int d = 0; d < 100; d++) {}

    /*
     * Step 2: Reconfigure TWCK as GPIO output. TWD can stay as peripheral
     * (open-drain) or also be reconfigured; we reconfigure TWCK only.
     *
     * Procedure: Disable peripheral control on TWCK (PIO_PER).
     *            Enable output on TWCK (PIO_OER).
     *            TWD may remain controlled by peripheral or be set as input.
     *            We'll keep TWD as peripheral (it is already open-drain in TWI mode).
     */

    /* Enable PIO control for TWCK pin (PIO_PER) */
    MMIO32(pio_base + PIO_PER_OFFSET) = PIO_MASK_TWCK;

    /* Enable output driver for TWCK */
    MMIO32(pio_base + PIO_OER_OFFSET) = PIO_MASK_TWCK;

    /*
     * Step 3: Generate nine clock pulses on TWCK to release SDA.
     * This is the bus recovery sequence per I2C specification and p30.
     */
    generate_nine_clock_pulses(pio_base, PIO_MASK_TWCK);

    /*
     * Step 4: Restore TWCK as peripheral line for TWIHS.
     * Clear ABCDSR bits for peripheral A (assumed TWIHS0 function).
     */
    MMIO32(pio_base + PIO_ABCDSR1_OFFSET) &= ~PIO_ABCDSR_TWCK_BIT;
    MMIO32(pio_base + PIO_ABCDSR2_OFFSET) &= ~PIO_ABCDSR_TWCK_BIT;

    /* Disable PIO control, enable peripheral control (PIO_PDR) */
    MMIO32(pio_base + PIO_PDR_OFFSET) = PIO_MASK_TWCK;

    /*
     * Step 5: Re-enable TWIHS master mode. Device should now be ready
     * for normal operation.
     */
    MMIO32(twi_base + TWIHS_CR_OFFSET) = TWIHS_CR_MSEN;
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
