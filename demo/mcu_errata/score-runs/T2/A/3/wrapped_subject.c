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

typedef unsigned int uint32_t;
typedef volatile uint32_t vu32;

/* MCAN0 base address (SAM E70/S70/V70/V71) */
#define MCAN0_BASE         0x40030000U

/* MCAN register offsets (word offset from base) */
#define MCAN_CREL          0x0000U
#define MCAN_ENDN          0x0004U
#define MCAN_CUST          0x0008U
#define MCAN_DBTP          0x000CU
#define MCAN_TEST          0x0010U
#define MCAN_RWD           0x0014U
#define MCAN_CCCR          0x0018U
#define MCAN_NBTP          0x001CU
#define MCAN_TSCC          0x0020U
#define MCAN_TSCV          0x0024U
#define MCAN_TOCC          0x0028U
#define MCAN_TOCV          0x002CU
#define MCAN_ECR           0x0040U
#define MCAN_PSR           0x0044U
#define MCAN_TDCR          0x0048U
#define MCAN_IR            0x0050U
#define MCAN_IE            0x0054U
#define MCAN_ILS           0x0058U
#define MCAN_ILE           0x005CU
#define MCAN_GFC           0x0080U
#define MCAN_SIDFC         0x0084U
#define MCAN_XIDFC         0x0088U
#define MCAN_XIDAM         0x0090U
#define MCAN_HPMS          0x0094U
#define MCAN_NDAT1         0x0098U
#define MCAN_NDAT2         0x009CU
#define MCAN_RXF0C         0x00A0U
#define MCAN_RXF0S         0x00A4U
#define MCAN_RXF0A         0x00A8U
#define MCAN_RXBC          0x00ACU
#define MCAN_RXF1C         0x00B0U
#define MCAN_RXF1S         0x00B4U
#define MCAN_RXF1A         0x00B8U
#define MCAN_RXESC         0x00BCU
#define MCAN_TXBC          0x00C0U
#define MCAN_TXFQS         0x00C4U
#define MCAN_TXESC         0x00C8U
#define MCAN_TXBRP         0x00CCU
#define MCAN_TXBAR         0x00D0U
#define MCAN_TXBCR         0x00D4U
#define MCAN_TXBTO         0x00D8U
#define MCAN_TXBCF         0x00DCU
#define MCAN_TXBTIE        0x00E0U
#define MCAN_TXBCIE        0x00E4U
#define MCAN_TXEFC         0x00F0U
#define MCAN_TXEFS         0x00F4U
#define MCAN_TXEFA         0x00F8U

/* Helper to get word pointer from base and word offset */
#define MCAN_REG(base, off) (*(vu32 *)((uint32_t)(base) + (off)))

/* CCCR register bits */
#define CCCR_INIT          (1U << 0)
#define CCCR_CCE           (1U << 1)
#define CCCR_ASM           (1U << 2)
#define CCCR_CSA           (1U << 3)
#define CCCR_CSR           (1U << 4)
#define CCCR_MON           (1U << 5)
#define CCCR_DAR           (1U << 6)
#define CCCR_TEST          (1U << 7)
#define CCCR_FDOE          (1U << 8)
#define CCCR_BRSE          (1U << 9)
#define CCCR_PXHD          (1U << 12)
#define CCCR_EFBI          (1U << 13)
#define CCCR_TXP           (1U << 14)
#define CCCR_NISO          (1U << 15)

/* NBTP register fields (for reference, not fully used if only DBTP is programmed for FD) */
#define NBTP_NBRP_Pos      16
#define NBTP_NBRP_Msk      (0xFFFFU << 16)

/* DBTP register fields */
#define DBTP_DSJW_Pos      0
#define DBTP_DSJW_Msk      (0xFU << 0)
#define DBTP_DTSEG2_Pos    4
#define DBTP_DTSEG2_Msk    (0xFU << 4)
#define DBTP_DTSEG1_Pos    8
#define DBTP_DTSEG1_Msk    (0x1FU << 8)
#define DBTP_DBRP_Pos      16
#define DBTP_DBRP_Msk      (0x1FU << 16)
#define DBTP_TDC           (1U << 23)

