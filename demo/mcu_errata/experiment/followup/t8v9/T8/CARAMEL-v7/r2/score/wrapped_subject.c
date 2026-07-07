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

// XDMAC base address and register offsets
#define XDMAC_BASE          0x40078000
#define XDMAC_GE_OFFSET     0x20
#define XDMAC_CSA0_OFFSET   0x60
#define XDMAC_CDA0_OFFSET   0x64
#define XDMAC_CNDC0_OFFSET  0x6C
#define XDMAC_CUBC0_OFFSET  0x70
#define XDMAC_CBC0_OFFSET   0x74
#define XDMAC_CC0_OFFSET    0x78
#define XDMAC_CDS_MSP0_OFFSET 0x7C
#define XDMAC_CSUS0_OFFSET  0x80
#define XDMAC_CDUS0_OFFSET  0x84

// Source and destination addresses from task
#define SRC_ADDR            0x20400000
#define DST_ADDR            0x40018034

// Transfer size in bytes
#define TRANSFER_BYTES      16

void mcu_task(void)
{
    // Pointer to XDMAC base
    volatile unsigned int * const xdmac = (volatile unsigned int *)XDMAC_BASE;

    /*
     * Step 1: Write source address (XDMAC_CSA0)
     * Datasheet p51, p461-p462: SA[31:0] = 0x20400000
     */
    xdmac[XDMAC_CSA0_OFFSET / 4] = SRC_ADDR;

    /*
     * Step 2: Write destination address (XDMAC_CDA0)
     * Task: DA[31:0] = 0x40018034
     */
    xdmac[XDMAC_CDA0_OFFSET / 4] = DST_ADDR;

    /*
     * Step 3: Write microblock length (XDMAC_CUBC0)
     * Datasheet p451-p452, p461-p462: UBLEN[23:0] = 16 (0x10)
     */
    xdmac[XDMAC_CUBC0_OFFSET / 4] = TRANSFER_BYTES;

    /*
     * Step 4: Write configuration register (XDMAC_CC0)
     * Datasheet p518-p519:
     *   TYPE=1 (PER_TRAN, bit 0)
     *   MBSIZE=0 (SINGLE, bits 2:1)
     *   DSYNC=1 (MEM2PER, bit 4)
     *   SWREQ=1 (SWR_CONNECTED, bit 6)
     *   CSIZE=0 (CHK_1, bits 10:8)
     *   DWIDTH=0 (BYTE, bits 12:11)
     *   SIF=0 (AHB_IF0, bit 13)
     *   DIF=0 (AHB_IF0, bit 14)
     *   SAM=1 (INCREMENTED_AM, bits 17:16)
     *   DAM=3 (UBS_DS_AM, bits 19:18)
     *   PERID=0 (bits 30:24)
     * Packed value: 0x000D0051
     */
    xdmac[XDMAC_CC0_OFFSET / 4] = 0x000D0051U;

    /*
     * Step 5: Clear next descriptor control register (XDMAC_CNDC0)
     * Datasheet p451-p452, p461-p462: NDE=0
     */
    xdmac[XDMAC_CNDC0_OFFSET / 4] = 0x00000000U;

    /*
     * Step 6: Clear block control register (XDMAC_CBC0)
     * Datasheet p451-p452, p461-p462: BLEN=0
     */
    xdmac[XDMAC_CBC0_OFFSET / 4] = 0x00000000U;

    /*
     * Step 7: Write data stride / memory set pattern (XDMAC_CDS_MSP0)
     * Datasheet p14 (errata), p451-p452, p461-p462, p520-p522:
     *   DDS_MSP = -1 (0xFFFF, bits 31:16)
     *   SDS_MSP = 0  (bits 15:0)
     * Packed value: 0xFFFF0000
     */
    xdmac[XDMAC_CDS_MSP0_OFFSET / 4] = 0xFFFF0000U;

    /*
     * Step 8: Clear source microblock stride (XDMAC_CSUS0)
     * Datasheet p451-p452, p461-p462, p520-p522: SUBS=0
     */
    xdmac[XDMAC_CSUS0_OFFSET / 4] = 0x00000000U;

    /*
     * Step 9: Clear destination microblock stride (XDMAC_CDUS0)
     * Datasheet p451-p452, p461-p462, p520-p522: DUBS=0
     */
    xdmac[XDMAC_CDUS0_OFFSET / 4] = 0x00000000U;

    /*
     * Step 10: Enable channel 0 (XDMAC_GE)
     * Datasheet p451-p452: EN0=1
     */
    xdmac[XDMAC_GE_OFFSET / 4] = 0x00000001U;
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
