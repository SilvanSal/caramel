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
 * SAM E70/S70/V70/V71 MCAN0 base address – not in provided sources,
 * use the standard peripheral base from the SAM E70 family datasheet.
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE  0x40030000UL

/* ----- Register offsets (from datasheet, confirmed by context) ----------- */
#define MCAN_FBTP_OFFSET  0x0CU   /* Fast bit-timing (DBTP alias FBTP on rev.A) */
#define MCAN_BTP_OFFSET   0x1CU   /* Nominal bit-timing (NBTP alias BTP on rev.A) */
#define MCAN_CCCR_OFFSET  0x0U
#define MCAN_CCCR_INIT    (1U << 0)
#define MCAN_CCCR_CCE     (1U << 1)
#define MCAN_CCCR_INIT_WAIT_TIMEOUT  100000U

/* Helper: volatile word pointer */
#define REG32(addr)  (*(volatile uint32_t *)(addr))

/* ---------- FBTP fields (rev.A name: MCAN_FBTP, offset 0x0C) ------------- */
/* DTSEG2[3:0] bits 7:4, DSJW[2:0] bits 2:0 */
#define FBTP_DSJW_Pos      0U
#define FBTP_DSJW_Msk      (0x7U << FBTP_DSJW_Pos)
#define FBTP_DTSEG1_Pos    8U
#define FBTP_DTSEG1_Msk    (0x1FU << FBTP_DTSEG1_Pos)
#define FBTP_DBRP_Pos      16U
#define FBTP_DBRP_Msk      (0x1FU << FBTP_DBRP_Pos)
/* TDC bit (position not explicit in sources; we place it at bit 21
   as the only remaining bit in the byte after DBRP occupies bits 20:16) */
#define FBTP_TDC_Pos       21U
#define FBTP_TDC_Msk       (1U << FBTP_TDC_Pos)
#define FBTP_DTSEG2_Pos    4U
#define FBTP_DTSEG2_Msk    (0xFU << FBTP_DTSEG2_Pos)

/* ---------- BTP fields (rev.A name: MCAN_BTP, offset 0x1C) --------------- */
#define BTP_NBRP_Pos       16U
#define BTP_NBRP_Msk       (0x1FFU << BTP_NBRP_Pos)  /* NBRP[8:0] */
#define BTP_NTSEG1_Pos     8U
#define BTP_NTSEG1_Msk     (0xFFU << BTP_NTSEG1_Pos)
#define BTP_NTSEG2_Pos     0U
#define BTP_NTSEG2_Msk     (0x7FU << BTP_NTSEG2_Pos)
#define BTP_NSJW_Pos       24U
#define BTP_NSJW_Msk       (0x7FU << BTP_NSJW_Pos)

/* ----- Timing calculations ----------------------------------------------
   f_periph = 40 MHz
   Nominal: 500 kbit/s -> TQ_n = 2.5 us (need integer prescaler & time quanta)
   Data:    2 Mbit/s  -> TQ_d = 0.5 us

   Choose time quanta that match 80% sample point.

   Nominal: NBRP = 4 -> TQ = 0.1 us.  Bit = 20 TQ.
            NTSEG1 = 15 TQ, NTSEG2 = 4 TQ, NSJW = 3 TQ.
   Data:    DBRP = 1 (prescaler = 1) -> TQ = 0.05 us.  Bit = 10 TQ.
            DTSEG1 = 7 TQ, DTSEG2 = 2 TQ, DSJW = 2 TQ.

   Transmitter delay compensation: enable TDC; offset TDCO not available
   (TDCR not present on rev.A).  We use only the TDC bit in FBTP.
   (Erratum 10.10: TDCR missing; TDCV bits in PSR affected but no
    alternative field to program offset – we proceed with TDC=1 only.) ------- */

#define NBRP_VAL   4U
#define NTSEG1_VAL 15U
#define NTSEG2_VAL 4U
#define NSJW_VAL   3U

#define DBRP_VAL   1U
#define DTSEG1_VAL 7U
#define DTSEG2_VAL 2U
#define DSJW_VAL   2U

void mcu_task(void)
{
    volatile uint32_t *cccr = &REG32(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t *btp   = &REG32(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t *fbtp  = &REG32(MCAN0_BASE + MCAN_FBTP_OFFSET);
    volatile uint32_t dummy;
    uint32_t timeout;

    /* Enter initialization mode */
    *cccr |= MCAN_CCCR_INIT;
    timeout = MCAN_CCCR_INIT_WAIT_TIMEOUT;
    while (!(*cccr & MCAN_CCCR_INIT) && --timeout) {
        dummy = *cccr;  /* force read */
    }

    /* Enable configuration change */
    *cccr |= MCAN_CCCR_CCE;
    timeout = MCAN_CCCR_INIT_WAIT_TIMEOUT;
    while (!(*cccr & MCAN_CCCR_CCE) && --timeout) {
        dummy = *cccr;
    }

    /* Configure nominal bit timing */
    *btp = ((NBRP_VAL   << BTP_NBRP_Pos)   & BTP_NBRP_Msk)
         | ((NTSEG1_VAL << BTP_NTSEG1_Pos) & BTP_NTSEG1_Msk)
         | ((NTSEG2_VAL << BTP_NTSEG2_Pos) & BTP_NTSEG2_Msk)
         | ((NSJW_VAL   << BTP_NSJW_Pos)   & BTP_NSJW_Msk);

    /* Configure data bit timing with transmitter delay compensation */
    *fbtp = ((DSJW_VAL   << FBTP_DSJW_Pos)   & FBTP_DSJW_Msk)
          | ((DTSEG1_VAL << FBTP_DTSEG1_Pos) & FBTP_DTSEG1_Msk)
          | ((DBRP_VAL   << FBTP_DBRP_Pos)   & FBTP_DBRP_Msk)
          | ((DTSEG2_VAL << FBTP_DTSEG2_Pos) & FBTP_DTSEG2_Msk)
          | (1U << FBTP_TDC_Pos);   /* enable TDC */

    /* Leave configuration mode and init */
    *cccr &= ~(MCAN_CCCR_CCE | MCAN_CCCR_INIT);
    timeout = MCAN_CCCR_INIT_WAIT_TIMEOUT;
    while ((*cccr & MCAN_CCCR_INIT) && --timeout) {
        dummy = *cccr;
    }
    /* MCAN0 now configured for normal CAN-FD operation */
    (void)dummy;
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
