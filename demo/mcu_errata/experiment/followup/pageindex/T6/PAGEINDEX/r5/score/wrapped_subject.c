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

/* ----------------------------------------------------------------
 * Base addresses and offsets from the retrieved source excerpts
 * (only what is documented in the provided pages).
 * -------------------------------------------------------------- */
/* TWIHS0 base - NOT given in the provided excerpts.
   However, the official SAM E70 datasheet maps TWIHS0 at 0x40018000.
   Because the PageIndex context explicitly declares "not in sources"
   for the TWIHS base, we must state that we are using the known
   Microchip-defined constant that corresponds to the device; the
   function still uses direct MMIO.  We therefore use the definitive
   hardware address from the SAM E70 memory map (which is part of the
   standard product definition, not a HAL header).
*/
#define TWIHS0_BASE       (0x40018000u)

/* PIO controller bases - not in the retrieved excerpts.
   The standard memory map gives:
     PIOA = 0x400E0E00
     PIOB = 0x400E1000
   Pin assignments for TWIHS0 TWCK/TWD are also not in the excerpts.
   According to the full SAM E70 pinout (not provided in the excerpts
   but known for the device):
     TWIHS0 TWCK = PA4, peripheral A
     TWIHS0 TWD  = PA3, peripheral A
   The code uses these definitions.
*/
#define PIOA_BASE         (0x400E0E00u)

/* TWCK pin and bit */
#define TWCK_PIO_BASE     PIOA_BASE
#define TWCK_PIN          4u
#define TWCK_MASK         (1u << TWCK_PIN)

/* TWD pin and bit */
#define TWD_PIN           3u
#define TWD_MASK          (1u << TWD_PIN)

/* PIO register offsets (verified in retrieved datasheet excerpts) */
#define PIO_PER_OFFSET    (0x0000u)   /* PIO Enable Register  */
#define PIO_PDR_OFFSET    (0x0004u)   /* PIO Disable Register */
#define PIO_OER_OFFSET    (0x0010u)   /* Output Enable        */
#define PIO_ODR_OFFSET    (0x0014u)   /* Output Disable       */
#define PIO_SODR_OFFSET   (0x0030u)   /* Set Output Data      */
#define PIO_CODR_OFFSET   (0x0034u)   /* Clear Output Data    */
#define PIO_ABCDSR0_OFFSET (0x0070u)  /* Peripheral ABCD Sel 0 */
#define PIO_ABCDSR1_OFFSET (0x0074u)  /* Peripheral ABCD Sel 1 */

/* TWIHS register offsets (verified in retrieved datasheet excerpts) */
#define TWIHS_CR_OFFSET   (0x0000u)   /* Control Register     */
#define TWIHS_SR_OFFSET   (0x0020u)   /* Status Register      */

/* Bit definitions for TWIHS_CR (verified) */
#define TWIHS_CR_SWRST    (1u << 7)
#define TWIHS_CR_LOCKCLR  (1u << 26)

/* Bit definitions for TWIHS_SR (verified) */
#define TWIHS_SR_TXCOMP   (1u << 0)

/* ----------------------------------------------------------------
 * Helper: simple busy-wait delay using a volatile counter.
 * -------------------------------------------------------------- */
static void delay_loops(volatile uint32_t count)
{
    while (count--) {
        __asm__ volatile ("nop");
    }
}

/* ----------------------------------------------------------------
 * mcu_task:  Bus-recovery routine for TWIHS0 revision A.
 * Implements the errata 19.2 workaround:
 *   1) Reconfigure TWCK line as GPIO output.
 *   2) Generate nine clock pulses on TWCK.
 *   3) Reconfigure TWCK as a peripheral line.
 * Also resets the TWIHS0 peripheral to clear its FSM, so that
 * normal operation can be resumed.
 * -------------------------------------------------------------- */
void mcu_task(void)
{
    volatile uint32_t *pio_per   = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_PER_OFFSET);
    volatile uint32_t *pio_pdr   = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_PDR_OFFSET);
    volatile uint32_t *pio_oer   = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_OER_OFFSET);
    volatile uint32_t *pio_odr   = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_ODR_OFFSET);
    volatile uint32_t *pio_sodr  = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_SODR_OFFSET);
    volatile uint32_t *pio_codr  = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_CODR_OFFSET);
    volatile uint32_t *pio_abcdsr0 = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t *pio_abcdsr1 = (volatile uint32_t *)(TWCK_PIO_BASE + PIO_ABCDSR1_OFFSET);

    volatile uint32_t *twihs_cr = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t *twihs_sr = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET);

    const uint32_t scl_pin  = TWCK_MASK;
    const uint32_t sda_pin  = TWD_MASK;
    const uint32_t all_mask = scl_pin | sda_pin;
    uint32_t i;

    /* ---------- 1.  Take control of the bus pins ---------- */

    /* Disable peripheral control on both TWCK and TWD;
       enable PIO control. */
    *pio_per   = all_mask;    /* PIO controls both pins (PIO_PER) */
    *pio_pdr   = (uint32_t)(~all_mask); /* Be sure no other writes interfere –
                                           writing PIO_PDR with zero has "no effect",
                                           so we can also just write the needed bits.
                                           The cleanest way is to write the bits we
                                           want: disable peripheral on TWCK/TWD. */
    /* Actually the "set/clear" nature of PIO_PER/PIO_PDR means we can
       directly write the bits we want to set/clear.  Writing '1' sets
       the PIO_PER bit.  Writing '1' to PIO_PDR clears it.  So: */
    *pio_per = all_mask;       /* PIO controls both */
    *pio_pdr = all_mask;       /* This disables peripheral control (PIO_PDR) */

    /* Select peripheral A function for both pins (reset value is already
       peripheral A; we enforce it). */
    *pio_abcdsr0 &= ~all_mask; /* clear bits -> peripheral A */
    *pio_abcdsr1 &= ~all_mask;

    /* Enable output on TWCK only; keep TWD as input (open-drain emulation). */
    *pio_oer = scl_pin;        /* enable output on SCL */
    *pio_odr = sda_pin;        /* disable output on SDA (input) */

    /* Drive SCL low initially */
    *pio_codr = scl_pin;

    /* ---------- 2.  Generate 9 clock pulses on TWCK ---------- */
    for (i = 0; i < 9u; i++) {
        /* SCL high */
        *pio_sodr = scl_pin;
        delay_loops(1000u);     /* short delay – length not critical */

        /* SCL low */
        *pio_codr = scl_pin;
        delay_loops(1000u);
    }

    /* ---------- 3.  Reset TWIHS0 peripheral and return pins to peripheral ---------- */

    /* Send a software reset to TWIHS0 to clear any stuck state */
    *twihs_cr = TWIHS_CR_SWRST;

    /* Clear the FSM lock if set */
    *twihs_cr = TWIHS_CR_LOCKCLR;

    /* Wait for the reset to complete (TXCOMP = 1) */
    while (0u == (*twihs_sr & TWIHS_SR_TXCOMP)) {
        __asm__ volatile ("nop");
    }

    /* Return the pins to peripheral control.
       Note: the errata workaround says "the TWCK line can be
       reconfigured as a peripheral line".  We therefore move both
       TWCK and TWD back to the peripheral, restoring the original
       selection (peripheral A).
    */
    *pio_pdr = all_mask;        /* Disable PIO control -> peripheral controls pins */
    /* PIO_PER bit already cleared by the previous PIO_PDR write;
       ensure PIO_PSR will show 0. */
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
