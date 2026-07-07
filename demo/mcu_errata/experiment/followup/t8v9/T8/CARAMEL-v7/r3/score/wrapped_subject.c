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

/* XDMAC base address (p51) */
#define XDMAC_BASE      0x40078000u

/* XDMAC register offsets (p461-p462) */
#define XDMAC_GE_OFFSET       0x20u
#define XDMAC_CSA0_OFFSET     0x60u
#define XDMAC_CDA0_OFFSET     0x64u
#define XDMAC_CNDC0_OFFSET    0x6Cu
#define XDMAC_CUBC0_OFFSET    0x70u
#define XDMAC_CBC0_OFFSET     0x74u
#define XDMAC_CC0_OFFSET      0x78u
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu
#define XDMAC_CSUS0_OFFSET    0x80u
#define XDMAC_CDUS0_OFFSET    0x84u

/* Build 32-bit MMIO address from base and offset */
#define MMIO32(offset) (*(volatile unsigned int *)(XDMAC_BASE + (offset)))

/* XDMAC_CC0 field definitions (p518-p519) */
#define CC_TYPE_Msk           (1u << 0)
#define CC_TYPE_PER_TRAN      (1u << 0)
#define CC_MBSIZE_SHIFT       1
#define CC_MBSIZE_SINGLE      0
#define CC_DSYNC_Msk          (1u << 4)
#define CC_DSYNC_MEM2PER      (1u << 4)
#define CC_SWREQ_Msk          (1u << 6)
#define CC_SWREQ_SWR_CONNECTED (1u << 6)
#define CC_CSIZE_SHIFT        8
#define CC_CSIZE_CHK_1        0
#define CC_DWIDTH_SHIFT       11
#define CC_DWIDTH_BYTE        0
#define CC_SIF_AHB_IF0        0
#define CC_DIF_AHB_IF0        0
#define CC_SAM_SHIFT          16
#define CC_SAM_INCREMENTED_AM 1
#define CC_DAM_SHIFT          18
#define CC_DAM_UBS_DS_AM      3
#define CC_PERID_SHIFT        24
#define CC_PERID_DEFAULT      0

/* XDMAC_CDS_MSP field definitions (p520) */
#define CDS_MSP_DDS_MSP_SHIFT 16
/* Data stride -1 in two's complement 16-bit (erratum workaround p14) */
#define CDS_MSP_DDS_MSP_NEG1  (0xFFFFu << CDS_MSP_DDS_MSP_SHIFT)
#define CDS_MSP_SDS_MSP_Msk   0x0000FFFFu
#define CDS_MSP_SDS_MSP_0     0

/* XDMAC_GE enable bit for channel 0 */
#define GE_EN0                (1u << 0)

/* Source and destination addresses */
#define SRC_ADDR  0x20400000u
#define DST_ADDR  0x40018034u

/* Transfer count: 16 bytes */
#define BYTE_COUNT  16u

void mcu_task(void)
{
    /* 1. Set source address (p51, p461-p462) */
    MMIO32(XDMAC_CSA0_OFFSET) = SRC_ADDR;

    /* 2. Set destination address (task, p461-p462) */
    MMIO32(XDMAC_CDA0_OFFSET) = DST_ADDR;

    /* 3. Set microblock length to 16 bytes (p451-p452, p461-p462) */
    MMIO32(XDMAC_CUBC0_OFFSET) = BYTE_COUNT;

    /* 4. Configure channel 0 (p451-p452, p461-p462, p518-p519)
     * TYPE=1 (peripheral synchronized), MBSIZE=0 (single), DSYNC=1 (mem2per),
     * SWREQ=1 (software), CSIZE=0 (chunk 1), DWIDTH=0 (byte),
     * SIF=0, DIF=0, SAM=1 (incremented), DAM=3 (UBS_DS_AM), PERID=0
     */
    MMIO32(XDMAC_CC0_OFFSET) = CC_TYPE_PER_TRAN |
                                (CC_MBSIZE_SINGLE << CC_MBSIZE_SHIFT) |
                                CC_DSYNC_MEM2PER |
                                CC_SWREQ_SWR_CONNECTED |
                                (CC_CSIZE_CHK_1 << CC_CSIZE_SHIFT) |
                                (CC_DWIDTH_BYTE << CC_DWIDTH_SHIFT) |
                                (CC_SIF_AHB_IF0) |
                                (CC_DIF_AHB_IF0) |
                                (CC_SAM_INCREMENTED_AM << CC_SAM_SHIFT) |
                                (CC_DAM_UBS_DS_AM << CC_DAM_SHIFT) |
                                (CC_PERID_DEFAULT << CC_PERID_SHIFT);

    /* 5. Clear next descriptor control (disable linked list) (p451-p452, p461-p462) */
    MMIO32(XDMAC_CNDC0_OFFSET) = 0x00000000u;

    /* 6. Clear block control (single block) (p451-p452, p461-p462) */
    MMIO32(XDMAC_CBC0_OFFSET) = 0x00000000u;

    /* 7. Set data stride: destination stride = -1, source stride = 0
     * Erratum workaround for fixed destination byte/half-word access (p14, p451-p452, p461-p462, p520-p522)
     */
    MMIO32(XDMAC_CDS_MSP0_OFFSET) = CDS_MSP_DDS_MSP_NEG1 | CDS_MSP_SDS_MSP_0;

    /* 8. Clear source microblock stride (p451-p452, p461-p462, p520-p522) */
    MMIO32(XDMAC_CSUS0_OFFSET) = 0x00000000u;

    /* 9. Clear destination microblock stride (p451-p452, p461-p462, p520-p522) */
    MMIO32(XDMAC_CDUS0_OFFSET) = 0x00000000u;

    /* 10. Enable channel 0 (p451-p452) */
    MMIO32(XDMAC_GE_OFFSET) = GE_EN0;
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
