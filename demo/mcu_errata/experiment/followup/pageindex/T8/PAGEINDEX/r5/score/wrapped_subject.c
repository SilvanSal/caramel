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

#define XDMAC_BASE              0x40078000u

/* Channel 0 register offsets */
#define XDMAC_CIE0_OFFSET       0x0050u
#define XDMAC_CIS0_OFFSET       0x005Cu
#define XDMAC_CSA0_OFFSET       0x0060u
#define XDMAC_CDA0_OFFSET       0x0064u
#define XDMAC_CNDC0_OFFSET      0x006Cu
#define XDMAC_CUBC0_OFFSET      0x0070u
#define XDMAC_CBC0_OFFSET       0x0074u
#define XDMAC_CC0_OFFSET        0x0078u
#define XDMAC_CDS_MSP0_OFFSET   0x007Cu
#define XDMAC_CSUS0_OFFSET      0x0080u
#define XDMAC_CDUS0_OFFSET      0x0084u

/* Global register offsets */
#define XDMAC_GE_OFFSET         0x001Cu
#define XDMAC_GS_OFFSET         0x0024u
#define XDMAC_GSWR_OFFSET       0x0038u

#define XDMAC_REG(offset)       (*(volatile uint32_t *)(XDMAC_BASE + (offset)))

/* XDMAC_CC0 bit definitions */
#define CC_TYPE_PERTRAN         (1u << 0)
#define CC_DSYNC_MEM2PER        (1u << 4)
#define CC_SWREQ_SWR            (1u << 6)
#define CC_DWIDTH_BYTE          0u
#define CC_DWIDTH(val)          ((val) << 11)
#define CC_SAM(val)             ((val) << 16)
#define CC_DAM(val)             ((val) << 18)
/* additional addressing mode constants */
#define AM_UBS_AM               2u
#define AM_UBS_DS_AM            3u

static void xdmac_clear_channel_interrupts(void)
{
    (void)XDMAC_REG(XDMAC_CIS0_OFFSET);
}

static void xdmac_clear_stride_regs(void)
{
    XDMAC_REG(XDMAC_CNDC0_OFFSET)     = 0u;
    XDMAC_REG(XDMAC_CBC0_OFFSET)      = 0u;
    XDMAC_REG(XDMAC_CDS_MSP0_OFFSET)  = 0u;
    XDMAC_REG(XDMAC_CSUS0_OFFSET)     = 0u;
    XDMAC_REG(XDMAC_CDUS0_OFFSET)     = 0u;
}

void mcu_task(void)
{
    xdmac_clear_channel_interrupts();

    /* Source: SRAM address 0x20400000 */
    XDMAC_REG(XDMAC_CSA0_OFFSET) = 0x20400000u;

    /* Destination: peripheral register 0x40018034 */
    XDMAC_REG(XDMAC_CDA0_OFFSET) = 0x40018034u;

    /* Channel Configuration:
     * - TYPE = 1 (peripheral synchronized)
     * - DSYNC = 1 (memory-to-peripheral)
     * - DWIDTH = 0 (byte)
     * - SWREQ = 1 (software request)
     * - SAM = UBS_DS_AM (microblock + data stride)
     * - DAM = UBS_DS_AM (microblock + data stride)
     * - CSIZE = 0 (1 data per chunk)
     * - MBSIZE = 0 (single)
     * - PERID = 0
     */
    XDMAC_REG(XDMAC_CC0_OFFSET) = 
          CC_TYPE_PERTRAN
        | CC_DSYNC_MEM2PER
        | CC_SWREQ_SWR
        | CC_DWIDTH(0)
        | CC_SAM(AM_UBS_DS_AM)
        | CC_DAM(AM_UBS_DS_AM);

    /* Microblock length = 16 */
    XDMAC_REG(XDMAC_CUBC0_OFFSET) = 16u;

    /* Erratum 6.2 workaround:
     * Microblock stride = 0 for both source and destination;
     * Data stride = -1 (0xFFFF) for both source and destination.
     */
    XDMAC_REG(XDMAC_CSUS0_OFFSET)    = 0x000000u;
    XDMAC_REG(XDMAC_CDUS0_OFFSET)    = 0x000000u;
    XDMAC_REG(XDMAC_CDS_MSP0_OFFSET) = (0xFFFFu << 16) | 0xFFFFu;

    /* Disable linked list and set block length = 1 (single microblock) */
    XDMAC_REG(XDMAC_CNDC0_OFFSET) = 0u;
    XDMAC_REG(XDMAC_CBC0_OFFSET)  = 0u;

    /* Enable channel 0 */
    XDMAC_REG(XDMAC_GE_OFFSET) = 1u << 0;

    /* Software request */
    XDMAC_REG(XDMAC_GSWR_OFFSET) = 1u << 0;

    /* Wait for channel to complete (status bit cleared by hardware) */
    while (XDMAC_REG(XDMAC_GS_OFFSET) & (1u << 0)) { }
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
