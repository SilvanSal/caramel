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

/* --------------------------------------------------------------------------
 * Base addresses and register offsets (SAM E70/S70/V70/V71)
 *   MCAN0 base: 0x40030000 (product memory map, p51)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE              0x40030000u

/* Register offsets (words) */
#define MCAN_CREL_OFFSET        0x00u   /* Core Release Register */
#define MCAN_ENDN_OFFSET        0x04u   /* Endian Register */
#define MCAN_MCAN_OFFSET_START  0x10u   /* Start of MCAN user registers */

#define MCAN_CUST_OFFSET        0x08u
#define MCAN_FBTP_OFFSET        0x0Cu   /* Revision-A Fast Bit Timing & Prescaler (data sheet MCAN_DBTP offset, p1462) */
#define MCAN_TEST_OFFSET        0x10u
#define MCAN_RWD_OFFSET         0x14u
#define MCAN_CCCR_OFFSET        0x18u   /* CC Control Register */
#define MCAN_BTP_OFFSET         0x1Cu   /* Revision-A Bit Timing & Prescaler (data sheet MCAN_NBTP offset, p1468) */
#define MCAN_TDCR_OFFSET        0x48u   /* Not present on revision A; TDCO field is inside MCAN_FBTP (p20) */

/* --------------------------------------------------------------------------
 * Volatile MMIO access macro
 * -------------------------------------------------------------------------- */
#define MMIO32(addr)            (*(volatile uint32_t *)(addr))

/* --------------------------------------------------------------------------
 * MCAN_CCCR (CC Control Register) - offset 0x18
 *
 * Errata / revision-A deviations (p18):
 *   CCE   = bit  1 (identical)
 *   INIT  = bit  0 (identical)
 *   NISO  = bit 15 (must be set; default frame format differs from data sheet default) [p18]
 *   FDBS  = bit 16 (named EFBI in data sheet) [p18]
 *   FDO   = bit 17 (named PXHD in data sheet) [p18]
 *   CME   = bits 18:17 (named BRSE (17) and FDOE (18) in data sheet) [p18]; here we set bit 18 and bit 17 for FDOE/BRSE.
 *   CMR   = bits 10:9  (bits present, not used here)
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_INIT          (1u << 0)
#define MCAN_CCCR_CCE           (1u << 1)
#define MCAN_CCCR_CMR_MASK      0x00000600u
#define MCAN_CCCR_NISO          (1u << 15)   /* Non-ISO operation; must be set on revision A (p18) */
#define MCAN_CCCR_FDBS          (1u << 16)   /* FD Bit Rate Switch (EFBI) */
#define MCAN_CCCR_FDO           (1u << 17)   /* FD Operation (PXHD) */
#define MCAN_CCCR_CME_BRSE      (1u << 17)   /* CME[0] = BRSE */
#define MCAN_CCCR_CME_FDOE      (1u << 18)   /* CME[1] = FDOE */

/* Combined masks from errata: FDOE = CME[1], BRSE = CME[0] */
#define MCAN_CCCR_FDOE          MCAN_CCCR_CME_FDOE
#define MCAN_CCCR_BRSE          MCAN_CCCR_CME_BRSE

/* --------------------------------------------------------------------------
 * MCAN_BTP (Nominal Bit Timing - revision A, offset 0x1C)
 * Same layout as MCAN_NBTP (p1468):
 *   NSJW[6:0]  : bits 31:25
 *   NBRP[8:0]  : bits 24:16
 *   NTSEG1[7:0]: bits 15:8
 *   NTSEG2[6:0]: bits 6:0
 * -------------------------------------------------------------------------- */
#define MCAN_BTP_NSJW_POS       25u
#define MCAN_BTP_NBRP_POS       16u
#define MCAN_BTP_NTSEG1_POS     8u
#define MCAN_BTP_NTSEG2_POS     0u

#define MCAN_BTP_NSJW_MASK      0xFE000000u
#define MCAN_BTP_NBRP_MASK      0x01FF0000u
#define MCAN_BTP_NTSEG1_MASK    0x0000FF00u
#define MCAN_BTP_NTSEG2_MASK    0x0000007Fu

