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

// ── Base addresses ──────────────────────────────────────────────────────────
#define XDMAC_BASE        0x40078000u   // ASSUMPTION: XDMAC peripheral base address not provided by claims

// ── XDMAC channel 0 register offsets (relative to XDMAC_BASE) ──────────────
// Global registers
#define XDMAC_GIE_OFF     0x0004u       // ASSUMPTION: GIE offset from typical XDMAC map
#define XDMAC_GE_OFF      0x0008u       // ASSUMPTION: GE offset from typical XDMAC map

// Per-channel registers (channel n: base + 0x40*n)
// For channel 0, the base offset is 0x40 (but cited offsets are absolute from XDMAC_BASE)
#define XDMAC_CIE0_OFF    0x003Cu      // ASSUMPTION: CIE0 offset from typical XDMAC map (0x3C + 0*0x40)
#define XDMAC_CSA0_OFF    0x0060u      // cite: [p461-p462, p51]
#define XDMAC_CDA0_OFF    0x0064u      // cite: [p461-p462, p51]
#define XDMAC_CNDC0_OFF   0x0068u      // cite: [p451-p452]
#define XDMAC_CUBC0_OFF   0x0070u      // cite: [p461-p462]
#define XDMAC_CBC0_OFF    0x0074u      // cite: [p451-p452]
#define XDMAC_CC0_OFF     0x0078u      // cite: [p518-p519, p14]
#define XDMAC_CDS_MSP0_OFF 0x007Cu     // cite: [p520-p522, p14]
#define XDMAC_CSUS0_OFF   0x0080u      // cite: [p451-p452, p521]
#define XDMAC_CDUS0_OFF   0x0084u      // cite: [p451-p452, p522]

// ── XDMAC_CC0 field masks and shifts ────────────────────────────────────────
#define CC_TYPE_POS       11u          // cite: TYPE field position from datasheet [p518]
#define CC_TYPE_MSK       (0x3u << CC_TYPE_POS)
#define CC_TYPE_VAL       (1u << CC_TYPE_POS)  // TYPE = 1 (PER_TRAN)  cite: [TYPE,1]

#define CC_DSYNC_POS      24u          // cite: [DSYNC,1] memory-to-peripheral
#define CC_DSYNC_MSK      (1u << CC_DSYNC_POS)
#define CC_DSYNC_VAL      (1u << CC_DSYNC_POS) // DSYNC = 1

#define CC_DWIDTH_POS     13u          // cite: [DWIDTH,0] BYTE
#define CC_DWIDTH_MSK     (0x7u << CC_DWIDTH_POS)
#define CC_DWIDTH_VAL     (0u << CC_DWIDTH_POS) // DWIDTH = 0

#define CC_SAM_POS        22u          // cite: [SAM,1] INCREMENTED_AM
#define CC_SAM_MSK        (0x3u << CC_SAM_POS)
#define CC_SAM_VAL        (1u << CC_SAM_POS)

#define CC_DAM_POS        16u          // cite: [DAM,3] UBS_DS_AM (data stride)
#define CC_DAM_MSK        (0x3u << CC_DAM_POS)
#define CC_DAM_VAL        (3u << CC_DAM_POS)

#define CC_MBSIZE_POS     8u           // cite: [MBSIZE,0] SINGLE
#define CC_MBSIZE_MSK     (0x7u << CC_MBSIZE_POS)
#define CC_MBSIZE_VAL     (0u << CC_MBSIZE_POS)

#define CC_CSIZE_POS      5u           // cite: [CSIZE,0] CHK_1
#define CC_CSIZE_MSK      (0x7u << CC_CSIZE_POS)
#define CC_CSIZE_VAL      (0u << CC_CSIZE_POS)

#define CC_SWREQ_POS      28u          // cite: [SWREQ,1] software request
#define CC_SWREQ_MSK      (1u << CC_SWREQ_POS)
#define CC_SWREQ_VAL      (1u << CC_SWREQ_POS)

// MEMSET = 0, SIF = 0, DIF = 0, PERID = 0  (default reset values)

#define CC0_VALUE ( \
    CC_TYPE_VAL   | CC_DSYNC_VAL | CC_DWIDTH_VAL | CC_SAM_VAL | \
    CC_DAM_VAL    | CC_MBSIZE_VAL | CC_CSIZE_VAL | CC_SWREQ_VAL \
)

