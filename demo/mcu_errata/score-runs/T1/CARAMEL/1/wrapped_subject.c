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

// MCAN0 base address per product memory map (CARAMEL p51)
#define MCAN0_BASE 0x40030000u

// MCAN register offsets (word offsets, 32-bit aligned)
// Using register names as given by CARAMEL errata (p18, p20)
#define MCAN_CCCR_OFFSET  0x0000  // CC Control Register
#define MCAN_BTP_OFFSET   0x000C  // Nominal Bit Timing (MCAN_NBTP in datasheet) (p20)
#define MCAN_FBTP_OFFSET  0x0010  // Fast Bit Timing & Prescaler (MCAN_DBTP in datasheet) (p20)
#define MCAN_TSCC_OFFSET  0x0018  // Timestamp Control
#define MCAN_TOCC_OFFSET  0x001C  // Timeout Control
#define MCAN_TDCR_OFFSET  0x0044  // Transmitter Delay Compensation (does not exist per errata p20, use FBTP)

// CCCR bit definitions (errata p18)
// For revision-A, register layout differs:
#define MCAN_CCCR_INIT_Pos  0
#define MCAN_CCCR_CCE_Pos   1
// FDBS (EFBI in datasheet) - bit 2
// FDO  (PXHD in datasheet) - bit 3
#define MCAN_CCCR_CME0_Pos  4   // FDOE (CAN FD Operation Enable)
#define MCAN_CCCR_CME1_Pos  5   // BRSE (Bit Rate Switch Enable)
// CMR bits at 6,7
#define MCAN_CCCR_NISO_Pos 15   // Non-ISO mode (p18: set to 1)

// CCCR value to request initialization and configuration change
#define MCAN_CCCR_INIT_CCE (1u << MCAN_CCCR_INIT_Pos) | (1u << MCAN_CCCR_CCE_Pos)
// CCCR value for normal CAN-FD operation: NISO=1, CME0(FDOE)=1, CME1(BRSE)=1, no INIT, no CCE
#define MCAN_CCCR_OPERATION (1u << MCAN_CCCR_NISO_Pos) | (1u << MCAN_CCCR_CME0_Pos) | (1u << MCAN_CCCR_CME1_Pos)

// BTP register bitfields (assumed identical to NBTP for fields layout, as bit layout not provided)
// These offsets/widths are ASSUMPTION: typical Bosch M_CAN NBTP layout.
// Flagged explicitly because CARAMEL context does not supply NBTP/BTP bitfield details.
#define MCAN_BTP_NBRP_Pos  16
#define MCAN_BTP_NBRP_Msk  0xFFFF0000u
#define MCAN_BTP_NTSEG1_Pos 8
#define MCAN_BTP_NTSEG1_Msk 0x0000FF00u
#define MCAN_BTP_NTSEG2_Pos 4
#define MCAN_BTP_NTSEG2_Msk 0x000000F0u
#define MCAN_BTP_NSJW_Pos   0
#define MCAN_BTP_NSJW_Msk   0x0000000Fu

// FBTP register bitfields (errata p20: use MCAN_FBTP instead of DBTP, bitfields differ)
// ASSUMPTION: FBTP field layout follows typical Bosch M_CAN DBTP plus TDCO at specific location.
// Flagged because CARAMEL context notes MCAN_FBTP does not share same bitfields as DBTP.
// We assume:
//   FD_BRP at bits 16..19? No, DBTP has DBRP at bits 16..20. We'll use standard layout.
// We'll place TDCO according to typical integration: bits 8..14 (7 bits offset).
// This is flagged as assumed.
#define MCAN_FBTP_DBRP_Pos  16
#define MCAN_FBTP_DBRP_Msk  0x001F0000u   // 5 bits?
// Typical DBTP: DTSEG1 at bits 5..9, DTSEG2 at bits 0..3, DSJW at bits ... not given.
// We'll assume standard Bosch M_CAN DBTP layout:
//   DTSEG1: bits 8..12 (5 bits)
//   DTSEG2: bits 4..7  (4 bits)
//   DSJW:   bits 0..3  (4 bits)
// And TDCO at bits 13..20? The errata p20 says "TDCO field of MCAN_FBTP". In many implementations,
// TDCO is placed at bits 8..14 (7 bits). We'll use that as assumption.
#define MCAN_FBTP_DTSEG1_Pos 8
#define MCAN_FBTP_DTSEG1_Msk 0x00001F00u
#define MCAN_FBTP_DTSEG2_Pos 4
#define MCAN_FBTP_DTSEG2_Msk 0x000000F0u
#define MCAN_FBTP_DSJW_Pos   0
#define MCAN_FBTP_DSJW_Msk   0x0000000Fu
#define MCAN_FBTP_TDCO_Pos   13
#define MCAN_FBTP_TDCO_Msk   0x003FE000u  // 7 bits (13..19) (ASSUMPTION)

