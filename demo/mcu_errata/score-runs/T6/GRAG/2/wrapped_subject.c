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

#define TWIHS0_BASE      0x40018000UL
#define PIOA_BASE        0x400E0E00UL

/* Pin masks: TWD0 on PA3, TWCK0 on PA4 */
#define TWD0_MASK        (1U << 3)
#define TWCK0_MASK       (1U << 4)
#define PIN_MASK         (TWD0_MASK | TWCK0_MASK)

/* TWIHS register offsets */
#define TWIHS_CR_OFFSET   0x00U
#define TWIHS_MMR_OFFSET  0x04U
#define TWIHS_SR_OFFSET   0x20U
#define TWIHS_CWGR_OFFSET 0x10U

/* TWIHS_CR bits */
#define TWIHS_CR_SWRST   (1U << 7)
#define TWIHS_CR_MSEN    (1U << 0)

/* TWIHS_SR bits */
#define TWIHS_SR_TXRDY   (1U << 1)

/* PIO register offsets */
#define PIO_PER_OFFSET    0x00U
#define PIO_PDR_OFFSET    0x04U
#define PIO_OER_OFFSET    0x10U
#define PIO_ODR_OFFSET    0x14U
#define PIO_SODR_OFFSET   0x30U
#define PIO_CODR_OFFSET   0x34U
#define PIO_PDSR_OFFSET   0x3CU
#define PIO_ABSR_OFFSET   0x70U

/* Volatile MMIO registers */
#define TWIHS_CR    (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET))
#define TWIHS_MMR   (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_MMR_OFFSET))
#define TWIHS_SR    (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET))
#define TWIHS_CWGR  (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CWGR_OFFSET))

#define PIO_PER     (*(volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET))
#define PIO_PDR     (*(volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET))
#define PIO_OER     (*(volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET))
#define PIO_ODR     (*(volatile uint32_t *)(PIOA_BASE + PIO_ODR_OFFSET))
#define PIO_SODR    (*(volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET))
#define PIO_CODR    (*(volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET))
#define PIO_PDSR    (*(volatile uint32_t *)(PIOA_BASE + PIO_PDSR_OFFSET))
#define PIO_ABSR    (*(volatile uint32_t *)(PIOA_BASE + PIO_ABSR_OFFSET))

/* Clock configuration values for ~100 kHz with standard MCK (300 MHz assumed) */
#define CKDIV  3U
#define CHDIV  59U
#define CLDIV  59U
#define CWGR_VAL (((CKDIV) << 16) | ((CHDIV) << 8) | (CLDIV))

static void delay(void) {
    volatile uint32_t i;
    for (i = 0; i < 1000U; i++) {
        __asm__ volatile("nop");
    }
}

void mcu_task(void) {
    uint32_t i;
    uint32_t sda_val;

    /* 1. Software reset TWIHS0 */
    TWIHS_CR = TWIHS_CR_SWRST;

    /* 2. Configure TWD0 and TWCK0 as GPIO */
    PIO_PER = PIN_MASK;               /* Enable GPIO on both pins */
    PIO_ODR = TWD0_MASK;              /* SDA as input (open-drain, pull-up needed) */
    PIO_OER = TWCK0_MASK;             /* SCL as output */

    /* 3. Generate up to 16 clock pulses to release SDA */
    for (i = 0U; i < 16U; i++) {
        /* SCL low */
        PIO_CODR = TWCK0_MASK;
        delay();
        /* SCL high */
        PIO_SODR = TWCK0_MASK;
        delay();
        /* Check if SDA has been released */
        sda_val = PIO_PDSR & TWD0_MASK;
        if (sda_val != 0U) {
            break;
        }
    }

    /* 4. Issue a STOP condition:
       SDA low -> SCL high -> SDA high (SCL remains high) */
    PIO_OER |= TWD0_MASK;             /* Drive SDA */
    PIO_CODR = TWD0_MASK;             /* SDA = 0 */
    delay();
    PIO_SODR = TWCK0_MASK;            /* Ensure SCL high */
    delay();
    PIO_SODR = TWD0_MASK;             /* SDA = 1 -> stop */
    delay();
    PIO_ODR |= TWD0_MASK;             /* Release SDA (back to input) */

    /* 5. Restore TWIHS0 peripheral control */
    PIO_PDR = PIN_MASK;               /* Disable GPIO */
    PIO_ABSR = PIN_MASK;              /* Assign TWIHS0 peripheral (Peripheral A) */

    /* 6. Reinitialize TWIHS0 for normal master operation */
    TWIHS_CR = TWIHS_CR_SWRST;        /* Ensure clean state */
    TWIHS_CWGR = CWGR_VAL;            /* Configure clock */

    /* Set slave address in master mode register (example: address 0x50, no IADR) */
    TWIHS_MMR = (0x50U << 16) | 0x0U;

    TWIHS_CR = TWIHS_CR_MSEN;         /* Enable master mode */

    /* Wait until TXRDY is set */
    while ((TWIHS_SR & TWIHS_SR_TXRDY) == 0U) {
        __asm__ volatile("nop");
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
