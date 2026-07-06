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

// Base addresses (p51)
#define MCAN0_BASE 0x40030000u

// MCAN register offsets (revision-B names used as enumeration anchors)
// Revision-A naming per errata 10.8, 10.9: MCAN_DBTP -> MCAN_FBTP, MCAN_NBTP -> MCAN_BTP
#define MCAN_CCCR_OFFSET  0x00u  // Control register
#define MCAN_FBTP_OFFSET  0x0Cu  // Fast (data-phase) Bit Timing & Prescaler (rev-A name, p20)
#define MCAN_BTP_OFFSET   0x1Cu  // (Nominal) Bit Timing & Prescaler (rev-A name, p20)
#define MCAN_CCCR_OFFSET  0x00u

// Derived register addresses
#define MCAN0_CCCR  (*(volatile uint32_t*)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN0_FBTP  (*(volatile uint32_t*)(MCAN0_BASE + MCAN_FBTP_OFFSET))
#define MCAN0_BTP   (*(volatile uint32_t*)(MCAN0_BASE + MCAN_BTP_OFFSET))

// MCAN_CCCR (rev-A) layout and masks (p18)
// NISO missing (default assumed not matching, p18 says set NISO to 1 on affected silicon)
// For rev-A, NISO bit does not exist. We skip setting NISO.
#define MCAN_CCCR_INIT   (1u << 0)   // Initialization
#define MCAN_CCCR_CCE    (1u << 1)   // Configuration Change Enable
// BRSE and FDOE are CME[1:0] on rev-A (p18)
// CMR bits: CMR[1:0] at 10:9? Bound says "CMR[1:0] bits are present" but not their function/offset.
// Assuming CME is a rename of BRSE/FDOE. Per p1428, FDOE (CAN-FD Operation Enable) and BRSE (Bit Rate Switch Enable);
// On rev-A (p18) "BRSE and FDOE are named CME[1:0]".
// Data sheet rev-B: FDOE=bit 8, BRSE=bit 9.
#define MCAN_CCCR_FDOE_CME (1u << 8)  // CAN-FD Operation Enable (CME on rev-A)
#define MCAN_CCCR_BRSE_CME (1u << 9)  // Bit Rate Switch Enable (CME on rev-A)
// PXHD is named FDO (p18)
#define MCAN_CCCR_FDO      (1u << 12) // FD Operation (PXHD on rev-B? p18 claims PXHD renamed FDO)
// EFBI is named FDBS (p18)
#define MCAN_CCCR_FDBS     (1u << 13) // FD Bit Rate Switch? (p18) - only needed if FD mode change during operation? Not required for config.

// MCAN_BTP (rev-A name for MCAN_NBTP) layout (p1468, p20)
// Nominal timing register (offset 0x1C)
// Layout identical to rev-B MCAN_NBTP:
// NSJW[6:0] at 31:25, NBRP[8:0] at 24:16, NTSEG1[7:0] at 15:8, NTSEG2[6:0] at 6:0.
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG2_Pos 0u

// MCAN_FBTP (rev-A) layout: p20, caramel arm-context (CMSIS-derived)
// FSJW[1:0] at 1:0
// FTSEG2[3:0] at 6:4 (3 bits width? source says bits 6:4 width 3, that's 3 bits)
// FTSEG1[4:0] at 11:8 (bits 11:8 width 4)
// FBRP[4:0] at 20:16 width 5
// TDC        at 23
// TDCO[4:0]  at 28:24 width 5
#define MCAN_FBTP_FSJW_Pos   0u
#define MCAN_FBTP_FTSEG2_Pos 4u
#define MCAN_FBTP_FTSEG1_Pos 8u
#define MCAN_FBTP_FBRP_Pos   16u
#define MCAN_FBTP_TDC_Pos    23u
#define MCAN_FBTP_TDCO_Pos   24u

// Bit timing calculations:
// CAN core clock (peripheral clock) = 40 MHz.
// Time quantum tq = (Prescaler + 1) / 40e6.
// Bit time = (SyncSeg + PropSeg + PhaseSeg1 + PhaseSeg2) tq = (1 + TSEG1 + TSEG2 + 1?) Datasheet: "NTSEG1 + NTSEG2 + 3"
// So total bit time = NTSEG1 + NTSEG2 + 3 tq.
// Target: 500 kbit/s nominal.
// Nominal bit time = 2 us = 80 tq at 40 MHz? 40 MHz -> tq base = 25 ns.
// NBRP = 0 -> tq = 25 ns. Total tq needed = 2000 ns / 25 ns = 80 tq.
// NTSEG1 + NTSEG2 + 3 = 80 -> NTSEG1 + NTSEG2 = 77.
// Sample point ~80%: (1 + NTSEG1) / (NTSEG1 + NTSEG2 + 3) = (1 + NTSEG1) / 80 = 0.8 -> NTSEG1 = 63, NTSEG2 = 14.
// DSJW usually small. Set NSJW = 7.
// NBRP = 0.

