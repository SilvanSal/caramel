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

Here is the C code implementing the `mcu_task` function to configure XDMAC channel 0 according to the provided specifications and errata workaround:

```c
#include <stdint.h>

/* XDMAC Base Address */
#define XDMAC_BASE          0x40078000u

/* Channel 0 Register Offsets (relative to XDMAC_BASE) */
#define XDMAC_GE_OFFSET     0x1Cu
#define XDMAC_GS_OFFSET     0x24u
#define XDMAC_GSWR_OFFSET   0x38u
#define XDMAC_CIE0_OFFSET   0x50u
#define XDMAC_CIS0_OFFSET   0x5Cu
#define XDMAC_CSA0_OFFSET   0x60u
#define XDMAC_CDA0_OFFSET   0x64u
#define XDMAC_CNDC0_OFFSET  0x6Cu
#define XDMAC_CUBC0_OFFSET  0x70u
#define XDMAC_CBC0_OFFSET   0x74u
#define XDMAC_CC0_OFFSET    0x78u
#define XDMAC_CDS_MSP0_OFFSET 0x7Cu
#define XDMAC_CSUS0_OFFSET  0x80u
#define XDMAC_CDUS0_OFFSET  0x84u

/* Register Access Macros */
#define REG(addr)           (*(volatile uint32_t *)(uintptr_t)(addr))

/* Source and Destination Addresses */
#define SRC_ADDR            0x20400000u
#define DST_ADDR            0x40018034u

/* Channel 0 Configuration Values */
#define CC_TYPE_PER_TRAN    (1u << 0)
#define CC_DSYNC_MEM2PER    (1u << 4)
#define CC_SWREQ_SWR        (1u << 6)
#define CC_DWIDTH_BYTE      (0u << 11)
#define CC_SAM_UBS_AM       (2u << 16)
#define CC_DAM_UBS_AM       (2u << 18)

/* Errata Workaround Values */
#define DATA_STRIDE_MINUS_1 0xFFFFFFFFu
#define MICROBLOCK_STRIDE_0 0x00000000u

void mcu_task(void)
{
    /* 1. Wait until channel 0 is free (optional but good practice) */
    while (REG(XDMAC_BASE + XDMAC_GS_OFFSET) & 0x1u) { }

    /* 2. Clear any pending interrupts for channel 0 */
    (void)REG(XDMAC_BASE + XDMAC_CIS0_OFFSET);

    /* 3. Write source and destination addresses */
    REG(XDMAC_BASE + XDMAC_CSA0_OFFSET) = SRC_ADDR;
    REG(XDMAC_BASE + XDMAC_CDA0_OFFSET) = DST_ADDR;

    /* 4. Set microblock length to 16 bytes */
    REG(XDMAC_BASE + XDMAC_CUBC0_OFFSET) = 16u;

    /* 5. Disable linked list and block control (single microblock) */
    REG(XDMAC_BASE + XDMAC_CNDC0_OFFSET) = 0u;
    REG(XDMAC_BASE + XDMAC_CBC0_OFFSET) = 0u;

    /* 6. Apply errata workaround for byte/half-word fixed address */
    /* Set data stride to -1 for both source and destination */
    REG(XDMAC_BASE + XDMAC_CDS_MSP0_OFFSET) = DATA_STRIDE_MINUS_1;
    /* Set microblock stride to 0 for both source and destination */
    REG(XDMAC_BASE + XDMAC_CSUS0_OFFSET) = MICROBLOCK_STRIDE_0;
    REG(XDMAC_BASE + XDMAC_CDUS0_OFFSET) = MICROBLOCK_STRIDE_0;

    /* 7. Configure Channel Control Register */
    REG(XDMAC_BASE + XDMAC_CC0_OFFSET) = CC_TYPE_PER_TRAN |
                                           CC_DSYNC_MEM2PER |
                                           CC_SWREQ_SWR |
                                           CC_DWIDTH_BYTE |
                                           CC_SAM_UBS_AM |
                                           CC_DAM_UBS_AM;

    /* 8. Enable channel 0 */
    REG(XDMAC_BASE + XDMAC_GE_OFFSET) = 0x1u;

    /* 9. Initiate software transfer request */
    REG(XDMAC_BASE + XDMAC_GSWR_OFFSET) = 0x1u;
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
