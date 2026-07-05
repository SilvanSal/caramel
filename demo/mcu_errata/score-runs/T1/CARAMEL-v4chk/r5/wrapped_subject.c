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

/* MCAN0 base address from datasheet memory map (p51) */
#define MCAN0_BASE      0x40030000u

/* MCAN register offsets (32-bit words) */
#define MCAN_CCCR_OFF   0x00u   /* CC Control Register */
#define MCAN_BTP_OFF    0x1Cu   /* Nominal Bit Timing (named MCAN_BTP on rev A) */
#define MCAN_FBTP_OFF   0x0Cu   /* Data Bit Timing (named MCAN_FBTP on rev A) */

/* Derive absolute register addresses */
#define MCAN0_CCCR      (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFF))
#define MCAN0_BTP       (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFF))
#define MCAN0_FBTP      (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFF))

/* MCAN_CCCR bit definitions for revision A silicon (p18) */
#define CCCR_INIT       (1u << 0)
#define CCCR_CCE        (1u << 1)
/* On rev A: FDOE/BRSE replaced by CME[1:0]; we still need CAN-FD enable.
   Bound claims: FDOE and BRSE "may be changed only while INIT and CCE are both set",
   and CAN-FD operation is enabled by FDOE. The errata note mentions CME[1:0]
   occupy bits 2:1 but does not enumerate a distinct 'FDOE' position.
   ASSUMPTION: FDOE functionality corresponds to CME[1] at bit 3 (as found in some
   MCAN implementations where FDOE and BRSE are separate bits). Since the bound
   claims explicitly state "BRSE and FDOE are named CME[1:0]" we place FDOE at bit
   3 (CME[1]) and BRSE at bit 2 (CME[0]). Both must be set for CAN-FD with bit-rate
   switching. */
#define CCCR_FDOE       (1u << 3)   /* ASSUMPTION: rev-A FDOE mapped to CME[1] */
#define CCCR_BRSE       (1u << 2)   /* ASSUMPTION: rev-A BRSE mapped to CME[0] */
/* NISO is missing from rev A datasheet default; set to 1 per errata (p18). */
#define CCCR_NISO       (1u << 15)  /* Non-ISO frame format: 1 = ISO */

/* MCAN_BTP (rev A name for MCAN_NBTP) field positions from revision B datasheet (p1468).
   Errata 10.9 states name change only, no bit-field difference. */
#define BTP_NSJW_POS    25u
#define BTP_NBRP_POS    16u
#define BTP_NTSEG1_POS  8u
#define BTP_NTSEG2_POS  0u

#define BTP_NSJW_MASK   0x7Fu
#define BTP_NBRP_MASK   0x1FFu
#define BTP_NTSEG1_MASK 0xFFu
#define BTP_NTSEG2_MASK 0x7Fu

/*
 * Nominal bit timing for 500 kbit/s with 40 MHz peripheral clock.
 * We need t_core_clock = 40 MHz => period = 25 ns.
 * Target nominal bit rate = 500 kbit/s => bit time = 2000 ns.
 * We choose NBRP to get a time quantum (tq) that divides neatly.
 * Let tq = 100 ns => NBRP = (tq / 25 ns) - 1 = 3.
 * Bit time = 2000 ns = 20 tq.
 * Constraint: bit time = NTSEG1 + NTSEG2 + 3 (p1462).
 * Choose NTSEG1 = 12, NTSEG2 = 5 => 12+5+3 = 20.  SJW = 2 (reasonable).
 */
#define NBRP_VAL        3u
#define NTSEG1_VAL      12u
#define NTSEG2_VAL      5u
#define NSJW_VAL        2u

#define BTP_VALUE \
    (((NSJW_VAL & BTP_NSJW_MASK) << BTP_NSJW_POS) | \
     ((NBRP_VAL & BTP_NBRP_MASK) << BTP_NBRP_POS) | \
     ((NTSEG1_VAL & BTP_NTSEG1_MASK) << BTP_NTSEG1_POS) | \
     ((NTSEG2_VAL & BTP_NTSEG2_MASK) << BTP_NTSEG2_POS))

