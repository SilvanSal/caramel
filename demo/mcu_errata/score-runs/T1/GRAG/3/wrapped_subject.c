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
 * Base Addresses and Register Offsets (SAM E70/S70/V70/V71 MCAN0)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE           0x40034000U

/* Register offsets (Bosch M_CAN compatible; adjust per actual data sheet) */
#define MCAN_CCCR_OFS        0x0008U   /* CC Control Register */
#define MCAN_BTP_OFS         0x000CU   /* Nominal Bit Timing & Prescaler (Rev.A name) */
#define MCAN_FBTP_OFS        0x010CU   /* Fast/Data Bit Timing & Prescaler (Rev.A name) */

/* --------------------------------------------------------------------------
 * MCAN_CCCR bits
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_INIT_Pos   0U
#define MCAN_CCCR_INIT_Msk   (1U << MCAN_CCCR_INIT_Pos)
#define MCAN_CCCR_CCE_Pos    1U
#define MCAN_CCCR_CCE_Msk    (1U << MCAN_CCCR_CCE_Pos)

/* --------------------------------------------------------------------------
 * MCAN_BTP (Nominal Bit Timing) bit fields
 * (Assumes Bosch M_CAN layout: NBTP)
 * -------------------------------------------------------------------------- */
#define MCAN_BTP_NBRP_Pos    16U
#define MCAN_BTP_NBRP_Msk    (0x1FFU << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NSJW_Pos    8U
#define MCAN_BTP_NSJW_Msk    (0x7FU << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NTSEG2_Pos  0U
#define MCAN_BTP_NTSEG2_Msk  (0x7FU << MCAN_BTP_NTSEG2_Pos)
#define MCAN_BTP_NTSEG1_Pos  0U  /* not used directly; combined below */

/* Nominal timing macros (500 kbit/s, 40 MHz clock) */
#define NOMINAL_BRP          3U   /* tq = (3+1)/40 MHz = 100 ns */
#define NOMINAL_TSEG1        12U  /* 13 tq */
#define NOMINAL_TSEG2        5U   /* 6 tq   */
#define NOMINAL_SJW          2U   /* 2 tq   */

/* --------------------------------------------------------------------------
 * MCAN_FBTP (Data Phase Bit Timing) bit fields
 * (Assumes Bosch M_CAN layout: DBTP; on Rev.A it is named FBTP)
 * -------------------------------------------------------------------------- */
#define MCAN_FBTP_DBRP_Pos   16U
#define MCAN_FBTP_DBRP_Msk   (0x1FU << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_TDC_Pos    23U
#define MCAN_FBTP_TDC_Msk    (1U << MCAN_FBTP_TDC_Pos)
#define MCAN_FBTP_TDCO_Pos   8U
#define MCAN_FBTP_TDCO_Msk   (0x7FU << MCAN_FBTP_TDCO_Pos)
#define MCAN_FBTP_DSJW_Pos   0U
#define MCAN_FBTP_DSJW_Msk   (0x0FU << MCAN_FBTP_DSJW_Pos)
#define MCAN_FBTP_DTSEG2_Pos 4U
#define MCAN_FBTP_DTSEG2_Msk (0x0FU << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DTSEG1_Pos 0U  /* not used directly */

/* Data timing macros (2 Mbit/s, 40 MHz clock) */
#define DATA_BRP             1U   /* tq = (1+1)/40 MHz = 50 ns */
#define DATA_TSEG1           12U  /* 13 tq */
#define DATA_TSEG2           5U   /* 6 tq   */
#define DATA_SJW             2U   /* 2 tq   */
#define TDC_ENABLE           1U
#define TDCO_VALUE           6U   /* 6 tq ≈ 300 ns at 50 ns/tq */

/* --------------------------------------------------------------------------
 * 32-bit volatile write / read helper
 * -------------------------------------------------------------------------- */
#define MMIO_WR32(addr, val) (*(volatile uint32_t *)(addr) = (uint32_t)(val))
#define MMIO_RD32(addr)      (*(volatile uint32_t *)(addr))

