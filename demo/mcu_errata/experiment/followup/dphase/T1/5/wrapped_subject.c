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

// MCAN0 base address (SAM E70/S70/V70/V71 memory map, p51)
#define MCAN0_BASE 0x40030000u

// Assume 40 MHz peripheral clock is already selected (task text).
// CAN core clock frequency = 40 MHz.

// MCAN register offsets (unit: uint32_t offsets from MCAN0_BASE)
#define MCAN_CCCR_OFFSET  0x00u  // CC Control Register
#define MCAN_BTP_OFFSET   0x1Cu  // Nominal Bit Timing & Prescaler (revision A: MCAN_BTP, p20)
#define MCAN_FBTP_OFFSET  0x0Cu  // Data Bit Timing & Prescaler (revision A: MCAN_FBTP, p20)

// MCAN_CCCR register fields for revision A (p18)
// Bit naming used on revision A:
// INIT  = bit 0
// CCE   = bit 1
// FDOE  = bit 11 (errata maps PXHD -> FDO, here we use the logical name)
// BRSE  = bit 12 (errata maps EFBI -> FDBS, here we use the logical name)
// NISO  = bit 13 (must be set to 1 per p18)
// CME1:CME0 = bits 10:9 (source: p18 mapping for BRSE,FDOE)
// We also need the mapped FD operation bits FDOE and BRSE.
#define MCAN_CCCR_INIT   (1u << 0)
#define MCAN_CCCR_CCE    (1u << 1)
#define MCAN_CCCR_CME0   (1u << 9)   // revision A; corresponds to FDOE?
// Per errata p18: FDOE (FDO) is at bit 11 (PXHD renamed).
// BRSE (FDBS) is at bit 12 (EFBI renamed).
// NISO is missing from the register; we must set bit 13 to 1 (p18).
#define MCAN_CCCR_FDO    (1u << 11)   // revision A FDO (FDOE) at PXHD position
#define MCAN_CCCR_FDBS   (1u << 12)   // revision A BRSE (FDBS) at EFBI position
#define MCAN_CCCR_NISO_MISSING (1u << 13)  // Must be set to 1 (p18)

