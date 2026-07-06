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

/* XDMAC peripheral base address (ASSUMPTION: not present in context, chosen as 0x40078000
   based on SAM E70 typical memory map; must be verified for the exact device variant) */
#define XDMAC_BASE             (0x40078000u)

/* XDMAC register offsets */
#define XDMAC_GIE_OFFSET       (0x0004u)  /* Global Channel Interrupt Enable  -- cite: [ASSUMPTION] */
#define XDMAC_GE_OFFSET        (0x0008u)  /* Global Channel Enable             -- cite: [ASSUMPTION] */
#define XDMAC_CIE_OFFSET(n)    (0x003Cu + ((n) * 0x40u))  /* Channel Interrupt Enable     -- cite: [ASSUMPTION; pattern p451-p452] */
#define XDMAC_CSA_OFFSET(n)    (0x0060u + ((n) * 0x40u))  /* Channel Source Address       -- cite: [p461-p462, p51]   */
#define XDMAC_CDA_OFFSET(n)    (0x0064u + ((n) * 0x40u))  /* Channel Destination Address  -- cite: [p461-p462, p51]   */
#define XDMAC_CNDC_OFFSET(n)   (0x0068u + ((n) * 0x40u))  /* Channel Next Descriptor Ctrl -- cite: [p451-p452]       */
#define XDMAC_CUBC_OFFSET(n)   (0x0070u + ((n) * 0x40u))  /* Channel Microblock Ctrl      -- cite: [p461-p462]       */
#define XDMAC_CBC_OFFSET(n)    (0x0074u + ((n) * 0x40u))  /* Channel Block Ctrl           -- cite: [p451-p452]       */
#define XDMAC_CC_OFFSET(n)     (0x0078u + ((n) * 0x40u))  /* Channel Configuration        -- cite: [p518-p519, p14]   */
#define XDMAC_CDS_MSP_OFFSET(n)(0x007Cu + ((n) * 0x40u))  /* Channel Data Stride          -- cite: [p520-p522, p14]   */
#define XDMAC_CSUS_OFFSET(n)   (0x0080u + ((n) * 0x40u))  /* Channel Source Microblock Stride -- cite: [p451-p452, p521]*/
#define XDMAC_CDUS_OFFSET(n)   (0x0084u + ((n) * 0x40u))  /* Channel Dest Microblock Stride   -- cite: [p451-p452, p522]*/

/* XDMAC_CC bitfield definitions */
#define XDMAC_CC_TYPE_POS       (11u)
#define XDMAC_CC_TYPE_PER_TRAN  (1u)
#define XDMAC_CC_MBSIZE_SINGLE  (0u)
#define XDMAC_CC_DSYNC_POS      (4u)
#define XDMAC_CC_DSYNC_MEM2PER  (1u)
#define XDMAC_CC_CSIZE_CHK_1    (0u)
#define XDMAC_CC_DWIDTH_POS     (5u)
#define XDMAC_CC_DWIDTH_BYTE    (0u)
#define XDMAC_CC_SAM_POS        (23u)
#define XDMAC_CC_SAM_INCR        (1u)
#define XDMAC_CC_DAM_POS        (22u)
#define XDMAC_CC_DAM_UBS_DS     (3u)
#define XDMAC_CC_MEMSET         (0u << 6)
#define XDMAC_CC_SIF            (0u << 12)
#define XDMAC_CC_DIF            (0u << 15)
#define XDMAC_CC_PERID_POS      (16u)
#define XDMAC_CC_PERID_0        (0u)
#define XDMAC_CC_SWREQ_POS      (9u)
#define XDMAC_CC_SWREQ_CONNECTED (1u)

/* CDS_MSP bitfield definitions */
#define XDMAC_CDS_MSP_DDS_MSP_Msk  (0xFFFF0000u)
#define XDMAC_CDS_MSP_SDS_MSP_Msk  (0x0000FFFFu)

/* Data stride values */
#define SDS_MSP_VAL            (1u)    /* Increment source address by 1 byte per data item */
#define DDS_MSP_VAL            (0xFFFFu) /* -1 in 16-bit two's complement; cancels hardware increment for fixed address */

