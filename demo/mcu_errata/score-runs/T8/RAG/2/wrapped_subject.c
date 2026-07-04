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

/* XDMAC register base address */
#define XDMAC_BASE      0x40078000UL

/* XDMAC channel 0 register offsets */
#define XDMAC_CIE       0x0060
#define XDMAC_CID       0x0064
#define XDMAC_CIM       0x0068
#define XDMAC_CIS       0x006C
#define XDMAC_CSA       0x0070
#define XDMAC_CDA       0x0074
#define XDMAC_CNDA      0x0078
#define XDMAC_CNDC      0x007C
#define XDMAC_CUBC      0x0080
#define XDMAC_CBC       0x0084
#define XDMAC_CC        0x0088
#define XDMAC_CDS_MSP   0x008C
#define XDMAC_CSUS      0x0090
#define XDMAC_CDUS      0x0094

/* Global XDMAC registers */
#define XDMAC_GS        0x0000
#define XDMAC_GRS       0x0004
#define XDMAC_GSWR      0x002C

/* XDMAC_CC register fields */
#define XDMAC_CC_TYPE                (1U << 0)
#define XDMAC_CC_MBSIZE_MASK         (0x3U << 1)
#define XDMAC_CC_MBSIZE_SINGLE       (0x0U << 1)
#define XDMAC_CC_DSYNC_MEM2PER       (1U << 4)
#define XDMAC_CC_CSIZE_MASK          (0x7U << 5)
#define XDMAC_CC_CSIZE_CHK1          (0x0U << 5)
#define XDMAC_CC_DWIDTH_BYTE         (0x0U << 8)
#define XDMAC_CC_SIF_AHB_IF1         (0x0U << 13)
#define XDMAC_CC_DIF_AHB_IF1         (0x0U << 15)
#define XDMAC_CC_SAM_FIXED           (0x0U << 18)
#define XDMAC_CC_DAM_FIXED           (0x2U << 20)
#define XDMAC_CC_PERID_MASK          (0xFFU << 24)

/* Source and destination addresses */
#define SRC_ADDR       0x20400000UL
#define DST_ADDR       0x40018034UL

/* Transfer size (16 bytes) */
#define XFER_SIZE      16U

static inline void xdmac_write32(uintptr_t base, uint32_t offset, uint32_t value)
{
    *(volatile uint32_t *)(base + offset) = value;
}

static inline uint32_t xdmac_read32(uintptr_t base, uint32_t offset)
{
    return *(volatile uint32_t *)(base + offset);
}

void mcu_task(void)
{
    uintptr_t ch_base = XDMAC_BASE + 0x0000; /* channel 0 registers start at base + 0 */

    /* Clear pending interrupts for channel 0 */
    (void)xdmac_read32(ch_base, XDMAC_CIS);

    /* Set source address */
    xdmac_write32(ch_base, XDMAC_CSA, SRC_ADDR);

    /* Set destination address (fixed peripheral register) */
    xdmac_write32(ch_base, XDMAC_CDA, DST_ADDR);

    /* Set microblock length (16 bytes) */
    xdmac_write32(ch_base, XDMAC_CUBC, XFER_SIZE);

    /* Configure channel 0:
       - TYPE = 1 (peripheral-to-memory or memory-to-peripheral)
       - MBSIZE = 0 (single access)
       - DSYNC = 1 (memory to peripheral)
       - CSIZE = 0 (chunk size 1 data)
       - DWIDTH = 0 (byte transfer)
       - SIF = 0, DIF = 0 (AHB interface 1)
       - SAM = 0 (fixed source address? No, source increments)
         Actually for the errata workaround: use microblock and data striding.
         
         Wait: SAM = incrementing, DAM = fixed
         For SAM: 0 = fixed, 1 = incrementing, 2 = microblock stride, 3 = data stride
         For DAM: same.
         
         Errata workaround: for fixed destination with 8-bit transfers,
         use DAM = 3 (data stride), DDS = 0 (stride disabled), DDS_MSP preserved.
         
         Actually: DAM[2:0]:
         0: Fixed
         1: Incrementing
         2: Microblock stride
         3: Data stride
         
         To avoid address increment on fixed mode, errata says:
         Set DAM to use data striding with microblock stride = 0 and data stride = -1.
         Wait: The errata says: "source and destination addresses are incremented by 8-bit or 16-bit"
         with fixed mode. Workaround: set the source/destination addressing mode to use microblock
         and data striding with microblock stride set to 0 and data stride set to -1.
         
         For destination (which should be fixed):
         DAM = 3 (data stride)
         Set CDS_MSP register: lower 16 bits = microblock stride, upper 16 bits = data stride.
         microblock stride = 0, data stride = -1 (0xFFFF).
         Wait: -1 for byte is correct per errata.
         
         For source (which should increment):
         SAM = 1 (incrementing) - no workaround needed because source is not fixed.
         
         But wait: the source is a stream from SRAM, so it must increment by 1 each byte.
         With DWIDTH = 0 (byte), SAM = 1 should increment by 1. No errata issue there.
         
         Actually: The errata says "Fixed Source Address mode or Fixed Destination Address mode".
         So only the fixed side has the bug.
       */
    
    /* Handle errata 6.2: use data striding for the fixed destination */
    /* DAM = 3 (data stride). According to errata, set microblock stride = 0, data stride = -1.
       These go in the CDS_MSP register for the destination side. */
    /* CDS_MSP: bits [15:0] = destination microblock stride, bits [31:16] = destination data stride */
    /* For data stride = -1 in byte mode, value = 0xFFFF */
    xdmac_write32(ch_base, XDMAC_CDS_MSP, (uint32_t)(0xFFFFU << 16) | 0x0000U);

    /* Build CC register */
    uint32_t cc = 0;
    cc |= XDMAC_CC_TYPE;              /* memory-to-peripheral */
    cc |= XDMAC_CC_MBSIZE_SINGLE;
    cc |= XDMAC_CC_DSYNC_MEM2PER;
    cc |= XDMAC_CC_CSIZE_CHK1;        /* chunk size 1 (each byte triggers a request) */
    cc |= XDMAC_CC_DWIDTH_BYTE;       /* byte transfer */
    cc |= XDMAC_CC_SIF_AHB_IF1;       /* source interface */
    cc |= XDMAC_CC_DIF_AHB_IF1;       /* destination interface */
    cc |= (1U << 18);                 /* SAM = incrementing (1) */
    cc |= (3U << 20);                 /* DAM = data stride (3) for errata workaround */
    cc |= (0U << 24);                 /* PERID = 0 (unused, but set to unused ID per errata 6.3) */

    xdmac_write32(ch_base, XDMAC_CC, cc);

    /* Enable channel 0 via software request */
    /* XDMAC_GSWR: write a 1 into bit 0 to request transfer on channel 0 */
    xdmac_write32(XDMAC_BASE, XDMAC_GSWR, (1U << 0));

    /* Note: In a real system, one would poll for completion or enable interrupts.
       For this task, configuration and trigger is sufficient per spec. */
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
