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
 * T6 - TWIHS0 Bus Recovery on Revision A
 *
 * Grounding:
 *   TWIHS0  base address:  0x40018000 (product memory map, p51)
 *   TWIHS_CR offset:       0x00       (p1094–p1096)
 *   TWIHS_CR.CLEAR  = bit 15          (p1094–p1096)
 *   TWIHS_CR.SWRST  = bit 7
 *   TWIHS_CR.MSEN   = bit 2
 *   TWIHS_CR.MSDIS  = bit 3
 *
 *   PIO controller selection (p338–p339):
 *     PIO_PER / PIO_PDR  : enable/disable PIO control
 *     PIO_OER / PIO_ODR  : enable/disable output driver
 *     PIO_SODR / PIO_CODR: set / clear output data
 *     PIO_ABCDSR0/1      : peripheral select after PIO_PDR
 *
 * Pin mapping and PIO base address are *not* supplied by the bound claims.
 * The following assumptions are therefore made:
 *   - TWCK (I2C clock for TWIHS0) is on PA3
 *   - TWIHS0 peripheral function is selected by ABCD=1 for PA3
 *   - PIOA base address is 0x400E0E00 (common SAM E70 value)
 */

#define TWIHS0_BASE      0x40018000u
#define TWIHS_CR_OFFSET  0x00u
#define TWIHS_CR         (*(volatile unsigned int *)(TWIHS0_BASE + TWIHS_CR_OFFSET))

#define CR_CLEAR  (1u << 15)
#define CR_SWRST  (1u << 7)
#define CR_MSEN   (1u << 2)
#define CR_MSDIS  (1u << 3)

/* PIOA registers – addresses typical for SAM E70 (assumption) */
#define PIOA_BASE        0x400E0E00u
#define PIO_PER_OFFSET   0x00u
#define PIO_PDR_OFFSET   0x04u
#define PIO_OER_OFFSET   0x10u
#define PIO_ODR_OFFSET   0x14u
#define PIO_SODR_OFFSET  0x30u
#define PIO_CODR_OFFSET  0x34u
#define PIO_ABCDSR0_OFF  0x70u
#define PIO_ABCDSR1_OFF  0x74u

#define PIO_PER    (*(volatile unsigned int *)(PIOA_BASE + PIO_PER_OFFSET))
#define PIO_PDR    (*(volatile unsigned int *)(PIOA_BASE + PIO_PDR_OFFSET))
#define PIO_OER    (*(volatile unsigned int *)(PIOA_BASE + PIO_OER_OFFSET))
#define PIO_ODR    (*(volatile unsigned int *)(PIOA_BASE + PIO_ODR_OFFSET))
#define PIO_SODR   (*(volatile unsigned int *)(PIOA_BASE + PIO_SODR_OFFSET))
#define PIO_CODR   (*(volatile unsigned int *)(PIOA_BASE + PIO_CODR_OFFSET))
#define PIO_ABCDSR0 (*(volatile unsigned int *)(PIOA_BASE + PIO_ABCDSR0_OFF))
#define PIO_ABCDSR1 (*(volatile unsigned int *)(PIOA_BASE + PIO_ABCDSR1_OFF))

/* Assumption: TWCK is PA3 */
#define TWCK_PIN  3u
/* Assumption: TWIHS0 peripheral function ABCD = 1 for PA3 */
#define TWCK_ABCD 1u

static void delay_loops(unsigned int count) {
    volatile unsigned int i;
    for (i = 0; i < count; ++i) {
        __asm__ volatile ("" : : : "memory");
    }
}

void mcu_task(void)
{
    unsigned int mask = (1u << TWCK_PIN);

    /* 1. Disable TWIHS0 master mode and issue software reset */
    TWIHS_CR = CR_MSDIS | CR_SWRST;
    delay_loops(100);

    /* 2. Reconfigure TWCK as a PIO output (p30, p338–p339) */
    PIO_PER = mask;                     /* enable PIO control for PA3 */
    PIO_OER = mask;                     /* enable output driver */
    PIO_ODR = mask;                     /* make sure no open-drain issues – output enabled */

    /* Clear ABCD bits for PA3, then set to TWCK_ABCD (peripheral not selected yet,
       we are in GPIO mode because PIO_PER was written) */
    PIO_ABCDSR0 &= ~mask;
    PIO_ABCDSR1 &= ~mask;
    if (TWCK_ABCD == 1) {
        PIO_ABCDSR0 |= mask;
    } else if (TWCK_ABCD == 2) {
        PIO_ABCDSR1 |= mask;
    } else if (TWCK_ABCD == 3) {
        PIO_ABCDSR0 |= mask;
        PIO_ABCDSR1 |= mask;
    }
    /* Note: ABCD is set but not yet active because PIO_PER keeps PA3 under PIO control. */

    /* 3. Generate 9 clock pulses on TWCK (p30) */
    for (int i = 0; i < 9; ++i) {
        PIO_CODR = mask;                /* drive TWCK low */
        delay_loops(100);
        PIO_SODR = mask;                /* release TWCK high */
        delay_loops(100);
    }

    /* 4. Restore TWCK to TWIHS0 peripheral mode */
    PIO_PDR = mask;                     /* hand PA3 back to peripheral (ABCD already set) */

    /* 5. Clear TWIHS0 internal state and re-enable master (p30, p1094–p1096) */
    TWIHS_CR = CR_CLEAR;
    delay_loops(100);
    TWIHS_CR = CR_MSEN;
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
