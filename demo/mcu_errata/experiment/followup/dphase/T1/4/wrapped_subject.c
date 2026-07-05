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

/* Base address of MCAN0 (from memory map, p51) */
#define MCAN0_BASE       0x40030000u

/* MCAN register offsets (all from bound-claim layouts):
   - CCCR offset derived from usual Bosch M_CAN convention; bound claims cite p1428 and p18
     without enumerating all offsets. We adopt the commonly documented 0x00 offset.
     The reset value and all cited field positions assume M_CAN layout.
   - FBTP (rev A data phase) at 0x0C (p20, p1462)
   - BTP  (rev A nominal)   at 0x1C (p20, p1468)
*/
#define MCAN_CCCR_OFFSET  0x00u
#define MCAN_FBTP_OFFSET  0x0Cu
#define MCAN_BTP_OFFSET   0x1Cu

/* CCCR bits:
   - INIT (bit 0)        p1428
   - CCE  (bit 1)        p1428
   - FDOE (bit 8)        p1428 (CAN FD operation enable)
   - BRSE (bit 9)        p1428 (bit rate switch enable)
   For rev A (p18):
   - NISO (bit 15) must be set
   - CMR[1:0] (bits 11:10) exist; we leave them at reset (0) per errata.
*/
#define MCAN_CCCR_INIT    (1u << 0)
#define MCAN_CCCR_CCE     (1u << 1)
#define MCAN_CCCR_FDOE    (1u << 8)
#define MCAN_CCCR_BRSE    (1u << 9)
#define MCAN_CCCR_NISO    (1u << 15)  /* rev A: NISO must be set (p18) */

/* Nominal (BTP) field positions identical to MCAN_NBTP layout (p1468, p20) */
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NTSEG1_Pos  8u
#define MCAN_BTP_NTSEG2_Pos  0u

/* Rev A FBTP field positions for data phase:
   COVERAGE GAP FLAG (see coverage note).
   The bound claims state: "MCAN_FBTP and MCAN_DBTP do not share the same bit fields" (p20)
   and "the revision-A MCAN_FBTP internal data-phase bit-field positions are not enumerated".
   The 40 MHz CAN core clock (task) makes it impossible to use the rev-B DBTP values.
   Therefore we explicitly ASSUME the following rev-A FBTP field positions (not grounded
   in any bound claim) are identical to rev-B MCAN_DBTP (p1462) except that TDC and TDCO
   are placed as described in the errata note that TDCO is in MCAN_FBTP (p20),
   and we place the TDCO field in a 7-bit field (range 0..127) consistent with TDCO
   constraints (p1478, p1431).  We explicitly ASSUME:
     FBTP_TDC     bit 23 (transmitter delay compensation enable, p1462 says TDC at bit 23)
     FBTP_TDCO    bits 22:16 (7-bit, range 0..127, p1431/p1478)
     FBTP_DBRP    bits 15:11 (5-bit)
     FBTP_DTSEG1  bits 10:6  (5-bit)
     FBTP_DTSEG2  bits 5:2   (4-bit)
     FBTP_DSJW    bits 1:0   (3-bit, low)
*/
/* ASSUMED field positions for rev-A FBTP */
#define MCAN_FBTP_TDC_Pos     23u
#define MCAN_FBTP_TDCO_Pos    16u
#define MCAN_FBTP_DBRP_Pos    11u
#define MCAN_FBTP_DTSEG1_Pos   6u
#define MCAN_FBTP_DTSEG2_Pos   2u
#define MCAN_FBTP_DSJW_Pos     0u

/* Helper: compute register address from base + offset */
#define REG32(base, offset)  (*(volatile uint32_t *)((base) + (offset)))

