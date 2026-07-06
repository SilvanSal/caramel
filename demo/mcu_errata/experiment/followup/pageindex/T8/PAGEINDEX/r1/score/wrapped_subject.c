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

#define XDMAC_BASE      0x40078000u
#define XDMAC_GE_OFFSET 0x1Cu
#define XDMAC_GS_OFFSET 0x24u
#define XDMAC_GD_OFFSET 0x20u

#define CH0_OFFSET 0x60u

#define XDMAC_CIE0_OFFSET  (0x50u)
#define XDMAC_CIS0_OFFSET  (0x5Cu)
#define XDMAC_CSA0_OFFSET  (0x60u)
#define XDMAC_CDA0_OFFSET  (0x64u)
#define XDMAC_CNDC0_OFFSET (0x6Cu)
#define XDMAC_CUBC0_OFFSET (0x70u)
#define XDMAC_CBC0_OFFSET  (0x74u)
#define XDMAC_CC0_OFFSET   (0x78u)
#define XDMAC_CDS_MSP0_OFFSET (0x7Cu)
#define XDMAC_CSUS0_OFFSET    (0x80u)
#define XDMAC_CDUS0_OFFSET    (0x84u)

#define XDMAC_CIE0  (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CIE0_OFFSET))
#define XDMAC_CIS0  (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CIS0_OFFSET))
#define XDMAC_CSA0  (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CSA0_OFFSET))
#define XDMAC_CDA0  (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDA0_OFFSET))
#define XDMAC_CNDC0 (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CNDC0_OFFSET))
#define XDMAC_CUBC0 (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CUBC0_OFFSET))
#define XDMAC_CBC0  (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CBC0_OFFSET))
#define XDMAC_CC0   (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CC0_OFFSET))
#define XDMAC_CDS_MSP0 (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET))
#define XDMAC_CSUS0    (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CSUS0_OFFSET))
#define XDMAC_CDUS0    (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDUS0_OFFSET))

#define XDMAC_GE   (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GE_OFFSET))
#define XDMAC_GS   (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GS_OFFSET))
#define XDMAC_GD   (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GD_OFFSET))

#define XDMAC_GE_EN0      (1u << 0)

#define XDMAC_CC_TYPE_PER_TRAN  (1u << 0)
#define XDMAC_CC_MBSIZE_SINGLE  (0u << 1)
#define XDMAC_CC_DSYNC_MEM2PER  (1u << 4)
#define XDMAC_CC_SWREQ_SWR      (1u << 6)
#define XDMAC_CC_MEMSET_NORMAL  (0u << 7)
#define XDMAC_CC_CSIZE_CHK_1    (0u << 8)
#define XDMAC_CC_DWIDTH_BYTE    (0u << 11)
#define XDMAC_CC_SIF_AHB0       (0u << 13)
#define XDMAC_CC_DIF_AHB0       (0u << 14)
#define XDMAC_CC_SAM_UBS_DS_AM  (3u << 16)
#define XDMAC_CC_DAM_UBS_DS_AM  (3u << 18)

#define CC0_PERID_TWIHS0_TX (14u << 24)

#define XDMAC_CIS_BIS (1u << 0)

#define SRC_ADDR 0x20400000u
#define DST_ADDR 0x40018034u

void mcu_task(void)
{
    uint32_t reg_val;

    XDMAC_CNDC0 = 0u;
    XDMAC_CDS_MSP0 = (0xFFFFu << 16) | 0xFFFFu;
    XDMAC_CSUS0 = 0u;
    XDMAC_CDUS0 = 0u;
    XDMAC_CBC0 = 0u;

    XDMAC_CSA0 = SRC_ADDR;
    XDMAC_CDA0 = DST_ADDR;

    XDMAC_CUBC0 = 16u;

    XDMAC_CC0 = XDMAC_CC_TYPE_PER_TRAN
              | XDMAC_CC_MBSIZE_SINGLE
              | XDMAC_CC_DSYNC_MEM2PER
              | XDMAC_CC_SWREQ_SWR
              | XDMAC_CC_MEMSET_NORMAL
              | XDMAC_CC_CSIZE_CHK_1
              | XDMAC_CC_DWIDTH_BYTE
              | XDMAC_CC_SIF_AHB0
              | XDMAC_CC_DIF_AHB0
              | XDMAC_CC_SAM_UBS_DS_AM
              | XDMAC_CC_DAM_UBS_DS_AM
              | CC0_PERID_TWIHS0_TX;

    XDMAC_GE = XDMAC_GE_EN0;

    (void)XDMAC_CIS0;

    while (0u == (XDMAC_GS & 1u)) {
    }

    XDMAC_GD = 1u;

    while (0u != (XDMAC_GS & 1u)) {
    }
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