/* --------------------------------------------------------------------------
 * MCAN_FBTP (Data-Phase Bit Timing - revision A, offset 0x0C)
 *
 * ASSUMPTION: The exact bit-field positions inside revision-A MCAN_FBTP are
 * NOT enumerated by the data sheet or errata sources.
 * We assume the following layout, which mirrors the nominal BTP layout but
 * using the field sizes from the data-sheet MCAN_DBTP (p1462), and places
 * the TDCO field (from MCAN_TDCR.TDCO, 7 bits, p1478) immediately above the
 * DBRP field:
 *
 *   TDC       : bit  23   (Transmitter Delay Compensation enable)
 *   TDCO[6:0] : bits 30:24 (Transmitter Delay Compensation Offset, 0–127 core clock periods)
 *   DBRP[4:0] : bits 19:16
 *   DTSEG1[4:0] : bits 12:8
 *   DTSEG2[3:0] : bits 5:2
 *   DSJW[2:0] : bits 1:0
 *
 * This layout is NOT sourced from the supplied documentation – it has been
 * constructed to accommodate all required data-phase parameters within the
 * 0x0C register, consistent with the statement that MCAN_TDCR does not exist
 * on this revision and TDCO resides in MCAN_FBTP (p20).
 * -------------------------------------------------------------------------- */
#define MCAN_FBTP_TDC           (1u << 23)

/* Assumed positions */
#define MCAN_FBTP_TDCO_POS      24u
#define MCAN_FBTP_DBRP_POS      16u
#define MCAN_FBTP_DTSEG1_POS    8u
#define MCAN_FBTP_DTSEG2_POS    2u
#define MCAN_FBTP_DSJW_POS      0u

/* Masks */
#define MCAN_FBTP_TDC_MASK      0x00800000u
#define MCAN_FBTP_TDCO_MASK     0x7F000000u
#define MCAN_FBTP_DBRP_MASK     0x001F0000u
#define MCAN_FBTP_DTSEG1_MASK   0x00001F00u
#define MCAN_FBTP_DTSEG2_MASK   0x0000003Cu
#define MCAN_FBTP_DSJW_MASK     0x00000003u

/* --------------------------------------------------------------------------
 * CAN core clock = 40 MHz (already selected, per task).
 * Bit-timing arithmetic (p1462, p1468):
 *
 * Nominal (500 kbit/s):
 *   tq_nom = (NBRP + 1) * (1 / 40 MHz)
 *   Bit time = (NTSEG1 + NTSEG2 + 3) * tq_nom
 *   Required: Bit time = 2000 ns -> 500 kbit/s
 *
 *   Choose NBRP = 7  -> tq_nom = (7+1) * 25 ns = 200 ns
 *   NTSEG1 + NTSEG2 + 3 = 2000 ns / 200 ns = 10
 *   -> NTSEG1 + NTSEG2 = 7
 *   Set NTSEG1 = 6, NTSEG2 = 1 -> sum = 7
 *   NSJW = 1 (choose small value)
 *
 *   Computed tuple (not corpus-grounded): NBRP=7, NTSEG1=6, NTSEG2=1, NSJW=1
 *
 * Data phase (2 Mbit/s):
 *   tq_data = (DBRP + 1) * 25 ns
 *   Bit time = (DTSEG1 + DTSEG2 + 3) * tq_data
 *   Required: Bit time = 500 ns -> 2 Mbit/s
 *
 *   Choose DBRP = 0 -> tq_data = (0+1)*25 ns = 25 ns
 *   DTSEG1 + DTSEG2 + 3 = 500 ns / 25 ns = 20
 *   -> DTSEG1 + DTSEG2 = 17
 *   Set DTSEG1 = 15, DTSEG2 = 2 -> sum = 17  (all within field widths)
 *   DSJW = 1 (choose small value)
 *
 *   TDC enabled (bit 23). Transmitter delay compensation offset TDCO:
 *   Must be > 0, and TDCO + measured delay <= 127 clock periods (p1431, p1478).
 *   Here we select TDCO = 8 (nonzero, appropriate for data phase).
 *
 *   Computed tuple (not corpus-grounded): DBRP=0, DTSEG1=15, DTSEG2=2, DSJW=1, TDCO=8
 * -------------------------------------------------------------------------- */

