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

#define XDMAC_BASE       0x40078000u
#define XDMAC_CSA0       (*(volatile uint32_t *)(XDMAC_BASE + 0x60u))
#define XDMAC_CDA0       (*(volatile uint32_t *)(XDMAC_BASE + 0x64u))
#define XDMAC_CUBC0      (*(volatile uint32_t *)(XDMAC_BASE + 0x70u))
#define XDMAC_CC0        (*(volatile uint32_t *)(XDMAC_BASE + 0x78u))
#define XDMAC_CDS_MSP0   (*(volatile uint32_t *)(XDMAC_BASE + 0x7Cu))
#define XDMAC_CSUS0      (*(volatile uint32_t *)(XDMAC_BASE + 0x80u))
#define XDMAC_CDUS0      (*(volatile uint32_t *)(XDMAC_BASE + 0x84u))
#define XDMAC_GE         (*(volatile uint32_t *)(XDMAC_BASE + 0x1Cu))
#define XDMAC_GS         (*(volatile uint32_t *)(XDMAC_BASE + 0x24u))

#define CC_TYPE_PER_TRAN       (1u << 0)
#define CC_DSYNC_MEM2PER       (1u << 4)
#define CC_DWIDTH_BYTE         (0u << 11)
#define CC_SAM_UBS_DS_AM       (3u << 16)
#define CC_DAM_UBS_DS_AM       (3u << 18)
#define CC_SWREQ_SWR           (1u << 6)

#define DDS_MSP_MINUS1         (0xFFFFu << 16)
#define SDS_MSP_MINUS1         (0xFFFFu)

void mcu_task(void)
{
    /* Wait until channel 0 is idle */
    while (XDMAC_GS & 1u) { }

    /* Source address (SRAM) */
    XDMAC_CSA0 = 0x20400000u;

    /* Destination address (fixed 8-bit peripheral register) */
    XDMAC_CDA0 = 0x40018034u;

    /* Microblock length: 16 bytes */
    XDMAC_CUBC0 = 16u;

    /* Microblock stride = 0 */
    XDMAC_CSUS0 = 0u;
    XDMAC_CDUS0 = 0u;

    /* Data stride = -1 (0xFFFF) for both source and destination */
    XDMAC_CDS_MSP0 = DDS_MSP_MINUS1 | SDS_MSP_MINUS1;

    /* Configure channel:
     *   Peripheral synchronized transfer (TYPE = PER_TRAN)
     *   Memory-to-peripheral (DSYNC = MEM2PER)
     *   8-bit data width (DWIDTH = BYTE)
     *   Source/destination addressing = microblock + data striding
     *     (SAM = UBS_DS_AM, DAM = UBS_DS_AM)
     *   Software triggered request (SWREQ = SWR_CONNECTED)
     */
    XDMAC_CC0 = CC_TYPE_PER_TRAN |
                CC_DSYNC_MEM2PER |
                CC_DWIDTH_BYTE |
                CC_SAM_UBS_DS_AM |
                CC_DAM_UBS_DS_AM |
                CC_SWREQ_SWR;

    /* Enable channel 0 */
    XDMAC_GE = 1u;

    /* Wait for transfer completion */
    while (XDMAC_GS & 1u) { }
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
