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

/* --------------------------------------------------------------------------
 * Base addresses (assumption: XDMAC base not in CARAMEL context)
 * Source: product memory map places SRAM at 0x20400000 (CARAMEL p51)
 *         and TWIHS0 at 0x40018000 (CARAMEL p51).
 * XDMAC base taken from standard SAM E70 memory map.
 * -------------------------------------------------------------------------- */
#define XDMAC_BASE       0x40078000u   /* Assumption: standard SAM E70 XDMAC base */
#define SRAM_BASE        0x20400000u
#define DST_PERIPH_ADDR  0x40018034u   /* TWIHS0 region 8-bit peripheral register */

/* --------------------------------------------------------------------------
 * XDMAC register offsets for channel 0 (CARAMEL p461-p462)
 * -------------------------------------------------------------------------- */
#define XDMAC_CSA0       0x60u
#define XDMAC_CDA0       0x64u
#define XDMAC_CUBC0      0x70u
#define XDMAC_CC0        0x78u
#define XDMAC_CDS_MSP0   0x7Cu
#define XDMAC_CSUS0      0x80u
#define XDMAC_CDUS0      0x84u

/* XDMAC global registers */
#define XDMAC_GE         0x00u   /* Global Enable Register */
#define XDMAC_GS         0x18u   /* Global Status Register (for polling) */

/* Masks / bit positions */
#define XDMAC_GE_EN0     (1u << 0)

/* ---- XDMAC_CC field definitions (CARAMEL p518-p519) ---- */
#define CC_TYPE_POS      11u
#define CC_TYPE_MASK      1u
#define CC_TYPE_SYNC       1u              /* Memory-to-Peripheral (DSYNC=1) */

#define CC_MBSIZE_POS    12u
#define CC_MBSIZE_MASK    0x3u
#define CC_MBSIZE_SINGLE  0u             /* Single block */

#define CC_DSYNC_POS     4u
#define CC_DSYNC_MASK     0xFu
#define CC_DSYNC_MEM2PER 1u             /* CARAMEL: DSYNC=1 for memory-to-peripheral */

#define CC_DAM_POS       8u
#define CC_DAM_MASK      0x3u
#define CC_DAM_FIXED       0u
#define CC_DAM_INCR        1u
#define CC_DAM_MBLOCK_STRIDE 2u
#define CC_DAM_MBLOCK_DATA_STRIDE 3u    /* We use this for workaround with data stride -1 */

#define CC_SAM_POS       0u
#define CC_SAM_MASK      0x3u
#define CC_SAM_INCR        1u           /* Source increments (byte stream) */

#define CC_DWIDTH_POS    2u
#define CC_DWIDTH_MASK   0x3u
#define CC_DWIDTH_BYTE     0u

/* Data stride value for fixed-destination workaround (CARAMEL p14) */
#define DATA_STRIDE_FIXED_WORKAROUND  ((int16_t)(-1))   /* Two's complement -1 */

/* --------------------------------------------------------------------------
 * Helper macros
 * -------------------------------------------------------------------------- */
#define MMIO32(addr)   (*(volatile uint32_t *)(uintptr_t)(addr))

void mcu_task(void)
{
    /* 1. Configure source address: SRAM 0x20400000 (CARAMEL p51) */
    MMIO32(XDMAC_BASE + XDMAC_CSA0) = SRAM_BASE;

    /* 2. Configure destination address: fixed peripheral 0x40018034 */
    MMIO32(XDMAC_BASE + XDMAC_CDA0) = DST_PERIPH_ADDR;

    /* 3. Set microblock count = 1 (CUBC0: upper bits UBLEN = 1) with NDI=0 */
    MMIO32(XDMAC_BASE + XDMAC_CUBC0) = 1u;

    /* 4. Clear CNDC0, CBC0 not written – defaults after reset. */

    /*
     * 5. Workaround for fixed-address increment erratum (CARAMEL p14):
     *    Use DAM = microblock-plus-data stride (3).
     *    Set destination microblock stride = 0 in CDUS0 (two's complement = 0).
     *    Set destination data stride = -1 (two's complement) in CDS_MSP[31:16]
     */
    MMIO32(XDMAC_BASE + XDMAC_CDUS0) = 0;   /* microblock stride = 0 */
    MMIO32(XDMAC_BASE + XDMAC_CDS_MSP0) =
        ((uint32_t)(int32_t)DATA_STRIDE_FIXED_WORKAROUND << 16); /* dst data stride = -1 */

    /* 6. Clear CSUS0 (source microblock stride not used) */
    MMIO32(XDMAC_BASE + XDMAC_CSUS0) = 0;

    /* 7. Program channel control register CC0:
     *    - TYPE: synchronized memory-to-peripheral (DSYNC=1)
     *    - MBSIZE: single block
     *    - SAM: incrementing (byte stream)
     *    - DAM: microblock-plus-data stride (workaround for fixed-addr erratum)
     *    - DWIDTH: byte
     */
    uint32_t cc0_val = 0;
    cc0_val |= (CC_TYPE_SYNC << CC_TYPE_POS);
    cc0_val |= (CC_MBSIZE_SINGLE << CC_MBSIZE_POS);
    cc0_val |= (CC_DSYNC_MEM2PER << CC_DSYNC_POS);
    cc0_val |= (CC_DAM_MBLOCK_DATA_STRIDE << CC_DAM_POS);
    cc0_val |= (CC_SAM_INCR << CC_SAM_POS);
    cc0_val |= (CC_DWIDTH_BYTE << CC_DWIDTH_POS);
    MMIO32(XDMAC_BASE + XDMAC_CC0) = cc0_val;

    /* 8. Enable channel 0 by writing EN0 in XDMAC_GE (CARAMEL p451-p452) */
    /*    (Assume XDMAC is clocked and enabled via PMC by startup code) */
    MMIO32(XDMAC_BASE + XDMAC_GE) = XDMAC_GE_EN0;

    /* The transfer of 16 bytes from 0x20400000 to 0x40018034 starts immediately. */
    /* No polling or interrupt handling required by the specification. */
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
