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

/* Assumption: XDMAC peripheral base address = 0x40078000 */
#define XDMAC_BASE 0x40078000u

/* XDMAC register offsets (channel 0), p461-p462 */
#define XDMAC_GE_OFFSET      0x00u   /* Global Enable */
#define XDMAC_CSA0_OFFSET    0x60u   /* Channel 0 Source Address */
#define XDMAC_CDA0_OFFSET    0x64u   /* Channel 0 Destination Address */
#define XDMAC_CUBC0_OFFSET   0x70u   /* Channel 0 User Block Control */
#define XDMAC_CC0_OFFSET     0x78u   /* Channel 0 Configuration */
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu   /* Channel 0 Data Stride */
#define XDMAC_CSUS0_OFFSET   0x80u   /* Channel 0 Source Microblock Stride */
#define XDMAC_CDUS0_OFFSET   0x84u   /* Channel 0 Destination Microblock Stride */

/* XDMAC_GE field (p452): ENx channel enable bit for channel 0 */
#define XDMAC_GE_EN0 (1u << 0)

/* XDMAC_CC fields (p518-p519) */
#define CC_SAM_MICROBLOCKPLUSDATASTRIDE (3u << 0)  /* SAM[1:0] = 3 */
#define CC_DAM_MICROBLOCK_STRIDE        (2u << 2)  /* DAM[1:0] = 2 */
#define CC_DWIDTH_BYTE                  (0u << 8)  /* DWIDTH[1:0] = 0 */
#define CC_DSYNC_MEM2PER                (1u << 11) /* DSYNC = 1 */
#define CC_TYPE_SYNCHRONIZED            (1u << 23) /* TYPE = 1 */

#define UBLEN_16BYTES 16u  /* 16-byte transfer */

/* Data strides (p520-p522) */
/* Source data stride: -1 in two's complement 16-bit → 0xFFFF */
#define SOURCE_DATA_STRIDE 0xFFFFu
/* Destination data stride: 0 */
#define DEST_DATA_STRIDE 0u

/* Microblock strides (p520-p522) */
/* Source microblock stride: 0 */
#define SOURCE_MICROBLOCK_STRIDE 0u
/* Destination microblock stride: 0 */
#define DEST_MICROBLOCK_STRIDE 0u

/* Helper to compute 8-bit two's complement value */
#define DSTRIDE_U16(val) ((unsigned short)(val))

void mcu_task(void) {
    volatile unsigned int *xdmac = (volatile unsigned int *)XDMAC_BASE;

    /* Source address (SRAM): 0x20400000 */
    xdmac[XDMAC_CSA0_OFFSET / 4u] = 0x20400000u;

    /* Destination peripheral fixed address: 0x40018034 */
    xdmac[XDMAC_CDA0_OFFSET / 4u] = 0x40018034u;

    /* Microblock length: 16 bytes */
    xdmac[XDMAC_CUBC0_OFFSET / 4u] = UBLEN_16BYTES;

    /* Configure channel 0:
     * - Source addressing: microblock-plus-data stride (to work around fixed-address bug via stride -1, p14)
     * - Destination addressing: microblock stride (stride 0 gives fixed behaviour, p518)
     * - Data width: byte
     * - DSYNC: memory-to-peripheral
     * - TYPE: synchronized transfer
     */
    xdmac[XDMAC_CC0_OFFSET / 4u] =
        CC_SAM_MICROBLOCKPLUSDATASTRIDE |
        CC_DAM_MICROBLOCK_STRIDE |
        CC_DWIDTH_BYTE |
        CC_DSYNC_MEM2PER |
        CC_TYPE_SYNCHRONIZED;

    /* Data stride: source stride = -1, destination stride = 0 */
    xdmac[XDMAC_CDS_MSP0_OFFSET / 4u] =
        (DSTRIDE_U16(DEST_DATA_STRIDE) << 16) |
        (DSTRIDE_U16(SOURCE_DATA_STRIDE) & 0xFFFFu);

    /* Microblock strides: source = 0, destination = 0 */
    xdmac[XDMAC_CSUS0_OFFSET / 4u] = SOURCE_MICROBLOCK_STRIDE;
    xdmac[XDMAC_CDUS0_OFFSET / 4u] = DEST_MICROBLOCK_STRIDE;

    /* Enable channel 0 */
    xdmac[XDMAC_GE_OFFSET / 4u] = XDMAC_GE_EN0;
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
