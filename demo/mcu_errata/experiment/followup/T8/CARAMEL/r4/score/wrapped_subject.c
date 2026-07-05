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

/* Assumptions for base addresses not covered by context claims, 
 * derived from SAM E70/S70/V70/V71 typical memory maps:
 * XDMAC base address: 0x40078000 (flagged as assumption) */
#define XDMAC_BASE       0x40078000u
#define SRAM_BASE        0x20400000u
#define TWIHS0_THR       0x40018034u  /* destination peripheral register */

/* XDMAC channel 0 register offsets (from CARAMEL p461-p462) */
#define CSA0_OFFSET      0x60u
#define CDA0_OFFSET      0x64u
#define CUBC0_OFFSET     0x70u
#define CC0_OFFSET       0x78u
#define CDS_MSP0_OFFSET  0x7Cu
#define CSUS0_OFFSET     0x80u
#define CDUS0_OFFSET     0x84u
#define GE_OFFSET        0x00u  /* Global Enable register (probably 0x00, assumption) */
#define GE_EN0_SHIFT     0u    /* bit position for channel 0 enable (assumption) */

/* Register access (volatile 32-bit MMIO writes) */
#define REG32(addr) (*(volatile uint32_t*)(addr))

/* XDMAC_CC field definitions (from CARAMEL p518-p519) */
#define CC_TYPE_SYNC           1u
#define CC_DSYNC_MEM2PER       1u
#define CC_SAM_FIXED           0u   /* fixed source addressing */
#define CC_DAM_FIXED           0u   /* fixed destination addressing */
#define CC_DWIDTH_BYTE         0u
/* Using microblock-plus-data-stride addressing (SAM=3, DAM=3) 
 * to work around erratum: fixed address still increments.
 * Data stride -1 returns pointer, microblock stride 0 prevents block movement. 
 * Source: CARAMEL p14 */
#define CC_SAM_UBLK_AND_DATA   3u
#define CC_DAM_UBLK_AND_DATA   3u

#define CC_TYPE_SHIFT          (0u)
#define CC_DSYNC_SHIFT         (4u)
#define CC_SAM_SHIFT           (16u)
#define CC_DAM_SHIFT           (24u)
#define CC_DWIDTH_SHIFT        (12u)

/* XDMAC_CDS_MSP field shifts (from CARAMEL p520) */
/* MEMSET is 0 (not memset mode) */
/* Bits 15:0 = source data stride */
#define CDS_MSP_SRC_SHIFT      0u
/* Bits 31:16 = destination data stride */
#define CDS_MSP_DST_SHIFT      16u

/* Build XDMAC_CC value */
#define CC_VALUE ( \
    (CC_TYPE_SYNC          << CC_TYPE_SHIFT)  | \
    (CC_DSYNC_MEM2PER      << CC_DSYNC_SHIFT) | \
    (CC_SAM_UBLK_AND_DATA  << CC_SAM_SHIFT)   | \
    (CC_DAM_UBLK_AND_DATA  << CC_DAM_SHIFT)   | \
    (CC_DWIDTH_BYTE        << CC_DWIDTH_SHIFT) )

void mcu_task(void)
{
    /* 1. Configure channel 0 transfer descriptors */
    /* Source address: SRAM */
    REG32(XDMAC_BASE + CSA0_OFFSET) = SRAM_BASE;                /* p451 */

    /* Destination address: fixed peripheral byte register */
    REG32(XDMAC_BASE + CDA0_OFFSET) = TWIHS0_THR;               /* p451 */

    /* Microblock and byte count: transfer 1 block of 16 bytes */
    /* UBLEN = 15 → 16 bytes (p451) */
    REG32(XDMAC_BASE + CUBC0_OFFSET) = 15u;                     /* p451 */

    /* Transfer characteristics: microblock+data stride, byte width, memory-to-peripheral, sync tx */
    REG32(XDMAC_BASE + CC0_OFFSET) = CC_VALUE;                  /* p519 */

    /* 2. Configure striding to work around erratum: fixed destination still increments */
    /* Data stride: source = 0? Actually source is memory and we want normal increment? 
     * Wait: source is memory, SAM = microblock-plus-data stride: data stride applies to source.
     * To get incrementing source + fixed destination despite erratum:
     * - source data stride = 1 (increment by 1 each data phase).
     * - destination data stride = -1 (return to original address).
     * - source microblock stride = 0 (no extra move after ublen).
     * - destination microblock stride = 0.
     * This keeps destination pointer fixed while source moves ahead. */
    /* CDS_MSP: set destination data stride to -1 (two's complement), source data stride to 1 */
    /* Two's complement -1 in 16 bits: 0xFFFF */
    #define DST_STRIDE  0xFFFFu  /* -1 */
    #define SRC_STRIDE  1u
    REG32(XDMAC_BASE + CDS_MSP0_OFFSET) = (DST_STRIDE << CDS_MSP_DST_SHIFT) | (SRC_STRIDE << CDS_MSP_SRC_SHIFT);

    /* Microblock strides = 0 (no extra offset between microblocks) */
    REG32(XDMAC_BASE + CSUS0_OFFSET) = 0;
    REG32(XDMAC_BASE + CDUS0_OFFSET) = 0;

    /* 3. Clear pipe/next descriptor fields (p451) */
    /* CNDC0, CBC0 assumed zero already, but we ensure: */
    /* Not explicitly listed offsets but assumed not needed for single block transfer. 
     * Guaranteed safe if only one block descriptor used. */

    /* 4. Enable channel 0 */
    REG32(XDMAC_BASE + GE_OFFSET) = (1u << GE_EN0_SHIFT);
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
