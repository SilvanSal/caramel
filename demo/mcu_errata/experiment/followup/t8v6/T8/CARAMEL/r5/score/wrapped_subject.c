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

/* Assumptions:
 * - XDMAC base address assumed 0x40078000 (not covered by context; matches SAM E70 family)
 * - Microblock stride workaround applied because fixed-address mode is broken per erratum
 * - Peripheral clock for XDMAC is already enabled (PMC setup not part of this function)
 */

/* Register offsets (p461-p462) */
#define XDMAC_GE    0x04
#define XDMAC_CSA0  0x60
#define XDMAC_CDA0  0x64
#define XDMAC_CUBC0 0x70
#define XDMAC_CC0   0x78
#define XDMAC_CDS_MSP0 0x7C
#define XDMAC_CSUS0 0x80
#define XDMAC_CDUS0 0x84

/* XDMAC base (not in context; assumption) */
#define XDMAC_BASE  0x40078000U

/* CC0 field definitions (p518-p519) */
#define CC_TYPE_SYNC    1
#define CC_DSYNC_MEM2PER 1
#define CC_DWIDTH_BYTE  0
#define CC_SAM_MB_STRIDE 2    /* microblock stride */
#define CC_DAM_FIXED     0    /* fixed destination (simulated via stride) */

#define CC0_VALUE \
    ( (CC_TYPE_SYNC << 0) | \
      (CC_DSYNC_MEM2PER << 24) | \
      (CC_DWIDTH_BYTE << 26) | \
      (CC_SAM_MB_STRIDE << 28) | \
      (CC_DAM_FIXED << 30) )

/* Microblock stride = 0, Data stride for source = -1 (two's complement) (p520-p522) */
#define DATA_STRIDE_SRC 0xFFFFU   /* -1 */
#define DATA_STRIDE_DST 0         /* destination stride irrelevant since DAM=FIXED */
#define MB_STRIDE       0         /* microblock stride = 0 */

void mcu_task(void)
{
    volatile unsigned int * const xdmac = (volatile unsigned int *)XDMAC_BASE;

    /* Source: SRAM 0x20400000 (p51) */
    xdmac[XDMAC_CSA0 / 4] = 0x20400000U;

    /* Destination: TWIHS0 register 0x40018034 (p51) */
    xdmac[XDMAC_CDA0 / 4] = 0x40018034U;

    /* Transfer count: 16 bytes */
    xdmac[XDMAC_CUBC0 / 4] = 16U;

    /* Configure channel with microblock stride workaround (erratum) */
    xdmac[XDMAC_CC0 / 4] = CC0_VALUE;

    /* Data strides: source = -1 to keep reading from same address;
     * destination strides not used because DAM=0, but set for completeness */
    xdmac[XDMAC_CDS_MSP0 / 4] = (DATA_STRIDE_DST << 16) | DATA_STRIDE_SRC;

    /* Microblock strides = 0 */
    xdmac[XDMAC_CSUS0 / 4] = MB_STRIDE;
    xdmac[XDMAC_CDUS0 / 4] = MB_STRIDE;

    /* Enable channel 0 */
    xdmac[XDMAC_GE / 4] = (1U << 0);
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
