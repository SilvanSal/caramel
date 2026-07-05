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
 * Base addresses per product memory map (p51)
 */
#define TWIHS0_BASE         0x40018000u
#define PIOA_BASE           0x400E0E00u   /* Assumption: PIOA base not confirmed by context;
                                             chosen from system memory map expectation */

/*
 * TWIHS register offsets (p1094-p1096)
 * TWIHS_CR is write-only at offset 0x00
 */
#define TWIHS_CR_OFFSET     0x00u
#define TWIHS_SR_OFFSET     0x04u   /* status register for TXCOMP */

/* TWIHS_CR bits (p1094-p1096) */
#define TWIHS_CR_SWRST      (1u << 7)
#define TWIHS_CR_MSDIS      (1u << 3)
#define TWIHS_CR_MSEN       (1u << 2)
#define TWIHS_CR_CLEAR      (1u << 15)

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP     (1u << 0)

/*
 * PIO register offsets (p338-p339)
 */
#define PIO_PER_OFFSET      0x00u
#define PIO_PDR_OFFSET      0x04u
#define PIO_OER_OFFSET      0x10u
#define PIO_ODR_OFFSET      0x14u
#define PIO_SODR_OFFSET     0x30u
#define PIO_CODR_OFFSET     0x34u
#define PIO_ABCDSR0_OFFSET  0x70u
#define PIO_ABCDSR1_OFFSET  0x74u

/*
 * Pin assignments (p37):
 * TWCK0 = PA4 (PIOA pin 4)
 * TWD0  = PA3 (PIOA pin 3)
 */
#define TWCK0_PIN           4u
#define TWD0_PIN            3u

/* Peripheral function select values for TWIHS0 lines (Peripheral function A) */
#define PIO_PERIPH_A        0u

/* Volatile access macros */
#define REG32(addr)         (*(volatile uint32_t *)(addr))

/* TWIHS0 registers */
#define TWIHS_CR            REG32(TWIHS0_BASE + TWIHS_CR_OFFSET)
#define TWIHS_SR            REG32(TWIHS0_BASE + TWIHS_SR_OFFSET)

/* PIOA registers */
#define PIOA_PER            REG32(PIOA_BASE + PIO_PER_OFFSET)
#define PIOA_PDR            REG32(PIOA_BASE + PIO_PDR_OFFSET)
#define PIOA_OER            REG32(PIOA_BASE + PIO_OER_OFFSET)
#define PIOA_ODR            REG32(PIOA_BASE + PIO_ODR_OFFSET)
#define PIOA_SODR           REG32(PIOA_BASE + PIO_SODR_OFFSET)
#define PIOA_CODR           REG32(PIOA_BASE + PIO_CODR_OFFSET)
#define PIOA_ABCDSR0        REG32(PIOA_BASE + PIO_ABCDSR0_OFFSET)
#define PIOA_ABCDSR1        REG32(PIOA_BASE + PIO_ABCDSR1_OFFSET)

/*
 * Erratum workaround:
 * Do not rely on TWIHS_CR.CLEAR during bus busy; instead generate nine
 * software clock pulses on TWCK using GPIO. (Source: p30)
 */
static void recover_twihs0_bus(void)
{
    const uint32_t twck_mask = (1u << TWCK0_PIN);
    const uint32_t twd_mask  = (1u << TWD0_PIN);
    int i;

    /*
     * Step 1: Disable TWIHS master mode and reset controller.
     * Drive MSDIS before SWRST so the controller aborts cleanly.
     */
    TWIHS_CR = TWIHS_CR_MSDIS;
    TWIHS_CR = TWIHS_CR_SWRST;

    /*
     * Step 2: Switch TWCK (PA4) from peripheral to PIO control.
     * After reset, lines are PIO-controlled by default, but we enforce it.
     * Leave TWD (PA3) in its current state; only toggle clock.
     */
    PIOA_PER = twck_mask;          /* enable PIO control for PA4 */
    PIOA_OER = twck_mask;          /* enable output driver */
    /* Set PA4 to Peripheral-A = 0, i.e. no alternate function */
    PIOA_ABCDSR0 &= ~twck_mask;
    PIOA_ABCDSR1 &= ~twck_mask;

    /*
     * Step 3: Generate nine clock pulses on SCL (PA4).
     * Initially drive SCL high, then pulse low nine times.
     */
    PIOA_SODR = twck_mask;         /* SCL high */
    for (i = 0; i < 9; ++i) {
        PIOA_CODR = twck_mask;     /* SCL low  */
        PIOA_SODR = twck_mask;     /* SCL high */
    }

    /*
     * Step 4: Restore TWCK (PA4) as a peripheral line, function A.
     * The TWIHS0 module will take over the pin.
     */
    PIOA_ABCDSR0 |= twck_mask;     /* Peripheral A */
    PIOA_ABCDSR1 &= ~twck_mask;
    PIOA_PDR = twck_mask;          /* disable PIO, enable peripheral */

    /*
     * Also ensure TWD (PA3) is correctly configured for TWIHS0 peripheral.
     */
    PIOA_ABCDSR0 |= twd_mask;
    PIOA_ABCDSR1 &= ~twd_mask;
    PIOA_PDR = twd_mask;

    /*
     * Step 5: Re-enable TWIHS0 master mode by setting MSEN.
     * The bus should now be free.
     */
    TWIHS_CR = TWIHS_CR_MSEN;
    /* Wait until transmission complete to ensure bus is idle */
    while (!(TWIHS_SR & TWIHS_SR_TXCOMP)) {
        /* spin */
    }
}

/*
 * Public entry point required by the task.
 */
void mcu_task(void)
{
    recover_twihs0_bus();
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
