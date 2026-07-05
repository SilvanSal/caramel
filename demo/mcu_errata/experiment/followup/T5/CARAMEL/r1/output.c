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