// ── CDS_MSP0 field masks ────────────────────────────────────────────────────
#define CDS_MSP_SDS_POS  0u            // Source Data Stride: lower 16 bits  cite: [p520-p522]
#define CDS_MSP_DDS_POS 16u            // Destination Data Stride: upper 16 bits  cite: [p520-p522]
#define SDS_MSP_VAL      1u            // cite: [SDS_MSP,1] increment source by 1 data size
#define DDS_MSP_VAL      0xFFFFu       // cite: [DDS_MSP,-1] two's complement -1 in 16 bits

#define CDS_MSP0_VALUE   ((SDS_MSP_VAL << CDS_MSP_SDS_POS) | (DDS_MSP_VAL << CDS_MSP_DDS_POS))

// ── CUBC0: UBLEN=16 ─────────────────────────────────────────────────────────
#define CUBC0_VALUE       16u          // cite: [p461-p462]

// ── CIE0: BIE = 1, all other bits 0 ────────────────────────────────────────
#define CIE_BIE_POS       24u          // cite: [BIE] block interrupt enable
#define CIE0_VALUE        (1u << CIE_BIE_POS)

// ── GIE: IE0 = 1 ────────────────────────────────────────────────────────────
#define GIE_IE0_POS       0u           // cite: [IEx] enable channel 0 interrupt
#define GIE_VALUE         (1u << GIE_IE0_POS)

// ── GE: EN0 = 1 ─────────────────────────────────────────────────────────────
#define GE_EN0_POS        0u           // cite: [ENx] enable channel 0
#define GE_VALUE          (1u << GE_EN0_POS)

// ── Source and destination addresses from task ──────────────────────────────
#define SRC_ADDR          0x20400000u
#define DST_ADDR          0x40018034u

// ── Helper: volatile 32-bit write ──────────────────────────────────────────
static inline void mmio_write(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)addr = value;
}

// ── mcu_task: configure XDMAC channel 0 ────────────────────────────────────
void mcu_task(void) {
    // Step 1: Source address
    mmio_write(XDMAC_BASE + XDMAC_CSA0_OFF, SRC_ADDR);          // cite: [p461-p462, p51]

    // Step 2: Destination address
    mmio_write(XDMAC_BASE + XDMAC_CDA0_OFF, DST_ADDR);          // cite: [p461-p462, p51]

    // Step 3: Microblock length = 16 data items
    mmio_write(XDMAC_BASE + XDMAC_CUBC0_OFF, CUBC0_VALUE);      // cite: [p461-p462]

    // Step 4: Channel configuration (TYPE, DSYNC, DWIDTH, SAM, DAM, etc.)
    mmio_write(XDMAC_BASE + XDMAC_CC0_OFF, CC0_VALUE);          // cite: [p518-p519, p14]

    // Step 5 & 6: No overrides for next descriptor address or block count
    mmio_write(XDMAC_BASE + XDMAC_CNDC0_OFF, 0u);               // cite: [p451-p452]
    mmio_write(XDMAC_BASE + XDMAC_CBC0_OFF,  0u);               // cite: [p451-p452]

    // Step 7: Data stride for source (+1) and destination (-1) to workaround
    // erratum that increments fixed address in hardware
    mmio_write(XDMAC_BASE + XDMAC_CDS_MSP0_OFF, CDS_MSP0_VALUE);// cite: [p520-p522, p14]

    // Step 8 & 9: Subsampling disabled (SUBS=0, DUBS=0)
    mmio_write(XDMAC_BASE + XDMAC_CSUS0_OFF, 0u);               // cite: [p451-p452, p521]
    mmio_write(XDMAC_BASE + XDMAC_CDUS0_OFF, 0u);               // cite: [p451-p452, p522]

    // Step 10: Enable microblock done interrupt on channel 0
    mmio_write(XDMAC_BASE + XDMAC_CIE0_OFF, CIE0_VALUE);        // cite: [p451-p452]

    // Step 11: Enable channel 0 interrupt in global interrupt enable
    mmio_write(XDMAC_BASE + XDMAC_GIE_OFF, GIE_VALUE);          // cite: [p451-p452]

    // Step 12: Enable channel 0 in global enable
    mmio_write(XDMAC_BASE + XDMAC_GE_OFF, GE_VALUE);            // cite: [p451-p452]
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
