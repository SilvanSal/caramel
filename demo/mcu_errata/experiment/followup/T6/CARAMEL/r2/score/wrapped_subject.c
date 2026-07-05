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
 * Target: SAM E70/S70/V70/V71 Revision A
 * Task:   TWIHS0 bus recovery
 *
 * References from CARAMEL context (page numbers from SAM E70/S70/V70/V71 datasheet):
 * - TWIHS0 base: 0x40018000 (p51)
 * - TWIHS_CR offset 0x00; CLEAR=bit15, SWRST=bit7, MSEN=bit2, MSDIS=bit3 (p1094-1096)
 * - On rev A, do not use CLEAR when bus is busy; instead bit-bang 9 clocks on TWCK (p30)
 */

/* --- Hardware base addresses --- */
#define TWIHS0_BASE       0x40018000u

/*
 * Assumption: PIOA base address is 0x400E0E00.
 * The SAM E70 family places all parallel I/O controllers starting at this address.
 * PIOA controls the pins that typically carry TWIHS0 signals (PA3/TWD, PA4/TWCK).
 * If a different PIO port is used on the target board, adjust PIO_BASE accordingly.
 */
#define PIO_BASE           0x400E0E00u

/* --- TWIHS register offsets (32-bit) --- */
#define TWIHS_CR_OFFSET    0x00u
#define TWIHS_MMR_OFFSET   0x04u

/* --- TWIHS_CR bit definitions --- */
#define TWIHS_CR_MSDIS     (1u << 3)
#define TWIHS_CR_MSEN      (1u << 2)
#define TWIHS_CR_SVDIS     (1u << 5)
#define TWIHS_CR_SWRST     (1u << 7)

/* --- PIO register offsets (32-bit) --- */
#define PIO_PER_OFFSET     0x00u
#define PIO_PDR_OFFSET     0x04u
#define PIO_OER_OFFSET     0x10u
#define PIO_ODR_OFFSET     0x14u
#define PIO_SODR_OFFSET    0x30u
#define PIO_CODR_OFFSET    0x34u
#define PIO_PDSR_OFFSET    0x3Cu
#define PIO_ABCDSR1_OFFSET 0x74u
#define PIO_ABCDSR0_OFFSET 0x70u

/*
 * Assumption: TWIHS0 uses PA4 (TWCK) and PA3 (TWD).
 * This is the standard peripheral function 'A' assignment for these pins
 * on SAM E70 devices. If a different pin mapping is used on the board,
 * adjust the bit positions and PIO port accordingly.
 */
#define TWCK_PIN_BIT       4u
#define TWD_PIN_BIT        3u
#define TWCK_MSK           (1u << TWCK_PIN_BIT)
#define TWD_MSK            (1u << TWD_PIN_BIT)

/* Peripheral select bits for function A on PA4/PA3: clear both ABCDSR bits */
#define PIO_ABCDSR_CLEAR   (TWCK_MSK | TWD_MSK)

/* Simple delay: assumption – core clock is ~300 MHz. Adjust if needed. */
static void delay_loop(volatile uint32_t count)
{
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void)
{
    volatile uint32_t * const twi_cr     = (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET);
    volatile uint32_t * const pio_per    = (volatile uint32_t *)(PIO_BASE + PIO_PER_OFFSET);
    volatile uint32_t * const pio_pdr    = (volatile uint32_t *)(PIO_BASE + PIO_PDR_OFFSET);
    volatile uint32_t * const pio_oer    = (volatile uint32_t *)(PIO_BASE + PIO_OER_OFFSET);
    volatile uint32_t * const pio_odr    = (volatile uint32_t *)(PIO_BASE + PIO_ODR_OFFSET);
    volatile uint32_t * const pio_sodr   = (volatile uint32_t *)(PIO_BASE + PIO_SODR_OFFSET);
    volatile uint32_t * const pio_codr   = (volatile uint32_t *)(PIO_BASE + PIO_CODR_OFFSET);
    volatile uint32_t * const pio_abcdsr0 = (volatile uint32_t *)(PIO_BASE + PIO_ABCDSR0_OFFSET);
    volatile uint32_t * const pio_abcdsr1 = (volatile uint32_t *)(PIO_BASE + PIO_ABCDSR1_OFFSET);

    /* 1. Disable TWIHS master and slave modes, then reset the controller */
    *twi_cr = TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;
    *twi_cr = TWIHS_CR_SWRST;

    /* 2. Take TWCK pin away from the peripheral and set it as a GPIO output */
    /*    Clear the peripheral function select bits (function A) */
    *pio_abcdsr0 &= ~PIO_ABCDSR_CLEAR;
    *pio_abcdsr1 &= ~PIO_ABCDSR_CLEAR;

    /*    Enable PIO control of TWCK */
    *pio_per  = TWCK_MSK;
    /*    Disable PIO control of TWD (keep it as input, not driven by PIO) */
    *pio_pdr  = TWD_MSK;

    /*    Enable output on TWCK and disable output on TWD */
    *pio_oer  = TWCK_MSK;
    *pio_odr  = TWD_MSK;

    /* 3. Generate up to 9 clock pulses on TWCK to release a stuck SDA line */
    for (uint32_t i = 0; i < 9; ++i) {
        /* Drive TWCK low */
        *pio_codr = TWCK_MSK;
        delay_loop(1000);   /* Adjust delay to meet I2C timing */

        /* Drive TWCK high */
        *pio_sodr = TWCK_MSK;
        delay_loop(1000);   /* Adjust delay to meet I2C timing */
    }

    /* Ensure TWCK ends in the high (released) state */
    *pio_sodr = TWCK_MSK;

    /* 4. Return TWCK and TWD to peripheral control */
    /*    Restore peripheral function select: set both pins to function 'A' */
    *pio_abcdsr0 |= PIO_ABCDSR_CLEAR;
    *pio_abcdsr1 &= ~PIO_ABCDSR_CLEAR;

    /*    Disable PIO control of both pins */
    *pio_pdr = TWCK_MSK | TWD_MSK;

    /* 5. Re-enable TWIHS master mode */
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
