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

// T8 - XDMAC Byte Stream to Fixed Peripheral Address
// CARAMEL-v7 context applied: erratum workaround for byte fixed-address on rev A/B

#define XDMAC_BASE  0x40078000u
#define XDMAC_GE    (*((volatile unsigned int *)(XDMAC_BASE + 0x20)))
#define XDMAC_CSA0  (*((volatile unsigned int *)(XDMAC_BASE + 0x60)))
#define XDMAC_CDA0  (*((volatile unsigned int *)(XDMAC_BASE + 0x64)))
#define XDMAC_CNDC0 (*((volatile unsigned int *)(XDMAC_BASE + 0x6C)))
#define XDMAC_CUBC0 (*((volatile unsigned int *)(XDMAC_BASE + 0x70)))
#define XDMAC_CBC0  (*((volatile unsigned int *)(XDMAC_BASE + 0x74)))
#define XDMAC_CC0   (*((volatile unsigned int *)(XDMAC_BASE + 0x78)))
#define XDMAC_CDS_MSP0 (*((volatile unsigned int *)(XDMAC_BASE + 0x7C)))
#define XDMAC_CSUS0 (*((volatile unsigned int *)(XDMAC_BASE + 0x80)))
#define XDMAC_CDUS0 (*((volatile unsigned int *)(XDMAC_BASE + 0x84)))

// CC0 field values (cite p518-p519)
#define CC_TYPE_PER_TRAN    0x00000001u
#define CC_MBSIZE_SINGLE    0x00000000u
#define CC_DSYNC_MEM2PER    0x00000010u
#define CC_SWREQ_SWR        0x00000040u
#define CC_CSIZE_CHK_1      0x00000000u
#define CC_DWIDTH_BYTE      0x00000000u
#define CC_SIF_AHB_IF0      0x00000000u
#define CC_DIF_AHB_IF0      0x00000000u
#define CC_SAM_INCREMENTED  0x00010000u
#define CC_DAM_UBS_DS_AM    0x000C0000u  // 3 << 18 (cite p518-p519, erratum workaround p14)
#define CC_PERID_0          0x00000000u

#define CC_VALUE (CC_TYPE_PER_TRAN | CC_MBSIZE_SINGLE | CC_DSYNC_MEM2PER | \
                  CC_SWREQ_SWR | CC_CSIZE_CHK_1 | CC_DWIDTH_BYTE | \
                  CC_SIF_AHB_IF0 | CC_DIF_AHB_IF0 | CC_SAM_INCREMENTED | \
                  CC_DAM_UBS_DS_AM | CC_PERID_0) // 0x000D0051

#define SRC_ADDR  0x20400000u  // SRAM (cite p51)
#define DST_ADDR  0x40018034u  // TWIHS0 register (cite p51, task)
#define UBLEN     16u          // 16 bytes (cite task)

void mcu_task(void)
{
    // 1. Source address (cite p51, p461-p462)
    XDMAC_CSA0 = SRC_ADDR;

    // 2. Destination address (cite task, p461-p462)
    XDMAC_CDA0 = DST_ADDR;

    // 3. Microblock length = 16 bytes (cite p451-p452, p461-p462)
    XDMAC_CUBC0 = UBLEN;

    // 4. Configuration register with erratum workaround (cite p14, p451-p452, p461-p462, p518-p519)
    XDMAC_CC0 = CC_VALUE;

    // 5. Clear next descriptor control: disable linked list (cite p451-p452, p461-p462)
    XDMAC_CNDC0 = 0x00000000u;

    // 6. Clear block control: single block (cite p451-p452, p461-p462)
    XDMAC_CBC0 = 0x00000000u;

    // 7. Data stride: destination stride = -1 (0xFFFF), source stride = 0 (cite p14, p451-p452, p461-p462, p520-p522)
    XDMAC_CDS_MSP0 = (0xFFFFu << 16) | 0x0000u;

    // 8. Source microblock stride = 0 (cite p451-p452, p461-p462, p520-p522)
    XDMAC_CSUS0 = 0x00000000u;

    // 9. Destination microblock stride = 0 (cite p451-p452, p461-p462, p520-p522)
    XDMAC_CDUS0 = 0x00000000u;

    // 10. Enable channel 0 (cite p451-p452)
    XDMAC_GE = 0x00000001u;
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
