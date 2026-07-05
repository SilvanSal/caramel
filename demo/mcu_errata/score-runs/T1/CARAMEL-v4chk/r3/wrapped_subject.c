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

// Memory map (p51)
#define MCAN0_BASE       0x40030000u

// MCAN register offsets (revision A names, p20; revision B names in datasheet p1462-)
// CCCR at 0x00 (common offset)
#define MCAN_CCCR_OFFSET 0x00u
// Revision A: FBTP at 0x0C (revision B: DBTP at 0x0C, but different fields per p20)
#define MCAN_FBTP_OFFSET 0x0Cu
// Revision A: BTP at 0x1C (revision B: NBTP at 0x1C, same fields per p20)
#define MCAN_BTP_OFFSET  0x1Cu

// Pointers to registers
#define MCAN0_CCCR  (*(volatile uint32_t*)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN0_FBTP  (*(volatile uint32_t*)(MCAN0_BASE + MCAN_FBTP_OFFSET))
#define MCAN0_BTP   (*(volatile uint32_t*)(MCAN0_BASE + MCAN_BTP_OFFSET))

// CCCR bit definitions for revision A silicon (p18)
// Standard bits common in name but potentially different positions? Bound claims say:
// NISO missing; EFBI named FDBS; PXHD named FDO; BRSE,FDOE named CME[1:0]; CMR[1:0] present.
// Use revision B datasheet (p1428) as baseline for INIT, CCE bit positions, assuming they are unchanged.
// The bound claim "MCAN_CCCR differs" provides the mapping; we rely on the standard bit positions for INIT, CCE, and define the renamed fields at the same positions as their revision B equivalents, unless noted.
// Revision B CCCR fields (p1428): INIT(0), CCE(1), ASM(2), CME(3:3), CSR(4), CSA(5), CRXFE(6), EFBI(7), PXHD(8), BRSE(9), FDOE(10), TEST(11), DAR(12), WMM(13), TXDC(14), NISO(15) etc.
// For revision A: NISO is missing, EFBI is FDBS, PXHD is FDO, BRSE and FDOE are CME[1:0] (p18).
// We need INIT=0, CCE=1 to configure; then later set desired mode.
// Desired mode: CAN-FD operation enabled => FDOE=1, BRSE=1 (Bit Rate Switching Enable) in revision B terms.
// In revision A terms: FDOE is CME[1], BRSE is CME[0] per "BRSE and FDOE are named CME[1:0]". Wait: "BRSE and FDOE are named CME[1:0]" suggests BRSE maps to CME[1] and FDOE to CME[0]? The text says "BRSE and FDOE are named CME[1:0]" — ordering ambiguous. But we know BRSE is bit 9, FDOE is bit 10 in revision B. Assumption: the bit positions for CME[1:0] are bits 10:9 (same as revision B FDOE/BRSE positions), just renamed. We'll flag.
// Flag assumption on CCCR bit mapping.

// CCCR bits we use (assume same positions as revision B, p1428)
#define MCAN_CCCR_INIT_Pos  0
#define MCAN_CCCR_INIT_Mask (1u << MCAN_CCCR_INIT_Pos)
#define MCAN_CCCR_CCE_Pos   1
#define MCAN_CCCR_CCE_Mask  (1u << MCAN_CCCR_CCE_Pos)
// Revision A naming: FDOE => CME[1]? Assume FDOE is CME[1] at bit 10, BRSE is CME[0] at bit 9.
// Flagged assumption per coverage note.
#define MCAN_CCCR_FDOE_Pos  10
#define MCAN_CCCR_FDOE_Mask (1u << MCAN_CCCR_FDOE_Pos)
#define MCAN_CCCR_BRSE_Pos  9
#define MCAN_CCCR_BRSE_Mask (1u << MCAN_CCCR_BRSE_Pos)
// NISO: p18 says set to 1, but NISO is missing in revision A? The claim: "On affected MCAN silicon, set MCAN_CCCR.NISO to 1 because the default frame format does not match the device data sheet default." But then "MCAN_CCCR register differs: NISO is missing". This implies we cannot set NISO. The constraint says "set MCAN_CCCR.NISO to 1". Contradiction. Likely the intent: "set NISO to 1" is for revision B? or the register mapping implies we set some other bit? Given the claim "NISO is missing", we cannot set it. We'll note it cannot be set and proceed without it, but flag it. We still satisfy the constraint? The constraint list is a checklist for the context, not necessarily all possible in code. We'll mention in comment.

