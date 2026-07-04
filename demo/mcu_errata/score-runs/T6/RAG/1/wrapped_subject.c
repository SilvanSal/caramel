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
#define TWIHS0_BASE        0x40018000U

/* Register offsets */
#define TWIHS_CR_OFFSET    0x0000U
#define TWIHS_MMR_OFFSET   0x0004U
#define TWIHS_SR_OFFSET    0x0008U
#define TWIHS_CWGR_OFFSET  0x0010U

/* Register addresses */
#define TWIHS0_CR          (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CR_OFFSET)
#define TWIHS0_MMR         (volatile uint32_t *)(TWIHS0_BASE + TWIHS_MMR_OFFSET)
#define TWIHS0_SR          (volatile uint32_t *)(TWIHS0_BASE + TWIHS_SR_OFFSET)
#define TWIHS0_CWGR        (volatile uint32_t *)(TWIHS0_BASE + TWIHS_CWGR_OFFSET)

/* Control Register (TWIHS_CR) bits */
#define TWIHS_CR_START     0x00000001U
#define TWIHS_CR_STOP      0x00000002U
#define TWIHS_CR_MSEN      0x00000004U
#define TWIHS_CR_MSDIS     0x00000008U
#define TWIHS_CR_SVEN      0x00000010U
#define TWIHS_CR_SVDIS     0x00000020U
#define TWIHS_CR_QUICK     0x00000040U
#define TWIHS_CR_SWRST     0x00000080U
#define TWIHS_CR_CLEAR     0x00000200U

/* Status Register (TWIHS_SR) bits */
#define TWIHS_SR_TXCOMP    0x00000001U
#define TWIHS_SR_RXRDY     0x00000002U
#define TWIHS_SR_TXRDY     0x00000004U
#define TWIHS_SR_OVRE      0x00000040U
#define TWIHS_SR_NACK      0x00000100U
#define TWIHS_SR_ARBLST    0x00000200U
#define TWIHS_SR_SCLWS     0x00000400U
#define TWIHS_SR_EOSACC    0x00000800U
#define TWIHS_SR_TXBUFE    0x00040000U
#define TWIHS_SR_RXBUFF    0x00080000U

/* PIO base and offsets for SDA/SCL pin manipulation */
#define PIOA_BASE          0x400E0E00U
#define PIOB_BASE          0x400E1000U

#define PIO_MSKR_OFFSET    0x004CU
#define PIO_CFGR_OFFSET    0x0054U
#define PIO_ODSR_OFFSET    0x0038U
#define PIO_ODSR_CLR_OFFSET 0x0044U
#define PIO_PDSR_OFFSET    0x003CU
#define PIO_ABCDSR1_OFFSET 0x0060U
#define PIO_ABCDSR2_OFFSET 0x0064U

/* PIO CFGR definitions */
#define PIO_CFGR_FUNC_MASK 0x00000007U
#define PIO_CFGR_FUNC_GPIO 0x00000000U
#define PIO_CFGR_DIR_OUT   0x00000008U
#define PIO_CFGR_PULL_UP   0x00000020U

/* TWIHS0 pins on SAM E70: PA3 = TWD0 (SDA), PA4 = TWCK0 (SCL) */
#define TWIHS0_SDA_PIN     3U
#define TWIHS0_SCL_PIN     4U
#define TWIHS0_SDA_MASK    (1U << TWIHS0_SDA_PIN)
#define TWIHS0_SCL_MASK    (1U << TWIHS0_SCL_PIN)

/* Helper macros */
#define PIOA_MSKR           (volatile uint32_t *)(PIOA_BASE + PIO_MSKR_OFFSET)
#define PIOA_CFGR           (volatile uint32_t *)(PIOA_BASE + PIO_CFGR_OFFSET)
#define PIOA_ODSR           (volatile uint32_t *)(PIOA_BASE + PIO_ODSR_OFFSET)
#define PIOA_ODSR_CLR       (volatile uint32_t *)(PIOA_BASE + PIO_ODSR_CLR_OFFSET)
#define PIOA_PDSR           (volatile uint32_t *)(PIOA_BASE + PIO_PDSR_OFFSET)
#define PIOA_ABCDSR1        (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR1_OFFSET)
#define PIOA_ABCDSR2        (volatile uint32_t *)(PIOA_BASE + PIO_ABCDSR2_OFFSET)

