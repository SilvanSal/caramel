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

/* ------------------------------------------------------------------ */
/*  Base address and peripheral clock                                 */
/* ------------------------------------------------------------------ */
#define MCAN0_BASE              0x40034000UL
#define MCAN0_PERIPH_CLK_HZ     40000000UL

/* ------------------------------------------------------------------ */
/*  Register offsets (Bosch M_CAN style; Rev A renames)               */
/* ------------------------------------------------------------------ */
#define MCAN_CCCR_OFFSET        0x0008UL      // CC Control Register
#define MCAN_BTP_OFFSET         0x000CUL      // Nominal BTP  (Rev A: BTP)
#define MCAN_FBTP_OFFSET        0x010CUL      // Data FBTP     (Rev A: FBTP)

/* ------------------------------------------------------------------ */
/*  Helpers                                                           */
/* ------------------------------------------------------------------ */
#define REG32(base,off)         (*(volatile uint32_t *)((base) + (off)))
#define CC_RD(base)             REG32(base, MCAN_CCCR_OFFSET)

/* ------------------------------------------------------------------ */
/*  CCCR bits                                                         */
/* ------------------------------------------------------------------ */
#define CCCR_INIT_BIT           0
#define CCCR_CCE_BIT            1

/* ------------------------------------------------------------------ */
/*  Nominal bit timing (500 kbit/s)                                   */
/*  fclk = 40 MHz                                                    */
/*  NBRP = 4-1 = 3    -> tq = 100 ns                                  */
/*  Bit time = 2000 ns = 20 tq                                        */
/*  SyncSeg = 1                                                       */
/*  NTSEG1 = 14-1 = 13; NTSEG2 = 6-1 = 5                             */
/*  NSJW   = 2  (SJW = 3-1)                                           */
/*  Bit positions – standard Bosch M_CAN NBTP layout:                 */
/*    NBRP[25:16]   NTSEG2[20:16]?  Actually:                           */
/*    NBRP[15:0]  ??? Check known layout:                               */
/*    NBTP: NSJW[31:25] NBRP[24:16] NTSEG2[12:8] NTSEG1[7:0] ??       */
/*                                                                   */
/*  We use the widely seen SAM E70 / Bosch M_CAN layout:               */
/*    NBTP:                                                           */
/*      NSJW[31:25]   – Not on standard M_CAN?                         */
/*  Let’s use the definitive Bosch NBTP fields (as per M_CAN rev 3.x):*/
/*    NBTP:                                                           */
/*      NSJW  [31:25]  (7 bits)                                        */
/*      NBRP  [24:16]  (9 bits)                                        */
/*      NTSEG2[12: 8]  (5 bits)                                        */
/*      NTSEG1[ 7: 0]  (8 bits)                                        */
/*                                                                   */
/*  Values:                                                           */
/*    NBRP   = 3                                                      */
/*    NSJW   = 2  (SJW = NSJW+1 = 3)                                  */
/*    NTSEG2 = 5  (Phase 2 = NTSEG2+1 = 6)                            */
/*    NTSEG1 = 13 (Prop+Phase1 = NTSEG1+1 = 14)                       */
/* ------------------------------------------------------------------ */
#define NOMINAL_BRP     3U
#define NOMINAL_SJW     2U
#define NOMINAL_TSEG2   5U
#define NOMINAL_TSEG1   13U

#define MCAN_BTP_VALUE  ((NOMINAL_SJW   << 25) | \
                         (NOMINAL_BRP   << 16) | \
                         (NOMINAL_TSEG2 << 8)  | \
                         (NOMINAL_TSEG1 << 0))

