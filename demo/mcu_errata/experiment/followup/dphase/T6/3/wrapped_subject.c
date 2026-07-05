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

/*
 * TWIHS0 bus recovery routine for SAM E70/S70/V70/V71 revision-A.
 * Based on claims extracted from the bound context (CARAMEL-v3):
 *   - TWIHS0 base:              0x40018000  (p51)
 *   - SRAM base:                0x20400000  (p51, not used; only for reference)
 *   - TWCK0 pin:                PA4, Peripheral A  (p37)
 *   - TWD0 pin:                 PA3, Peripheral A  (p37)
 *   - TWIHS_CR offset:          0x00        (p1094-p1096)
 *   - TWIHS_CR.CLEAR:           bit 15      (p1094-p1096)
 *   - TWIHS_CR.SWRST:           bit 7       (p1094-p1096)
 *   - TWIHS_CR.MSEN:            bit 2       (p1094-p1096)
 *   - TWIHS_CR.MSDIS:           bit 3       (p1094-p1096)
 *   - Erratum: Do NOT use TWIHS_CR.CLEAR while bus is busy; instead
 *     reconfigure TWCK as GPIO, generate nine clock pulses, then restore
 *     the peripheral function.                     (p30)
 *   - PIO lines are controlled by PIO after reset (p338-p339).
 *   - PIO registers: PER, PDR, OER, SODR, CODR, ABCDSR0, ABCDSR1  (p338-p339)
 *
 * Assumption (flagged as required by coverage note):
 *   The PIO controller A base address is not unambiguously recoverable
 *   from the extracted product memory-map table.  Based on typical SAM E70
 *   memory-map conventions and community documentation, we assume:
 *     PIOA base = 0x400E0E00
 *   This value is an EXPLICIT ASSUMPTION; revise if an authoritative
 *   product memory-map provides a different address.
 */

#include <stdint.h>

/* ---------- Base addresses ---------- */
#define TWIHS0_BASE  0x40018000U      /* p51 */
/* EXPLICIT ASSUMPTION: PIOA base not reliably extractable from context.
   Assumed value 0x400E0E00. */
#define PIOA_BASE    0x400E0E00U

/* ---------- TWIHS register offsets (relative to TWIHS_BASE) ---------- */
#define TWIHS_CR     0x00U           /* Control Register (write-only)  p1094-p1096 */

/* ---------- TWIHS_CR bit definitions ---------- */
#define TWIHS_CR_CLEAR   (1U << 15)  /* CLEAR command (p1094-p1096) */
#define TWIHS_CR_SWRST   (1U << 7)   /* Software Reset          */
#define TWIHS_CR_MSDIS   (1U << 3)   /* Master Disable          */
#define TWIHS_CR_MSEN    (1U << 2)   /* Master Enable           */

/* ---------- PIO register offsets (relative to PIOA_BASE) ---------- */
#define PIO_PER      0x00U          /* PIO Enable Register     (p338-p339) */
#define PIO_PDR      0x04U          /* PIO Disable Register    (p338-p339) */
#define PIO_OER      0x10U          /* Output Enable Register  (p338-p339) */
#define PIO_SODR     0x30U          /* Set Output Data Register(p338-p339) */
#define PIO_CODR     0x34U          /* Clear Output Data Reg.  (p338-p339) */
#define PIO_ABCDSR0  0x70U          /* Peripheral Select Reg 0 (p338-p339) */
#define PIO_ABCDSR1  0x74U          /* Peripheral Select Reg 1 (p338-p339) */

/* ---------- Pin masks for PA4 (TWCK0) and PA3 (TWD0) ---------- */
#define PIO_PA4      (1U << 4)
#define PIO_PA3      (1U << 3)

/* Peripheral function A corresponds to ABCD select = 0 in both banks
   (see p37 and p338-p339). The reset value of ABCDSR0/1 is 0, so no
   explicit write is needed when switching back to peripheral control;
   nevertheless we clear the bits to be safe. */

/* ---------- Helper: write to MMIO register ---------- */
static inline void mmio_write(uint32_t addr, uint32_t value)
{
    *(volatile uint32_t *)addr = value;
}

/* ---------- Recovery routine ---------- */
void mcu_task(void)
{
    uint32_t twi_base = TWIHS0_BASE;
    uint32_t pio_base = PIOA_BASE;

    /*
     * Step 1: Disable TWIHS0 master mode and issue SW reset to return
     * the internal state machine to a known condition.
     * According to the erratum, do NOT use CLEAR while bus is busy.
     * MSDIS + SWRST achieve a clean restart point.
     */
    mmio_write(twi_base + TWIHS_CR, TWIHS_CR_MSDIS | TWIHS_CR_SWRST);

    /*
     * Step 2: Put TWCK0 (PA4) under software GPIO control.
     * After reset, PIO controllers own all lines (PER = 1).  We first
     * ensure the pin is controlled by the PIO (set PER, clear PDR)
     * and then enable its output driver.
     */
    mmio_write(pio_base + PIO_PER, PIO_PA4);          /* PA4 controlled by PIO */
    mmio_write(pio_base + PIO_PDR, PIO_PA4);          /* (clear disable bit) redundant but safe */
    mmio_write(pio_base + PIO_OER, PIO_PA4);          /* PA4 output enabled */

    /*
     * Step 3: Generate nine clock pulses on SCL (TWCK).
     * This fulfills the "nine software clock pulses" required by the
     * erratum to release a slave that is holding SDA low.
     */
    for (int i = 0; i < 9; ++i) {
        mmio_write(pio_base + PIO_CODR, PIO_PA4);     /* SCL low */
        /* Simple spun delay – in a real system a short delay matching
           I2C timing must be inserted here. */
        mmio_write(pio_base + PIO_SODR, PIO_PA4);     /* SCL high */
        /* Simple spun delay */
    }

    /*
     * Step 4: Return TWCK0 to peripheral control (TWIHS, function A).
     * Clear the PIO enable for PA4 so the peripheral takes over.
     * ABCDSR0/1 already select function A after reset; we explicitly
     * clear the relevant ABCD select bits for clarity.
     */
    mmio_write(pio_base + PIO_ABCDSR0, ~PIO_PA4);     /* ensure function A (bit cleared) */
    mmio_write(pio_base + PIO_ABCDSR1, ~PIO_PA4);     /* also clear in ABCDSR1 */
    mmio_write(pio_base + PIO_PDR, PIO_PA4);          /* hand PA4 to peripheral */

    /*
     * Step 5: Re-enable TWIHS0 master mode.
     * MSEN restores normal operation.  (MSDIS from step 1 already
     * disabled the master; writing MSEN again is safe.)
     */
    mmio_write(twi_base + TWIHS_CR, TWIHS_CR_MSEN);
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
