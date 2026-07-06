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

/* Base addresses */
#define XDMAC_BASE     0x40078000u
#define SRAM_BASE      0x20400000u
#define PERIPH_ADDR    0x40018034u

/* XDMAC register offsets (relative to XDMAC_BASE) */
#define XDMAC_GE       0x0020u   /* Global Channel Enable Register */
#define XDMAC_CSA0     0x0060u   /* Channel 0 Source Address Register */
#define XDMAC_CDA0     0x0064u   /* Channel 0 Destination Address Register */
#define XDMAC_CNDC0    0x006Cu   /* Channel 0 Next Descriptor Control Register */
#define XDMAC_CUBC0    0x0070u   /* Channel 0 Microblock Control Register */
#define XDMAC_CBC0     0x0074u   /* Channel 0 Block Control Register */
#define XDMAC_CC0      0x0078u   /* Channel 0 Configuration Register */
#define XDMAC_CDS_MSP0 0x007Cu   /* Channel 0 Data Stride Memory Set Pattern Register */
#define XDMAC_CSUS0    0x0080u   /* Channel 0 Source Microblock Stride Register */
#define XDMAC_CDUS0    0x0084u   /* Channel 0 Destination Microblock Stride Register */

/* XDMAC_CC0 field values (erratum-aware byte stream to fixed peripheral) */
#define CC0_TYPE_PERTRAN    (1u << 0)    /* TYPE=1: synchronized mode          */
#define CC0_MBSIZE_SINGLE   (0u << 1)    /* MBSIZE=0: single memory burst       */
#define CC0_DSYNC_MEM2PER   (1u << 4)    /* DSYNC=1: memory-to-peripheral       */
#define CC0_SWREQ_SWR       (1u << 6)    /* SWREQ=1: software request           */
#define CC0_CSIZE_CHK1      (0u << 8)    /* CSIZE=0: chunk size 1               */
#define CC0_DWIDTH_BYTE     (0u << 11)   /* DWIDTH=0: 8-bit data width          */
#define CC0_SIF_AHB0        (0u << 13)   /* SIF=0: source interface 0           */
#define CC0_DIF_AHB0        (0u << 14)   /* DIF=0: destination interface 0      */
#define CC0_SAM_INCR        (1u << 16)   /* SAM=1: source incrementing          */
#define CC0_DAM_UBS_DS_AM   (3u << 18)   /* DAM=3: UBS+data stride for dst      */
#define CC0_PERID_0         (0u << 24)   /* PERID=0: hardware request line 0    */

/* Assembled CC0 value */
#define CC0_VALUE (CC0_TYPE_PERTRAN   | \
                   CC0_MBSIZE_SINGLE  | \
                   CC0_DSYNC_MEM2PER  | \
                   CC0_SWREQ_SWR      | \
                   CC0_CSIZE_CHK1     | \
                   CC0_DWIDTH_BYTE    | \
                   CC0_SIF_AHB0       | \
                   CC0_DIF_AHB0       | \
                   CC0_SAM_INCR       | \
                   CC0_DAM_UBS_DS_AM  | \
                   CC0_PERID_0)

/* Helper to write to a 32-bit MMIO register */
static inline void reg_write(uint32_t base, uint32_t offset, uint32_t value)
{
    *(volatile uint32_t *)(base + offset) = value;
}

void mcu_task(void)
{
    /* 1. Source address: SRAM 0x20400000 (cite p51, p461-p462) */
    reg_write(XDMAC_BASE, XDMAC_CSA0, SRAM_BASE);

    /* 2. Destination address: fixed peripheral 0x40018034 (cite task, p461-p462) */
    reg_write(XDMAC_BASE, XDMAC_CDA0, PERIPH_ADDR);

    /* 3. Microblock length: 16 bytes (cite p451-p452, p461-p462) */
    reg_write(XDMAC_BASE, XDMAC_CUBC0, 16u);

    /* 4. Configuration register: erratum workaround for fixed-dst byte transfer
       (cite p14, p451-p452, p461-p462, p518-p519) */
    reg_write(XDMAC_BASE, XDMAC_CC0, CC0_VALUE);

    /* 5. Disable linked list (cite p451-p452, p461-p462) */
    reg_write(XDMAC_BASE, XDMAC_CNDC0, 0u);

    /* 6. Single block (no block repeat) (cite p451-p452, p461-p462) */
    reg_write(XDMAC_BASE, XDMAC_CBC0, 0u);

    /* 7. Data stride: destination data stride = -1 (0xFFFF), source data stride = 0
       This is the erratum workaround for fixed-address byte transfers
       (cite p14, p451-p452, p461-p462, p520-p522) */
    reg_write(XDMAC_BASE, XDMAC_CDS_MSP0, 0xFFFF0000u);

    /* 8. Source microblock stride = 0 (disabled) (cite p451-p452, p461-p462, p520-p522) */
    reg_write(XDMAC_BASE, XDMAC_CSUS0, 0u);

    /* 9. Destination microblock stride = 0 (disabled) (cite p451-p452, p461-p462, p520-p522) */
    reg_write(XDMAC_BASE, XDMAC_CDUS0, 0u);

    /* 10. Enable channel 0 (cite p451-p452) */
    reg_write(XDMAC_BASE, XDMAC_GE, 1u);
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
