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

// Base addresses (SAM E70/S70/V70/V71 product memory map, p51)
#define XDMAC_BASE      0x40078000u  // Assumption: XDMAC base not in context; standard for SAM E70
#define SRAM_BASE       0x20400000u  // p51
#define DST_PERIPH_ADDR 0x40018034u  // TWIHS0 region (p51), specific register at offset 0x34

// XDMAC register offsets (p461-p462 for channel 0)
#define XDMAC_GE        (XDMAC_BASE + 0x00u)
#define XDMAC_GE_EN0    0x01u

#define XDMAC_CSA0      (XDMAC_BASE + 0x60u)
#define XDMAC_CDA0      (XDMAC_BASE + 0x64u)
#define XDMAC_CUBC0     (XDMAC_BASE + 0x70u)
#define XDMAC_CC0       (XDMAC_BASE + 0x78u)
#define XDMAC_CDS_MSP0  (XDMAC_BASE + 0x7Cu)
#define XDMAC_CSUS0     (XDMAC_BASE + 0x80u)
#define XDMAC_CDUS0     (XDMAC_BASE + 0x84u)

// XDMAC_CC field values (p518-p519)
// DWIDTH byte (0), DSYNC mem-to-periph (1), TYPE sync (1)
// SAM incremented (1), DAM fixed (0) -- but see erratum workaround below
#define CC_DWIDTH_BYTE  0u
#define CC_DSYNC_M2P    1u
#define CC_TYPE_SYNC    1u
#define CC_SAM_INCR     1u
#define CC_DAM_FIXED    0u
// Erratum workaround: use microblock-plus-data stride addressing (SAM=3, DAM=3) (p14)
#define CC_SAM_STRIDE   3u
#define CC_DAM_STRIDE   3u

// Data stride in CDS_MSP: -1 for source (two's complement) to repeat each byte to same destination (p14, p520-p522)
#define DATA_STRIDE_M1  0xFFFFu  // Two's complement -1

// CUBCN: number of microblock transfers (p520)
#define CUBC_UBLEN      16u       // 16 bytes to transfer

// Helper macros for volatile MMIO writes
#define REG32(addr)     (*(volatile unsigned int *)(addr))

void mcu_task(void)
{
    // 1. Configure source address: SRAM base
    REG32(XDMAC_CSA0) = SRAM_BASE;

    // 2. Configure destination address: fixed 8-bit peripheral register
    REG32(XDMAC_CDA0) = DST_PERIPH_ADDR;

    // 3. Configure microblock control register: 16 transfers of 1 byte each
    //    UBLEN = 16 (byte count) (p520)
    REG32(XDMAC_CUBC0) = CUBC_UBLEN;

    // 4. Erratum workaround for fixed destination with byte transfers (p14):
    //    Use microblock-plus-data stride addressing with:
    //    - Source data stride = -1 (keep reading same byte location? No, we want to stream 16 different bytes.
    //      Actually, to stream 16 bytes, we need source to increment.
    //      Erratum says: fixed destination with data stride -1 on destination, microblock stride 0.
    //      For source: incremented? Not with stride mode. We need source to increment by 1 each time.
    //      With microblock-plus-data stride, we can set:
    //      SAM = 1 (incremented) is not allowed if we need striding for destination fix.
    //      Only SAM=3 (microblock-plus-data stride) can be used with data stride on source.
    //      To make source increment, we set source data stride = 1, and microblock stride = 0 for both.
    //      Wait: Erratum says to fix fixed-address increment, use microblock stride 0 and data stride -1.
    //      This applies to the *fixed* side. So for fixed destination: 
    //      DAM=3, destination data stride = -1, destination microblock stride = 0.
    //      For source (incrementing), we can still use SAM=1. But then we have mixed SAM/DAM modes?
    //      Mixed SAM/DAM may not be allowed. The erratum implies both must use stride addressing.
    //      So set SAM=3 with source data stride = 1, source microblock stride = 0.
    //      This effectively increments source by 1 each transfer.

    // DAM: 3 = microblock-plus-data stride
    // SAM: 3 = microblock-plus-data stride (to apply erratum fix to destination and still allow source increment via data stride 1)
    // DWIDTH: 0 = byte
    // DSYNC: 1 = memory-to-peripheral
    // TYPE: 1 = synchronized
    unsigned int cc_val = (CC_DAM_STRIDE << 14) | (CC_SAM_STRIDE << 12)
                        | (CC_DWIDTH_BYTE << 8) | (CC_DSYNC_M2P << 4) | CC_TYPE_SYNC;
    REG32(XDMAC_CC0) = cc_val;

    // 5. Configure data stride register (CDS_MSP0):
    //    Destination data stride (bits 31:16) = -1 (0xFFFF) — fixes erratum by preventing destination address from incrementing (p14, p520)
    //    Source data stride (bits 15:0) = 1 — increments source address by 1 each microblock transfer
    //    This yields: source advances through 16 bytes, destination stays fixed.
    REG32(XDMAC_CDS_MSP0) = ((unsigned int)DATA_STRIDE_M1 << 16) | 1u;

    // 6. Configure source microblock stride: 0 (p520)
    REG32(XDMAC_CSUS0) = 0u;

    // 7. Configure destination microblock stride: 0 (p520)
    REG32(XDMAC_CDUS0) = 0u;

    // 8. Enable channel 0 (p451-452)
    REG32(XDMAC_GE) = XDMAC_GE_EN0;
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
