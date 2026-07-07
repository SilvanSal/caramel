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

/* XDMAC Base Address */
#define XDMAC_BASE      0x40078000u

/* XDMAC Channel 0 Register Offsets (n=0) */
#define XDMAC_CSA0_OFF   0x60u
#define XDMAC_CDA0_OFF   0x64u
#define XDMAC_CUBC0_OFF  0x70u
#define XDMAC_CC0_OFF    0x78u
#define XDMAC_CDS_MSP0_OFF 0x7Cu
#define XDMAC_CSUS0_OFF  0x80u
#define XDMAC_CDUS0_OFF  0x84u

/* XDMAC Global Register Offsets */
#define XDMAC_GE_OFF     0x1Cu
#define XDMAC_GS_OFF     0x24u
#define XDMAC_GSWR_OFF   0x38u

/* Pointers to XDMAC registers */
#define REG(x) (*(volatile uint32_t *)(XDMAC_BASE + (x)))

/* XDMAC_GE bit for channel 0 */
#define GE_EN0  (1u << 0)

/* XDMAC_GSWR bit for channel 0 */
#define GSWR_SWREQ0 (1u << 0)

/* XDMAC_GS bit for channel 0 */
#define GS_ST0  (1u << 0)

/* XDMAC_CC0 bit field definitions */
#define CC_TYPE_PER_TRAN     (1u << 0)
#define CC_DSYNC_MEM2PER     (1u << 4)
#define CC_DWIDTH_BYTE       (0u << 11)  /* 0 = BYTE */
#define CC_SAM_UBS_DS_AM     (3u << 16)  /* 3 = UBS_DS_AM */
#define CC_DAM_UBS_DS_AM     (3u << 18)  /* 3 = UBS_DS_AM */
#define CC_SWREQ_SOFTWARE    (1u << 6)

/* Source and destination addresses */
#define SRC_ADDR  0x20400000u
#define DST_ADDR  0x40018034u

/* Microblock length: 16 bytes */
#define UBLEN_VAL  16u

/* Erratum 6.2 workaround values */
#define STRIDE_0     0x000000u               /* microblock stride = 0 */
#define DATA_STRIDE_NEG1_SRC  0xFFFFu        /* SDS_MSP = -1 (0xFFFF) */
#define DATA_STRIDE_NEG1_DST  0xFFFF0000u    /* DDS_MSP = -1 in upper 16 bits */

void mcu_task(void)
{
    /* 1. Write source address */
    REG(XDMAC_CSA0_OFF) = SRC_ADDR;

    /* 2. Write destination address */
    REG(XDMAC_CDA0_OFF) = DST_ADDR;

    /* 3. Set microblock length (16 bytes) */
    REG(XDMAC_CUBC0_OFF) = UBLEN_VAL;

    /* 4. Apply erratum 6.2 workaround: configure striding */
    /* Source microblock stride = 0 */
    REG(XDMAC_CSUS0_OFF) = STRIDE_0;
    /* Destination microblock stride = 0 */
    REG(XDMAC_CDUS0_OFF) = STRIDE_0;
    /* Data stride: SDS_MSP = -1, DDS_MSP = -1 */
    REG(XDMAC_CDS_MSP0_OFF) = DATA_STRIDE_NEG1_DST | DATA_STRIDE_NEG1_SRC;

    /* 5. Configure channel 0 with workaround addressing modes */
    REG(XDMAC_CC0_OFF) =
        CC_TYPE_PER_TRAN |              /* Peripheral transfer */
        CC_DSYNC_MEM2PER |              /* Memory to peripheral */
        CC_DWIDTH_BYTE |                /* 8-bit data width */
        CC_SAM_UBS_DS_AM |             /* Source: UBS_DS_AM (workaround) */
        CC_DAM_UBS_DS_AM |             /* Destination: UBS_DS_AM (workaround) */
        CC_SWREQ_SOFTWARE;              /* Software request */

    /* 6. Enable channel 0 */
    REG(XDMAC_GE_OFF) = GE_EN0;

    /* 7. Trigger software request on channel 0 */
    REG(XDMAC_GSWR_OFF) = GSWR_SWREQ0;

    /* 8. Wait for transfer to complete (channel status bit cleared by hardware) */
    while (REG(XDMAC_GS_OFF) & GS_ST0) {
        /* Poll until channel 0 is no longer active */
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