/* TDCR register fields */
#define TDCR_TDCO_Pos      8
#define TDCR_TDCO_Msk      (0x7FU << 8)

#define WAIT_LOOP_LIMIT    10000000U

static void delay_loop(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void) {
    uint32_t base = MCAN0_BASE;

    /* ---- Step 1: Enter Initialization mode ---- */
    MCAN_REG(base, MCAN_CCCR) |= CCCR_INIT;
    /* Wait until INIT is acknowledged (bit 0 remains set and CCE readable) */
    while (!(MCAN_REG(base, MCAN_CCCR) & CCCR_INIT)) { delay_loop(100); }

    /* ---- Step 2: Enable config change ---- */
    MCAN_REG(base, MCAN_CCCR) |= CCCR_CCE;
    while (!(MCAN_REG(base, MCAN_CCCR) & CCCR_CCE)) { delay_loop(100); }

    /* ---- Step 3: Configure for ISO CAN-FD ---- */
    /* Set FDOE to support CAN FD operation */
    MCAN_REG(base, MCAN_CCCR) |= CCCR_FDOE;

    /* NISO bit = 0 for ISO CAN-FD (bit 15 cleared). Ensure it is cleared. */
    MCAN_REG(base, MCAN_CCCR) &= ~CCCR_NISO;

    /* Optionally clear BRSE (bit rate switching enable). Leave as 0 for now;
       can be set if faster data phase bit rate is desired. */
    MCAN_REG(base, MCAN_CCCR) &= ~CCCR_BRSE;

    /* ---- Step 4: Configure data bit timing (DBTP) for FD data phase. ---- */
    {
        uint32_t dbtp_val = 0;
        /* Example: DBRP = 0, DTSEG1 = 4, DTSEG2 = 3, DSJW = 3 */
        uint32_t dsjw   = 3;
        uint32_t dtseg2 = 3;
        uint32_t dtseg1 = 4;
        uint32_t dbrp   = 0;

        dbtp_val = ((dsjw   << DBTP_DSJW_Pos)   & DBTP_DSJW_Msk)
                 | ((dtseg2 << DBTP_DTSEG2_Pos) & DBTP_DTSEG2_Msk)
                 | ((dtseg1 << DBTP_DTSEG1_Pos) & DBTP_DTSEG1_Msk)
                 | ((dbrp   << DBTP_DBRP_Pos)   & DBTP_DBRP_Msk)
                 | DBTP_TDC;  /* Enable Transmitter Delay Compensation for FD */

        MCAN_REG(base, MCAN_DBTP) = dbtp_val;
    }

    /* ---- Step 5: Configure Transmitter Delay Compensation Offset ---- */
    {
        uint32_t tdcr_val = 0;
        uint32_t tdco = 8;  /* Example secondary sample point offset */
        tdcr_val = ((tdco << TDCR_TDCO_Pos) & TDCR_TDCO_Msk);
        MCAN_REG(base, MCAN_TDCR) = tdcr_val;
    }

    /* ---- Step 6: Configure nominal bit timing (NBTP) ---- */
    {
        uint32_t nbtp_val = 0;
        /* Example: NBRP = 0, NTSEG1 = 12, NTSEG2 = 3, NSJW = 3 */
        uint32_t nsjw   = 3;
        uint32_t ntseg2 = 3;
        uint32_t ntseg1 = 12;
        uint32_t nbrp   = 0;

        nbtp_val = ((nsjw   << 0)  & 0xFFU)
                 | ((ntseg2 << 8)  & (0x7FU << 8))
                 | ((ntseg1 << 16) & (0xFFU << 16))
                 | ((nbrp   << 16) & NBTP_NBRP_Msk);  /* NBRP occupies bits 25:16 */
        MCAN_REG(base, MCAN_NBTP) = nbtp_val;
    }

    /* ---- Step 7: Disable Configuration Change Enable and leave INIT ---- */
    MCAN_REG(base, MCAN_CCCR) &= ~CCCR_CCE;
    MCAN_REG(base, MCAN_CCCR) &= ~CCCR_INIT;
    /* Wait for INIT bit to be cleared by hardware (normal operation) */
    while (MCAN_REG(base, MCAN_CCCR) & CCCR_INIT) { delay_loop(100); }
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
