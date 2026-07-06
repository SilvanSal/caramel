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

// -----------------------------------------------------------------------------
// MMIO base addresses (from memory map: p51)
// -----------------------------------------------------------------------------
#define SRAM_BASE       0x20400000u
#define DST_REG         0x40018034u   // 8-bit peripheral register (TWIHS0 space example)
#define XDMAC_BASE      0x40078000u   // *** ASSUMPTION: XDMAC peripheral base address not provided in context; using standard SAM E70 mapping ***

// -----------------------------------------------------------------------------
// XDMAC register offsets (channel 0, p461-p462)
// -----------------------------------------------------------------------------
#define XDMAC_GE_OFFSET     0x00u   // Global enable register
#define XDMAC_CSA0_OFFSET   0x60u   // Channel 0 Source Address
#define XDMAC_CDA0_OFFSET   0x64u   // Channel 0 Destination Address
#define XDMAC_CUBC0_OFFSET  0x70u   // Channel 0 Microblock Control
#define XDMAC_CC0_OFFSET    0x78u   // Channel 0 Channel Configuration
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu // Channel 0 Data Stride Memory Set Pattern
#define XDMAC_CSUS0_OFFSET  0x80u   // Channel 0 Source Microblock Stride
#define XDMAC_CDUS0_OFFSET  0x84u   // Channel 0 Destination Microblock Stride

// -----------------------------------------------------------------------------
// XDMAC_GE register fields (p451)
// -----------------------------------------------------------------------------
#define XDMAC_GE_EN0_MASK   (1u << 0)  // Channel 0 enable

// -----------------------------------------------------------------------------
// XDMAC_CC register fields (p518-p519)
// -----------------------------------------------------------------------------
#define XDMAC_CC_TYPE_POS   11u
#define XDMAC_CC_DSYNC_POS  16u
#define XDMAC_CC_DAM_POS    14u
#define XDMAC_CC_SAM_POS    12u
#define XDMAC_CC_DWIDTH_POS 0u

// TYPE=1 (synchronized transfer)
#define XDMAC_CC_TYPE_SYNC  (1u << XDMAC_CC_TYPE_POS)
// DSYNC=1 (memory-to-peripheral)
#define XDMAC_CC_DSYNC_M2P  (1u << XDMAC_CC_DSYNC_POS)
// DAM=3, SAM=3 (microblock-plus-data stride) for fixed-addr workaround (p14)
#define XDMAC_CC_DAM_MBDSTRIDE (3u << XDMAC_CC_DAM_POS)
#define XDMAC_CC_SAM_MBDSTRIDE (3u << XDMAC_CC_SAM_POS)
// DWIDTH=0 (byte)  (p518)
#define XDMAC_CC_DWIDTH_BYTE (0u << XDMAC_CC_DWIDTH_POS)

// -----------------------------------------------------------------------------
// Workaround field values (strides, etc.)
// -----------------------------------------------------------------------------
// CDS_MSP0: data stride for byte fixed destination: -1 in two's complement (16-bit)
// Destination data stride (bits 31:16) = -1 (0xFFFF) to cancel destination increment
// Source data stride (bits 15:0) = 0 (increment by 1 each byte)
#define CDS_MSP0_DST_STRIDE (-1 & 0xFFFF)  // 0xFFFF
#define CDS_MSP0_SRC_STRIDE 0
#define CDS_MSP0_VAL ((CDS_MSP0_DST_STRIDE << 16) | CDS_MSP0_SRC_STRIDE)

// CSUS0 (source microblock stride): 0 (required, no microblock striding for src)
// CDUS0 (dest microblock stride): 0 (required, microblock stride handled by data stride)
#define CSUS0_VAL 0
#define CDUS0_VAL 0

// -----------------------------------------------------------------------------
// Transfer size
// -----------------------------------------------------------------------------
#define TRANSFER_BYTE_COUNT 16
// UBLEN: number of microblocks - 1. One microblock of 16 bytes: UBLEN = 0
#define CUBC0_UBLEN 0

void mcu_task(void)
{
    // Volatile pointers to XDMAC registers
    volatile uint32_t * const xdmac_ge      = (volatile uint32_t *)(XDMAC_BASE + XDMAC_GE_OFFSET);
    volatile uint32_t * const xdmac_csa0    = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CSA0_OFFSET);
    volatile uint32_t * const xdmac_cda0    = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CDA0_OFFSET);
    volatile uint32_t * const xdmac_cubc0   = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CUBC0_OFFSET);
    volatile uint32_t * const xdmac_cc0     = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CC0_OFFSET);
    volatile uint32_t * const xdmac_cds_msp0= (volatile uint32_t *)(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET);
    volatile uint32_t * const xdmac_csus0   = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CSUS0_OFFSET);
    volatile uint32_t * const xdmac_cdus0   = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CDUS0_OFFSET);

    // -------------------------------------------------------------------------
    // 1. Program Channel 0 registers according to single-block transfer sequence
    //    (p451-p452) while channel is disabled.
    // -------------------------------------------------------------------------

    // Source address: SRAM base
    *xdmac_csa0 = SRAM_BASE;

    // Destination address: fixed 8-bit peripheral register
    *xdmac_cda0 = DST_REG;

    // Microblock control: UBLEN = 0 (1 microblock), rest reserved (0)
    *xdmac_cubc0 = CUBC0_UBLEN;  // 16 bytes in microblock, see CC0.SAM/DAM/DSYNC logic

    // Channel Configuration:
    //   TYPE = 1 (synchronized transfer)                [p519]
    //   DSYNC = 1 (memory-to-peripheral)                [p519]
    //   DAM = 3, SAM = 3 (microblock+data stride)       [workaround p14]
    //   DWIDTH = 0 (byte)                                 [p518]
    //   (all other fields 0)
    uint32_t cc0_val = XDMAC_CC_TYPE_SYNC
                     | XDMAC_CC_DSYNC_M2P
                     | XDMAC_CC_DAM_MBDSTRIDE
                     | XDMAC_CC_SAM_MBDSTRIDE
                     | XDMAC_CC_DWIDTH_BYTE;
    *xdmac_cc0 = cc0_val;

    // Data Stride Configuration:
    //   Source data stride = 0   (bytes increment by 1, not used because SAM=3 overrides?)
    //   Destination data stride = -1 (0xFFFF) to keep destination address fixed
    *xdmac_cds_msp0 = CDS_MSP0_VAL;

    // Source/Destination Microblock Stride: both 0 (striding disabled except data stride)
    *xdmac_csus0 = CSUS0_VAL;
    *xdmac_cdus0 = CDUS0_VAL;

    //   CNDC0 not written (reset value 0, required)
    //   CBC0 not written (reset value 0, required)

    // -------------------------------------------------------------------------
    // 2. Enable Channel 0 by setting EN0 in XDMAC_GE (p451)
    //    This initiates the transfer.
    // -------------------------------------------------------------------------
    *xdmac_ge = XDMAC_GE_EN0_MASK;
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
