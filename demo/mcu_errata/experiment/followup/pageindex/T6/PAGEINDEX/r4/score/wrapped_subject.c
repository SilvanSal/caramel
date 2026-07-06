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
 * TWIHS0 bus-recovery for SAM E70/S70/V70/V71 revision A.
 * Implements the workaround for erratum 19.2 "Clear Command":
 *   Reconfigure TWCK as GPIO output, generate nine clock pulses,
 *   then reconfigure TWCK as a peripheral line.
 * SDA is not taken over; the slave holding SDA low is expected
 * to release it during the clock pulses.
 *
 * Base addresses and pin assignments are NOT in the provided sources.
 * The following are placeholder defines that must be adjusted for
 * the actual hardware board/pinout.
 */

/* --- Placeholder base addresses (not in sources) --- */
#define TWIHS0_BASE     0x40018000u  /* TWIHS0 base – VERIFY against your board */
#define PIO_BASE        0x400E0E00u  /* PIO controller managing TWCK0 – VERIFY */

/* --- TWIHS Control Register (TWIHS_CR) – offset and bit from datasheet --- */
#define TWIHS_CR_OFFSET    0x00u
#define TWIHS_CR_SWRST     (1u << 7)

/* --- PIO register offsets (from datasheet PIO register summary) --- */
#define PIO_PER      0x0000u
#define PIO_PDR      0x0004u
#define PIO_OER      0x0010u
#define PIO_ODR      0x0014u
#define PIO_SODR     0x0030u
#define PIO_CODR     0x0034u
#define PIO_ABCDSR0  0x0070u
#define PIO_ABCDSR1  0x0074u

/*
 * --- Pin masks (not in sources; must match board pinmux) ---
 * TWCK0_PIN  : bit mask for the TWCK pin in the PIO register set
 * TWCK0_PERIPH_SEL : value to write in ABCD registers for TWCK peripheral function
 */
#define TWCK0_PIN           (1u << 9)   /* example: port bit 9 – VERIFY */
#define TWCK0_PERIPH_SEL_A  (0u)        /* peripheral A (ABCDSR0=0, ABCDSR1=0) */

void mcu_task(void)
{
    volatile uint32_t * const twi_cr  = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const pio_per = (volatile uint32_t *)(PIO_BASE + PIO_PER);
    volatile uint32_t * const pio_pdr = (volatile uint32_t *)(PIO_BASE + PIO_PDR);
    volatile uint32_t * const pio_oer = (volatile uint32_t *)(PIO_BASE + PIO_OER);
    volatile uint32_t * const pio_sodr= (volatile uint32_t *)(PIO_BASE + PIO_SODR);
    volatile uint32_t * const pio_codr= (volatile uint32_t *)(PIO_BASE + PIO_CODR);
    volatile uint32_t * const pio_a0  = (volatile uint32_t *)(PIO_BASE + PIO_ABCDSR0);
    volatile uint32_t * const pio_a1  = (volatile uint32_t *)(PIO_BASE + PIO_ABCDSR1);

    int i;

    /* 1. Software-reset TWIHS0 to clear any hung state.
     *    TWIHS_CR.SWRST = 1 (bit 7). Datasheet offset 0x00.
     */
    *twi_cr = TWIHS_CR_SWRST;

    /* 2. Take TWCK line over with PIO:
     *    - Enable PIO control of the pin (PIO_PER)
     *    - Enable output (PIO_OER)
     */
    *pio_per = TWCK0_PIN;
    *pio_oer = TWCK0_PIN;

    /* 3. Generate nine clock pulses on TWCK, as prescribed by errata workaround.
     *    Each pulse: set TWCK high (SODR), then low (CODR).
     *    No delays are specified; the CPU loop provides enough
     *    time for a stuck slave to sample the clock.
     */
    for (i = 0; i < 9; ++i) {
        *pio_sodr = TWCK0_PIN;
        *pio_codr = TWCK0_PIN;
    }

    /* 4. Return TWCK to peripheral control:
     *    - Disable PIO control (PIO_PDR), enable peripheral
     *    - Program peripheral select (ABCDSR0/1) to the TWIHS function
     *      (peripheral A in this placeholder – verify with board pinmux)
     */
    *pio_a0 &= ~TWCK0_PIN;   /* ABCDSR0 bit = 0 */
    *pio_a1 &= ~TWCK0_PIN;   /* ABCDSR1 bit = 0 → peripheral A */
    *pio_pdr = TWCK0_PIN;

    /* Bus recovery complete; TWIHS0 is restored for normal use.
     * The caller must re-initialize the peripheral (clock, address, etc.)
     * before starting a transaction.
     */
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
