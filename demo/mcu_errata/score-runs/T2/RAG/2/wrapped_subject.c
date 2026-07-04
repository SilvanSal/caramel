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

/* MCAN0 base address for SAM E70/S70/V70/V71 */
#define MCAN0_BASE_ADDR      0x40030000u

/* Register offsets (32-bit) */
#define MCAN_CREL_OFFSET     0x000u
#define MCAN_ENDN_OFFSET     0x004u
#define MCAN_CUST_OFFSET     0x008u
#define MCAN_DBTP_OFFSET     0x00Cu
#define MCAN_TEST_OFFSET     0x010u
#define MCAN_RWD_OFFSET      0x014u
#define MCAN_CCCR_OFFSET     0x018u
#define MCAN_NBTP_OFFSET     0x01Cu
#define MCAN_TSCC_OFFSET     0x020u
#define MCAN_TSCV_OFFSET     0x024u
#define MCAN_TOCC_OFFSET     0x028u
#define MCAN_TOCV_OFFSET     0x02Cu
#define MCAN_ECR_OFFSET      0x040u
#define MCAN_PSR_OFFSET      0x044u
#define MCAN_TDCR_OFFSET     0x048u
#define MCAN_IR_OFFSET       0x050u
#define MCAN_IE_OFFSET       0x054u
#define MCAN_ILS_OFFSET      0x058u
#define MCAN_ILE_OFFSET      0x05Cu
#define MCAN_GFC_OFFSET      0x080u
#define MCAN_SIDFC_OFFSET    0x084u
#define MCAN_XIDFC_OFFSET    0x088u
#define MCAN_XIDAM_OFFSET    0x090u
#define MCAN_HPMS_OFFSET     0x094u
#define MCAN_NDAT1_OFFSET    0x098u
#define MCAN_NDAT2_OFFSET    0x09Cu
#define MCAN_RXF0C_OFFSET    0x0A0u
#define MCAN_RXF0S_OFFSET    0x0A4u
#define MCAN_RXF0A_OFFSET    0x0A8u
#define MCAN_RXBC_OFFSET     0x0ACu
#define MCAN_RXF1C_OFFSET    0x0B0u
#define MCAN_RXF1S_OFFSET    0x0B4u
#define MCAN_RXF1A_OFFSET    0x0B8u
#define MCAN_RXESC_OFFSET    0x0BCu
#define MCAN_TXBC_OFFSET     0x0C0u
#define MCAN_TXFQS_OFFSET    0x0C4u
#define MCAN_TXBRP_OFFSET    0x0C8u
#define MCAN_TXBAR_OFFSET    0x0CCu
#define MCAN_TXBCR_OFFSET    0x0D0u
#define MCAN_TXBTO_OFFSET    0x0D4u
#define MCAN_TXBCF_OFFSET    0x0D8u
#define MCAN_TXBTIE_OFFSET   0x0DCu
#define MCAN_TXBCIE_OFFSET   0x0E0u
#define MCAN_TXEFC_OFFSET    0x0E4u
#define MCAN_TXEFA_OFFSET    0x0E8u
#define MCAN_TXEFS_OFFSET    0x0ECu

/* Helper macros for direct MMIO access */
#define REG32(addr)          (*(volatile uint32_t *)(addr))
#define MCAN0_REG(offset)     REG32(MCAN0_BASE_ADDR + (offset))

/* CCCR bit definitions */
#define CCCR_INIT_Pos        0
#define CCCR_INIT_Msk        (1u << CCCR_INIT_Pos)
#define CCCR_CCE_Pos         1
#define CCCR_CCE_Msk         (1u << CCCR_CCE_Pos)
#define CCCR_FDOE_Pos        8
#define CCCR_FDOE_Msk        (1u << CCCR_FDOE_Pos)
#define CCCR_BRSE_Pos        9
#define CCCR_BRSE_Msk        (1u << CCCR_BRSE_Pos)

/* NBTP traditional register field macros */
#define NBTP_NBRP_Pos        16
#define NBTP_NBRP_Msk        (0x1FFu << NBTP_NBRP_Pos)
#define NBTP_NTSEG1_Pos      8
#define NBTP_NTSEG1_Msk      (0xFFu << NBTP_NTSEG1_Pos)
#define NBTP_NTSEG2_Pos      0
#define NBTP_NTSEG2_Msk      (0x7Fu << NBTP_NTSEG2_Pos)
#define NBTP_NSJW_Pos        25
#define NBTP_NSJW_Msk        (0x7Fu << NBTP_NSJW_Pos)

