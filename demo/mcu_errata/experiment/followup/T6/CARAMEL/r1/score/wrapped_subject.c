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

// Base addresses (from memory map, p51)
#define TWIHS0_BASE     0x40018000u
#define PIO_BASE        0x400E0E00u  // Assumed PIOA base; adjust if TWCK/TWD are on a different PIO controller

// TWIHS register offsets (p1094-p1096)
#define TWIHS_CR        0x00u    // Control Register (write-only)
#define TWIHS_MMR       0x04u
#define TWIHS_SR        0x08u    // Status Register
#define TWIHS_IER       0x0Cu
#define TWIHS_IDR       0x10u
#define TWIHS_IMR       0x14u

// TWIHS_CR bits (p1094-p1096)
#define TWIHS_CR_SWRST  7
#define TWIHS_CR_CLEAR  15
#define TWIHS_CR_MSDIS  3
#define TWIHS_CR_MSEN   2
#define TWIHS_CR_SVDIS  5
#define TWIHS_CR_SVEN   4

// TWIHS_SR bits
#define TWIHS_SR_TXRDY  2
#define TWIHS_SR_RXRDY  1
#define TWIHS_SR_RXBUFF 14
#define TWIHS_SR_TXBUFE 15
#define TWIHS_SR_OVRE   6
#define TWIHS_SR_UNRE   7
#define TWIHS_SR_NACK   8
#define TWIHS_SR_ARBLST 9
#define TWIHS_SR_SCLWS  10
#define TWIHS_SR_TXCOMP 0

// PIO register offsets (p338-339)
#define PIO_PER         0x00u    // PIO Enable Register
#define PIO_PDR         0x04u    // PIO Disable Register
#define PIO_OER         0x10u    // Output Enable Register
#define PIO_ODR         0x14u    // Output Disable Register
#define PIO_SODR        0x30u    // Set Output Data Register
#define PIO_CODR        0x34u    // Clear Output Data Register
#define PIO_PDSR        0x3Cu    // Pin Data Status Register
#define PIO_ABCDSR0     0x70u    // Peripheral Select Register 0
#define PIO_ABCDSR1     0x74u    // Peripheral Select Register 1

// Assumed pin assignments for TWIHS0 TWCK and TWD on PIOA (flagged assumption)
#define TWIHS0_TWCK_PIN 4    // Assumed mapping; check board-specific data sheet
#define TWIHS0_TWD_PIN  3    // Assumed mapping; check board-specific data sheet
#define TWIHS0_PIO_PINS ((1u << TWIHS0_TWCK_PIN) | (1u << TWIHS0_TWD_PIN))

// Peripheral selection register bit layout: each pin uses 2 bits
// Assuming TWIHS0 uses peripheral "A" (0x0) on these pins (flagged assumption)

