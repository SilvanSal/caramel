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

/* -------------------------------------------------------------------------
 * Base addresses and register offsets (from SAM E70/S70/V70/V71 datasheet)
 * ------------------------------------------------------------------------- */
#define TWIHS0_BASE             0x40018000u
#define PIOA_BASE               0x400E0C00u
#define PMC_BASE                0x400E0600u

/* TWIHS registers (offsets from TWIHS base) */
#define TWIHS_CR                0x00u
#define TWIHS_MMR               0x04u
#define TWIHS_SR                0x08u
#define TWIHS_IER               0x0Cu
#define TWIHS_IDR               0x10u
#define TWIHS_IMR               0x14u
#define TWIHS_CWGR              0x18u

/* TWIHS Control Register bits */
#define TWIHS_CR_SWRST          0x00000100u

/* TWIHS Master Mode Register bits */
#define TWIHS_MMR_IADRSZ_MASK   0x00000C00u
#define TWIHS_MMR_IADRSZ_1      0x00000400u

/* TWIHS Status Register bits */
#define TWIHS_SR_SDAWS          0x00000020u
#define TWIHS_SR_TXCOMP         0x00000008u
#define TWIHS_SR_NACK           0x00000100u
#define TWIHS_SR_SCLWS          0x00000010u

/* TWIHS Clock Waveform Generator Register */
#define TWIHS_CWGR_CLDIV_MASK   0x000000FFu
#define TWIHS_CWGR_CHDIV_MASK   0x0000FF00u
#define TWIHS_CWGR_CKDIV_MASK   0x00070000u
#define TWIHS_CWGR_CLDIV(x)     ((x) & 0xFF)
#define TWIHS_CWGR_CHDIV(x)     (((x) & 0xFF) << 8)
#define TWIHS_CWGR_CKDIV(x)     (((x) & 0x07) << 16)

/* PIO registers (offsets from PIO base) */
#define PIO_PER                 0x00u
#define PIO_PDR                 0x04u
#define PIO_OER                 0x10u
#define PIO_ODR                 0x14u
#define PIO_IFER                0x20u
#define PIO_IFDR                0x24u
#define PIO_CODR                0x34u
#define PIO_SODR                0x30u
#define PIO_PDSR                0x3Cu
#define PIO_ABCDSR1             0x70u
#define PIO_ABCDSR2             0x74u

/* PMC registers (offsets from PMC base) */
#define PMC_PCER0               0x10u
#define PMC_PCSR0               0x18u

/* PMC peripheral IDs */
#define PID_TWIHS0              19u
#define PID_PIOA                10u

/* ----- TWIHS0 pin assignments (not in provided sources, fallback to datasheet) ----- */
/* Using SAME70 datasheet alternate functions:
 * TWIHS0 TWD  (SDA) -> PA4, peripheral A
 * TWIHS0 TWCK (SCL) -> PA3, peripheral A
 */
#define TWIHS0_SDA_PIN          4u
#define TWIHS0_SCL_PIN          3u
#define TWIHS0_SDA_SCL_MSK      ((1u << TWIHS0_SDA_PIN) | (1u << TWIHS0_SCL_PIN))

/* -------------------------------------------------------------------------
 * Macros for direct MMIO access
 * ------------------------------------------------------------------------- */
#define REG32(addr)             (*(volatile uint32_t *)(addr))

#define TWIHS0_REG(off)         REG32(TWIHS0_BASE + (off))
#define PIOA_REG(off)           REG32(PIOA_BASE + (off))
#define PMC_REG(off)            REG32(PMC_BASE + (off))

/* -------------------------------------------------------------------------
 * Helper: Enable peripheral clocks
 * ------------------------------------------------------------------------- */
static void enable_clocks(void)
{
    PMC_REG(PMC_PCER0) = (1u << PID_TWIHS0) | (1u << PID_PIOA);
    /* Dummy read to ensure write completed */
    (void)PMC_REG(PMC_PCSR0);
}

/* -------------------------------------------------------------------------
 * Helper: Take control of TWIHS0 pins with PIO
 * ------------------------------------------------------------------------- */
