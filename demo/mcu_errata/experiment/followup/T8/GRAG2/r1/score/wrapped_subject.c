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

/* XDMAC peripheral base address */
#define XDMAC_BASE       (0x40078000u)

/* Channel 0 register offsets */
#define XDMAC_CIE_OFF    0x10u
#define XDMAC_CID_OFF    0x14u
#define XDMAC_CIM_OFF    0x18u
#define XDMAC_CSA_OFF    0x60u
#define XDMAC_CDA_OFF    0x64u
#define XDMAC_CNDA_OFF   0x68u
#define XDMAC_CNDC_OFF   0x6Cu
#define XDMAC_CUBC_OFF   0x70u
#define XDMAC_CBC_OFF    0x74u
#define XDMAC_CC_OFF     0x78u
#define XDMAC_CDS_MSP_OFF 0x7Cu
#define XDMAC_CSUS_OFF   0x80u
#define XDMAC_CDUS_OFF   0x84u

/* Global XDMAC registers */
#define XDMAC_GTYP_OFF   0x00u
#define XDMAC_GCFG_OFF   0x04u
#define XDMAC_GWS_OFF    0x08u
#define XDMAC_GRS_OFF    0x0Cu
#define XDMAC_GE_OFF     0x1Cu
#define XDMAC_GD_OFF     0x20u
#define XDMAC_GS_OFF     0x24u
#define XDMAC_GRS_OFF2   0x28u /* Note: same offset as GRS in some docs, using unique name for clarity */
#define XDMAC_GWS_OFF2   0x2Cu

/* XDMAC_CC register bit definitions */
#define CC_TYPE_POS      0u
#define CC_TYPE_MSK      (1u << CC_TYPE_POS)
#define CC_TYPE_MEM2MEM  (0u << CC_TYPE_POS)
#define CC_TYPE_PER2MEM  (1u << CC_TYPE_POS)

#define CC_MBSIZE_POS    2u
#define CC_MBSIZE_MSK    (3u << CC_MBSIZE_POS)

#define CC_DSYNC_POS     4u
#define CC_DSYNC_MSK     (1u << CC_DSYNC_POS)
#define CC_DSYNC_PER2MEM (0u << CC_DSYNC_POS)
#define CC_DSYNC_MEM2PER (1u << CC_DSYNC_POS)

#define CC_SWREQ_POS     6u
#define CC_SWREQ_MSK     (1u << CC_SWREQ_POS)

#define CC_MEMSET_POS    7u
#define CC_MEMSET_MSK    (1u << CC_MEMSET_POS)

/* Byte 1 (bits 15:8): DWIDTH, SIF, DIF, CSIZE */
#define CC_DWIDTH_POS    8u
#define CC_DWIDTH_MSK    (3u << CC_DWIDTH_POS)
#define CC_DWIDTH_BYTE   (0u << CC_DWIDTH_POS)

#define CC_SIF_POS       10u
#define CC_SIF_MSK       (1u << CC_SIF_POS)

#define CC_DIF_POS       11u
#define CC_DIF_MSK       (1u << CC_DIF_POS)

#define CC_CSIZE_POS     12u
#define CC_CSIZE_MSK     (7u << CC_CSIZE_POS)

/* Byte 2 (bits 23:16): SAM, DAM, INITD, RDIP, WRIP */
#define CC_SAM_POS       16u
#define CC_SAM_MSK       (3u << CC_SAM_POS)
#define CC_SAM_FIXED     (0u << CC_SAM_POS)
#define CC_SAM_INCR      (1u << CC_SAM_POS)

#define CC_DAM_POS       18u
#define CC_DAM_MSK       (3u << CC_DAM_POS)
#define CC_DAM_FIXED     (2u << CC_DAM_POS)
#define CC_DAM_INCR      (1u << CC_DAM_POS)

#define CC_INITD_POS     21u
#define CC_INITD_MSK     (1u << CC_INITD_POS)

#define CC_RDIP_POS      22u
#define CC_RDIP_MSK      (1u << CC_RDIP_POS)

#define CC_WRIP_POS      23u
#define CC_WRIP_MSK      (1u << CC_WRIP_POS)

/* PERID field (bits 31:24) */
#define CC_PERID_POS     24u
#define CC_PERID_MSK     (0x7Fu << CC_PERID_POS)

/* Global register enable bit */
#define GE_EN_POS        0u
#define GE_EN_MSK        (1u << GE_EN_POS)

/* Helper to write to a 32-bit MMIO register */
static void write_reg(uint32_t base, uint32_t offset, uint32_t value) {
    volatile uint32_t *reg = (volatile uint32_t *)(base + offset);
    *reg = value;
}

/* Helper to read from a 32-bit MMIO register */
static uint32_t read_reg(uint32_t base, uint32_t offset) {
    volatile uint32_t *reg = (volatile uint32_t *)(base + offset);
    return *reg;
}

void mcu_task(void) {
    uint32_t src_addr      = 0x20400000u;
    uint32_t dst_addr      = 0x40018034u;
    uint32_t channel_mask  = 1u << 0;  /* channel 0 */

    /* Disable channel 0 (write to Global Channel Disable Register) */
    write_reg(XDMAC_BASE, XDMAC_GD_OFF, channel_mask);

    /* Configure source address (incrementing byte address) */
    write_reg(XDMAC_BASE, XDMAC_CSA_OFF, src_addr);

    /* Configure destination address (fixed peripheral address) */
    write_reg(XDMAC_BASE, XDMAC_CDA_OFF, dst_addr);

    /* Microblock Length: 16 bytes */
    write_reg(XDMAC_BASE, XDMAC_CUBC_OFF, 16u);

    /* Configure channel 0 control register:
     *   TYPE   = peripheral synchronized (1)
     *   DSYNC  = memory-to-peripheral (1)
     *   DWIDTH = 8 bits (0)
     *   SAM    = incrementing (1)
     *   DAM    = fixed (2)
     *   PERID  = 0 (no hardware handshake, software trigger only)
     *   MBSIZE = 0 (single transfer burst)
     *   SWREQ  = 0 (software request enable not set for HW sync; we use SW trigger)
     */
    uint32_t cc_val = 0u;
    cc_val |= CC_TYPE_PER2MEM;
    cc_val |= CC_DSYNC_MEM2PER;
    cc_val |= CC_DWIDTH_BYTE;
    cc_val |= CC_SAM_INCR;
    cc_val |= CC_DAM_FIXED;
    /* MBSIZE, SWREQ, MEMSET, SIF, DIF, CSIZE, PERID remain 0 */
    write_reg(XDMAC_BASE, XDMAC_CC_OFF, cc_val);

    /* Enable channel 0 (write to Global Channel Enable Register) */
    write_reg(XDMAC_BASE, XDMAC_GE_OFF, channel_mask);

    /* Issue software request to trigger the transfer */
    write_reg(XDMAC_BASE, XDMAC_GRS_OFF, channel_mask);

    /* Wait for transfer completion by polling status register */
    while (!(read_reg(XDMAC_BASE, XDMAC_GS_OFF) & channel_mask)) {
        /* wait */
    }

    /* Optionally clear the status bit for future use (write 1 to clear) */
    write_reg(XDMAC_BASE, XDMAC_GS_OFF, channel_mask);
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
