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

/* Base addresses (from memory map, p51) */
#define TWIHS0_BASE     0x40018000u
#define PIO_BASE        0x400E0E00u  /* Assumption: PIOA base; TWCK/TWD on PA4/PA3 assumed */
#define PMC_BASE        0x400E0600u

/* PMC registers (assumed offsets, based on common SAM E70 layouts) */
#define PMC_PCER0       (*(volatile uint32_t *)(PMC_BASE + 0x0100)) /* Peripheral Clock Enable Register 0 */
/* Assumed TWIHS0 peripheral ID = 19 (bit 19 in PCER0) */
#define PMC_PID_TWIHS0  19

/* TWIHS registers */
#define TWIHS_CR        (*(volatile uint32_t *)(TWIHS0_BASE + 0x00)) /* p1094-p1096 */
#define TWIHS_CR_CLEAR   (1u << 15)
#define TWIHS_CR_SWRST   (1u << 7)
#define TWIHS_CR_MSEN    (1u << 2)
#define TWIHS_CR_MSDIS   (1u << 3)

/* PIO registers (offsets from p338-p339) */
#define PIO_PER         (*(volatile uint32_t *)(PIO_BASE + 0x00))
#define PIO_PDR         (*(volatile uint32_t *)(PIO_BASE + 0x04))
#define PIO_OER         (*(volatile uint32_t *)(PIO_BASE + 0x10))
#define PIO_ODR         (*(volatile uint32_t *)(PIO_BASE + 0x14))
#define PIO_SODR        (*(volatile uint32_t *)(PIO_BASE + 0x30))
#define PIO_CODR        (*(volatile uint32_t *)(PIO_BASE + 0x34))
#define PIO_ABCDSR0     (*(volatile uint32_t *)(PIO_BASE + 0x6C)) /* Peripheral Select 0 */
#define PIO_ABCDSR1     (*(volatile uint32_t *)(PIO_BASE + 0x70)) /* Peripheral Select 1 */

/* 
 * Assumption: TWIHS0 TWCK is PA4, TWD is PA3.
 * Per the SAM E70 datasheet, peripheral A function for TWIHS0 on these pins
 * is selected by ABCD = 0 (both ABCD0 and ABCD1 bits cleared).
 * TWCK bit = 4, TWD bit = 3.
 */
#define TWCK_BIT        4
#define TWD_BIT         3
#define TWIHS_PINS      ((1u << TWCK_BIT) | (1u << TWD_BIT))

/*
 * Flag: Exact PIO base and pin mapping are assumed based on typical SAM E70/E70 revision-A
 * package (144-pin) port A assignments. Not confirmed from extracted pages.
 * If actual design uses different pins or PIO port, these defines must be adjusted.
 */

static void delay_cycles(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void) {
    uint32_t i;

    /* 1. Ensure TWIHS0 peripheral clock is enabled (assumed PID 19) */
    PMC_PCER0 = (1u << PMC_PID_TWIHS0);

    /* 2. Issue SWRST to TWIHS0 to put it in known state (p1094-p1096) */
    TWIHS_CR = TWIHS_CR_SWRST;

    /* 3. Disable TWIHS master mode if it was enabled */
    TWIHS_CR = TWIHS_CR_MSDIS;

    /* 4. Reconfigure TWCK as GPIO output: disconnect peripheral (p338-p339) */
    /* Clear peripheral select bits for TWCK pin */
    PIO_ABCDSR0 &= ~TWIHS_PINS;
    PIO_ABCDSR1 &= ~TWIHS_PINS;

    /* Give PIO control of TWCK and TWD (disable peripheral control) */
    PIO_PDR = TWIHS_PINS;          /* Remove from peripheral control */
    PIO_PER = TWIHS_PINS;          /* Enable PIO control */

    /* Set TWCK as output (leave TWD as input to sense SDA state) */
    PIO_OER = (1u << TWCK_BIT);    /* Enable output on clock line */
    PIO_ODR = (1u << TWD_BIT);     /* Disable output on data line (keep as input) */

    /* 5. Generate up to 9 clock pulses to release hung slave (p30) */
    for (i = 0; i < 9; i++) {
        /* Set SCL low */
        PIO_CODR = (1u << TWCK_BIT);
        delay_cycles(1000);        /* Flag: typical I2C timing; adjust based on bus speed */

        /* Set SCL high (release) */
        PIO_SODR = (1u << TWCK_BIT);
        delay_cycles(1000);
    }

    /* 6. Restore TWCK and TWD as peripheral lines for TWIHS0 */
    /* Disable PIO control, enable peripheral control */
    PIO_PDR = TWIHS_PINS;
    /* Select peripheral A function (ABCD=0 for these pins) */
    PIO_ABCDSR0 &= ~TWIHS_PINS;
    PIO_ABCDSR1 &= ~TWIHS_PINS;
    PIO_PER = TWIHS_PINS;

    /* 7. Re-enable TWIHS0 master mode */
    TWIHS_CR = TWIHS_CR_MSEN;

    /* 8. Clear any pending internal state if needed (p30: do not rely on CLEAR during busy) */
    /* Assumption: After recovery, bus is free; a normal SWRST may be used if init follows. */
    /* No CLEAR issued to avoid erratum. */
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
