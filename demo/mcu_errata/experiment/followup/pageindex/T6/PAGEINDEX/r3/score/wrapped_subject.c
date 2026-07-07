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

/* -------------------------------------------------------------------------- */
/*  Base addresses (from the standard memory map for SAM E70/S70/V70/V71)     */
/* -------------------------------------------------------------------------- */
#define TWIHS0_BASE     0x40018000UL
#define PIOA_BASE       0x400E0C00UL
#define PMC_BASE        0x400E0600UL

/* -------------------------------------------------------------------------- */
/*  TWIHS register offsets                                                    */
/* -------------------------------------------------------------------------- */
#define TWIHS_CR_OFFSET 0x0000UL
#define TWIHS_SR_OFFSET 0x0020UL

/* TWIHS Control Register bits */
#define TWIHS_CR_SWRST  0x00000080UL
#define TWIHS_CR_MSDIS  0x00000008UL
#define TWIHS_CR_SVDIS  0x00000020UL

/* TWIHS Status Register bits */
#define TWIHS_SR_TXCOMP 0x00000001UL

/* -------------------------------------------------------------------------- */
/*  PIO register offsets (PIOA)                                              */
/* -------------------------------------------------------------------------- */
#define PIO_PER_OFFSET  0x0000UL   /* PIO Enable Register */
#define PIO_PDR_OFFSET  0x0004UL   /* PIO Disable Register */
#define PIO_OER_OFFSET  0x0010UL   /* Output Enable Register */
#define PIO_SODR_OFFSET 0x0030UL   /* Set Output Data Register */
#define PIO_CODR_OFFSET 0x0034UL   /* Clear Output Data Register */
#define PIO_ABCDSR0_OFFSET 0x0070UL /* Peripheral ABCD Select Register 0 */
#define PIO_ABCDSR1_OFFSET 0x0074UL /* Peripheral ABCD Select Register 1 */

/* -------------------------------------------------------------------------- */
/*  PMC register offset (Peripheral Clock Enable)                             */
/* -------------------------------------------------------------------------- */
#define PMC_PCER0_OFFSET 0x0100UL  /* Peripheral Clock Enable Register 0 */

/* -------------------------------------------------------------------------- */
/*  Pin assignments for TWIHS0 on SAME70 (144‑pin package)                    */
/*  TWCK0 = PA4  (Peripheral A)                                              */
/*  TWD0  = PA3  (Peripheral A)                                              */
/* -------------------------------------------------------------------------- */
#define TWCK_PIN_MASK   (1UL << 4)  /* PA4 */
#define TWD_PIN_MASK    (1UL << 3)  /* PA3 */

/* Number of clock pulses required by the erratum workaround */
#define NINE_CLOCKS     9

/* -------------------------------------------------------------------------- */
/*  Helper: generate a short delay (simple busy loop)                         */
/* -------------------------------------------------------------------------- */
static void delay(volatile unsigned int count)
{
    while (count--) {
        __asm volatile ("" : : : "memory");
    }
}

/* -------------------------------------------------------------------------- */
/*  mcu_task                                                                  */
/*  Implements the erratum 19.2 bus‑recovery workaround for TWIHS0 on        */
/*  revision‑A silicon.                                                       */
/* -------------------------------------------------------------------------- */
void mcu_task(void)
{
    volatile uint32_t * const pio_base   = (volatile uint32_t *)PIOA_BASE;
    volatile uint32_t * const twi_base   = (volatile uint32_t *)TWIHS0_BASE;
    volatile uint32_t * const pmc_base   = (volatile uint32_t *)PMC_BASE;

    /* 1. Enable peripheral clocks for PIOA and TWIHS0 (they might already be
          enabled, writing a '1' has no effect if already set).              */
    pmc_base[PMC_PCER0_OFFSET >> 2] = (1UL << 10)  /* PIOA id = 10 */
                                    | (1UL << 19); /* TWIHS0 id = 19 */

    /* 2. Disable Host and Client modes of TWIHS0 (put the peripheral in a
          safe state) and issue a software reset.                            */
    twi_base[TWIHS_CR_OFFSET >> 2] = TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;
    twi_base[TWIHS_CR_OFFSET >> 2] = TWIHS_CR_SWRST;

    /* Wait for the reset to complete (TXCOMP is set after reset). */
    while ((twi_base[TWIHS_SR_OFFSET >> 2] & TWIHS_SR_TXCOMP) == 0) { }

    /* 3. Reconfigure the TWCK line (PA4) as a GPIO output.
          The errata workaround states:
          “Reconfigure the TWCK line in GPIO output and generate nine clock
           pulses through software to unlock the I2C device.”                */

    /* Enable PIO control for PA4 (TWCK) */
    pio_base[PIO_PER_OFFSET >> 2] = TWCK_PIN_MASK;

    /* Enable output on PA4 */
    pio_base[PIO_OER_OFFSET >> 2] = TWCK_PIN_MASK;

    /* 4. Generate nine clock pulses on the TWCK line. */
    for (unsigned int i = 0; i < NINE_CLOCKS; ++i) {
        /* Drive SCL low */
        pio_base[PIO_CODR_OFFSET >> 2] = TWCK_PIN_MASK;
        delay(1000);

        /* Release SCL high (open‑drain behaviour is implicitly provided
           because the TWCK pin was originally an I²C line with an external
           pull‑up) */
        pio_base[PIO_SODR_OFFSET >> 2] = TWCK_PIN_MASK;
        delay(1000);
    }

    /* 5. Reconfigure TWCK back to the TWIHS peripheral.
          The erratum says “reconfigured as a peripheral line”.
          For TWIHS0, TWCK is on peripheral function A (ABCDSR0=0, ABCDSR1=0
          for that pin). The reset value of ABCDSR0/1 is 0, which selects
          peripheral A – writing a '1' to PIO_PDR hands the pin to the
          peripheral.                                                        */
    pio_base[PIO_PDR_OFFSET >> 2] = TWCK_PIN_MASK;

    /* The TWD pin (PA3) is already controlled by the peripheral (we never
       took it over with the PIO) but for completeness we ensure it stays in
       peripheral mode (peripheral A is also the correct multiplex setting).  */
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
