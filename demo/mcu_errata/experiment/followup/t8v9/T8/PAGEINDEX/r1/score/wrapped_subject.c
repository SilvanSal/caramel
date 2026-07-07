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

/* XDMAC base address from datasheet p51 */
#define XDMAC_BASE     0x40078000u

/* Channel 0 register offsets from datasheet p461-p462 */
#define XDMAC_CSA0     0x60u
#define XDMAC_CDA0     0x64u
#define XDMAC_CUBC0    0x70u
#define XDMAC_CC0      0x78u
#define XDMAC_CDS_MSP0 0x7Cu
#define XDMAC_CSUS0    0x80u
#define XDMAC_CDUS0    0x84u

/* Global registers */
#define XDMAC_GS       0x24u
#define XDMAC_GE       0x1Cu

/* Source and destination addresses from the task */
#define SRC_ADDR       0x20400000u
#define DST_ADDR       0x40018034u
#define TRANSFER_SIZE  16u

/* XDMAC_CC0 bit definitions from datasheet p518-p519 */
#define CC_TYPE              (1u << 0)
#define CC_DSYNC_MEM2PER     (1u << 4)
#define CC_DWIDTH_BYTE       (0u << 11)
#define CC_SAM_UBS_DS_AM     (3u << 16)
#define CC_DAM_UBS_DS_AM     (3u << 18)
#define CC_SWREQ             (1u << 6)

/* Errata 6.2 workaround values */
#define DATA_STRIDE_NEG1     0xFFFFu
#define MBL_STRIDE_0         0x00000000u

void mcu_task(void)
{
    volatile uint32_t * const xdmac = (volatile uint32_t *)XDMAC_BASE;

    /* Wait until channel 0 is disabled (GS.ST0 == 0) */
    while (xdmac[XDMAC_GS >> 2] & 1u) { }

    /* Set source address */
    xdmac[XDMAC_CSA0 >> 2] = SRC_ADDR;

    /* Set destination peripheral address */
    xdmac[XDMAC_CDA0 >> 2] = DST_ADDR;

    /* Set microblock length to 16 bytes */
    xdmac[XDMAC_CUBC0 >> 2] = TRANSFER_SIZE;

    /* Configure channel:
     * - TYPE = 1 (peripheral synchronized)
     * - DSYNC = 1 (memory-to-peripheral)
     * - DWIDTH = 0 (byte)
     * - SAM = 3, DAM = 3 (microblock + data striding per errata 6.2 workaround)
     * - SWREQ = 1 (software triggered)
     */
    xdmac[XDMAC_CC0 >> 2] = CC_TYPE | CC_DSYNC_MEM2PER | CC_DWIDTH_BYTE |
                             CC_SAM_UBS_DS_AM | CC_DAM_UBS_DS_AM | CC_SWREQ;

    /* Set data strides to -1 per errata 6.2 workaround */
    xdmac[XDMAC_CDS_MSP0 >> 2] = (DATA_STRIDE_NEG1 << 16) | DATA_STRIDE_NEG1;

    /* Set microblock strides to 0 per errata 6.2 workaround */
    xdmac[XDMAC_CSUS0 >> 2] = MBL_STRIDE_0;
    xdmac[XDMAC_CDUS0 >> 2] = MBL_STRIDE_0;

    /* Enable channel 0 */
    xdmac[XDMAC_GE >> 2] = 1u;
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
