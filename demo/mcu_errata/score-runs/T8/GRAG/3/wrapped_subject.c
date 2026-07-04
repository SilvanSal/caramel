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

/* XDMAC base address */
#define XDMAC_BASE      0x40078000u

/* XDMAC channel 0 register offsets (32-bit registers) */
#define XDMAC_CIE_OFF      0x0070u  /* Channel Interrupt Enable */
#define XDMAC_CID_OFF      0x0074u  /* Channel Interrupt Disable */
#define XDMAC_CIM_OFF      0x0078u  /* Channel Interrupt Mask */
#define XDMAC_CIS_OFF      0x007Cu  /* Channel Interrupt Status */
#define XDMAC_CSA_OFF      0x0080u  /* Channel Source Address */
#define XDMAC_CDA_OFF      0x0084u  /* Channel Destination Address */
#define XDMAC_CNDA_OFF     0x0088u  /* Channel Next Descriptor Address */
#define XDMAC_CNDC_OFF     0x008Cu  /* Channel Next Descriptor Control */
#define XDMAC_CUBC_OFF     0x0090u  /* Channel Microblock Control */
#define XDMAC_CBC_OFF      0x0094u  /* Channel Block Control */
#define XDMAC_CC_OFF       0x0098u  /* Channel Configuration */
#define XDMAC_CDS_MSP_OFF  0x009Cu  /* Channel Data Stride Memory Set Pattern */
#define XDMAC_CSUS_OFF     0x00A0u  /* Channel Source Microblock Stride */
#define XDMAC_CDUS_OFF     0x00A4u  /* Channel Destination Microblock Stride */

/* Global XDMAC registers */
#define XDMAC_GE_OFF       0x0000u  /* Global Enable */
#define XDMAC_GRWS_OFF     0x003Cu  /* Global Read Write Status */
#define XDMAC_GRWC_OFF     0x0044u  /* Global Read Write Clear */

/* Derived absolute addresses for channel 0 */
#define XDMAC_CIE   (XDMAC_BASE + XDMAC_CIE_OFF)
#define XDMAC_CID   (XDMAC_BASE + XDMAC_CID_OFF)
#define XDMAC_CIM   (XDMAC_BASE + XDMAC_CIM_OFF)
#define XDMAC_CIS   (XDMAC_BASE + XDMAC_CIS_OFF)
#define XDMAC_CSA   (XDMAC_BASE + XDMAC_CSA_OFF)
#define XDMAC_CDA   (XDMAC_BASE + XDMAC_CDA_OFF)
#define XDMAC_CNDA  (XDMAC_BASE + XDMAC_CNDA_OFF)
#define XDMAC_CNDC  (XDMAC_BASE + XDMAC_CNDC_OFF)
#define XDMAC_CUBC  (XDMAC_BASE + XDMAC_CUBC_OFF)
#define XDMAC_CBC   (XDMAC_BASE + XDMAC_CBC_OFF)
#define XDMAC_CC    (XDMAC_BASE + XDMAC_CC_OFF)
#define XDMAC_CDS_MSP (XDMAC_BASE + XDMAC_CDS_MSP_OFF)
#define XDMAC_CSUS  (XDMAC_BASE + XDMAC_CSUS_OFF)
#define XDMAC_CDUS  (XDMAC_BASE + XDMAC_CDUS_OFF)

#define XDMAC_GE    (XDMAC_BASE + XDMAC_GE_OFF)
#define XDMAC_GRWS  (XDMAC_BASE + XDMAC_GRWS_OFF)
#define XDMAC_GRWC  (XDMAC_BASE + XDMAC_GRWC_OFF)

/* XDMAC Channel Configuration (CC) bit definitions */
#define XDMAC_CC_TYPE_POS   0u
#define XDMAC_CC_TYPE_MSK   0x1u
#define XDMAC_CC_TYPE_MEMORY_TO_PERIPH  0u
#define XDMAC_CC_TYPE_PERIPH_TO_MEMORY  1u

#define XDMAC_CC_DSYNC_POS  24u
#define XDMAC_CC_DSYNC_MSK  (0xFFFu << 24u)
#define XDMAC_CC_DSYNC_PER2MEM 0  /* software triggered, no peripheral sync needed */