static void delay_cycles(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void) {
    volatile uint32_t *twi_cr   = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR);
    volatile uint32_t *twi_mmr  = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_MMR);
    volatile uint32_t *twi_sr   = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR);
    volatile uint32_t *pio_per   = (volatile uint32_t *)(PIO_BASE + PIO_PER);
    volatile uint32_t *pio_pdr   = (volatile uint32_t *)(PIO_BASE + PIO_PDR);
    volatile uint32_t *pio_oer   = (volatile uint32_t *)(PIO_BASE + PIO_OER);
    volatile uint32_t *pio_odr   = (volatile uint32_t *)(PIO_BASE + PIO_ODR);
    volatile uint32_t *pio_sodr  = (volatile uint32_t *)(PIO_BASE + PIO_SODR);
    volatile uint32_t *pio_codr  = (volatile uint32_t *)(PIO_BASE + PIO_CODR);
    volatile uint32_t *pio_pdsr  = (volatile uint32_t *)(PIO_BASE + PIO_PDSR);
    volatile uint32_t *pio_abcdsr0 = (volatile uint32_t *)(PIO_BASE + PIO_ABCDSR0);
    volatile uint32_t *pio_abcdsr1 = (volatile uint32_t *)(PIO_BASE + PIO_ABCDSR1);

    // --- Step 1: Disable the TWIHS peripheral ---
    *twi_cr = (1u << TWIHS_CR_MSDIS);   // Disable master mode
    *twi_cr = (1u << TWIHS_CR_SVDIS);   // Disable slave mode
    // Small delay to ensure disable takes effect
    delay_cycles(100);

    // --- Step 2: Do NOT use TWIHS_CR.CLEAR while bus busy (erratum, p30) ---
    // Instead, reconfigure TWCK as a GPIO output to generate clock pulses.

    // --- Step 3: Switch TWIHS0 pins to PIO control ---
    // Disable peripheral control for these pins by clearing their peripheral select bits
    // Assume peripheral A (0x0) is selected; clearing ABCD bits puts them under PIO control after PIO disable
    *pio_per = TWIHS0_PIO_PINS;   // Enable PIO control (clears ABCD bits? No, PIO_PER just disables peripheral)
    // Correct sequence: first disable peripheral on those pins by writing PIO_PDR (p338)
    // Actually, PIO_PER enables the PIO controller on those pins. PIO_PDR assigns them to the peripheral.
    // To move from peripheral to PIO: write PIO_PER (p339)
    // Already done: *pio_per = TWIHS0_PIO_PINS;

    // Configure TWCK as output (p339)
    *pio_oer = (1u << TWIHS0_TWCK_PIN);   // Enable output driver on TWCK
    // TWD should be an input to monitor SDA; default is input, so no need for OER on TWD
    // Optionally ensure TWD is not driven: *pio_odr = (1u << TWIHS0_TWD_PIN);

    // --- Step 4: Generate up to 9 clock pulses until SDA is released (p30) ---
    uint32_t pulses = 0;
    while (pulses < 9) {
        // Drive clock low
        *pio_codr = (1u << TWIHS0_TWCK_PIN);
        delay_cycles(500);  // Simple half-period delay; adjust for desired I2C speed

        // Drive clock high
        *pio_sodr = (1u << TWIHS0_TWCK_PIN);
        delay_cycles(500);

        // Check if slave released SDA (SDA high)
        if (*pio_pdsr & (1u << TWIHS0_TWD_PIN)) {
            // SDA is high; slave has released the bus
            break;
        }
        pulses++;
    }

    // --- Step 5: Restore TWCK low and then as a peripheral line (p30) ---
    // Drive clock low before switching back to avoid inadvertently releasing it during transition
    *pio_codr = (1u << TWIHS0_TWCK_PIN);
    delay_cycles(100);

    // Disable PIO control and return pins to peripheral TWIHS0 (p339)
    *pio_pdr = TWIHS0_PIO_PINS;   // Peripheral control enabled via PDR
    // Set peripheral select registers for TWIHS0 (assumed peripheral "A" = 0)
    // Clear the 2-bit fields for TWCK and TWD in ABCDSR0 (assuming pins 0-15 use ABCDSR0)
    // Bit positions: TWD=bit3*2=6..7, TWCK=bit4*2=8..9
    // Clear to 00 for peripheral A (assumption)
    uint32_t mask_twd = 0x3u << (TWIHS0_TWD_PIN * 2);
    uint32_t mask_twck = 0x3u << (TWIHS0_TWCK_PIN * 2);
    *pio_abcdsr0 &= ~(mask_twd | mask_twck);
    // Ensure ABCDSR1 is not used for these pins (pins < 16)
    // That is automatically satisfied for assumed pins 3 and 4.

    // --- Step 6: Perform a software reset on TWIHS0 to restore defaults (p1095) ---
    // Before enabling, issue SWRST to clear internal state.
    *twi_cr = (1u << TWIHS_CR_SWRST);
    delay_cycles(100);

    // --- Step 7: Re-enable TWIHS master mode (optional slave mode left disabled) ---
    *twi_cr = (1u << TWIHS_CR_MSEN);

    // TWIHS0 is now recovered and ready for normal I2C operation.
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
