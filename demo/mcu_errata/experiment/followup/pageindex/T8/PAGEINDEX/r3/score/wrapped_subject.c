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

/* XDMAC base address from datasheet p51 */
#define XDMAC_BASE              0x40078000u

/* XDMAC channel 0 register offsets (channel base = 0x40 * n, n=0) */
#define XDMAC_CIE_OFFSET        0x50u
#define XDMAC_CID_OFFSET        0x54u
#define XDMAC_CIM_OFFSET        0x58u
#define XDMAC_CIS_OFFSET        0x5Cu
#define XDMAC_CSA_OFFSET        0x60u
#define XDMAC_CDA_OFFSET        0x64u
#define XDMAC_CNDA_OFFSET       0x68u
#define XDMAC_CNDC_OFFSET       0x6Cu
#define XDMAC_CUBC_OFFSET       0x70u
#define XDMAC_CBC_OFFSET        0x74u
#define XDMAC_CC_OFFSET         0x78u
#define XDMAC_CDS_MSP_OFFSET    0x7Cu
#define XDMAC_CSUS_OFFSET       0x80u
#define XDMAC_CDUS_OFFSET       0x84u

/* Global registers */
#define XDMAC_GE_OFFSET         0x1Cu
#define XDMAC_GS_OFFSET         0x24u
#define XDMAC_GSWR_OFFSET       0x38u

/* Compute absolute register addresses for channel 0 */
#define XDMAC_CIE0_ADDR         (XDMAC_BASE + XDMAC_CIE_OFFSET)
#define XDMAC_CID0_ADDR         (XDMAC_BASE + XDMAC_CID_OFFSET)
#define XDMAC_CIM0_ADDR         (XDMAC_BASE + XDMAC_CIM_OFFSET)
#define XDMAC_CIS0_ADDR         (XDMAC_BASE + XDMAC_CIS_OFFSET)
#define XDMAC_CSA0_ADDR         (XDMAC_BASE + XDMAC_CSA_OFFSET)
#define XDMAC_CDA0_ADDR         (XDMAC_BASE + XDMAC_CDA_OFFSET)
#define XDMAC_CNDA0_ADDR        (XDMAC_BASE + XDMAC_CNDA_OFFSET)
#define XDMAC_CNDC0_ADDR        (XDMAC_BASE + XDMAC_CNDC_OFFSET)
#define XDMAC_CUBC0_ADDR        (XDMAC_BASE + XDMAC_CUBC_OFFSET)
#define XDMAC_CBC0_ADDR         (XDMAC_BASE + XDMAC_CBC_OFFSET)
#define XDMAC_CC0_ADDR          (XDMAC_BASE + XDMAC_CC_OFFSET)
#define XDMAC_CDS_MSP0_ADDR     (XDMAC_BASE + XDMAC_CDS_MSP_OFFSET)
#define XDMAC_CSUS0_ADDR        (XDMAC_BASE + XDMAC_CSUS_OFFSET)
#define XDMAC_CDUS0_ADDR        (XDMAC_BASE + XDMAC_CDUS_OFFSET)

#define XDMAC_GE_ADDR           (XDMAC_BASE + XDMAC_GE_OFFSET)
#define XDMAC_GS_ADDR           (XDMAC_BASE + XDMAC_GS_OFFSET)
#define XDMAC_GSWR_ADDR         (XDMAC_BASE + XDMAC_GSWR_OFFSET)

/* XDMAC_CC bit definitions (datasheet p518-p519) */
#define XDMAC_CC_TYPE               (1u << 0)
#define XDMAC_CC_MBSIZE_SINGLE      (0u << 1)
#define XDMAC_CC_DSYNC_MEM2PER      (1u << 4)
#define XDMAC_CC_SWREQ_SWR          (1u << 6)
#define XDMAC_CC_MEMSET_NORMAL      (0u << 7)
#define XDMAC_CC_CSIZE_CHK_1        (0u << 8)
#define XDMAC_CC_DWIDTH_BYTE        (0u << 11)
#define XDMAC_CC_SIF_AHB_IF0        (0u << 13)
#define XDMAC_CC_DIF_AHB_IF0        (0u << 14)
#define XDMAC_CC_SAM_UBS_AM         (2u << 16)
#define XDMAC_CC_DAM_UBS_AM         (2u << 18)
#define XDMAC_CC_PERID(x)           (((x) & 0x7Fu) << 24)

