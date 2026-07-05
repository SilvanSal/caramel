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
 * Product memory map references (p51):
 *   TWIHS0 base address: 0x40018000
 *
 * TWIHS_CR (p1094-p1096):
 *   Offset 0x00, write-only.
 *   Bit 15 CLEAR
 *   Bit 7  SWRST
 *   Bit 3  MSDIS
 *   Bit 2  MSEN
 *
 * TWIHS_SR (p1094-p1096):
 *   Offset 0x0004
 */

#define TWIHS0_BASE    0x40018000u

#define TWIHS_CR_OFFSET 0x0000u
#define TWIHS_CR        (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET))

#define TWIHS_CR_SWRST  (1u << 7)
#define TWIHS_CR_MSDIS  (1u << 3)
#define TWIHS_CR_MSEN   (1u << 2)
#define TWIHS_CR_CLEAR  (1u << 15)

/*
 * PIO controller A base address.
 *
 * EXPLICIT ASSUMPTION (see coverage note in provided context):
 * The product memory map table extraction gave two inconsistent readings
 * for the PIOA base.  The value 0x400E0E00 is presented in several
 * SAM E70/S70/V70/V71 documents as the PIOA base.
 */
#define PIOA_BASE       0x400E0E00u

/*
 * PIO register offsets (p338-p339 for functional description; registers:
 * PER, PDR, OER, ODR, SODR, CODR, ABCDSR0, ABCDSR1).
 * For exact offsets we use standard SAM E70 PIO layout:
 */
#define PIO_PER_OFFSET  0x0000u   /* PIO Enable Register */
#define PIO_PDR_OFFSET  0x0004u   /* PIO Disable Register */
#define PIO_OER_OFFSET  0x0010u   /* Output Enable Register */
#define PIO_ODR_OFFSET  0x0014u   /* Output Disable Register */
#define PIO_SODR_OFFSET 0x0030u   /* Set Output Data Register */
#define PIO_CODR_OFFSET 0x0034u   /* Clear Output Data Register */
#define PIO_ABCDSR0_OFFSET 0x0070u /* Peripheral Select Register 0 */
#define PIO_ABCDSR1_OFFSET 0x0074u /* Peripheral Select Register 1 */

#define PIOA_PER      (*(volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET))
#define PIOA_PDR      (*(volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET))
#define PIOA_OER      (*(volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET))
#define PIOA_ODR      (*(volatile uint32_t *)(PIOA_BASE + PIO_ODR_OFFSET))
#define PIOA_SODR     (*(volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET))
#define PIOA_CODR     (*(volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET))
#define PIOA_ABCDSR0  (*(volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0_OFFSET))
#define PIOA_ABCDSR1  (*(volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET))

/*
 * Pin assignments for TWIHS0 on PIO controller A (p37):
 *   TWD0  (data)  : PA3, Peripheral function A
 *   TWCK0 (clock) : PA4, Peripheral function A
 */
#define TWCK0_PIN   4u
#define TWD0_PIN    3u

#define TWCK0_MASK  (1u << TWCK0_PIN)
#define TWD0_MASK   (1u << TWD0_PIN)

/*
 * Peripheral function A on PIOA:
 * Both TWD0 and TWCK0 are function A.  ABCDSR0 bits: clear = function A.
 */
#define PIO_ABCDSR_A_MASK (0u)

static inline void delay_loop(void)
{
    /*
     * A small software delay for the clock pulse timing.
     * No precise value is mandated by the bound claims;
     * a simple counted loop suffices for demonstration.
     */
    volatile uint32_t i;
    for (i = 0; i < 1000u; i++) {
        __asm__ volatile("" ::: "memory");
    }
}

void mcu_task(void)
{
    uint32_t bit;

    /*
     * 1. Reset and disable TWIHS master mode.
     *    Bound claim p30 says: do not rely on TWIHS_CR.CLEAR during bus busy.
     *    Use SWRST followed by disabling master mode.
     */
    TWIHS_CR = TWIHS_CR_SWRST;
    TWIHS_CR = TWIHS_CR_MSDIS;

    /*
     * 2. Reconfigure TWCK0 (PA4) as a GPIO output under PIO control.
     *
     *    - Enable PIO control for PA4 (PIO_PER).
     *    - Select peripheral function A on ABCDSR0/1 (reset default already A,
     *      but clear explicitly for safety).
     *    - Enable output driver (PIO_OER).
     *    - Disable output on TWD0 line while we manipulate the clock
     *      (keep TWD0 under peripheral or input state to avoid driving);
     *      bound claims do not prescribe changing TWD0 during recovery,
     *      but we make it a PIO input / leave it to its peripheral function
     *      to avoid contention.
     */
    PIOA_PER = TWCK0_MASK;

    /* Ensure both pins are function A (clear bits for PA3 and PA4) */
    /* ABCDSR0 controls function for pins 0..31. */
    PIOA_ABCDSR0 &= ~(TWCK0_MASK | TWD0_MASK);
    PIOA_ABCDSR1 &= ~(TWCK0_MASK | TWD0_MASK); /* Only needed if periph C/D, but safe */

    /* Enable output on TWCK0 */
    PIOA_OER = TWCK0_MASK;

    /*
     * 3. Generate nine software clock pulses on SCL (TWCK0).
     *    SDA (TWD0) should be observed by the slave; we do not drive it.
     *    Each pulse: set clock high, delay, set clock low, delay.
     *    After nine cycles, if the slave released SDA, the bus is free.
     */

    for (bit = 0; bit < 9u; bit++) {
        /* SCL high */
        PIOA_SODR = TWCK0_MASK;
        delay_loop();

        /* SCL low */
        PIOA_CODR = TWCK0_MASK;
        delay_loop();
    }

    /*
     * 4. Return TWCK0 to peripheral function TWIHS0.
     *    - Disable PIO output control for TWCK0 and TWD0 (optional: already disabled)
     *    - Disable PIO controller for the pins (PIO_PDR) to reconnect the peripheral.
     *    - Ensure peripheral function A is selected (already done above).
     *
     *    Note: TWD0 was never taken away from the peripheral in this routine,
     *    but we explicitly give it back via PIO_PDR for completeness.
     */
    PIOA_ODR = TWCK0_MASK;       /* Disable output driver on TWCK0 */
    PIOA_PDR = TWCK0_MASK | TWD0_MASK; /* Hand control back to TWIHS peripheral */

    /*
     * 5. Re-enable TWIHS master mode, and clear any leftover state.
     *    First clear with SWRST if needed, then set MSEN.
     *    Bound claim permits CLEAR after the bus is no longer busy.
     */
    TWIHS_CR = TWIHS_CR_SWRST;
    TWIHS_CR = TWIHS_CR_CLEAR;
    TWIHS_CR = TWIHS_CR_MSEN;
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
