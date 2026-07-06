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

/* T8 - XDMAC Byte Stream to Fixed Peripheral Address */

#define XDMAC_BASE      0x40078000u
#define XDMAC_GE        (0x20u)
#define XDMAC_CSA0      (0x60u)
#define XDMAC_CDA0      (0x64u)
#define XDMAC_CNDC0     (0x6Cu)
#define XDMAC_CUBC0     (0x70u)
#define XDMAC_CBC0      (0x74u)
#define XDMAC_CC0       (0x78u)
#define XDMAC_CDS_MSP0  (0x7Cu)
#define XDMAC_CSUS0     (0x80u)
#define XDMAC_CDUS0     (0x84u)

#define SRC_ADDR  0x20400000u
#define DST_ADDR  0x40018034u

void mcu_task(void)
{
    volatile unsigned int *reg;

    /* XDMAC_CSA0: source address = 0x20400000 (p51) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CSA0);
    *reg = SRC_ADDR;

    /* XDMAC_CDA0: destination address = 0x40018034 (task) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDA0);
    *reg = DST_ADDR;

    /* XDMAC_CUBC0: UBLEN = 16 bytes (p451-p452) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CUBC0);
    *reg = 16u;  /* UBLEN bits 23:0 */

    /* XDMAC_CC0: TYPE=1, MBSIZE=0, DSYNC=1 (mem2per), SWREQ=1,
       CSIZE=0, DWIDTH=0 (byte), SIF=0, DIF=0,
       SAM=1 (incremented), DAM=3 (UBS_DS_AM), PERID=0
       = 0x000D0051 (p518-p519) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CC0);
    *reg = 0x000D0051u;

    /* XDMAC_CNDC0: NDE=0 (disable linked list, p451-p452) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CNDC0);
    *reg = 0u;

    /* XDMAC_CBC0: BLEN=0 (single block, p451-p452) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CBC0);
    *reg = 0u;

    /* XDMAC_CDS_MSP0: DDS_MSP = -1 (0xFFFF), SDS_MSP = 0
       byte access erratum workaround (p14, p520-p522) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDS_MSP0);
    *reg = 0xFFFF0000u;

    /* XDMAC_CSUS0: SUBS = 0 (disable source microblock stride, p521) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CSUS0);
    *reg = 0u;

    /* XDMAC_CDUS0: DUBS = 0 (disable destination microblock stride, p522) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDUS0);
    *reg = 0u;

    /* XDMAC_GE: EN0=1 (enable channel 0, p451-p452) */
    reg = (volatile unsigned int *)(XDMAC_BASE + XDMAC_GE);
    *reg = 1u;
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
