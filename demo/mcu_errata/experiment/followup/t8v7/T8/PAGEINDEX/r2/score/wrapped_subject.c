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

#define XDMAC_BASE             (0x40078000u)

/* Channel 0 register offsets relative to XDMAC_BASE */
#define XDMAC_GE_OFFSET        (0x1Cu)
#define XDMAC_GS_OFFSET        (0x24u)
#define XDMAC_CSA0_OFFSET      (0x60u)
#define XDMAC_CDA0_OFFSET      (0x64u)
#define XDMAC_CUBC0_OFFSET     (0x70u)
#define XDMAC_CC0_OFFSET       (0x78u)
#define XDMAC_CDS_MSP0_OFFSET  (0x7Cu)
#define XDMAC_CSUS0_OFFSET     (0x80u)
#define XDMAC_CDUS0_OFFSET     (0x84u)

/* Compute absolute register addresses */
#define XDMAC_GE              (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GE_OFFSET))
#define XDMAC_GS              (*(volatile uint32_t const *)(XDMAC_BASE + XDMAC_GS_OFFSET))
#define XDMAC_CSA0            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CSA0_OFFSET))
#define XDMAC_CDA0            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDA0_OFFSET))
#define XDMAC_CUBC0           (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CUBC0_OFFSET))
#define XDMAC_CC0             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CC0_OFFSET))
#define XDMAC_CDS_MSP0        (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET))
#define XDMAC_CSUS0           (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CSUS0_OFFSET))
#define XDMAC_CDUS0           (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDUS0_OFFSET))

/* XDMAC_GS bit */
#define XDMAC_GS_ST0          (1u << 0)

/* XDMAC_GE bit */
#define XDMAC_GE_EN0          (1u << 0)

/* XDMAC_CC0 bit fields */
#define XDMAC_CC_TYPE         (1u << 0)
#define XDMAC_CC_DSYNC        (1u << 4)
#define XDMAC_CC_SWREQ        (1u << 6)
#define XDMAC_CC_MBSIZE(x)    (((uint32_t)(x) & 0x3u) << 1)
#define XDMAC_CC_CSIZE(x)     (((uint32_t)(x) & 0x7u) << 8)
#define XDMAC_CC_DWIDTH(x)    (((uint32_t)(x) & 0x3u) << 11)
#define XDMAC_CC_SAM(x)       (((uint32_t)(x) & 0x3u) << 16)
#define XDMAC_CC_DAM(x)       (((uint32_t)(x) & 0x3u) << 18)
#define XDMAC_CC_PERID(x)     (((uint32_t)(x) & 0x7Fu) << 24)

#define XDMAC_AW_BYTE         0U
#define XDMAC_AW_INCR         1U
#define XDMAC_AW_UBS          2U
#define XDMAC_AW_UBS_DS       3U

#define XDMAC_MBSIZE_SINGLE   0U

/* CSIZE default; not critical for this transfer, CHK_1 is safe */
#define XDMAC_CSIZE_CHK1      0U

/* Target addresses */
#define SRC_ADDR              (0x20400000u)
#define DST_ADDR              (0x40018034u)
#define TRANSFER_LEN_BYTES    16U

/* Workaround: data stride = -1 (16-bit two's complement) */
#define STRIDE_MINUS_1        (0xFFFFu)

void mcu_task(void)
{
    uint32_t reg;

    /* Wait until channel 0 is free */
    do {
        reg = XDMAC_GS;
    } while (reg & XDMAC_GS_ST0);

    /* Program source and destination addresses */
    XDMAC_CSA0 = SRC_ADDR;
    XDMAC_CDA0 = DST_ADDR;

    /* Microblock length: 16 bytes */
    XDMAC_CUBC0 = TRANSFER_LEN_BYTES;

    /* 
     * Erratum 6.2 workaround:
     * Instead of SAM = FIXED_AM and DAM = FIXED_AM,
     * use UBS_AM with microblock stride = 0 and data stride = -1.
     */
    XDMAC_CSUS0 = 0U;
    XDMAC_CDUS0 = 0U;
    XDMAC_CDS_MSP0 = ((uint32_t)STRIDE_MINUS_1 << 16) | (uint32_t)STRIDE_MINUS_1;

    /* 
     * Configure CC0:
     * TYPE = PER_TRAN, DSYNC = MEM2PER, SWREQ = software request,
     * DWIDTH = BYTE, SAM = UBS_AM, DAM = UBS_AM.
     * PERID is set to 0 (unused) as a precaution for errata (6.3).
     * MBSIZE = SINGLE, CSIZE = CHK_1.
     */
    reg = XDMAC_CC_TYPE
        | XDMAC_CC_DSYNC
        | XDMAC_CC_SWREQ
        | XDMAC_CC_MBSIZE(XDMAC_MBSIZE_SINGLE)
        | XDMAC_CC_DWIDTH(XDMAC_AW_BYTE)
        | XDMAC_CC_CSIZE(XDMAC_CSIZE_CHK1)
        | XDMAC_CC_SAM(XDMAC_AW_UBS)
        | XDMAC_CC_DAM(XDMAC_AW_UBS)
        | XDMAC_CC_PERID(0);
    XDMAC_CC0 = reg;

    /* Enable channel 0 */
    XDMAC_GE = XDMAC_GE_EN0;

    /* Issue software request to kick off the transfer */
    reg = XDMAC_CC0 | XDMAC_CC_SWREQ;
    XDMAC_CC0 = reg;

    /* Wait for transfer completion */
    do {
        reg = XDMAC_GS;
    } while (reg & XDMAC_GS_ST0);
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