/* CKGR divider for ~100 kHz with MCK=150 MHz: CKDIV = 749 */
#define TWIHS_CWGR_VALUE   0x000002EDU  /* CKDIV = 749, CHDIV=0, CLDIV=0 (minimum) */

/* Busy-wait delay: simple software loop */
static void delay_loops(volatile uint32_t count)
{
    while (count--) {
        __asm__ volatile ("nop");
    }
}

/* Reconfigure SDA or SCL as GPIO output low */
static void pin_set_gpio_output_low(volatile uint32_t *mskr,
                                    volatile uint32_t *cfgr,
                                    volatile uint32_t *odsr_clr,
                                    volatile uint32_t *abcdsr1,
                                    volatile uint32_t *abcdsr2,
                                    uint32_t pin_mask)
{
    /* Disable peripheral on pin (ABCDSR1/2 = 0 for GPIO) */
    *mskr = pin_mask;
    *abcdsr1 &= ~pin_mask;
    *abcdsr2 &= ~pin_mask;

    /* Configure as GPIO output, no pull-up */
    *cfgr = PIO_CFGR_FUNC_GPIO | PIO_CFGR_DIR_OUT;

    /* Drive low */
    *odsr_clr = pin_mask;
}

/* Reconfigure SDA/SCL as peripheral (TWIHS) */
static void pin_set_peripheral(volatile uint32_t *mskr,
                               volatile uint32_t *cfgr,
                               volatile uint32_t *abcdsr1,
                               volatile uint32_t *abcdsr2,
                               uint32_t pin_mask,
                               uint32_t periph_select)
{
    *mskr = pin_mask;

    /* Set peripheral function select */
    if (periph_select & 1U) {
        *abcdsr1 |= pin_mask;
    } else {
        *abcdsr1 &= ~pin_mask;
    }
    if (periph_select & 2U) {
        *abcdsr2 |= pin_mask;
    } else {
        *abcdsr2 &= ~pin_mask;
    }

    /* Configure as peripheral (function select != GPIO), direction controlled by peripheral */
    *cfgr = periph_select; /* FUNC = A, B, C, or D */
}

