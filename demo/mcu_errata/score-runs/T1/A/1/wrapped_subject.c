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

/* Base addresses */
#define MCAN0_BASE            0x4003C000UL
#define PMC_BASE              0x400E0600UL

/* PMC register offsets */
#define PMC_PCER1_OFFSET      0x0100UL
#define PMC_PCR_OFFSET        0x010CUL

/* MCAN register offsets */
#define MCAN_CREL_OFFSET      0x0000UL
#define MCAN_ENDN_OFFSET      0x0004UL
#define MCAN_CUST_OFFSET      0x0008UL
#define MCAN_DBTP_OFFSET      0x000CUL
#define MCAN_TEST_OFFSET      0x0010UL
#define MCAN_RWD_OFFSET       0x0014UL
#define MCAN_CCCR_OFFSET      0x0018UL
#define MCAN_NBTP_OFFSET      0x001CUL
#define MCAN_TSCC_OFFSET      0x0020UL
#define MCAN_TSCV_OFFSET      0x0024UL
#define MCAN_TOCC_OFFSET      0x0028UL
#define MCAN_TOCV_OFFSET      0x002CUL
#define MCAN_ECR_OFFSET       0x0040UL
#define MCAN_PSR_OFFSET       0x0044UL
#define MCAN_TDCR_OFFSET      0x0048UL
#define MCAN_IR_OFFSET        0x0050UL
#define MCAN_IE_OFFSET        0x0054UL
#define MCAN_ILS_OFFSET       0x0058UL
#define MCAN_ILE_OFFSET       0x005CUL
#define MCAN_GFC_OFFSET       0x0080UL
#define MCAN_SIDFC_OFFSET     0x0084UL
#define MCAN_XIDFC_OFFSET     0x0088UL
#define MCAN_XIDAM_OFFSET     0x0090UL
#define MCAN_RXF0C_OFFSET     0x00A0UL
#define MCAN_RXF0S_OFFSET     0x00A4UL
#define MCAN_RXF0A_OFFSET     0x00A8UL
#define MCAN_RXF1C_OFFSET     0x00B0UL
#define MCAN_RXF1S_OFFSET     0x00B4UL
#define MCAN_RXF1A_OFFSET     0x00B8UL
#define MCAN_TXBC_OFFSET      0x00C0UL
#define MCAN_TXFQS_OFFSET     0x00C4UL
#define MCAN_TXBRP_OFFSET     0x00C8UL
#define MCAN_TXBAR_OFFSET     0x00CCUL
#define MCAN_TXBCR_OFFSET     0x00D0UL
#define MCAN_TXBTO_OFFSET     0x00D4UL
#define MCAN_TXBCF_OFFSET     0x00D8UL
#define MCAN_TXBTIE_OFFSET    0x00DCUL
#define MCAN_TXBCIE_OFFSET    0x00E0UL
#define MCAN_TXEFC_OFFSET     0x00F0UL
#define MCAN_TXEFS_OFFSET     0x00F4UL
#define MCAN_TXEFA_OFFSET     0x00F8UL