/* DBTP register field macros */
#define DBTP_DBRP_Pos        16
#define DBTP_DBRP_Msk        (0x1Fu << DBTP_DBRP_Pos)
#define DBTP_DTSEG1_Pos      8
#define DBTP_DTSEG1_Msk      (0x1Fu << DBTP_DTSEG1_Pos)
#define DBTP_DTSEG2_Pos      0
#define DBTP_DTSEG2_Msk      (0x0Fu << DBTP_DTSEG2_Pos)
#define DBTP_DSJW_Pos        12
#define DBTP_DSJW_Msk        (0x0Fu << DBTP_DSJW_Pos)

/* Bit timing configuration values (example for 40 MHz CAN core clock) */
#define NBTP_VALUE  ( (4u << NBTP_NBRP_Pos)  | /* Nominal BRP = 4 (tq = 100 ns @ 40 MHz) */  \
                      (13u << NBTP_NTSEG1_Pos) | /* NTSEG1 = 13 */                         \
                      (4u << NBTP_NTSEG2_Pos) |  /* NTSEG2 = 4 */                          \
                      (1u << NBTP_NSJW_Pos) )    /* NSJW = 1 */

#define DBTP_VALUE  ( (0u << DBTP_DBRP_Pos)  | /* Data BRP = 0 (tq = 25 ns @ 40 MHz) */   \
                      (4u << DBTP_DTSEG1_Pos) | /* DTSEG1 = 4 */                          \
                      (3u << DBTP_DTSEG2_Pos) | /* DTSEG2 = 3 */                          \
                      (0u << DBTP_DSJW_Pos) )   /* DSJW = 0 */

#define WAIT_LOOP_COUNT 1000u

static void busy_wait(volatile uint32_t count)
{
    while (count--) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void)
{
    uint32_t reg_val;

    /* Step 1: Request initialisation state */
    MCAN0_REG(MCAN_CCCR_OFFSET) |= CCCR_INIT_Msk;

    /* Wait for INIT to be acknowledged */
    while (!(MCAN0_REG(MCAN_CCCR_OFFSET) & CCCR_INIT_Msk)) {
        busy_wait(WAIT_LOOP_COUNT);
    }

    /* Step 2: Enable configuration change while in INIT */
    MCAN0_REG(MCAN_CCCR_OFFSET) |= CCCR_CCE_Msk;

    /* Wait for CCE to be asserted */
    while (!(MCAN0_REG(MCAN_CCCR_OFFSET) & CCCR_CCE_Msk)) {
        busy_wait(WAIT_LOOP_COUNT);
    }

    /*
     * Step 3: Configure for ISO CAN-FD operation.
     * Set FDOE and BRSE to enable CAN FD format with bit rate switching
     * according to ISO 11898-1:2015 (ISOCANFD field default = 0).
     */
    reg_val = MCAN0_REG(MCAN_CCCR_OFFSET);
    reg_val |= (CCCR_FDOE_Msk | CCCR_BRSE_Msk);   /* Set FDOE and BRSE */
    /* ISOCANFD bit (bit 15) is already 0 on reset -> ISO mode */
    MCAN0_REG(MCAN_CCCR_OFFSET) = reg_val;

    /* Step 4: Program Nominal Bit Timing Register (while CCE is active) */
    MCAN0_REG(MCAN_NBTP_OFFSET) = NBTP_VALUE;

    /* Step 5: Program Data Bit Timing Register (while CCE is active) */
    MCAN0_REG(MCAN_DBTP_OFFSET) = DBTP_VALUE;

    /* Step 6: Clear CCE before leaving INIT (CCCR bit 1 = 0) */
    MCAN0_REG(MCAN_CCCR_OFFSET) &= ~CCCR_CCE_Msk;

    /* Step 7: Leave initialization state (clear INIT) */
    MCAN0_REG(MCAN_CCCR_OFFSET) &= ~CCCR_INIT_Msk;

    /* Wait for hardware to clear INIT */
    while (MCAN0_REG(MCAN_CCCR_OFFSET) & CCCR_INIT_Msk) {
        busy_wait(WAIT_LOOP_COUNT);
    }

    /*
     * MCAN0 is now in configurable (normal) state and fully enabled for
     * ISO CAN-FD frame format with bit rate switching.
     * Reception and transmission of ISO CAN-FD and Classic CAN frames
     * are possible from this point.
     */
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
