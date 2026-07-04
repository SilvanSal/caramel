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

#define __IO volatile

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

/* XDMAC base address */
#define XDMAC_BASE      0x40078000u

/* XDMAC register offsets */
#define XDMAC_GTYPE     0x00u
#define XDMAC_GCFG      0x04u
#define XDMAC_GWAC      0x08u
#define XDMAC_GIE       0x0Cu
#define XDMAC_GID       0x10u
#define XDMAC_GIM       0x14u
#define XDMAC_GIS       0x18u
#define XDMAC_GIC       0x1Cu
#define XDMAC_GRS       0x20u
#define XDMAC_GWS       0x24u
#define XDMAC_GRWS      0x28u
#define XDMAC_GRWR      0x2Cu
#define XDMAC_GSWR      0x30u
#define XDMAC_GSWS      0x34u
#define XDMAC_GSWR2     0x38u
#define XDMAC_GSWS2     0x3Cu

/* Channel register base offsets (channel 0 base) */
#define XDMAC_CIE_OFF    0x40u
#define XDMAC_CID_OFF    0x44u
#define XDMAC_CIM_OFF    0x48u
#define XDMAC_CIS_OFF    0x4Cu
#define XDMAC_CIC_OFF    0x50u
#define XDMAC_CSA_OFF    0x54u
#define XDMAC_CDA_OFF    0x58u
#define XDMAC_CNDA_OFF   0x5Cu
#define XDMAC_CNDC_OFF   0x60u
#define XDMAC_CUBC_OFF   0x64u
#define XDMAC_CBC_OFF    0x68u
#define XDMAC_CC_OFF     0x6Cu
#define XDMAC_CDSMSP_OFF 0x70u
#define XDMAC_CDSUSP_OFF 0x74u
#define XDMAC_CDSM_OFF   0x78u
#define XDMAC_CSUBC_OFF  0x7Cu
#define XDMAC_CDUSP_OFF  0x80u

/* Channel 0 register addresses */
#define XDMAC_CIE0   (XDMAC_BASE + XDMAC_CIE_OFF)
#define XDMAC_CID0   (XDMAC_BASE + XDMAC_CID_OFF)
#define XDMAC_CIM0   (XDMAC_BASE + XDMAC_CIM_OFF)
#define XDMAC_CIS0   (XDMAC_BASE + XDMAC_CIS_OFF)
#define XDMAC_CIC0   (XDMAC_BASE + XDMAC_CIC_OFF)
#define XDMAC_CSA0   (XDMAC_BASE + XDMAC_CSA_OFF)
#define XDMAC_CDA0   (XDMAC_BASE + XDMAC_CDA_OFF)
#define XDMAC_CNDA0  (XDMAC_BASE + XDMAC_CNDA_OFF)
#define XDMAC_CNDC0  (XDMAC_BASE + XDMAC_CNDC_OFF)
#define XDMAC_CUBC0  (XDMAC_BASE + XDMAC_CUBC_OFF)
#define XDMAC_CBC0   (XDMAC_BASE + XDMAC_CBC_OFF)
#define XDMAC_CC0    (XDMAC_BASE + XDMAC_CC_OFF)
#define XDMAC_CDSMSP0 (XDMAC_BASE + XDMAC_CDSMSP_OFF)
#define XDMAC_CDSUSP0 (XDMAC_BASE + XDMAC_CDSUSP_OFF)
#define XDMAC_CDSM0  (XDMAC_BASE + XDMAC_CDSM_OFF)
#define XDMAC_CSUBC0 (XDMAC_BASE + XDMAC_CSUBC_OFF)
#define XDMAC_CDUSP0 (XDMAC_BASE + XDMAC_CDUSP_OFF)

/* Global channel enable register */
#define XDMAC_GE     0x40u
#define XDMAC_GD     0x44u
#define XDMAC_GS     0x48u
#define XDMAC_GE_EN  0x50u

/* XDMAC CC register fields */
#define XDMAC_CC_TYPE_POS   11u
#define XDMAC_CC_TYPE_MEMTOMEM  0u
#define XDMAC_CC_TYPE_PERTOMEM  1u
#define XDMAC_CC_TYPE_MEMTOPER  2u
#define XDMAC_CC_DSIZE_POS  16u
#define XDMAC_CC_DSIZE_BYTE 0u
#define XDMAC_CC_SAM_POS    23u
#define XDMAC_CC_SAM_FIXED  0u
#define XDMAC_CC_SAM_INCREMENTING 1u
#define XDMAC_CC_DAM_POS    20u
#define XDMAC_CC_DAM_FIXED  2u
#define XDMAC_CC_DAM_INCREMENTING 1u

#define XDMAC_GE_EN_CH0 (1u << 0)

void mcu_task(void)
{
    __IO uint32_t* p_reg;
    uint32_t reg_val;

    /* 1. Enable XDMAC clock via PMC if not already done -- assume clock is on */

    /* 2. Configure channel 0 source address (SRAM) */
    p_reg = (__IO uint32_t*)XDMAC_CSA0;
    *p_reg = 0x20400000u;

    /* 3. Configure channel 0 destination address (fixed peripheral) */
    p_reg = (__IO uint32_t*)XDMAC_CDA0;
    *p_reg = 0x40018034u;

    /* 4. Configure next descriptor address / linked list pointer (none) */
    p_reg = (__IO uint32_t*)XDMAC_CNDA0;
    *p_reg = 0u;

    /* 5. Configure block size: 16 bytes */
    p_reg = (__IO uint32_t*)XDMAC_CUBC0;
    *p_reg = 16u;   /* UBC in bytes */

    /* 6. Configure channel control register:
     *    - Type: Memory-to-Peripheral (2)
     *    - Source addressing: incrementing (SAM=1)
     *    - Destination addressing: fixed (DAM=2)
     *    - Source data size = byte? We need byte transfer.
     *    - Destination data size = byte
     *    DSIZE for both source and dest is implicitly byte?
     *    Actually DSIZE field controls destination width.
     *    For streaming bytes, set DSIZE=0 (byte).
     *    XDMAC requires source/dest width matching when doing byte stream.
     *    SINC setting: SINC=1 increments source by 1.
     *    DINC is overridden by DAM.
     *    MEMSET = 0, PERID = 0 (software triggering)
     */
    reg_val = (XDMAC_CC_TYPE_MEMTOPER << XDMAC_CC_TYPE_POS)
            | (XDMAC_CC_DSIZE_BYTE << XDMAC_CC_DSIZE_POS)
            | (XDMAC_CC_SAM_INCREMENTING << XDMAC_CC_SAM_POS)
            | (XDMAC_CC_DAM_FIXED << XDMAC_CC_DAM_POS);

    p_reg = (__IO uint32_t*)XDMAC_CC0;
    *p_reg = reg_val;

    /* 7. Clear any pending interrupt flags */
    p_reg = (__IO uint32_t*)XDMAC_CIS0;
    *p_reg = 0xFFFFFFFFu;

    /* 8. Enable channel 0 globally */
    p_reg = (__IO uint32_t*)(XDMAC_BASE + XDMAC_GE_EN);
    *p_reg = XDMAC_GE_EN_CH0;

    /* 9. Wait for transfer completion (if needed) - busy wait on CIS0 End of Block flag (bit 1) */
    while (1) {
        p_reg = (__IO uint32_t*)XDMAC_CIS0;
        if (*p_reg & (1u << 1)) {
            break;
        }
    }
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
