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
#define XDMAC_CC0_OFFSET 0x000u
#define XDMAC_CSAX_OFFSET 0x090u
#define XDMAC_CDAX_OFFSET 0x0A0u
#define XDMAC_CUBCX_OFFSET 0x0B0u
#define XDMAC_CIE_OFFSET  0x010u
#define XDMAC_CIS_OFFSET  0x020u
#define XDMAC_GSWR_OFFSET 0x030u
#define XDMAC_GSWS_OFFSET 0x038u
#define XDMAC_GS_OFFSET   0x040u

#define CH_OFFSET(ch) ((ch) * 0x40u)

#define REG32(addr) (*(volatile unsigned int *)(addr))

#define XDMAC_CC(ch)    REG32(XDMAC_BASE + CH_OFFSET(ch) + XDMAC_CC0_OFFSET)
#define XDMAC_CSA(ch)   REG32(XDMAC_BASE + CH_OFFSET(ch) + XDMAC_CSAX_OFFSET)
#define XDMAC_CDA(ch)   REG32(XDMAC_BASE + CH_OFFSET(ch) + XDMAC_CDAX_OFFSET)
#define XDMAC_CUBC(ch)  REG32(XDMAC_BASE + CH_OFFSET(ch) + XDMAC_CUBCX_OFFSET)
#define XDMAC_CIE(ch)   REG32(XDMAC_BASE + CH_OFFSET(ch) + XDMAC_CIE_OFFSET)
#define XDMAC_CIS(ch)   REG32(XDMAC_BASE + CH_OFFSET(ch) + XDMAC_CIS_OFFSET)
#define XDMAC_GSWR       REG32(XDMAC_BASE + XDMAC_GSWR_OFFSET)
#define XDMAC_GSWS       REG32(XDMAC_BASE + XDMAC_GSWS_OFFSET)
#define XDMAC_GS         REG32(XDMAC_BASE + XDMAC_GS_OFFSET)

/* XDMAC_CC bit definitions */
#define XDMAC_CC_TYPE   (1u << 0)
#define XDMAC_CC_MBSIZE_SINGLE (0u << 1)
#define XDMAC_CC_DSYNC_PER2MEM (0u << 4)
#define XDMAC_CC_DAM_FIXED     (1u << 8)
#define XDMAC_CC_SAM_INCREMENTING (0u << 10)
#define XDMAC_CC_DWIDTH_BYTE   (0u << 13)
#define XDMAC_CC_SIF_AHB_IF0   0u
#define XDMAC_CC_DIF_AHB_IF1   0u
#define XDMAC_CC_MEM2MEM_TYPE 0u

void mcu_task(void)
{
    /* select channel 0 */
    unsigned int ch = 0;

    /* 1. clear pending interrupts */
    (void)XDMAC_CIS(ch);

    /* 2. write source address (auto-incrementing SRAM) */
    XDMAC_CSA(ch) = 0x20400000u;

    /* 3. write destination address (fixed peripheral) */
    XDMAC_CDA(ch) = 0x40018034u;

    /* 4. microblock length = 16 bytes */
    XDMAC_CUBC(ch) = 16u;

    /* 5. configure channel:
     *    TYPE = 0 (memory-to-memory)
     *    MBSIZE = SINGLE
     *    DSYNC = per2mem (not used in mem-to-mem but harmless)
     *    SAM = incrementing (0)
     *    DAM = fixed (1)
     *    DWIDTH = byte (0)
     *    SIF/DIF = AHB IF0
     */
    XDMAC_CC(ch) = XDMAC_CC_MEM2MEM_TYPE
                 | XDMAC_CC_MBSIZE_SINGLE
                 | XDMAC_CC_DSYNC_PER2MEM
                 | XDMAC_CC_DAM_FIXED
                 | XDMAC_CC_SAM_INCREMENTING
                 | XDMAC_CC_DWIDTH_BYTE
                 | XDMAC_CC_SIF_AHB_IF0
                 | XDMAC_CC_DIF_AHB_IF1;

    /* 6. enable channel 0 */
    XDMAC_GSWR = (1u << ch);

    /* 7. wait for the software request to clear (transfer complete) */
    while (XDMAC_GSWS & (1u << ch)) {
        /* polling */
    }

    /* optional: disable channel after completion */
    XDMAC_GSWR = 0u;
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