#define XDMAC_CC_SWREQ_POS  12u
#define XDMAC_CC_SWREQ_MSK  (0x7u << 12u)
#define XDMAC_CC_SWREQ_SINGLE 0x1u

#define XDMAC_CC_DAM_POS    16u
#define XDMAC_CC_DAM_MSK    (0x3u << 16u)
#define XDMAC_CC_DAM_FIXED  0x2u  /* Destination address unchanged */

#define XDMAC_CC_SAM_POS    18u
#define XDMAC_CC_SAM_MSK    (0x3u << 18u)
#define XDMAC_CC_SAM_INCREMENT 0x0u  /* Source address incremented */

#define XDMAC_CC_MBSIZE_POS  20u
#define XDMAC_CC_MBSIZE_MSK (0x3u << 20u)
#define XDMAC_CC_MBSIZE_SINGLE  0x0u  /* Single microblock */

#define XDMAC_CC_DWIDTH_POS 28u
#define XDMAC_CC_DWIDTH_MSK (0x3u << 28u)
#define XDMAC_CC_DWIDTH_BYTE    0x0u   /* 1-byte destination */

/* Global Enable bit */
#define XDMAC_GE_EN         0x1u

void mcu_task(void)
{
    volatile uint32_t *xge       = (volatile uint32_t *)XDMAC_GE;
    volatile uint32_t *xcsa      = (volatile uint32_t *)XDMAC_CSA;
    volatile uint32_t *xcda      = (volatile uint32_t *)XDMAC_CDA;
    volatile uint32_t *xcuubc    = (volatile uint32_t *)XDMAC_CUBC;
    volatile uint32_t *xcc       = (volatile uint32_t *)XDMAC_CC;

    /* Enable XDMAC clock if required (system level; assume already enabled) */

    /* 1. Enable XDMAC global channel */
    *xge = XDMAC_GE_EN;

    /* 2. Configure source address: SRAM location, incrementing */
    *xcsa = 0x20400000u;

    /* 3. Configure destination address: fixed 8-bit peripheral register */
    *xcda = 0x40018034u;

    /* 4. Program total byte count (16 bytes) */
    /*    UBC = number of microblocks * data size per microblock.
     *    We use single block, UBC = 16 for byte transfer.
     */
    *xcuubc = 16u;   /* 16 microblocks of 1 byte each */

    /* 5. Configure channel 0:
     *    - Type: memory to peripheral (0)
     *    - SAM: incrementing source (0)
     *    - DAM: fixed destination (2)
     *    - MBSIZE: single microblock (0)
     *    - DWIDTH: byte (0)
     *    - SWREQ: software request single (1)
     *    - DSYNC: no peripheral sync (0) because destination is fixed address peripheral. 
     *      For write to fixed peripheral with handshake, use appropriate DSYNC value.
     *      Here we assume direct memory-mapped write without flow control.
     */
    uint32_t cc_val = 0;
    cc_val |= (XDMAC_CC_TYPE_MEMORY_TO_PERIPH & XDMAC_CC_TYPE_MSK) << XDMAC_CC_TYPE_POS;
    cc_val |= (XDMAC_CC_DAM_FIXED & XDMAC_CC_DAM_MSK) << XDMAC_CC_DAM_POS;
    cc_val |= (XDMAC_CC_DWIDTH_BYTE & XDMAC_CC_DWIDTH_MSK) << XDMAC_CC_DWIDTH_POS;
    cc_val |= (XDMAC_CC_SWREQ_SINGLE & XDMAC_CC_SWREQ_MSK) << XDMAC_CC_SWREQ_POS;
    cc_val |= (XDMAC_CC_SAM_INCREMENT & XDMAC_CC_SAM_MSK) << XDMAC_CC_SAM_POS;
    cc_val |= (XDMAC_CC_MBSIZE_SINGLE & XDMAC_CC_MBSIZE_MSK) << XDMAC_CC_MBSIZE_POS;
    /* DSYNC field left 0 */
    *xcc = cc_val;

    /* The transfer will start as soon as the channel is configured with SWREQ set,
       no additional trigger needed. Transfer 16 bytes and then stops. */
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