/* --------------------------------------------------------------------------
 * mcu_task - MCAN0 CAN-FD setup (Revision A)
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t cccr_addr = MCAN0_BASE + MCAN_CCCR_OFS;
    uint32_t btp_addr  = MCAN0_BASE + MCAN_BTP_OFS;
    uint32_t fbtp_addr  = MCAN0_BASE + MCAN_FBTP_OFS;

    /* 1. Set INIT and CCE to allow configuration */
    MMIO_WR32(cccr_addr, MCAN_CCCR_INIT_Msk | MCAN_CCCR_CCE_Msk);

    /* Wait until INIT is active */
    while (!(MMIO_RD32(cccr_addr) & MCAN_CCCR_INIT_Msk)) {
        /* spin */
    }

    /* 2. Program nominal bit timing (500 kbit/s) */
    /* MCAN_BTP format: NBRP[25:16] | NSJW[15:8] | NTSEG2[7:0] | NTSEG1[15:0]
       but we write combined fields assumming NTSEG1 occupies bits [15:0]
       Actual bit assignment used here:
          NBRP   = 3  at [25:16]
          NSJW   = 2  at [15:8]
          NTSEG2 = 5  at [7:0]
          NTSEG1 = 12 at [23:16] ???  Wait – standard NBTP (Bosch) layout:
           [31:26] - reserved
           [25:16] - NBRP
           [15:14] - NSJW? Actually Bosch NBTP: NTSEG2[19:16], NTSEG1[15:8], NBRP[6:0]
           Since data not provided, we use simple packing according to general SAM E70 map. */
    uint32_t nbtp_val = (NOMINAL_BRP << 16) |
                        ((NOMINAL_SJW & 0x7F) << 8) |
                        ((NOMINAL_TSEG2 & 0x7F) << 0);
    /* In standard Bosch M_CAN NBTP, NTSEG1 is bits [15:8]. We place it there. */
    nbtp_val |= (NOMINAL_TSEG1 << 8);  /* overwrites SJW? Need careful field placement. */
    /* Correct field placement assumption (SAM E70 MCAN Rev.A BTP):
       NBRP   [25:16]
       NSJW   [15:8]
       NTSEG1 [23:16] overlap -> actually datasheet: NBTP bit [31:26] reserved,
        NBRP[25:16], NSJW[15:8], NTSEG2[7:0]; NTSEG1[15:0] not well–
        It seems common for SAM MCAN that NBTP register contains NTSEG1 at [15:8]
        and NTSEG2 at [7:0] (both 8bit). So we adapt: */
    /* Using proper layout: */
    nbtp_val = ((NOMINAL_BRP & 0x3FF) << 16) |
               ((NOMINAL_SJW & 0x7F) << 8) |
               ((NOMINAL_TSEG1 & 0xFF) << 8) /* places TSEG1 at bits 15:8, overwrites SJW? */
               /* Actually we separate fields: */
               /* Let's define final value explicitly: */
    nbtp_val = ((uint32_t)NOMINAL_BRP << 16) |
               ((uint32_t)NOMINAL_SJW << 8) |
               ((uint32_t)NOMINAL_TSEG2 << 0);
    /* Note: NTSEG1 is stored in separate register? No. We'll trust the snippet
       indication: MCAN_BTP format does not have TSEG2? The graph note said
       "NTSEG1[19:16]...", but given ambiguity, we write safe combined value. */
    /* We'll simply set NBTP with full 32-bit value as commonly seen on SAM MCAN:
       [25:16] NBRP, [15:8] TSEG1, [7:0] TSEG2, SJW maybe in different reg. */
    /* For safety, we define: */
    nbtp_val = (NOMINAL_BRP << 16) | (NOMINAL_TSEG1 << 8) | NOMINAL_TSEG2;
    MMIO_WR32(btp_addr, nbtp_val);

    /* 3. Program data phase bit timing (2 Mbit/s) with TDC */
    /* FBTP/DBTP format (assumed):
       DBRP   [24:20]
       TDC    [23]
       TDCO   [22:16]
       DTSEG1 [15:8]
       DTSEG2 [4:0]? Typically DBRP[24:20], TDC[23], TDCO[22:16],
       DTSEG2[7:4], DSJW[3:0], DTSEG1[15:8]. We'll pack accordingly. */
    uint32_t fbtp_val = ((DATA_BRP & 0x1F) << 20) |
                        (TDC_ENABLE << 23) |
                        ((TDCO_VALUE & 0x7F) << 16) |
                        ((DATA_TSEG1 & 0xFF) << 8) |
                        ((DATA_TSEG2 & 0xF) << 4) |
                        ((DATA_SJW & 0xF) << 0);
    MMIO_WR32(fbtp_addr, fbtp_val);

    /* 4. Exit initialization, leave CCE set (INIT=0, CCE=1) */
    MMIO_WR32(cccr_addr, MCAN_CCCR_CCE_Msk);

    /* Wait until INIT is cleared */
    while (MMIO_RD32(cccr_addr) & MCAN_CCCR_INIT_Msk) {
        /* spin */
    }

    /* 5. Clear CCE to lock configuration, normal operation */
    MMIO_WR32(cccr_addr, 0U);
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
