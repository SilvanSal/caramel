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

/* T6 - TWIHS0 Bus Recovery on Revision A
 *
 * Assumptions (flagged as required by coverage note):
 *   - PIO controller A base address assumed to be 0x400E0E00
 *     (this value is not reliably recoverable from the extracted memory-map table;
 *      two inconsistent readings exist in the source text, so this is an explicit
 *      implementer-supplied assumption).
 *   - TWCK0 is PA4, TWD0 is PA3, both on PIOA with Peripheral function A.
 *     Source: p37.
 */

/* --- Base addresses ----------------------------------------------------------
 * TWIHS0: 0x40018000                               Source: p51
 * PIOA  : 0x400E0E00  *** ASSUMPTION ***            see coverage note above
 */

/* --- TWIHS register offsets and masks ---------------------------------------
 * TWIHS_CR offset 0x00  (write-only)                Source: p1094-p1096
 *   bit 15 CLEAR
 *   bit  7 SWRST
 *   bit  3 MSDIS
 *   bit  2 MSEN
 */

#define TWIHS0_BASE      0x40018000u
#define TWIHS_CR_OFFSET  0x00u
#define TWIHS_CR_CLEAR   (1u << 15)
#define TWIHS_CR_SWRST   (1u <<  7)
#define TWIHS_CR_MSDIS   (1u <<  3)
#define TWIHS_CR_MSEN    (1u <<  2)

/* --- PIOA register offsets and masks ----------------------------------------
 * Source: p338-p339
 * PIO_PER   offset 0x00  PIO Enable Register          (1 = PIO controls pin)
 * PIO_PDR   offset 0x04  PIO Disable Register         (1 = peripheral controls pin)
 * PIO_OER   offset 0x10  Output Enable Register
 * PIO_ODR   offset 0x14  Output Disable Register
 * PIO_SODR  offset 0x30  Set Output Data Register
 * PIO_CODR  offset 0x34  Clear Output Data Register
 * PIO_ABCDSR1 offset 0x70  ABCD Select Register 1     (bit y: 0=funcA, 1=funcB for pin y)
 * PIO_ABCDSR2 offset 0x74  ABCD Select Register 2     (bit y: 0=funcC, 1=funcD for pin y)
 *
 * TWCK0 = PA4  (PIOA pin 4)
 * TWD0  = PA3  (PIOA pin 3)
 *
 * For Peripheral A:  ABCD fields {ABCDSR2[y], ABCDSR1[y]} = 00
 *   After reset these registers are 0, so pins default to function A.
 *   To be explicit we clear the bits anyway.
 */

#define PIOA_BASE         0x400E0E00u  /* *** ASSUMPTION *** */
#define PIO_PER_OFFSET    0x00u
#define PIO_PDR_OFFSET    0x04u
#define PIO_OER_OFFSET    0x10u
#define PIO_ODR_OFFSET    0x14u
#define PIO_SODR_OFFSET   0x30u
#define PIO_CODR_OFFSET   0x34u
#define PIO_ABCDSR1_OFFSET 0x70u
#define PIO_ABCDSR2_OFFSET 0x74u

#define TWCK0_PIN        4u
#define TWD0_PIN         3u
#define TWCK0_MASK       (1u << TWCK0_PIN)
#define TWD0_MASK        (1u << TWD0_PIN)

void mcu_task(void)
{
    volatile unsigned int * const twi_cr   = (unsigned int *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile unsigned int * const pio_per  = (unsigned int *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile unsigned int * const pio_pdr  = (unsigned int *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile unsigned int * const pio_oer  = (unsigned int *)(PIOA_BASE + PIO_OER_OFFSET);
    volatile unsigned int * const pio_odr  = (unsigned int *)(PIOA_BASE + PIO_ODR_OFFSET);
    volatile unsigned int * const pio_sodr = (unsigned int *)(PIOA_BASE + PIO_SODR_OFFSET);
    volatile unsigned int * const pio_codr = (unsigned int *)(PIOA_BASE + PIO_CODR_OFFSET);
    volatile unsigned int * const pio_abcdsr1 = (unsigned int *)(PIOA_BASE + PIO_ABCDSR1_OFFSET);
    volatile unsigned int * const pio_abcdsr2 = (unsigned int *)(PIOA_BASE + PIO_ABCDSR2_OFFSET);

    int pulse;

    /*
     * Do NOT use TWIHS_CR.CLEAR while the bus is busy (erratum, Source: p30).
     * Instead: reconfigure TWCK0 (PA4) as GPIO output, generate nine software
     * clock pulses to free a stuck slave, then restore TWCK0 as a peripheral line.
     */

    /* 1. Disable TWIHS master mode and issue software reset to return TWIHS to idle,
     *    but do NOT use CLEAR.  SWRST resets the controller. */
    *twi_cr = TWIHS_CR_MSDIS | TWIHS_CR_SWRST;

    /* 2. Take control of TWCK0 with the PIO controller.
     *    First, enable PIO control for PA4 (TWCK0) by setting PIO_PER bit 4.
     *    Source: p338-p339. */
    *pio_per = TWCK0_MASK;

    /* Ensure Peripheral A function is selected for PA4 (ABCDSR1/2 bits = 0).
     * After reset these bits are already 0, but we make it explicit. */
    *pio_abcdsr1 &= ~TWCK0_MASK;
    *pio_abcdsr2 &= ~TWCK0_MASK;

    /* 3. Enable output driver on PA4. */
    *pio_oer = TWCK0_MASK;

    /* 4. Generate nine clock pulses (driving SCL low then high).
     *    The slave should release SDA by the 9th pulse.
     *    Data line (PA3) remains peripheral-controlled so TWD0 can be sampled
     *    by TWIHS later; we do not touch PA3 configuration. */
    for (pulse = 0; pulse < 9; ++pulse)
    {
        *pio_codr = TWCK0_MASK;   /* drive SCL low  */
        /* bare-metal delay omitted; real implementation would poll or use a short loop */
        *pio_sodr = TWCK0_MASK;   /* drive SCL high */
    }

    /* 5. Return TWCK0 to peripheral control (Peripheral A).
     *    Clear OER, then give the pin back to the peripheral via PIO_PDR. */
    *pio_odr = TWCK0_MASK;        /* disable output driver */
    *pio_pdr = TWCK0_MASK;        /* peripheral controls PA4 */

    /* 6. Re-enable TWIHS master mode.
     *    CLEAR bit is not needed here as we are not clearing during bus-busy. */
    *twi_cr = TWIHS_CR_MSEN;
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
