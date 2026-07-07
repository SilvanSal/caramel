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

#define XDMAC_BASE      0x40078000u  // cite: p51 p447
#define XDMAC_GE_OFFSET 0x20u        // cite: p451-p452 (derived from register summary)

// Channel 0 offsets (cite: p461-p462)
#define XDMAC_CSA0_OFFSET    0x60u
#define XDMAC_CDA0_OFFSET    0x64u
#define XDMAC_CNDC0_OFFSET   0x6Cu
#define XDMAC_CUBC0_OFFSET   0x70u
#define XDMAC_CBC0_OFFSET    0x74u
#define XDMAC_CC0_OFFSET     0x78u
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu
#define XDMAC_CSUS0_OFFSET   0x80u
#define XDMAC_CDUS0_OFFSET   0x84u

// Register addresses
#define XDMAC_CSA0    (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CSA0_OFFSET))
#define XDMAC_CDA0    (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CDA0_OFFSET))
#define XDMAC_CNDC0   (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CNDC0_OFFSET))
#define XDMAC_CUBC0   (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CUBC0_OFFSET))
#define XDMAC_CBC0    (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CBC0_OFFSET))
#define XDMAC_CC0     (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CC0_OFFSET))
#define XDMAC_CDS_MSP0 (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET))
#define XDMAC_CSUS0   (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CSUS0_OFFSET))
#define XDMAC_CDUS0   (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_CDUS0_OFFSET))
#define XDMAC_GE      (*(volatile unsigned int *)(XDMAC_BASE + XDMAC_GE_OFFSET))

// Source and destination addresses
#define SRC_ADDR  0x20400000u   // cite: task, p51
#define DST_ADDR  0x40018034u   // cite: task

// CC0 field values (cite: p518-p519)
#define CC_TYPE_PER_TRAN    (1u << 0)   // TYPE=1 synchronized mode
#define CC_MBSIZE_SINGLE    (0u << 1)   // MBSIZE=0 single burst
#define CC_DSYNC_MEM2PER    (1u << 4)   // DSYNC=1 memory-to-peripheral
#define CC_SWREQ_SWR        (1u << 6)   // SWREQ=1 software request
#define CC_CSIZE_CHK_1      (0u << 8)   // CSIZE=0 chunk size 1
#define CC_DWIDTH_BYTE      (0u << 11)  // DWIDTH=0 byte
#define CC_SIF_AHB_IF0      (0u << 13)  // SIF=0
#define CC_DIF_AHB_IF0      (0u << 14)  // DIF=0
#define CC_SAM_INCREMENTED  (1u << 16)  // SAM=1 incremented
#define CC_DAM_UBS_DS_AM    (3u << 18)  // DAM=3 UBS_DS_AM
#define CC_PERID_0          (0u << 24)  // PERID=0

// Packed CC0 value (cite: worked recipe step 4)
#define CC0_VALUE (CC_TYPE_PER_TRAN | CC_MBSIZE_SINGLE | CC_DSYNC_MEM2PER | CC_SWREQ_SWR | \
                   CC_CSIZE_CHK_1 | CC_DWIDTH_BYTE | CC_SIF_AHB_IF0 | CC_DIF_AHB_IF0 | \
                   CC_SAM_INCREMENTED | CC_DAM_UBS_DS_AM | CC_PERID_0) // = 0x000D0051

// CDS_MSP: destination data stride = -1 (0xFFFF), source data stride = 0 (cite: p14, p520-p522)
#define DDS_MSP_VAL 0xFFFFu
#define SDS_MSP_VAL 0x0000u
#define CDS_MSP_VALUE ((DDS_MSP_VAL << 16) | SDS_MSP_VAL) // 0xFFFF0000

// GE: enable channel 0 (cite: p451-p452)
#define GE_EN0 (1u << 0)

void mcu_task(void)
{
    // Step 1: Write source address (cite: p51, p461-p462)
    XDMAC_CSA0 = SRC_ADDR;

    // Step 2: Write destination address (cite: task, p461-p462)
    XDMAC_CDA0 = DST_ADDR;

    // Step 3: Write microblock length = 16 bytes (cite: p451-p452, p461-p462)
    XDMAC_CUBC0 = 16u; // UBLEN=16

    // Step 4: Write channel configuration (cite: p451-p452, p518-p519)
    XDMAC_CC0 = CC0_VALUE;

    // Step 5: Clear next descriptor control (cite: p451-p452, p461-p462)
    XDMAC_CNDC0 = 0x00000000u;

    // Step 6: Clear block control (cite: p451-p452, p461-p462)
    XDMAC_CBC0 = 0x00000000u;

    // Step 7: Write data stride: dest stride -1, source stride 0 (cite: p14, p451-p452, p520-p522)
    XDMAC_CDS_MSP0 = CDS_MSP_VALUE;

    // Step 8: Clear source microblock stride (cite: p451-p452, p521)
    XDMAC_CSUS0 = 0x00000000u;

    // Step 9: Clear destination microblock stride (cite: p451-p452, p522)
    XDMAC_CDUS0 = 0x00000000u;

    // Step 10: Enable channel 0 (cite: p451-p452)
    XDMAC_GE = GE_EN0;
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
