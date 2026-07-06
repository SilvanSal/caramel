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

// XDMAC base address assumption: 0x40078000 (flagged as not in context)
#define XDMAC_BASE 0x40078000u

// XDMAC register offsets (p461-p462)
#define XDMAC_GE_OFFSET    0x00u
#define XDMAC_CSA0_OFFSET  0x60u
#define XDMAC_CDA0_OFFSET  0x64u
#define XDMAC_CUBC0_OFFSET 0x70u
#define XDMAC_CC0_OFFSET   0x78u
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu
#define XDMAC_CSUS0_OFFSET 0x80u
#define XDMAC_CDUS0_OFFSET 0x84u

#define XDMAC_GE_EN0  (1u << 0)

// XDMAC_CC field definitions (p518-p519)
#define XDMAC_CC_TYPE_PER  (1u << 0)   // SYNCHRONIZED transfer
#define XDMAC_CC_MEMSET_NORMAL (0u << 1)
#define XDMAC_CC_DSYNC_M2P (1u << 4)   // Memory-to-Peripheral (p519)
#define XDMAC_CC_DWIDTH_BYTE (0u << 8) // byte transfer
// DAM = destination addressing mode
#define XDMAC_CC_DAM_FIXED   (0u << 12)
#define XDMAC_CC_DAM_STRIDE  (2u << 12) // microblock stride addressing (p14 workaround)
// SAM = source addressing mode
#define XDMAC_CC_SAM_INC     (1u << 14)
// Erratum workaround: use microblock+data stride for fixed destination (p14)
// Value 3 = microblock + data stride (p14, p519)
#define XDMAC_CC_DAM_MICRO_PLUS_DATA (3u << 12)

// Fixed addresses
#define SRC_ADDR 0x20400000u  // SRAM base (p51)
#define DST_ADDR 0x40018034u  // TWIHS0 region (p51)

// Helper macro for register access
#define REG32(addr) (*(volatile unsigned int *)(addr))

void mcu_task(void) {
    // Clear channel 0 remaining registers as recommended (p451-p452)
    REG32(XDMAC_BASE + XDMAC_CSUS0_OFFSET) = 0;
    REG32(XDMAC_BASE + XDMAC_CDUS0_OFFSET) = 0;

    // Set source and destination addresses
    REG32(XDMAC_BASE + XDMAC_CSA0_OFFSET) = SRC_ADDR;
    REG32(XDMAC_BASE + XDMAC_CDA0_OFFSET) = DST_ADDR;

    // Microblock count = 1, data count = 16 bytes (p451)
    // UBLEN = number of microblocks - 1 = 0
    REG32(XDMAC_BASE + XDMAC_CUBC0_OFFSET) = (0u << 24) | 16u;

    // Configure stride registers for erratum workaround (p14)
    // Destination data stride = 0 (keep same address)
    // Source data stride = -1 (advance by 1 byte per data beat) 
    // In two's complement: -1 = 0xFFFF
    // CDS_MSP: data stride upper 16 bits destination, lower 16 bits source (p520-522)
    REG32(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET) = (0u << 16) | 0xFFFFu;

    // Configure channel control register (CC0)
    // DAM = microblock + data stride (3), SAM = incrementing (1)
    // DWIDTH = byte (0), DSYNC = memory-to-peripheral (1)
    // TYPE = synchronized (1)
    unsigned int cc_val = XDMAC_CC_TYPE_PER |
                         XDMAC_CC_MEMSET_NORMAL |
                         XDMAC_CC_DSYNC_M2P |
                         XDMAC_CC_DWIDTH_BYTE |
                         XDMAC_CC_DAM_MICRO_PLUS_DATA |
                         XDMAC_CC_SAM_INC;

    REG32(XDMAC_BASE + XDMAC_CC0_OFFSET) = cc_val;

    // Enable channel 0 via Global Enable register (p452)
    REG32(XDMAC_BASE + XDMAC_GE_OFFSET) = XDMAC_GE_EN0;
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
