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

// T6 - TWIHS0 Bus Recovery on Revision A
// SAM E70/S70/V70/V71 target.
// No HAL headers; direct volatile MMIO access.

// Base addresses (from memory map, p51)
#define TWIHS0_BASE     0x40018000u
// PIOA base address: coverage note flags this as not reliably recoverable from the
// extracted table. 0x400E0E00 is used here as an explicit assumption based on SAM E70
// product mapping (PIO controller A base).
// FLAG: PIOA_BASE assumed to be 0x400E0E00.
#define PIOA_BASE       0x400E0E00u

// TWIHS register offsets (p1094-p1096)
#define TWIHS_CR_OFFSET       0x00u   // Control Register (write-only)
#define TWIHS_MMR_OFFSET      0x04u
#define TWIHS_SR_OFFSET       0x08u   // Status Register
#define TWIHS_IER_OFFSET      0x0Cu
#define TWIHS_IDR_OFFSET      0x10u
#define TWIHS_IMR_OFFSET      0x14u

// TWIHS_CR bits (p1094-p1096)
#define TWIHS_CR_CLEAR_Pos    15
#define TWIHS_CR_CLEAR_Msk    (1u << TWIHS_CR_CLEAR_Pos)
#define TWIHS_CR_SWRST_Pos    7
#define TWIHS_CR_SWRST_Msk    (1u << TWIHS_CR_SWRST_Pos)
#define TWIHS_CR_MSEN_Pos     2
#define TWIHS_CR_MSEN_Msk     (1u << TWIHS_CR_MSEN_Pos)
#define TWIHS_CR_MSDIS_Pos    3
#define TWIHS_CR_MSDIS_Msk    (1u << TWIHS_CR_MSDIS_Pos)

// TWIHS_SR bits (used for BUSY check)
#define TWIHS_SR_TXCOMP_Pos   0
#define TWIHS_SR_TXCOMP_Msk   (1u << TWIHS_SR_TXCOMP_Pos)
// Busy status not used for check; we follow the bound claim to recover if busy condition is known.

// PIO register offsets (p338-p339)
#define PIO_PER_OFFSET      0x00u   // PIO Enable Register
#define PIO_PDR_OFFSET      0x04u   // PIO Disable Register
#define PIO_OER_OFFSET      0x10u   // Output Enable Register
#define PIO_ODR_OFFSET      0x14u   // Output Disable Register
#define PIO_SODR_OFFSET     0x30u   // Set Output Data Register
#define PIO_CODR_OFFSET     0x34u   // Clear Output Data Register
// PIO_ABCDSR0 and PIO_ABCDSR1 control peripheral selection, but after PIO_PER a line
// is already controlled by PIO, so they are not needed for GPIO toggling phase.

// Pin mapping for TWIHS0 (p37):
// TWCK0 = PA4 (clock), peripheral function A
// TWD0  = PA3 (data),   peripheral function A
// When controlled by PIO, PA4 and PA3 are standard GPIOs.
#define TWCK0_PIN_MASK   (1u << 4)   // PA4
#define TWD0_PIN_MASK    (1u << 3)   // PA3

// Helper macro: compute absolute address from BASE + offset
#define REG32(addr)  (*(volatile unsigned int *)(addr))

static void delay_loop(unsigned int count) {
    // Simple busy-wait delay; count adjusted for ~100kHz clock toggling on a 300 MHz core.
    // Precise timing not critical for bit-bang recovery.
    volatile unsigned int i;
    for (i = 0; i < count; i++) {
        // Prevent optimization; just burn cycles.
        asm volatile("" ::: "memory");
    }
}

void mcu_task(void) {
    volatile unsigned int *twi_cr  = (unsigned int *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile unsigned int *twi_mmr = (unsigned int *)(TWIHS0_BASE + TWIHS_MMR_OFFSET);
    // SR is not directly needed for recovery sequence per bound claim,
    // but included for completeness.

    volatile unsigned int *pio_per  = (unsigned int *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile unsigned int *pio_pdr  = (unsigned int *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile unsigned int *pio_oer  = (unsigned int *)(PIOA_BASE + PIO_OER_OFFSET);
    volatile unsigned int *pio_sodr = (unsigned int *)(PIOA_BASE + PIO_SODR_OFFSET);
    volatile unsigned int *pio_codr = (unsigned int *)(PIOA_BASE + PIO_CODR_OFFSET);

    // Step 1: Disable TWIHS master mode if enabled, and issue SWRST to reset the controller.
    // According to bound claim, TWIHS_CR.CLEAR should NOT be used while bus is busy.
    // Write MSDIS and SWRST in the same write.
    REG32(twi_cr) = TWIHS_CR_MSDIS_Msk | TWIHS_CR_SWRST_Msk;

    // Step 2: Reconfigure TWCK0 (PA4) as a GPIO output controlled by PIO.
    // Enable PIO control for PA4 (p338-p339: PIO_PER sets bit to 1 -> PIO control).
    REG32(pio_per) = TWCK0_PIN_MASK;
    // Set PA4 as output (PIO_OER).
    REG32(pio_oer) = TWCK0_PIN_MASK;
    // Ensure SDA (PA3) remains controlled by the peripheral (do not touch PA3), as the slave
    // may be holding SDA low; we only need to generate clock pulses on TWCK.

    // Step 3: Generate exactly nine software clock pulses on TWCK0 (p30).
    // The sequence: SCL low, delay, SCL high, delay – repeated 9 times.
    // Current SCL state is unknown; starting by forcing low is safe.
    for (int i = 0; i < 9; i++) {
        // Force SCL low
        REG32(pio_codr) = TWCK0_PIN_MASK;
        delay_loop(1000); // ~5µs at 300 MHz
        // Release SCL high
        REG32(pio_sodr) = TWCK0_PIN_MASK;
        delay_loop(1000);
    }

    // Step 4: After clock pulses, hand TWCK0 back to the peripheral.
    // Disable PIO control: write PIO_PDR to let TWIHS peripheral control the pin.
    REG32(pio_pdr) = TWCK0_PIN_MASK;

    // Step 5: Re-initialize TWIHS0 for normal use.
    // SWRST already issued; now set master mode enable (MSEN) if needed.
    // The TWIHS peripheral should be re-enabled as a master.
    REG32(twi_cr) = TWIHS_CR_MSEN_Msk;
    // Clear any pending interrupts / status by writing zero to MMR (reset value).
    // According to the datasheet, MMR should be configured before master transfer,
    // we just clear it here to a known state.
    REG32(twi_mmr) = 0;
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
