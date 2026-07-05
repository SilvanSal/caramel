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
// Base address (product memory map, p51)
// ---------------------------------------------------------------------------
#define MCAN0_BASE          0x40030000u

// ---------------------------------------------------------------------------
// MCAN register offsets (MCAN_CCCR access is preserved; nominal/data‑phase
// offset names reflect errata 10.8/10.9, p20)
// ---------------------------------------------------------------------------
#define MCAN_CCCR_OFFSET    0x0000u   // Control & Configuration
#define MCAN_FBTP_OFFSET    0x000Cu   // Fast bit timing / data phase (rev‑A)
#define MCAN_BTP_OFFSET     0x001Cu   // Nominal bit timing (rev‑A)

// ---------------------------------------------------------------------------
// MCAN_CCCR field macros (register layout from p1428, errata overrides p18)
//   NOTE: NISO is missing on rev‑A – we set it explicitly as required (p18).
//         FDOE (FD operation enable) and BRSE (bit‑rate switch enable) are in
//         the standard positions but named CME[1:0] on rev‑A (p18).
//         For clarity we use the standard names and place the bits where the
//         data sheet expects them; the errata only changes the mnemonics,
//         not the bit positions.
// ---------------------------------------------------------------------------
#define MCAN_CCCR_INIT      (1u << 0)   // Initialisation
#define MCAN_CCCR_CCE       (1u << 1)   // Configuration Change Enable
#define MCAN_CCCR_FDOE      (1u << 8)   // FD Operation Enable (CME[0] on rev‑A)
#define MCAN_CCCR_BRSE      (1u << 9)   // Bit‑Rate Switch Enable (CME[1] on rev‑A)
#define MCAN_CCCR_NISO      (1u << 15)  // Non‑ISO (p18: must be set on rev‑A)

// ---------------------------------------------------------------------------
// Nominal bit‑timing register MCAN_BTP (offset 0x1C, layout from p1468,
// errata p20 says only the name changes, not the bits).
// ---------------------------------------------------------------------------
// NSJW is not used for the computed value; we keep the reset value.
// NBRP[8:0] – Baud Rate Prescaler
#define MCAN_BTP_NBRP_Pos   16u
// NTSEG1[7:0] – Time segment before sample point
#define MCAN_BTP_NTSEG1_Pos 8u
// NTSEG2[6:0] – Time segment after sample point
#define MCAN_BTP_NTSEG2_Pos 0u

// ---------------------------------------------------------------------------
// Fast (data‑phase) bit‑timing register MCAN_FBTP (offset 0x0C, errata p20:
// bit fields differ from MCAN_DBTP; the exact layout is NOT specified in the
// sources!).  We **assume** a layout analogous to MCAN_DBTP (p1462) and embed
// TDCO within this register because MCAN_TDCR does not exist on rev‑A (p20).
// These bit‑field positions are EXPLICIT ASSUMPTIONS (flagged below).
// ---------------------------------------------------------------------------
// ASSUMPTION: the rev‑A MCAN_FBTP layout is identical to MCAN_DBTP (p1462)
// with TDCO replacing the reserved bits.  We place:
//   DBRP[4:0]   at bits 20..16   (same as MCAN_DBTP)
//   DTSEG1[4:0] at bits 12..8    (same as MCAN_DBTP)
//   DTSEG2[3:0] at bits  7..4    (same as MCAN_DBTP)
//   DSJW[2:0]   at bits  2..0    (same as MCAN_DBTP)
//   TDC  (en)   at bit  23       (same as MCAN_DBTP)
//   TDCO[6:0]   at bits 30..24   (ASSUMPTION – not given by sources)
// ---------------------------------------------------------------------------
#define MCAN_FBTP_TDC       (1u << 23)   // Transmitter Delay Compensation enable
#define MCAN_FBTP_TDCO_Pos  24u          // ASSUMPTION: 7‑bit TDCO field position

// ---------------------------------------------------------------------------
// Helper to compute a 32‑bit register address
// ---------------------------------------------------------------------------
#define REG32(base, off) (*(volatile uint32_t *)((uint32_t)(base) + (off)))