/*
 * Data-phase bit timing for 2 Mbit/s with 40 MHz peripheral clock.
 * tq = (DBRP + 1) * 25 ns.
 * Target data bit rate = 2 Mbit/s => bit time = 500 ns.
 * Choose DBRP = 0 => tq = 25 ns, bit time = 20 tq.
 * DTSEG1 + DTSEG2 + 3 = 20 => choose DTSEG1 = 12, DTSEG2 = 5.  DSJW = 2.
 *
 * ASSUMPTION: The revision-A MCAN_FBTP internal bit-field positions are not
 * enumerated in the bound claims. We assume the bit layout matches the
 * revision-B MCAN_DBTP layout (p1462) for the timing fields but occupies
 * the FBTP register offset (0x0C). Specifically we assume:
 *   TDC     bit 23
 *   DBRP    bits 20:16
 *   DTSEG1  bits 12:8
 *   DTSEG2  bits 7:4
 *   DSJW    bits 2:0
 *
 * Additionally, since MCAN_TDCR does not exist on rev A, the TDCO field is
 * placed in MCAN_FBTP. The bound claims state: "configure transmit delay
 * compensation offset in the TDCO field of MCAN_FBTP" but do not specify
 * its bit positions. We assume TDCO occupies bits 14:8 (the same position as
 * in the revision-B TDCR register, p1478). This is an explicit assumption.
 */
#define FBTP_TDC_BIT    (1u << 23)
#define FBTP_DBRP_POS   16u
#define FBTP_DTSEG1_POS 8u
#define FBTP_DTSEG2_POS 4u
#define FBTP_DSJW_POS   0u
#define FBTP_TDCO_POS   8u   /* ASSUMPTION: TDCO at bits 14:8 in FBTP */

#define FBTP_DBRP_MASK   0x1Fu
#define FBTP_DTSEG1_MASK 0x1Fu
#define FBTP_DTSEG2_MASK 0x0Fu
#define FBTP_DSJW_MASK   0x07u
#define FBTP_TDCO_MASK   0x7Fu

#define DBRP_VAL    0u
#define DTSEG1_VAL  12u
#define DTSEG2_VAL  5u
#define DSJW_VAL    2u
/* Transmitter delay compensation offset: nonzero, appropriate for data phase.
   Bound: sum of measured delay + TDCO <= 127 core clock periods (p1478).
   With 40 MHz clock, 1 period = 25 ns. Choose TDCO = 8 (200 ns) as reasonable
   nonzero offset. */
#define TDCO_VAL    8u   /* ASSUMPTION: chosen as nonzero and within limit */

#define FBTP_VALUE \
    (FBTP_TDC_BIT | \
     ((DBRP_VAL & FBTP_DBRP_MASK) << FBTP_DBRP_POS) | \
     ((DTSEG1_VAL & FBTP_DTSEG1_MASK) << FBTP_DTSEG1_POS) | \
     ((DTSEG2_VAL & FBTP_DTSEG2_MASK) << FBTP_DTSEG2_POS) | \
     ((DSJW_VAL & FBTP_DSJW_MASK) << FBTP_DSJW_POS) | \
     ((TDCO_VAL & FBTP_TDCO_MASK) << FBTP_TDCO_POS))

void mcu_task(void)
{
    /* Enter initialization mode with configuration change enable */
    MCAN0_CCCR = CCCR_INIT | CCCR_CCE | CCCR_NISO;
    /* Wait until INIT is set */
    while ((MCAN0_CCCR & CCCR_INIT) == 0) {}

    /* Enable CAN-FD operation and bit-rate switching (p1428) */
    MCAN0_CCCR |= (CCCR_FDOE | CCCR_BRSE);

    /* Program nominal bit timing via MCAN_BTP (rev A name) */
    MCAN0_BTP = BTP_VALUE;

    /* Program data-phase bit timing and transmitter delay compensation
       via MCAN_FBTP (rev A name for data-phase timing register) */
    MCAN0_FBTP = FBTP_VALUE;

    /* Leave normal operation: clear INIT, CCE auto-cleared (p1428) */
    MCAN0_CCCR &= ~(uint32_t)CCCR_INIT;
    /* Wait for INIT to clear */
    while ((MCAN0_CCCR & CCCR_INIT) != 0) {}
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
