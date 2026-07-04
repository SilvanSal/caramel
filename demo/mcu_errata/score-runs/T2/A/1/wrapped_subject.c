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

/* MCAN0 base address */
#define MCAN0_BASE            0x40030000UL

/* System controller base */
#define PMC_BASE              0x400E0600UL
#define PMC_PCR               (PMC_BASE + 0x10CUL)

/* MCAN register offsets */
#define MCAN_CREL             0x0000
#define MCAN_ENDN             0x0004
#define MCAN_DBTP             0x000C
#define MCAN_TEST             0x0010
#define MCAN_CCCR             0x0018
#define MCAN_NBTP             0x001C
#define MCAN_TSCC             0x0020
#define MCAN_TOCC             0x0024
#define MCAN_TSCC             0x0020
#define MCAN_IR               0x0050
#define MCAN_IE               0x0054
#define MCAN_ILS              0x0058
#define MCAN_ILE              0x005C
#define MCAN_GFC              0x0080
#define MCAN_SIDFC            0x0084
#define MCAN_XIDFC            0x0088
#define MCAN_XIDAM            0x0090
#define MCAN_HPMS             0x0094
#define MCAN_NDAT1            0x0098
#define MCAN_NDAT2            0x009C
#define MCAN_RXF0C            0x00A0
#define MCAN_RXF0S            0x00A4
#define MCAN_RXF0A            0x00A8
#define MCAN_RXF1C            0x00B0
#define MCAN_RXF1S            0x00B4
#define MCAN_RXF1A            0x00B8
#define MCAN_RXBC             0x00C0
#define MCAN_RXF2C            0x00C4
#define MCAN_RXF2S            0x00C8
#define MCAN_RXF2A            0x00CC
#define MCAN_TXBC             0x00D0
#define MCAN_TXFQS            0x00D4
#define MCAN_TXBRP            0x00D8
#define MCAN_TXBAR            0x00DC
#define MCAN_TXBCR            0x00E0
#define MCAN_TXBTO            0x00E4
#define MCAN_TXBCF            0x00E8
#define MCAN_TXBTIE           0x00EC
#define MCAN_TXBCIE           0x00F0
#define MCAN_TXEFC            0x00F4
#define MCAN_TXEFS            0x00F8
#define MCAN_TXEFA            0x00FC

/* MCAN CCCR bit definitions */
#define CCCR_INIT             (1U << 0)
#define CCCR_CCE              (1U << 1)
#define CCCR_CMR_Msk          (3U << 2)
#define CCCR_CME_Msk          (3U << 4)
#define CCCR_TEST             (1U << 7)
#define CCCR_MON              (1U << 5)
#define CCCR_CSR              (1U << 6)
#define CCCR_DAR              (1U << 8)
#define CCCR_FDOE             (1U << 14)
#define CCCR_BRSE             (1U << 13)
#define CCCR_PXHD             (1U << 12)
#define CCCR_NISO             (1U << 15)  /* 0 = ISO CAN-FD */

/* MCAN DBTP bit definitions */
#define DBTP_DBRP_Msk         (0x1FU << 0)
#define DBTP_DBRP(x)          ((x) << 0)
#define DBTP_DTSEG1_Msk       (0x1FU << 8)
#define DBTP_DTSEG1(x)        ((x) << 8)
#define DBTP_DTSEG2_Msk       (0x0FU << 4)
#define DBTP_DTSEG2(x)        ((x) << 4)
#define DBTP_DSJW_Msk         (0x0FU << 12)
#define DBTP_DSJW(x)          ((x) << 12)
#define DBTP_TDC              (1U << 23)

/* MCAN NBTP bit definitions */
#define NBTP_NBRP_Msk         (0x1FFU << 0)
#define NBTP_NBRP(x)          ((x) << 0)
#define NBTP_NTSEG1_Msk       (0xFFU << 8)
#define NBTP_NTSEG1(x)        ((x) << 8)
#define NBTP_NTSEG2_Msk       (0x7FU << 16)
#define NBTP_NTSEG2(x)        ((x) << 16)
#define NBTP_NSJW_Msk         (0x7FU << 25)
#define NBTP_NSJW(x)          ((x) << 25)

