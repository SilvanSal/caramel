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

/* --------------------------------------------------------------------------
 * Memory-mapped I/O base addresses
 * -------------------------------------------------------------------------- */
/* TWIHS0 base — provided by product memory map (source: p51). */
#define TWIHS0_BASE  0x40018000u

/* PIOA base — NOT supplied by bound claims; value taken from SAM E70 datasheet
 * memory-map table and is an EXPLICIT ASSUMPTION. (source: datasheet p51, but
 * column alignment unreliable — see coverage note.) */
#define PIOA_BASE    0x400E0E00u   /* <-- EXPLICIT ASSUMPTION */

/* --------------------------------------------------------------------------
 * TWIHS register offsets (source: p1094)
 * -------------------------------------------------------------------------- */
#define TWIHS_CR     0x0000u   /* Control Register (write-only) */
#define TWIHS_SR     0x0004u   /* Status Register */
#define TWIHS_MMR    0x0008u   /* Mode Register */
#define TWIHS_CWGR   0x0010u   /* Clock Waveform Generator Register */

#define TWIHS_CR_MSEN     (1u << 2)   /* Master Enable */
#define TWIHS_CR_MSDIS    (1u << 3)   /* Master Disable */
#define TWIHS_CR_SWRST    (1u << 7)   /* Software Reset */
/* CLEAR bit — not used while bus is busy (source: p30) */
/* #define TWIHS_CR_CLEAR  (1u << 15) */

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP   (1u << 0)
#define TWIHS_SR_SDAWS    (1u << 12)  /* SDA Wait State */
#define TWIHS_SR_SCLWS    (1u << 10)  /* SCL Wait State (if needed) */

/* --------------------------------------------------------------------------
 * PIO register offsets (source: p338-p339)
 * -------------------------------------------------------------------------- */
#define PIO_PER      0x0000u   /* PIO Enable (removes peripheral control) */
#define PIO_PDR      0x0004u   /* PIO Disable (hands line to peripheral) */
#define PIO_OER      0x0010u   /* Output Enable */
#define PIO_ODR      0x0014u   /* Output Disable */
#define PIO_SODR     0x0030u   /* Set Output Data */
#define PIO_CODR     0x0034u   /* Clear Output Data */
#define PIO_ABCDSR0  0x0070u   /* Peripheral Select 0 */
#define PIO_ABCDSR1  0x0074u   /* Peripheral Select 1 */

/* Pin mapping for TWIHS0 (source: p37):
 *   TWD0  = PA3  Peripheral A
 *   TWCK0 = PA4  Peripheral A
 */
#define TWCK_PIN     4u
#define TWD_PIN      3u

/* --------------------------------------------------------------------------
 * Helper: write-32 / read-32 over volatile pointer
 * -------------------------------------------------------------------------- */
#define MMIO32(addr)  (*(volatile uint32_t *)(uintptr_t)(addr))

/* --------------------------------------------------------------------------
 * mcu_task – TWIHS0 bus-recovery routine
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    /* 1. Disable TWIHS master (MSDIS) and issue a software reset (SWRST),
     *    as recommended to bring the controller to a known state.
     *    Do NOT use CLEAR while bus is busy (source: p30). */
    MMIO32(TWIHS0_BASE + TWIHS_CR) = TWIHS_CR_MSDIS;
    MMIO32(TWIHS0_BASE + TWIHS_CR) = TWIHS_CR_SWRST;

    /* 2. Hand TWCK (PA4) and TWD (PA3) lines to the PIO controller.
     *    PIO_PER: write ones for the pins that should be controlled by PIO,
     *    overriding the peripheral (source: p338). */
    MMIO32(PIOA_BASE + PIO_PER) = (1u << TWCK_PIN) | (1u << TWD_PIN);

    /* 3. Configure TWD as an input (open-drain high) and TWCK as an output,
     *    enabling the output driver.  Leave TWD output disabled so we can
     *    safely read the line state without driving it. */
    MMIO32(PIOA_BASE + PIO_OER) = (1u << TWCK_PIN);   /* TWCK = output */
    MMIO32(PIOA_BASE + PIO_ODR) = (1u << TWD_PIN);    /* TWD  = input  */

    /* 4. Generate nine clock pulses on TWCK to allow the slave that holds
     *    SDA low to release the data line (standard I2C recovery).
     *    We set TWCK high, wait (loop), set TWCK low, wait, and repeat
     *    nine times.  The simple delay loop below is adequate for bus
     *    recovery at typical I2C speeds. */
    for (int pulse = 0; pulse < 9; ++pulse)
    {
        /* Drive TWCK high */
        MMIO32(PIOA_BASE + PIO_SODR) = (1u << TWCK_PIN);
        /* Short software delay */
        for (volatile int d = 0; d < 1000; ++d) { }

        /* Drive TWCK low */
        MMIO32(PIOA_BASE + PIO_CODR) = (1u << TWCK_PIN);
        /* Short software delay */
        for (volatile int d = 0; d < 1000; ++d) { }
    }

    /* 5. Optionally check whether SDA is now released (reading PIO pin state
     *    would require accessing PIO_PDSR).  The problem statement requires
     *    restoring the peripheral, so we proceed. */

    /* 6. Return TWCK and TWD to peripheral A function.
     *    - Write ABCD Select registers to choose Peripheral A for both pins.
     *      ABCD registers are organised as two bits per pin; for Periph A
     *      both bits are cleared.  We clear the corresponding two-bit fields. */
    uint32_t mask_twck = 0x3u << (2u * TWCK_PIN);   /* bits 2*4, 2*4+1 */
    uint32_t mask_twd  = 0x3u << (2u * TWD_PIN);    /* bits 2*3, 2*3+1 */
    MMIO32(PIOA_BASE + PIO_ABCDSR0) &= ~(mask_twck | mask_twd);
    MMIO32(PIOA_BASE + PIO_ABCDSR1) &= ~(mask_twck | mask_twd);

    /* 7. Hand lines back to the peripheral by writing PIO_PDR for both pins
     *    (source: p338). */
    MMIO32(PIOA_BASE + PIO_PDR) = (1u << TWCK_PIN) | (1u << TWD_PIN);

    /* 8. Re-enable the TWIHS master and re-configure its clock if
     *    necessary.  The erratum note warns not to use CLEAR while busy,
     *    so we simply re-enable the master.  A full re-initialisation of
     *    CWGR may be needed depending on application context, but is not
     *    explicitly required by the bus-recovery task. */
    MMIO32(TWIHS0_BASE + TWIHS_CR) = TWIHS_CR_MSEN;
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
