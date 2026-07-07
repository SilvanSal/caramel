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

/* Implementation of mcu_task() for SAM E70/S70/V70/V71
 * Configures XDMAC channel 0 to move 16 bytes from SRAM (0x20400000)
 * to fixed peripheral register TWIHS0 THR (0x40018034) using byte transfers.
 *
 * References to CARAMEL context and datasheet page numbers:
 *  - XDMAC peripheral base address assumed as 0x40078000 (Assumption, not from context)
 *  - SRAM base at 0x20400000 (p51)
 *  - TWIHS0 base at 0x40018000 (p51)
 *  - XDMAC channel 0 register offsets: CSA0=0x60, CDA0=0x64, CUBC0=0x70,
 *    CC0=0x78, CDS_MSP0=0x7C (p461-p462)
 *  - Addressing modes: SAM/DAM=0 fixed, 1 incremented, 2 microblock stride,
 *    3 microblock-plus-data stride (p518-p519)
 *  - DWIDTH=0 byte (p519)
 *  - DSYNC=1 memory-to-peripheral (p518)
 *  - TYPE=1 synchronized transfer (p518)
 *  - For byte fixed-destination workaround on affected silicon, use
 *    SAM=1 (incrementing), DAM=3 (microblock-plus-data stride),
 *    destination microblock stride = 0, destination data stride = -1.
 *    (p14, p520-p522)
 *  - Transfer 16 bytes: UBLEN=16 (p451-p452)
 */

void mcu_task(void) {
    /* Register base addresses */
    volatile unsigned int * const XDMAC_BASE = (volatile unsigned int *)0x40078000U;
    const unsigned int SRAM_ADDR = 0x20400000U;
    const unsigned int PERIPH_ADDR = 0x40018034U;

    /* XDMAC register offsets for channel 0 */
    const unsigned int OFF_CSA   = 0x60U / 4U;  /* Channel Source Address */
    const unsigned int OFF_CDA   = 0x64U / 4U;  /* Channel Destination Address */
    const unsigned int OFF_CUBC  = 0x70U / 4U;  /* Channel Microblock Control */
    const unsigned int OFF_CC    = 0x78U / 4U;  /* Channel Configuration */
    const unsigned int OFF_CDS   = 0x7CU / 4U;  /* Channel Data Stride */
    const unsigned int OFF_CSUS  = 0x80U / 4U;  /* Source Microblock Stride */
    const unsigned int OFF_CDUS  = 0x84U / 4U;  /* Destination Microblock Stride */

    /* XDMAC Global Enable offset */
    const unsigned int OFF_GE    = 0x04U / 4U;  /* Global Channel Enable */
    const unsigned int EN0       = 1U;           /* Enable channel 0 */

    /* CUBC: UBLEN field positions */
    const unsigned int UBLEN_SHIFT = 0U;
    const unsigned int UBLEN_MASK  = 0xFFFFFFU;

    /* CC register fields */
    const unsigned int TYPE_MASK    = 0x1U << 23;  /* TYPE: 0/1 */
    const unsigned int DSYNC_SHIFT  = 4U;
    const unsigned int DSYNC_MASK   = 0xFu << DSYNC_SHIFT;
    const unsigned int SAM_SHIFT    = 16U;
    const unsigned int SAM_MASK     = 0x3U << SAM_SHIFT;
    const unsigned int DAM_SHIFT    = 18U;
    const unsigned int DAM_MASK     = 0x3U << DAM_SHIFT;
    const unsigned int DWIDTH_SHIFT = 28U;
    const unsigned int DWIDTH_MASK  = 0x3U << DWIDTH_SHIFT;

    /* Microblock stride values for fixed-destination workaround */
    const unsigned int DST_MICROBLOCK_STRIDE = 0U;   /* 0 increment */
    const unsigned int DST_DATA_STRIDE       = 0xFFFFU; /* -1 in 16-bit two's complement */

    /* --- Configure XDMAC channel 0 --- */

    /* Source address: incrementing from SRAM */
    XDMAC_BASE[OFF_CSA] = SRAM_ADDR;

    /* Destination address: fixed peripheral register */
    XDMAC_BASE[OFF_CDA] = PERIPH_ADDR;

    /* UBLEN = 16 bytes */
    XDMAC_BASE[OFF_CUBC] = (16U & UBLEN_MASK) << UBLEN_SHIFT;

    /* Clear CNDC, CBC, etc. implicitly by write; they are reset if not set */
    /* CDS_MSP: destination data stride = -1 in upper 16 bits;
     * source data stride = 0 in lower 16 bits (not used for DAM=3) */
    XDMAC_BASE[OFF_CDS] = (DST_DATA_STRIDE << 16U) | 0U;

    /* Source Microblock Stride (not used when SAM=1) – set to 0 */
    XDMAC_BASE[OFF_CSUS] = 0U;

    /* Destination Microblock Stride = 0 (workaround for fixed address) */
    XDMAC_BASE[OFF_CDUS] = DST_MICROBLOCK_STRIDE;

    /* Channel Configuration:
     * TYPE = 1 (synchronized)
     * DSYNC = 1 (memory-to-peripheral)
     * SAM = 1 (incrementing)
     * DAM = 3 (microblock-plus-data stride)
     * DWIDTH = 0 (byte)
     * Other fields (MEMSET, PERID, SWREQ, etc.) left 0.
     */
    unsigned int cc_val = 0U;
    cc_val |= (0x1U << 23);                       /* TYPE=1 */
    cc_val |= (0x1U << DSYNC_SHIFT);              /* DSYNC=1 */
    cc_val |= (0x1U << SAM_SHIFT);                /* SAM=1 */
    cc_val |= (0x3U << DAM_SHIFT);               /* DAM=3 */
    cc_val |= (0x0U << DWIDTH_SHIFT);             /* DWIDTH=0 */
    XDMAC_BASE[OFF_CC] = cc_val;

    /* Enable channel 0 */
    XDMAC_BASE[OFF_GE] = EN0;
    /* Memory barrier to ensure write before return (optional but safe) */
    __asm__ volatile ("dsb" : : : "memory");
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
