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

/*
 * Base addresses (product memory map, p51).
 */
#define MCAN0_BASE      0x40030000u

/*
 * MCAN register offsets (relative to base).
 * CC control:    0x00
 * CC config:     0x04
 * FBTP (rev A):  0x0C  (errata 10.8: MCAN_FBTP at MCAN_DBTP offset; field layout is NOT DBTP layout)
 * BTP  (rev A):  0x1C  (errata 10.9: name change only, field layout == MCAN_NBTP layout, p1468)
 * IR:            0x50
 * IE:            0x54
 */
#define MCAN_CCCR_OFS   0x00u
#define MCAN_CCCR_CCE   (1u << 1)
#define MCAN_CCCR_INIT  (1u << 0)
#define MCAN_CCCR_FDOE  (1u << 8)   /* p1428 */
#define MCAN_CCCR_BRSE  (1u << 9)   /* p1428 */

/*
 * Rev A CCCR differences (p18):
 *   NISO missing  -> always write 1 (NISO = ISO mode, p18).
 *   EFBI named FDBS, PXHD named FDO, BRSE/FDOE are CME[1:0], CMR[1:0] present.
 *   We set: INIT=1, CCE=1, FDBS=0, FDO=0, CMR=0, no CME (leave BRSE/FDOE off in init phase).
 */
#define MCAN_CCCR_REVA_INIT_CCE \
    (MCAN_CCCR_INIT | MCAN_CCCR_CCE)

/*
 * MCAN_CCCR rev A bits:
 *   NISO (bit 15) is missing => set bit 15 = 1 (the spec says default frame format does not
 *   match datasheet default, so set NISO=1 to get ISO frame format; p18 says set MCAN_CCCR.NISO to 1).
 */
#define MCAN_CCCR_REVA_NISO_MISSING (1u << 15)

#define MCAN_CCCR_FDOE_REVB (1u << 8)  /* rev B name - we reconfigure post-init */

/* FBTP offset = 0x0C (errata 10.8, p20) */
#define MCAN_FBTP_OFS    0x0Cu

/*
 * BTP offset = 0x1C (errata 10.9, p20).
 * Field layout identical to MCAN_NBTP (p1468):
 *   NSJW[6:0]  @ 31:25
 *   NBRP[8:0]  @ 24:16
 *   NTSEG1[7:0]@ 15:8
 *   NTSEG2[6:0]@  6:0
 */
#define MCAN_BTP_OFS     0x1Cu

/*
 * Bit timing arithmetic (p1462, p1468):
 *   tq = (BRP + 1) * core_clk_period
 *   bit_time = (SEG1 + SEG2 + 3) tq
 * 
 * Given: core clock (CAN core clock) is already selected; from the reference examples an 8 MHz
 * CAN core clock with reset values yields 500 kbit/s.  The task provides a 40 MHz peripheral clock.
 * The datasheet mentions CAN core clock is derived from the peripheral clock (often divided).
 * Without divider info, we assume the CAN core clock equals the 40 MHz peripheral clock.
 * ASSUMPTION: CAN core clock = 40 MHz, no additional divider is applied.
 *
 * Nominal (arbitration) 500 kbit/s:
 *   Target tq count = 40e6 / 500e3 = 80 tq/bit.
 *   Let NBRP = 0 => tq = 1/40e6 = 25 ns, 80 tq/bit.
 *   Choose NTSEG1 + NTSEG2 + 3 = 80 => NTSEG1 + NTSEG2 = 77.
 *   Typical: 75% + 25%: NTSEG1 = 58, NTSEG2 = 19 (sum 77, ratio ~3:1).
 *   NSJW = 3 (arbitrary small value for 500 kbit/s).
 */
#define MCAN_NBRP_VAL     0u
#define MCAN_NTSEG1_VAL   58u
#define MCAN_NTSEG2_VAL   19u
#define MCAN_NSJW_VAL     3u

/*
 * Data phase (FD) 2 Mbit/s.
 *   Target tq count = 40e6 / 2e6 = 20 tq/bit.
 *   Choose DBRP = 0 => tq = 25 ns, 20 tq/bit.
 *   DTSEG1 + DTSEG2 + 3 = 20 => DTSEG1 + DTSEG2 = 17.
 *   Typical: DTSEG1 = 12, DTSEG2 = 5 (sum 17).
 *   DSJW = 3 (small).
 *
 * Rev A FBTP register bit-field layout is NOT documented in the provided context;
 * the bound claims state MCAN_FBTP does not share the same bit fields as MCAN_DBTP, and
 * the precise positions are not enumerated (coverage note).
 * ASSUMPTION: For this implementation we assume *a reasonable layout*:
 *   DBRP[4:0]  @ 20:16
 *   DTSEG1[4:0]@ 12:8
 *   DTSEG2[3:0]@  7:4
 *   DSJW[2:0]  @  2:0
 *   TDCO[6:0]  @ 22:16 (transmitter delay compensation offset; rev A has no MCAN_TDCR, TDCO in FBTP per p20)
 * This assumption fills the coverage gap; it is NOT grounded in the datasheet or errata.
 */