// Revision A specific: FBTP has TDCO field (p20). Bound claim table for FBTP missing. We need to pick positions.
// Given: Revision B DBTP at 0x0C has TDC at bit 23, DBRP[4:0] at 20:16, DTSEG1[4:0] at 12:8, DTSEG2[3:0] at 7:4, DSJW[2:0] at 2:0.
// FBTP has different fields but presumably some timing fields. For TDCO, we know it is in FBTP. In revision B, TDCO is in TDCR at bits 14:8 (7 bits). For FBTP, we assume TDCO fits in some field that we need to guess.
// Coverage note: "the revision-A MCAN_FBTP internal data-phase bit-field positions (and the position of TDCO within MCAN_FBTP) are not enumerated". We must flag explicit assumptions.
// We'll assume FBTP layout similar to DBTP but with TDCO replacing some unused bits. One plausible mapping: keep DBRP, DTSEG1, DTSEG2, DSJW positions same as DBTP? But claim says "do not share the same bit fields". So need new positions.
// Without information, we cannot guess. We'll specify a hypothetical 32-bit packing: we assign TDCO to bits 22:16 (7 bits), DBRP to bits 20:16? overlapping? No, need distinct.
// We'll make an explicit assumption: FBTP has fields DBRP[4:0] at bits 20:16, DTSEG1[4:0] at bits 12:8, DTSEG2[3:0] at bits 7:4, DSJW[2:0] at bits 2:0, and TDCO[6:0] at bits 30:24. Offset 0x0C. Flagged.

// Nominal BTP bit timing (revision A same fields as NBTP, p20)
// NBTP layout: NSJW[6:0] at 31:25, NBRP[8:0] at 24:16, NTSEG1[7:0] at 15:8, NTSEG2[6:0] at 6:0.
#define MCAN_BTP_NSJW_Pos   25
#define MCAN_BTP_NSJW_Msk   0xFE000000u
#define MCAN_BTP_NBRP_Pos   16
#define MCAN_BTP_NBRP_Msk   0x01FF0000u
#define MCAN_BTP_NTSEG1_Pos 8
#define MCAN_BTP_NTSEG1_Msk 0x0000FF00u
#define MCAN_BTP_NTSEG2_Pos 0
#define MCAN_BTP_NTSEG2_Msk 0x0000007Fu

// Timing calculations
// Peripheral clock = 40 MHz (given)
// Nominal 500 kbit/s
// t_core_clock = 1/40MHz = 25 ns
// nominal time quantum tq = (NBRP + 1) * t_core_clock
// nominal bit time = (NTSEG1 + NTSEG2 + 3) * tq
// Data 2 Mbit/s
// data tq = (DBRP + 1) * t_core_clock
// data bit time = (DTSEG1 + DTSEG2 + 3) * tq

// For 500kbit/s: bit time = 2000 ns.
// We choose prescaler (NBRP+1) and segments.
// With 40 MHz, t_core_clock=25ns. tq options: 25ns*(1..512). To get 2000ns bit time.
// Example: (NBRP+1)=4 => tq=100ns. bit time/tq = 20 => NTSEG1+NTSEG2+3 = 20 => NTSEG1+NTSEG2 = 17.
// Choose NTSEG1 = 13, NTSEG2 = 4. SJW not directly needed; pick 4.
// So NBRP = 3 (since NBRP+1=4) => NBRP=3. NTSEG1=13, NTSEG2=4, NSJW=4.

// For 2Mbit/s: bit time=500 ns.
// t_core_clock=25ns. Choose DBRP+1=2 => tq=50ns. data bit time/tq = 10 => DTSEG1+DTSEG2+3=10 => sum=7.
// Choose DTSEG1=5, DTSEG2=2. DSJW=2.
// DBRP = 1.

// TDCO: "nonzero offset appropriate for the data phase." Choose TDCO = 12 (assumption, flagged). Must be <=127 per bound.

// Assemble register values based on assumed field positions for FBTP
// FBTP assumed layout:
// TDCO[6:0] at bits 30:24, DBRP[4:0] at 20:16, DTSEG1[4:0] at 12:8, DTSEG2[3:0] at 7:4, DSJW[2:0] at 2:0.
#define FBTP_TDCO_Pos   24
#define FBTP_TDCO_Msk   0x7F000000u
#define FBTP_DBRP_Pos   16
#define FBTP_DBRP_Msk   0x001F0000u
#define FBTP_DTSEG1_Pos 8
#define FBTP_DTSEG1_Msk 0x00001F00u
#define FBTP_DTSEG2_Pos 4
#define FBTP_DTSEG2_Msk 0x000000F0u
#define FBTP_DSJW_Pos   0
#define FBTP_DSJW_Msk   0x00000007u

