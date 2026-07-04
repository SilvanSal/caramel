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

/* Base addresses */
#define TWIHS0_BASE        0x40018000UL
#define PIOA_BASE          0x400E0E00UL

/* TWIHS register offsets */
#define TWIHS_CR_OFFSET    0x00UL
#define TWIHS_MMR_OFFSET   0x04UL
#define TWIHS_SR_OFFSET    0x20UL
#define TWIHS_CWGR_OFFSET  0x10UL

/* TWIHS register macros */
#define TWIHS_CR           (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET))
#define TWIHS_MMR          (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_MMR_OFFSET))
#define TWIHS_SR           (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET))
#define TWIHS_CWGR         (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CWGR_OFFSET))

/* TWIHS_CR bit definitions */
#define TWIHS_CR_SWRST     (1UL << 7)
#define TWIHS_CR_MSEN      (1UL << 0)
#define TWIHS_CR_MSDIS     (1UL << 1)
#define TWIHS_CR_SVDIS     (1UL << 3)

/* TWIHS_SR bit definitions */
#define TWIHS_SR_TXRDY     (1UL << 1)

/* TWIHS_MMR bit definitions */
#define TWIHS_MMR_DADR_Pos  16UL
#define TWIHS_MMR_DADR_Msk  (0x7FUL << TWIHS_MMR_DADR_Pos)

/* PIO register offsets */
#define PIO_PER_OFFSET     0x00UL
#define PIO_PDR_OFFSET     0x04UL
#define PIO_OER_OFFSET     0x10UL
#define PIO_ODR_OFFSET     0x14UL
#define PIO_SODR_OFFSET    0x30UL
#define PIO_CODR_OFFSET    0x34UL
#define PIO_PDSR_OFFSET    0x3CUL
#define PIO_ABSR_OFFSET    0x70UL

/* PIO register macros */
#define PIOA_PER           (*(volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET))
#define PIOA_PDR           (*(volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET))
#define PIOA_OER           (*(volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET))
#define PIOA_ODR           (*(volatile uint32_t *)(PIOA_BASE + PIO_ODR_OFFSET))
#define PIOA_SODR          (*(volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET))
#define PIOA_CODR          (*(volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET))
#define PIOA_PDSR          (*(volatile uint32_t *)(PIOA_BASE + PIO_PDSR_OFFSET))
#define PIOA_ABSR          (*(volatile uint32_t *)(PIOA_BASE + PIO_ABSR_OFFSET))

/* Pin assignments (TWIHS0: PA3 = TWD0, PA4 = TWCK0 for typical SAM E70 LQFP) */
#define TWD0_MASK          (1UL << 3)
#define TWCK0_MASK         (1UL << 4)

/* Clock configuration: assume MCK = 150 MHz, target SCL = 400 kHz */
#define CWGR_CKDIV         2UL
#define CWGR_CHDIV         147UL
#define CWGR_CLDIV         147UL
#define CWGR_VALUE         ((CWGR_CKDIV << 16) | (CWGR_CHDIV << 8) | CWGR_CLDIV)

/* Simple delay loop for ~5 µs at 300 MHz; adjust count as needed for actual MCK */
#define DELAY_COUNT        600UL

static void delay_loops(uint32_t count) {
    for (volatile uint32_t i = 0; i < count; ++i) {
        /* Empty loop prevents compiler from optimizing away */
    }
}

void mcu_task(void) {
    /* 1. Disable TWIHS0 module completely */
    TWIHS_CR = TWIHS_CR_SWRST;

    /* 2. Switch SDA (PA3) and SCL (PA4) to GPIO control */
    PIOA_PER = TWD0_MASK | TWCK0_MASK;
    /* SDA as input (with external pull-up), SCL as output */
    PIOA_ODR = TWD0_MASK;
    PIOA_OER = TWCK0_MASK;

    /* 3. Drive 9 clock pulses to release the slave */
    for (uint32_t pulse = 0; pulse < 9; ++pulse) {
        /* Clock low */
        PIOA_CODR = TWCK0_MASK;
        delay_loops(DELAY_COUNT);
        /* Clock high */
        PIOA_SODR = TWCK0_MASK;
        delay_loops(DELAY_COUNT);

        /* If SDA has been released, stop early */
        if (PIOA_PDSR & TWD0_MASK) {
            break;
        }
    }

    /* 4. Send a STOP condition to ensure bus is idle */
    /* SDA as output, pull it low while SCL is high (last clock pulse left SCL high) */
    PIOA_OER |= TWD0_MASK;
    PIOA_CODR = TWD0_MASK;
    delay_loops(DELAY_COUNT);
    /* SCL is already high; now assert SDA high to create STOP */
    PIOA_SODR = TWD0_MASK;
    delay_loops(DELAY_COUNT);
    /* Release SDA back to input */
    PIOA_ODR |= TWD0_MASK;

    /* 5. Restore GPIO pins to peripheral function (peripheral A) */
    PIOA_PDR = TWD0_MASK | TWCK0_MASK;
    PIOA_ABSR |= TWD0_MASK | TWCK0_MASK;

    /* 6. Reinitialize TWIHS0 for normal operation */
    /* (Optional second reset ensures clean state) */
    TWIHS_CR = TWIHS_CR_SWRST;

    /* Set clock waveform generator for 400 kHz */
    TWIHS_CWGR = CWGR_VALUE;

    /* Set a default slave address (optional) */
    TWIHS_MMR = (0x50UL << TWIHS_MMR_DADR_Pos); /* Example 7-bit address */

    /* Enable master mode */
    TWIHS_CR = TWIHS_CR_MSEN;

    /* Wait until TXRDY is asserted, indicating the module is ready */
    while (!(TWIHS_SR & TWIHS_SR_TXRDY)) {
        /* Wait */
    }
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
