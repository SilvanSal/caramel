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

// Base addresses (assumption: XDMAC base = 0x40078000, common SAM E70 value not in context)
#define XDMAC_BASE         0x40078000u
#define DST_PERIPH_ADDR    0x40018034u  // inside TWIHS0 region per memory map
#define SRC_SRAM_ADDR      0x20400000u

// XDMAC register offsets (page 461–462)
#define XDMAC_GE_OFFSET     0x20u
#define XDMAC_CSA0_OFFSET   0x60u
#define XDMAC_CDA0_OFFSET   0x64u
#define XDMAC_CUBC0_OFFSET  0x70u
#define XDMAC_CC0_OFFSET    0x78u
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu
#define XDMAC_CSUS0_OFFSET  0x80u
#define XDMAC_CDUS0_OFFSET  0x84u
#define XDMAC_CIE0_OFFSET   0x88u  // not used, just for completeness
#define XDMAC_GSWF_OFFSET   0x2Cu  // global software flush

// Global channel enable register: bit 0 corresponds to channel 0
#define XDMAC_GE_CH0_EN     (1u << 0)

// XDMAC_CC fields (page 518–519)
#define CC_TYPE_SYNC        (1u << 0)   // TYPE = 1: synchronized transfer
#define CC_DSYNC_MEM2PER    (1u << 24)  // DSYNC = 1: memory-to-peripheral
#define CC_DWIDTH_BYTE      0u          // DWIDTH = 0: byte

// Addressing mode fields – 2-bit fields in CC
#define CC_DAM_POS          16u
#define CC_SAM_POS          18u
#define CC_DAM_MICROBLK_STRIDE   (2u << CC_DAM_POS)
#define CC_SAM_MICROBLK_PLUS_DSTRIDE (3u << CC_SAM_POS)

// XDMAC_CDS_MSP: data striding register (page 520–522)
// When MEMSET=0 (default), bits 31:16 = destination data stride, bits 15:0 = source data stride
#define CDS_MSP_DST_STRIDE_POS  16u
#define CDS_MSP_SRC_STRIDE_POS  0u

// Two's complement microblock stride values
// Destination microblock stride = 0 (no change between microblocks)
#define MICROBLK_STRIDE_DST  0u
// Source microblock stride = -1 (two's complement 0xFFFFFFFF)
#define MICROBLK_STRIDE_SRC  ((uint16_t)(-1))

// Workaround for fixed-destination erratum (page 14):
// Microblock+data-stride mode with microblock stride 0 and data stride -1
// keeps destination address constant while streaming source bytes.
// Destination: microblock stride addressing, data stride = -1
// Source: microblock+data stride addressing, data stride = -1, microblock stride = -1
// This effectively prevents the destination increment.

// Transfer length: 16 bytes, in microblock length (UBLEN)
#define TRANSFER_BYTE_COUNT  16u

void mcu_task(void)
{
    volatile uint32_t * const xdmac = (volatile uint32_t *)XDMAC_BASE;

    // 1. Configure source address (CSAx) – page 459, 461
    xdmac[XDMAC_CSA0_OFFSET / 4] = SRC_SRAM_ADDR;

    // 2. Configure destination address (CDAx) – page 460, 464
    xdmac[XDMAC_CDA0_OFFSET / 4] = DST_PERIPH_ADDR;

    // 3. Configure channel control (CC0)
    //    DSYNC = memory-to-peripheral, TYPE = synchronized transfer, DWIDTH = byte
    //    DAM = microblock stride addressing (2), SAM = microblock+data stride (3)
    uint32_t cc_val = CC_TYPE_SYNC
                    | CC_DSYNC_MEM2PER
                    | CC_DWIDTH_BYTE
                    | CC_DAM_MICROBLK_STRIDE
                    | CC_SAM_MICROBLK_PLUS_DSTRIDE;
    xdmac[XDMAC_CC0_OFFSET / 4] = cc_val;

    // 4. Program data stride register (CDS_MSP0)
    //    Destination data stride = -1 (two's complement: 0xFFFF)
    //    Source data stride      = -1 (two's complement: 0xFFFF)
    //    This makes both addresses stride backwards by 1 after each data chunk,
    //    undoing the implicit increment caused by microblock addressing in the
    //    presence of the erratum described on page 14.
    uint32_t dstride = (uint32_t)((uint16_t)(-1)) << CDS_MSP_DST_STRIDE_POS;
    uint32_t sstride = (uint32_t)((uint16_t)(-1)) << CDS_MSP_SRC_STRIDE_POS;
    xdmac[XDMAC_CDS_MSP0_OFFSET / 4] = dstride | sstride;

    // 5. Program source microblock stride (CSUS0)
    //    Source microblock stride = -1 (two's complement 0xFFFFFFFF)
    xdmac[XDMAC_CSUS0_OFFSET / 4] = MICROBLK_STRIDE_SRC;

    // 6. Program destination microblock stride (CDUS0)
    //    Destination microblock stride = 0 (no change between microblocks)
    xdmac[XDMAC_CDUS0_OFFSET / 4] = MICROBLK_STRIDE_DST;

    // 7. Configure block length: CUBC0.UBLEN = number of microblocks
    //    Since each microblock transfers one byte (DWIDTH=byte),
    //    UBLEN = 16 for 16 bytes. (page 469)
    xdmac[XDMAC_CUBC0_OFFSET / 4] = TRANSFER_BYTE_COUNT;

    // 8. Flush / enable channel (page 452):
    //    Write 0x02 to XDMAC_GSWF to issue software flush for channel 0 (if needed),
    //    then set ENx in XDMAC_GE.
    //    Bit positions in GSWF: CHID[3:0] = channel number, SWREQ = 1 << 7
    //    Channel 0 flush: (0 << 0) | (1 << 7) = 0x82?  Documentation says
    //    write CHID with channel number and set SWREQ to flush.
    //    We only need to enable; optional flush skipped for minimalism.
    xdmac[XDMAC_GE_OFFSET / 4] = XDMAC_GE_CH0_EN;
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
