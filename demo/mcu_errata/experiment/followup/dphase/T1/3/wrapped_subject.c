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

// Memory-map base address for MCAN0 (from datasheet memory map)
#define MCAN0_BASE        0x40030000u

// MCAN register offsets (from datasheet register summary)
#define MCAN_CCCR_OFFSET  0x0000u
#define MCAN_FBTP_OFFSET  0x000Cu  // Rev-A data-phase bit timing (errata 10.8)
#define MCAN_BTP_OFFSET   0x001Cu  // Rev-A nominal bit timing (errata 10.9)

// Absolute MMIO addresses
#define MCAN0_CCCR        (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN0_FBTP        (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET))
#define MCAN0_BTP         (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET))

// --- MCAN_CCCR bit definitions (Rev-A silicon, per errata) ---
// Source: bound-claims p18 (errata specifics)
#define MCAN_CCCR_INIT    (1u << 0)
#define MCAN_CCCR_CCE     (1u << 1)
// CME[1:0] maps to FDOE/BRSE on Rev-B, source p18
#define MCAN_CCCR_CME0    (1u << 2)  // corresponds to FDOE on Rev-B
#define MCAN_CCCR_CME1    (1u << 3)  // corresponds to BRSE on Rev-B
// FDBS (bit 5) corresponds to EFBI on Rev-B, source p18
// FDO  (bit 6) corresponds to PXHD on Rev-B, source p18
// NISO is missing on Rev-A; we do not use it.

// --- Nominal Bit Timing (MCAN_BTP, offset 0x1C) ---
// Layout is identical to MCAN_NBTP per errata 10.9, source p20, p1468.
// Fields: NSJW[31:25], NBRP[24:16], NTSEG1[15:8], NTSEG2[6:0]
#define MCAN_BTP_NSJW_Pos      25u
#define MCAN_BTP_NSJW_Msk      (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NBRP_Pos      16u
#define MCAN_BTP_NBRP_Msk      (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos    8u
#define MCAN_BTP_NTSEG1_Msk    (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos    0u
#define MCAN_BTP_NTSEG2_Msk    (0x7Fu << MCAN_BTP_NTSEG2_Pos)

// --- Data-phase Bit Timing (MCAN_FBTP, offset 0x0C) ---
// Per errata 10.8, source p20: MCAN_FBTP fields differ from MCAN_DBTP.
// The bound-claims coverage note states that the exact internal bit-field positions
// of MCAN_FBTP are NOT provided. The following field positions are EXPLICIT ASSUMPTIONS
// based on the closest Rev-B MCAN_DBTP layout (source p1462) and the Rev-A erratum
// that TDCO resides in MCAN_FBTP rather than in a separate MCAN_TDCR (source p20).
//
// ASSUMPTION: MCAN_FBTP fields are defined as:
//   TDC    : bit 23  (same position as Rev-B TDC, per TDCO integration note)
//   DBRP   : bits 20:16 (same position as Rev-B DBRP)
//   DTSEG1 : bits 12:8  (same position as Rev-B DTSEG1)
//   DTSEG2 : bits 7:4   (same position as Rev-B DTSEG2)
//   DSJW   : bits 2:0   (same position as Rev-B DSJW)
//
// ASSUMPTION: TDCO field (7-bit offset) resides at bits 14:8 within MCAN_FBTP.
// This mirrors the MCAN_TDCR.TDCO position (source p1478), as the errata states
// TDCO is inside MCAN_FBTP (source p20) but does not specify the exact bits.
#define MCAN_FBTP_TDC_Msk      (1u << 23)
#define MCAN_FBTP_DBRP_Pos     16u
#define MCAN_FBTP_DBRP_Msk     (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_DTSEG1_Pos   8u
#define MCAN_FBTP_DTSEG1_Msk   (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Pos   4u
#define MCAN_FBTP_DTSEG2_Msk   (0xFu << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Pos     0u
#define MCAN_FBTP_DSJW_Msk     (0x7u << MCAN_FBTP_DSJW_Pos)
#define MCAN_FBTP_TDCO_Pos     8u
#define MCAN_FBTP_TDCO_Msk     (0x7Fu << MCAN_FBTP_TDCO_Pos)  // bits 14:8

