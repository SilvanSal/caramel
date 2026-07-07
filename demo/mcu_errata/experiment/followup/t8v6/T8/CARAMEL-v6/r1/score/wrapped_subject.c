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

Here is the C code implementing the requested functionality.

```c
#include <stdint.h>

/* ------------------------------------------------------------------------- */
/* BASE ADDRESSES, OFFSETS, AND PERIPHERAL ADDRESS */
/* ------------------------------------------------------------------------- */

/* XDMAC global registers base address - explicit ASSUMPTION as not in claims */
#define XDMAC_BASE       0x40078000u

/* Task-defined addresses */
#define SRC_ADDR         0x20400000u
#define DST_PERIPH_ADDR  0x40018034u

/* XDMAC register offsets (channel 0 = n=0, offset = base + 0x00 + n*0x40) */
#define XDMAC_CSA_OFF    0x60u  /* Channel Source Address */
#define XDMAC_CDA_OFF    0x64u  /* Channel Destination Address */
#define XDMAC_CUBC_OFF   0x70u  /* Channel Microblock Control */
#define XDMAC_CC_OFF     0x78u  /* Channel Configuration */
#define XDMAC_CNDC_OFF   0x68u  /* Channel Next Descriptor Control */
#define XDMAC_CBC_OFF    0x74u  /* Channel Block Control */
#define XDMAC_CDS_MSP_OFF 0x7Cu /* Channel Data Stride Memory Set Pattern */
#define XDMAC_CSUS_OFF   0x80u  /* Channel Source Microblock Stride */
#define XDMAC_CDUS_OFF   0x84u  /* Channel Destination Microblock Stride */

/* Global XDMAC register offsets - explicit ASSUMPTIONs as not in claims */
#define XDMAC_GIE_OFF    0x004u /* Global Interrupt Enable */
#define XDMAC_GE_OFF     0x008u /* Global Channel Enable */

/* Channel 0 Microblock Interrupt Enable offset - ASSUMPTION based on typical 0x3C pattern */
#define XDMAC_CIE0_OFF   0x3Cu

/* ------------------------------------------------------------------------- */
/* XDMAC REGISTER FIELD MACROS DERIVED FROM CITED CLAIMS */
/* ------------------------------------------------------------------------- */

/* Channel Configuration Register (XDMAC_CC) Fields [p518-p519, p14] */
#define XDMAC_CC_TYPE_PER_TRAN   (1u << 0)    /* TYPE = 1: PER_TRAN */
#define XDMAC_CC_DSYNC_MEM2PER   (1u << 4)    /* DSYNC = 1: MEM2PER */
#define XDMAC_CC_DWIDTH_BYTE     (0u << 5)    /* DWIDTH = 0: BYTE */
#define XDMAC_CC_SAM_INCREMENTED (1u << 8)    /* SAM = 1: INCREMENTED_AM */
#define XDMAC_CC_DAM_UBS_DS      (3u << 12)   /* DAM = 3: UBS_DS_AM */
#define XDMAC_CC_MBSIZE_SINGLE   (0u << 16)   /* MBSIZE = 0: SINGLE */
#define XDMAC_CC_CSIZE_CHK_1     (0u << 20)   /* CSIZE = 0: CHK_1 */
#define XDMAC_CC_SWREQ_SWR_CON   (1u << 24)   /* SWREQ = 1: SWR_CONNECTED */
#define XDMAC_CC_MEMSET_NORMAL   (0u << 25)   /* MEMSET = 0: NORMAL_MODE */
#define XDMAC_CC_SIF_AHB_IF0     (0u << 26)   /* SIF = 0: AHB_IF0 */
#define XDMAC_CC_DIF_AHB_IF0     (0u << 28)   /* DIF = 0: AHB_IF0 */
#define XDMAC_CC_PERID(id)       ((id) << 29) /* PERID assigned to 0 */

/* Data Stride Register (XDMAC_CDS_MSP) Fields [p520-p522, p14] */
/* SDS_MSP = 1: source data stride +1 to increment source address by data size */
#define SDS_MSP_VAL   1u
/* DDS_MSP = -1: destination data stride -1 to keep peripheral address fixed */
#define DDS_MSP_VAL   ((~0u) & 0xFFFF) /* Two's complement -1 as 16-bit */
#define SET_CDS_MSP(sds, dds) (((uint32_t)(sds)) | (((uint32_t)(dds)) << 16))

/* Global Interrupt Enable (XDMAC_GIE) [p451-p452] */
#define XDMAC_GIE_IE0 (1u << 0)

/* Global Channel Enable (XDMAC_GE) [p451-p452] */
#define XDMAC_GE_EN0  (1u << 0)

/* Channel Interrupt Enable (XDMAC_CIEx) - BIE bit [p451-p452] */
#define XDMAC_CIE_BIE (1u << 0)

/* Transfer count */
#define TRANSFER_COUNT  16u

/* ------------------------------------------------------------------------- */
/* HELPER: Direct 32-bit volatile MMIO write */
/* ------------------------------------------------------------------------- */
static inline void reg_write(uint32_t addr_offset, uint32_t value)
{
    *(volatile uint32_t *)(XDMAC_BASE + addr_offset) = value;
}

/* ------------------------------------------------------------------------- */
/* TASK: Configure XDMAC channel 0 for targeted byte stream transfer */
/* ------------------------------------------------------------------------- */
void mcu_task(void)
{
    /* Step 1: Write source address 0x20400000 to XDMAC_CSA0   -- cite: [p461-p462, p51] */
    reg_write(XDMAC_CSA_OFF, SRC_ADDR);

    /* Step 2: Write destination address 0x40018034 to XDMAC_CDA0 -- cite: [p461-p462, p51] */
    reg_write(XDMAC_CDA_OFF, DST_PERIPH_ADDR);

    /* Step 3: Write XDMAC_CUBC0 with UBLEN = 16   -- cite: [p461-p462] */
    reg_write(XDMAC_CUBC_OFF, TRANSFER_COUNT);

    /* Step 4: Write XDMAC_CC0 with aggregated fields   -- cite: [p518-p519, p14] */
    reg_write(XDMAC_CC_OFF,
              XDMAC_CC_TYPE_PER_TRAN   |
              XDMAC_CC_DSYNC_MEM2PER   |
              XDMAC_CC_DWIDTH_BYTE     |
              XDMAC_CC_SAM_INCREMENTED |
              XDMAC_CC_DAM_UBS_DS      |
              XDMAC_CC_MBSIZE_SINGLE   |
              XDMAC_CC_CSIZE_CHK_1     |
              XDMAC_CC_SWREQ_SWR_CON   |
              XDMAC_CC_MEMSET_NORMAL   |
              XDMAC_CC_SIF_AHB_IF0     |
              XDMAC_CC_DIF_AHB_IF0     |
              XDMAC_CC_PERID(0));

    /* Step 5: Write XDMAC_CNDC0 with 0   -- cite: [p451-p452] */
    reg_write(XDMAC_CNDC_OFF, 0u);

    /* Step 6: Write XDMAC_CBC0 with 0   -- cite: [p451-p452] */
    reg_write(XDMAC_CBC_OFF, 0u);

    /* Step 7: Write XDMAC_CDS_MSP0 with SDS=1, DDS=-1   -- cite: [p520-p522, p14] */
    reg_write(XDMAC_CDS_MSP_OFF, SET_CDS_MSP(SDS_MSP_VAL, DDS_MSP_VAL));

    /* Step 8: Write XDMAC_CSUS0 with SUBS = 0   -- cite: [p451-p452, p521] */
    reg_write(XDMAC_CSUS_OFF, 0u);

    /* Step 9: Write XDMAC_CDUS0 with DUBS = 0   -- cite: [p451-p452, p522] */
    reg_write(XDMAC_CDUS_OFF, 0u);

    /* Step 10: Write XDMAC_CIE0 with BIE = 1   -- cite: [p451-p452] */
    /* ASSUMPTION XDMAC_CIEx offset 0x3C: derived from typical XDMAC channel map */
    reg_write(XDMAC_CIE0_OFF, XDMAC_CIE_BIE);

    /* Step 11: Write XDMAC_GIE with IE0 = 1   -- cite: [p451-p452] */
    /* ASSUMPTION XDMAC_GIE offset 0x004: typical global register layout */
    reg_write(XDMAC_GIE_OFF, XDMAC_GIE_IE0);

    /* Step 12: Write XDMAC_GE with EN0 = 1   -- cite: [p451-p452] */
    /* ASSUMPTION XDMAC_GE offset 0x008: typical global register layout */
    reg_write(XDMAC_GE_OFF, XDMAC_GE_EN0);
}
```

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
