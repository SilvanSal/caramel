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

/* Base address (from p51) */
#define USBHS_BASE        0x40038000u

/* Register offsets (from p807, p813) */
#define USBHS_DEVCTRL_OFFSET  0x0000u
#define USBHS_CTRL_OFFSET     0x0800u

/* Register addresses */
#define USBHS_DEVCTRL  (*(volatile uint32_t *)(USBHS_BASE + USBHS_DEVCTRL_OFFSET))
#define USBHS_CTRL     (*(volatile uint32_t *)(USBHS_BASE + USBHS_CTRL_OFFSET))

/* USBHS_CTRL bits (from p807-p808) */
#define USBHS_CTRL_USBE_Pos     15
#define USBHS_CTRL_USBE_Msk     (1u << USBHS_CTRL_USBE_Pos)
#define USBHS_CTRL_FRZCLK_Pos   14
#define USBHS_CTRL_FRZCLK_Msk   (1u << USBHS_CTRL_FRZCLK_Pos)
#define USBHS_CTRL_UIMOD_Pos    25
#define USBHS_CTRL_UIMOD_Msk    (1u << USBHS_CTRL_UIMOD_Pos)
#define USBHS_CTRL_UID_Pos      24
#define USBHS_CTRL_UID_Msk      (1u << USBHS_CTRL_UID_Pos)

/* USBHS_DEVCTRL bits (from p813-p814) */
#define USBHS_DEVCTRL_DETACH_Pos 8
#define USBHS_DEVCTRL_DETACH_Msk (1u << USBHS_DEVCTRL_DETACH_Pos)

/*
 * Software-controlled disconnect and reattach sequence for USBHS high-speed
 * device mode, following the workaround described on p32:
 *   1. Set DETACH to physically detach the device.
 *   2. Clear USBE to disable the USB module.
 *   3. Set USBE to re-enable the module.
 *   4. Clear DETACH to reconnect the device.
 * The FRZCLK, UIMOD, and UID bits are not modified; their current values
 * are preserved through read-modify-write operations.
 */
void mcu_task(void)
{
    uint32_t ctrl_val;
    uint32_t devctrl_val;

    /* Step 1: Detach the device by setting DETACH bit (p32, p814) */
    devctrl_val = USBHS_DEVCTRL;
    devctrl_val |= USBHS_DEVCTRL_DETACH_Msk;
    USBHS_DEVCTRL = devctrl_val;

    /* Step 2: Disable USBHS by clearing USBE (p32, p808) */
    ctrl_val = USBHS_CTRL;
    ctrl_val &= ~USBHS_CTRL_USBE_Msk;
    USBHS_CTRL = ctrl_val;

    /* Step 3: Re-enable USBHS by setting USBE (p32, p808) */
    ctrl_val = USBHS_CTRL;
    ctrl_val |= USBHS_CTRL_USBE_Msk;
    USBHS_CTRL = ctrl_val;

    /* Step 4: Reattach the device by clearing DETACH bit (p32, p814) */
    devctrl_val = USBHS_DEVCTRL;
    devctrl_val &= ~USBHS_DEVCTRL_DETACH_Msk;
    USBHS_DEVCTRL = devctrl_val;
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