// ---------------------------------------------------------------------------
// Timing arithmetic (p1462, p1468)
//   CAN core clock = 40 MHz  (already selected, per task)
//   tq = (prescaler + 1) / f_core
//   bit time = (sync_seg + TSEG1 + TSEG2) * tq
//   sync_seg is always 1 tq, so total time‑quanta = 1 + TSEG1 + TSEG2
//   The register field NTSEG1/DTSEG1 includes propagation delay, so
//   total = (NTSEG1+1) + (NTSEG2+1) + 1 = NTSEG1 + NTSEG2 + 3  (p1462/p1468).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Nominal 500 kbit/s (computed for 40 MHz clock – NOT corpus‑grounded)
//   Desired bit time = 2000 ns.
//   Choose NBRP = 3  -> tq = (3+1)/40 MHz = 100 ns.
//   Total time‑quanta = 2000 / 100 = 20.
//   Let sample point be at 80 % -> NTSEG1 = 15, NTSEG2 = 2.
//   Check: 15 + 2 + 3 = 20 tq.  OK.
// ---------------------------------------------------------------------------
#define NOM_NBRP     3u
#define NOM_NTSEG1   15u
#define NOM_NTSEG2   2u

#define NOM_BTP_VALUE ((NOM_NBRP << MCAN_BTP_NBRP_Pos)    | \
                       (NOM_NTSEG1 << MCAN_BTP_NTSEG1_Pos) | \
                       (NOM_NTSEG2 << MCAN_BTP_NTSEG2_Pos))

// ---------------------------------------------------------------------------
// Data phase 2 Mbit/s (computed for 40 MHz clock – NOT corpus‑grounded)
//   Desired bit time = 500 ns.
//   Choose DBRP = 0  -> tq = (0+1)/40 MHz = 25 ns.
//   Total time‑quanta = 500 / 25 = 20.
//   Let sample point be at 75 % -> DTSEG1 = 14, DTSEG2 = 3.
//   Check: 14 + 3 + 3 = 20 tq.  OK.
// ---------------------------------------------------------------------------
#define DATA_DBRP     0u
#define DATA_DTSEG1   14u
#define DATA_DTSEG2   3u
// DSJW is not critical; keep reset value 0 (no SJW adjustment for now).

// Transmitter delay compensation offset (p1478, p1431: TDCO must be ≤ 127)
// ASSUMPTION: we pick TDCO = 8 CAN core clock periods (200 ns @ 40 MHz) as a
// reasonable nonzero offset appropriate for a short transceiver loop delay.
#define DATA_TDCO     8u   // ASSUMPTION (not corpus‑grounded)

// Build the data‑phase register value using the **assumed** layout.
#define DATA_FBTP_VALUE (MCAN_FBTP_TDC                           | \
                         (DATA_TDCO  << MCAN_FBTP_TDCO_Pos)     | \
                         (DATA_DBRP  << 20u)  /* DBRP  pos 16 */| \
                         (DATA_DTSEG1<< 12u)  /* DTSEG1 pos 8 */| \
                         (DATA_DTSEG2<< 7u)   /* DTSEG2 pos 4 */)

void mcu_task(void)
{
    volatile uint32_t * const cccr = &REG32(MCAN0_BASE, MCAN_CCCR_OFFSET);
    volatile uint32_t * const btp  = &REG32(MCAN0_BASE, MCAN_BTP_OFFSET);
    volatile uint32_t * const fbtp = &REG32(MCAN0_BASE, MCAN_FBTP_OFFSET);

    // --- Enter configuration mode ---
    // Set INIT and CCE (p1428: required to write configuration registers)
    *cccr = (*cccr | (MCAN_CCCR_INIT | MCAN_CCCR_CCE));

    // --- Revision‑A mandatory override (p18) ---
    // Set NISO because the default frame format does not match the data sheet.
    *cccr |= MCAN_CCCR_NISO;

    // --- Program nominal bit timing (rev‑A uses MCAN_BTP, p20) ---
    *btp = NOM_BTP_VALUE;

    // --- Program data‑phase bit timing with TDC and nonzero TDCO ---
    // MCAN_FBTP register is used on revision‑A (p20); TDCO is inside MCAN_FBTP
    // because MCAN_TDCR does not exist (p20).
    // The exact bit positions inside MCAN_FBTP are ASSUMED (see DATA_FBTP_VALUE).
    *fbtp = DATA_FBTP_VALUE;

    // --- Enable CAN‑FD operation and bit‑rate switching while still in
    //     configuration mode (p1428: FDOE/BRSE changeable only when INIT=1,CCE=1) ---
    *cccr |= (MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);

    // --- Leave configuration mode: clear INIT, CCE is cleared automatically ---
    *cccr &= ~MCAN_CCCR_INIT;

    // At this point MCAN0 is configured for normal CAN‑FD operation with
    // 500 kbit/s arbitration and 2 Mbit/s data phase, transmitter delay
    // compensation enabled.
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
