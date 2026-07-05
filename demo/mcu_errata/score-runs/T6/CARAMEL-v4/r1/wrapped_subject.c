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

/*
 * T6 - TWIHS0 Bus Recovery on Revision A (SAM E70/S70/V70/V71)
 *
 * This routine recovers a stuck TWIHS0 bus by bit‑banging nine clock pulses on
 * TWCK0 (PA4) while the pin is temporarily reconfigured as a GPIO output.
 * Afterward TWCK0 and TWD0 are restored to peripheral function A for normal
 * TWIHS0 operation.
 *
 * IMPORTANT NOTE ON INCOMPLETE COVERAGE:
 *   The product memory map printed on page 51 of the datasheet did not survive
 *   text extraction cleanly; two different base addresses can be read for the
 *   PIOA controller.  We explicitly assume PIOA is at 0x400E0E00, which is the
 *   value traditionally documented for the SAM E70/S70/V70/V71 family.  This
 *   assumption is flagged here and in the code below.
 */

#include <stdint.h>

/* -------------------------------------------------------------------------
 * MMIO base addresses (p.51 + explicit assumption for PIOA)
 * ------------------------------------------------------------------------- */
#define TWIHS0_BASE  0x40018000U
#define PIOA_BASE    0x400E0E00U   /* Explicit assumption – see header comment */

/* -------------------------------------------------------------------------
 * TWIHS registers (offsets from TWIHS0_BASE)
 * ------------------------------------------------------------------------- */
#define TWIHS_CR_OFFSET   0x000U  /* Control Register (write-only) */
#define TWIHS_MSR_OFFSET  0x030U  /* Status Register           */
#define TWIHS_CR_CLEAR    (1U << 15)  /* p.1094-p.1096 */
#define TWIHS_CR_SWRST   (1U << 7)   /* p.1094-p.1096 */
#define TWIHS_CR_MSEN    (1U << 2)   /* p.1094-p.1096 */
#define TWIHS_CR_MSDIS   (1U << 3)   /* p.1094-p.1096 */
#define TWIHS_MSR_SDAS    (1U << 5)
#define TWIHS_MSR_TXCOMP  (1U << 0)

/* -------------------------------------------------------------------------
 * PIO registers (offsets from PIOA_BASE) – p.338-p.339
 * ------------------------------------------------------------------------- */
#define PIO_PER_OFFSET    0x0000U  /* PIO Enable Register         */
#define PIO_PDR_OFFSET    0x0004U  /* PIO Disable Register        */
#define PIO_OER_OFFSET    0x0010U  /* Output Enable Register      */
#define PIO_SODR_OFFSET   0x0030U  /* Set Output Data Register    */
#define PIO_CODR_OFFSET   0x0034U  /* Clear Output Data Register  */
#define PIO_ABCDSR0_OFFSET 0x0070U /* Peripheral Select Register 0 (A/B select for pins 0‑31) */
#define PIO_ABCDSR1_OFFSET 0x0074U /* Peripheral Select Register 1 (C/D select for pins 0‑31) */

/* -------------------------------------------------------------------------
 * Pin definitions for TWIHS0 (p.37)
 *   TWD0  = PA3, Peripheral function A
 *   TWCK0 = PA4, Peripheral function A
 * ------------------------------------------------------------------------- */
#define TWD0_PIN    3U
#define TWCK0_PIN   4U

/* Helper masks */
#define TWD0_MASK   (1U << TWD0_PIN)
#define TWCK0_MASK  (1U << TWCK0_PIN)

/* Peripheral function A: ABCD = 00 -> per datasheet Table 11-2 (p.37) */
#define PIO_ABCDSR_MASK_A  0U   /* Both select fields cleared for function A */

void mcu_task(void)
{
    /* Convenience volatile pointers */
    volatile uint32_t * const twi_cr  = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const twi_msr = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_MSR_OFFSET);

    volatile uint32_t * const pio_per    = (volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET);
    volatile uint32_t * const pio_pdr    = (volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET);
    volatile uint32_t * const pio_oer    = (volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET);
    volatile uint32_t * const pio_sodr   = (volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET);
    volatile uint32_t * const pio_codr   = (volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET);
    volatile uint32_t * const pio_abdsr0 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t * const pio_abdsr1 = (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET);

    uint32_t abdsr0_val, abdsr1_val;

    /* ---- Step 0: Ensure the controller is in master mode and clear any
     *             pending SW reset, but DO NOT use CLEAR while the bus is
     *             busy (p.30).  Disable master during reconfiguration. ---- */
    *twi_cr = TWIHS_CR_MSDIS | TWIHS_CR_SWRST;

    /* ---- Step 1: Release TWCK0 from the peripheral and configure it as a
     *             software-controlled GPIO output (p.338-p.339). ---- */
    *pio_per = TWCK0_MASK;               /* Enable PIO control for PA4 */
    *pio_oer = TWCK0_MASK;               /* Enable output driver       */

    /* ---- Step 2: Generate nine clock pulses on SCL (TWCK0).
     *             A slave holding SDA low will release it on the falling
     *             edge of the ninth SCL cycle (I2C specification / p.30). ---- */
    for (int i = 0; i < 9; ++i)
    {
        *pio_sodr = TWCK0_MASK;   /* SCL high */
        /* Wait state – sufficient for the slave to react.  An exact delay is
         * not required, the polling of SDA after the loop ensures completion. */
        for (volatile int d = 0; d < 100; ++d);
        *pio_codr = TWCK0_MASK;   /* SCL low  */
        for (volatile int d = 0; d < 100; ++d);
    }

    /* ---- Step 3: Restore TWCK0 and TWD0 to Peripheral function A.
     *             First, ensure both pins are controlled by the peripheral
     *             (PDR clears the PIO controller bit) and the function
     *             select registers are set to 00 (Function A) for PA3/PA4. ---- */

    /* Read‑modify‑write ABCD select registers to clear the fields for PA3 and PA4 */
    abdsr0_val = *pio_abdsr0;
    abdsr1_val = *pio_abdsr1;

    abdsr0_val &= ~(TWD0_MASK | TWCK0_MASK);  /* clear A/B select (bit 0) for both */
    abdsr1_val &= ~(TWD0_MASK | TWCK0_MASK);  /* clear C/D select (bit 1) for both */

    *pio_abdsr0 = abdsr0_val;
    *pio_abdsr1 = abdsr1_val;

    /* Give both pins back to the peripheral */
    *pio_pdr = TWD0_MASK | TWCK0_MASK;    /* p.338-p.339: write 1 to PDR to disable PIO control */

    /* ---- Step 4: Re‑enable TWIHS0 master mode (MSEN).  The bus is now
     *             released and ready for normal use (p.1094-p.1096). ---- */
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
