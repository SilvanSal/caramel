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

// ---------------------------------------------------------------------------
// Base addresses (from memory map p51)
// ---------------------------------------------------------------------------
#define XDMAC_BASE      0x40078000u  // Assumption: XDMAC peripheral base is not in the context packet
#define SRAM_BASE       0x20400000u  // From p51

// ---------------------------------------------------------------------------
// XDMAC register offsets for channel 0 (p461-p462)
// ---------------------------------------------------------------------------
#define XDMAC_GE_OFF     0x00u
#define XDMAC_CSA0_OFF   0x60u
#define XDMAC_CDA0_OFF   0x64u
#define XDMAC_CUBC0_OFF  0x70u
#define XDMAC_CC0_OFF    0x78u
#define XDMAC_CDS_MSP0_OFF 0x7Cu
#define XDMAC_CSUS0_OFF  0x80u
#define XDMAC_CDUS0_OFF  0x84u

// ---------------------------------------------------------------------------
// XDMAC_CC bit fields (p518-p519)
// ---------------------------------------------------------------------------
#define CC_TYPE_SYNC           (1u << 0)
#define CC_DSYNC_MEM2PERIPH    (1u << 4)
#define CC_DAM_MICROBLOCK_STRIDE (2u << 8)
#define CC_SAM_MICROBLOCK_STRIDE (2u << 10)
#define CC_DWIDTH_BYTE         (0u << 12)

// ---------------------------------------------------------------------------
// XDMAC_GE (p451)
// ---------------------------------------------------------------------------
#define XDMAC_GE_EN0           (1u << 0)

// ---------------------------------------------------------------------------
// XDMAC_CDS_MSP (p520-p522)
// MEMSET=0 (normal DMA). Bits 31:16 = destination data stride, bits 15:0 = source data stride.
// ---------------------------------------------------------------------------
#define CDS_MSP_DST_STRIDE(v)  ((v) << 16)
#define CDS_MSP_SRC_STRIDE(v)  ((v) & 0xFFFFu)

// Destination microblock stride (two's complement, p522) is zero.
// Source microblock stride (two's complement, p522) is zero.

// ---------------------------------------------------------------------------
// Helper: volatile 32-bit MMIO write (ldr/str pattern)
// ---------------------------------------------------------------------------
static inline void mmio_write(uintptr_t base, uint32_t offset, uint32_t value) {
    *(volatile uint32_t *)(base + offset) = value;
}

// ---------------------------------------------------------------------------
// mcu_task
// Configures XDMAC channel 0 for a 16-byte memory-to-peripheral transfer
// with a fixed destination address.
// Workaround for XDMAC byte fixed-address erratum (p14):
//   Use DAM=microblock stride and SAM=microblock-plus-data stride.
//   Destination data stride = 0,          source data stride = -1 (0xFFFF).
//   Destination microblock stride = 0,    source microblock stride = 0.
// ---------------------------------------------------------------------------
void mcu_task(void) {
    uint32_t sram_addr = SRAM_BASE;            // 0x20400000
    uint32_t periph_addr = 0x40018034u;        // TWIHS0 register space (p51)
    uint32_t byte_count = 16u;

    // 1. Disable channel 0 before configuration (p451)
    //    Write EN0=0 (register write channel x disable command) is done by writing 0 to XDMAC_GE.
    //    But note: Reset value of XDMAC_GE is 0 anyway.

    // 2. Source address (p451 CSAx)
    mmio_write(XDMAC_BASE, XDMAC_CSA0_OFF, sram_addr);

    // 3. Destination address (p451 CDAx)
    mmio_write(XDMAC_BASE, XDMAC_CDA0_OFF, periph_addr);

    // 4. Transfer count: UBLEN = byte_count - 1 (p451 CUBCx)
    mmio_write(XDMAC_BASE, XDMAC_CUBC0_OFF, byte_count - 1u);

    // 5. Channel Control: TYPE=sync, DSYNC=mem-to-periph, DWIDTH=byte,
    //    DAM=microblock stride, SAM=microblock-plus-data stride (p518-p519, workaround p14)
    uint32_t cc_val = CC_TYPE_SYNC
                    | CC_DSYNC_MEM2PERIPH
                    | CC_DAM_MICROBLOCK_STRIDE
                    | (3u << 10)             // SAM = microblock-plus-data stride (value 3)
                    | CC_DWIDTH_BYTE;
    mmio_write(XDMAC_BASE, XDMAC_CC0_OFF, cc_val);

    // 6. Data stride (CDS_MSP0):
    //    Destination data stride = 0 (fixed address via workaround)
    //    Source data stride = -1 (two's complement 0xFFFF for 8-bit data increment per byte, p14/p520)
    mmio_write(XDMAC_BASE, XDMAC_CDS_MSP0_OFF,
               CDS_MSP_DST_STRIDE(0u) | CDS_MSP_SRC_STRIDE(0xFFFFu));

    // 7. Microblock strides: source = 0, destination = 0 (p522, per task single-block implicit)
    mmio_write(XDMAC_BASE, XDMAC_CSUS0_OFF, 0u);
    mmio_write(XDMAC_BASE, XDMAC_CDUS0_OFF, 0u);

    // 8. Enable channel 0 (p451 XDMAC_GE)
    mmio_write(XDMAC_BASE, XDMAC_GE_OFF, XDMAC_GE_EN0);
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
