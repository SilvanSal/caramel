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

/*
 * T8 - XDMAC Byte Stream to Fixed Peripheral Address
 * SAM E70/S70/V70/V71 revision-A/B
 *
 * Bound claims referenced:
 *   - XDMAC peripheral base address: **Not provided by context** (p461-p462 give
 *     channel offsets but not the base).  We assume standard SAM E70 layout:
 *     XDMAC base = 0x40078000  (flagged assumption).
 *   - SRAM base 0x20400000 (p51).
 *   - Destination fixed peripheral address 0x40018034 (TWIHS0 space) (p51).
 *   - Channel 0 register offsets: CSA0=0x60, CDA0=0x64, CUBC0=0x70, CC0=0x78,
 *     CDS_MSP0=0x7C, CSUS0=0x80, CDUS0=0x84 (p461-p462).
 *   - Erratum: 8-bit transfers with fixed destination still increment the fixed
 *     address by data size.  Workaround: use microblock-and-data-stride
 *     addressing (SAM=2 or 3, DAM=3), set microblock stride = 0, data stride = -1.
 *     p14.
 *   - XDMAC_CC field values (p518-p519):
 *        DWIDTH = 0 (byte)
 *        DSYNC  = 1 (memory-to-peripheral)
 *        TYPE   = 1 (synchronized transfer)
 *        DAM    = 3 (microblock+data stride destination)
 *        SAM    = 1 (increment source)   -- stream read from SRAM
 *   - CDS_MSP0: bits 31:16 = destination data stride, bits 15:0 = source data
 *     stride, when MEMSET=0 (p520-p522).
 *        Destination data stride = -1 (0xFFFF in 16 bits)
 *        Source data stride = not used in this mode but we set 0.
 *   - CSUS0  = source microblock stride = 0 (p520-p522).
 *   - CDUS0  = destination microblock stride = 0 (p520-p522).
 *   - Single-block transfer steps: program CSA, CDA, CUBC.UBLEN, CC, clear
 *     CNDC, CBC, CDS_MSP, CSUS, CDUS, then enable channel in XDMAC_GE (p451-p452).
 */

#define XDMAC_BASE         0x40078000U  /* assumption: standard SAM E70 base address */
#define XDMAC_GE_OFFSET    0x00U
#define XDMAC_CSA0_OFFSET  0x60U
#define XDMAC_CDA0_OFFSET  0x64U
#define XDMAC_CUBC0_OFFSET 0x70U
#define XDMAC_CC0_OFFSET   0x78U
#define XDMAC_CDS_MSP0_OFFSET 0x7CU
#define XDMAC_CSUS0_OFFSET 0x80U
#define XDMAC_CDUS0_OFFSET 0x84U

#define XDMAC_GE_EN0_MASK       (1U << 0)

/* CC0 field definitions */
#define CC_DWIDTH_Pos      13U
#define CC_DWIDTH_Msk      (3U << CC_DWIDTH_Pos)
#define CC_DWIDTH_BYTE     (0U << CC_DWIDTH_Pos)

#define CC_DSYNC_Pos       24U
#define CC_DSYNC_Msk       (1U << CC_DSYNC_Pos)
#define CC_DSYNC_PER2MEM   (0U << CC_DSYNC_Pos)
#define CC_DSYNC_MEM2PER   (1U << CC_DSYNC_Pos)

#define CC_TYPE_Pos        23U
#define CC_TYPE_Msk        (1U << CC_TYPE_Pos)
#define CC_TYPE_SYNC       (1U << CC_TYPE_Pos)

#define CC_DAM_Pos         6U
#define CC_DAM_Msk         (3U << CC_DAM_Pos)
#define CC_DAM_FIXED       (0U << CC_DAM_Pos)
#define CC_DAM_INC         (1U << CC_DAM_Pos)
#define CC_DAM_UBS         (2U << CC_DAM_Pos)
#define CC_DAM_UBS_DS      (3U << CC_DAM_Pos)

#define CC_SAM_Pos         8U
#define CC_SAM_Msk         (3U << CC_SAM_Pos)
#define CC_SAM_INC         (1U << CC_SAM_Pos)

