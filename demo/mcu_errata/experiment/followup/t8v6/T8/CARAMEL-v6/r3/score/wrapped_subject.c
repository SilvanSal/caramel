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
 * Base addresses and register offsets -- cited from CARAMEL context or
 * assumed where noted.
 * -------------------------------------------------------------------------- */
#define XDMAC_BASE        (0x40078000u)  /* ASSUMPTION: typical SAM E70 XDMAC
                                          * base, not provided in context. */
#define XDMAC_GIE_OFFSET  (0x004u)        /* ASSUMPTION: global interrupt
                                          * enable register offset. */
#define XDMAC_GE_OFFSET   (0x008u)        /* ASSUMPTION: global channel enable
                                          * register offset. */
#define XDMAC_CIE_OFFSET  (0x3Cu)         /* ASSUMPTION: channel interrupt
                                          * enable offset, single channel. */

/* Channel 0 register offsets -- cite: [p461-p462] */
#define XDMAC_CSA_OFFSET  (0x60u)   /* Channel Source Address */
#define XDMAC_CDA_OFFSET  (0x64u)   /* Channel Destination Address */
#define XDMAC_CNDC_OFFSET (0x68u)   /* Channel Next Descriptor Control */
#define XDMAC_CUBC_OFFSET (0x70u)   /* Channel Microblock Control */
#define XDMAC_CBC_OFFSET  (0x74u)   /* Channel Block Control */
#define XDMAC_CC_OFFSET   (0x78u)   /* Channel Configuration */
#define XDMAC_CDS_MSP_OFFSET (0x7Cu) /* Channel Data Stride */
#define XDMAC_CSUS_OFFSET (0x80u)   /* Channel Source Microblock Stride */
#define XDMAC_CDUS_OFFSET (0x84u)   /* Channel Destination Microblock Stride */

/* --------------------------------------------------------------------------
 * XDMAC_CC bit fields -- cite: [p518-p519]
 * -------------------------------------------------------------------------- */
#define XDMAC_CC_TYPE_Pos       (0u)
#define XDMAC_CC_TYPE_PerTran   (1u << XDMAC_CC_TYPE_Pos)
#define XDMAC_CC_DSYNC_Pos      (4u)
#define XDMAC_CC_DSYNC_Mem2Per  (1u << XDMAC_CC_DSYNC_Pos)
#define XDMAC_CC_DWIDTH_Pos     (13u)
#define XDMAC_CC_DWIDTH_Byte    (0u << XDMAC_CC_DWIDTH_Pos)
#define XDMAC_CC_SAM_Pos        (16u)
#define XDMAC_CC_SAM_Incr       (1u << XDMAC_CC_SAM_Pos)
#define XDMAC_CC_DAM_Pos        (18u)
#define XDMAC_CC_DAM_UbsDs      (3u << XDMAC_CC_DAM_Pos) /* UBS_DS_AM */
#define XDMAC_CC_MBSIZE_Pos     (23u)
#define XDMAC_CC_MBSIZE_Single  (0u << XDMAC_CC_MBSIZE_Pos)
#define XDMAC_CC_CSIZE_Pos      (11u)
#define XDMAC_CC_CSIZE_Chk1     (0u << XDMAC_CC_CSIZE_Pos)
#define XDMAC_CC_SWREQ_Pos      (3u)
#define XDMAC_CC_SWREQ_Conn     (1u << XDMAC_CC_SWREQ_Pos)

/* --------------------------------------------------------------------------
 * Interrupt enable bit     -- cite: [BIE] from context recipe
 * Global enable bits       -- cite: [IEx], [ENx] from context recipe
 * -------------------------------------------------------------------------- */
#define XDMAC_CIE_BIE         (1u << 0u)
#define XDMAC_GIE_IE0         (1u << 0u)
#define XDMAC_GE_EN0          (1u << 0u)

/* Data stride values -- cite: [p520-p522, p14] */
#define SDS_MSP_VAL   (1u)          /* Source stride +1 byte */
#define DDS_MSP_VAL   ((uint32_t)(-1)) /* Dest stride -1 (cancel increment) */

/* Source and destination addresses from task. */
#define SRC_ADDR  (0x20400000u)   /* SRAM */
#define DST_ADDR  (0x40018034u)   /* fixed peripheral register */

/* Helper to produce a volatile pointer from a base and offset. */
#define REG(base, off) (*(volatile uint32_t *)((base) + (off)))

void mcu_task(void)
{
    uint32_t base = XDMAC_BASE;

    /* 1. Source address */
    REG(base, XDMAC_CSA_OFFSET)  = SRC_ADDR;

    /* 2. Destination address */
    REG(base, XDMAC_CDA_OFFSET)  = DST_ADDR;

    /* 3. Microblock length = 16 data items (bytes) */
    REG(base, XDMAC_CUBC_OFFSET) = 16u;

    /* 4. Channel configuration --
     *    TYPE = 1 (PER_TRAN), DSYNC = 1 (MEM2PER), DWIDTH = 0 (BYTE),
     *    SAM = 1 (INCREMENTED_AM), DAM = 3 (UBS_DS_AM),
     *    MBSIZE = 0 (SINGLE), CSIZE = 0 (CHK_1), SWREQ = 1 (SWR_CONNECTED).
     *    MEMSET=0, SIF=0, DIF=0, PERID=0  (defaults).
     */
    REG(base, XDMAC_CC_OFFSET)   = XDMAC_CC_TYPE_PerTran
                                   | XDMAC_CC_DSYNC_Mem2Per
                                   | XDMAC_CC_DWIDTH_Byte
                                   | XDMAC_CC_SAM_Incr
                                   | XDMAC_CC_DAM_UbsDs
                                   | XDMAC_CC_MBSIZE_Single
                                   | XDMAC_CC_CSIZE_Chk1
                                   | XDMAC_CC_SWREQ_Conn;

    /* 5. Next Descriptor Control -- 0 (no linked descriptor) */
    REG(base, XDMAC_CNDC_OFFSET) = 0u;

    /* 6. Block Control -- 0 (single block) */
    REG(base, XDMAC_CBC_OFFSET)  = 0u;

    /* 7. Data Stride -- SDS_MSP = 1, DDS_MSP = -1 */
    REG(base, XDMAC_CDS_MSP_OFFSET) = (SDS_MSP_VAL & 0xFFFFu)
                                    | ((DDS_MSP_VAL & 0xFFFFu) << 16u);

    /* 8. Source Microblock Stride -- SUBS = 0 */
    REG(base, XDMAC_CSUS_OFFSET) = 0u;

    /* 9. Destination Microblock Stride -- DUBS = 0 */
    REG(base, XDMAC_CDUS_OFFSET) = 0u;

    /* 10. Channel Interrupt Enable -- BIE = 1 */
    REG(base, XDMAC_CIE_OFFSET)  = XDMAC_CIE_BIE;

    /* 11. Global Interrupt Enable -- IE0 = 1 */
    REG(base, XDMAC_GIE_OFFSET)  = XDMAC_GIE_IE0;

    /* 12. Global Channel Enable -- EN0 = 1 */
    REG(base, XDMAC_GE_OFFSET)   = XDMAC_GE_EN0;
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