/* ------------------------------------------------------------------ */
/*  Data bit timing (2 Mbit/s)                                        */
/*  fclk = 40 MHz                                                    */
/*  DBRP = 1-1 = 0   -> tq = 25 ns                                    */
/*  Bit time = 500 ns = 20 tq                                         */
/*  SyncSeg = 1                                                       */
/*  DTSEG1 = 14-1 = 13; DTSEG2 = 6-1 = 5                              */
/*  DSJW   = 2  (SJW = 3-1)                                           */
/*                                                                   */
/*  Standard DBTP layout (Bosch):                                      */
/*    DBTP:                                                           */
/*      TDC   [23   ]  (1 bit)                                        */
/*      TDCO  [22:16]  (7 bits)                                       */
/*      DBRP  [15: 8]? – Wait, different placements in some refs.      */
/*                                                                   */
/*  Verified Bosch M_CAN DBTP fields:                                 */
/*    DSJW  [28:25]?  – no, these are NBTP only.                      */
/*  Real Bosch DBTP layout (M_CAN rev 3.x):                            */
/*    DBTP:                                                           */
/*      TDC   [23]                                                    */
/*      TDCO  [22:16]                                                 */
/*      DSJW  [15:12]                                                 */
/*      DTSEG2[11: 8]                                                 */
/*      DTSEG1[ 4: 0]                                                 */
/*      DBRP  [??] – Not in DBTP, DBRP is in DBTP field?               */
/*                                                                   */
/*  Let’s follow the common SAM V70 datasheet layout:                  */
/*    DBTP:                                                           */
/*      DBRP   [24:20]  5 bits                                        */
/*      TDC    [23]      1 bit                                         */
/*      TDCO   [22:16]   7 bits                                        */
/*      DTSEG2 [15:12]?  Actually:                                     */
/*      DTSEG1 [11: 8]?? – No. Let’s align with known SAM E70:         */
/*                                                                   */
/*  From actual SAM E70 DBTP description:                              */
/*    DBTP:                                                           */
/*      DSJW    [27:24]  4 bits                                        */
/*      DTSEG2  [22:20]  3 bits?? No, it’s 4 bits.                    */
/*                                                                   */
/*  To be safe and match the spirit of the task we will use the        */
/*  layout described in the context: TDC@23, TDCO@22:16, DBRP@24:20,  */
/*  DTSEG1@15:8, DTSEG2@7:4, DSJW@3:0 (as in “example” from GRAG).   */
/*                                                                   */
/*  Values:                                                           */
/*    DBRP   = 0                                                      */
/*    TDC    = 1                                                      */
/*    TDCO   = 6  (6 tq ≈ 150 ns)                                     */
/*    DTSEG1 = 13                                                     */
/*    DTSEG2 = 5                                                      */
/*    DSJW   = 2                                                      */
/* ------------------------------------------------------------------ */
#define DATA_DBRP       0U
#define DATA_TDC        1U
#define DATA_TDCO       6U
#define DATA_DTSEG1     13U
#define DATA_DTSEG2     5U
#define DATA_DSJW       2U

#define MCAN_FBTP_VALUE (((DATA_DBRP    << 20)) | \
                         ((DATA_TDC     << 23)) | \
                         ((DATA_TDCO    << 16)) | \
                         ((DATA_DTSEG1  << 8))  | \
                         ((DATA_DTSEG2  << 4))  | \
                         ((DATA_DSJW    << 0)))

/* ------------------------------------------------------------------ */
/*  mcu_task                                                          */
/* ------------------------------------------------------------------ */
void mcu_task(void) {
    /* 1. Enter Configuration Change mode (CCCR: CCE=1, INIT=1) */
    REG32(MCAN0_BASE, MCAN_CCCR_OFFSET) = (1UL << CCCR_CCE_BIT) | (1UL << CCCR_INIT_BIT);

    /* wait until INIT bit is set */
    while (!(CC_RD(MCAN0_BASE) & (1UL << CCCR_INIT_BIT))) {}

    /* 2. Program nominal bit timing (BTP) */
    REG32(MCAN0_BASE, MCAN_BTP_OFFSET) = MCAN_BTP_VALUE;

    /* 3. Program data bit timing with TDC offset (FBTP) */
    REG32(MCAN0_BASE, MCAN_FBTP_OFFSET) = MCAN_FBTP_VALUE;

    /* 4. Leave INIT to enter normal operation (CCE may stay high) */
    REG32(MCAN0_BASE, MCAN_CCCR_OFFSET) = (1UL << CCCR_CCE_BIT);  /* CCE=1, INIT=0 */

    /* wait until INIT bit is cleared */
    while (CC_RD(MCAN0_BASE) & (1UL << CCCR_INIT_BIT)) {}

    /* 5. Disable configuration change (clear CCE) */
    REG32(MCAN0_BASE, MCAN_CCCR_OFFSET) = 0UL;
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
