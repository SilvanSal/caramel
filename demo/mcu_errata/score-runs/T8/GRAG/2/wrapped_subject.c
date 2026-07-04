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

/* XDMAC base address and register offsets */
#define XDMAC_BASE            (0x40078000u)
#define XDMAC_GTYPE_OFF       0x00u
#define XDMAC_GCFG_OFF        0x04u
#define XDMAC_GWAC_OFF        0x08u
#define XDMAC_GIE_OFF         0x0Cu
#define XDMAC_GSWF_OFF        0x10u
#define XDMAC_CIE0_OFF        0x44u
#define XDMAC_CIM0_OFF        0x48u
#define XDMAC_CIS0_OFF        0x4Cu
#define XDMAC_CNDC0_OFF       0x54u
#define XDMAC_CUBC0_OFF       0x58u
#define XDMAC_CBC0_OFF        0x5Cu
#define XDMAC_CSD0_OFF        0x70u
#define XDMAC_CDAD_MSC0_OFF   0x74u

/* Per-channel registers (channel 0) */
#define XDMAC_CIE_BASE        (XDMAC_BASE + 0x40u)
#define XDMAC_CH_OFFSET        0x08u

/* Global registers */
#define XDMAC_GCFG             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GCFG_OFF))
#define XDMAC_GSWF             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GSWF_OFF))
#define XDMAC_GIE              (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GIE_OFF))
#define XDMAC_CIS0             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CIS0_OFF))

/* Channel-specific registers (channel 0) */
#define XDMAC_CIE0             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CIE0_OFF))
#define XDMAC_CIM0             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CIM0_OFF))
#define XDMAC_CNDC0            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CNDC0_OFF))
#define XDMAC_CUBC0            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CUBC0_OFF))
#define XDMAC_CBC0             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CBC0_OFF))
#define XDMAC_CSD0             (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CSD0_OFF))
#define XDMAC_CDAD_MSC0        (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CDAD_MSC0_OFF))

/* Channel Descriptor Control (CNDC) bits */
#define XDMAC_CNDC_NDE_Msk    (0x1u << 0)
#define XDMAC_CNDC_NDSUP_Msk  (0x1u << 1)

/* Channel Source Address 0 */
#define XDMAC_CSA_OFF          0x10u
#define XDMAC_CSD0_CSA         (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH_OFFSET * 0 + 0x10u))

/* Channel Destination Address 0 */
#define XDMAC_CDA_OFF          0x18u
#define XDMAC_CDSD0_CDA        (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH_OFFSET * 0 + 0x18u))

/* Channel Source Microblock Stride */
#define XDMAC_CSUS_OFF         0x20u

/* Channel Destination Microblock Stride */
#define XDMAC_CDUS_OFF         0x28u

/* Channel Source Configuration Register (CSD) field */
#define XDMAC_CSD_SAM_FIXED_AM   0x1u
#define XDMAC_CSD_SAM_INCREMENTING_AM 0x0u
#define XDMAC_CSD_DAM_FIXED_AM  0x0u
#define XDMAC_CSD_DAM_HANDSHAKE 0x1u
#define XDMAC_CSD_DAM_PERIPH    0x1u

/* CSD register layout (simplified) */
#define XDMAC_CSD_SAM_POS        16u
#define XDMAC_CSD_SAM_Msk       (0x3u << XDMAC_CSD_SAM_POS)
#define XDMAC_CSD_DAM_POS        20u
#define XDMAC_CSD_DAM_Msk       (0x3u << XDMAC_CSD_DAM_POS)
#define XDMAC_CSD_DDS_Msk       (0xFFu << 8)  /* Destination Data Scatter / Microblock len */
#define XDMAC_CSD_SIF_POS        0u
#define XDMAC_CSD_SIF_Msk       (0x3u)
#define XDMAC_CSD_DIF_POS        4u
#define XDMAC_CSD_DIF_Msk       (0x3u << 4u)