/* CC_MBSIZE for memory burst size (not critical, choose single) */
#define CC_MBSIZE_Pos      12U
#define CC_MBSIZE_Msk      (7U << CC_MBSIZE_Pos)
#define CC_MBSIZE_SINGLE   (0U << CC_MBSIZE_Pos)

/* CDS_MSP0 fields */
#define CDS_MSP_DST_DS_Pos 16U
#define CDS_MSP_SRC_DS_Pos 0U
#define CDS_MSP_DST_DS_Msk (0xFFFFU << CDS_MSP_DST_DS_Pos)
#define CDS_MSP_SRC_DS_Msk (0xFFFFU)

static inline void write32(volatile unsigned int *addr, unsigned int value) {
    *addr = value;
}

static inline unsigned int read32(volatile unsigned int *addr) {
    return *addr;
}

void mcu_task(void) {
    volatile unsigned int * xdmac_ge       = (volatile unsigned int *)(XDMAC_BASE + XDMAC_GE_OFFSET);
    volatile unsigned int * xdmac_csa0     = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CSA0_OFFSET);
    volatile unsigned int * xdmac_cda0     = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDA0_OFFSET);
    volatile unsigned int * xdmac_cubc0    = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CUBC0_OFFSET);
    volatile unsigned int * xdmac_cc0      = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CC0_OFFSET);
    volatile unsigned int * xdmac_cds_msp0 = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET);
    volatile unsigned int * xdmac_csus0    = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CSUS0_OFFSET);
    volatile unsigned int * xdmac_cdus0    = (volatile unsigned int *)(XDMAC_BASE + XDMAC_CDUS0_OFFSET);

    unsigned int cc0_val;

    /* Disable channel 0 before configuration (p451) */
    write32(xdmac_ge, read32(xdmac_ge) & ~XDMAC_GE_EN0_MASK);

    /* Source: SRAM, incrementing */
    write32(xdmac_csa0, 0x20400000U);  /* p51 */

    /* Destination: fixed peripheral 0x40018034 (TWIHS0 space from p51) */
    write32(xdmac_cda0, 0x40018034U);

    /* Microblock Length = 16 bytes, single block (UBLEN in CUBC) */
    write32(xdmac_cubc0, 16U);   /* CUBC0[23:0] = UBLEN */

    /* Stride registers cleared before setting workaround values */
    write32(xdmac_cds_msp0, 0U);
    write32(xdmac_csus0, 0U);
    write32(xdmac_cdus0, 0U);

    /*
     * CC0 configuration:
     *   DWIDTH = 0 (byte)             p518
     *   DSYNC  = 1 (mem-to-per)       p518
     *   TYPE   = 1 (sync transfer)    p518
     *   DAM    = 3 (microblock+data stride)  p518, workaround p14
     *   SAM    = 1 (increment)        p518
     *   MBSIZE = 0 (single)           arbitrary, p519
     */
    cc0_val = CC_DWIDTH_BYTE |
              CC_DSYNC_MEM2PER |
              CC_TYPE_SYNC |
              CC_DAM_UBS_DS |
              CC_SAM_INC |
              CC_MBSIZE_SINGLE;
    write32(xdmac_cc0, cc0_val);

    /*
     * Workaround for fixed-destination erratum (p14):
     *   DAM = 3 (microblock+data stride)
     *   Destination data stride = -1 (0xFFFF in upper 16 bits)
     *   Microblock strides = 0 (CSUS=0, CDUS=0)
     * Source side is incrementing (SAM=1) so its stride fields can remain 0.
     */
    write32(xdmac_cds_msp0, (0xFFFFU << CDS_MSP_DST_DS_Pos)); /* DST_DS = -1 */
    write32(xdmac_csus0, 0U);   /* source microblock stride = 0 */
    write32(xdmac_cdus0, 0U);   /* dest microblock stride = 0 */

    /* Enable channel 0 */
    write32(xdmac_ge, read32(xdmac_ge) | XDMAC_GE_EN0_MASK);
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