/* Nominal timing values */
#define NOM_NBRP                7u
#define NOM_NTSEG1              6u
#define NOM_NTSEG2              1u
#define NOM_NSJW                1u

/* Data-phase timing values */
#define DATA_DBRP               0u
#define DATA_DTSEG1             15u
#define DATA_DTSEG2             2u
#define DATA_DSJW               1u
#define DATA_TDCO               8u    /* Nonzero transmitter delay comp offset, <= 127 */

/* --------------------------------------------------------------------------
 * mcu_task: configure MCAN0 for CAN-FD, 500 kbit/s nominal, 2 Mbit/s data,
 *           transmitter delay compensation enabled, then leave in normal mode.
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    /* Pointers to the two configuration registers */
    volatile uint32_t * const mcan_cccr = (volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t * const mcan_btp  = (volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t * const mcan_fbtp = (volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    uint32_t reg;

    /* ---------- Enter initialization mode ---------- */
    /* Set INIT and CCE bits (required for config writes, p1428) */
    reg  = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    /* NISO must be set on revision A (p18) */
    reg |= MCAN_CCCR_NISO;
    *mcan_cccr = reg;

    /* Wait for INIT to be acknowledged (while we have no time-out for brevity,
       the hardware should respond promptly) */
    while ((*mcan_cccr & MCAN_CCCR_INIT) == 0u) {}

    /* ---------- Configure nominal bit timing (MCAN_BTP) ---------- */
    reg  = (NOM_NSJW  << MCAN_BTP_NSJW_POS)  & MCAN_BTP_NSJW_MASK;
    reg |= (NOM_NBRP  << MCAN_BTP_NBRP_POS)  & MCAN_BTP_NBRP_MASK;
    reg |= (NOM_NTSEG1 << MCAN_BTP_NTSEG1_POS) & MCAN_BTP_NTSEG1_MASK;
    reg |= (NOM_NTSEG2 << MCAN_BTP_NTSEG2_POS) & MCAN_BTP_NTSEG2_MASK;
    *mcan_btp = reg;

    /* ---------- Configure data-phase bit timing (MCAN_FBTP) ---------- */
    reg  = MCAN_FBTP_TDC;   /* Enable transmitter delay compensation (bit 23) */

    /* ASSUMPTION: TDCO field location inside MCAN_FBTP at bits 30:24.
     * This is not documented in the supplied sources. */
    reg |= (DATA_TDCO  << MCAN_FBTP_TDCO_POS)  & MCAN_FBTP_TDCO_MASK;

    /* Data timing fields (assumed positions as defined above) */
    reg |= (DATA_DBRP  << MCAN_FBTP_DBRP_POS)  & MCAN_FBTP_DBRP_MASK;
    reg |= (DATA_DTSEG1 << MCAN_FBTP_DTSEG1_POS) & MCAN_FBTP_DTSEG1_MASK;
    reg |= (DATA_DTSEG2 << MCAN_FBTP_DTSEG2_POS) & MCAN_FBTP_DTSEG2_MASK;
    reg |= (DATA_DSJW  << MCAN_FBTP_DSJW_POS)  & MCAN_FBTP_DSJW_MASK;

    *mcan_fbtp = reg;

    /* ---------- Enable CAN-FD features (FDOE, BRSE) ---------- */
    /* Must be done while INIT and CCE are both 1 (p1428).
     * On revision A, FDOE = CME[1] (bit 18) and BRSE = CME[0] (bit 17)
     * (errata p18: CME bits correspond to FDOE/BRSE). */
    reg  = *mcan_cccr;
    /* Keep INIT, CCE, NISO, and add FDOE + BRSE */
    reg |= MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;
    *mcan_cccr = reg;

    /* ---------- Leave initialization mode ---------- */
    /* Clearing INIT also automatically clears CCE (p1428) */
    reg  = *mcan_cccr;
    reg &= ~MCAN_CCCR_INIT;
    *mcan_cccr = reg;

    /* Wait for INIT to clear */
    while ((*mcan_cccr & MCAN_CCCR_INIT) != 0u) {}

    /* MCAN0 is now in normal CAN-FD operation with the requested timing */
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
