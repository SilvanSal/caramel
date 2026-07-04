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

/* Base address of XDMAC */
#define XDMAC_BASE              0x40078000u

/* Write-only control registers */
#define XDMAC_GE_OFFSET         0x00u
#define XDMAC_GE                (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GE_OFFSET))
#define XDMAC_GE_ENABLE         0x00000001u

/* Channel 0 registers */
#define XDMAC_CH0_SA_OFFSET     0x10u
#define XDMAC_CH0_SA            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH0_SA_OFFSET))

#define XDMAC_CH0_DA_OFFSET     0x14u
#define XDMAC_CH0_DA            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH0_DA_OFFSET))

/* Next Descriptor Address, channel 0 */
#define XDMAC_CH0_NDA_OFFSET    0x18u
#define XDMAC_CH0_NDA           (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH0_NDA_OFFSET))

/* Channel Control Register A, channel 0 */
#define XDMAC_CH0_CC_OFFSET     0x1Cu
#define XDMAC_CH0_CC            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH0_CC_OFFSET))

/* Channel Control Register B, channel 0 */
#define XDMAC_CH0_CS_OFFSET     0x30u
#define XDMAC_CH0_CS            (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH0_CS_OFFSET))

/* Channel Control Register D */
#define XDMAC_CH0_CTRL_D_OFFSET 0x3Cu
#define XDMAC_CH0_CTRL_D        (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_CH0_CTRL_D_OFFSET))

/* Global Channel Enable Register */
#define XDMAC_GD_OFFSET         0x50u
#define XDMAC_GD                (*(volatile uint32_t *)(XDMAC_BASE + XDMAC_GD_OFFSET))

/* Channel Control Register A fields */
#define XDMAC_CC_TYPE_PER_TRAN  (0u << 0)
#define XDMAC_CC_DSYNC_PER2MEM (1u << 4)
#define XDMAC_CC_SAM_INCREMENT (0u << 9)
#define XDMAC_CC_DAM_FIXED     (3u << 12)
#define XDMAC_CC_PERID_SHIFT   17u
#define XDMAC_CC_PERID(x)      (((x) & 0x7Fu) << XDMAC_CC_PERID_SHIFT)

/* Channel Control Register D fields */
#define XDMAC_CTRL_D_DSCEN     (1u << 0)
#define XDMAC_CTRL_D_DBDS      (0u << 2)

/* Macro for XDMAC_CS field */
#define XDMAC_CS_DBLSIZE_SHIFT  0u
#define XDMAC_CS_DBLSIZE(x)    (((x) & 0x3Fu) << XDMAC_CS_DBLSIZE_SHIFT)

void mcu_task(void)
{
    /* Globally enable XDMAC */
    XDMAC_GE = XDMAC_GE_ENABLE;

    /* Disable channel 0 via XDMAC_GD (write 0 to corresponding bit) */
    XDMAC_GD = (uint32_t)(~(1u << 0));

    /* Source address */
    XDMAC_CH0_SA = 0x20400000u;

    /* Destination address (fixed) */
    XDMAC_CH0_DA = 0x40018034u;

    /* No descriptor list */
    XDMAC_CH0_NDA = 0u;

    /*
     * Setup Channel Control Register A
     * - TYPE = 0 (memory to peripheral)
     * - DSYNC = peripheral-to-memory (hardware handshake, used to pace transfer)
     *   Note: For SAM E70, peripheral triggered transfers use DSYNC selection
     *   based on flow; here PER2MEM matches requirement of peripheral receiving bytes.
     * - SAM = incrementing source
     * - DAM = fixed destination
     * - PERID = 0 (peripheral ID for hardware handshake, user-provided value needed)
     */
    XDMAC_CH0_CC = XDMAC_CC_TYPE_PER_TRAN
                 | XDMAC_CC_DSYNC_PER2MEM
                 | XDMAC_CC_SAM_INCREMENT
                 | XDMAC_CC_DAM_FIXED
                 | XDMAC_CC_PERID(0);

    /*
     * Setup Channel Control Register D
     * - DBDS = 0 (single AMBA burst per microblock)
     * - DSCEN = 1 (descriptor fetch disabled, using channel registers directly)
     */
    XDMAC_CH0_CTRL_D = XDMAC_CTRL_D_DSCEN;

    /*
     * Setup Channel Control Register B (microblock length)
     * Transfer 16 bytes in a single microblock. DBLSIZE field holds microblock length - 1.
     */
    XDMAC_CH0_CS = XDMAC_CS_DBLSIZE(16u - 1u);

    /* Enable channel 0 */
    XDMAC_GD = (uint32_t)(1u << 0);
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
