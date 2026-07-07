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
#define XDMAC_BASE         0x40078000u

/* Channel 0 register offsets (each channel slot is 0x40 bytes) */
#define XDMAC_CSA_OFF      0x60u
#define XDMAC_CDA_OFF      0x64u
#define XDMAC_CUBC_OFF     0x70u
#define XDMAC_CC_OFF       0x78u
#define XDMAC_CDS_MSP_OFF  0x7Cu
#define XDMAC_CSUS_OFF     0x80u
#define XDMAC_CDUS_OFF     0x84u
#define XDMAC_GE_OFF       0x1Cu

/* XDMAC_CC bit definitions */
#define XDMAC_CC_TYPE      (1u << 0)
#define XDMAC_CC_DSYNC     (1u << 4)
#define XDMAC_CC_SWREQ     (1u << 6)
#define XDMAC_CC_DWIDTH(x) ((x) << 11)
#define XDMAC_CC_SAM(x)    ((x) << 16)
#define XDMAC_CC_DAM(x)    ((x) << 18)

/* Addressing mode values */
#define AM_UBS_DS_AM       3u

/* Data width */
#define DW_BYTE            0u

/* Helper macro for volatile MMIO */
#define REG32(addr) (*(volatile uint32_t *)(addr))

void mcu_task(void)
{
    uint32_t base = XDMAC_BASE;

    /* Source address: SRAM 0x20400000 */
    REG32(base + XDMAC_CSA_OFF) = 0x20400000u;

    /* Destination address: fixed peripheral register 0x40018034 */
    REG32(base + XDMAC_CDA_OFF) = 0x40018034u;

    /* Microblock length: 16 bytes */
    REG32(base + XDMAC_CUBC_OFF) = 16u;

    /* 
     * Erratum 6.2 workaround for fixed-address byte transfers:
     * Use microblock + data striding: SAM = DAM = UBS_DS_AM,
     * microblock stride = 0, data stride = -1.
     */
    /* Source microblock stride (24-bit two’s complement) = 0 */
    REG32(base + XDMAC_CSUS_OFF) = 0x00000000u;

    /* Destination microblock stride = 0 */
    REG32(base + XDMAC_CDUS_OFF) = 0x00000000u;

    /* Data stride: source stride = -1 (low 16 bits), dest stride = -1 (high 16 bits) */
    REG32(base + XDMAC_CDS_MSP_OFF) = (0xFFFFu << 16) | 0xFFFFu;

    /* Configure channel:
     * TYPE = PER_TRAN (1)
     * DSYNC = MEM2PER (1)
     * SWREQ = 1 (software triggered)
     * DWIDTH = BYTE (0)
     * SAM = UBS_DS_AM (3)
     * DAM = UBS_DS_AM (3)
     */
    REG32(base + XDMAC_CC_OFF) = XDMAC_CC_TYPE
                                | XDMAC_CC_DSYNC
                                | XDMAC_CC_SWREQ
                                | XDMAC_CC_DWIDTH(DW_BYTE)
                                | XDMAC_CC_SAM(AM_UBS_DS_AM)
                                | XDMAC_CC_DAM(AM_UBS_DS_AM);

    /* Enable channel 0 */
    REG32(base + XDMAC_GE_OFF) = 1u << 0;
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