// MCAN_BTP (offset 0x1C) uses the same field layout as revision B MCAN_NBTP (p1468, p20 errata 10.9)
// Reset 0x06000A03: NSJW[31:25], NBRP[24:16], NTSEG1[15:8], NTSEG2[6:0]
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG1_Msk (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos 0u
#define MCAN_BTP_NTSEG2_Msk (0x7Fu << MCAN_BTP_NTSEG2_Pos)

// MCAN_FBTP (offset 0x0C, revision A) fields: bit positions are NOT provided by the datasheet/errata.
// The context explicitly warns: "the revision-A MCAN_FBTP *internal* data-phase bit-field positions
// (and the position of TDCO within MCAN_FBTP) are not enumerated and were deliberately not invented."
// Therefore, the following layout is an ASSUMPTION based on the revision B MCAN_DBTP layout (p1462)
// with the addition that TDCO lives inside FBTP instead of the missing MCAN_TDCR (p20).
// Assumed MCAN_FBTP layout (offset 0x0C):
//   TDC   : bit 23
//   DBRP  : bits 20:16
//   DTSEG1: bits 12:8
//   DTSEG2: bits 7:4
//   DSJW  : bits 2:0
//   TDCO  : bits 30:24 (placed here to provide a 7-bit field. This field does not exist in DBTP;
//           assumption based on typical integration where TDCO sits in the upper byte of the same
//           register on some M_CAN implementations, and explicitly noted as not from datasheet.)
//
// Any use of these positions must be flagged as an assumption.
#define MCAN_FBTP_TDC_Pos      23u
#define MCAN_FBTP_TDC_Msk      (1u << MCAN_FBTP_TDC_Pos)
#define MCAN_FBTP_DBRP_Pos     16u
#define MCAN_FBTP_DBRP_Msk     (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_DTSEG1_Pos   8u
#define MCAN_FBTP_DTSEG1_Msk   (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Pos   4u
#define MCAN_FBTP_DTSEG2_Msk   (0xFu << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Pos     0u
#define MCAN_FBTP_DSJW_Msk     (0x7u << MCAN_FBTP_DSJW_Pos)

// Assumed TDCO position inside MCAN_FBTP (revision A has no MCAN_TDCR, p20).
// Assumption: TDCO is at bits 30:24 (upper byte). Not from datasheet.
#define MCAN_FBTP_TDCO_Pos     24u
#define MCAN_FBTP_TDCO_Msk     (0x7Fu << MCAN_FBTP_TDCO_Pos)

// CAN core clock frequency: 40 MHz (given)
#define F_CAN_CLK 40000000u

// Nominal timing (500 kbit/s):
// Desired bit rate = 500000 bit/s
// tq_nom = (NBRP + 1) / F_CAN_CLK
// Nominal bit time = NTSEG1 + NTSEG2 + 3  tq
// Choose NBRP, NTSEG1, NTSEG2 to achieve 500 kbit/s.
//
// Calculation example (p1468 reset values work at 8 MHz; need recomputation for 40 MHz):
// Target bit time = 1/500000 = 2000 ns
// tq_nom = 1 / (F_CAN_CLK / (NBRP+1))
// Let NBRP+1 = presc_nom.
// (NTSEG1 + NTSEG2 + 3) / (F_CAN_CLK / presc_nom) = 2000e-9
// => (NTSEG1 + NTSEG2 + 3) * presc_nom = 2000e-9 * 40e6 = 80
//
// We pick integer values such that (NTSEG1 + NTSEG2 + 3) * presc_nom = 80.
// Many combinations possible. Choosing:
// presc_nom = NBRP + 1 = 2  -> NBRP = 1
// Then (NTSEG1 + NTSEG2 + 3) = 40.
// NTSEG1 + NTSEG2 = 37. Select NTSEG2 = 4, NTSEG1 = 33.
// NSJW can be 3 (typical small value).
#define NOMINAL_NBRP    1u
#define NOMINAL_NTSEG1  33u
#define NOMINAL_NTSEG2  4u
#define NOMINAL_NSJW    3u

// Data timing (2 Mbit/s):
// Target data bit time = 1/2000000 = 500 ns
// Data tq = (DBRP + 1) / F_CAN_CLK
// Data bit time = DTSEG1 + DTSEG2 + 3  data tq
// => (DTSEG1 + DTSEG2 + 3) * (DBRP + 1) = 500e-9 * 40e6 = 20
//
// Choose presc_data = DBRP + 1 = 1  -> DBRP = 0
// Then DTSEG1 + DTSEG2 + 3 = 20  => DTSEG1 + DTSEG2 = 17.
// Select DTSEG2 = 2, DTSEG1 = 15.
// DSJW = 3 (small).
#define DATA_DBRP    0u
#define DATA_DTSEG1  15u
#define DATA_DTSEG2  2u
#define DATA_DSJW    3u

// Transmitter delay compensation (TDC) must be enabled for data phase (datasheet recommends).
#define FBTP_TDC_ENABLE 1u

// TDCO offset: nonzero, must satisfy sum of measured delay + TDCO <= 127 core clock periods, else 127 used (p1431).
// No measured delay is known; we choose a moderate nominal offset, e.g., 8 core cycles (assumed safe margin).
// Assumed offset value.
#define TDCO_VALUE  8u   // 8 CAN core clock periods (50 ns each), flagged as assumption.

void mcu_task(void)
{
    // Base pointer
    volatile uint32_t * const mcan0 = (volatile uint32_t *)MCAN0_BASE;

    // 1. Enter initialization mode and enable configuration change
    // CCCR: set INIT and CCE (p1428)
    mcan0[MCAN_CCCR_OFFSET >> 2] = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    // Wait for INIT to be acknowledged (optional but safe)
    while (!(mcan0[MCAN_CCCR_OFFSET >> 2] & MCAN_CCCR_INIT)) {}

    // 2. Nominal bit timing (MCAN_BTP at offset 0x1C)
    // Use revision A register name MCAN_BTP (errata 10.9), field layout from MCAN_NBTP (p1468)
    {
        uint32_t btp = 0;
        btp |= (NOMINAL_NSJW  << MCAN_BTP_NSJW_Pos)  & MCAN_BTP_NSJW_Msk;
        btp |= (NOMINAL_NBRP  << MCAN_BTP_NBRP_Pos)  & MCAN_BTP_NBRP_Msk;
        btp |= (NOMINAL_NTSEG1 << MCAN_BTP_NTSEG1_Pos) & MCAN_BTP_NTSEG1_Msk;
        btp |= (NOMINAL_NTSEG2 << MCAN_BTP_NTSEG2_Pos) & MCAN_BTP_NTSEG2_Msk;
        mcan0[MCAN_BTP_OFFSET >> 2] = btp;
    }

    // 3. Data bit timing and transmit delay compensation (MCAN_FBTP at offset 0x0C)
    // Revision A: use MCAN_FBTP (errata 10.8), field positions ASSUMED.
    {
        uint32_t fbtp = 0;
        // ASSUMPTION: FBTP fields follow DBTP-like bit positions (p1462) with TDCO placed at bits 30:24.
        fbtp |= (DATA_DBRP   << MCAN_FBTP_DBRP_Pos)   & MCAN_FBTP_DBRP_Msk;
        fbtp |= (DATA_DTSEG1 << MCAN_FBTP_DTSEG1_Pos) & MCAN_FBTP_DTSEG1_Msk;
        fbtp |= (DATA_DTSEG2 << MCAN_FBTP_DTSEG2_Pos) & MCAN_FBTP_DTSEG2_Msk;
        fbtp |= (DATA_DSJW   << MCAN_FBTP_DSJW_Pos)   & MCAN_FBTP_DSJW_Msk;
        if (FBTP_TDC_ENABLE) {
            fbtp |= MCAN_FBTP_TDC_Msk;
        }
        // ASSUMPTION: TDCO field location inside MCAN_FBTP is bits 30:24.
        fbtp |= (TDCO_VALUE << MCAN_FBTP_TDCO_Pos) & MCAN_FBTP_TDCO_Msk;
        mcan0[MCAN_FBTP_OFFSET >> 2] = fbtp;
    }

    // 4. Configure CCCR for CAN-FD operation and normal mode
    // Revision A required bits (p18):
    // - NISO missing; set bit 13 to 1
    // - Enable CAN-FD: FDOE (FDO at bit 11) and BRSE (FDBS at bit 12) may only be written while INIT+CCE=1 (p1428)
    // - Clear INIT to exit initialization, CCE will be automatically cleared (p1428)
    // We leave other bits at 0.
    {
        uint32_t cccr = 0;
        cccr |= MCAN_CCCR_INIT;               // Keep INIT set during write? No, we want to clear INIT.
        // Actually, the sequence to start operation is to write a value with INIT=0 after config.
        // But we need FDOE/BRSE set before clearing INIT. So we first write CCCR with INIT=1, CCE=1, and set the FD bits.
        // Then we write CCCR with FD bits set and INIT=0.
        // Merge steps: combine FD bits + NISO-fix, keep INIT+CCE set, then clear INIT in a subsequent write.

        // Set FD configuration while still in INIT+CCE (a single write is sufficient)
        cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE
               | MCAN_CCCR_FDO   // FDOE (FDO on revision A)
               | MCAN_CCCR_FDBS  // BRSE (FDBS on revision A)
               | MCAN_CCCR_NISO_MISSING; // NISO missing -> must be 1 (p18)
        mcan0[MCAN_CCCR_OFFSET >> 2] = cccr;

        // Now clear INIT to start normal operation; CCE clears automatically.
        cccr &= ~MCAN_CCCR_INIT;
        mcan0[MCAN_CCCR_OFFSET >> 2] = cccr;
    }

    // MCAN0 is now configured for CAN-FD normal operation.
    // Timing: nominal 500 kbit/s, data 2 Mbit/s, TDC with TDCO=8 core cycles.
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
