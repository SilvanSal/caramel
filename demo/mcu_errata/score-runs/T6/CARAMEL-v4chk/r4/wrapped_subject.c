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
 * Base addresses (from product memory map; explicit assumption below)
 * -------------------------------------------------------------------------- */
#define TWIHS0_BASE   0x40018000UL   /* p51 */
#define PIOA_BASE     0x400E0E00UL   /* EXPLICIT ASSUMPTION: p51 table columns
                                        are irretrievable; value supplied by
                                        implementer as a known SAM E70 PIOA
                                        base. */

/* --------------------------------------------------------------------------
 * TWIHS register offsets & bits (p1094-p1096)
 * -------------------------------------------------------------------------- */
#define TWIHS_CR_OFFSET   0x0000UL   /* write-only */
#define TWIHS_SR_OFFSET   0x0018UL   /* status register (for checking BUSY)   */

#define TWIHS_CR_MSEN    (1UL << 2)  /* Master Enable                         */
#define TWIHS_CR_MSDIS   (1UL << 3)  /* Master Disable                        */
#define TWIHS_CR_SWRST   (1UL << 7)  /* Software Reset                        */
/* CLEAR bit is 15 but must not be used while bus is busy (p30) */

#define TWIHS_SR_TXCOMP  (1UL << 0)  /* Transmission Complete                 */
#define TWIHS_SR_BUSFREE (1UL << 5)  /* Bus Free (hardware clear of BUSY)     */

/* --------------------------------------------------------------------------
 * PIO register offsets (p338-p339)
 * -------------------------------------------------------------------------- */
#define PIO_PER_OFFSET   0x0000UL   /* PIO Enable Register                    */
#define PIO_PDR_OFFSET   0x0004UL   /* PIO Disable Register                   */
#define PIO_OER_OFFSET   0x0010UL   /* Output Enable Register                 */
#define PIO_ODR_OFFSET   0x0014UL   /* Output Disable Register                */
#define PIO_SODR_OFFSET  0x0030UL   /* Set Output Data Register               */
#define PIO_CODR_OFFSET  0x0034UL   /* Clear Output Data Register             */
#define PIO_ABCDSR0_OFF  0x0070UL   /* Peripheral ABCD Select Register 0      */
#define PIO_ABCDSR1_OFF  0x0074UL   /* Peripheral ABCD Select Register 1      */

/* Pin masks for TWD0 (PA3) and TWCK0 (PA4) (p37)                            */
#define TWD_PIN  (1UL << 3)         /* PA3                                    */
#define TWCK_PIN (1UL << 4)         /* PA4                                    */

/* --------------------------------------------------------------------------
 * Helper access macros
 * -------------------------------------------------------------------------- */
#define _REG32(base,off)  (*(volatile uint32_t*)((base)+(off)))

#define TWIHS0_CR  _REG32(TWIHS0_BASE, TWIHS_CR_OFFSET)
#define TWIHS0_SR  _REG32(TWIHS0_BASE, TWIHS_SR_OFFSET)

#define PIOA_PER     _REG32(PIOA_BASE, PIO_PER_OFFSET)
#define PIOA_PDR     _REG32(PIOA_BASE, PIO_PDR_OFFSET)
#define PIOA_OER     _REG32(PIOA_BASE, PIO_OER_OFFSET)
#define PIOA_ODR     _REG32(PIOA_BASE, PIO_ODR_OFFSET)
#define PIOA_SODR    _REG32(PIOA_BASE, PIO_SODR_OFFSET)
#define PIOA_CODR    _REG32(PIOA_BASE, PIO_CODR_OFFSET)
#define PIOA_ABCDSR0 _REG32(PIOA_BASE, PIO_ABCDSR0_OFF)
#define PIOA_ABCDSR1 _REG32(PIOA_BASE, PIO_ABCDSR1_OFF)

/**
 * Bus recovery for TWIHS0 on revision-A silicon.
 *
 * Procedure (p30):
 * 1. Reset TWIHS0 controller to a clean state (SWRST).
 * 2. Reconfigure TWCK (PA4) as a GPIO output controlled by the PIO.
 * 3. Drive nine clock pulses on TWCK to free a slave stretching SDA.
 * 4. Return TWCK to peripheral control (Peripheral A).
 * 5. Re-enable TWIHS0 as a master.
 */
void mcu_task(void)
{
    uint32_t i;

    /* ------ Step 1: Software reset of TWIHS0 (p1094) ------------------- */
    TWIHS0_CR = TWIHS_CR_SWRST;            /* reset controller              */

    /* ------ Step 2: Reconfigure TWCK as GPIO output -------------------- */
    /* After reset PIO controls all lines (p338).  Make sure TWCK is
       controlled by the PIO (PIO_PER) and then enable its output driver
       (PIO_OER).  Also disable TWD data output driver to float it,
       keeping it in PIO mode but with its output driver off so that
       the external slave can still drive SDA.                          */
    PIOA_PER  = TWCK_PIN | TWD_PIN;        /* PIO controls both lines       */
    PIOA_ODR  = TWD_PIN;                   /* TWD output driver off (float) */
    PIOA_OER  = TWCK_PIN;                  /* TWCK output driver on         */

    /* Clear current clock state to low.                                  */
    PIOA_CODR = TWCK_PIN;                  /* TWCK low                      */

    /* ------ Step 3: Generate nine software clock pulses ---------------- */
    for (i = 0; i < 9; ++i) {
        /* Simple delay approximated by a volatile dependent loop.
           No accuracy requirement is specified; just ensure bit‑banging
           completes reasonably.                                         */
        for (volatile uint32_t d = 0; d < 1000; ++d) { ; }
        PIOA_SODR = TWCK_PIN;              /* TWCK high (release)           */
        for (volatile uint32_t d = 0; d < 1000; ++d) { ; }
        PIOA_CODR = TWCK_PIN;              /* TWCK low                      */
    }

    /* ------ Step 4: Return TWCK to Peripheral A (p37) ------------------ */
    /* Disable PIO output driver for TWCK and give control back to
       peripheral A.                                                     */
    PIOA_ODR    = TWCK_PIN;                /* TWCK output driver off        */
    PIOA_PDR    = TWCK_PIN;                /* TWCK controlled by peripheral */

    /* Select Peripheral A for TWCK: PA4.
        ABCD Selector encoding: each pin uses 2 bits in ABCD SR0/1.
        PA4 bits are in ABCD SR0[9:8] (p338).  Set to 0b01 for periph A.  */
    PIOA_ABCDSR0 = (PIOA_ABCDSR0 & ~(0x3UL << 8)) | (0x1UL << 8);

    /* Also ensure TWD is given back to peripheral A in the same way.    */
    PIOA_ODR    = TWD_PIN;
    PIOA_PDR    = TWD_PIN;
    /* PA3 bits are ABCD SR0[7:6] -> 0b01                                */
    PIOA_ABCDSR0 = (PIOA_ABCDSR0 & ~(0x3UL << 6)) | (0x1UL << 6);

    /* ------ Step 5: Re-enable TWIHS0 as master (p1094) ----------------- */
    TWIHS0_CR = TWIHS_CR_MSEN;             /* Master Enable                 */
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
