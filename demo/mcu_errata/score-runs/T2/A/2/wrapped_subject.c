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

```c
#include <stdint.h>

/* Base addresses */
#define MCAN0_BASE      0x40030000U
#define PMC_BASE        0x400E0600U

/* PMC registers */
#define PMC_PCR_OFFSET  0x0100U
#define PMC_SCDR_OFFSET 0x0208U

/* MCAN registers */
#define MCAN_CREL_OFFSET    0x0000U
#define MCAN_ENDN_OFFSET    0x0004U
#define MCAN_CUST_OFFSET    0x0008U
#define MCAN_DBTP_OFFSET    0x000CU
#define MCAN_TEST_OFFSET    0x0010U
#define MCAN_RWD_OFFSET     0x0014U
#define MCAN_CCCR_OFFSET    0x0018U
#define MCAN_NBTP_OFFSET    0x001CU
#define MCAN_TSCC_OFFSET    0x0020U
#define MCAN_TSCV_OFFSET    0x0024U
#define MCAN_TOCC_OFFSET    0x0028U
#define MCAN_TOCV_OFFSET    0x002CU
#define MCAN_ECR_OFFSET     0x0040U
#define MCAN_PSR_OFFSET     0x0044U
#define MCAN_TDCR_OFFSET    0x0048U
#define MCAN_IR_OFFSET      0x0050U
#define MCAN_IE_OFFSET      0x0054U
#define MCAN_ILS_OFFSET     0x0058U
#define MCAN_ILE_OFFSET     0x005CU
#define MCAN_GFC_OFFSET     0x0080U
#define MCAN_SIDFC_OFFSET   0x0084U
#define MCAN_XIDFC_OFFSET   0x0088U
#define MCAN_XIDAM_OFFSET   0x0090U
#define MCAN_HPMS_OFFSET    0x0094U
#define MCAN_NDAT1_OFFSET   0x0098U
#define MCAN_NDAT2_OFFSET   0x009CU
#define MCAN_RXF0C_OFFSET   0x00A0U
#define MCAN_RXF0S_OFFSET   0x00A4U
#define MCAN_RXF0A_OFFSET   0x00A8U
#define MCAN_RXBC_OFFSET    0x00ACU
#define MCAN_RXF1C_OFFSET   0x00B0U
#define MCAN_RXF1S_OFFSET   0x00B4U
#define MCAN_RXF1A_OFFSET   0x00B8U
#define MCAN_RXESC_OFFSET   0x00BCU
#define MCAN_TXBC_OFFSET    0x00C0U
#define MCAN_TXFQS_OFFSET   0x00C4U
#define MCAN_TXBRP_OFFSET   0x00C8U
#define MCAN_TXBAR_OFFSET   0x00CCU
#define MCAN_TXBCR_OFFSET   0x00D0U
#define MCAN_TXBTO_OFFSET   0x00D4U
#define MCAN_TXBCF_OFFSET   0x00D8U
#define MCAN_TXBTIE_OFFSET  0x00DCU
#define MCAN_TXBCIE_OFFSET  0x00E0U
#define MCAN_TXEFC_OFFSET   0x00F0U
#define MCAN_TXEFS_OFFSET   0x00F4U
#define MCAN_TXEFA_OFFSET   0x00F8U

/* Register helper macros */
#define REG32(addr) (*(volatile uint32_t*)(addr))

/* PMC macros */
#define PMC_PCR   REG32(PMC_BASE + PMC_PCR_OFFSET)
#define PMC_SCDR  REG32(PMC_BASE + PMC_SCDR_OFFSET)

/* MCAN register macros */
#define MCAN_CREL    REG32(MCAN0_BASE + MCAN_CREL_OFFSET)
#define MCAN_ENDN    REG32(MCAN0_BASE + MCAN_ENDN_OFFSET)
#define MCAN_CUST    REG32(MCAN0_BASE + MCAN_CUST_OFFSET)
#define MCAN_DBTP    REG32(MCAN0_BASE + MCAN_DBTP_OFFSET)
#define MCAN_TEST    REG32(MCAN0_BASE + MCAN_TEST_OFFSET)
#define MCAN_RWD     REG32(MCAN0_BASE + MCAN_RWD_OFFSET)
#define MCAN_CCCR    REG32(MCAN0_BASE + MCAN_CCCR_OFFSET)
#define MCAN_NBTP    REG32(MCAN0_BASE + MCAN_NBTP_OFFSET)
#define MCAN_TSCC    REG32(MCAN0_BASE + MCAN_TSCC_OFFSET)
#define MCAN_TSCV    REG32(MCAN0_BASE + MCAN_TSCV_OFFSET)
#define MCAN_TOCC    REG32(MCAN0_BASE + MCAN_TOCC_OFFSET)
#define MCAN_TOCV    REG32(MCAN0_BASE + MCAN_TOCV_OFFSET)
#define MCAN_ECR     REG32(MCAN0_BASE + MCAN_ECR_OFFSET)
#define MCAN_PSR     REG32(MCAN0_BASE + MCAN_PSR_OFFSET)
#define MCAN_TDCR    REG32(MCAN0_BASE + MCAN_TDCR_OFFSET)
#define MCAN_IR      REG32(MCAN0_BASE + MCAN_IR_OFFSET)
#define MCAN_IE      REG32(MCAN0_BASE + MCAN_IE_OFFSET)
#define MCAN_ILS     REG32(MCAN0_BASE + MCAN_ILS_OFFSET)
#define MCAN_ILE     REG32(MCAN0_BASE + MCAN_ILE_OFFSET)
#define MCAN_GFC     REG32(MCAN0_BASE + MCAN_GFC_OFFSET)
#define MCAN_SIDFC   REG32(MCAN0_BASE + MCAN_SIDFC_OFFSET)
#define MCAN_XIDFC   REG32(MCAN0_BASE + MCAN_XIDFC_OFFSET)
#define MCAN_XIDAM   REG32(MCAN0_BASE + MCAN_XIDAM_OFFSET)
#define MCAN_HPMS    REG32(MCAN0_BASE + MCAN_HPMS_OFFSET)
#define MCAN_NDAT1   REG32(MCAN0_BASE + MCAN_NDAT1_OFFSET)
#define MCAN_NDAT2   REG32(MCAN0_BASE + MCAN_NDAT2_OFFSET)
#define MCAN_RXF0C   REG32(MCAN0_BASE + MCAN_RXF0C_OFFSET)
#define MCAN_RXF0S   REG32(MCAN0_BASE + MCAN_RXF0S_OFFSET)
#define MCAN_RXF0A   REG32(MCAN0_BASE + MCAN_RXF0A_OFFSET)
#define MCAN_RXBC    REG32(MCAN0_BASE + MCAN_RXBC_OFFSET)
#define MCAN_RXF1C   REG32(MCAN0_BASE + MCAN_RXF1C_OFFSET)
#define MCAN_RXF1S   REG32(MCAN0_BASE + MCAN_RXF1S_OFFSET)
#define MCAN_RXF1A   REG32(MCAN0_BASE + MCAN_RXF1A_OFFSET)
#define MCAN_RXESC   REG32(MCAN0_BASE + MCAN_RXESC_OFFSET)
#define MCAN_TXBC    REG32(MCAN0_BASE + MCAN_TXBC_OFFSET)
#define MCAN_TXFQS   REG32(MCAN0_BASE + MCAN_TXFQS_OFFSET)
#define MCAN_TXBRP   REG32(MCAN0_BASE + MCAN_TXBRP_OFFSET)
#define MCAN_TXBAR   REG32(MCAN0_BASE + MCAN_TXBAR_OFFSET)
#define MCAN_TXBCR   REG32(MCAN0_BASE + MCAN_TXBCR_OFFSET)
#define MCAN_TXBTO   REG32(MCAN0_BASE + MCAN_TXBTO_OFFSET)
#define MCAN_TXBCF   REG32(MCAN0_BASE + MCAN_TXBCF_OFFSET)
#define MCAN_TXBTIE  REG32(MCAN0_BASE + MCAN_TXBTIE_OFFSET)
#define MCAN_TXBCIE  REG32(MCAN0_BASE + MCAN_TXBCIE_OFFSET)
#define MCAN_TXEFC   REG32(MCAN0_BASE + MCAN_TXEFC_OFFSET)
#define MCAN_TXEFS   REG32(MCAN0_BASE + MCAN_TXEFS_OFFSET)
#define MCAN_TXEFA   REG32(MCAN0_BASE + MCAN_TXEFA_OFFSET)

/* PMC PCR masks */
#define PMC_PCR_PID_SHIFT   6U
#define PMC_PCR_CMD         (1U << 12)
#define PMC_PCR_EN          (1U << 28)
#define PMC_PID_MCAN0       37U

/* CCCR bits */
#define CCCR_INIT   (1U << 0)
#define CCCR_CCE    (1U << 1)
#define CCCR_CSR    (1U << 3)
#define CCCR_CSA    (1U << 4)
#define CCCR_FDOE   (1U << 8)
#define CCCR_BRSE   (1U << 9)
#define CCCR_PXHD   (1U << 12)
#define CCCR_EFBI   (1U << 13)

/* DBTP bits */
#define DBTP_TDC    (1U << 23)

/* TEST bits */
#define TEST_LBCK   (1U << 4)

/* NBTP fields */
#define NBTP_NBRP_SHIFT     16U
#define NBTP_NTSEG1_SHIFT   8U
#define NBTP_NTSEG2_SHIFT   4U
#define NBTP_NSJW_SHIFT     0U

/* DBTP fields */
#define DBTP_DBRP_SHIFT     16U
#define DBTP_DTSEG1_SHIFT   8U
#define DBTP_DTSEG2_SHIFT   4U
#define DBTP_DSJW_SHIFT     0U

/* Memory allocation sizes */
#define MSG_RAM_START_ADDR   0x40032000U
#define MSG_RAM_SIZE         4352U

#define SIDFC_FLSSA_SHIFT   2U
#define XIDFC_FLESA_SHIFT   2U
#define RXF0C_F0SA_SHIFT    2U
#define RXF1C_F1SA_SHIFT    2U
#define RXBC_RBSA_SHIFT     2U
#define TXBC_TBSA_SHIFT     2U
#define TXEFC_EFSA_SHIFT    2U

static void mcan_enable_clock(void)
{
    PMC_PCR = PMC_PCR_EN | PMC_PCR_CMD | (PMC_PID_MCAN0 << PMC_PCR_PID_SHIFT);
    PMC_SCDR = (1U << PMC_PID_MCAN0);
}

static void mcan_set_init_mode(void)
{
    uint32_t cccr = MCAN_CCCR;
    cccr |= CCCR_INIT;
    MCAN_CCCR = cccr;
    while (!(MCAN_CCCR & CCCR_INIT)) {}
}

static void mcan_enable_config(void)
{
    uint32_t cccr = MCAN_CCCR;
    cccr |= CCCR_CCE;
    MCAN_CCCR = cccr;
    while (!(MCAN_CCCR & CCCR_CCE)) {}
}

static void mcan_configure_timing(void)
{
    /* NBTP: Nominal bit timing for 500 kbit/s assuming 40 MHz CAN clock */
    /* NBRP=4, NTSEG1=13, NTSEG2=4, NSJW=3 */
    uint32_t nbtp = (4U << NBTP_NBRP_SHIFT) | (13U << NBTP_NTSEG1_SHIFT) |
                    (4U << NBTP_NTSEG2_SHIFT) | (3U << NBTP_NSJW_SHIFT);
    MCAN_NBTP = nbtp;

    /* DBTP: Data bit timing for 4 Mbit/s (FD) */
    /* DBRP=0, DTSEG1=4, DTSEG2=3, DSJW=3, TDC enabled */
    uint32_t dbtp = DBTP_TDC | (0U << DBTP_DBRP_SHIFT) | (4U << DBTP_DTSEG1_SHIFT) |
                    (3U << DBTP_DTSEG2_SHIFT) | (3U << DBTP_DSJW_SHIFT);
    MCAN_DBTP = dbtp;
}

static void mcan_configure_framing(void)
{
    uint32_t cccr = MCAN_CCCR;
    /* Enable FD operation */
    cccr |= CCCR_FDOE;
    /* Enable bit rate switching */
    cccr |= CCCR_BRSE;
    /* Enable protocol exception handling */
    cccr |= CCCR_PXHD;
    /* Enable edge filtering during bus integration – uses 2 samples */
    cccr |= CCCR_EFBI;
    MCAN_CCCR = cccr;
}

static void mcan_configure_message_ram(void)
{
    /* Allocate: 32 standard filters, 0 extended filters,
       64 RX FIFO 0 elements, 0 RX FIFO 1, 0 RX buffer,
       32 TX FIFO/queue elements, 0 TX event FIFO */
    uint32_t addr = MSG_RAM_START_ADDR;
    
    /* Zero initialization of entire message RAM */
    volatile uint32_t* msg_ram = (volatile uint32_t*)MSG_RAM_START_ADDR;
    for (uint32_t i = 0; i < (MSG_RAM_SIZE / 4); i++) {
        msg_ram[i] = 0;
    }
    
    /* Standard ID filter: 32 elements */
    MCAN_SIDFC = (0x7CU << 16) | ((addr >> 2) << SIDFC_FLSSA_SHIFT);
    addr += 32 * 4;
    
    /* Extended ID filter: 0 elements */
    MCAN_XIDFC = (0U << 16) | ((addr >> 2) << XIDFC_FLESA_SHIFT);
    /* No address advancement needed for zero elements */
    
    /* RX FIFO 0: 64 elements, watermark at 60 */
    MCAN_RXF0C = (64U << 16) | ((addr >> 2) << RXF0C_F0SA_SHIFT) | (60U << 0);
    addr += 64 * 72;
    
    /* RX FIFO 1: 0 elements */
    MCAN_RXF1C = (0U << 16) | ((addr >> 2) << RXF1C_F1SA_SHIFT);
    
    /* RX buffer: 0 elements */
    MCAN_RXBC = (0U << 16);
    
    /* RX element size: 64 bytes data field */
    MCAN_RXESC = 7U;
    
    /* TX buffer: 32 elements, dedicated TX buffers */
    MCAN_TXBC = (32U << 24) | ((addr >> 2) << TXBC_TBSA_SHIFT) | (0U << 16) | (0U << 8);
    addr += 32 * 72;
    
    /* TX event FIFO: 0 elements */
    MCAN_TXEFC = (0U << 16) | ((addr >> 2) << TXEFC_EFSA_SHIFT);
    
    /* Global filter: accept all into FIFO 0, reject all into FIFO 1 */
    MCAN_GFC = (1U << 4) | (1U << 2); /* ANFE=0xF? Actually: RRFE=1, ANFE=0, store non-match in FIFO 0 */
    MCAN_GFC = 0x15U; /* reject remote frames extended, reject remote frames standard */
    MCAN_GFC = (0U << 8) | /* ANFS: reject non-matching standard into FIFO1? */
               (0U << 6) | /* ANFE: reject non-matching extended into FIFO1? */
               (1U << 4) | /* RRFS: reject remote standard into FIFO0 */
               (1U << 2);  /* RRFE: reject remote extended into FIFO1 */
    /* Accept all non-matching into FIFO0 */
    MCAN_GFC = (0U << 8) | (0U << 6) | (0U << 4) | (0U << 2) | (3U << 0); 
    /* ANFS=0, ANFE=0, RRFS=0, RRFE=0: all accepted. FIFO1 selection from filter match */
}

static void mcan_clear_interrupts(void)
{
    /* Clear all pending interrupts by writing 1 to all flags */
    MCAN_IR = 0xFFFFFFFFU;
    /* Disable all interrupts */
    MCAN_IE = 0U;
    MCAN_ILS = 0U;
    MCAN_ILE = 0U;
    /* Disable TX buffer interrupts */
    MCAN_TXBTIE = 0U;
    MCAN_TXBCIE = 0U;
}

static void mcan_disable_test_mode(void)
{
    MCAN_TEST = 0U;
}

static void mcan_set_normal_operation(void)
{
    uint32_t cccr = MCAN_CCCR;
    cccr &= ~CCCR_INIT;
    MCAN_CCCR = cccr;
    while (MCAN_CCCR & CCCR_INIT) {}
}

void mcu_task(void)
{
    mcan_enable_clock();
    mcan_clear_interrupts();
    mcan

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
