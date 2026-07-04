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

/* XDMAC base address */
#define XDMAC_BASE              0x40078000u

/* XDMAC register offsets for channel 0 */
#define XDMAC_CIE_OFFSET        0x0010u
#define XDMAC_CID_OFFSET        0x0014u
#define XDMAC_CIM_OFFSET        0x0018u
#define XDMAC_CIS_OFFSET        0x001Cu
#define XDMAC_CSA_OFFSET        0x0020u
#define XDMAC_CDA_OFFSET        0x0024u
#define XDMAC_CNDA_OFFSET       0x0028u
#define XDMAC_CNDC_OFFSET       0x002Cu
#define XDMAC_CUBC_OFFSET       0x0030u
#define XDMAC_CBC_OFFSET        0x0034u
#define XDMAC_CC_OFFSET         0x0038u
#define XDMAC_CDS_MSP_OFFSET    0x003Cu
#define XDMAC_CSUS_OFFSET       0x0040u
#define XDMAC_CDUS_OFFSET       0x0044u

/* Global registers */
#define XDMAC_GF_OFFSET         0x0000u
#define XDMAC_GE_OFFSET         0x0004u
#define XDMAC_GD_OFFSET         0x0008u
#define XDMAC_GS_OFFSET         0x000Cu
#define XDMAC_GRS_OFFSET        0x0018u
#define XDMAC_GWS_OFFSET        0x0028u
#define XDMAC_GSWR_OFFSET       0x002Cu
#define XDMAC_GSWS_OFFSET       0x0030u
#define XDMAC_GSWF_OFFSET       0x0034u

/* Channel 0 register addresses */
#define XDMAC_CIS0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CIS_OFFSET))
#define XDMAC_CIE0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CIE_OFFSET))
#define XDMAC_CID0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CID_OFFSET))
#define XDMAC_CIM0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CIM_OFFSET))
#define XDMAC_CSA0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CSA_OFFSET))
#define XDMAC_CDA0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CDA_OFFSET))
#define XDMAC_CNDA0  (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CNDA_OFFSET))
#define XDMAC_CNDC0  (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CNDC_OFFSET))
#define XDMAC_CUBC0  (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CUBC_OFFSET))
#define XDMAC_CBC0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CBC_OFFSET))
#define XDMAC_CC0    (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CC_OFFSET))
#define XDMAC_CDS0   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CDS_MSP_OFFSET))
#define XDMAC_CSUS0  (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CSUS_OFFSET))
#define XDMAC_CDUS0  (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_CDUS_OFFSET))

/* Global registers */
#define XDMAC_GF     (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GF_OFFSET))
#define XDMAC_GE     (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GE_OFFSET))
#define XDMAC_GD     (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GD_OFFSET))
#define XDMAC_GS     (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GS_OFFSET))
#define XDMAC_GRS    (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GRS_OFFSET))
#define XDMAC_GWS    (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GWS_OFFSET))
#define XDMAC_GSWR   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GSWR_OFFSET))
#define XDMAC_GSWS   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GSWS_OFFSET))
#define XDMAC_GSWF   (*(volatile uint32_t*)(XDMAC_BASE + XDMAC_GSWF_OFFSET))

/* XDMAC_CC register field definitions */
#define XDMAC_CC_TYPE_Pos           11
#define XDMAC_CC_MBSIZE_Pos         13
#define XDMAC_CC_SAM_Pos            16
#define XDMAC_CC_DAM_Pos            18
#define XDMAC_CC_DSYNC_Pos          24
#define XDMAC_CC_CSIZE_Pos          20
#define XDMAC_CC_DWIDTH_Pos         21
#define XDMAC_CC_SIF_Pos            28
#define XDMAC_CC_DIF_Pos            30
#define XDMAC_CC_PERID_Pos          0

/* Addressing modes */
#define SAM_FIXED      0u
#define SAM_INCREMENT  1u
#define SAM_UBL_DS     2u  /* microblock stride + data stride */

/* DWIDTH values */
#define DWIDTH_BYTE    0u

