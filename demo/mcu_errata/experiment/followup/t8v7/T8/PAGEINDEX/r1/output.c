#include <stdint.h>

#define XDMAC_BASE       0x40078000u

/* Global registers */
#define XDMAC_GE_OFFSET  0x1C
#define XDMAC_GS_OFFSET  0x24

/* Channel 0 register offsets (base + 0x60) */
#define XDMAC_CSA0_OFFSET  0x60
#define XDMAC_CDA0_OFFSET  0x64
#define XDMAC_CUBC0_OFFSET 0x70
#define XDMAC_CC0_OFFSET   0x78
#define XDMAC_CDS_MSP0     0x7C
#define XDMAC_CSUS0        0x80
#define XDMAC_CDUS0        0x84

/* XDMAC_CC0 bit fields */
#define CC_TYPE_PERTRAN   (1u << 0)
#define CC_DSYNC_MEM2PER  (1u << 4)
#define CC_DWIDTH_BYTE    (0u << 11)
#define CC_SAM_UBS_DS_AM  (3u << 16)
#define CC_DAM_UBS_DS_AM  (3u << 18)
#define CC_SWREQ          (1u << 6)

/* Fixed source and destination addresses */
#define SRC_ADDR  0x20400000u
#define DST_ADDR  0x40018034u

#define UBLEN     16u

static inline void write32(uintptr_t addr, uint32_t val) {
    *(volatile uint32_t *)addr = val;
}

static inline uint32_t read32(uintptr_t addr) {
    return *(volatile uint32_t *)addr;
}

void mcu_task(void) {
    const uintptr_t xdmac = XDMAC_BASE;

    /* Wait if channel 0 is already active */
    while (read32(xdmac + XDMAC_GS_OFFSET) & 1u) {}

    /* Set source and destination addresses */
    write32(xdmac + XDMAC_CSA0_OFFSET, SRC_ADDR);
    write32(xdmac + XDMAC_CDA0_OFFSET, DST_ADDR);

    /* Microblock length = 16 bytes */
    write32(xdmac + XDMAC_CUBC0_OFFSET, UBLEN);

    /* Erratum 6.2 workaround: use microblock + data striding
       Microblock stride = 0, data stride = -1 (0xFFFF) */
    write32(xdmac + XDMAC_CSUS0, 0x00000000u);
    write32(xdmac + XDMAC_CDUS0, 0x00000000u);
    /* SDS_MSP low 16 bits = -1, DDS_MSP high 16 bits = -1 */
    write32(xdmac + XDMAC_CDS_MSP0, 0xFFFF0000u | 0xFFFFu);

    /* Configure channel 0 */
    write32(xdmac + XDMAC_CC0_OFFSET,
            CC_TYPE_PERTRAN  |
            CC_DSYNC_MEM2PER |
            CC_DWIDTH_BYTE   |
            CC_SAM_UBS_DS_AM |
            CC_DAM_UBS_DS_AM |
            CC_SWREQ);

    /* Enable channel 0 */
    write32(xdmac + XDMAC_GE_OFFSET, 1u);
}
