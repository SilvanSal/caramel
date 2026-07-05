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

/* Assumptions flagged as not supplied in the bound claims:
 *   - XDMAC peripheral base address assumed as 0x40078000 (typical SAM E70 map).
 *   - Peripheral clock for XDMAC assumed already enabled before this function runs.
 *   - Destination address 0x40018034 is a write-only 8-bit TWIHS0 register; no read-back needed.
 */

#define XDMAC_BASE       0x40078000u
#define SRAM_STREAM_ADDR 0x20400000u
#define DST_PERIPH_ADDR  0x40018034u
#define TRANSFER_BYTES   16u

/* XDMAC register offsets for channel 0 */
#define XDMAC_CIE_OFF     0x04u
#define XDMAC_GE_OFF      0x20u
#define XDMAC_CSA0_OFF    0x60u
#define XDMAC_CDA0_OFF    0x64u
#define XDMAC_CUBC0_OFF   0x70u
#define XDMAC_CC0_OFF     0x78u
#define XDMAC_CDS_MSP0_OFF 0x7Cu
#define XDMAC_CSUS0_OFF   0x80u
#define XDMAC_CDUS0_OFF   0x84u
#define XDMAC_GS_OFF      0x38u

/* GE register bit */
#define GE_EN0 (1u << 0)

/* CC register field values (from p518-p519) */
#define CC_DAM_FIXED         (0x0u << 8)  /* fixed destination */
#define CC_SAM_INCR          (0x1u << 10) /* incremented source */
#define CC_DWIDTH_BYTE       (0x0u << 12) /* byte transfer */
#define CC_DSYNC_MEM2PERIPH  (0x1u << 25) /* memory to peripheral */
#define CC_TYPE_SYNC         (0x1u << 23) /* synchronized transfer */

/* Assemble CC value */
#define XDMAC_CC0_VAL \
    (CC_DAM_FIXED | CC_SAM_INCR | CC_DWIDTH_BYTE | CC_DSYNC_MEM2PERIPH | CC_TYPE_SYNC)

/* Stride workaround for erratum: fixed destination + byte transfer still increments
   fixed address. Use microblock+data stride with microblock stride 0 and data stride -1. */
#define XDMAC_CC0_VAL_WITH_STRIDE \
    (CC_DAM_FIXED | \
     CC_SAM_INCR  | \
     CC_DWIDTH_BYTE | \
     CC_DSYNC_MEM2PERIPH | \
     CC_TYPE_SYNC   | \
     (0x3u << 8) |  /* DAM = 3 (microblock+data stride) */ \
     (0x3u << 10))  /* SAM = 3 (microblock+data stride), only source, but apply both per datasheet */

/* Override source back to incremented since we only need dest fixed */
#undef XDMAC_CC0_VAL
#define XDMAC_CC0_VAL \
    (CC_DAM_FIXED | \
     CC_SAM_INCR  | \
     CC_DWIDTH_BYTE | \
     CC_DSYNC_MEM2PERIPH | \
     CC_TYPE_SYNC   | \
     (0x3u << 8))   /* DAM = microblock+data stride, SAM = incremented (1) */   /* SAM bits: 0b01 incremented */

/* Proper SAM=1 and DAM=3 */
#define CC_DAM_MICROBLK_DATA_STRIDE (0x3u << 8)
#define CC_SAM_INCR_VAL             (0x1u << 10)
#define XDMAC_CC0_STRIDE_VAL \
    (CC_DAM_MICROBLK_DATA_STRIDE | CC_SAM_INCR_VAL | CC_DWIDTH_BYTE | CC_DSYNC_MEM2PERIPH | CC_TYPE_SYNC)

/* Data stride: destination data stride = -1 (0xFFFF), source data stride = 0 */
#define XDMAC_CDS_MSP0_DEST_STRIDE_NEG1 (0xFFFFu << 16)
#define XDMAC_CDS_MSP0_SRC_STRIDE_0     (0x0000u)
#define XDMAC_CDS_MSP0_VAL (XDMAC_CDS_MSP0_DEST_STRIDE_NEG1 | XDMAC_CDS_MSP0_SRC_STRIDE_0)

/* Microblock strides: destination = 0, source = 0 */
#define XDMAC_CSUS0_VAL 0u
#define XDMAC_CDUS0_VAL 0u

/* We must use 1 microblock of 16 bytes, single block transfer */
#define TRANSFER_UBLEN  (TRANSFER_BYTES)  /* number of bytes in microblock */
#define TRANSFER_NUMBLK 1u                 /* single block */

void mcu_task(void)
{
    volatile unsigned int * const xdmac = (volatile unsigned int *)XDMAC_BASE;

    /* 1. Disable all interrupts for channel 0 (optional safety) */
    xdmac[XDMAC_CIE_OFF / 4] = 0u;            /* clear any pending interrupt enables */

    /* 2. Set source address */
    xdmac[XDMAC_CSA0_OFF / 4] = SRAM_STREAM_ADDR;

    /* 3. Set destination address */
    xdmac[XDMAC_CDA0_OFF / 4] = DST_PERIPH_ADDR;

    /* 4. Program microblock length (UBLEN) in CUBC; NDBL = 0 for single block */
    xdmac[XDMAC_CUBC0_OFF / 4] = TRANSFER_UBLEN;  /* bits 23:0 = UBLEN, upper bits zero = single block */

    /* 5. Prepare channel control: DAM=3 (microblock+data stride), SAM=1 (incremented),
       DSYNC=1 (mem2periph), TYPE=1 (sync), DWIDTH=0 (byte) */
    volatile unsigned int cc_val = XDMAC_CC0_STRIDE_VAL;
    /* Ensure MEMSET = 0 (bit 22) by not setting it */
    xdmac[XDMAC_CC0_OFF / 4] = cc_val;

    /* 6. Configure data stride: destination data stride = -1, source data stride = 0 */
    xdmac[XDMAC_CDS_MSP0_OFF / 4] = XDMAC_CDS_MSP0_VAL;

    /* 7. Configure microblock strides: both set to 0 */
    xdmac[XDMAC_CSUS0_OFF / 4] = XDMAC_CSUS0_VAL;
    xdmac[XDMAC_CDUS0_OFF / 4] = XDMAC_CDUS0_VAL;

    /* 8. Enable channel 0 */
    xdmac[XDMAC_GE_OFF / 4] = GE_EN0;

    /* Transfer now executes asynchronously; polling or interrupt handling
       would be added by caller if required. */

    /* Optional: wait for transfer complete (not required but can be used for verification) */
    /* while (!(xdmac[XDMAC_GS_OFF / 4] & (1u << 0))); */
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
