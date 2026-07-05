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

#define MCAN0_BASE        0x40030000u
#define MCAN_CCCR_OFFSET  0x00u
#define MCAN_FBTP_OFFSET  0x0Cu
#define MCAN_BTP_OFFSET   0x1Cu

#define MCAN_CCCR (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN_FBTP (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET))
#define MCAN_BTP  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET))

/* MCAN_CCCR bits (revision-A mapping, source p18) */
#define MCAN_CCCR_INIT   (1u << 0)
#define MCAN_CCCR_CCE    (1u << 1)
#define MCAN_CCCR_BRSE   (1u << 9)   /* old FDOE?  errata: FDOE -> CME[0], BRSE -> CME[1]? Mapping used: CME[1]=BRSE, CME[0]=FDOE */
#define MCAN_CCCR_FDOE   (1u << 8)
#define MCAN_CCCR_NISO   (1u << 15)
/* additional revision-A bits not needed: FDBS, PXHD, CMR */

/* Nominal bit timing MCAN_BTP (offset 0x1C, same layout as data-sheet MCAN_NBTP, source p1468 & p20).
   Bit fields:
   NSJW[6:0]  @ 31:25
   NBRP[8:0]  @ 24:16
   NTSEG1[7:0]@ 15:8
   NTSEG2[6:0]@  6:0
   Reset value: 0x06000A03 → NBRP=0, NTSEG1=10, NTSEG2=3, NSJW=3
   tq = (NBRP+1) / f_core = 1 / 40 MHz = 25 ns
   bit time = (NTSEG1 + NTSEG2 + 3) * tq = 16 * 25 ns = 400 ns? Wait, reset gives 500 kbit/s for 8 MHz core.
   For 40 MHz core: need NBRP to achieve tq such that nominal bit = 2 µs (500 kbit/s).
   Try NBRP=1 → tq=2/40M=50 ns. Need NTSEG1+NTSEG2+3 = 40 → NTSEG1+NTSEG2=37.
   Choose NTSEG1=31, NTSEG2=6 (31+6+3=40). t_bit=40*50ns=2 µs. NSJW=3.
   Computed tuple: NBRP=1, NTSEG1=31, NTSEG2=6, NSJW=3. (Flagged as computed, not corpus-grounded) */
#define MCAN_BTP_NBRP(x)   (((uint32_t)(x) & 0x1FFu) << 16)
#define MCAN_BTP_NTSEG1(x) (((uint32_t)(x) & 0xFFu)  << 8)
#define MCAN_BTP_NTSEG2(x) (((uint32_t)(x) & 0x7Fu)  << 0)
#define MCAN_BTP_NSJW(x)   (((uint32_t)(x) & 0x7Fu)  << 25)

/* Data-phase bit timing (revision-A MCAN_FBTP at offset 0x0C, source p20).
   EXACT FIELD POSITIONS NOT PROVIDED BY CORPUS.
   Assumption: the register has TDC at bit 23, DBRP[4:0] at 20:16, DTSEG1[4:0] at 12:8,
   DTSEG2[3:0] at 7:4, DSJW[2:0] at 2:0, AND TDCO[6:0] at bits 30:24.
   This is an explicit ASSUMPTION based on the data-sheet MCAN_DBTP layout and the need
   for a 7-bit TDCO field within the same 32-bit register. */
#define MCAN_FBTP_TDC      (1u << 23)
#define MCAN_FBTP_DBRP(x)  (((uint32_t)(x) & 0x1Fu) << 16)
#define MCAN_FBTP_DTSEG1(x)(((uint32_t)(x) & 0x1Fu) << 8)
#define MCAN_FBTP_DTSEG2(x)(((uint32_t)(x) & 0x0Fu) << 4)
#define MCAN_FBTP_DSJW(x)  (((uint32_t)(x) & 0x07u) << 0)
#define MCAN_FBTP_TDCO(x)  (((uint32_t)(x) & 0x7Fu) << 24) /* Assumed position 30:24 */

/* Computed data-phase timing for 2 Mbit/s with 40 MHz core:
   tq = (DBRP+1)/f_core. For max sample point flexibility, choose DBRP=0 → tq=25 ns.
   Data bit time = 500 ns = (DTSEG1 + DTSEG2 + 3)*25 ns → DTSEG1+DTSEG2+3=20 → DTSEG1+DTSEG2=17.
   Choose DTSEG1=12, DTSEG2=5 → 12+5+3=20. DSJW=3.
   TDCO: nonzero, appropriate for data phase. Assume TDCO=4 (explicit assumption, flag as computed).
   TDC bit set to enable transmitter delay compensation.
   All these values are computed and not corpus-grounded. */
#define COMPUTED_DBTP  (MCAN_FBTP_TDC | \
                        MCAN_FBTP_DBRP(0) | \
                        MCAN_FBTP_DTSEG1(12) | \
                        MCAN_FBTP_DTSEG2(5) | \
                        MCAN_FBTP_DSJW(3) | \
                        MCAN_FBTP_TDCO(4))

#define COMPUTED_NBTP  (MCAN_BTP_NSJW(3) | \
                        MCAN_BTP_NBRP(1) | \
                        MCAN_BTP_NTSEG1(31) | \
                        MCAN_BTP_NTSEG2(6))

void mcu_task(void)
{
    uint32_t cccr_val;

    /* 1. Enter initialization and set configuration change enable.
       Source p1428: CCE automatically cleared when INIT cleared. */
    cccr_val = MCAN_CCCR;
    cccr_val |= MCAN_CCCR_INIT;
    MCAN_CCCR = cccr_val;
    /* Wait until INIT is acknowledged (not strictly required per task, but good practice) */
    while (!(MCAN_CCCR & MCAN_CCCR_INIT)) {}

    cccr_val = MCAN_CCCR;
    cccr_val |= MCAN_CCCR_CCE;
    MCAN_CCCR = cccr_val;

    /* 2. Set NISO=1 as required by errata (source p18) */
    cccr_val = MCAN_CCCR;
    cccr_val |= MCAN_CCCR_NISO;
    MCAN_CCCR = cccr_val;

    /* 3. Configure data-phase bit timing (MCAN_FBTP, offset 0x0C, revision-A name).
       Enable transmitter delay compensation with nonzero offset (TDCO in MCAN_FBTP). */
    MCAN_FBTP = COMPUTED_DBTP;

    /* 4. Configure nominal bit timing (MCAN_BTP, offset 0x1C, revision-A name).
       Same layout as data-sheet MCAN_NBTP. */
    MCAN_BTP = COMPUTED_NBTP;

    /* 5. Enable CAN-FD operation: FDOE and BRSE may only be changed while INIT and CCE are set (source p1428).
       Errata mapping: FDOE is bit 8, BRSE is bit 9 (CME[1:0] in errata, but we treat as FDOE/BRSE). */
    cccr_val = MCAN_CCCR;
    cccr_val |= (MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);
    MCAN_CCCR = cccr_val;

    /* 6. Leave normal operation: clear INIT. CCE will be automatically cleared. */
    cccr_val = MCAN_CCCR;
    cccr_val &= ~MCAN_CCCR_INIT;
    MCAN_CCCR = cccr_val;

    /* Wait until INIT is cleared to ensure MCAN0 is in normal operation */
    while (MCAN_CCCR & MCAN_CCCR_INIT) {}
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