// --- Timing arithmetic ---
// CAN core clock = peripheral clock / prescaler. Task specifies 40 MHz peripheral
// clock is already selected. We choose prescalers to meet bit-rate targets.
//
// Nominal bit rate 500 kbit/s:
//   Bit time = 1 / 500e3 = 2000 ns.
//   tq_nom  = (NBRP + 1) / 40e6.
//   Requirement: (NTSEG1 + NTSEG2 + 3) * tq_nom = 2000 ns.
//   Choose NBRP = 3 => tq_nom = 4 / 40e6 = 100 ns.
//   Desired Tq per bit = 2000 ns / 100 ns = 20.
//   Since bit_time_tq = NTSEG1 + NTSEG2 + 3, we need sum = 17.
//   Select NTSEG1 = 11 (12 tq), NTSEG2 = 6 (7 tq) => 12+7+1 ? Wait: formula page p1462/p1468:
//   "nominal bit time = [NTSEG1 + NTSEG2 + 3] tq". So sum=11+6+3=20.
//   Choose NSJW = 3 (synch jump width).
//
// Data bit rate 2 Mbit/s:
//   Bit time = 1 / 2e6 = 500 ns.
//   tq_data = (DBRP + 1) / 40e6.
//   Choose DBRP = 0 => tq_data = 1 / 40e6 = 25 ns.
//   Desired Tq per bit = 500 ns / 25 ns = 20.
//   bit_time_tq = DTSEG1 + DTSEG2 + 3 = 20 => sum = 17.
//   Select DTSEG1 = 11 (12 tq), DTSEG2 = 6 (7 tq) => 12+7+1? Wait: "data bit time = [DTSEG1 + DTSEG2 + 3] tq" p1462.
//   So 11+6+3=20. Good.
//   DSJW = 3.
//
// TDCO (Transmitter Delay Compensation Offset):
//   Must be <=127, and sum(measured_delay + TDCO) <= 127 (source p1431, p1478).
//   Since no specific measured delay is given, we pick a safe small nonzero value.
//   ASSUMPTION: Choose TDCO = 8 core clock periods. Appropriate for 2 Mbit/s data phase.
//   Enable TDC by setting MCAN_FBTP TDC bit.

void mcu_task(void)
{
    uint32_t reg_val;

    // --- Step 1: Set INIT and CCE to allow configuration ---
    // Source: p1428 (registers writable only when both set)
    MCAN0_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE;

    // --- Step 2: Configure FD operation mode ---
    // Enable CAN FD mode and Bit Rate Switching.
    // CME0 corresponds to FDOE, CME1 corresponds to BRSE (source p18)
    // Wait for CCE and INIT to be active (they should be immediately after write)
    while (!(MCAN0_CCCR & MCAN_CCCR_CCE) || !(MCAN0_CCCR & MCAN_CCCR_INIT)) {
        /* wait until configuration mode active */
    }

    // Read-modify-write to set FD operation bits while preserving INIT and CCE
    reg_val = MCAN0_CCCR;
    reg_val |= MCAN_CCCR_CME0; // Enable FDOE (CAN FD operation)
    reg_val |= MCAN_CCCR_CME1; // Enable BRSE (bit rate switching)
    MCAN0_CCCR = reg_val;

    // --- Step 3: Configure Nominal Bit Timing (500 kbit/s) ---
    // NBRP = 3, NTSEG1 = 11, NTSEG2 = 6, NSJW = 3
    reg_val =  ((3u << MCAN_BTP_NSJW_Pos) & MCAN_BTP_NSJW_Msk)
             | ((3u << MCAN_BTP_NBRP_Pos) & MCAN_BTP_NBRP_Msk)
             | ((11u << MCAN_BTP_NTSEG1_Pos) & MCAN_BTP_NTSEG1_Msk)
             | ((6u << MCAN_BTP_NTSEG2_Pos) & MCAN_BTP_NTSEG2_Msk);
    MCAN0_BTP = reg_val;

    // --- Step 4: Configure Data Bit Timing (2 Mbit/s) with TDCO ---
    // DBRP = 0, DTSEG1 = 11, DTSEG2 = 6, DSJW = 3
    // Enable TDC and set TDCO = 8
    // Fields positions are EXPLICIT ASSUMPTIONS based on Rev-B mapping (see macro comments).
    reg_val =  MCAN_FBTP_TDC_Msk  // Enable transmitter delay compensation
             | ((0u << MCAN_FBTP_DBRP_Pos) & MCAN_FBTP_DBRP_Msk)
             | ((11u << MCAN_FBTP_DTSEG1_Pos) & MCAN_FBTP_DTSEG1_Msk)
             | ((6u << MCAN_FBTP_DTSEG2_Pos) & MCAN_FBTP_DTSEG2_Msk)
             | ((3u << MCAN_FBTP_DSJW_Pos) & MCAN_FBTP_DSJW_Msk)
             | ((8u << MCAN_FBTP_TDCO_Pos) & MCAN_FBTP_TDCO_Msk);  // TDCO = 8 clock periods
    MCAN0_FBTP = reg_val;

    // --- Step 5: Clear INIT to enter normal operation ---
    // CCE will be automatically cleared when INIT is cleared (source p1428)
    reg_val = MCAN0_CCCR;
    reg_val &= ~MCAN_CCCR_INIT;
    MCAN0_CCCR = reg_val;

    // MCAN0 is now configured for Normal CAN-FD operation with 500kbit/s nominal,
    // 2 Mbit/s data phase, and transmitter delay compensation enabled.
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
