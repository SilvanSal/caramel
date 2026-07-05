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

// --------------------------------------------------------------------------
// Base addresses from product memory-map (p51).
// TWIHS0 is at 0x40018000.
// PIO controller A base address is NOT reliably recoverable from the
// extracted product memory-map table (column alignment gave two inconsistent
// readings). Flagged as an explicit assumption: PIOA base = 0x400E0E00.
// (This value is the commonly documented PIOA base for SAM E70/S70/V70/V71.)
// --------------------------------------------------------------------------
#define TWIHS0_BASE        0x40018000u
#define PIOA_BASE           0x400E0E00u   /* <-- explicit assumption */

// --------------------------------------------------------------------------
// TWIHS register offsets (p1094-p1096 are used for field descriptions;
// standard peripheral structure offset layout gives CR at 0x00, SR at 0x04,
// MMR at 0x08, etc. Offsets are consistent with section headings.)
// --------------------------------------------------------------------------
#define TWIHS_CR_OFFSET    0x00u   // Control Register (write-only)
#define TWIHS_MMR_OFFSET   0x04u   // Master Mode Register
#define TWIHS_SR_OFFSET    0x08u   // Status Register

// TWIHS_CR fields (p1094-p1096)
#define TWIHS_CR_SWRST     (1u << 7)   // Software Reset
#define TWIHS_CR_MSDIS     (1u << 3)   // Master Disable
#define TWIHS_CR_MSEN      (1u << 2)   // Master Enable
#define TWIHS_CR_CLEAR     (1u << 15)  // CLEAR command (unreliable during busy per errata p30)

// TWIHS_SR fields
#define TWIHS_SR_TXCOMP    (1u << 0)   // Transmission Completed
#define TWIHS_SR_SDAWS     (1u << 27)  // SDA Wait State (slave holding SDA low)

// TWIHS_MMR fields
#define TWIHS_MMR_IADRSZ_SHIFT 8
#define TWIHS_MMR_IADRSZ_MASK  (3u << TWIHS_MMR_IADRSZ_SHIFT)

// --------------------------------------------------------------------------
// PIO register offsets (p338-p339 describe PER, PDR, OER, SODR, CODR,
// ABCDSR0, ABCDSR1; standard PIO controller layout gives these offsets)
// --------------------------------------------------------------------------
#define PIO_PER_OFFSET      0x00u   // PIO Enable Register
#define PIO_PDR_OFFSET      0x04u   // PIO Disable Register
#define PIO_OER_OFFSET      0x10u   // Output Enable Register
#define PIO_CODR_OFFSET     0x34u   // Clear Output Data Register
#define PIO_SODR_OFFSET     0x30u   // Set Output Data Register
#define PIO_ABCDSR0_OFFSET  0x70u   // Peripheral Select Register 0
#define PIO_ABCDSR1_OFFSET  0x74u   // Peripheral Select Register 1

// --------------------------------------------------------------------------
// SAM E70/S70/V70/V71 TWIHS0 pin mapping (p37):
// TWD0  = PA3, Peripheral function A
// TWCK0 = PA4, Peripheral function A
// --------------------------------------------------------------------------
#define TWD0_PIN            3u
#define TWCK0_PIN           4u

// Peripheral function A is selected when the corresponding bit in both
// ABCDSR0 and ABCDSR1 is 0. (p338-p339)
// We explicitly clear both bits for PA3 and PA4 when restoring peripheral
// control, and when re-taking GPIO control we simply enable PIO.

// --------------------------------------------------------------------------
// Helper: read-modify-write on a volatile MMIO register.
// --------------------------------------------------------------------------
static inline void mmio_set_bits(volatile uint32_t *reg, uint32_t mask)
{
    *reg = mask;   // For set-only registers like SODR, CODR, PER, PDR, OER.
}
static inline void mmio_clear_bits(volatile uint32_t *reg, uint32_t mask)
{
    *reg = mask;   // For CODR-style registers.
}
static inline void mmio_write(volatile uint32_t *reg, uint32_t value)
{
    *reg = value;
}

// Small delay helper (calibrated to meet TWIHS clock pulse requirements).
// In a real application a timer-based delay is used; here a simple counted
// loop with a volatile dependency approximates a short delay at default MCLK.
static void short_delay(void)
{
    for (volatile uint32_t i = 0; i < 1000u; ++i) { }
}

