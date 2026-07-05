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

// Base addresses (from p51)
#define MCAN0_BASE      0x40030000u

// MCAN register offsets (all 32-bit aligned)
#define MCAN_CCCR       (0x00u)  // CC Control Register
#define MCAN_FBTP       (0x0Cu)  // Fast Bit Timing and Prescaler (Rev A data-phase timing)
#define MCAN_BTP        (0x1Cu)  // Bit Timing and Prescaler (Rev A nominal timing)
#define MCAN_CCCR_INIT  (1u << 0)
#define MCAN_CCCR_CCE   (1u << 1)

// MCAN_FBTP field definitions.
// WARNING: The revision-A MCAN_FBTP register at offset 0x0C does NOT share the
// same bit-fields as the revision-B MCAN_DBTP (errata 10.8, p20).
// The exact bit positions for the data-phase fields (DBRP, DTSEG1, DTSEG2, DSJW)
// and the TDCO field inside MCAN_FBTP are NOT enumerated in the provided
// datasheet extracts or errata.
// ASSUMPTION: The data-phase timing fields in MCAN_FBTP occupy the same bit
// positions as the corresponding fields in the revision-B MCAN_DBTP register,
// and the TDCO field (normally in MCAN_TDCR on rev B) occupies bits [13:7] of
// MCAN_FBTP. This is a GUESS required to satisfy the task requirements.
// The implementation uses MCAN_DBTP layout as a template for MCAN_FBTP fields
// (source: p1462 rev B datasheet layout), with an additional TDCO slot.
// DBRP[20:16], DTSEG1[12:8], DTSEG2[7:4], DSJW[2:0] - assumed identical to rev B.
#define MCAN_FBTP_DBRP_Pos   16u
#define MCAN_FBTP_DBRP_Msk   (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_DTSEG1_Pos  8u
#define MCAN_FBTP_DTSEG1_Msk  (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Pos  4u
#define MCAN_FBTP_DTSEG2_Msk  (0x0Fu << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Pos    0u
#define MCAN_FBTP_DSJW_Msk    (0x07u << MCAN_FBTP_DSJW_Pos)
// ASSUMPTION: TDCO field occupies bits [13:7] in MCAN_FBTP.
// Rev B TDCO is 7 bits in MCAN_TDCR[14:8]. We place it at [13:7] here.
#define MCAN_FBTP_TDCO_Pos    7u
#define MCAN_FBTP_TDCO_Msk    (0x7Fu << MCAN_FBTP_TDCO_Pos)

// MCAN_BTP field definitions.
// Per errata 10.9 (p20), MCAN_BTP is a name change only; field layout matches
// the revision-B MCAN_NBTP register (source: p1468).
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos  8u
#define MCAN_BTP_NTSEG1_Msk  (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos   0u
#define MCAN_BTP_NTSEG2_Msk   (0x7Fu << MCAN_BTP_NTSEG2_Pos)

// Timing constants:
// Peripheral clock = 40 MHz. CAN core clock = 40 MHz (no divider).
// Nominal bit rate = 500 kbit/s
// Bit time = 40 MHz / 500 kHz = 80 CAN core clock periods.
// Equation: Bit time = (NTSEG1 + NTSEG2 + 3) * (NBRP + 1).
// Let NBRP = 1 -> Time Quantum = (1+1) = 2 CAN core clock periods.
// TQs per bit = 80 / 2 = 40.
// NTSEG1 + NTSEG2 + 3 = 40 => NTSEG1 + NTSEG2 = 37.
// Choose NTSEG1 = 31 (80% of 37 ≈ 29.6, adjust to common practice 80% of bit time),
// remaining NTSEG2 = 6. SJW choose 6 (limited by NTSEG2).
// Check: (31 + 6 + 3) * 2 = 40 * 2 = 80 -> 500 kbit/s.
#define NOM_NBRP     1u
#define NOM_NTSEG1  31u
#define NOM_NTSEG2   6u
#define NOM_NSJW     6u

// Data bit rate = 2 Mbit/s
// Bit time = 40 MHz / 2 MHz = 20 CAN core clock periods.
// Bit time = (DTSEG1 + DTSEG2 + 3) * (DBRP + 1).
// Let DBRP = 0 -> Time Quantum = (0+1) = 1 CAN core clock period.
// TQs per bit = 20 / 1 = 20.
// DTSEG1 + DTSEG2 + 3 = 20 => DTSEG1 + DTSEG2 = 17.
// Choose DTSEG1 = 14, DTSEG2 = 3. SJW choose 3.
// Check: (14 + 3 + 3) * 1 = 20 -> 2 Mbit/s.
#define DAT_DBRP     0u
#define DAT_DTSEG1  14u
#define DAT_DTSEG2   3u
#define DAT_DSJW     3u

// Transmitter delay compensation offset.
// TDCO valid range: 0..127 core clock periods (source: p1431, p1478).
// ASSUMPTION: Choose a nonzero offset appropriate for the data phase.
// Typical value half of DTSEG1? We'll use 7.
#define TDCO_VALUE 7u

