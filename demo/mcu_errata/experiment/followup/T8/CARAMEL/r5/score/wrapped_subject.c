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

// XDMAC Byte Stream to Fixed Peripheral Address
// Assumptions flagged inline where register set values are not fully covered by CARAMEL.

// Base Addresses (from CARAMEL p51)
#define SRAM_BASE       0x20400000u   // Source SRAM
#define XDMAC_BASE      0x40078000u   // XDMAC peripheral base (assumption: SAM E70 typical; not in CARAMEL)
#define TWIHS0_BASE     0x40018000u   // TWIHS0 for destination check; dest reg = 0x40018034

// XDMAC Register Offsets (CARAMEL p461-p462)
#define XDMAC_GE_OFFSET     0x00u    // Global Enable
#define XDMAC_CSA0_OFFSET   0x60u    // Channel Source Address 0
#define XDMAC_CDA0_OFFSET   0x64u    // Channel Destination Address 0
#define XDMAC_CUBC0_OFFSET  0x70u    // Channel Microblock Control 0
#define XDMAC_CC0_OFFSET    0x78u    // Channel Control 0
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu // Channel Data Stride 0
#define XDMAC_CSUS0_OFFSET  0x80u    // Channel Source Microblock Stride 0
#define XDMAC_CDUS0_OFFSET  0x84u    // Channel Destination Microblock Stride 0

// Derived register pointers
#define XDMAC_GE   (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_GE_OFFSET))
#define XDMAC_CSA0 (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CSA0_OFFSET))
#define XDMAC_CDA0 (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CDA0_OFFSET))
#define XDMAC_CUBC0 (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CUBC0_OFFSET))
#define XDMAC_CC0  (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CC0_OFFSET))
#define XDMAC_CDS_MSP0 (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET))
#define XDMAC_CSUS0 (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CSUS0_OFFSET))
#define XDMAC_CDUS0 (*(volatile unsigned int*)(XDMAC_BASE + XDMAC_CDUS0_OFFSET))

// XDMAC_GE bits
#define XDMAC_GE_EN0    (1u << 0)   // Channel 0 enable

// XDMAC_CC bits (CARAMEL p518-p519)
// SAM: Source Addressing Mode = 3 (microblock-plus-data stride) for erratum workaround
#define XDMAC_CC_SAM_Pos      24u
#define XDMAC_CC_SAM_Msk      (0x3u << XDMAC_CC_SAM_Pos)
#define XDMAC_CC_SAM_MICRO_PLUS_DATA   (3u << XDMAC_CC_SAM_Pos)
// DAM: Destination Addressing Mode = 3 (microblock-plus-data stride) for erratum workaround
#define XDMAC_CC_DAM_Pos      28u
#define XDMAC_CC_DAM_Msk      (0x3u << XDMAC_CC_DAM_Pos)
#define XDMAC_CC_DAM_MICRO_PLUS_DATA   (3u << XDMAC_CC_DAM_Pos)
// DWIDTH: byte width (0)
#define XDMAC_CC_DWIDTH_Pos   13u
#define XDMAC_CC_DWIDTH_Msk   (0x3u << XDMAC_CC_DWIDTH_Pos)
#define XDMAC_CC_DWIDTH_BYTE  (0u << XDMAC_CC_DWIDTH_Pos)
// DSYNC: memory-to-peripheral (1)
#define XDMAC_CC_DSYNC_Pos    11u
#define XDMAC_CC_DSYNC_Msk    (0x3u << XDMAC_CC_DSYNC_Pos)
#define XDMAC_CC_DSYNC_MEM2PER (1u << XDMAC_CC_DSYNC_Pos)
// TYPE: synchronized transfer (1)
#define XDMAC_CC_TYPE_Pos     1u
#define XDMAC_CC_TYPE_Msk     (0x1u << XDMAC_CC_TYPE_Pos)
#define XDMAC_CC_TYPE_SYNC    (1u << XDMAC_CC_TYPE_Pos)

// CUBC UBLEN field (CARAMEL p461-p462)
#define XDMAC_CUBC0_UBLEN_Msk 0xFFFFFFu  // bits [23:0]

// CDS_MSP fields (CARAMEL p520-p522)
// Data stride values: destination stride = 0, source stride = -1 (two's complement 0xFFFF, all ones in lower 16 bits)
// Destination data stride [31:16], source data stride [15:0] when MEMSET=0
#define XDMAC_CDS_MSP_DDS_MICROBLOCK   (0u << 16)  // dest data stride 0
#define XDMAC_CDS_MSP_SDS_M1           (0xFFFFu)    // source data stride -1

// CSUS / CDUS microblock strides: set to 0 as no microblock repeat (single block)
#define XDMAC_MICRO_STRIDE_ZERO        0u

void mcu_task(void)
{
    // 1. Disable XDMAC channel 0
    XDMAC_GE &= ~XDMAC_GE_EN0;

    // 2. Set source address (SRAM)
    XDMAC_CSA0 = SRAM_BASE;   // 0x20400000

    // 3. Set destination address (fixed peripheral)
    XDMAC_CDA0 = 0x40018034u;  // TWIHS0 register as specified

    // 4. Configure Byte Count: 16 bytes (CARAMEL p451-p452: UBLEN in CUBC)
    XDMAC_CUBC0 = 16u & XDMAC_CUBC0_UBLEN_Msk;

    // 5. Configure Data Stride Register (CDS_MSP) – erratum workaround (CARAMEL p14)
    //    destination data stride = 0 to keep destination fixed
    //    source data stride = -1 to increment source by 1 byte per data phase
    XDMAC_CDS_MSP0 = XDMAC_CDS_MSP_DDS_MICROBLOCK | XDMAC_CDS_MSP_SDS_M1;

    // 6. Clear microblock stride registers (single block, not striding across microblocks)
    XDMAC_CSUS0 = XDMAC_MICRO_STRIDE_ZERO;
    XDMAC_CDUS0 = XDMAC_MICRO_STRIDE_ZERO;

    // 7. Configure Channel Control (CC0)
    //    SAM = DAM = 3 (microblock + data stride) to enforce strict source increment, destination fixed
    //    DWIDTH = 0 (byte)
    //    DSYNC = 1 (memory to peripheral)
    //    TYPE = 1 (synchronized transfer)
    XDMAC_CC0 =   XDMAC_CC_SAM_MICRO_PLUS_DATA
                | XDMAC_CC_DAM_MICRO_PLUS_DATA
                | XDMAC_CC_DWIDTH_BYTE
                | XDMAC_CC_DSYNC_MEM2PER
                | XDMAC_CC_TYPE_SYNC;

    // 8. Enable Channel 0
    XDMAC_GE |= XDMAC_GE_EN0;

    // Transfer now proceeds from 0x20400000 byte-by-byte to 0x40018034,
    // with destination address remaining fixed per erratum workaround.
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