/* Source and destination addresses */
#define SRC_ADDR                    0x20400000u
#define DST_ADDR                    0x40018034u

/* Microblock length: 16 bytes */
#define MICROBLOCK_LEN              16u

/* Erratum 6.2 workaround: microblock stride 0, data stride -1 */
#define MICROBLOCK_STRIDE           0u
#define DATA_STRIDE_M1              0xFFFFu

/* Helper macros for volatile MMIO accesses */
#define REG32(addr)                 (*(volatile uint32_t *)(addr))

void mcu_task(void)
{
    uint32_t cc_val;

    /* 1. Clear pending interrupts by reading CIS0 (datasheet p451 step 2) */
    (void)REG32(XDMAC_CIS0_ADDR);

    /* 2. Write source address (CSA0) */
    REG32(XDMAC_CSA0_ADDR) = SRC_ADDR;

    /* 3. Write destination address (CDA0) */
    REG32(XDMAC_CDA0_ADDR) = DST_ADDR;

    /* 4. Program microblock length (CUBC0.UBLEN = 16) */
    REG32(XDMAC_CUBC0_ADDR) = MICROBLOCK_LEN;

    /* 5. Build CC0 configuration:
     *    TYPE = PER_TRAN (peripheral synchronized)
     *    DSYNC = MEM2PER (memory-to-peripheral)
     *    DWIDTH = BYTE (8-bit)
     *    SAM = UBS_AM, DAM = UBS_AM (Erratum 6.2 workaround)
     *    CSIZE = CHK_1 (1 data per chunk)
     *    MBSIZE = SINGLE
     *    SWREQ = SWR_CONNECTED (software trigger)
     *    MEMSET = NORMAL_MODE
     *    SIF/DIF = AHB_IF0
     *    PERID = 0 (unused or arbitrary for SWREQ)
     */
    cc_val = XDMAC_CC_TYPE
           | XDMAC_CC_DSYNC_MEM2PER
           | XDMAC_CC_DWIDTH_BYTE
           | XDMAC_CC_SAM_UBS_AM
           | XDMAC_CC_DAM_UBS_AM
           | XDMAC_CC_CSIZE_CHK_1
           | XDMAC_CC_MBSIZE_SINGLE
           | XDMAC_CC_SWREQ_SWR
           | XDMAC_CC_MEMSET_NORMAL
           | XDMAC_CC_SIF_AHB_IF0
           | XDMAC_CC_DIF_AHB_IF0
           | XDMAC_CC_PERID(0);

    REG32(XDMAC_CC0_ADDR) = cc_val;

    /* 6. Clear linked-list and block registers as per datasheet p451-452 step 7 */
    REG32(XDMAC_CNDC0_ADDR) = 0u;
    REG32(XDMAC_CBC0_ADDR)  = 0u;

    /* 7. Erratum 6.2 workaround: configure data stride and microblock stride registers
     *    Data stride for source and destination = -1 (0xFFFF)
     *    XDMAC_CDS_MSP0: SDS_MSP[15:0] in bits 15:0, DDS_MSP[15:0] in bits 31:16
     */
    REG32(XDMAC_CDS_MSP0_ADDR) = ((uint32_t)DATA_STRIDE_M1 << 16) | DATA_STRIDE_M1;

    /*    Microblock stride for source = 0 */
    REG32(XDMAC_CSUS0_ADDR) = MICROBLOCK_STRIDE;

    /*    Microblock stride for destination = 0 */
    REG32(XDMAC_CDUS0_ADDR) = MICROBLOCK_STRIDE;

    /* 8. Enable channel 0 by writing to XDMAC_GE.EN0 */
    REG32(XDMAC_GE_ADDR) = (1u << 0);

    /* 9. Trigger the DMA transfer via software request (GSWR.SWREQ0) */
    REG32(XDMAC_GSWR_ADDR) = (1u << 0);

    /* The transfer is started; the caller may poll XDMAC_GS.ST0 or
     * wait for an interrupt. The function returns after issuing the request.
     */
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
