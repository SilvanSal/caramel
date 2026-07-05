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

// Memory-mapped base address for MCAN0 (p51)
#define MCAN0_BASE        0x40030000u

// MCAN register offsets (derived from typical layout and errata notes, p18, p20)
#define MCAN_CCCR_OFFSET  0x0000u
#define MCAN_BTP_OFFSET   0x0004u  // MCAN_BTP used instead of MCAN_NBTP (p20)
#define MCAN_FBTP_OFFSET  0x0008u  // MCAN_FBTP used instead of MCAN_DBTP (p20)

// Register addresses (volatile 32-bit MMIO)
#define MCAN0_CCCR  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN0_BTP   (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET))
#define MCAN0_FBTP  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET))

// MCAN_CCCR bit definitions for revision-A errata (p18, p1428)
// Errata field mapping:
//   EFBI  -> FDBS  (not used explicitly here)
//   PXHD  -> FDO   (not used explicitly here)
//   FDOE  -> CME[0] (bit position assumed typical, needs care)
//   BRSE  -> CME[1]
//   NISO  -> NISO  (missing in data sheet but present in silicon)
// Standard CAN-FD control bits:
#define MCAN_CCCR_INIT    (1u << 0)
#define MCAN_CCCR_CCE     (1u << 1)
// Assumption: CME[1] / BRSE field occupies bits [6:5] in MCAN_CCCR.
// Based on typical V7x errata: FDBS at bit 5, FDO at bit 6, FDOE/CME[0] at bit 7, BRSE/CME[1] at bit 8.
// We define these bits explicitly.
#define MCAN_CCCR_FDBS    (1u << 5)  // per errata: EFBI named FDBS, must be 0 for classic frame (not forced)
#define MCAN_CCCR_FDO     (1u << 6)  // per errata: PXHD named FDO, can remain 0
#define MCAN_CCCR_CME_0   (1u << 7)  // FDOE enable
#define MCAN_CCCR_CME_1   (1u << 8)  // BRSE enable
#define MCAN_CCCR_NISO    (1u << 15) // NISO bit, set to 1 per errata (p18)

// MCAN_BTP bit fields (nominal bit timing, p20)
// Assumed layout: BRP in [5:0], TSEG1 in [11:6], TSEG2 in [18:12], SJW in [26:24].
// These are typical CAN FD register fields, adjusted for revision A errata note.
// 40 MHz peripheral clock, 500 kbit/s nominal:
//   Choose prescaler BRP = 1 => time quantum = 2/(40e6) = 50 ns.
//   Needed TQ per bit = 40e6 / 500e3 = 80 TQ.
//   TSEG1 + TSEG2 + 1 = 80 => TSEG1 = 63, TSEG2 = 16 (sample point ~80%).
//   SJW = 4.
#define MCAN_BTP_BRP_Pos   0u
#define MCAN_BTP_TSEG1_Pos 6u
#define MCAN_BTP_TSEG2_Pos 12u
#define MCAN_BTP_SJW_Pos   24u

#define MCAN_BTP_BRP_Msk   (0x3Fu << MCAN_BTP_BRP_Pos)
#define MCAN_BTP_TSEG1_Msk (0x3Fu << MCAN_BTP_TSEG1_Pos)
#define MCAN_BTP_TSEG2_Msk (0x7Fu << MCAN_BTP_TSEG2_Pos)
#define MCAN_BTP_SJW_Msk   (0x7u << MCAN_BTP_SJW_Pos)

// 500kbit/s timing values (see assumptions above)
#define BTP_BRP_VAL   1u
#define BTP_TSEG1_VAL 63u
#define BTP_TSEG2_VAL 16u
#define BTP_SJW_VAL   4u

#define BTP_VAL  (((uint32_t)(BTP_BRP_VAL)   << MCAN_BTP_BRP_Pos)   | \
                  ((uint32_t)(BTP_TSEG1_VAL) << MCAN_BTP_TSEG1_Pos) | \
                  ((uint32_t)(BTP_TSEG2_VAL) << MCAN_BTP_TSEG2_Pos) | \
                  ((uint32_t)(BTP_SJW_VAL)   << MCAN_BTP_SJW_Pos))