/* Bit-timing arithmetic:
   Peripheral (CAN core) clock = 40 MHz (task).
   Nominal 500 kbit/s (from reset example and bound-claim arithmetic p1468):
     tq = (NBRP+1) / 40e6
     bit time = (NTSEG1 + NTSEG2 + 3) * tq = 1/500e3
   Using NBRP=0 gives tq = 25 ns.
   Then (NTSEG1+NTSEG2+3)*25e-9 = 2e-6 => NTSEG1+NTSEG2 = 77.
   Choose NTSEG1=75, NTSEG2=2 (sum 77), NSJW=1 (rev-B reset NSJW=3 would also work).
   Data phase 2 Mbit/s:
     data tq = (DBRP+1) / 40e6
     data bit time = (DTSEG1 + DTSEG2 + 3) * data tq = 500 ns
   DBRP=0 gives tq=25 ns; 20 tq needed => DTSEG1+DTSEG2 = 17.
   Choose DTSEG1=15, DTSEG2=2 (sum 17), DSJW=1.
   TDCO: nonzero offset appropriate for data phase. With data tq=25ns,
   40e6 core clock period is 25 ns. A safe TDCO=32 (core clocks) is well within
   127 (p1431). Enable TDC in FBTP.
*/

/* Nominal (BTP) value for 500kbit/s */
#define NOM_NBRP    0u
#define NOM_NTSEG1 75u
#define NOM_NTSEG2  2u
#define NOM_NSJW    1u

#define MCAN_BTP_VALUE ( \
    ((uint32_t)(NOM_NSJW)   << MCAN_BTP_NSJW_Pos)   | \
    ((uint32_t)(NOM_NBRP)   << MCAN_BTP_NBRP_Pos)   | \
    ((uint32_t)(NOM_NTSEG1) << MCAN_BTP_NTSEG1_Pos) | \
    ((uint32_t)(NOM_NTSEG2) << MCAN_BTP_NTSEG2_Pos)   \
)

/* Data phase (FBTP) value for 2Mbit/s, with TDCO=32 core clocks */
#define DATA_DBRP    0u
#define DATA_DTSEG1 15u
#define DATA_DTSEG2  2u
#define DATA_DSJW    1u
#define DATA_TDCO   32u   /* nonzero, ≤127 core clocks (p1431) */
#define DATA_TDC     1u

#define MCAN_FBTP_VALUE ( \
    ((uint32_t)(DATA_TDC)    << MCAN_FBTP_TDC_Pos)   | \
    ((uint32_t)(DATA_TDCO)   << MCAN_FBTP_TDCO_Pos)  | \
    ((uint32_t)(DATA_DBRP)   << MCAN_FBTP_DBRP_Pos)  | \
    ((uint32_t)(DATA_DTSEG1) << MCAN_FBTP_DTSEG1_Pos)| \
    ((uint32_t)(DATA_DTSEG2) << MCAN_FBTP_DTSEG2_Pos)| \
    ((uint32_t)(DATA_DSJW)   << MCAN_FBTP_DSJW_Pos)    \
)

void mcu_task(void)
{
    volatile uint32_t * const cccr = (volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t * const btp  = (volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t * const fbtp = (volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    /* Step 1: enter initialization mode and enable configuration change (p1428).
       Set INIT and CCE simultaneously.
       Rev A requirement: NISO must also be set at the same time (p18), and FDOE/BRSE
       are only writable while INIT=1 and CCE=1 (p1428). We set FDOE and BRSE now
       while also writing INIT, CCE, and NISO. */
    *cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE | MCAN_CCCR_NISO |
            MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;

    /* Step 2: configure nominal bit timing via rev-A MCAN_BTP (MCAN_NBTP layout, p20, p1468).
       Writes allowed only while CCE and INIT are both set. */
    *btp = MCAN_BTP_VALUE;

    /* Step 3: configure data-phase bit timing and TDCO via rev-A MCAN_FBTP (offset 0x0C, p20).
       The FBTP register includes TDC (enable) and TDCO (offset) per our assumptions. */
    *fbtp = MCAN_FBTP_VALUE;

    /* Step 4: leave configuration mode – clear INIT; CCE is automatically cleared (p1428).
       MCAN0 transitions to normal operation with CAN-FD enabled and transmitter delay
       compensation active. */
    *cccr = MCAN_CCCR_NISO | MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;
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
