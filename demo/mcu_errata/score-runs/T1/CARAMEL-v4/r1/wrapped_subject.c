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

// ---------------------------------------------------------------------------
// Base addresses (product memory map, p51)
// ---------------------------------------------------------------------------
#define MCAN0_BASE        0x40030000u

// ---------------------------------------------------------------------------
// MCAN register offsets (revision-A names)
//   MCAN_CCCR = M_CAN Control Register
//   MCAN_BTP  = Nominal Bit Timing (revision-A name for MCAN_NBTP, offset 0x1C)
//   MCAN_FBTP = Data Bit Timing   (revision-A name for MCAN_DBTP, offset 0x0C)
// ---------------------------------------------------------------------------
#define MCAN_CCCR_OFFSET  0x00u
#define MCAN_FBTP_OFFSET  0x0Cu   // errata 10.8: FBTP replaces DBTP, bit fields differ
#define MCAN_BTP_OFFSET   0x1Cu   // errata 10.9: name change only, layout == MCAN_NBTP

// ---------------------------------------------------------------------------
// MCAN_CCCR bit positions (revision-A differences, p18)
//   BRSE and FDOE become CME[1:0]
//   CMR[1:0] exist
//   FDBS replaces EFBI
//   FDO replaces PXHD
//   NISO missing – must be set to 1 (bound claim)
//   INIT and CCE standard
//   FDOE and BRSE only writable when INIT=CCE=1 (p1428)
// ---------------------------------------------------------------------------
#define MCAN_CCCR_INIT      (1u << 0)
#define MCAN_CCCR_CCE       (1u << 1)
#define MCAN_CCCR_CME_Pos   2u
#define MCAN_CCCR_CME_Msk   (3u << MCAN_CCCR_CME_Pos)
#define MCAN_CCCR_CMR_Pos   4u
#define MCAN_CCCR_CMR_Msk   (3u << MCAN_CCCR_CMR_Pos)
#define MCAN_CCCR_FDBS      (1u << 6)   // replaces EFBI
#define MCAN_CCCR_FDO       (1u << 7)   // replaces PXHD
// NISO is missing in revision-A; must be manually set to 1 (p18)
#define MCAN_CCCR_NISO_MISSING (1u << 15)

// FDOE and BRSE are renamed CME[1:0] but the functionality is placed there
// per p18: BRSE and FDOE are named CME[1:0].  We use the CME field bits
// and treat CME[0] = FDOE, CME[1] = BRSE (assumption based on p18 description
// that "BRSE and FDOE are named CME[1:0]").
#define MCAN_CCCR_CME_FDOE  (1u << 2)   // CME[0] = FDOE (assumption)
#define MCAN_CCCR_CME_BRSE  (1u << 3)   // CME[1] = BRSE (assumption)