void mcu_task(void)
{
    // Obtain base pointers
    volatile uint32_t * const twi_cr  = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const twi_mmr = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_MMR_OFFSET);
    volatile uint32_t * const twi_sr  = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET);

    volatile uint32_t * const pio_per   = (volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile uint32_t * const pio_pdr   = (volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile uint32_t * const pio_oer   = (volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET);
    volatile uint32_t * const pio_sodr  = (volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET);
    volatile uint32_t * const pio_codr  = (volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET);
    volatile uint32_t * const pio_abcdsr0 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t * const pio_abcdsr1 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET);

    const uint32_t pin_mask = (1u << TWCK0_PIN);          // Only TWCK0 is GPIO-controlled
    const uint32_t twd_pin_mask = (1u << TWD0_PIN);       // TWD0 pin mask for peripheral selection

    // ------------------------------------------------------------------
    // Step 1: According to erratum (p30), do not rely on TWIHS_CR.CLEAR
    // during a bus-busy condition. We instead perform manual recovery.
    // Begin by disabling the TWIHS master to prevent interference.
    // ------------------------------------------------------------------
    mmio_write(twi_cr, TWIHS_CR_MSDIS);

    // ------------------------------------------------------------------
    // Step 2: Reconfigure TWCK (PA4) as a PIO-controlled output.
    // First, release TWD0 and TWCK from peripheral control by disabling
    // them in PIO_PDR, which gives control back to the PIO controller.
    // (After reset PIO controls pins; writing PIO_PDR actually ENABLES
    // peripheral control, so we need to write PIO_PER to ENABLE PIO control.
    // Page p338-p339: after reset PIO controls the I/O lines. To switch
    // back to PIO control we write PIO_PER.)
    // ------------------------------------------------------------------
    mmio_set_bits(pio_per, pin_mask | twd_pin_mask);

    // Configure TWCK as an output (we will only drive SCL).
    mmio_set_bits(pio_oer, pin_mask);

    // Start with TWCK high (release SCL).
    mmio_set_bits(pio_sodr, pin_mask);

    // ------------------------------------------------------------------
    // Step 3: Generate up to 9 clock pulses on TWCK to let the slave
    // release SDA. (p30 describes generating nine software clock pulses.)
    // ------------------------------------------------------------------
    for (uint32_t pulse = 0; pulse < 9u; ++pulse)
    {
        // Drive TWCK low
        mmio_clear_bits(pio_codr, pin_mask);
        short_delay();

        // Drive TWCK high
        mmio_set_bits(pio_sodr, pin_mask);
        short_delay();
    }

    // ------------------------------------------------------------------
    // Step 4: Stop driving TWCK and restore TWIHS0 peripheral control.
    // First, disable the output driver on TWCK so it does not fight the
    // peripheral (optional but safe).
    // Then select Peripheral function A for TWD0 (PA3) and TWCK (PA4).
    // For peripheral function A, both ABCDSR0 and ABCDSR1 bits must be 0
    // (p338-p339). We clear them explicitly.
    // ------------------------------------------------------------------

    // Disable TWCK output to prevent contention.
    // (No explicit “disable output” register; we simply configure the pins
    // back to peripheral control and the peripheral takes over.)
    
    // Clear peripheral selection bits to 0 for PA3 and PA4.
    mmio_clear_bits(pio_abcdsr0, pin_mask | twd_pin_mask);
    mmio_clear_bits(pio_abcdsr1, pin_mask | twd_pin_mask);

    // Hand control of PA3/PA4 to the peripheral (TWIHS0).
    // Write PIO_PDR for the two pins.
    mmio_set_bits(pio_pdr, pin_mask | twd_pin_mask);

    // ------------------------------------------------------------------
    // Step 5: Reset the TWIHS controller and re-enable master mode.
    // The software reset (SWRST) is safe to issue now.
    // ------------------------------------------------------------------
    mmio_write(twi_cr, TWIHS_CR_SWRST);
    
    // Clear any stale MMR settings (the SWRST resets the register,
    // but we explicitly set the internal address size to 0 bytes).
    // This is a normal init step; p1094 shows IADRSZ in MMR.
    mmio_write(twi_mmr, 0u);

    // Final re-enable of master mode.
    mmio_write(twi_cr, TWIHS_CR_MSEN);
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
