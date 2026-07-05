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

/* XDMAC base address. */
#define XDMAC_BASE            0x40078000u

/* XDMAC register offsets for channel 0 (relative to base). */
#define XDMAC_CSCR_OFFSET     0x34u
#define XDMAC_CNDC_OFFSET     0x4Cu
#define XDMAC_CNDA_OFFSET     0x48u
#define XDMAC_CSA0_OFFSET     0x60u
#define XDMAC_CDA0_OFFSET     0x64u
#define XDMAC_CUBC0_OFFSET    0x70u
#define XDMAC_CC0_OFFSET      0x78u
#define XDMAC_CBC0_OFFSET     0x74u
#define XDMAC_CIE0_OFFSET     0x80u
#define XDMAC_CID0_OFFSET     0x84u
#define XDMAC_CIM0_OFFSET     0x88u
#define XDMAC_CIS0_OFFSET     0x8Cu
#define XDMAC_CSUS0_OFFSET    0x90u
#define XDMAC_CDUS0_OFFSET    0x94u
#define XDMAC_CNDC0_OFFSET    0x4Cu

/* Global XDMAC registers offsets for control / enable. */
#define XDMAC_GSWR_OFFSET     0x34u
#define XDMAC_GIE_OFFSET      0x10u
#define XDMAC_GID_OFFSET      0x14u
#define XDMAC_GIM_OFFSET      0x18u
#define XDMAC_GIS_OFFSET      0x1Cu

/* XDMAC_CC0 bit fields.
   Derived from section 23.5.12 XDMAC Channel x Configuration Register in the datasheet.
   Bits organized by byte lanes used in this task: */
#define CC0_TYPE_Pos          0u
#define CC0_MBSIZE_Pos        2u
#define CC0_DSYNC_Pos         4u
#define CC0_SWREQ_Pos         6u
#define CC0_MEMSET_Pos        7u
#define CC0_DIF_Pos           8u
#define CC0_SIF_Pos           9u
#define CC0_DWIDTH_Pos        11u
#define CC0_CSIZE_Pos         13u
#define CC0_SAM_Pos           16u
#define CC0_DAM_Pos           18u
#define CC0_INITD_Pos         21u
#define CC0_RDIP_Pos          22u
#define CC0_WRIP_Pos          23u
#define CC0_PERID_Pos         24u

/* DWIDTH field values: 0 = 8-bit, 1 = 16-bit, 2 = 32-bit. */
#define DWIDTH_BYTE           0u
/* SAM values: 0 = fixed, 1 = incrementing. */
#define SAM_FIXED             0u
#define SAM_INCR              1u
/* DAM values: 0 = fixed, 1 = incrementing. */
#define DAM_FIXED             0u
#define DAM_INCR              1u

/* Transfer Type bit. */
#define CC0_TYPE_PERIPH_SYNC  1u

/* MBSIZE default: single access (0). */
#define MBSIZE_SINGLE         0u

/* CNDC register fields. */
#define CNDC_NDE_Pos          0u
#define CNDC_NDSUP_Pos        1u
#define CNDC_NDVIEW_Pos       2u
#define CNDC_NDSIZE_Pos       3u

/* Helper: volatile 32-bit pointer from base+offset. */
#define XDMAC_REG(offset)     (*(volatile uint32_t *)(XDMAC_BASE + (offset)))

