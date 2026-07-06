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

/* XDMAC base address */
#define XDMAC_BASE       0x40078000u

/* Global registers (offsets) */
#define XDMAC_GE         0x1C
#define XDMAC_GS         0x24
#define XDMAC_GSWR       0x38

/* Channel 0 registers (offset from XDMAC_BASE) */
#define XDMAC_CSA0       0x60
#define XDMAC_CDA0       0x64
#define XDMAC_CUBC0      0x70
#define XDMAC_CC0        0x78
#define XDMAC_CDS_MSP0   0x7C
#define XDMAC_CSUS0      0x80
#define XDMAC_CDUS0      0x84
#define XDMAC_CIS0       0x5C

/* Register bit definitions */
#define XDMAC_GE_EN0     (1u << 0)

#define XDMAC_CC_TYPE    (1u << 0)
#define XDMAC_CC_DSYNC   (1u << 4)
#define XDMAC_CC_SWREQ   (1u << 6)
#define XDMAC_CC_DWIDTH_BYTE   0u
#define XDMAC_CC_CSIZE_1       0u
#define XDMAC_CC_MBSIZE_SINGLE 0u
#define XDMAC_CC_SAM_UBS_DS_AM (3u << 16)
#define XDMAC_CC_DAM_UBS_DS_AM (3u << 18)

#define XDMAC_CIS_BIS    (1u << 0)

/* Helper macro to access registers */
#define REG(addr)       (*(volatile uint32_t *)(uintptr_t)(addr))

void mcu_task(void)
{
    uint32_t base = XDMAC_BASE;

    /* 1. Ensure channel is disabled (poll GS) - assume it is free */
    while (REG(base + XDMAC_GS) & XDMAC_GE_EN0) {}

    /* 2. Write Source Address */
    REG(base + XDMAC_CSA0) = 0x20400000u;

    /* 3. Write Destination Address (fixed 8-bit peripheral register) */
    REG(base + XDMAC_CDA0) = 0x40018034u;

    /* 4. Microblock length = 16 data (bytes) */
    REG(base + XDMAC_CUBC0) = 16u;

    /* 5. Errata 6.2 workaround: microblock stride = 0, data stride = -1 */
    /* Data stride register: SDS_MSP = -1, DDS_MSP = -1 */
    REG(base + XDMAC_CDS_MSP0) = (0xFFFFu << 16) | 0xFFFFu;

    /* Microblock stride registers: SUBS = 0, DUBS = 0 */
    REG(base + XDMAC_CSUS0) = 0u;
    REG(base + XDMAC_CDUS0) = 0u;

    /* 6. Configure channel:
     * - TYPE=1 (peripheral transfer)
     * - DSYNC=1 (memory-to-peripheral)
     * - SWREQ=1 (software request)
     * - DWIDTH=0 (byte)
     * - CSIZE=0 (1 data per chunk with software trigger; each SWREQ triggers a chunk)
     * - MBSIZE=0 (single burst)
     * - SAM=3 (UBS_DS_AM) - errata workaround
     * - DAM=3 (UBS_DS_AM) - errata workaround
     * - PERID=0 (won't be used, but 0 is fine)
     */
    REG(base + XDMAC_CC0) = XDMAC_CC_TYPE
                           | XDMAC_CC_DSYNC
                           | XDMAC_CC_SWREQ
                           | XDMAC_CC_DWIDTH_BYTE
                           | XDMAC_CC_CSIZE_1
                           | XDMAC_CC_MBSIZE_SINGLE
                           | XDMAC_CC_SAM_UBS_DS_AM
                           | XDMAC_CC_DAM_UBS_DS_AM;

    /* 7. Enable channel 0 */
    REG(base + XDMAC_GE) = XDMAC_GE_EN0;

    /* 8. Issue 16 software requests (1 per byte) */
    for (unsigned int i = 0; i < 16u; i++)
    {
        REG(base + XDMAC_GSWR) = XDMAC_GE_EN0;
    }

    /* 9. Wait for end of block interrupt status */
    while (!(REG(base + XDMAC_CIS0) & XDMAC_CIS_BIS)) {}

    /* 10. Disable channel (optional, for cleanup) - not strictly required */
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
