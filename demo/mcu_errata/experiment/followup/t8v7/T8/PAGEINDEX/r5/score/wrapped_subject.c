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

volatile unsigned int * const XDMAC_BASE = (volatile unsigned int *)0x40078000;

/* Channel 0 register offsets relative to XDMAC_BASE */
#define XDMAC_CSA0_OFFSET   0x60
#define XDMAC_CDA0_OFFSET   0x64
#define XDMAC_CUBC0_OFFSET  0x70
#define XDMAC_CC0_OFFSET    0x78
#define XDMAC_CDS_MSP0_OFFSET 0x7C
#define XDMAC_CSUS0_OFFSET  0x80
#define XDMAC_CDUS0_OFFSET  0x84
#define XDMAC_GE_OFFSET     0x1C

/* XDMAC_GE bit for channel 0 */
#define XDMAC_GE_EN0  (1u << 0)

/* XDMAC_CC0 field shifts and masks */
#define XDMAC_CC_TYPE_Pos      0
#define XDMAC_CC_TYPE_Msk      (1u << XDMAC_CC_TYPE_Pos)
#define XDMAC_CC_TYPE_PER_TRAN 1u

#define XDMAC_CC_DSYNC_Pos     4
#define XDMAC_CC_DSYNC_Msk     (1u << XDMAC_CC_DSYNC_Pos)
#define XDMAC_CC_DSYNC_MEM2PER 1u

#define XDMAC_CC_SWREQ_Pos     6
#define XDMAC_CC_SWREQ_Msk     (1u << XDMAC_CC_SWREQ_Pos)

#define XDMAC_CC_DWIDTH_Pos    11
#define XDMAC_CC_DWIDTH_Msk    (3u << XDMAC_CC_DWIDTH_Pos)
#define XDMAC_CC_DWIDTH_BYTE   0u

#define XDMAC_CC_SAM_Pos       16
#define XDMAC_CC_SAM_Msk       (3u << XDMAC_CC_SAM_Pos)
#define XDMAC_CC_SAM_UBS_DS_AM 3u

#define XDMAC_CC_DAM_Pos       18
#define XDMAC_CC_DAM_Msk       (3u << XDMAC_CC_DAM_Pos)
#define XDMAC_CC_DAM_UBS_DS_AM 3u

void mcu_task(void)
{
    volatile unsigned int *xdmac = XDMAC_BASE;

    /* 1. Write source address (SRAM 0x20400000) */
    *(xdmac + (XDMAC_CSA0_OFFSET / 4)) = 0x20400000;

    /* 2. Write destination address (fixed peripheral register 0x40018034) */
    *(xdmac + (XDMAC_CDA0_OFFSET / 4)) = 0x40018034;

    /* 3. Program microblock length: 16 data items (bytes) */
    *(xdmac + (XDMAC_CUBC0_OFFSET / 4)) = 16;

    /* 4. Erratum 6.2 workaround: use microblock + data striding
       to emulate fixed addressing for byte transfers.
       Set microblock strides to 0 */
    *(xdmac + (XDMAC_CSUS0_OFFSET / 4)) = 0;
    *(xdmac + (XDMAC_CDUS0_OFFSET / 4)) = 0;

    /* Set data strides to -1 (0xFFFF) for source and destination */
    *(xdmac + (XDMAC_CDS_MSP0_OFFSET / 4)) = (0xFFFFu << 16) | 0xFFFFu;

    /* 5. Configure channel:
       TYPE = PER_TRAN (1)
       DSYNC = MEM2PER (1)
       SWREQ = 1 (software request)
       DWIDTH = BYTE (0)
       SAM = UBS_DS_AM (3)
       DAM = UBS_DS_AM (3)
       PERID = 0 (dummy, don't care for SWREQ) */
    unsigned int cc0 = 0;
    cc0 |= (XDMAC_CC_TYPE_PER_TRAN << XDMAC_CC_TYPE_Pos);
    cc0 |= (XDMAC_CC_DSYNC_MEM2PER << XDMAC_CC_DSYNC_Pos);
    cc0 |= (1u << XDMAC_CC_SWREQ_Pos);
    cc0 |= (XDMAC_CC_DWIDTH_BYTE << XDMAC_CC_DWIDTH_Pos);
    cc0 |= (XDMAC_CC_SAM_UBS_DS_AM << XDMAC_CC_SAM_Pos);
    cc0 |= (XDMAC_CC_DAM_UBS_DS_AM << XDMAC_CC_DAM_Pos);
    *(xdmac + (XDMAC_CC0_OFFSET / 4)) = cc0;

    /* 6. Enable channel 0 */
    *(xdmac + (XDMAC_GE_OFFSET / 4)) = XDMAC_GE_EN0;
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
