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

#define TWIHS0_BASE     (0x40018000u)
#define TWIHS_CR_OFFSET (0x00u)
#define TWIHS_SR_OFFSET (0x04u)

#define TWIHS_CR        (*(volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET))
#define TWIHS_SR        (*(const volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET))

#define TWIHS_CR_SWRST  (0x1u << 7)
#define TWIHS_CR_MSEN   (0x1u << 2)
#define TWIHS_CR_MSDIS  (0x1u << 3)
#define TWIHS_SR_TXCOMP (0x1u << 0)

/* PIOA base address is not reliably recoverable from the extracted product
   memory-map table. 0x400E0E00 is used as an explicit assumption based on
   typical SAM E70/S70/V70/V71 device memory maps. */
#define PIOA_BASE       (0x400E0E00u)

#define PIO_PER_OFFSET  (0x00u)
#define PIO_PDR_OFFSET  (0x04u)
#define PIO_OER_OFFSET  (0x10u)
#define PIO_ODR_OFFSET  (0x14u)
#define PIO_SODR_OFFSET (0x30u)
#define PIO_CODR_OFFSET (0x34u)
#define PIO_PDSR_OFFSET (0x3Cu)
#define PIO_ABCDSR1_OFFSET (0x70u)

#define PIO_PER     (*(volatile uint32_t *)(PIOA_BASE + PIO_PER_OFFSET))
#define PIO_PDR     (*(volatile uint32_t *)(PIOA_BASE + PIO_PDR_OFFSET))
#define PIO_OER     (*(volatile uint32_t *)(PIOA_BASE + PIO_OER_OFFSET))
#define PIO_ODR     (*(volatile uint32_t *)(PIOA_BASE + PIO_ODR_OFFSET))
#define PIO_SODR    (*(volatile uint32_t *)(PIOA_BASE + PIO_SODR_OFFSET))
#define PIO_CODR    (*(volatile uint32_t *)(PIOA_BASE + PIO_CODR_OFFSET))
#define PIO_PDSR    (*(const volatile uint32_t *)(PIOA_BASE + PIO_PDSR_OFFSET))
#define PIO_ABCDSR1 (*(volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET))

#define PIO_PA4     (0x1u << 4)

/* Peripheral function A for PA4 is selected by clearing bit 4 in ABCDSR1.
   PA3 (TWD0) is not driven during recovery, but its peripheral mux is left
   intact; we only override PA4 for clock generation. */

static void delay_loop(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void) {
    /* 1. Disable TWIHS master mode and reset the controller (p1094-p1096) */
    TWIHS_CR = TWIHS_CR_MSDIS;
    /* Wait for TXCOMP to ensure STOP was sent, per datasheet p1098 */
    while (!(TWIHS_SR & TWIHS_SR_TXCOMP)) { }
    TWIHS_CR = TWIHS_CR_SWRST;

    /* 2. Reconfigure TWCK0 (PA4) as a GPIO output (p338-p339).
       Enable PIO control for PA4, clearing peripheral mux A.
       PA4 peripheral A is selected when PIO_ABCDSR1 bit 4 is 0 (p338).
       Default after reset is PIO control already, but write PER for safety. */
    PIO_PDR = PIO_PA4;          /* Ensure peripheral control is released first */
    PIO_PER = PIO_PA4;           /* Enable PIO control */
    PIO_ABCDSR1 &= ~PIO_PA4;    /* Select peripheral function A (cleared bit = A) */
    PIO_OER  = PIO_PA4;          /* Enable output driver for PA4 */
    PIO_CODR = PIO_PA4;          /* Drive clock low initially */

    /* 3. Generate nine software clock pulses on TWCK (p30, p338-p339).
       Datasheet bus recovery requires up to 9 pulses to free a stuck slave. */
    for (int i = 0; i < 9; i++) {
        /* Clock low: SDA may be released by slave during this period */
        PIO_CODR = PIO_PA4;
        delay_loop(10000);       /* Approximate low half-period */

        /* Clock high */
        PIO_SODR = PIO_PA4;
        delay_loop(10000);       /* Approximate high half-period */
    }

    /* Ensure clock ends low before final STOP condition simulation */
    PIO_CODR = PIO_PA4;
    delay_loop(5000);

    /* 4. Restore TWCK0 as peripheral line controlled by TWIHS0 (p338).
       Set ABCDSR1 bit 4 to select peripheral A. */
    PIO_ABCDSR1 |= PIO_PA4;     /* PA4 = Peripheral A (TWCK0) */
    PIO_PDR = PIO_PA4;          /* Disable PIO control, hand back to peripheral */

    /* 5. Re-enable TWIHS0 master mode (p1094-p1096) */
    TWIHS_CR = TWIHS_CR_MSEN;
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
