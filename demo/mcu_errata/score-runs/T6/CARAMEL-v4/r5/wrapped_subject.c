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

// ---------------------------------------------------------------------
// Explicit base addresses (from product memory map, datasheet p51)
// ---------------------------------------------------------------------
#define TWIHS0_BASE  0x40018000UL

// PIOA base address NOT supplied by any bound claim (coverage note flags
// two inconsistent readings in the memory map text extraction).
// ASSUMPTION: PIOA base = 0x400E0E00UL (standard SAM E70/S70/V70/V71 value).
#define PIOA_BASE    0x400E0E00UL

// ---------------------------------------------------------------------
// TWIHS register offsets / bits  (datasheet p1094-p1096)
// ---------------------------------------------------------------------
#define TWIHS_CR      (0x00UL)   // write-only control register
#define TWIHS_MMR     (0x04UL)
#define TWIHS_SR      (0x20UL)   // status register (read)

// TWIHS_CR bits
#define TWIHS_CR_MSDIS   (1UL << 3)   // Master Disable
#define TWIHS_CR_SWRST   (1UL << 7)   // Software Reset
// NOTE: TWIHS_CR.CLEAR (bit 15) is not used because silicon errata forbids
// relying on CLEAR while the bus is busy (datasheet p30).

// TWIHS_SR bits
#define TWIHS_SR_BUSFREE  (1UL << 10) // Bus Free (0 = bus busy)
#define TWIHS_SR_TXCOMP   (1UL << 0)  // Transmission Complete

// TWIHS_MMR master mode
#define TWIHS_MMR_IADRSZ_NONE  (0UL << 8)

// ---------------------------------------------------------------------
// PIO register offsets (datasheet p338-p339)
// ---------------------------------------------------------------------
#define PIO_PER    (0x00UL)   // PIO Enable Register
#define PIO_PDR    (0x04UL)   // PIO Disable Register (peripheral function)
#define PIO_OER    (0x10UL)   // Output Enable Register
#define PIO_SODR   (0x30UL)   // Set Output Data Register
#define PIO_CODR   (0x34UL)   // Clear Output Data Register
#define PIO_ABCDSR0 (0x70UL) // Peripheral ABCD Select Register 0
#define PIO_ABCDSR1 (0x74UL) // Peripheral ABCD Select Register 1

// ---------------------------------------------------------------------
// Pin mapping for TWIHS0 (datasheet p37)
// TWD0 = PA3, Peripheral function A
// TWCK0 = PA4, Peripheral function A
// ---------------------------------------------------------------------
#define TWCK_PIN   (1UL << 4)   // PA4
#define TWD_PIN    (1UL << 3)   // PA3
#define TWIHS0_ABCD_MASK  (TWCK_PIN | TWD_PIN)

// Peripheral function A: PIO_ABCDSR0 bit = 0, PIO_ABCDSR1 bit = 0.

// ---------------------------------------------------------------------
// Helper: MMIO access (volatile 32-bit writes)
// ---------------------------------------------------------------------
#define REG(addr)  (*(volatile uint32_t *)(addr))

static inline void mmio_write(uintptr_t base, uintptr_t offset, uint32_t value)
{
    REG(base + offset) = value;
}

static inline uint32_t mmio_read(uintptr_t base, uintptr_t offset)
{
    return REG(base + offset);
}

// ---------------------------------------------------------------------
// Simple delay: calibrated for ~2.5 us half-period at 12 MHz SCLK
// (typical internal RC oscillator ~4 MHz to 12 MHz; adjust if needed).
// This is a rough software delay; adjust loop count for your core clock.
// ---------------------------------------------------------------------
static void delay_tck(void)
{
    volatile uint32_t i;
    for (i = 0; i < 1000; i++) {
        __asm__ volatile ("nop");
    }
}

// ---------------------------------------------------------------------
// Recovery routine: when the bus is busy and a slave may hold SDA low,
// we generate 9 clock pulses on TWCK (PA4) as a GPIO, then restore
// peripheral function.
// ---------------------------------------------------------------------
void mcu_task(void)
{
    uint32_t sr;

    // 1. Disable TWIHS0 master mode (if it was active)
    mmio_write(TWIHS0_BASE, TWIHS_CR, TWIHS_CR_MSDIS);

    // 2. Issue software reset to TWIHS0, put the peripheral in a clean state
    mmio_write(TWIHS0_BASE, TWIHS_CR, TWIHS_CR_SWRST);
    // Brief wait for reset to propagate
    for (volatile int d = 0; d < 100; d++) { }

    // 3. Switch TWCK0 (PA4) from peripheral function to GPIO, enable output.
    //    First, enable PIO control for PA4 (PIO_PDR disconnects peripheral,
    //    but since line is owned by PIO after reset as per p339, we just
    //    make sure by writing PIO_PER).
    //    Actually, to *take back* control from the peripheral,
    //    we must set PIO_PER and configure it.
    //    According to datasheet p338: after reset, lines are controlled by PIO,
    //    but after a previous TWIHS usage they might be in peripheral mode.
    //    So we explicitly disable the peripheral (PIO_PDR is NOT what we want).
    //    To give control BACK to PIO controller we write PIO_PER.
    mmio_write(PIOA_BASE, PIO_PER, TWCK_PIN);        // Ensure PIO controls PA4
    mmio_write(PIOA_BASE, PIO_OER, TWCK_PIN);        // Enable output driver

    // 4. Generate nine high-to-low-to-high pulses on SCL (TWCK)
    //    Start with SCL high.
    mmio_write(PIOA_BASE, PIO_SODR, TWCK_PIN);
    delay_tck();

    for (int i = 0; i < 9; i++) {
        // Drive SCL low
        mmio_write(PIOA_BASE, PIO_CODR, TWCK_PIN);
        delay_tck();
        // Release SCL (high)
        mmio_write(PIOA_BASE, PIO_SODR, TWCK_PIN);
        delay_tck();
    }

    // 5. After 9 pulses, a stuck slave should release SDA. The bus
    //    should be free. We then restore TWCK as a peripheral line.

    // Return TWCK and TWD to peripheral function:
    //   - Clear any existing ABCD settings for PA3/PA4 (set to 0 = Periph A)
    mmio_write(PIOA_BASE, PIO_ABCDSR0,
               mmio_read(PIOA_BASE, PIO_ABCDSR0) & ~TWIHS0_ABCD_MASK);
    mmio_write(PIOA_BASE, PIO_ABCDSR1,
               mmio_read(PIOA_BASE, PIO_ABCDSR1) & ~TWIHS0_ABCD_MASK);
    //   - Hand the pins to the peripheral by writing PIO_PDR
    mmio_write(PIOA_BASE, PIO_PDR, TWIHS0_ABCD_MASK);

    // 6. Optional: re-enable TWIHS0 master with a default MMR.
    //    Write MMR with no internal address (IADRSZ_NONE).
    mmio_write(TWIHS0_BASE, TWIHS_MMR, TWIHS_MMR_IADRSZ_NONE);

    // At this point TWIHS0 is reset and ready for normal I2C use.
    // SCL and SDA are again controlled by the TWIHS peripheral.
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
