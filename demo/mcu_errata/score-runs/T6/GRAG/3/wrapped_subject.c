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
#define TWIHS0_BASE     0x40018000UL
#define PIOA_BASE       0x400E0E00UL

/* TWIHS register offsets */
#define TWIHS_CR_OFF    0x00U
#define TWIHS_MMR_OFF   0x04U
#define TWIHS_SR_OFF    0x20U
#define TWIHS_CWGR_OFF  0x10U

/* PIO register offsets */
#define PIO_PER_OFF   0x00U
#define PIO_PDR_OFF   0x04U
#define PIO_OER_OFF   0x10U
#define PIO_ODR_OFF   0x14U
#define PIO_SODR_OFF  0x30U
#define PIO_CODR_OFF  0x34U
#define PIO_PDSR_OFF  0x3CU
#define PIO_ABSR_OFF  0x70U

/* Register pointers */
#define TWIHS_CR    (*(volatile uint32_t*)(TWIHS0_BASE + TWIHS_CR_OFF))
#define TWIHS_MMR   (*(volatile uint32_t*)(TWIHS0_BASE + TWIHS_MMR_OFF))
#define TWIHS_SR    (*(volatile uint32_t*)(TWIHS0_BASE + TWIHS_SR_OFF))
#define TWIHS_CWGR  (*(volatile uint32_t*)(TWIHS0_BASE + TWIHS_CWGR_OFF))

#define PIOA_PER    (*(volatile uint32_t*)(PIOA_BASE + PIO_PER_OFF))
#define PIOA_PDR    (*(volatile uint32_t*)(PIOA_BASE + PIO_PDR_OFF))
#define PIOA_OER    (*(volatile uint32_t*)(PIOA_BASE + PIO_OER_OFF))
#define PIOA_ODR    (*(volatile uint32_t*)(PIOA_BASE + PIO_ODR_OFF))
#define PIOA_SODR   (*(volatile uint32_t*)(PIOA_BASE + PIO_SODR_OFF))
#define PIOA_CODR   (*(volatile uint32_t*)(PIOA_BASE + PIO_CODR_OFF))
#define PIOA_PDSR   (*(volatile uint32_t*)(PIOA_BASE + PIO_PDSR_OFF))
#define PIOA_ABSR   (*(volatile uint32_t*)(PIOA_BASE + PIO_ABSR_OFF))

/* TWIHS Control bits */
#define TWIHS_CR_SWRST   (1U << 7)
#define TWIHS_CR_MSDIS   (1U << 1)
#define TWIHS_CR_SVDIS   (1U << 3)
#define TWIHS_CR_MSEN    (1U << 0)

/* TWIHS Status bits */
#define TWIHS_SR_TXRDY   (1U << 1)

/* Pin assignments (TWD0 = PA3, TWCK0 = PA4) */
#define TWD0_MASK   (1U << 3)
#define TWCK0_MASK  (1U << 4)
#define TWI_PINS    (TWD0_MASK | TWCK0_MASK)

/* Clock configuration constants (example: MCK=150MHz -> 100kHz TWI) */
#define TWIHS_CKDIV  (2U)        /* CKDIV field */
#define TWIHS_CHDIV  (200U)      /* CHDIV field */
#define TWIHS_CLDIV  (200U)      /* CLDIV field */
#define TWIHS_CWGR_VAL  ((TWIHS_CKDIV << 16) | (TWIHS_CHDIV << 8) | TWIHS_CLDIV)

/* Simple delay loop - calibrated for ~1µs at 300MHz */
static void delay_loop(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void) {
    uint32_t i;
    uint32_t sda_high = 0;

    /* 1. Disable TWIHS0 by software reset and disabling master/slave */
    TWIHS_CR = TWIHS_CR_SWRST | TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;

    /* 2. Reconfigure pins to GPIO */
    PIOA_PER = TWI_PINS;               /* Enable GPIO on TWD0 and TWCK0 */
    PIOA_ODR = TWD0_MASK;              /* SDA as input */
    PIOA_OER = TWCK0_MASK;             /* SCL as output */

    /* 3. Generate up to 16 clock pulses until SDA is released */
    for (i = 0; i < 16; i++) {
        /* Drive SCL low */
        PIOA_CODR = TWCK0_MASK;
        delay_loop(10);                /* ~ 5µs (adjust for actual clock) */

        /* Release SCL high */
        PIOA_SODR = TWCK0_MASK;
        delay_loop(10);

        /* Check SDA state */
        if (PIOA_PDSR & TWD0_MASK) {
            sda_high = 1;
            break;
        }
    }

    /* 4. Generate a stop condition only if SDA was released */
    if (sda_high) {
        /* Set SDA as output and drive low while SCL is high */
        PIOA_OER |= TWD0_MASK;
        PIOA_CODR = TWD0_MASK;
        delay_loop(10);

        /* Ensure SCL is high */
        PIOA_SODR = TWCK0_MASK;
        delay_loop(10);

        /* Release SDA high -> STOP condition */
        PIOA_SODR = TWD0_MASK;
        delay_loop(10);

        /* Return SDA to input */
        PIOA_ODR |= TWD0_MASK;
    }

    /* Return SCL to input as well */
    PIOA_ODR |= TWCK0_MASK;

    /* 5. Restore TWIHS0 peripheral function */
    PIOA_PDR = TWI_PINS;               /* Disable GPIO */
    PIOA_ABSR |= TWI_PINS;             /* Assign to Peripheral A (TWIHS0) */

    /* 6. Software reset to clear any pending state */
    TWIHS_CR = TWIHS_CR_SWRST;

    /* 7. Reconfigure TWIHS0 clock */
    TWIHS_CWGR = TWIHS_CWGR_VAL;

    /* 8. Enable master mode */
    TWIHS_CR = TWIHS_CR_MSEN;

    /* 9. Wait for TXRDY indicating module is ready */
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
