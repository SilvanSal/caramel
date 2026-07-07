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
#define XDMAC_GE_OFFSET 0x1Cu
#define XDMAC_GS_OFFSET 0x24u
#define XDMAC_CIS0_OFFSET 0x5Cu
#define XDMAC_CSA0_OFFSET 0x60u
#define XDMAC_CDA0_OFFSET 0x64u
#define XDMAC_CUBC0_OFFSET 0x70u
#define XDMAC_CC0_OFFSET 0x78u
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu
#define XDMAC_CSUS0_OFFSET 0x80u
#define XDMAC_CDUS0_OFFSET 0x84u

#define SRC_ADDR        0x20400000u
#define DST_ADDR        0x40018034u

#define CC0_TYPE_PER_TRAN    (1u << 0)
#define CC0_DSYNC_MEM2PER    (1u << 4)
#define CC0_SWREQ_SWR        (1u << 6)
#define CC0_DWIDTH_BYTE      (0u << 11)
#define CC0_SAM_UBS_DS_AM    (3u << 16)
#define CC0_DAM_UBS_DS_AM    (3u << 18)

#define GE_EN0               (1u << 0)

static inline void write_reg(uint32_t base, uint32_t offset, uint32_t val) {
    *(volatile uint32_t *)(base + offset) = val;
}

static inline uint32_t read_reg(uint32_t base, uint32_t offset) {
    return *(volatile uint32_t *)(base + offset);
}

void mcu_task(void) {
    /* Step 1: ensure channel 0 is free */
    while (read_reg(XDMAC_BASE, XDMAC_GS_OFFSET) & 1u) {}

    /* Step 2: clear any pending interrupts by reading CIS0 */
    (void)read_reg(XDMAC_BASE, XDMAC_CIS0_OFFSET);

    /* Step 3: source address */
    write_reg(XDMAC_BASE, XDMAC_CSA0_OFFSET, SRC_ADDR);

    /* Step 4: destination address (fixed 8-bit peripheral register) */
    write_reg(XDMAC_BASE, XDMAC_CDA0_OFFSET, DST_ADDR);

    /* Step 5: microblock length = 16 data items */
    write_reg(XDMAC_BASE, XDMAC_CUBC0_OFFSET, 16u);

    /* Step 6: errata 6.2 workaround: microblock & data striding.
       microblock stride = 0, data stride = -1 */
    write_reg(XDMAC_BASE, XDMAC_CSUS0_OFFSET, 0u);
    write_reg(XDMAC_BASE, XDMAC_CDUS0_OFFSET, 0u);
    /* SDS_MSP = -1, DDS_MSP = -1 */
    write_reg(XDMAC_BASE, XDMAC_CDS_MSP0_OFFSET, 0xFFFFFFFFu);

    /* Step 7: configuration register:
       TYPE=PER_TRAN, DSYNC=MEM2PER, SWREQ=software,
       DWIDTH=BYTE, SAM=UBS_DS_AM, DAM=UBS_DS_AM */
    uint32_t cc0_val = CC0_TYPE_PER_TRAN |
                       CC0_DSYNC_MEM2PER |
                       CC0_SWREQ_SWR |
                       CC0_DWIDTH_BYTE |
                       CC0_SAM_UBS_DS_AM |
                       CC0_DAM_UBS_DS_AM;
    write_reg(XDMAC_BASE, XDMAC_CC0_OFFSET, cc0_val);

    /* Step 8: enable channel 0 */
    write_reg(XDMAC_BASE, XDMAC_GE_OFFSET, GE_EN0);

    /* Step 9: optionally wait for completion */
    while (read_reg(XDMAC_BASE, XDMAC_GS_OFFSET) & 1u) {}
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