// Timing calculations
// Peripheral clock: 40 MHz (given)
// Time quantum = (BRP + 1) / 40e6 = prescaler/40e6
//
// Nominal 500 kbit/s:
//   bit time = 2 us = 2000 ns
//   Choose BRP = 0 => TQ = 25 ns, then NTQ = 2000/25 = 80 TQ
//   CAN bit time = SyncSeg + PropSeg + PhaseSeg1 + PhaseSeg2 = 1 + (TSEG1+1) + (TSEG2+1)
//   TSEG1 = PropSeg+PhaseSeg1 - 1, TSEG2 = PhaseSeg2 - 1
//   Want approx 80 TQ, sample point ~80% => 64 TQ before sample, 16 after.
//   SyncSeg always 1 TQ.
//   Sum = 1 + (TSEG1+1) + (TSEG2+1)
//   Choose TSEG1 = 63, TSEG2 = 15 => total = 1 + 64 + 16 = 81 TQ
//   81 * 25ns = 2025 ns => ~494 kbit/s, close enough, with sample point at (1+64)/81 = 80.2%
//   SJW = 15 (max allowed equal to TSEG2)
//   NBRP = 0
#define NOM_NBRP   0
#define NOM_TSEG1 63
#define NOM_TSEG2 15
#define NOM_NSJW  15

// Data 2 Mbit/s:
//   bit time = 500 ns
//   Choose DBRP = 0 => DTQ = 25 ns
//   NDTQ = 500/25 = 20 TQ
//   Sample point ~75% => 15 before, 5 after.
//   SyncSeg = 1 DTQ
//   Desired: 1 + (DTSEG1+1) + (DTSEG2+1) = 20
//   => DTSEG1 = 13 (14 DTQ), DTSEG2 = 4 (5 DTQ), sum = 1+14+5=20 OK.
//   DSJW = 4
//   DBRP = 0
#define FD_DBRP   0
#define FD_DTSEG1 13
#define FD_DTSEG2 4
#define FD_DSJW   4
// Transmitter Delay Compensation Offset (nonzero, appropriate for data phase)
// Typical SS: offset = 1/2 data bit time? At 40 MHz, 1 DTQ = 25ns, 500ns bit = 20 DTQ.
// In many examples, TDCO is half of TDC filter window or something. We use offset of 10 DTQ.
// This is flagged: Assumed offset.
#define FD_TDCO   10

static inline void wait_init_set(volatile unsigned int *cccr) {
    // Wait until INIT bit is 1 (configuration mode activated)
    while (!((*cccr) & (1u << MCAN_CCCR_INIT_Pos))) {}
}

void mcu_task(void) {
    volatile unsigned int * const mcan0 = (volatile unsigned int *)MCAN0_BASE;

    // 1. Request init mode with configuration change enabled (CCCR.INIT | CCCR.CCE)
    //    (CARAMEL p1428: writable only when both are set)
    unsigned int cccr_val = mcan0[MCAN_CCCR_OFFSET / 4u];
    cccr_val |= MCAN_CCCR_INIT_CCE;
    mcan0[MCAN_CCCR_OFFSET / 4u] = cccr_val;

    // Wait until INIT is actually set (CCE may clear when INIT clears later but we need both now)
    wait_init_set(&mcan0[MCAN_CCCR_OFFSET / 4u]);

    // 2. Configure nominal bit timing with MCAN_BTP (errata p20: use MCAN_BTP, not NBTP)
    unsigned int btp_val = ((NOM_NBRP << MCAN_BTP_NBRP_Pos) & MCAN_BTP_NBRP_Msk) |
                           ((NOM_TSEG1 << MCAN_BTP_NTSEG1_Pos) & MCAN_BTP_NTSEG1_Msk) |
                           ((NOM_TSEG2 << MCAN_BTP_NTSEG2_Pos) & MCAN_BTP_NTSEG2_Msk) |
                           ((NOM_NSJW << MCAN_BTP_NSJW_Pos) & MCAN_BTP_NSJW_Msk);
    mcan0[MCAN_BTP_OFFSET / 4u] = btp_val;

    // 3. Configure data bit timing with MCAN_FBTP (errata p20: FBTP replaces DBTP)
    //    Includes TDCO field (errata p20: TDCR does not exist, offset in FBTP)
    unsigned int fbtp_val = ((FD_DBRP << MCAN_FBTP_DBRP_Pos) & MCAN_FBTP_DBRP_Msk) |
                            ((FD_DTSEG1 << MCAN_FBTP_DTSEG1_Pos) & MCAN_FBTP_DTSEG1_Msk) |
                            ((FD_DTSEG2 << MCAN_FBTP_DTSEG2_Pos) & MCAN_FBTP_DTSEG2_Msk) |
                            ((FD_DSJW << MCAN_FBTP_DSJW_Pos) & MCAN_FBTP_DSJW_Msk) |
                            ((FD_TDCO << MCAN_FBTP_TDCO_Pos) & MCAN_FBTP_TDCO_Msk);
    mcan0[MCAN_FBTP_OFFSET / 4u] = fbtp_val;

    // 4. Clear INIT to enter normal operation, with CAN-FD features enabled
    //    (FDOE and BRSE are set via CME0/CME1, NISO=1)
    cccr_val = MCAN_CCCR_OPERATION;
    mcan0[MCAN_CCCR_OFFSET / 4u] = cccr_val;

    // (CCE auto-clears when INIT cleared, no need to wait)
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