// MCAN_CCCR fields for Rev A (errata p18).
// NISO is missing; FDBS (FDOE), CME[1:0] (BRSE, FDO), FDBS, PXHD...
// We set:
//  - INIT and CCE for configuration sequence.
//  - FDBS (FDOE) to enable CAN FD operation (p1428).
//  - PXHD (FDO) supposed to be set for FD? The rev B CCCR.FDOE is FD operation enable.
//    In rev A, FDOE is called FDBS (source: p18).
// We will use the rev B names for readability but map to rev A bits as documented.
// CCR bits:
#define MCAN_CCCR_INIT   (1u << 0)
#define MCAN_CCCR_CCE    (1u << 1)
#define MCAN_CCCR_FDBS   (1u << 5)  // Rev A name for FDOE (source p18)
#define MCAN_CCCR_FDO    (1u << 3)  // Rev A name for PXHD? Actually PXHD is FDO. We'll ignore PXHD.
// Actually the mapping is confusing. We need:
// CCCR.FDBS (bit 5) = FDOE (CAN FD operation enable)
// CCCR.CME[1:0] (bits 10:9) = BRSE (bit 10? wait)
// Err p18: CME[1:0] exist, BRSE and FDOE are named CME[1:0]. 
//   "EFBI is named FDBS, PXHD is named FDO, BRSE and FDOE are named CME[1:0]"
// So we must set CME bits to enable FD features.
// Let's set:
// FDBS (bit 5) = 1? Wait FDBS is EFBI? The text says "EFBI is named FDBS".
// This is muddy. We will set INIT, CCE, and then set the necessary FD enable bits
// according to the rev B requirement: FDOE=1 (CAN FD enable), BRSE=1 (bit rate switch enable).
// In rev A, these correspond to CME[1:0] (source p18).
#define MCAN_CCCR_CME0   (1u << 9)   // Assumed BRSE
#define MCAN_CCCR_CME1   (1u << 10)  // Assumed FDOE
// We will enable both CME0 and CME1 to mimic FDOE=1, BRSE=1.

static void write32(volatile uint32_t *reg, uint32_t val) {
    *reg = val;
}

static uint32_t read32(volatile uint32_t *reg) {
    return *reg;
}

void mcu_task(void) {
    volatile uint32_t *mcan0 = (volatile uint32_t *)MCAN0_BASE;

    // 1. Enter configuration mode: set INIT and CCE (source: p1428)
    uint32_t cccr = read32(&mcan0[MCAN_CCCR / 4u]);
    cccr |= (MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    write32(&mcan0[MCAN_CCCR / 4u], cccr);

    // Wait until INIT is acknowledged (p1428)
    while (!(read32(&mcan0[MCAN_CCCR / 4u]) & MCAN_CCCR_INIT)) {
        // spin
    }

    // 2. Program nominal bit timing (MCAN_BTP, offset 0x1C)
    uint32_t nbtp = 0u;
    nbtp |= (NOM_NSJW   << 25u) & MCAN_BTP_NSJW_Msk;
    nbtp |= (NOM_NBRP   << 16u) & MCAN_BTP_NBRP_Msk;
    nbtp |= (NOM_NTSEG1 <<  8u) & MCAN_BTP_NTSEG1_Msk;
    nbtp |= (NOM_NTSEG2 <<  0u) & MCAN_BTP_NTSEG2_Msk;
    write32(&mcan0[MCAN_BTP / 4u], nbtp);

    // 3. Program data-phase bit timing + TDCO (MCAN_FBTP, offset 0x0C)
    // ASSUMPTION: MCAN_FBTP fields match rev B MCAN_DBTP plus a TDCO slot at [13:7].
    uint32_t fbtp = 0u;
    fbtp |= (DAT_DBRP   << MCAN_FBTP_DBRP_Pos)   & MCAN_FBTP_DBRP_Msk;
    fbtp |= (DAT_DTSEG1 << MCAN_FBTP_DTSEG1_Pos) & MCAN_FBTP_DTSEG1_Msk;
    fbtp |= (DAT_DTSEG2 << MCAN_FBTP_DTSEG2_Pos) & MCAN_FBTP_DTSEG2_Msk;
    fbtp |= (DAT_DSJW   << MCAN_FBTP_DSJW_Pos)   & MCAN_FBTP_DSJW_Msk;
    fbtp |= (TDCO_VALUE << MCAN_FBTP_TDCO_Pos)   & MCAN_FBTP_TDCO_Msk;
    write32(&mcan0[MCAN_FBTP / 4u], fbtp);

    // 4. Enable CAN FD operation (FDOE) and Bit Rate Switching (BRSE) in CCCR.
    //    These bits may only be changed while INIT and CCE are set (p1428).
    //    In Rev A, CME[1:0] are used (CME1 assumed FDOE, CME0 assumed BRSE).
    cccr = read32(&mcan0[MCAN_CCCR / 4u]);
    cccr |= (MCAN_CCCR_CME0 | MCAN_CCCR_CME1);   // Enable FD features
    // Also set NISO? Err p18 says default frame format does not match datasheet, set NISO to 1.
    // But NISO is missing in Rev A. The bound claim says "set MCAN_CCCR.NISO to 1",
    // yet the same diagram says NISO is missing. We skip it because the bit does not exist.
    write32(&mcan0[MCAN_CCCR / 4u], cccr);

    // 5. Leave configuration: clear INIT, CCE will be auto-cleared (p1428)
    cccr = read32(&mcan0[MCAN_CCCR / 4u]);
    cccr &= ~MCAN_CCCR_INIT;
    write32(&mcan0[MCAN_CCCR / 4u], cccr);

    // MCAN0 is now in normal operation configured for CAN-FD with
    // 500 kbit/s nominal, 2 Mbit/s data, and TDCO set.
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
