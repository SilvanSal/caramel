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

/* Assumptions (from CARAMEL context coverage note):
   XDMAC peripheral base address not present in bound claims.
   Using typical SAM E70 XDMAC base: 0x40078000.
   This is an explicit assumption. */
#define XDMAC_BASE          0x40078000u

/* XDMAC register offsets (p461-p462) */
#define XDMAC_GE            (*(volatile uint32_t *)(XDMAC_BASE + 0x04))
#define XDMAC_GS            (*(volatile uint32_t *)(XDMAC_BASE + 0x08))
#define XDMAC_GRS           (*(volatile const uint32_t *)(XDMAC_BASE + 0x0C))
#define XDMAC_CSA0          (*(volatile uint32_t *)(XDMAC_BASE + 0x60))
#define XDMAC_CDA0          (*(volatile uint32_t *)(XDMAC_BASE + 0x64))
#define XDMAC_CUBC0         (*(volatile uint32_t *)(XDMAC_BASE + 0x70))
#define XDMAC_CC0           (*(volatile uint32_t *)(XDMAC_BASE + 0x78))
#define XDMAC_CDS_MSP0      (*(volatile uint32_t *)(XDMAC_BASE + 0x7C))
#define XDMAC_CSUS0         (*(volatile uint32_t *)(XDMAC_BASE + 0x80))
#define XDMAC_CDUS0         (*(volatile uint32_t *)(XDMAC_BASE + 0x84))

/* XDMAC_GE fields (p451-p452) */
#define XDMAC_GE_EN0        (1u << 0)

/* XDMAC_CC fields (p518-p519) */
#define XDMAC_CC_TYPE_SYNC  (1u << 0)
#define XDMAC_CC_DSYNC_MEM2PER (1u << 4)
#define XDMAC_CC_DAM(val)   ((val) << 8)
#define XDMAC_CC_SAM(val)   ((val) << 16)
#define XDMAC_CC_DWIDTH_BYTE (0u << 20)

/* Addressing modes (p518-p519) */
#define ADDR_MODE_FIXED     0u
#define ADDR_MODE_MSTRIDE   2u    /* microblock stride */
#define ADDR_MODE_MSTRIDE_DAT 3u  /* microblock + data stride */

/* Data stride macro (p520-p522) for CDS_MSP when MEMSET=0 */
#define DATA_STRIDE(src, dst) (((uint32_t)(dst) << 16) | ((uint32_t)(src) & 0xFFFFu))

void mcu_task(void)
{
    /* Source: SRAM at 0x20400000 (p51) */
    uint32_t src_addr = 0x20400000u;
    /* Destination: fixed peripheral address 0x40018034 (p51, TWIHS0 space) */
    uint32_t dst_addr = 0x40018034u;
    /* Transfer count: 16 bytes */
    uint32_t count = 16u;

    /* Workaround for XDMAC erratum (p14):
       For fixed destination, use microblock+data stride addressing
       with microblock stride 0 and data stride -1.
       SAM = 1 (incrementing), DAM = 3 (microblock+data stride). */

    /* Set source address (incrementing) */
    XDMAC_CSA0 = src_addr;
    /* Set destination address (fixed — handled by stride) */
    XDMAC_CDA0 = dst_addr;
    /* Set microblock length (whole transfer as single microblock) */
    XDMAC_CUBC0 = count;
    /* Clear CNDC, CBC, CSUS, CDUS when not using striding (p451-p452).
       CSUS and CDUS are used for microblock stride; set to 0. */
    XDMAC_CSUS0 = 0u;
    XDMAC_CDUS0 = 0u;
    /* Configure data stride: source stride -1, destination stride 0 (p14, p520-p522)
       Source data stride is two's complement -1: 0xFFFF.
       Destination data stride is 0. */
    XDMAC_CDS_MSP0 = DATA_STRIDE(0xFFFFu, 0x0000u);
    /* Configure channel:
       TYPE=1 (synchronized), DSYNC=1 (mem-to-periph),
       SAM=1 (incrementing), DAM=3 (microblock+data stride),
       DWIDTH=0 (byte). */
    XDMAC_CC0 = XDMAC_CC_TYPE_SYNC |
                XDMAC_CC_DSYNC_MEM2PER |
                XDMAC_CC_SAM(ADDR_MODE_MSTRIDE_DAT) |
                XDMAC_CC_DAM(ADDR_MODE_MSTRIDE_DAT) |
                XDMAC_CC_DWIDTH_BYTE;
    /* Enable channel 0 (p451-p452) */
    XDMAC_GE = XDMAC_GE_EN0;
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