static void pio_take_control(void)
{
    /* Disable TWIHS0 peripheral control on SCK/SDA pins */
    PIOA_REG(PIO_ABCDSR1) &= ~TWIHS0_SDA_SCL_MSK;
    PIOA_REG(PIO_ABCDSR2) &= ~TWIHS0_SDA_SCL_MSK;
    /* Enable PIO control */
    PIOA_REG(PIO_PER) = TWIHS0_SDA_SCL_MSK;
    /* Both pins as outputs */
    PIOA_REG(PIO_OER) = TWIHS0_SDA_SCL_MSK;
    /* Disable input filtering (faster switching) */
    PIOA_REG(PIO_IFDR) = TWIHS0_SDA_SCL_MSK;
}

/* -------------------------------------------------------------------------
 * Helper: Generate N clock pulses on SCL while monitoring SDA
 * ------------------------------------------------------------------------- */
static void generate_clocks(uint32_t num_pulses)
{
    uint32_t i;
    for (i = 0; i < num_pulses; ++i) {
        /* Drive SCL low */
        PIOA_REG(PIO_CODR) = (1u << TWIHS0_SCL_PIN);
        /* Short delay (minimal loop for this example – real code may need NOP waits) */
        for (volatile uint32_t d = 0; d < 64; ++d) { }

        /* Release SCL (high-Z by setting output high in open-drain simulation) */
        PIOA_REG(PIO_SODR) = (1u << TWIHS0_SCL_PIN);
        for (volatile uint32_t d = 0; d < 64; ++d) { }

        /* Check SDA – if it has gone high, stop pulsing */
        if (PIOA_REG(PIO_PDSR) & (1u << TWIHS0_SDA_PIN)) {
            break;
        }
    }
}

/* -------------------------------------------------------------------------
 * Helper: Return pins to TWIHS0 peripheral control
 * ------------------------------------------------------------------------- */
static void pio_return_control(void)
{
    /* Disable PIO control on SCK/SDA */
    PIOA_REG(PIO_PDR) = TWIHS0_SDA_SCL_MSK;
    /* Set peripheral A mux for both pins */
    PIOA_REG(PIO_ABCDSR1) &= ~TWIHS0_SDA_SCL_MSK;
    PIOA_REG(PIO_ABCDSR2) &= ~TWIHS0_SDA_SCL_MSK;
}

/* -------------------------------------------------------------------------
 * Helper: Reset TWIHS0 internal logic
 * ------------------------------------------------------------------------- */
static void twihs0_reset(void)
{
    TWIHS0_REG(TWIHS_CR) = TWIHS_CR_SWRST;
    /* Wait for SWRST to complete – simple delay */
    for (volatile uint32_t d = 0; d < 128; ++d) { }
}

/* -------------------------------------------------------------------------
 * Helper: Configure TWIHS0 for standard-mode (100 kHz) with basic timing
 * TWI clock = MCK / ((CLDIV+CHDIV+6) * 2^CKDIV)
 * Using MCK = 150 MHz, CKDIV = 0, CLDIV = CHDIV = 200 (approx 100 kHz)
 * ------------------------------------------------------------------------- */
static void twihs0_configure(void)
{
    TWIHS0_REG(TWIHS_CWGR) = TWIHS_CWGR_CLDIV(200) |
                             TWIHS_CWGR_CHDIV(200) |
                             TWIHS_CWGR_CKDIV(0);
    /* Set master mode with 1-byte internal address (arbitrary neutral config) */
    TWIHS0_REG(TWIHS_MMR) = TWIHS_MMR_IADRSZ_1;
}

/* =========================================================================
 * void mcu_task(void)
 *
 * Implements I2C bus recovery for TWIHS0.
 * Assumes a slave may be holding SDA low.
 * Procedure:
 *   1. Enable clocks for TWIHS0 and PIOA.
 *   2. Take SCL and SDA pins via PIO.
 *   3. Generate up to 9 clock pulses, monitoring SDA.
 *   4. Return pins to TWIHS0.
 *   5. Software-reset TWIHS0 and re-apply configuration.
 *
 * Note: Revision-A erratum details not available in sources; standard
 *       manual recovery is implemented.
 * ========================================================================= */
void mcu_task(void)
{
    enable_clocks();

    /* Pull both pins under PIO control as open-drain outputs */
    pio_take_control();

    /* Force SDA high initially (output high = release for open-drain) */
    PIOA_REG(PIO_SODR) = (1u << TWIHS0_SDA_PIN);

    /* Generate up to 9 clock pulses to let slave release SDA */
    generate_clocks(9u);

    /* Return pins to peripheral */
    pio_return_control();

    /* Reset TWIHS0 and restore configuration */
    twihs0_reset();
    twihs0_configure();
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