/* MCAN TSCC bit definitions */
#define TSCC_TCP_Msk          (0xFU << 0)
#define TSCC_TCP(x)           ((x) << 0)
#define TSCC_TSS_Msk          (3U << 12)
#define TSCC_TSS_INTERNAL     (0U << 12)
#define TSCC_TSS_EXTERNAL     (1U << 12)

/* MCAN TOCC bit definitions */
#define TOCC_TOP_Msk          (0xFFFFU << 0)
#define TOCC_TOP(x)           ((x) << 0)
#define TOCC_TOS_Msk          (3U << 16)

/* MCAN IR bit definitions */
#define IR_RF0N               (1U << 0)
#define IR_RF0W               (1U << 1)
#define IR_RF0F               (1U << 2)
#define IR_RF0L               (1U << 3)
#define IR_RF1N               (1U << 4)
#define IR_RF1W               (1U << 5)
#define IR_RF1F               (1U << 6)
#define IR_RF1L               (1U << 7)
#define IR_HPM                (1U << 8)
#define IR_TC                 (1U << 9)
#define IR_TCF                (1U << 10)
#define IR_TFE                (1U << 11)
#define IR_TEFN               (1U << 12)
#define IR_TEFW               (1U << 13)
#define IR_TEFF               (1U << 14)
#define IR_TEFL               (1U << 15)
#define IR_TSW                (1U << 16)
#define IR_MRAF               (1U << 17)
#define IR_TOO                (1U << 18)
#define IR_DRX                (1U << 19)
#define IR_ELO                (1U << 22)
#define IR_EP                 (1U << 23)
#define IR_EW                 (1U << 24)
#define IR_BO                 (1U << 25)
#define IR_WDI                (1U << 26)
#define IR_PEA                (1U << 27)
#define IR_PED                (1U << 28)
#define IR_ARA                (1U << 29)

/* MCAN ILE bit definitions */
#define ILE_EINT0             (1U << 0)
#define ILE_EINT1             (1U << 1)

/* Generic macros */
#define MMIO32(addr)          (*(volatile uint32_t *)(addr))

static inline void mcan0_writel(uint32_t off, uint32_t val)
{
    MMIO32(MCAN0_BASE + off) = val;
}

static inline uint32_t mcan0_readl(uint32_t off)
{
    return MMIO32(MCAN0_BASE + off);
}

/* Helper to set bits */
static inline void mcan0_set_bits(uint32_t off, uint32_t mask)
{
    mcan0_writel(off, mcan0_readl(off) | mask);
}

/* Helper to clear bits */
static inline void mcan0_clear_bits(uint32_t off, uint32_t mask)
{
    mcan0_writel(off, mcan0_readl(off) & ~mask);
}

/* Wait while condition is true within a timeout */
static uint8_t wait_while(uint32_t off, uint32_t mask, uint32_t timeout)
{
    while ((mcan0_readl(off) & mask) && timeout) {
        timeout--;
    }
    return (uint8_t)timeout;
}

/* Wait while condition is false within a timeout */
static uint8_t wait_while_not(uint32_t off, uint32_t mask, uint32_t timeout)
{
    while (!(mcan0_readl(off) & mask) && timeout) {
        timeout--;
    }
    return (uint8_t)timeout;
}

/* Enable MCAN0 peripheral clock via PMC */
static void mcan0_clock_enable(void)
{
    /* MD = 0: Peripheral controller (disable = 0) */
    /* PID for MCAN0 = 11 (decimal) => 0xB */
    uint32_t pcr_val = (0xB << 0) | (1U << 28); /* PID=MCAN0_PID, CMD=enable */
    MMIO32(PMC_PCR) = pcr_val;
    /* Wait for write to complete */
    (void)MMIO32(PMC_PCR);
}

