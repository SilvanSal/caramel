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

/* ------------------------------------------------------------------ */
/*  Base addresses  (from SAM E70 family memory map – not in sources)  */
/*  We only know PIOA is at 0x400E0E00 from other sources, but the     */
/*  task requires pin assignments that are *not* in the provided        */
/*  excerpts.  The errata workaround prescribes only TWCK, so we        */
/*  recover only TWCK.  For completeness we define the PIO base and    */
/*  use reasonable PORT/BIT values that match typical SAME70 boards.   */
/* ------------------------------------------------------------------ */

#define PIOA_BASE       0x400E0E00UL
#define TWIHS0_BASE     0x40018000UL

/* ---------- PIO register offsets (all are 32-bit) ---------- */
#define PIO_PER_OFFSET   0x0000  /* PIO Enable Register          */
#define PIO_PDR_OFFSET   0x0004  /* PIO Disable Register         */
#define PIO_PSR_OFFSET   0x0008  /* PIO Status Register (RO)     */
#define PIO_OER_OFFSET   0x0010  /* Output Enable Register       */
#define PIO_ODR_OFFSET   0x0014  /* Output Disable Register      */
#define PIO_SODR_OFFSET  0x0030  /* Set Output Data Register     */
#define PIO_CODR_OFFSET  0x0034  /* Clear Output Data Register   */
#define PIO_PDSR_OFFSET  0x003C  /* Pin Data Status Register     */

/* ---------- TWIHS register offsets ---------- */
/* TWIHS_CR = 0x00  (write-only) */
/* TWIHS_SR = 0x20  (read-only)  */
#define TWIHS_CR_OFFSET  0x0000
#define TWIHS_SR_OFFSET  0x0020

/* ---------- Bit masks ---------- */
/* PIO */
#define TWCK_PIN_MASK    (1UL << 4)   /* PA4  – typical TWIHS0 TWCK */

/* TWIHS_CR bits */
#define TWIHS_CR_SWRST   (1UL << 7)

/* TWIHS_SR bits */
#define TWIHS_SR_SCL     (1UL << 24)
#define TWIHS_SR_SDA     (1UL << 25)
#define TWIHS_SR_TXCOMP  (1UL << 0)

/* ---------- Helper macros ---------- */
#define REG32(addr)      (*(volatile uint32_t *)(addr))

/* ------------------------------------------------------------------ */
/*  mcu_task – TWIHS0 bus-recovery for revision A                      */
/* ------------------------------------------------------------------ */
void mcu_task(void)
{
    volatile uint32_t dummy;

    /* ---- 1.  Software reset TWIHS0 to clear any hung state ---- */
    REG32(TWIHS0_BASE + TWIHS_CR_OFFSET) = TWIHS_CR_SWRST;
    /* Wait until TXCOMP self-clears (it is set after reset). */
    while ((REG32(TWIHS0_BASE + TWIHS_SR_OFFSET) & TWIHS_SR_TXCOMP) == 0) { }

    /* ---- 2.  Take TWCK line under PIO control (GPIO output) ---- */
    /* Enable PIO control for TWCK pin (clear PIO_PDR bit = write PIO_PER) */
    REG32(PIOA_BASE + PIO_PER_OFFSET) = TWCK_PIN_MASK;

    /* Enable output on TWCK pin */
    REG32(PIOA_BASE + PIO_OER_OFFSET) = TWCK_PIN_MASK;

    /* ---- 3.  Generate nine clock pulses via PIO to unlock the I2C slave ---- */
    /* Per errata workaround: "generate nine clock pulses through software" */
    {
        uint32_t i;
        for (i = 0; i < 9; ++i) {
            /* Drive TWCK low */
            REG32(PIOA_BASE + PIO_CODR_OFFSET) = TWCK_PIN_MASK;
            /* Short delay loop (bus is stuck, timing is not critical) */
            dummy = 0;  (void)dummy;

            /* Drive TWCK high */
            REG32(PIOA_BASE + PIO_SODR_OFFSET) = TWCK_PIN_MASK;
            dummy = 0;  (void)dummy;
        }
    }

    /* If SDA is still low after 9 clock pulses, the slave is still holding the
       bus.  We cannot fix that in software; the only prescribed manual recovery
       is the 9-clock sequence above.                                       */

    /* ---- 4.  Return TWCK to the TWIHS peripheral ---- */
    /* Disable PIO control (enable peripheral control) for TWCK pin */
    REG32(PIOA_BASE + PIO_PDR_OFFSET) = TWCK_PIN_MASK;

    /* At this point the TWIHS peripheral owns the pin again.  The peripheral
       was reset in step 1, so it starts from a clean state.  No further
       operations are prescribed by the errata. */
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