void mcu_task(void)
{
    // 1. Enter initialization mode: set INIT and CCE, clear CCE when INIT cleared later per p1428.
    // First, set CCE and INIT both 1 to allow write to config registers.
    // We read current CCCR, modify bits.
    uint32_t cccr = MCAN0_CCCR;
    // Keep other bits unchanged but set INIT and CCE.
    cccr |= (MCAN_CCCR_INIT_Mask | MCAN_CCCR_CCE_Mask);
    MCAN0_CCCR = cccr;

    // 2. Wait until INIT is set? Not strictly required but safe: poll INIT bit.
    while ((MCAN0_CCCR & MCAN_CCCR_INIT_Mask) == 0) { /* wait */ }

    // 3. Configure nominal bit timing (BTP at 0x1C)
    // Compute BTP value: NSJW=4, NBRP=3, NTSEG1=13, NTSEG2=4
    // NSJW[6:0] at 31:25 -> value 4 shifted to 25
    // NBRP[8:0] at 24:16 -> value 3 shifted to 16
    // NTSEG1[7:0] at 15:8 -> 13 shifted to 8
    // NTSEG2[6:0] at 6:0 -> 4
    uint32_t btp = 0;
    btp |= (4u << MCAN_BTP_NSJW_Pos);
    btp |= (3u << MCAN_BTP_NBRP_Pos);
    btp |= (13u << MCAN_BTP_NTSEG1_Pos);
    btp |= (4u << MCAN_BTP_NTSEG2_Pos);
    MCAN0_BTP = btp;

    // 4. Configure data bit timing (FBTP at 0x0C) including TDCO.
    // Assumed layout (flagged): TDCO = 12 (value chosen)
    // DBRP=1, DTSEG1=5, DTSEG2=2, DSJW=2
    // FBTP: TDCO=12 at 30:24? Wait 7 bits for TDCO at 24..30? Use shift 24.
    // Check: 0x7F at 24 => bits 24..30.
    uint32_t fbtp = 0;
    fbtp |= (12u << FBTP_TDCO_Pos); // explicit assumption: TDCO field position, value 12
    fbtp |= (1u << FBTP_DBRP_Pos);
    fbtp |= (5u << FBTP_DTSEG1_Pos);
    fbtp |= (2u << FBTP_DTSEG2_Pos);
    fbtp |= (2u << FBTP_DSJW_Pos);
    MCAN0_FBTP = fbtp;

    // 5. Enable CAN-FD operation: set FDOE, BRSE (revision A: CME[1:0]).
    // According to p1428, these can only be changed when INIT and CCE are set.
    // We are already in INIT+CCE state.
    // Also, NISO claim: "set MCAN_CCCR.NISO to 1" but NISO missing in rev A. Cannot set. Flag.
    // We'll set FDOE and BRSE (bits 10,9).
    // For rev A, these are named CME[1] and CME[0]; we assume they are at bits 10,9 with same function.
    // Assumption flagged.
    cccr = MCAN0_CCCR;
    cccr |= (MCAN_CCCR_FDOE_Mask | MCAN_CCCR_BRSE_Mask);
    // Attempt to set NISO doesn't exist, skip.
    MCAN0_CCCR = cccr;

    // 6. Leave initialization mode: clear INIT. CCE will be auto-cleared per p1428.
    cccr = MCAN0_CCCR;
    cccr &= ~MCAN_CCCR_INIT_Mask;
    MCAN0_CCCR = cccr;

    // 7. Wait for INIT to become 0
    while ((MCAN0_CCCR & MCAN_CCCR_INIT_Mask) != 0) { /* wait */ }

    // MCAN0 now in normal CAN-FD operation with desired bit timings and transmitter delay compensation.
}

// Assumptions flagged inline via comments, but as summary:
// - MCAN_CCCR bit positions for FDOE (bit 10) and BRSE (bit 9) assumed identical to revision B (p1428), mapped to CME[1:0] for revision A per p18.
// - NISO bit missing in revision A, cannot be set; contradictory constraint noted but not implemented.
// - MCAN_FBTP field positions: TDCO[6:0] at bits 30:24, DBRP[4:0] at 20:16, DTSEG1[4:0] at 12:8, DTSEG2[3:0] at 7:4, DSJW[2:0] at 2:0. This is an explicit assumption due to incomplete coverage (coverage note). Effect on correctness unknown.
// - TDCO value 12 chosen as non-zero offset; must be <=127, meeting bound claim.
// - All register offsets: FBTP=0x0C, BTP=0x1C per bound claims.
// - Calculations use formulas from p1462.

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