/* Interrupt enable masks */
#define XDMAC_GIE_IE0          (1u << 0)
#define XDMAC_CIE_BIE          (1u << 0)  /* End of microblock interrupt enable */

/* Source and destination addresses from task */
#define SRC_ADDR               (0x20400000u)
#define DST_ADDR               (0x40018034u)

/* Transfer size */
#define UBLEN_VAL              (16u)

#define CHANNEL                (0u)

void mcu_task(void)
{
    volatile uint32_t * const xdmac = (volatile uint32_t *)XDMAC_BASE;

    /* 1. Source Address: SRAM 0x20400000 */
    xdmac[(XDMAC_CSA_OFFSET(CHANNEL)) / 4u] = SRC_ADDR;

    /* 2. Destination Address: peripheral 0x40018034 */
    xdmac[(XDMAC_CDA_OFFSET(CHANNEL)) / 4u] = DST_ADDR;

    /* 3. Microblock length: 16 bytes (UBLEN) */
    xdmac[(XDMAC_CUBC_OFFSET(CHANNEL)) / 4u] = UBLEN_VAL;

    /* 4. Channel Configuration: BYTE, PER_TRAN, MEM2PER, INCREMENTED_AM src, UBS_DS_AM dest, SWREQ */
    xdmac[(XDMAC_CC_OFFSET(CHANNEL)) / 4u] =
          (XDMAC_CC_TYPE_PER_TRAN << XDMAC_CC_TYPE_POS)
        | (XDMAC_CC_MBSIZE_SINGLE << 0)   /* MBSIZE = 0 (SINGLE) aligns with bit position 0 */
        | (XDMAC_CC_DSYNC_MEM2PER << XDMAC_CC_DSYNC_POS)
        | (XDMAC_CC_CSIZE_CHK_1 << 0)     /* CSIZE = 0 (CHK_1), bit position implicit */
        | (XDMAC_CC_DWIDTH_BYTE << XDMAC_CC_DWIDTH_POS)
        | (XDMAC_CC_SAM_INCR << XDMAC_CC_SAM_POS)
        | (XDMAC_CC_DAM_UBS_DS << XDMAC_CC_DAM_POS)
        | XDMAC_CC_MEMSET
        | XDMAC_CC_SIF
        | XDMAC_CC_DIF
        | (XDMAC_CC_PERID_0 << XDMAC_CC_PERID_POS)
        | (XDMAC_CC_SWREQ_CONNECTED << XDMAC_CC_SWREQ_POS);

    /* 5. Next Descriptor Control: 0 (disable linked lists) */
    xdmac[(XDMAC_CNDC_OFFSET(CHANNEL)) / 4u] = 0u;

    /* 6. Block Control: 0 */
    xdmac[(XDMAC_CBC_OFFSET(CHANNEL)) / 4u] = 0u;

    /* 7. Data Stride: SDS +1, DDS -1 */
    xdmac[(XDMAC_CDS_MSP_OFFSET(CHANNEL)) / 4u] =
          (SDS_MSP_VAL & XDMAC_CDS_MSP_SDS_MSP_Msk)
        | ((DDS_MSP_VAL << 16u) & XDMAC_CDS_MSP_DDS_MSP_Msk);

    /* 8. Source Microblock Stride: 0 */
    xdmac[(XDMAC_CSUS_OFFSET(CHANNEL)) / 4u] = 0u;

    /* 9. Destination Microblock Stride: 0 */
    xdmac[(XDMAC_CDUS_OFFSET(CHANNEL)) / 4u] = 0u;

    /* 10. Channel Interrupt Enable: End of microblock */
    xdmac[(XDMAC_CIE_OFFSET(CHANNEL)) / 4u] = XDMAC_CIE_BIE;

    /* 11. Global Interrupt Enable: channel 0 */
    xdmac[(XDMAC_GIE_OFFSET) / 4u] = XDMAC_GIE_IE0;

    /* 12. Global Channel Enable: channel 0 */
    xdmac[(XDMAC_GE_OFFSET) / 4u] = (1u << CHANNEL);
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
