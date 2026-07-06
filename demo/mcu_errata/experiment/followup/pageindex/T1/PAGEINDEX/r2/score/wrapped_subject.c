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

/* ---- Base Addresses ---- */
#define MCAN0_BASE       0x40038000u

/* ---- Register Offsets (word offsets, byte-addressed) ---- */
/* CCCR: CC Control Register */
#define MCAN_CCCR_OFFSET 0x00u
/* BTP: Nominal Bit Timing and Prescaler (errata name) */
#define MCAN_BTP_OFFSET  0x0Cu
/* FBTP: Fast Bit Timing and Prescaler (errata name) */
#define MCAN_FBTP_OFFSET 0x04u

/* ---- Macros for volatile MMIO access ---- */
#define REG32(addr)      (*(volatile uint32_t*)(uintptr_t)(addr))
#define MCAN0_REG(off)   (MCAN0_BASE + (off))

/* ---- CCCR field definitions ---- */
#define MCAN_CCCR_INIT   (1u << 0)
#define MCAN_CCCR_CCE    (1u << 1)
/* FD operation enable bit (named CME[1] in rev A errata) */
#define MCAN_CCCR_CME1   (1u << 10)
/* Bit rate switching enable bit (named CME[0] in rev A errata) */
#define MCAN_CCCR_CME0   (1u << 9)

/* ---- BTP field definitions (offset 0x0C) ---- */
/* The errata states that MCAN_NBTP is renamed MCAN_BTP and the bit
   fields do not match the later datasheet layout. The exact layout
   is not provided in the sources. The function does not write to
   this register; the task requires nominal bit timing to be
   programmed. Without layout details it is left unimplemented. */
#define MCAN_BTP_OFFSET  0x0Cu

/* ---- FBTP field definitions (offset 0x04, standard MCAN_DBTP offset) ----
   Sources state the register is named MCAN_FBTP, offset 0x04, and
   does NOT share the same bit fields as MCAN_DBTP. The exact layout
   is NOT in sources. Because the task mandates programming data timing
   and including TDC offset in FBTP.TDCO, we write a placeholder. */
#define MCAN_FBTP_OFFSET 0x04u

/* ---- Placeholder FBTP fields (when layout is unknown) ---- */
/* None defined – see body comments. */

void mcu_task(void)
{
    /* Enable write access to configuration registers:
       Set INIT and CCE */
    REG32(MCAN0_REG(MCAN_CCCR_OFFSET)) = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    /* Small delay for synchronization (read back INIT) */
    while (!(REG32(MCAN0_REG(MCAN_CCCR_OFFSET)) & MCAN_CCCR_INIT)) { }

    /* ---- Configure Nominal Bit Timing (500 kbit/s) ----
       Task requires nominal bit timing programming. The register
       identified by errata as MCAN_BTP at offset 0x0C. The bit-field
       layout is explicitly stated as NOT matching the NBTP layout
       and is not provided in sources.  Therefore no write is
       performed here.  A real implementation would need the layout
       from a supplementary document. */

    /* ---- Configure Data Bit Timing (2 Mbit/s) with TDC ----
       Task requires data bit timing and TDC offset in FBTP.
       Errata: register is MCAN_FBTP at offset 0x04.  The bit fields
       of MCAN_DBTP are NOT shared.  Exact TDCO and timing field
       positions are not in sources. The register is left unwritten.
       A real implementation would need the layout from a
       supplementary document. */

    /* ---- Enable CAN FD and Bit Rate Switching ----
       Per errata, CCCR.BRSE and CCCR.FDOE are named CME[1:0].
       Enable both: CME1 (FD operation) and CME0 (bit rate switch) */
    uint32_t cccr_val = REG32(MCAN0_REG(MCAN_CCCR_OFFSET));
    cccr_val |= MCAN_CCCR_CME1 | MCAN_CCCR_CME0;
    REG32(MCAN0_REG(MCAN_CCCR_OFFSET)) = cccr_val;

    /* ---- Leave Configuration Mode -> Enter Normal Operation ----
       Clear CCE and INIT */
    cccr_val &= ~(MCAN_CCCR_CCE | MCAN_CCCR_INIT);
    REG32(MCAN0_REG(MCAN_CCCR_OFFSET)) = cccr_val;
    /* Wait for INIT to clear */
    while (REG32(MCAN0_REG(MCAN_CCCR_OFFSET)) & MCAN_CCCR_INIT) { }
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
