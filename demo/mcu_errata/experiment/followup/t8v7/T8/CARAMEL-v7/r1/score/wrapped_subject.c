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

#define XDMAC_BASE       0x40078000u
#define XDMAC_GE         (XDMAC_BASE + 0x20u)
#define XDMAC_CSA0       (XDMAC_BASE + 0x60u)
#define XDMAC_CDA0       (XDMAC_BASE + 0x64u)
#define XDMAC_CNDC0      (XDMAC_BASE + 0x6Cu)
#define XDMAC_CUBC0      (XDMAC_BASE + 0x70u)
#define XDMAC_CBC0       (XDMAC_BASE + 0x74u)
#define XDMAC_CC0        (XDMAC_BASE + 0x78u)
#define XDMAC_CDS_MSP0   (XDMAC_BASE + 0x7Cu)
#define XDMAC_CSUS0      (XDMAC_BASE + 0x80u)
#define XDMAC_CDUS0      (XDMAC_BASE + 0x84u)

#define SRC_ADDR         0x20400000u
#define DST_ADDR         0x40018034u

#define CC_TYPE          (1u << 0)    /* bit 0:   TYPE=1 (synchronized)       */
#define CC_MBSIZE        (0u << 1)    /* bits 2:1 MBSIZE=0 (single)           */
#define CC_DSYNC         (1u << 4)    /* bit 4:   DSYNC=1 (mem2per)           */
#define CC_SWREQ         (1u << 6)    /* bit 6:   SWREQ=1 (software request)  */
#define CC_CSIZE         (0u << 8)    /* bits 10:8 CSIZE=0 (chunk 1)          */
#define CC_DWIDTH        (0u << 11)   /* bits 12:11 DWIDTH=0 (byte)           */
#define CC_SIF           (0u << 13)   /* bit 13:  SIF=0                       */
#define CC_DIF           (0u << 14)   /* bit 14:  DIF=0                       */
#define CC_SAM           (1u << 16)   /* bits 17:16 SAM=1 (incremented)       */
#define CC_DAM           (3u << 18)   /* bits 19:18 DAM=3 (UBS_DS_AM)         */
#define CC_PERID         (0u << 24)   /* bits 30:24 PERID=0                   */

/* XDMAC_CC0 = 0x000D0051 (cited p518-p519, p451-p452) */
#define CC0_VAL (CC_TYPE | CC_MBSIZE | CC_DSYNC | CC_SWREQ | CC_CSIZE | \
                 CC_DWIDTH | CC_SIF | CC_DIF | CC_SAM | CC_DAM | CC_PERID)

#define GE_EN0           (1u << 0)

/* Data stride: destination data stride = -1 (0xFFFF), source data stride = 0 */
#define DDS_MSP_M1       0xFFFFu
#define CDS_MSP0_VAL     ((DDS_MSP_M1 << 16) | 0u)

void mcu_task(void)
{
    /* 1. Source address 0x20400000 (p51, p461-p462) */
    *(volatile unsigned int *)XDMAC_CSA0 = SRC_ADDR;

    /* 2. Destination peripheral address 0x40018034 (task, p461-p462) */
    *(volatile unsigned int *)XDMAC_CDA0 = DST_ADDR;

    /* 3. Microblock length = 16 bytes (p451-p452) */
    *(volatile unsigned int *)XDMAC_CUBC0 = 16u;

    /* 4. Channel configuration (p518-p519) */
    *(volatile unsigned int *)XDMAC_CC0 = CC0_VAL;

    /* 5. Disable linked list (p451-p452) */
    *(volatile unsigned int *)XDMAC_CNDC0 = 0u;

    /* 6. Single block: clear block count (p451-p452) */
    *(volatile unsigned int *)XDMAC_CBC0 = 0u;

    /* 7. Erratum workaround: destination data stride -1, source stride 0 (p14, p520-p522) */
    *(volatile unsigned int *)XDMAC_CDS_MSP0 = CDS_MSP0_VAL;

    /* 8. Disable source microblock stride (p451-p452, p520-p522) */
    *(volatile unsigned int *)XDMAC_CSUS0 = 0u;

    /* 9. Disable destination microblock stride (p451-p452, p520-p522) */
    *(volatile unsigned int *)XDMAC_CDUS0 = 0u;

    /* 10. Enable channel 0 (p451-p452) */
    *(volatile unsigned int *)XDMAC_GE = GE_EN0;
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
