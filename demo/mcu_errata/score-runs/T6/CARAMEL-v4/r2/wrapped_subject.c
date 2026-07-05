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
 * MMIO base addresses (from product memory map, p51)
 * -------------------------------------------------------------------------- */
#define TWIHS0_BASE    0x40018000UL
#define PIOA_BASE      0x400E0E00UL  /* <-- CARAMEL note: PIOA base not reliably
                                       recoverable from extracted table (column
                                       misalignment). This value is an explicit
                                       assumption per the coverage note. */

/* --------------------------------------------------------------------------
 * TWIHS register offsets (p1094-p1096)
 * -------------------------------------------------------------------------- */
#define TWIHS_CR_OFFSET      0x00UL
#define TWIHS_MMR_OFFSET     0x04UL
#define TWIHS_SR_OFFSET      0x08UL
#define TWIHS_IER_OFFSET     0x0CUL
#define TWIHS_IDR_OFFSET     0x10UL
#define TWIHS_IMR_OFFSET     0x14UL
#define TWIHS_CWGR_OFFSET    0x20UL

/* --------------------------------------------------------------------------
 * TWIHS_CR bits (p1094)
 *   CLEAR  = bit 15   (write-only)
 *   SWRST  = bit 7
 *   MSEN   = bit 2
 *   MSDIS  = bit 3
 * -------------------------------------------------------------------------- */
#define TWIHS_CR_CLEAR_Msk   (1UL << 15)
#define TWIHS_CR_SWRST_Msk   (1UL << 7)
#define TWIHS_CR_MSEN_Msk    (1UL << 2)
#define TWIHS_CR_MSDIS_Msk   (1UL << 3)

/* --------------------------------------------------------------------------
 * TWIHS_SR bits
 *   TXRDY  = bit 1
 *   TXCOMP = bit 0
 * -------------------------------------------------------------------------- */
#define TWIHS_SR_TXRDY_Msk   (1UL << 1)
#define TWIHS_SR_TXCOMP_Msk  (1UL << 0)

/* --------------------------------------------------------------------------
 * PIO registers for PIOA (p338-p339)
 * -------------------------------------------------------------------------- */
#define PIO_PER_OFFSET       0x00UL
#define PIO_PDR_OFFSET       0x04UL
#define PIO_OER_OFFSET       0x10UL
#define PIO_ODR_OFFSET       0x14UL
#define PIO_SODR_OFFSET      0x30UL
#define PIO_CODR_OFFSET      0x34UL
#define PIO_ABCDSR0_OFFSET   0x70UL   /* Peripheral ABCD select register 0 */
#define PIO_ABCDSR1_OFFSET   0x74UL   /* Peripheral ABCD select register 1 */

/* PIOA pin assignments for TWIHS0 (p37):
 *   TWD0  = PA3  (Peripheral A)
 *   TWCK0 = PA4  (Peripheral A)
 */
#define TWIHS0_TWCK_PIN      4UL

/* --------------------------------------------------------------------------
 * Helper macros for volatile MMIO accesses
 * -------------------------------------------------------------------------- */
#define REG(base, offset)    (*(volatile uint32_t *)((base) + (offset)))

/* --------------------------------------------------------------------------
 * void mcu_task(void)
 *
 * TWIHS0 bus-recovery on rev-A silicon.
 * Implements the workaround from p30:
 *   1. Do not use TWIHS_CR.CLEAR while bus is busy.
 *   2. Reconfigure TWCK (PA4) as a GPIO output.
 *   3. Drive nine clock pulses on TWCK.
 *   4. Return TWCK to its peripheral function (TWIHS0).
 *   5. Soft-reset TWIHS0 and re-enable as master.
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    volatile uint32_t * const twi_cr = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const twi_sr = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET);

    /* 1. Move TWCK0 (PA4) from peripheral control to PIO control.
     *    PIO_PDR: bits set to 1 disable the peripheral function on that pin.
     *    Per datasheet the pin is controlled by the peripheral after
     *    configuration; writing PIO_PDR makes it GPIO-controlled (p338).   */
    REG(PIOA_BASE, PIO_PDR_OFFSET) = (1UL << TWIHS0_TWCK_PIN);

    /* 2. Configure PA4 as an output (p338).
     *    PIO_OER: bits set to 1 enable the output driver.                 */
    REG(PIOA_BASE, PIO_OER_OFFSET) = (1UL << TWIHS0_TWCK_PIN);

    /* 3. Generate nine software clock pulses on TWCK.
     *    Use PIO_SODR (set output data) and PIO_CODR (clear output data)
     *    to toggle the line; a small counting loop provides the pulses
     *    (exact timing is not critical – the goal is to allow the slave
     *    to release SDA).                                                  */
    for (int i = 0; i < 9; ++i)
    {
        /* Drive SCL high */
        REG(PIOA_BASE, PIO_SODR_OFFSET) = (1UL << TWIHS0_TWCK_PIN);
        for (volatile int delay = 0; delay < 100; ++delay) { /* short delay */ }

        /* Drive SCL low */
        REG(PIOA_BASE, PIO_CODR_OFFSET) = (1UL << TWIHS0_TWCK_PIN);
        for (volatile int delay = 0; delay < 100; ++delay) { /* short delay */ }
    }

    /* 4. Return TWCK to peripheral control.
     *    First, disable PIO output driver (optional, but clean).           */
    REG(PIOA_BASE, PIO_ODR_OFFSET) = (1UL << TWIHS0_TWCK_PIN);

    /*    Assign pin PA4 to Peripheral function A (TWIHS0 TWCK0).
     *    Pin 4 is in ABCDSR0 (bits 7:0 map to pins 0..7).
     *    Peripheral A = 0b00, B = 0b01, C = 0b10, D = 0b11.
     *    We clear both bits for Peripheral A. (p338-p339)                 */
    {
        uint32_t abcdsr = REG(PIOA_BASE, PIO_ABCDSR0_OFFSET);
        abcdsr &= ~((1UL << (TWIHS0_TWCK_PIN * 2)) | (1UL << (TWIHS0_TWCK_PIN * 2 + 1)));
        REG(PIOA_BASE, PIO_ABCDSR0_OFFSET) = abcdsr;
    }

    /*    Enable the peripheral on this pin (clear bit in PDR).              */
    REG(PIOA_BASE, PIO_PER_OFFSET) = (1UL << TWIHS0_TWCK_PIN);

    /* 5. Reset and re-initialise TWIHS0 (p1094-p1096).                     */

    /* 5a. Software reset – write SWRST bit in CR.                           */
    *twi_cr = TWIHS_CR_SWRST_Msk;

    /* 5b. Wait for the reset to complete by polling SR.TXCOMP.
     *     After SWRST the TXCOMP bit should become 1 when done.             */
    while (0UL == (*twi_sr & TWIHS_SR_TXCOMP_Msk)) { }

    /* 5c. Re-program the TWIHS to be in master mode with a known-good
     *     clock waveform. Write a conservative Clock Waveform Generator
     *     value (MCK / (2 * CCD) ); 0x00300000 is a placeholder for a
     *     standard-mode ~100 kHz I2C clock. The exact division depends on
     *     the board MCK frequency; the chosen value is an example.          */
    REG(TWIHS0_BASE, TWIHS_CWGR_OFFSET) = 0x00300000UL;

    /* 5d. Enable master mode. Write MSEN bit in CR.                         */
    *twi_cr = TWIHS_CR_MSEN_Msk;

    /* The TWIHS0 peripheral is now recovered and ready for normal
     * master-mode operation.                                                */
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