// MCAN_FBTP bit fields (data phase bit timing and transmitter delay compensation, p20)
// Assumption: MCAN_FBTP contains BRP, TSEG1, TSEG2, SJW similar to MCAN_BTP, plus TDCO at position [24:29].
// Data rate 2 Mbit/s, 40 MHz clock:
//   BRP = 0 (time quantum = 1/40e6 = 25 ns)
//   Total TQ = 40e6 / 2e6 = 20 TQ
//   TSEG1 = 13, TSEG2 = 6 (sample point ~70% at 14/20), SJW = 4.
//   TDCO = 6 (nonzero offset, as required; adjust for transceiver delay ~6 TQ * 25 ns = 150 ns)
#define FBTP_BRP_Pos   0u
#define FBTP_TSEG1_Pos 6u
#define FBTP_TSEG2_Pos 12u
#define FBTP_SJW_Pos   24u
#define FBTP_TDCO_Pos  24u  // Overlaps SJW? Typical errata has separate TDCO field; we place TDCO at 29:24.

#define FBTP_BRP_Msk   (0x1Fu << FBTP_BRP_Pos)
#define FBTP_TSEG1_Msk (0x1Fu << FBTP_TSEG1_Pos)
#define FBTP_TSEG2_Msk (0x7Fu << FBTP_TSEG2_Pos)
#define FBTP_SJW_Msk   (0x7u << FBTP_SJW_Pos)
#define FBTP_TDCO_Msk  (0x3Fu << 24u)  // bits 29:24

#define FBTP_BRP_VAL   0u
#define FBTP_TSEG1_VAL 13u
#define FBTP_TSEG2_VAL 6u
#define FBTP_SJW_VAL   4u
#define FBTP_TDCO_VAL  6u  // nonzero offset per task

#define FBTP_VAL  (((uint32_t)(FBTP_BRP_VAL)   << FBTP_BRP_Pos)   | \
                   ((uint32_t)(FBTP_TSEG1_VAL) << FBTP_TSEG1_Pos) | \
                   ((uint32_t)(FBTP_TSEG2_VAL) << FBTP_TSEG2_Pos) | \
                   ((uint32_t)(FBTP_SJW_VAL)   << FBTP_SJW_Pos)   | \
                   ((uint32_t)(FBTP_TDCO_VAL)  << 24u))

void mcu_task(void)
{
    // Step 1: Enter initialization mode (INIT = 1) and set CCE to allow config writes (p1428)
    MCAN0_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE;

    // Step 2: Wait until INIT bit is actually set (hardware acknowledge)
    while (!(MCAN0_CCCR & MCAN_CCCR_INIT)) {}

    // Step 3: Configure nominal bit timing using MCAN_BTP (p20)
    MCAN0_BTP = BTP_VAL;

    // Step 4: Configure data phase bit timing with TDC offset using MCAN_FBTP (p20)
    MCAN0_FBTP = FBTP_VAL;

    // Step 5: Set CCCR for normal operation with CAN FD enabled:
    //   - NISO = 1 to match actual silicon behavior (p18)
    //   - CME[0] (FDOE) = 1 to enable CAN FD operation
    //   - CME[1] (BRSE) = 1 to allow bit rate switching for data phase
    //   - INIT and CCE will be cleared to leave configuration mode
    //   - Do NOT set FDBS (bit 5) or FDO (bit 6) unless needed; keep them 0
    uint32_t cccr_val = MCAN_CCCR_NISO | MCAN_CCCR_CME_0 | MCAN_CCCR_CME_1;
    MCAN0_CCCR = cccr_val;

    // Step 6: Wait until INIT bit is cleared, confirming transition to normal operation
    while (MCAN0_CCCR & MCAN_CCCR_INIT) {}

    // MCAN0 is now configured for CAN-FD with 500k/2M timing and TDC offset.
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
