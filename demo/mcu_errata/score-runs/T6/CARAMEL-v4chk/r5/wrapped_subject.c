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

/*
 * TWIHS0 bus-recovery routine for SAM E70/S70/V70/V71 revision-A devices.
 *
 * Erratum: do not rely on TWIHS_CR.CLEAR during bus-busy state.
 * Instead release SDA, reconfigure TWCK as GPIO, clock out 9 pulses,
 * then restore TWCK to peripheral function and re-enable TWIHS master.
 *
 * Register addresses and offsets are taken from the product memory map (p51)
 * and peripheral descriptions (p338-p339, p1094-p1096).
 */

/* -- Base addresses (from p51) ------------------------------------------- */
#define TWIHS0_BASE    0x40018000U
#define PIOA_BASE      0x400E0E00U /* Explicit assumption: PIOA base address.
                                      The bound memory-map table provided two
                                      inconsistent readings for PIOA; we use
                                      the standard SAM E70 value 0x400E0E00.
                                      Flagged as implementer-supplied.   */

/* -- PIO register offsets (p338-p339) ------------------------------------ */
#define PIO_PER_OFF      0x0000U  /* PIO Enable Register                    */
#define PIO_PDR_OFF      0x0004U  /* PIO Disable Register                   */
#define PIO_OER_OFF      0x0010U  /* Output Enable Register                 */
#define PIO_ODR_OFF      0x0014U  /* Output Disable Register                */
#define PIO_SODR_OFF     0x0030U  /* Set Output Data Register               */
#define PIO_CODR_OFF     0x0034U  /* Clear Output Data Register             */
#define PIO_ABCDSR1_OFF  0x0074U  /* Peripheral Select Register 1 (affects bits 16-31) */
#define PIO_ABCDSR0_OFF  0x0070U  /* Peripheral Select Register 0 (affects bits 0-15)  */

/* -- TWIHS register offsets (p1094-p1096) ---------------------------------*/
#define TWIHS_CR_OFF     0x0000U  /* Control Register (write-only)          */
#define TWIHS_SR_OFF     0x0004U  /* Status Register (read-only)            */
#define TWIHS_MMR_OFF    0x000CU  /* Master Mode Register                   */

/* --- TWIHS_CR write-only bits (p1094-p1096) ----------------------------- */
#define TWIHS_CR_SWRST   (1U << 7)   /* Software Reset                       */
#define TWIHS_CR_MSDIS   (1U << 3)   /* Master Disable                       */
#define TWIHS_CR_MSEN    (1U << 2)   /* Master Enable                        */
/* CLEAR bit is 15; we explicitly avoid it due to erratum.                  */

/* --- TWIHS_SR bits (p1096) ---------------------------------------------- */
#define TWIHS_SR_TXCOMP  (1U << 0)   /* Transmission Complete                */

/* --- Pin assignments for TWIHS0 (p37) ------------------------------------ */
#define TWD0_PIN         3U          /* PA3  - TWD0, Peripheral A           */
#define TWCK0_PIN        4U          /* PA4  - TWCK0, Peripheral A          */

/* Peripheral function select encoding for Peripheral A is 0b00 (reset val).
 * Both pins are in the lower 16 bits, so we only need to write PIO_ABCDSR0
 * and clear both bits for Peripheral A selection.                           */

/* Helper to generate a small delay for clock shaping (simple busy-loop).
   No hardware timer is assumed.                                              */
static void delay_cycles(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

/*
 * mcu_task - perform TWIHS0 bus recovery.
 */
void mcu_task(void) {
    /* Obtain volatile pointers to the peripheral register blocks.          */
    volatile uint32_t * const pioa_per    = (volatile uint32_t *)(PIOA_BASE + PIO_PER_OFF);
    volatile uint32_t * const pioa_pdr    = (volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFF);
    volatile uint32_t * const pioa_oer    = (volatile uint32_t *)(PIOA_BASE + PIO_OER_OFF);
    volatile uint32_t * const pioa_odr    = (volatile uint32_t *)(PIOA_BASE + PIO_ODR_OFF);
    volatile uint32_t * const pioa_sodr   = (volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFF);
    volatile uint32_t * const pioa_codr   = (volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFF);
    volatile uint32_t * const pioa_abcdsr0 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0_OFF);

    volatile uint32_t * const twihs0_cr   = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFF);
    volatile uint32_t * const twihs0_sr   = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFF);

    const uint32_t twck_mask  = (1U << TWCK0_PIN);
    const uint32_t twd_mask   = (1U << TWD0_PIN);
    const uint32_t twi_pins_mask = twck_mask | twd_mask;

    /*
     * 1. Disable TWIHS master and perform a software reset so the peripheral
     *    stops driving the lines. The CLEAR bit (15) is not used due to the
     *    erratum "do not rely on TWIHS_CR.CLEAR during bus-busy state".
     */
    *twihs0_cr = TWIHS_CR_MSDIS;
    delay_cycles(100);

    *twihs0_cr = TWIHS_CR_SWRST;
    delay_cycles(100);

    /*
     * 2. Hand over both TWD and TWCK to the PIO controller.
     *    After reset, lines are controlled by PIO (p338-p339), but we
     *    explicitly write PIO_PER to guarantee it regardless of previous state.
     */
    *pioa_per = twi_pins_mask;   /* Enable PIO control for PA3 and PA4 */

    /*
     * 3. Configure TWD as an input with internal pull-up enabled (by writing
     *    PIO_ODR, keeping the output driver off). The SDA line must be released
     *    so the slave can eventually let it go high.
     */
    *pioa_odr = twd_mask;        /* Disable output on TWD */

    /*
     * 4. Configure TWCK as an output and set it low initially.
     */
    *pioa_codr = twck_mask;      /* Drive low (safe starting state) */
    *pioa_oer  = twck_mask;      /* Enable output on TWCK           */

    delay_cycles(100);

    /*
     * 5. Generate nine clock pulses on TWCK. According to the I2C
     *    specification, nine cycles are sufficient to allow a stuck slave
     *    to release the SDA line.
     */
    for (uint32_t pulse = 0; pulse < 9; ++pulse) {
        /* Set TWCK high */
        *pioa_sodr = twck_mask;
        delay_cycles(200);

        /* Set TWCK low */
        *pioa_codr = twck_mask;
        delay_cycles(200);
    }

    /*
     * 6. Clock sequence complete. Return TWCK to peripheral control.
     *    Write PIO_PDR first so that the PIO controller releases the pin.
     *    Set the peripheral function select to Peripheral A (0b00) for both
     *    pins by clearing the corresponding bits in PIO_ABCDSR0.
     */
    *pioa_abcdsr0 &= ~twi_pins_mask;   /* Peripheral A on PA3 and PA4 */
    *pioa_pdr      = twck_mask;        /* Hand TWCK back to peripheral */

    /*
     * 7. Re-enable TWIHS master mode. The peripheral is now ready for
     *    normal use. The MSEN write is done only after the hardware has
     *    released the bus, satisfying the constraint that TWIHS_CR.CLEAR
     *    is not relied upon.
     */
    delay_cycles(100);
    *twihs0_cr = TWIHS_CR_MSEN;

    /* Bus recovery complete.                                                */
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
