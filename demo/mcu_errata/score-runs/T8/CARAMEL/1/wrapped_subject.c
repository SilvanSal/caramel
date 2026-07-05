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

// Assumption: XDMAC peripheral base address is 0x40078000.
// This value is not provided in the bound claims. It is assumed based on typical
// SAM E70 memory maps where XDMAC resides at this offset.
#define XDMAC_BASE      0x40078000u

// Source and destination addresses
#define SRAM_SRC_ADDR   0x20400000u
#define PERIPH_DST_ADDR 0x40018034u

// XDMAC register offsets for channel 0 (from p461-p462)
#define XDMAC_GE_OFFSET      0x0000u
#define XDMAC_CC0_OFFSET     0x0078u
#define XDMAC_CSA0_OFFSET    0x0060u
#define XDMAC_CDA0_OFFSET    0x0064u
#define XDMAC_CUBC0_OFFSET   0x0070u
#define XDMAC_CDS_MSP0_OFFSET 0x007Cu
#define XDMAC_CSUS0_OFFSET   0x0080u
#define XDMAC_CDUS0_OFFSET   0x0084u

// XDMAC_GE bit (p451-452)
#define XDMAC_GE_EN0  (1u << 0)

// XDMAC_CC field definitions (p518-p519)
#define XDMAC_CC_TYPE_SYNC   (1u << 0)  // Synchronized transfer
#define XDMAC_CC_DSYNC_MEM2PERIPH  (1u << 24) // Memory to Peripheral
#define XDMAC_CC_DWIDTH_BYTE (0u << 3)  // Byte data width
// DAM/SAM: value 3 is microblock+data stride
#define XDMAC_CC_DAM_UBS_DATA_STRIDE (3u << 16)
#define XDMAC_CC_SAM_UBS_DATA_STRIDE (3u << 18)

// Microblock and data stride registers (p520-p522)
// To work around fixed-address increment erratum (p14): set microblock stride = 0, data stride = -1
// Destination data stride in CDS_MSP[31:16] = 0xFFFF (-1 for byte transfers)
// Source data stride in CDS_MSP[15:0] = 0x0001 (increment by 1)
#define DST_DATA_STRIDE_BYTE_NEG1 0xFFFF0000u
#define SRC_DATA_STRIDE_BYTE_POS1 0x00000001u
#define MICROBLOCK_STRIDE_ZERO 0x00000000u

void mcu_task(void) {
    volatile uint32_t * const xdmac = (volatile uint32_t *)XDMAC_BASE;

    // 1. Set Source Address (CSA0)
    xdmac[XDMAC_CSA0_OFFSET / 4] = SRAM_SRC_ADDR;

    // 2. Set Destination Address (CDA0)
    xdmac[XDMAC_CDA0_OFFSET / 4] = PERIPH_DST_ADDR;

    // 3. Set Microblock Length (UBLEN) in CUBC0
    // Total transfer is 16 bytes. In single block mode, UBLEN = 16.
    xdmac[XDMAC_CUBC0_OFFSET / 4] = 16u;

    // 4. Clear optional registers: CNDC0 is not explicitly offset in claims but is listed in text p451-452.
    // We do not have its offset, so we skip writing it; claims indicate clearing it when striding is disabled,
    // but here striding is enabled. Also CBC0, CDS_MSP0, CSUS0, CDUS0 are configured explicitly below.

    // 5. Configure Stride Registers for erratum workaround (p14)
    // Destination is fixed. Use DAM = Microblock+Data Stride with microblock stride 0,
    // destination data stride = -1 to keep destination address unchanged.
    xdmac[XDMAC_CDS_MSP0_OFFSET / 4] = DST_DATA_STRIDE_BYTE_NEG1 | SRC_DATA_STRIDE_BYTE_POS1;
    // Microblock strides set to 0
    xdmac[XDMAC_CSUS0_OFFSET / 4] = MICROBLOCK_STRIDE_ZERO;
    xdmac[XDMAC_CDUS0_OFFSET / 4] = MICROBLOCK_STRIDE_ZERO;

    // 6. Configure Channel Control Register (CC0)
    uint32_t cc0_val = XDMAC_CC_TYPE_SYNC
                     | XDMAC_CC_DSYNC_MEM2PERIPH
                     | XDMAC_CC_DWIDTH_BYTE
                     | XDMAC_CC_DAM_UBS_DATA_STRIDE
                     | XDMAC_CC_SAM_UBS_DATA_STRIDE;
    xdmac[XDMAC_CC0_OFFSET / 4] = cc0_val;

    // 7. Enable the channel (p451-452)
    xdmac[XDMAC_GE_OFFSET / 4] = XDMAC_GE_EN0;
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
