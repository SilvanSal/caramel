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

// T8 - XDMAC Byte Stream to Fixed Peripheral Address
// CARAMEL context used for register offsets, erratum workaround, and address map.
// Assumption: XDMAC base address is 0x40078000 (standard for SAM E70/S70/V70/V71). Not in CARAMEL.

#define XDMAC_BASE      0x40078000u
#define TWIHS0_BASE     0x40018000u
#define SRAM_BASE       0x20400000u

// XDMAC register offsets (CARAMEL p461-p462)
#define XDMAC_CIE_OFF     0x14u
#define XDMAC_GE_OFF      0x1Cu
#define XDMAC_GS_OFF      0x28u
#define XDMAC_CSA0_OFF    0x60u
#define XDMAC_CDA0_OFF    0x64u
#define XDMAC_CNDC0_OFF   0x6Cu
#define XDMAC_CUBC0_OFF   0x70u
#define XDMAC_CBC0_OFF    0x74u
#define XDMAC_CC0_OFF     0x78u
#define XDMAC_CDS_MSP0_OFF 0x7Cu
#define XDMAC_CSUS0_OFF   0x80u
#define XDMAC_CDUS0_OFF   0x84u

// XDMAC_CC field offsets/values (CARAMEL p518-p519)
#define CC_TYPE_SYNC      (1u << 0)
#define CC_DSYNC_MEM2PER  (1u << 4)
#define CC_DWIDTH_BYTE    (0u << 5)
#define CC_SAM_MASK       (3u << 12)
#define CC_DAM_MASK       (3u << 16)
#define CC_SAM_INCR       (1u << 12)
#define CC_DAM_FIXED      (0u << 16)
#define CC_DAM_UB_STRIDE  (2u << 16)  // Microblock stride
#define CC_DAM_UB_DATA_STRIDE (3u << 16) // Microblock-plus-data stride

// XDMAC_GE (CARAMEL p451-p452)
#define XDMAC_GE_EN0      (1u << 0)

// XDMAC_GS
#define XDMAC_GS_EN0      (1u << 0)

// CDS_MSP fields (CARAMEL p520-p522)
#define CDS_DDS_SHIFT     16u
#define CDS_SDS_SHIFT     0u

// Volatile MMIO access helpers
#define REG32(addr)       (*(volatile unsigned int *)(addr))

void mcu_task(void)
{
    // Source address: SRAM at 0x20400000
    volatile unsigned int *csa0  = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CSA0_OFF);
    
    // Destination address: fixed 8-bit register at 0x40018034 (TWIHS0 region, CARAMEL p51)
    volatile unsigned int *cda0  = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDA0_OFF);
    
    // Microblock count and length
    volatile unsigned int *cubc0 = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CUBC0_OFF);
    
    // Channel control
    volatile unsigned int *cc0   = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CC0_OFF);
    
    // Stride registers (for erratum workaround)
    volatile unsigned int *cds_msp0 = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDS_MSP0_OFF);
    volatile unsigned int *csus0    = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CSUS0_OFF);
    volatile unsigned int *cdus0    = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDUS0_OFF);
    
    // Clear unused registers (CARAMEL p451-p452)
    volatile unsigned int *cndc0 = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CNDC0_OFF);
    volatile unsigned int *cbc0  = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CBC0_OFF);
    
    // Global enable
    volatile unsigned int *ge = (volatile unsigned int *)(XDMAC_BASE + XDMAC_GE_OFF);
    
    unsigned int cc_val;
    
    // 1. Disable channel 0 if running (optional, but safe)
    *ge = 0; // Disable globally
    
    // 2. Setup source address
    *csa0 = SRAM_BASE;
    
    // 3. Setup destination address (fixed register)
    *cda0 = TWIHS0_BASE + 0x34u;
    
    // 4. Setup transfer size: 16 bytes
    // UBLEN = number of microblocks * data per microblock? 
    // For single block: UBLEN = 16 bytes, N = 1 microblock
    *cubc0 = (1u << 24) | 16u;  // UBLEN (bits 23:0) = 16, N (bits 31:24) = 1
    
    // 5. Clear CNDC, CBC, CSUS, CDUS as per CARAMEL p451-p452
    *cndc0 = 0;
    *cbc0  = 0;
    *csus0 = 0;
    *cdus0 = 0;
    
    // 6. Configure CC0 with erratum workaround (CARAMEL p14)
    // Erratum: 8-bit fixed destination still increments address by data size.
    // Workaround: use microblock-and-data-stride addressing with:
    //   - Microblock stride (CDUS) = 0
    //   - Data stride (in CDS_MSP) = -1 (two's complement) for destination
    // Destination data stride = -1 (0xFFFF in 16-bit two's complement)
    // Source data stride = 0 (source increments normally)
    // DAM = 3 (microblock-plus-data stride), SAM = 1 (incrementing)
    // DWIDTH = 0 (byte), DSYNC = 1 (memory-to-peripheral), TYPE = 1 (sync)
    
    cc_val = CC_TYPE_SYNC | CC_DSYNC_MEM2PER | CC_DWIDTH_BYTE |
             CC_SAM_INCR | CC_DAM_UB_DATA_STRIDE;
    *cc0 = cc_val;
    
    // 7. Setup CDS_MSP: destination data stride = -1 (bits 31:16), source data stride = 0 (bits 15:0)
    // Assumption: -1 is valid two's complement for 16-bit stride (CARAMEL p520 says two's complement).
    *cds_msp0 = ((unsigned int)0xFFFFu << CDS_DDS_SHIFT) | (0u << CDS_SDS_SHIFT);
    
    // 8. Microblock strides: CDUS=0, CSUS=0 (already set)
    // No extra setup needed for microblock stride registers.
    
    // 9. Enable channel 0 globally
    *ge = XDMAC_GE_EN0;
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