/* FIFO / memory sizes */
#define MBSIZE_SINGLE  0u

/* Transfer type */
#define TYPE_PERIPHERAL 1u

/* DSYNC: Peripheral to Memory, Memory to Peripheral */
#define DSYNC_MEM2PER  1u
#define DSYNC_PER2MEM  0u

/* CHUNK SIZE for peripheral sync - 1 data per request */
#define CSIZE_CHK_1    0u

/* Interface select: AHB0 (AHBP) = 0, AHB1 (AHBS) = 1 */
#define SIF_AHB0       0u
#define DIF_AHB0       0u

/* Source address in SRAM */
#define SRC_ADDR       0x20400000u

/* Destination peripheral fixed address */
#define DST_ADDR       0x40018034u

/* Number of bytes to transfer */
#define TRANSFER_COUNT 16u

void mcu_task(void)
{
    uint32_t cc_val;
    uint32_t chan_mask;

    /* 1. Enable XDMAC clock? (Assumed already enabled by system init) */

    /* 2. Select channel 0 if free */
    /* Read GS to find free channel; for simplicity just assume channel 0 is available */

    /* 3. Clear pending interrupts on channel 0 */
    (void)XDMAC_CIS0;  /* read to clear */

    /* 4. Set source address (SRAM, will be incremented) */
    XDMAC_CSA0 = SRC_ADDR;

    /* 5. Set destination address (fixed peripheral register) */
    XDMAC_CDA0 = DST_ADDR;

    /* 6. Set microblock length to 16 bytes */
    XDMAC_CUBC0 = TRANSFER_COUNT;   /* UBLEN = number of data transfers */

    /* 7. Configure channel */
    cc_val = 0;
    /* Transfer type: memory-to-peripheral (TYPE=1) */
    cc_val |= (TYPE_PERIPHERAL << XDMAC_CC_TYPE_Pos);
    /* Memory burst size: single */
    cc_val |= (MBSIZE_SINGLE << XDMAC_CC_MBSIZE_Pos);
    /* Source addressing: increment mode (SAM = 1) */
    cc_val |= (SAM_INCREMENT << XDMAC_CC_SAM_Pos);
    /* Destination addressing: fixed mode (DAM = 0) */
    cc_val |= (SAM_FIXED << XDMAC_CC_DAM_Pos);
    /* Synchronization direction: Memory-to-Peripheral (DSYNC = 1) */
    cc_val |= (DSYNC_MEM2PER << XDMAC_CC_DSYNC_Pos);
    /* Chunk size: 1 (CSIZE = 0) */
    cc_val |= (CSIZE_CHK_1 << XDMAC_CC_CSIZE_Pos);
    /* Data width: byte (DWIDTH = 0) */
    cc_val |= (DWIDTH_BYTE << XDMAC_CC_DWIDTH_Pos);
    /* Source interface: AHB0 (AHBP) */
    cc_val |= (SIF_AHB0 << XDMAC_CC_SIF_Pos);
    /* Destination interface: AHB0 (AHBP) */
    cc_val |= (DIF_AHB0 << XDMAC_CC_DIF_Pos);
    /* PERID: unused peripheral ID to avoid errata 6.3 */
    cc_val |= (0x3Fu << XDMAC_CC_PERID_Pos);

    XDMAC_CC0 = cc_val;

    /* 8. Enable XDMAC channel 0 globally and set software request */
    /* Enable XDMAC if not already enabled */
    XDMAC_GE = 1u;

    /* Wait one cycle for the enable to propagate before setting request */
    /* Use GE as read to ensure write ordering */
    (void)XDMAC_GE;

    /* Set channel enable and request via global registers */
    /* Enable channel 0 */
    chan_mask = (1u << 0);
    XDMAC_GE = chan_mask;

    /* Set software transfer request on channel 0 */
    XDMAC_GSWR = chan_mask;

    /* 9. Wait for transfer to complete */
    while (XDMAC_GSWS & chan_mask) {
        /* poll until request clears */
    }

    /* Transfer complete. Optionally disable channel */
    XDMAC_GD = chan_mask;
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
