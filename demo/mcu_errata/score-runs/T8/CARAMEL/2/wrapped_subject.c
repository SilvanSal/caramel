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

// Base addresses (CARAMEL p51)
#define XDMAC_BASE   ((volatile uint32_t*)0x40078000)  // Assumption: XDMAC peripheral base not in CARAMEL; using typical SAM E70 value
#define SRAM_BASE    0x20400000                          // CARAMEL p51
#define DST_ADDR     0x40018034                          // TWIHS0 region (CARAMEL p51)

// XDMAC register offsets for channel 0 (CARAMEL p461-p462)
#define CSA0_OFFSET    (0x60 / 4)   // Channel 0 Source Address
#define CDA0_OFFSET    (0x64 / 4)   // Channel 0 Destination Address
#define CUBC0_OFFSET   (0x70 / 4)   // Channel 0 Microblock Control
#define CC0_OFFSET     (0x78 / 4)   // Channel 0 Channel Configuration
#define CDS_MSP0_OFFSET (0x7C / 4)  // Channel 0 Data Stride Memory Set Pointer
#define CSUS0_OFFSET   (0x80 / 4)   // Channel 0 Source Microblock Stride
#define CDUS0_OFFSET   (0x84 / 4)   // Channel 0 Destination Microblock Stride
#define GE_OFFSET      (0x20 / 4)   // Global Channel Enable
#define GS_OFFSET      (0x30 / 4)   // Global Channel Status

// GE/GS channel bit
#define CH0_EN         (1u << 0)

// CC0 field definitions (CARAMEL p518-p519)
#define CC_TYPE_SYNC   (1u << 0)    // Synchronized transfer
#define CC_DSYNC_MEM2PERIPH (1u << 27) // Memory to Peripheral
#define CC_SAM_INCR    (1u << 16)   // Source Addressing Mode: Incrementing
#define CC_DAM_STRIDE_PLUS_DATA (3u << 18) // Dest Addressing Mode: Microblock + Data Stride
#define CC_DWIDTH_BYTE (0u << 20)  // Data Width: Byte

// Workaround for fixed-destination erratum (CARAMEL p14):
// Use DAM = Microblock + Data Stride, microblock stride = 0, data stride = -1
// Data stride fields in CDS_MSP (CARAMEL p520-p522)
#define CDS_DST_DATA_STRIDE_MASK 0xFFFF0000u
#define CDS_DST_DATA_STRIDE(val) (((uint32_t)(val) << 16) & CDS_DST_DATA_STRIDE_MASK)

void mcu_task(void)
{
    volatile uint32_t* xdmac = XDMAC_BASE;

    // 1. Clear any pending channel enable (should be off at reset)
    xdmac[GE_OFFSET] &= ~CH0_EN;

    // 2. Configure Source Address (SRAM, will increment)
    xdmac[CSA0_OFFSET] = SRAM_BASE;

    // 3. Configure Destination Address (fixed peripheral register)
    xdmac[CDA0_OFFSET] = DST_ADDR;

    // 4. Transfer length: 16 bytes, 1 microblock
    xdmac[CUBC0_OFFSET] = 16;  // UBLEN = 16

    // 5. Data Stride: destination data stride = -1 (2's complement)
    xdmac[CDS_MSP0_OFFSET] = CDS_DST_DATA_STRIDE(-1) | 0;  // source stride unused

    // 6. Microblock strides: destination = 0, source = 0
    xdmac[CSUS0_OFFSET] = 0;   // source microblock stride = 0
    xdmac[CDUS0_OFFSET] = 0;   // destination microblock stride = 0

    // 7. Channel Configuration: 
    //    TYPE=Sync, DSYNC=Mem2Periph, SAM=Incr, DAM=Microblock+Data Stride, DWIDTH=Byte
    xdmac[CC0_OFFSET] = CC_TYPE_SYNC | CC_DSYNC_MEM2PERIPH | CC_SAM_INCR |
                        CC_DAM_STRIDE_PLUS_DATA | CC_DWIDTH_BYTE;

    // 8. Enable channel 0
    xdmac[GE_OFFSET] |= CH0_EN;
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