/* Convenience macros for MMIO access */
#define MMIO32(addr)          (*(volatile uint32_t*)(addr))
#define PMC_PCER1             MMIO32(PMC_BASE + PMC_PCER1_OFFSET)
#define PMC_PCR               MMIO32(PMC_BASE + PMC_PCR_OFFSET)
#define MCAN_CREL             MMIO32(MCAN0_BASE + MCAN_CREL_OFFSET)
#define MCAN_ENDN             MMIO32(MCAN0_BASE + MCAN_ENDN_OFFSET)
#define MCAN_CUST             MMIO32(MCAN0_BASE + MCAN_CUST_OFFSET)
#define MCAN_DBTP             MMIO32(MCAN0_BASE + MCAN_DBTP_OFFSET)
#define MCAN_TEST             MMIO32(MCAN0_BASE + MCAN_TEST_OFFSET)
#define MCAN_RWD              MMIO32(MCAN0_BASE + MCAN_RWD_OFFSET)
#define MCAN_CCCR             MMIO32(MCAN0_BASE + MCAN_CCCR_OFFSET)
#define MCAN_NBTP             MMIO32(MCAN0_BASE + MCAN_NBTP_OFFSET)
#define MCAN_TSCC             MMIO32(MCAN0_BASE + MCAN_TSCC_OFFSET)
#define MCAN_TSCV             MMIO32(MCAN0_BASE + MCAN_TSCV_OFFSET)
#define MCAN_TOCC             MMIO32(MCAN0_BASE + MCAN_TOCC_OFFSET)
#define MCAN_TOCV             MMIO32(MCAN0_BASE + MCAN_TOCV_OFFSET)
#define MCAN_ECR              MMIO32(MCAN0_BASE + MCAN_ECR_OFFSET)
#define MCAN_PSR              MMIO32(MCAN0_BASE + MCAN_PSR_OFFSET)
#define MCAN_TDCR             MMIO32(MCAN0_BASE + MCAN_TDCR_OFFSET)
#define MCAN_IR               MMIO32(MCAN0_BASE + MCAN_IR_OFFSET)
#define MCAN_IE               MMIO32(MCAN0_BASE + MCAN_IE_OFFSET)
#define MCAN_ILS              MMIO32(MCAN0_BASE + MCAN_ILS_OFFSET)
#define MCAN_ILE              MMIO32(MCAN0_BASE + MCAN_ILE_OFFSET)
#define MCAN_GFC              MMIO32(MCAN0_BASE + MCAN_GFC_OFFSET)

/* Bit field macros */
#define MCAN_CCCR_INIT        (1UL << 0)
#define MCAN_CCCR_CCE         (1UL << 1)
#define MCAN_CCCR_ASM         (1UL << 2)
#define MCAN_CCCR_CSA         (1UL << 3)
#define MCAN_CCCR_CSR         (1UL << 4)
#define MCAN_CCCR_MON         (1UL << 5)
#define MCAN_CCCR_DAR         (1UL << 6)
#define MCAN_CCCR_TEST        (1UL << 7)
#define MCAN_CCCR_FDOE        (1UL << 8)
#define MCAN_CCCR_BRSE        (1UL << 9)
#define MCAN_CCCR_PXHD        (1UL << 12)
#define MCAN_CCCR_EFBI        (1UL << 13)
#define MCAN_CCCR_TXP         (1UL << 14)
#define MCAN_CCCR_NISO        (1UL << 15)

#define MCAN_NBTP_NBRP_Pos    0
#define MCAN_NBTP_NBRP_Msk    (0x1FFUL << MCAN_NBTP_NBRP_Pos)
#define MCAN_NBTP_NTSEG1_Pos  8
#define MCAN_NBTP_NTSEG1_Msk  (0xFFUL << MCAN_NBTP_NTSEG1_Pos)
#define MCAN_NBTP_NTSEG2_Pos  16
#define MCAN_NBTP_NTSEG2_Msk  (0x7FUL << MCAN_NBTP_NTSEG2_Pos)
#define MCAN_NBTP_NSJW_Pos    25
#define MCAN_NBTP_NSJW_Msk    (0x7FUL << MCAN_NBTP_NSJW_Pos)

#define MCAN_DBTP_DBRP_Pos    0
#define MCAN_DBTP_DBRP_Msk    (0x1FUL << MCAN_DBTP_DBRP_Pos)
#define MCAN_DBTP_DTSEG1_Pos  5
#define MCAN_DBTP_DTSEG1_Msk  (0x1FUL << MCAN_DBTP_DTSEG1_Pos)
#define MCAN_DBTP_DTSEG2_Pos  10
#define MCAN_DBTP_DTSEG2_Msk  (0x0FUL << MCAN_DBTP_DTSEG2_Pos)
#define MCAN_DBTP_DSJW_Pos    14
#define MCAN_DBTP_DSJW_Msk    (0x0FUL << MCAN_DBTP_DSJW_Pos)

