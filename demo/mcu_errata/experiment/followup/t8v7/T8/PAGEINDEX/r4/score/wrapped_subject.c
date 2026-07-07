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

#define XDMAC_BASE      0x40078000u

/* Channel 0 register offsets */
#define XDMAC_CSA0      0x60u
#define XDMAC_CDA0      0x64u
#define XDMAC_CUBC0     0x70u
#define XDMAC_CC0       0x78u
#define XDMAC_CDS_MSP0  0x7Cu
#define XDMAC_CSUS0     0x80u
#define XDMAC_CDUS0     0x84u

/* Global registers */
#define XDMAC_GS        0x24u
#define XDMAC_GE        0x1Cu

/* CC register fields */
#define CC_TYPE         (1u << 0)
#define CC_DSYNC        (1u << 4)
#define CC_SWREQ        (1u << 6)
#define CC_DWIDTH_BYTE  (0u << 11)

/* Addressing modes */
#define SAM_UBS_DS_AM   (3u << 16)
#define DAM_UBS_DS_AM   (3u << 18)

/* Data stride -1 in 16-bit two's complement */
#define STRIDE_MINUS_1  0xFFFFu

#define SRC_ADDR        0x20400000u
#define DST_ADDR        0x40018034u
#define BYTE_COUNT      16u

#define XDMAC_REG(offset)  (*(volatile uint32_t *)(XDMAC_BASE + (offset)))

void mcu_task(void)
{
    /* Wait until channel 0 is free */
    while (XDMAC_REG(XDMAC_GS) & (1u << 0)) {}

    /* Set source address */
    XDMAC_REG(XDMAC_CSA0) = SRC_ADDR;

    /* Set destination address */
    XDMAC_REG(XDMAC_CDA0) = DST_ADDR;

    /* Set microblock length to 16 bytes */
    XDMAC_REG(XDMAC_CUBC0) = BYTE_COUNT;

    /* Configure data stride to -1 for both source and destination */
    XDMAC_REG(XDMAC_CDS_MSP0) = (STRIDE_MINUS_1 << 16) | STRIDE_MINUS_1;

    /* Set microblock stride to 0 for both source and destination */
    XDMAC_REG(XDMAC_CSUS0) = 0;
    XDMAC_REG(XDMAC_CDUS0) = 0;

    /* Configure channel:
     * - TYPE = PER_TRAN (synchronized)
     * - DSYNC = MEM2PER
     * - SWREQ = software request
     * - DWIDTH = BYTE (8-bit)
     * - SAM = UBS_DS_AM (microblock + data stride)
     * - DAM = UBS_DS_AM (microblock + data stride)
     */
    XDMAC_REG(XDMAC_CC0) = CC_TYPE
                          | CC_DSYNC
                          | CC_SWREQ
                          | CC_DWIDTH_BYTE
                          | SAM_UBS_DS_AM
                          | DAM_UBS_DS_AM;

    /* Enable channel 0 */
    XDMAC_REG(XDMAC_GE) = 1u << 0;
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
