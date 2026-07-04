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

#define TWIHS0_BASE      0x40018000U
#define PIOA_BASE        0x400E0E00U
#define PMC_BASE         0x400E0600U

/* TWIHS registers offsets */
#define TWIHS_CR         0x00U
#define TWIHS_MMR        0x04U
#define TWIHS_SR         0x18U
#define TWIHS_IER        0x20U
#define TWIHS_IDR        0x24U
#define TWIHS_IMR        0x28U
#define TWIHS_CWGR       0x10U

/* TWIHS_CR bits */
#define TWIHS_CR_START   (1U << 0)
#define TWIHS_CR_STOP    (1U << 1)
#define TWIHS_CR_MSEN    (1U << 2)
#define TWIHS_CR_MSDIS   (1U << 3)
#define TWIHS_CR_SVEN    (1U << 4)
#define TWIHS_CR_SVDIS   (1U << 5)
#define TWIHS_CR_QUICK   (1U << 6)
#define TWIHS_CR_SWRST   (1U << 7)
#define TWIHS_CR_CLEAR   (1U << 13)

/* TWIHS_MMR bits */
#define TWIHS_MMR_IADRSZ_Pos 8
#define TWIHS_MMR_DADR_Pos   16
#define TWIHS_MMR_DADR_Msk   (0x7FUL << TWIHS_MMR_DADR_Pos)

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP  (1U << 0)
#define TWIHS_SR_TXRDY   (1U << 1)
#define TWIHS_SR_RXRDY   (1U << 2)
#define TWIHS_SR_OVRE    (1U << 6)
#define TWIHS_SR_UNRE    (1U << 7)
#define TWIHS_SR_NACK    (1U << 8)
#define TWIHS_SR_ARBLST  (1U << 9)
#define TWIHS_SR_EOSACC  (1U << 11)
#define TWIHS_SR_BUSFREE (1U << 12)

/* PIO registers offsets */
#define PIO_PER    0x00U
#define PIO_PDR    0x04U
#define PIO_OER    0x10U
#define PIO_ODR    0x14U
#define PIO_SODR   0x30U
#define PIO_CODR   0x34U
#define PIO_ABSR   0x70U

/* PIO bits for TWIHS0: PA3 = TWD0, PA4 = TWCK0 */
#define PIO_TWD0   (1U << 3)
#define PIO_TWCK0  (1U << 4)
#define PIO_TWIHS0_PINS (PIO_TWD0 | PIO_TWCK0)

/* PMC registers offsets */
#define PMC_PCER0  0x10U
#define PMC_PCER1  0x18U

/* PMC peripheral IDs */
#define ID_TWIHS0  19
#define ID_PIOA    10

static void busy_wait(int cycles) {
    for (volatile int i = 0; i < cycles; i++) { }
}

void mcu_task(void) {
    volatile unsigned int *pioa = (volatile unsigned int *)PIOA_BASE;
    volatile unsigned int *pmc  = (volatile unsigned int *)PMC_BASE;
    volatile unsigned int *twihs0 = (volatile unsigned int *)TWIHS0_BASE;

    /* Enable PIOA and TWIHS0 clocks */
    pmc[PMC_PCER0 >> 2] = (1U << ID_PIOA)
                        | (1U << ID_TWIHS0);

    /* Software reset TWIHS0 to clear any internal state */
    twihs0[TWIHS_CR >> 2] = TWIHS_CR_SWRST;
    busy_wait(100);

    /* Disable host and client modes */
    twihs0[TWIHS_CR >> 2] = TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;

    /* Switch TWD and TWCK pins to GPIO controlled by PIO */
    pioa[PIO_PER >> 2] = PIO_TWIHS0_PINS;
    pioa[PIO_OER >> 2] = PIO_TWIHS0_PINS;  /* output enabled for both */

    /* Step 1: Ensure SCL(PA4) is high, then drive up to 9 clocks while monitoring SDA */
    /* Start with both SCL and SDA high */
    pioa[PIO_SODR >> 2] = PIO_TWCK0;
    pioa[PIO_SODR >> 2] = PIO_TWD0;
    busy_wait(10);

    /* Generate up to 9 clock pulses to release SDA if slave is holding it low */
    for (int i = 0; i < 9; i++) {
        /* Check SDA level: if it's high, we're done */
        if (pioa[PIO_ABSR >> 2] & PIO_TWD0) {
            break;
        }
        /* Pull SCL low */
        pioa[PIO_CODR >> 2] = PIO_TWCK0;
        busy_wait(10);

        /* Release SCL high */
        pioa[PIO_SODR >> 2] = PIO_TWCK0;
        busy_wait(10);
    }

    /* Issue a STOP condition: SCL high, then SDA low -> high */
    pioa[PIO_CODR >> 2] = PIO_TWD0;  /* SDA low while SCL high */
    busy_wait(10);
    pioa[PIO_SODR >> 2] = PIO_TWD0;  /* SDA high -> STOP */
    busy_wait(10);

    /* Hold SCL high for bus free detection */
    pioa[PIO_SODR >> 2] = PIO_TWCK0;

    /* Release pins back to peripheral control for TWIHS0 */
    pioa[PIO_PDR >> 2] = PIO_TWIHS0_PINS;

    /* Bus Clear Command - according to datasheet section 42.7.3.7:
     * Configure Host mode, then start with CLEAR bit.
     * However errata 19.2 states CLEAR doesn't work during bus busy on rev A,
     * so we perform manual recovery above first, then restore TWIHS operation.
     */

    /* Reset TWIHS again after manual recovery */
    twihs0[TWIHS_CR >> 2] = TWIHS_CR_SWRST;
    busy_wait(100);

    /* Configure clock: CKDIV = 0 for fastest, CHDIV=0, CLDIV=0 for default */
    twihs0[TWIHS_CWGR >> 2] = 0;

    /* Configure master mode with DADR = 0 (general call address) */
    twihs0[TWIHS_MMR >> 2] = (0 << TWIHS_MMR_IADRSZ_Pos) | (0 << TWIHS_MMR_DADR_Pos);

    /* Enable master mode */
    twihs0[TWIHS_CR >> 2] = TWIHS_CR_MSEN;
    busy_wait(10);

    /* Disable all interrupts */
    twihs0[TWIHS_IDR >> 2] = 0xFFFFFFFFU;

    /* Ensure bus is free before completing */
    /* Wait for TXCOMP or manually verify state */
    twihs0[TWIHS_CR >> 2] = TWIHS_CR_STOP;
    busy_wait(100);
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