// Data-phase: 2 Mbit/s -> bit time = 500 ns = 20 tq at 25 ns tq (DBRP=0) or adjust prescaler.
// With DBRP=0: DTSEG1 + DTSEG2 + 3 = 20 -> DTSEG1 + DTSEG2 = 17.
// Sample point ~75% -> (1+DTSEG1)/20 = 0.75 -> DTSEG1 = 14, DTSEG2 = 3.
// DBRP=0.
// For rev-A, fields are FTSEG1 (4 bits), FTSEG2 (3 bits).
// FTSEG1 max = 15 (4 bits). FTSEG2 max = 7 (3 bits).
// 14 fits FTSEG1 (max 15). 3 fits FTSEG2 (max 7).
// FSJW = 3 (max 3? FSJW width 2 bits -> max 3). Set FSJW = 3.

// TDCO: According to bound claim, TDCO is a 7-bit field in MCAN_TDCR on rev-B, but on rev-A it's 5 bits in MCAN_FBTP (bits 28:24, width 5).
// "Include transmitter delay compensation with a nonzero offset appropriate for the data phase."
// CAN core clock = 40 MHz. TDCO unit is CAN core clock periods.
// TDCO max = 31 (5 bits). Choose a nonzero value, e.g., TDCO = 8.
// TDC enable bit must be set.

// Assumptions flagged per instructions:
// NBRP = 0, NTSEG1 = 63, NTSEG2 = 14, NSJW = 7
// FBRP = 0, FTSEG1 = 14, FTSEG2 = 3, FSJW = 3
// TDCO = 8 (nonzero offset)
// FDOE and BRSE bits are mapped to rev-A CME bits at the same bit positions as rev-B (bit 8, bit 9) per errata name change.
// CMR bits, NISO bit not used.

void mcu_task(void)
{
    // 1. Enter initialization mode with CCE
    // Rev-A MCAN_CCCR bit definitions: INIT, CCE.
    MCAN0_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    // Wait for INIT to be set (hardware ensures CCE set implies INIT set; but checks recommended)
    while (!(MCAN0_CCCR & MCAN_CCCR_INIT)) {}

    // 2. Configure nominal bit timing for 500 kbit/s using MCAN_BTP (rev-A name for MCAN_NBTP)
    // ASSUMPTION: 40 MHz clock, NBRP=0 -> tq=25ns. NTSEG1=63, NTSEG2=14 gives 80 tq = 2 us = 500 kbit/s.
    // NSJW=7.
    uint32_t nbtp_val = ((uint32_t)(7u)  << MCAN_BTP_NSJW_Pos)   | // NSJW
                        ((uint32_t)(0u)  << MCAN_BTP_NBRP_Pos)    | // NBRP (0)
                        ((uint32_t)(63u) << MCAN_BTP_NTSEG1_Pos)  | // NTSEG1 (63)
                        ((uint32_t)(14u) << MCAN_BTP_NTSEG2_Pos);   // NTSEG2 (14)
    MCAN0_BTP = nbtp_val;

    // 3. Configure data-phase bit timing for 2 Mbit/s using MCAN_FBTP (rev-A name for MCAN_DBTP with different bit fields)
    // ASSUMPTION: DBRP=0 -> tq=25ns. FTSEG1=14, FTSEG2=3, FSJW=3.
    // TDC enabled, TDCO offset = 8 (nonzero, appropriate for data phase).
    uint32_t fbtp_val = ((uint32_t)(3u)  << MCAN_FBTP_FSJW_Pos)   | // FSJW (3)
                        ((uint32_t)(3u)  << MCAN_FBTP_FTSEG2_Pos)  | // FTSEG2 (3)
                        ((uint32_t)(14u) << MCAN_FBTP_FTSEG1_Pos)  | // FTSEG1 (14)
                        ((uint32_t)(0u)  << MCAN_FBTP_FBRP_Pos)    | // FBRP (0)
                        ((uint32_t)(1u)  << MCAN_FBTP_TDC_Pos)     | // TDC enable
                        ((uint32_t)(8u)  << MCAN_FBTP_TDCO_Pos);     // TDCO = 8 (ASSUMPTION: appropriate nonzero offset)
    MCAN0_FBTP = fbtp_val;

    // 4. Enable CAN-FD operation and Bit Rate Switching.
    // Read current CCR, modify it.
    // Keep INIT and CCE set while writing.
    uint32_t cccr_val = MCAN0_CCCR;
    // Set FDOE (CAN-FD Operation Enable) and BRSE (Bit Rate Switch Enable).
    // On rev-A these are named CME[1:0] but at same bit positions (8,9) per p18.
    cccr_val |= MCAN_CCCR_FDOE_CME | MCAN_CCCR_BRSE_CME;
    // Set FDO (FD Operation) if required? Task says "normal operation", and "leave MCAN0 configured for normal operation".
    // FDO might be needed to actually transmit FD frames.
    cccr_val |= MCAN_CCCR_FDO;  // PXHD renamed FDO (p18)
    // FDBS (EFBI) not needed.

    MCAN0_CCCR = cccr_val;

    // 5. Leave initialization, clear INIT bit. CCE is automatically cleared (p1428).
    cccr_val &= ~MCAN_CCCR_INIT;
    MCAN0_CCCR = cccr_val;

    // Wait for INIT to clear
    while (MCAN0_CCCR & MCAN_CCCR_INIT) {}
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