void mcu_task(void)
{
    uint32_t reg_val;

    /* Enable MCAN0 peripheral clock */
    mcan0_clock_enable();

    /* --- Step 1: Enter INIT mode --- */
    /* Set INIT bit to enter initialization mode */
    mcan0_set_bits(MCAN_CCCR, CCCR_INIT);

    /* Wait while INIT is not set */
    if (!wait_while_not(MCAN_CCCR, CCCR_INIT, 0xFFFFU)) {
        /* Timeout: INIT not entered */
        while (1) {}
    }

    /* --- Step 2: Enable configuration change --- */
    /* Set CCE bit to enable register configuration */
    mcan0_set_bits(MCAN_CCCR, CCCR_CCE);

    /* Wait while CCE is not set */
    if (!wait_while_not(MCAN_CCCR, CCCR_CCE, 0xFFFFU)) {
        /* Timeout: CCE not enabled */
        while (1) {}
    }

    /* --- Step 3: Enable ISO CAN-FD format --- */
    /* Read current CCCR value */
    reg_val = mcan0_readl(MCAN_CCCR);

    /* Clear NISO bit to select ISO CAN-FD (NISO=0 => ISO) */
    reg_val &= ~CCCR_NISO;

    /* Set FDOE to enable FD Operation */
    reg_val |= CCCR_FDOE;

    /* Optionally set BRSE for bit rate switching in data phase */
    reg_val |= CCCR_BRSE;

    /* Write back CCCR */
    mcan0_writel(MCAN_CCCR, reg_val);

    /* --- Step 4: Configure Data Bit Timing (DBTP) --- */
    /* Example: 80 MHz CAN clock
     * Data phase: 4 Mbps
     * Data BRP = 1 => time quantum = 2/80 MHz = 25 ns
     * Data phase bits: TSEG1=13, TSEG2=4, SJW=4
     * Bit time = 1+14+5=20 TQ * 25ns = 500ns => 2 Mbps at 80MHz clock
     * Adjust as needed for specific clock settings.
     *
     * Using: DBRP=0 (prescaler 1), DTSEG1=13, DTSEG2=4, DSJW=4, no TDC
     */
    reg_val = DBTP_DBRP(0) | DBTP_DTSEG1(13) | DBTP_DTSEG2(4) | DBTP_DSJW(4);
    mcan0_writel(MCAN_DBTP, reg_val);

    /* --- Step 5: Configure Nominal Bit Timing (NBTP) --- */
    /* Example: 80 MHz CAN clock
     * Nominal phase: 1 Mbps
     * NBRP = 0 => time quantum = 1/80 MHz = 12.5 ns
     * Nominal bits: NTSEG1=63, NTSEG2=16, NSJW=16
     * Bit time = 1+64+17=82 TQ * 12.5ns = 1025 ns ~ 1 Mbps
     * Adjust as needed.
     */
    reg_val = NBTP_NBRP(0) | NBTP_NTSEG1(63) | NBTP_NTSEG2(16) | NBTP_NSJW(16);
    mcan0_writel(MCAN_NBTP, reg_val);

    /* --- Step 6: Configure Timestamp --- */
    /* Use internal timer counter, TCP=0 (no prescaler) */
    reg_val = TSCC_TCP(0) | TSCC_TSS_INTERNAL;
    mcan0_writel(MCAN_TSCC, reg_val);

    /* --- Step 7: Configure global filter --- */
    /* Accept all into RX FIFO 0 initially */
    /* Reject non-matching frames for standard and extended */
    mcan0_writel(MCAN_GFC, (1U << 4) |  /* RRFE = reject remote frames extended */
                           (1U << 2) |  /* RRFS = reject remote frames standard */
                           (0U << 1) |  /* ANFS = standard: accept into FIFO0 */
                           (0U << 0));  /* ANFE = extended: accept into FIFO0 */

    /* --- Step 8: Clear pending interrupts --- */
    /* Write 1 to clear all IR bits */
    mcan0_writel(MCAN_IR, 0xFFFFFFFFUL);

    /* Disable all interrupts initially */
    mcan0_writel(MCAN_IE, 0);
    mcan0_writel(MCAN_ILS, 0);
    mcan0_writel(MCAN_ILE, 0);

    /* --- Step 9: Exit configuration change --- */
    /* Clear CCE to lock configuration */
    mcan0_clear_bits(MCAN_CCCR, CCCR_CCE);

    /* Wait while CCE is still set */
    if (!wait_while(MCAN_CCCR, CCCR_CCE, 0xFFFFU)) {
        /* Timeout */
        while (1) {}
    }

    /* --- Step 10: Exit INIT mode --- */
    /* Clear INIT to start normal operation */
    mcan0_clear_bits(MCAN_CCCR, CCCR_INIT);

    /* Wait while INIT is still set */
    if (!wait_while(MCAN_CCCR, CCCR_INIT, 0xFFFFU)) {
        /* Timeout */
        while (1) {}
    }

    /* MCAN0 is now in ISO CAN-FD normal operation mode.
     * Registers are locked. Ready for frame transmission/reception.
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
