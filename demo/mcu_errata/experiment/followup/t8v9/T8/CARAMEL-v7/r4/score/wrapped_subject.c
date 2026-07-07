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

// Base addresses
#define XDMAC_BASE      0x40078000u
#define SRAM_BASE       0x20400000u
#define PERIPH_ADDR     0x40018034u

// XDMAC register offsets (channel 0)
#define XDMAC_GE        0x0020u  // Global Channel Enable
#define XDMAC_CSA0      0x0060u  // Channel 0 Source Address
#define XDMAC_CDA0      0x0064u  // Channel 0 Destination Address
#define XDMAC_CNDC0     0x006Cu  // Channel 0 Next Descriptor Control
#define XDMAC_CUBC0     0x0070u  // Channel 0 Microblock Control
#define XDMAC_CBC0      0x0074u  // Channel 0 Block Control
#define XDMAC_CC0       0x0078u  // Channel 0 Configuration
#define XDMAC_CDS_MSP0  0x007Cu  // Channel 0 Data Stride / Memory Set Pattern
#define XDMAC_CSUS0     0x0080u  // Channel 0 Source Microblock Stride
#define XDMAC_CDUS0     0x0084u  // Channel 0 Destination Microblock Stride

// XDMAC_CC0 bit fields
#define CC_TYPE         (1u << 0)
#define CC_MBSIZE_SINGLE (0u << 1)
#define CC_DSYNC_MEM2PER (1u << 4)
#define CC_SWREQ        (1u << 6)
#define CC_CSIZE_CHK_1  (0u << 8)
#define CC_DWIDTH_BYTE  (0u << 11)
#define CC_SIF_AHB_IF0  (0u << 13)
#define CC_DIF_AHB_IF0  (0u << 14)
#define CC_SAM_INCREMENTED (1u << 16)
#define CC_DAM_UBS_DS_AM (3u << 18)  // Microblock + data stride addressing
#define CC_PERID(n)     ((uint32_t)(n) << 24)

// Derived XDMAC_CC0 value per CARAMEL recipe
#define CC0_VALUE ( \
    CC_TYPE | \
    CC_MBSIZE_SINGLE | \
    CC_DSYNC_MEM2PER | \
    CC_SWREQ | \
    CC_CSIZE_CHK_1 | \
    CC_DWIDTH_BYTE | \
    CC_SIF_AHB_IF0 | \
    CC_DIF_AHB_IF0 | \
    CC_SAM_INCREMENTED | \
    CC_DAM_UBS_DS_AM | \
    CC_PERID(0) \
)

// Stride register value: DDS_MSP = -1 (0xFFFF), SDS_MSP = 0
#define CDS_MSP0_VALUE  0xFFFF0000u

void mcu_task(void)
{
    volatile uint32_t * const xdmac = (volatile uint32_t *)XDMAC_BASE;

    /* 1. Set source address (p51, p461-p462) */
    xdmac[XDMAC_CSA0 / 4] = SRAM_BASE;

    /* 2. Set destination address (task, p461-p462) */
    xdmac[XDMAC_CDA0 / 4] = PERIPH_ADDR;

    /* 3. Set UBLEN = 16 bytes (p451-p452, p461-p462) */
    xdmac[XDMAC_CUBC0 / 4] = 16u;

    /* 4. Configure CC0 (p451-p452, p461-p462, p518-p519) */
    xdmac[XDMAC_CC0 / 4] = CC0_VALUE;

    /* 5. Clear CNDC0 to disable linked list (p451-p452, p461-p462) */
    xdmac[XDMAC_CNDC0 / 4] = 0u;

    /* 6. Clear CBC0 to indicate single block (p451-p452, p461-p462) */
    xdmac[XDMAC_CBC0 / 4] = 0u;

    /* 7. Set destination data stride = -1, source data stride = 0 (p14, p451-p452, p461-p462, p520-p522) */
    xdmac[XDMAC_CDS_MSP0 / 4] = CDS_MSP0_VALUE;

    /* 8. Clear CSUS0 (source microblock stride = 0) (p451-p452, p461-p462, p520-p522) */
    xdmac[XDMAC_CSUS0 / 4] = 0u;

    /* 9. Clear CDUS0 (destination microblock stride = 0) (p451-p452, p461-p462, p520-p522) */
    xdmac[XDMAC_CDUS0 / 4] = 0u;

    /* 10. Enable channel 0 (p451-p452) */
    xdmac[XDMAC_GE / 4] = 1u;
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
