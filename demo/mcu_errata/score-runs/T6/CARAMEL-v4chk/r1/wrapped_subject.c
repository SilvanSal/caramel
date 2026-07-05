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

// --- Base addresses (from product memory map, p51) ---
#define TWIHS0_BASE     0x40018000u

// PIOA base address – NOT reliably recoverable from the context packet.
// The product memory-map table column alignment did not survive extraction
// and gave two inconsistent readings.
// EXPLICIT ASSUMPTION: PIOA is placed at the conventional base 0x400E0E00u.
#define PIOA_BASE       0x400E0E00u

// --- TWIHS register offsets (p1094-p1096) ---
#define TWIHS_CR_OFFSET   0x00u
#define TWIHS_SR_OFFSET   0x04u  // Status register needed to check TXCOMP/BUSY

// TWIHS_CR bits (write-only, p1094)
#define TWIHS_CR_MSDIS   (1u << 3)
#define TWIHS_CR_MSEN    (1u << 2)
#define TWIHS_CR_SWRST   (1u << 7)
#define TWIHS_CR_CLEAR   (1u << 15) // do NOT use while bus is busy (erratum p30)

// TWIHS_SR bits (p1095-p1096)
#define TWIHS_SR_TXCOMP  (1u << 0)
#define TWIHS_SR_SDA     (1u << 4)  // SDA line level
#define TWIHS_SR_SCL     (1u << 5)  // SCL line level
#define TWIHS_SR_BUSFREE (1u << 6)  // 1 = bus free

// --- PIO register offsets (p338-p339) ---
#define PIO_PER_OFFSET      0x00u
#define PIO_PDR_OFFSET      0x04u
#define PIO_OER_OFFSET      0x10u
#define PIO_ODR_OFFSET      0x14u
#define PIO_SODR_OFFSET     0x30u
#define PIO_CODR_OFFSET     0x34u
#define PIO_ABCDSR0_OFFSET  0x70u
#define PIO_ABCDSR1_OFFSET  0x74u

// --- Pin mapping: TWCK0 = PA4 (PIOA, pin 4) (p37) ---
#define TWCK0_PIN_MASK   (1u << 4)

// Peripheral function A select for PA4 (ABCDSR0/1 both 0 after reset -> function A)
// We must clear both select bits to re-select peripheral function A.
#define PIO_ABCDSR0_MASK (~TWCK0_PIN_MASK)
#define PIO_ABCDSR1_MASK (~TWCK0_PIN_MASK)

// --- Helper: busy-loop delay (tuned for ~5 kHz SCL toggling) ---
static void dly(void) {
    volatile uint32_t c = 12000u;
    while (c--) { asm volatile(""); }
}

// --- Bus recovery function ---
// Constraint: On affected silicon, do NOT use TWIHS_CR.CLEAR while bus busy.
// Instead: release TWCK from peripheral control, bit-bang 9 clocks on PA4,
// then reconnect PA4 to peripheral function A and re-enable TWIHS master.
void mcu_task(void)
{
    volatile uint32_t * const twi_cr  = (uint32_t*)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const twi_sr  = (uint32_t*)(TWIHS0_BASE + TWIHS_SR_OFFSET);
    volatile uint32_t * const pio_per = (uint32_t*)(PIOA_BASE + PIO_PER_OFFSET);
    volatile uint32_t * const pio_pdr = (uint32_t*)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile uint32_t * const pio_oer = (uint32_t*)(PIOA_BASE + PIO_OER_OFFSET);
    volatile uint32_t * const pio_odr = (uint32_t*)(PIOA_BASE + PIO_ODR_OFFSET);
    volatile uint32_t * const pio_sodr = (uint32_t*)(PIOA_BASE + PIO_SODR_OFFSET);
    volatile uint32_t * const pio_codr = (uint32_t*)(PIOA_BASE + PIO_CODR_OFFSET);
    volatile uint32_t * const pio_abcdsr0 = (uint32_t*)(PIOA_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t * const pio_abcdsr1 = (uint32_t*)(PIOA_BASE + PIO_ABCDSR1_OFFSET);

    // 1. Disable TWI master mode (MSDIS) without triggering CLEAR (bus busy constraint)
    *twi_cr = TWIHS_CR_MSDIS;

    // 2. Issue SWRST to reset TWIHS internal state machine
    *twi_cr = TWIHS_CR_SWRST;

    // 3. Take control of TWCK (PA4) with the PIO controller (PIO_PER sets bit)
    *pio_per = TWCK0_PIN_MASK;

    // 4. Enable output driver on PA4 so we can drive the clock line
    *pio_oer = TWCK0_PIN_MASK;

    // 5. Generate 9 clock pulses to free a stuck slave
    for (int i = 0; i < 9; i++) {
        *pio_codr = TWCK0_PIN_MASK;  // drive low
        dly();
        *pio_sodr = TWCK0_PIN_MASK;  // release high
        dly();
    }

    // 6. Return PA4 to peripheral control (PIO_PDR clears bit)
    *pio_pdr = TWCK0_PIN_MASK;

    // 7. Disable output driver for PA4 (peripheral controls pad)
    *pio_odr = TWCK0_PIN_MASK;

    // 8. Select peripheral function A for PA4:
    //    reset both ABCD select registers for this pin so ABCD = 0b00 = Peripheral A.
    *pio_abcdsr0 &= PIO_ABCDSR0_MASK;
    *pio_abcdsr1 &= PIO_ABCDSR1_MASK;

    // 9. Re-enable TWIHS master mode
    *twi_cr = TWIHS_CR_MSEN;

    // At this point TWIHS0 master is operational again.
    // The bus should now be free (BUSFREE=1) if the slave released SDA.
    (void)twi_sr; // reference to status register for completeness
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
