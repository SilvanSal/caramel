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

// XDMAC peripheral base
#define XDMAC_BASE         0x40078000u
// XDMAC register offsets
#define XDMAC_GE_OFFSET    0x0020u
#define XDMAC_CSA0_OFFSET  0x0060u
#define XDMAC_CDA0_OFFSET  0x0064u
#define XDMAC_CNDC0_OFFSET 0x006Cu
#define XDMAC_CUBC0_OFFSET 0x0070u
#define XDMAC_CBC0_OFFSET  0x0074u
#define XDMAC_CC0_OFFSET   0x0078u
#define XDMAC_CDS_MSP0_OFFSET 0x007Cu
#define XDMAC_CSUS0_OFFSET 0x0080u
#define XDMAC_CDUS0_OFFSET 0x0084u

// MMIO access macro
#define XDMAC_REG(offset)  (*(volatile unsigned int*)(XDMAC_BASE + (offset)))

void mcu_task(void)
{
    // 1. Write XDMAC_CSA0 with source address 0x20400000
    //    cite: p51, p461-p462
    XDMAC_REG(XDMAC_CSA0_OFFSET) = 0x20400000u;

    // 2. Write XDMAC_CDA0 with destination address 0x40018034
    //    cite: task, p461-p462
    XDMAC_REG(XDMAC_CDA0_OFFSET) = 0x40018034u;

    // 3. Write XDMAC_CUBC0 with UBLEN = 16 (0x10)
    //    cite: p451-p452, p461-p462
    XDMAC_REG(XDMAC_CUBC0_OFFSET) = 0x00000010u;

    // 4. Write XDMAC_CC0 with 0x000D0051:
    //    TYPE=1 (PER_TRAN), MBSIZE=0 (SINGLE), DSYNC=1 (MEM2PER),
    //    SWREQ=1 (SWR_CONNECTED), CSIZE=0 (CHK_1), DWIDTH=0 (BYTE),
    //    SIF=0, DIF=0, SAM=1 (INCREMENTED_AM), DAM=3 (UBS_DS_AM),
    //    PERID=0
    //    cite: p451-p452, p461-p462, p518-p519
    XDMAC_REG(XDMAC_CC0_OFFSET) = 0x000D0051u;

    // 5. Clear XDMAC_CNDC0 to disable linked list
    //    cite: p451-p452, p461-p462
    XDMAC_REG(XDMAC_CNDC0_OFFSET) = 0x00000000u;

    // 6. Clear XDMAC_CBC0 to indicate single block
    //    cite: p451-p452, p461-p462
    XDMAC_REG(XDMAC_CBC0_OFFSET) = 0x00000000u;

    // 7. Write XDMAC_CDS_MSP0 with DDS_MSP = -1 (0xFFFF), SDS_MSP = 0
    //    This is the erratum workaround for byte fixed-address transfers.
    //    cite: p14, p451-p452, p461-p462, p520-p522
    XDMAC_REG(XDMAC_CDS_MSP0_OFFSET) = 0xFFFF0000u;

    // 8. Clear XDMAC_CSUS0 (source microblock stride)
    //    cite: p451-p452, p461-p462, p520-p522
    XDMAC_REG(XDMAC_CSUS0_OFFSET) = 0x00000000u;

    // 9. Clear XDMAC_CDUS0 (destination microblock stride)
    //    cite: p451-p452, p461-p462, p520-p522
    XDMAC_REG(XDMAC_CDUS0_OFFSET) = 0x00000000u;

    // 10. Write XDMAC_GE with EN0=1 to enable channel 0
    //    cite: p451-p452
    XDMAC_REG(XDMAC_GE_OFFSET) = 0x00000001u;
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