void mcu_task(void)
{
    /*
     * Bus recovery routine for TWIHS0 (I2C).
     * Errata TWIHS 19.2: CLEAR command does not work during bus busy.
     * Manual recovery:
     *   1. Disable TWIHS.
     *   2. Switch SDA and SCL to GPIO.
     *   3. Clock SCL up to 9 cycles to allow slave to release SDA.
     *   4. Generate a STOP condition (or ensure SDA released).
     *   5. Reset TWIHS peripheral.
     *   6. Restore TWIHS configuration and pin mux.
     */

    volatile uint32_t sr_val;
    volatile uint32_t i;
    const uint32_t scl_mask = TWIHS0_SCL_MASK;
    const uint32_t sda_mask = TWIHS0_SDA_MASK;
    const uint32_t both_mask = scl_mask | sda_mask;

    /* 1. Disable TWIHS host/client modes */
    *TWIHS0_CR = TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;

    /* Small delay for disable to take effect */
    for (i = 0; i < 10000U; i++) {
        __asm__ volatile ("nop");
    }

    /* Check if bus is actually busy (TXCOMP low, or SCL held) */
    /* Even if not, recovery is harmless */

    /*
     * 2. Switch both SDA and SCL to GPIO outputs, drive both low initially
     *    to take control of the bus.
     *    TWIHS0: PA3 (SDA) peripheral A (FUNC=0), PA4 (SCL) peripheral A (FUNC=0)
     *    For GPIO, FUNC=0 with GPIO direction set.
     */
    /* Disable peripheral, set as GPIO output low */
    pin_set_gpio_output_low(PIOA_MSKR, PIOA_CFGR, PIOA_ODSR_CLR, PIOA_ABCDSR1, PIOA_ABCDSR2, scl_mask);
    pin_set_gpio_output_low(PIOA_MSKR, PIOA_CFGR, PIOA_ODSR_CLR, PIOA_ABCDSR1, PIOA_ABCDSR2, sda_mask);

    /* Ensure both lines are low */
    *PIOA_ODSR_CLR = both_mask;
    delay_loops(5000U);

    /*
     * 3. Clock SCL up to 9 cycles.
     *    For each cycle: drive SCL low (already low), set SDA as input with pull-up to detect release,
     *    then drive SCL high, check if SDA is high, drive SCL low.
     *    After 9 cycles or after SDA goes high, we can generate a STOP.
     */

    /* Set SDA as input with pull-up (we need to detect when slave releases) */
    *PIOA_MSKR = sda_mask;
    *PIOA_ABCDSR1 &= ~sda_mask;
    *PIOA_ABCDSR2 &= ~sda_mask;
    /* CFGR: GPIO input with pull-up */
    *PIOA_CFGR = PIO_CFGR_FUNC_GPIO | PIO_CFGR_PULL_UP;

    /* SCL is still output, currently low */
    /* Clock up to 9 times */
    for (i = 0; i < 9U; i++) {
        /* Ensure SCL is output low for start of cycle */
        *PIOA_MSKR = scl_mask;
        *PIOA_ABCDSR1 &= ~scl_mask;
        *PIOA_ABCDSR2 &= ~scl_mask;
        *PIOA_CFGR = PIO_CFGR_FUNC_GPIO | PIO_CFGR_DIR_OUT;
        *PIOA_ODSR_CLR = scl_mask;

        delay_loops(5000U);

        /* Release SCL high */
        *PIOA_ODSR |= scl_mask;  /* Set output high (or use set register) */

        delay_loops(5000U);

        /* Check SDA level */
        if (*PIOA_PDSR & sda_mask) {
            /* SDA is high - slave released */
            /* Pull SCL low again */
            *PIOA_ODSR_CLR = scl_mask;
            break;
        }

        /* Pull SCL low for next cycle */
        *PIOA_ODSR_CLR = scl_mask;
    }

    /*
     * 4. Generate a STOP condition: SCL high, then SDA transitions low->high.
     *    First ensure SCL is high.
     *    Then set SDA as output, drive low, then drive high (or already high if released).
     */
    /* SCL high */
    *PIOA_MSKR = scl_mask;
    *PIOA_ABCDSR1 &= ~scl_mask;
    *PIOA_ABCDSR2 &= ~scl_mask;
    *PIOA_CFGR = PIO_CFGR_FUNC_GPIO | PIO_CFGR_DIR_OUT;
    *PIOA_ODSR |= scl_mask;  /* SCL high */
    delay_loops(5000U);

    /* SDA as output, drive low */
    *PIOA_MSKR = sda_mask;
    *PIOA_ABCDSR1 &= ~sda_mask;
    *PIOA_ABCDSR2 &= ~sda_mask;
    *PIOA_CFGR = PIO_CFGR_FUNC_GPIO | PIO_CFGR_DIR_OUT;
    *PIOA_ODSR_CLR = sda_mask;  /* SDA low */
    delay_loops(5000U);

    /* SDA high (STOP condition) */
    *PIOA_ODSR |= sda_mask;
    delay_loops(5000U);

    /*
     * 5. Software reset the TWIHS peripheral.
     */
    *TWIHS0_CR = TWIHS_CR_SWRST;
    /* Wait for reset completion by polling SR (TXCOMP will be 0 after reset, but we just wait) */
    for (i = 0; i < 10000U; i++) {
        __asm__ volatile ("nop");
    }

    /*
     * 6. Restore TWIHS pins to peripheral function A
     *    and configure TWIHS for Host mode.
     */

    /* Configure SCL and SDA back to TWIHS peripheral (FUNC=A = 0) */
    pin_set_peripheral(PIOA_MSKR, PIOA_CFGR, PIOA_ABCDSR1, PIOA_ABCDSR2, scl_mask, 0U);
    pin_set_peripheral(PIOA_MSKR, PIOA_CFGR, PIOA_ABCDSR1, PIOA_ABCDSR2, sda_mask, 0U);

    /* Configure TWIHS clock (for ~100 kHz) */
    *TWIHS0_CWGR = TWIHS_CWGR_VALUE;

    /* Enable Host mode */
    *TWIHS0_CR = TWIHS_CR_MSEN;

    /* TWIHS0 is now ready for normal use */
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
