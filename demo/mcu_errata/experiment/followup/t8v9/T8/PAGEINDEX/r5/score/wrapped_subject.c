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
#define XDMAC_BASE      0x40078000u
#define SRAM_BASE       0x20400000u
#define PERIPH_DEST_ADDR 0x40018034u

/* Register offsets for channel 0 */
#define XDMAC_GS_OFF     0x24u
#define XDMAC_CSA0_OFF   0x60u
#define XDMAC_CDA0_OFF   0x64u
#define XDMAC_CUBC0_OFF  0x70u
#define XDMAC_CC0_OFF    0x78u
#define XDMAC_CDS_MSP0_OFF 0x7Cu
#define XDMAC_CSUS0_OFF  0x80u
#define XDMAC_CDUS0_OFF  0x84u
#define XDMAC_GE_OFF     0x1Cu

/* XDMAC Global Channel Status Register (GS) bit */
#define GS_ST0_MASK      0x01u

/* XDMAC Global Channel Enable Register (GE) bit */
#define GE_EN0_MASK      0x01u

/* XDMAC Channel Configuration Register (CC0) bit fields */
#define CC_TYPE_MEM2PER  (1u << 0)  /* Synchronized mode */
#define CC_DSYNC_MEM2PER (1u << 4)  /* Memory-to-peripheral */
#define CC_SAM_UBS_DS_AM (3u << 16) /* UBS_DS_AM for source */
#define CC_DAM_UBS_DS_AM (3u << 18) /* UBS_DS_AM for destination */
#define CC_DWIDTH_BYTE   0u         /* (0 << 11) 8-bit data width */
#define CC_MBSIZE_SINGLE 0u         /* (0 << 1) burst size 1 */
#define CC_SWREQ         (1u << 6)  /* Software request trigger */
#define CC_PERID_UNUSED  (0x7Fu << 24) /* PERID: unused to avoid errata 6.3 */

/* Data stride value: -1 in 16-bit two's complement */
#define DATA_STRIDE_MINUS1 0xFFFFu

void mcu_task(void)
{
    volatile uint32_t * const xdmac = (volatile uint32_t *)XDMAC_BASE;

    /* 1. Wait until channel 0 is free */
    while (xdmac[XDMAC_GS_OFF / 4u] & GS_ST0_MASK) {
        /* spin */
    }

    /* 2. Write source address (SRAM) */
    xdmac[XDMAC_CSA0_OFF / 4u] = SRAM_BASE;

    /* 3. Write destination address (peripheral register) */
    xdmac[XDMAC_CDA0_OFF / 4u] = PERIPH_DEST_ADDR;

    /* 4. Set microblock length: 16 bytes */
    xdmac[XDMAC_CUBC0_OFF / 4u] = 16u;

    /* 5. Set data stride registers for errata 6.2 workaround:
     *    source data stride = -1, destination data stride = -1 */
    xdmac[XDMAC_CDS_MSP0_OFF / 4u] = (DATA_STRIDE_MINUS1 << 16) | DATA_STRIDE_MINUS1;

    /* 6. Set microblock stride registers to 0 (errata 6.2 workaround) */
    xdmac[XDMAC_CSUS0_OFF / 4u] = 0u;
    xdmac[XDMAC_CDUS0_OFF / 4u] = 0u;

    /* 7. Configure channel 0:
     *    - Peripheral transfer (TYPE=1)
     *    - Memory-to-peripheral (DSYNC=1)
     *    - Source/Dest addressing: UBS_DS_AM (SAM=3, DAM=3) for errata workaround
     *    - Data width: byte (DWIDTH=0)
     *    - Burst size: single (MBSIZE=0)
     *    - Software request (SWREQ=1)
     *    - PERID set to unused (to avoid errata 6.3) */
    xdmac[XDMAC_CC0_OFF / 4u] = CC_TYPE_MEM2PER
                                | CC_DSYNC_MEM2PER
                                | CC_SAM_UBS_DS_AM
                                | CC_DAM_UBS_DS_AM
                                | CC_MBSIZE_SINGLE
                                | CC_SWREQ
                                | CC_DWIDTH_BYTE
                                | CC_PERID_UNUSED;

    /* 8. Enable channel 0 */
    xdmac[XDMAC_GE_OFF / 4u] = GE_EN0_MASK;

    /* The transfer is software-triggered via the SWREQ field in the CC register.
     * According to the datasheet, setting SWREQ in the CC register initiates
     * the transfer when the channel is enabled for a peripheral synchronized transfer. */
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
