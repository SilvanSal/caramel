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

/* ------------------------------------------------------------------ */
/* Peripheral base addresses – using the well‑known SAME70 map         */
/* ------------------------------------------------------------------ */
#define XDMAC_BASE      0x40078000u
#define SRAM_BASE       0x20400000u
#define DST_PERIPH_ADDR 0x40018034u

/* ------------------------------------------------------------------ */
/* XDMAC register offsets (channel 0) relative to XDMAC_BASE           */
/* ------------------------------------------------------------------ */
#define XDMAC_GSWF      0x00u   /* Global Software Transfer Request */
#define XDMAC_CIE0      0x10u   /* Channel Interrupt Enable  0     */
#define XDMAC_CID0      0x18u   /* Channel Interrupt Disable 0     */
#define XDMAC_CIM0      0x14u   /* Channel Interrupt Mask    0     */
#define XDMAC_CIS0      0x1Cu   /* Channel Interrupt Status  0     */
#define XDMAC_CSA0      0x60u   /* Channel Source Address    0     */
#define XDMAC_CDA0      0x64u   /* Channel Destination Address0     */
#define XDMAC_CUBC0     0x70u   /* Channel Microblock Length 0     */
#define XDMAC_CC0       0x78u   /* Channel Configuration     0     */
#define XDMAC_CDS_MSP0  0xB0u   /* Channel Data Stride Memory Set Pattern 0 */
#define XDMAC_CSUS0     0xC0u   /* Channel Source Microblock Stride  0     */
#define XDMAC_CDUS0     0xC4u   /* Channel Destination Microblock Stride 0     */

/* ------------------------------------------------------------------ */
/* XDMAC_CC0 bit fields                                                */
/* ------------------------------------------------------------------ */
#define CC_TYPE_POS      0
#define CC_TYPE_MSK      (1u << CC_TYPE_POS)
#define CC_TYPE_PERIPH   (1u << CC_TYPE_POS)

#define CC_MBSIZE_POS    2
#define CC_MBSIZE_MSK    (3u << CC_MBSIZE_POS)
#define CC_MBSIZE_SINGLE (0u << CC_MBSIZE_POS)

#define CC_DSYNC_POS     4
#define CC_DSYNC_MSK     (1u << CC_DSYNC_POS)
#define CC_DSYNC_PER2MEM (0u << CC_DSYNC_POS)   /* peripheral‑to‑memory */
#define CC_DSYNC_MEM2PER (1u << CC_DSYNC_POS)   /* memory‑to‑peripheral */

#define CC_SWREQ_POS     6
#define CC_SWREQ_MSK     (1u << CC_SWREQ_POS)
#define CC_SWREQ_SW      (1u << CC_SWREQ_POS)   /* software request */

#define CC_DWIDTH_POS    8
#define CC_DWIDTH_MSK    (3u << CC_DWIDTH_POS)
#define CC_DWIDTH_BYTE   (0u << CC_DWIDTH_POS)

#define CC_SIF_POS       10
#define CC_SIF_MSK       (1u << CC_SIF_POS)
#define CC_SIF_AHB_IF0   (0u << CC_SIF_POS)

#define CC_DIF_POS       11
#define CC_DIF_MSK       (1u << CC_DIF_POS)
#define CC_DIF_AHB_IF0   (0u << CC_DIF_POS)

#define CC_SAM_POS       16
#define CC_SAM_MSK       (3u << CC_SAM_POS)
#define CC_SAM_INC       (1u << CC_SAM_POS)  /* incrementing */

#define CC_DAM_POS       18
#define CC_DAM_MSK       (3u << CC_DAM_POS)
#define CC_DAM_FIXED     (2u << CC_DAM_POS)  /* fixed */

#define CC_INITD_POS     21
#define CC_INITD_MSK     (1u << CC_INITD_POS)

#define CC_PERID_POS     24
#define CC_PERID_MSK     (0x7Fu << CC_PERID_POS)

/* ------------------------------------------------------------------ */
/* Helper macros for volatile MMIO access                             */
/* ------------------------------------------------------------------ */
#define REG32(addr)      (*(volatile uint32_t *)(uintptr_t)(addr))
#define XDMAC_REG(off)   REG32(XDMAC_BASE + (off))

/* ------------------------------------------------------------------ */
/* mcu_task – set up XDMAC channel 0 for 16‑byte memory‑to‑peripheral  */
/*            byte transfer with fixed destination address.            */
/* ------------------------------------------------------------------ */
void mcu_task(void)
{
    /* 1. Disable channel 0 by writing a 0 to the configuration register */
    XDMAC_REG(XDMAC_CC0) = 0u;

    /* 2. Source address – SRAM buffer (incrementing after each byte)   */
    XDMAC_REG(XDMAC_CSA0) = SRAM_BASE;

    /* 3. Destination address – fixed peripheral register               */
    XDMAC_REG(XDMAC_CDA0) = DST_PERIPH_ADDR;

    /* 4. Microblock length – 16 bytes                                  */
    XDMAC_REG(XDMAC_CUBC0) = 16u;

    /* 5. Configure the channel control register:
     *    - Peripheral synchronised transfer (TYPE=1)
     *    - Memory‑to‑peripheral direction (DSYNC=1)
     *    - Software handshake (SWREQ=1)
     *    - Byte data width (DWIDTH=0)
     *    - Source incrementing (SAM=01)
     *    - Destination fixed     (DAM=10)
     *    - Single burst size (MBSIZE=0)
     *    - No initialisation done flag set
     *    - PERID = 0 (hardware handshake not used)
     */
    uint32_t cc_val = CC_TYPE_PERIPH
                    | CC_DSYNC_MEM2PER
                    | CC_SWREQ_SW
                    | CC_DWIDTH_BYTE
                    | CC_SIF_AHB_IF0
                    | CC_DIF_AHB_IF0
                    | CC_SAM_INC
                    | CC_DAM_FIXED
                    | CC_MBSIZE_SINGLE;
    XDMAC_REG(XDMAC_CC0) = cc_val;

    /* 6. Enable channel 0 and request a software transfer */
    XDMAC_REG(XDMAC_GSWF) = (1u << 0);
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