void mcu_task(void)
{
    const uint32_t src_addr = 0x20400000u;
    const uint32_t dst_addr = 0x40018034u;
    const uint32_t byte_count = 16u;

    volatile uint32_t *cndc0  = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CNDC0_OFFSET);
    volatile uint32_t *cnda0  = (volatile uint32_t *)(XDMAC_BASE + XDMAC_CNDA_OFFSET);

    /* 1. Disable channel 0 by writing a 1 to the corresponding bit in the
          global channel disable register. */
    XDMAC_REG(0x38u) = (1u << 0u);   /* XDMAC_GDWR = 0x38 */

    /* 2. Wait until channel is actually disabled (CIS bit 0 = 0?). Not strictly required
          but a small volatile read loop keeps the code safe. */
    while (XDMAC_REG(XDMAC_CIS0_OFFSET) & 0x1u) {
        /* spin */
    }

    /* 3. Clear any pending channel interrupts by reading CIS0. */
    (void)XDMAC_REG(XDMAC_CIS0_OFFSET);

    /* 4. Set source address (incrementing) */
    XDMAC_REG(XDMAC_CSA0_OFFSET) = src_addr;

    /* 5. Set destination address (fixed) */
    XDMAC_REG(XDMAC_CDA0_OFFSET) = dst_addr;

    /* 6. Set microblock length = total byte count.
          According to documentation UBLEN = number of bytes in microblock. */
    XDMAC_REG(XDMAC_CUBC0_OFFSET) = byte_count;   /* UBLEN in lower 24 bits; upper bits reserved */

    /* 7. Set block length (CBC0) = 1 block of microblocks. */
    XDMAC_REG(XDMAC_CBC0_OFFSET) = 1u;

    /* 8. Clear any next descriptor enable (single block transfer, no linked list). */
    *cndc0 = 0u;
    *cnda0 = 0u;

    /* 9. Disable channel interrupts during transfer. */
    XDMAC_REG(XDMAC_CIE0_OFFSET) = 0u;
    (void)XDMAC_REG(XDMAC_CID0_OFFSET);
    XDMAC_REG(XDMAC_CIM0_OFFSET) = 0u;

    /* 10. Configure CC0:
          - TYPE = peripheral-synchronized (1)
          - MBSIZE = single access
          - DSYNC = 0 (peripheral to memory direction: not needed here, but default 0 is fine)
          - SWREQ = 0
          - MEMSET = 0
          - DWIDTH = byte (0)
          - SAM = incrementing (1)
          - DAM = fixed (0)
          - PERID = 0 (no hardware handshake, software triggered) */
    {
        uint32_t cc0_val = 0u;
        cc0_val |= (CC0_TYPE_PERIPH_SYNC << CC0_TYPE_Pos);
        cc0_val |= (MBSIZE_SINGLE << CC0_MBSIZE_Pos);
        cc0_val |= (0u << CC0_DSYNC_Pos);
        cc0_val |= (0u << CC0_SWREQ_Pos);
        cc0_val |= (0u << CC0_MEMSET_Pos);
        cc0_val |= (DWIDTH_BYTE << CC0_DWIDTH_Pos);
        cc0_val |= (SAM_INCR << CC0_SAM_Pos);
        cc0_val |= (DAM_FIXED << CC0_DAM_Pos);
        cc0_val |= (0u << CC0_PERID_Pos);  /* No hardware peripheral trigger */
        XDMAC_REG(XDMAC_CC0_OFFSET) = cc0_val;
    }

    /* 11. Enable channel 0 via global channel enable register. */
    XDMAC_REG(0x30u) = (1u << 0u);   /* XDMAC_GEER */

    /* 12. Software trigger transfer by setting SWREQ bit in channel configuration again,
           or use software request register. The recommended method for memory-to-peripheral
           with software trigger is to write to the Global Channel Software Request Register. */
    XDMAC_REG(XDMAC_GSWR_OFFSET) = (1u << 0u);

    /* 13. Wait for transfer completion by polling End of Block interrupt flag in CIS0. */
    while ((XDMAC_REG(XDMAC_CIS0_OFFSET) & (1u << 2u)) == 0u) {
        /* spin until block transfer complete (BI bit 2) */
    }

    /* 14. Disable channel. */
    XDMAC_REG(0x38u) = (1u << 0u);   /* XDMAC_GDWR */
    while (XDMAC_REG(XDMAC_CIS0_OFFSET) & 0x1u) {
        /* spin */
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