// ---------------------------------------------------------------------------
// MCAN_BTP (offset 0x1C) – layout identical to MCAN_NBTP (p1468)
//   NSJW[6:0]  @ 31:25
//   NBRP[8:0]  @ 24:16
//   NTSEG1[7:0]@ 15:8
//   NTSEG2[6:0]@  6:0
// ---------------------------------------------------------------------------
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG1_Msk (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos 0u
#define MCAN_BTP_NTSEG2_Msk (0x7Fu << MCAN_BTP_NTSEG2_Pos)

// ---------------------------------------------------------------------------
// MCAN_FBTP (offset 0x0C) – revision-A data-phase register (errata 10.8)
//   Bit fields **do not** match MCAN_DBTP; only the offset is known.
//   Required bits:
//     - A DBRP equivalent (prescaler)
//     - DTSEG1 / DTSEG2 equivalents (time segments)
//     - DSJW equivalent (sync jump width)
//     - TDC   equivalent (transmitter delay compensation enable)
//     - TDCO  field (transmitter delay compensation offset, 7 bits,
//       range 0..127 core clock periods, per p1478 applied here)
//
//   Exact field positions are **not** in the bound claims (coverage gap).
//   Assumptions below are EXPLICIT and flagged.
// ---------------------------------------------------------------------------
// --- Assumed MCAN_FBTP field positions (NOT from bound claims) ---
// We assume the same layout as MCAN_DBTP for the data-phase timing fields
// with TDC at bit 23, but with TDCO occupying bits 14:8 (the MCAN_TDCR
// slot in revision B).  This is a synthesised mapping.  Real hardware
// may differ; code must be validated against an actual revision-A device.
#define MCAN_FBTP_ASSUMED_TDC_Pos     23u
#define MCAN_FBTP_ASSUMED_TDC_Msk     (1u << MCAN_FBTP_ASSUMED_TDC_Pos)
#define MCAN_FBTP_ASSUMED_DBRP_Pos    16u
#define MCAN_FBTP_ASSUMED_DBRP_Msk    (0x1Fu << MCAN_FBTP_ASSUMED_DBRP_Pos)
#define MCAN_FBTP_ASSUMED_DTSEG1_Pos  8u
#define MCAN_FBTP_ASSUMED_DTSEG1_Msk  (0x1Fu << MCAN_FBTP_ASSUMED_DTSEG1_Pos)
#define MCAN_FBTP_ASSUMED_DTSEG2_Pos  4u
#define MCAN_FBTP_ASSUMED_DTSEG2_Msk  (0x0Fu << MCAN_FBTP_ASSUMED_DTSEG2_Pos)
#define MCAN_FBTP_ASSUMED_DSJW_Pos    0u
#define MCAN_FBTP_ASSUMED_DSJW_Msk    (0x07u << MCAN_FBTP_ASSUMED_DSJW_Pos)
// TDCO field placed at bits 14:8 (same position as MCAN_TDCR in rev B)
#define MCAN_FBTP_ASSUMED_TDCO_Pos    8u
#define MCAN_FBTP_ASSUMED_TDCO_Msk    (0x7Fu << MCAN_FBTP_ASSUMED_TDCO_Pos)
// ---------------------------------------------------------------------------

static inline void mmio_write32(uintptr_t addr, uint32_t val)
{
    *(volatile uint32_t *)addr = val;
}

static inline uint32_t mmio_read32(uintptr_t addr)
{
    return *(volatile uint32_t *)addr;
}

// ---------------------------------------------------------------------------
// Nominal bit timing calculation for 500 kbit/s, 40 MHz peripheral clock
//   Formula (p1468): tq = (NBRP+1) / f_core
//   Bit time = (NTSEG1 + NTSEG2 + 3) * tq
//   Desired: 500 kbit/s -> bit time = 2 µs
//   Assume sample point ~80 %
//
//   With 40 MHz core clock, nominal tq = (NBRP+1) * 25 ns
//   Choose NBRP = 4  -> tq = 125 ns
//   Bit time needed = 2000 ns -> 2000/125 = 16 tq
//   NTSEG1 + NTSEG2 + 3 = 16  -> NTSEG1 + NTSEG2 = 13
//   For ~81 % sample point: NTSEG1 = 10, NTSEG2 = 3 -> (10+1)/(10+3+3) = 0.8125
//   NSJW = 1 (reasonable)
// ---------------------------------------------------------------------------
#define NOMINAL_NBRP   4u
#define NOMINAL_NTSEG1 10u
#define NOMINAL_NTSEG2 3u
#define NOMINAL_NSJW   1u

// ---------------------------------------------------------------------------
// Data bit timing calculation for 2 Mbit/s, 40 MHz peripheral clock
//   Formula (p1462): tq,d = (DBRP+1) / 40e6
//   Data bit time = (DTSEG1 + DTSEG2 + 3) * tq,d
//   Desired: 2 Mbit/s -> bit time = 500 ns
//
//   Choose DBRP = 0  -> tq,d = 25 ns
//   Bit time needed = 500 ns -> 500/25 = 20 tq,d
//   DTSEG1 + DTSEG2 + 3 = 20  -> DTSEG1 + DTSEG2 = 17
//   For ~80 % sample point: DTSEG1 = 13, DTSEG2 = 4 -> (13+1)/(13+4+3) = 0.80
//   DSJW = 1
// ---------------------------------------------------------------------------
#define DATA_DBRP   0u
#define DATA_DTSEG1 13u
#define DATA_DTSEG2 4u
#define DATA_DSJW   1u

// Transmitter delay compensation (p1431/p1478)
//   TDCO must be a non-zero offset appropriate for the data phase
//   TDCO range 0..127 core clock periods
//   Choose TDCO = 10 (explicit assumption, reasonable for 2 Mbit/s)
#define DATA_TDCO   10u

// ---------------------------------------------------------------------------
void mcu_task(void)
{
    uintptr_t const mcan = MCAN0_BASE;

    // Step 1: Enter init mode and set CCE to allow config writes (p1428)
    uint32_t cccr = mmio_read32(mcan + MCAN_CCCR_OFFSET);
    cccr |= (MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    mmio_write32(mcan + MCAN_CCCR_OFFSET, cccr);

    // Step 2: Wait while INIT bit is 0 (wait for init mode acknowledgement)
    while ((mmio_read32(mcan + MCAN_CCCR_OFFSET) & MCAN_CCCR_INIT) == 0u) { }

    // Step 3: Configure nominal bit timing via MCAN_BTP (revision-A, offset 0x1C)
    //   layout = MCAN_NBTP (p1468, errata 10.9)
    {
        uint32_t btp = 0u;
        btp |= (NOMINAL_NSJW   << MCAN_BTP_NSJW_Pos)   & MCAN_BTP_NSJW_Msk;
        btp |= (NOMINAL_NBRP   << MCAN_BTP_NBRP_Pos)   & MCAN_BTP_NBRP_Msk;
        btp |= (NOMINAL_NTSEG1 << MCAN_BTP_NTSEG1_Pos) & MCAN_BTP_NTSEG1_Msk;
        btp |= (NOMINAL_NTSEG2 << MCAN_BTP_NTSEG2_Pos) & MCAN_BTP_NTSEG2_Msk;
        mmio_write32(mcan + MCAN_BTP_OFFSET, btp);
    }

    // Step 4: Configure data-phase bit timing via MCAN_FBTP (revision-A, offset 0x0C)
    //   Layout assumption: same field positions as MCAN_DBTP for timing fields
    //   plus TDCO at 14:8 (flag as assumption)
    {
        uint32_t fbtp = 0u;
        // Enable TDC
        fbtp |= MCAN_FBTP_ASSUMED_TDC_Msk;
        // TDCO at assumed position bits 14:8
        fbtp |= (DATA_TDCO << MCAN_FBTP_ASSUMED_TDCO_Pos) & MCAN_FBTP_ASSUMED_TDCO_Msk;
        // DBRP, DTSEG1, DTSEG2, DSJW using assumed positions
        fbtp |= (DATA_DBRP   << MCAN_FBTP_ASSUMED_DBRP_Pos)   & MCAN_FBTP_ASSUMED_DBRP_Msk;
        fbtp |= (DATA_DTSEG1 << MCAN_FBTP_ASSUMED_DTSEG1_Pos) & MCAN_FBTP_ASSUMED_DTSEG1_Msk;
        fbtp |= (DATA_DTSEG2 << MCAN_FBTP_ASSUMED_DTSEG2_Pos) & MCAN_FBTP_ASSUMED_DTSEG2_Msk;
        fbtp |= (DATA_DSJW   << MCAN_FBTP_ASSUMED_DSJW_Pos)   & MCAN_FBTP_ASSUMED_DSJW_Msk;
        mmio_write32(mcan + MCAN_FBTP_OFFSET, fbtp);
    }

    // Step 5: Set CCCR for CAN-FD normal operation (p18, p1428)
    //   - FDOE and BRSE are mapped to CME[1:0] (p18 assumption)
    //   - NISO must be set to 1 (revision-A erratum, p18)
    //   - CMR[1:0] left as 0 (default)
    //   - FDBS = 0 (no edge filtering for FD)
    //   - FDO = 0 (FD operation disabled? Actually we enable FD via CME bits)
    //     We want FDOE=1 and BRSE=1 for FD support.
    {
        uint32_t cccr_val = mmio_read32(mcan + MCAN_CCCR_OFFSET);
        // Ensure INIT and CCE are still set (they must be)
        cccr_val |= MCAN_CCCR_INIT | MCAN_CCCR_CCE;
        // Apply revision-A required bits
        cccr_val |= MCAN_CCCR_NISO_MISSING;           // NISO=1 mandatory
        cccr_val |= MCAN_CCCR_CME_FDOE;               // CME[0] = FDOE = 1
        cccr_val |= MCAN_CCCR_CME_BRSE;               // CME[1] = BRSE = 1
        // Clear FDBS, FDO for now (safe defaults)
        cccr_val &= ~(MCAN_CCCR_FDBS | MCAN_CCCR_FDO);
        // Leave CMR[1:0] = 0
        cccr_val &= ~MCAN_CCCR_CMR_Msk;
        mmio_write32(mcan + MCAN_CCCR_OFFSET, cccr_val);
    }

    // Step 6: Exit init mode (clears CCE automatically, p1428)
    {
        uint32_t cccr_val = mmio_read32(mcan + MCAN_CCCR_OFFSET);
        cccr_val &= ~MCAN_CCCR_INIT;
        mmio_write32(mcan + MCAN_CCCR_OFFSET, cccr_val);
    }

    // MCAN0 is now configured for CAN-FD 500 kbit/s nominal / 2 Mbit/s data,
    // transmitter delay compensation enabled, normal operation.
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
