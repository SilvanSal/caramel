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

/* ============= Hardware Base Address ============= */
#define USBHS_BASE          0x40038000UL   /* p51 */

/* ============= Register Offsets ============= */
#define USBHS_DEVCTRL_OFF   0x0000  /* p813 */
#define USBHS_CTRL_OFF      0x0800  /* p807 */

/* ============= DEVCTRL Register (offset 0x0000) ============= */
/* bit 8: DETACH (p814) */
#define USBHS_DEVCTRL_DETACH_MASK   (1UL << 8)
#define USBHS_DEVCTRL_DETACH_DETACH (1UL << 8)  /* 1 = physically detach */
#define USBHS_DEVCTRL_DETACH_ATTACH (0UL << 8)  /* 0 = reconnect        */

/* ============= CTRL Register (offset 0x0800) ============= */
/* bit 15: USBE (p808) */
#define USBHS_CTRL_USBE_MASK  (1UL << 15)
#define USBHS_CTRL_USBE_ENABLE  (1UL << 15)  /* 1 = enable USBHS    */
#define USBHS_CTRL_USBE_DISABLE (0UL << 15)  /* 0 = disable USBHS   */

/* ============= Volatile MMIO Accessors ============= */
#define REG(addr)  (*(volatile uint32_t *)(addr))

static inline void write32(uintptr_t addr, uint32_t val)
{
    REG(addr) = val;
}

static inline uint32_t read32(uintptr_t addr)
{
    return REG(addr);
}

/* ============= Required Function ============= */

/*
 * Perform a software-controlled detach from USB, then
 * re-enable and re-attach the USBHS device controller.
 *
 * Per CARAMEL p32 workaround:
 * 1. Set DEVCTRL.DETACH = 1  (physically detach)
 * 2. Clear CTRL.USBE = 0     (disable USB module)
 * 3. Set CTRL.USBE = 1       (enable USB module)
 * 4. Clear DEVCTRL.DETACH = 0 (reconnect)
 */
void mcu_task(void)
{
    const uintptr_t devctrl = USBHS_BASE + USBHS_DEVCTRL_OFF;
    const uintptr_t ctrl    = USBHS_BASE + USBHS_CTRL_OFF;
    uint32_t reg_val;

    /* ---- Step 1: set DETACH = 1 (physically detach) ---- */
    reg_val  = read32(devctrl);
    reg_val |= USBHS_DEVCTRL_DETACH_MASK;   /* set bit 8 */
    write32(devctrl, reg_val);

    /* ---- Step 2: clear USBE = 0 (disable USB module) ---- */
    reg_val  = read32(ctrl);
    reg_val &= ~USBHS_CTRL_USBE_MASK;       /* clear bit 15 */
    write32(ctrl, reg_val);

    /* ---- Step 3: set USBE = 1 (enable USB module) ---- */
    reg_val  = read32(ctrl);
    reg_val |= USBHS_CTRL_USBE_MASK;        /* set bit 15 */
    write32(ctrl, reg_val);

    /* ---- Step 4: clear DETACH = 0 (reconnect) ---- */
    reg_val  = read32(devctrl);
    reg_val &= ~USBHS_DEVCTRL_DETACH_MASK;  /* clear bit 8 */
    write32(devctrl, reg_val);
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