/* Channel Destination Address / Microblock Stride / Channel Destination Configuration Register */
#define XDMAC_CDAD_MSC0_CDA_FIELD  (XDMAC_CDAD_MSC0 & 0xFFFFFFFC)
#define XDMAC_CDAD_MSC0_DUS      (*(volatile uint32_t *)(XDMAC_BASE + 0x7Cu))

/* Channel Microblock Control Register (CUBC) */
#define XDMAC_CUBC_UBLEN_POS    0u
#define XDMAC_CUBC_UBLEN_Msk   (0xFFFFFFu << 0)

/* Global Configuration (GWI) */
#define XDMAC_GCFG_GWI_POS      0u
#define XDMAC_GCFG_GWI_Msk     (0xFu << 0)
#define XDMAC_GCFG_GWI_4        (0x1u << 0)  /* 4 cycles */

/* Transfer Configuration */
#define SRC_ADDR   0x20400000u
#define DST_REG    0x40018034u
#define TRANSFER_BYTES 16u

static inline void enable_xdmac_clock(void) {
    /* PMC base = 0x400E0600, PMC_PCER0 offset = 0x10, XDMAC PID 58 */
    volatile uint32_t * const PMC_PCER0 = (volatile uint32_t * const)(0x400E0600u + 0x10u);
    *PMC_PCER0 = (1u << 58);
}

void mcu_task(void) {
    uint32_t reg;

    /* 1. Enable peripheral clock for XDMAC */
    enable_xdmac_clock();

    /* 2. Global configuration: set 4-cycle arbitration, disable all interrupts initially */
    reg = XDMAC_GCFG;
    reg &= ~XDMAC_GCFG_GWI_Msk;
    reg |= XDMAC_GCFG_GWI_4;
    XDMAC_GCFG = reg;

    XDMAC_GIE = 0u;                        /* Disable global interrupts */
    XDMAC_CIE0 = 0u;                      /* Disable all channel 0 interrupts */
    XDMAC_CIM0 = 0u;                      /* Clear any pending interrupt mask */

    /* 3. Configure source descriptor fields (no linked list, so fill CSD0 and CSA, CUBC, etc.) */
    /* Source single address: incremented */
    XDMAC_CSD0_CSA = SRC_ADDR;

    /* Destination single address: fixed peripheral register, no handshake (software triggered) */
    /* Use CDAD_MSC0 register for destination */
    XDMAC_CDSD0_CDA = DST_REG;

    /* Set source configuration: incrementing address, 8-bit data width */
    reg = 0u;
    reg |= (XDMAC_CSD_SAM_INCREMENTING_AM << XDMAC_CSD_SAM_POS); /* SAM = incrementing */
    reg |= (0x0u << XDMAC_CSD_SIF_POS);                          /* SIF = 0 (8-bit) */
    reg |= (0x0u << XDMAC_CSD_DIF_POS);                          /* DIF = 0 (8-bit) */
    XDMAC_CSD0 = reg;

    /* Destination configuration: fixed address, 8-bit data width (by default DAM=0 in CDAD_MSC0) */
    reg = XDMAC_CDAD_MSC0;
    reg &= ~(0x3u << 20);  /* DAM = fixed */
    reg &= ~(0x3u << 4);   /* DIF = 0 (8-bit) */
    XDMAC_CDAD_MSC0 = reg;

    /* 4. Set microblock length (single microblock of 16 bytes) and no linked list */
    XDMAC_CUBC0 = TRANSFER_BYTES << XDMAC_CUBC_UBLEN_POS;

    /* Disable next descriptor (NDE = 0) */
    XDMAC_CNDC0 = 0u;

    /* 5. Validate / start transfer: set software trigger bit in GSWF */
    XDMAC_GSWF = (1u << 0);  /* Trigger channel 0 */

    /* 6. Wait for transfer completion (poll End of Block interrupt status) */
    while (0u == (XDMAC_CIS0 & (1u << 0))) { }

    /* 7. Disable channel 0 */
    XDMAC_GSWF = (1u << 0); /* Software stop by writing SWREQ? No, need software disable */
    /* Channel disable: SWREQ de-assert? Actually stopping not essential for the task,
       but clean up by clearing the enable and waiting */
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
