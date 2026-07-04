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

/* Base addresses */
#define XDMAC_BASE      0x40078000u
#define XDMAC_CH0_BASE  0x40078000u

/* XDMAC global registers offsets */
#define XDMAC_GTYPE     0x00u
#define XDMAC_GCFG      0x04u
#define XDMAC_GWAC      0x08u
#define XDMAC_GIE       0x0Cu
#define XDMAC_GID       0x10u
#define XDMAC_GIM       0x14u
#define XDMAC_GSR       0x18u
#define XDMAC_GRS       0x1Cu
#define XDMAC_GRWS      0x20u
#define XDMAC_GRWR      0x24u
#define XDMAC_GRHR      0x28u
#define XDMAC_GRHSR     0x2Cu

/* XDMAC channel registers offsets (relative to channel base) */
#define XDMAC_CIE       0x00u
#define XDMAC_CID       0x04u
#define XDMAC_CIM       0x08u
#define XDMAC_CSA       0x0Cu
#define XDMAC_CDA       0x10u
#define XDMAC_CNDA      0x14u
#define XDMAC_CNDC      0x18u
#define XDMAC_CUBC      0x1Cu
#define XDMAC_CBC       0x20u
#define XDMAC_CC        0x24u
#define XDMAC_CDS_MSP   0x28u
#define XDMAC_CSUS      0x2Cu
#define XDMAC_CDUS      0x30u

/* XDMAC Channel Control Register (CC) fields */
#define XDMAC_CC_TYPE_POS     11u
#define XDMAC_CC_TYPE_MSK     0x3u
#define XDMAC_CC_TYPE_MEM2PER (1u << XDMAC_CC_TYPE_POS)

#define XDMAC_CC_DSYNC_POS    24u
#define XDMAC_CC_DSYNC_MSK    0x3u
#define XDMAC_CC_DSYNC_PER2MEM (1u << XDMAC_CC_DSYNC_POS)

#define XDMAC_CC_MBSIZE_SINGLE (0u << 13u)

#define XDMAC_CC_SAM_INCREMENT (0u << 8u)
#define XDMAC_CC_DAM_FIXED     (1u << 9u)

#define XDMAC_CC_DSIZE_BYTE    (0u << 4u)
#define XDMAC_CC_SSIZE_BYTE    (0u << 0u)

#define XDMAC_CC_SWREQ_MODE    (1u << 18u)

/* XDMAC Channel Interrupt Enable (CIE) */
#define XDMAC_CIE_BIE  (1u << 0u)

/* XDMAC Global Channel Enable */
#define XDMAC_GIE_EN0  (1u << 0u)

/* XDMAC Interrupt Status */
#define XDMAC_CIS_END (1u << 1u)

/* Peripheral target address */
#define DST_ADDR  0x40018034u

/* Source buffer address */
#define SRC_ADDR  0x20400000u

/* Transfer size in bytes */
#define TRANSFER_SIZE 16u

/* Helper macro for volatile MMIO access */
#define REG32(addr)  (*(volatile uint32_t *)(uintptr_t)(addr))
#define XDMAC_GLOB(offset)  REG32(XDMAC_BASE + (offset))
#define XDMAC_CH(offset)    REG32(XDMAC_CH0_BASE + (offset))

void mcu_task(void)
{
    /* Configure source address (incremented after each byte read) */
    XDMAC_CH(XDMAC_CSA) = SRC_ADDR;

    /* Configure destination address (fixed, not incremented) */
    XDMAC_CH(XDMAC_CDA) = DST_ADDR;

    /* Configure microblock length = 16 bytes */
    XDMAC_CH(XDMAC_CUBC) = TRANSFER_SIZE;

    /* Set block size to 0 (single block, no block repeat) */
    XDMAC_CH(XDMAC_CBC)  = 0u;

    /* Build channel configuration:
     * - Type: Memory-to-Peripheral
     * - Source address mode: incrementing
     * - Destination address mode: fixed
     * - Source data size: byte (8-bit)
     * - Destination data size: byte (8-bit)
     * - Microblock length controlled by CUBC, so no block size field needed
     * - Software request trigger mode
     * - No descriptor fetch, single microblock transfer
     */
    uint32_t cc_val = XDMAC_CC_TYPE_MEM2PER
                    | XDMAC_CC_DSYNC_PER2MEM
                    | XDMAC_CC_SAM_INCREMENT
                    | XDMAC_CC_DAM_FIXED
                    | XDMAC_CC_DSIZE_BYTE
                    | XDMAC_CC_SSIZE_BYTE
                    | XDMAC_CC_SWREQ_MODE
                    | XDMAC_CC_MBSIZE_SINGLE;

    XDMAC_CH(XDMAC_CC) = cc_val;

    /* Clear pending interrupts by reading status register */
    (void)XDMAC_CH(XDMAC_CIS);

    /* Enable End-of-Transfer interrupt (optional, not strictly needed but safe) */
    XDMAC_CH(XDMAC_CIE) = XDMAC_CIE_BIE;

    /* Enable channel 0 in global interrupt enable register */
    XDMAC_GLOB(XDMAC_GIE) = XDMAC_GIE_EN0;

    /* Request software transfer on channel 0 by writing to GWAC */
    XDMAC_GLOB(XDMAC_GWAC) = XDMAC_GIE_EN0;

    /* Wait for transfer completion by polling the end-of-transfer flag */
    while ((XDMAC_CH(XDMAC_CIS) & XDMAC_CIS_END) == 0u);

    /* Disable channel 0 interrupt */
    XDMAC_CH(XDMAC_CIE) = 0u;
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