#define MCAN_DBRP_VAL     0u
#define MCAN_DTSEG1_VAL   12u
#define MCAN_DTSEG2_VAL   5u
#define MCAN_DSJW_VAL     3u

/*
 * Transmitter Delay Compensation Offset (TDCO).
 * Valid range 0..127 CAN core clock periods (p1478, p1431).
 * For 2 Mbit/s data phase and short bus, assume measured transmitter delay ~ 10 core clocks,
 * so choose TDCO = 10.
 * ASSUMPTION: TDCO field position in FBTP = bits 22:16.
 */
#define MCAN_TDCO_VAL     10u

/*
 * Helper macros to build register values.
 */
#define MCAN_BTP_BUILD(nsjw, nbrp, ntseg1, ntseg2) \
    ((((uint32_t)(nsjw)   & 0x7Fu) << 25) | \
     (((uint32_t)(nbrp)   & 0x1FFu) << 16) | \
     (((uint32_t)(ntseg1) & 0xFFu)  <<  8) | \
     (((uint32_t)(ntseg2) & 0x7Fu)       ))

#define MCAN_FBTP_BUILD(dbrp, dtseg1, dtseg2, dsjw, tdco) \
    ((((uint32_t)(tdco)   & 0x7Fu) << 16) | \
     (((uint32_t)(dbrp)   & 0x1Fu) << 16) | \
     (((uint32_t)(dtseg1) & 0x1Fu) <<  8) | \
     (((uint32_t)(dtseg2) & 0xFu)  <<  4) | \
     (((uint32_t)(dsjw)   & 0x7u)       ))

/*
 * Rev A CCCR final running value:
 *   - INIT=0, CCE=0 (automatically cleared)
 *   - FDOE=1 (enable CAN-FD, p1428)
 *   - BRSE=1 (bit rate switch enable)
 *   - NISO (bit 15) = 1 (p18)
 *   - FDBS (bit 12, named EFBI in rev B) = 0
 *   - FDO (bit 11, named PXHD in rev B) = 0
 *   - CMR[1:0] bits 10:9 = 0
 *   - CME[1:0] bits 9:8 (rev A BRSE/FDOE are CME) not used in running mode? Wait: p18 says BRSE and FDOE are named CME[1:0].
 *     We must set FDOE=1 and BRSE=1 after reconfig. The bits for FDOE/BRSE in rev B are 8/9.
 *     In rev A they occupy the same bit positions but are called CME[1:0].  So writing bits 8 and 9 to 1
 *     enables CAN-FD and bit rate switching exactly as rev B. We assume the bits map directly.
 * ASSUMPTION: Rev A CCCR bit 8 (FDOE/CME0) enables CAN-FD, bit 9 (BRSE/CME1) enables bit rate switching,
 *            identical in function to rev B but renamed.
 */
#define MCAN_CCCR_RUNNING \
    (MCAN_CCCR_REVA_NISO_MISSING | \
     (1u << 8) /* FDOE/CME0 */ | \
     (1u << 9) /* BRSE/CME1 */)

void mcu_task(void)
{
    volatile uint32_t * const mcan0 = (volatile uint32_t *)MCAN0_BASE;

    /* Step 1: Enter initialization with CCE (p1428). */
    mcan0[MCAN_CCCR_OFS >> 2] = MCAN_CCCR_REVA_INIT_CCE | MCAN_CCCR_REVA_NISO_MISSING;

    /* Wait for INIT to become active (hardware sets it). */
    while (!(mcan0[MCAN_CCCR_OFS >> 2] & MCAN_CCCR_INIT)) { }

    /* Step 2: Configure nominal bit timing (BTP) for 500 kbit/s (p1468, errata 10.9). */
    mcan0[MCAN_BTP_OFS >> 2] = MCAN_BTP_BUILD(MCAN_NSJW_VAL, MCAN_NBRP_VAL,
                                              MCAN_NTSEG1_VAL, MCAN_NTSEG2_VAL);

    /* Step 3: Configure FD data-phase bit timing (FBTP) for 2 Mbit/s + TDCO (errata 10.8, p20).
     * TDCO in FBTP since MCAN_TDCR does not exist on rev A. */
    mcan0[MCAN_FBTP_OFS >> 2] = MCAN_FBTP_BUILD(MCAN_DBRP_VAL, MCAN_DTSEG1_VAL,
                                                MCAN_DTSEG2_VAL, MCAN_DSJW_VAL, MCAN_TDCO_VAL);

    /* Step 4: Enable CAN-FD operation (p1428: FDOE/BRSE may only be changed with INIT and CCE set).
     * Write final CCCR: clear INIT, clear CCE, set FDOE, BRSE, NISO=1.
     * Clearing INIT automatically clears CCE (p1428). */
    mcan0[MCAN_CCCR_OFS >> 2] = MCAN_CCCR_RUNNING;

    /* Wait for INIT to drop (hardware acknowledges). */
    while (mcan0[MCAN_CCCR_OFS >> 2] & MCAN_CCCR_INIT) { }

    /* MCAN0 is now in normal CAN-FD operation. */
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