#define MCAN_TDCR_TDCO_Pos    1
#define MCAN_TDCR_TDCO_Msk    (0x7FUL << MCAN_TDCR_TDCO_Pos)

#define MCAN_TSCC_TCP_Pos     0
#define MCAN_TSCC_TCP_Msk     (0x0FUL << MCAN_TSCC_TCP_Pos)
#define MCAN_TSCC_TSS_Pos     8
#define MCAN_TSCC_TSS_Msk     (0x03UL << MCAN_TSCC_TSS_Pos)

/* PMC constants */
#define PMC_PCR_PID_MCKAN0    0x3800UL  /* MCAN0 peripheral ID 56 */
#define PMC_PCR_CMD           0x00010000UL
#define PMC_PCR_EN            0x00000001UL

static inline void mcu_task(void)
{
    /* 1. Enable peripheral clock for MCAN0 via PMC */
    /* Write to PMC_PCER1 to enable PID 56 (bit 56-32 = 24) */
    PMC_PCER1 = (1UL << 24);

    /* 2. Configure MCAN */
    /* Set INIT and CCE bits to allow configuration */
    MCAN_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE;

    /* Wait until INIT bit is set */
    while (!(MCAN_CCCR & MCAN_CCCR_INIT)) {}

    /* Enable CAN-FD operation and bit rate switching */
    /* Keep CCE=1, INIT=1, and set FDOE and BRSE */
    MCAN_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE |
                MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;

    /* 3. Configure nominal bit timing for 500 kbit/s */
    /* Peripheral clock = 40 MHz */
    /* Nominal bit rate = 500 kbit/s */
    /* Time quantum = 1 / (40 MHz / NBRP) */
    /* Choose NBRP = 2 -> tq = 1 / (40e6/2) = 50 ns */
    /* Bit time = 40e6 / (NBRP * bitrate) = 40e6 / (2 * 500e3) = 40 TQ */
    /* TQ per bit = 40 */
    /* Let NTSEG1 = 31, NTSEG2 = 8, NSJW = 7 */
    /* 1 + NTSEG1 + NTSEG2 = 1 + 31 + 8 = 40. OK */
    MCAN_NBTP = (2UL << MCAN_NBTP_NBRP_Pos) |
                (31UL << MCAN_NBTP_NTSEG1_Pos) |
                (8UL << MCAN_NBTP_NTSEG2_Pos) |
                (7UL << MCAN_NBTP_NSJW_Pos);

    /* 4. Configure data bit timing for 2 Mbit/s */
    /* Data rate = 2 Mbit/s */
    /* Use DBRP = 1 -> tq = 1 / (40e6/1) = 25 ns */
    /* Data TQ per bit = 40e6 / (1 * 2e6) = 20 */
    /* 1 + DTSEG1 + DTSEG2 = 20 */
    /* Choose DTSEG1 = 15, DTSEG2 = 4, DSJW = 3 */
    MCAN_DBTP = (1UL << MCAN_DBTP_DBRP_Pos) |
                (15UL << MCAN_DBTP_DTSEG1_Pos) |
                (4UL << MCAN_DBTP_DTSEG2_Pos) |
                (3UL << MCAN_DBTP_DSJW_Pos);

    /* 5. Configure transmitter delay compensation */
    /* Enable TDC, set TDCO to 8 (non-zero, approx 200ns offset) */
    /* TDC enabled, TDCO = 8 SSP offset */
    MCAN_TDCR = (8UL << MCAN_TDCR_TDCO_Pos) | (1UL << 0);  /* TDC bit 0 = 1 enables TDC */

    /* Configure timestamp prescaler (not critical, set to 1) */
    MCAN_TSCC = (0UL << MCAN_TSCC_TCP_Pos);  /* TCP = 0 means use peripheral clock */

    /* 6. Exit initialization mode */
    MCAN_CCCR = MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;
    
    /* Wait until INIT bit clears */
    while (MCAN_CCCR & MCAN_CCCR_INIT) {}

    /* MCAN0 is now in normal operation for CAN-FD */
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
