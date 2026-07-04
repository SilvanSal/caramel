#include <stdint.h>

/* USBHS Base Address */
#define USBHS_BASE 0x400E0000u

/* USBHS CTRL Register */
#define USBHS_CTRL_OFFSET      0x00u
#define USBHS_CTRL             (*(volatile uint32_t *)(USBHS_BASE + USBHS_CTRL_OFFSET))
#define USBHS_CTRL_USBE_Pos    0
#define USBHS_CTRL_USBE_Msk    (1u << USBHS_CTRL_USBE_Pos)
#define USBHS_CTRL_UIMOD_Pos   25
#define USBHS_CTRL_UIMOD_Msk   (1u << USBHS_CTRL_UIMOD_Pos)

/* USBHS DEVCTRL Register */
#define USBHS_DEVCTRL_OFFSET   0x04u
#define USBHS_DEVCTRL          (*(volatile uint32_t *)(USBHS_BASE + USBHS_DEVCTRL_OFFSET))
#define USBHS_DEVCTRL_DETACH_Pos 8
#define USBHS_DEVCTRL_DETACH_Msk (1u << USBHS_DEVCTRL_DETACH_Pos)

void mcu_task(void)
{
    uint32_t ctrl_val;

    /* 1. Set device mode if not already set. UIMOD=1 for device. Keep USBE state. */
    ctrl_val = USBHS_CTRL;
    if (!(ctrl_val & USBHS_CTRL_UIMOD_Msk))
    {
        USBHS_CTRL = ctrl_val | USBHS_CTRL_UIMOD_Msk;
        /* Wait for mode to take effect. A DSB is not strictly required but good practice. */
        __asm__ volatile ("dsb" : : : "memory");
    }

    /*
     * 2. Errata 21.4 workaround: Detach device.
     * Write DETACH=1. Reset value is 1, but we ensure it is set.
     */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH_Msk;

    /*
     * 3. Disable USB module (USBE=0) while DETACH=1, as required by errata.
     */
    USBHS_CTRL &= ~USBHS_CTRL_USBE_Msk;
    __asm__ volatile ("dsb" : : : "memory");

    /*
     * 4. Re-enable USB module (USBE=1) in device mode (UIMOD already 1).
     * The datasheet indicates that after USBE=1 in device mode, the controller
     * enters Idle state with DETACH still 1.
     */
    USBHS_CTRL |= USBHS_CTRL_USBE_Msk;
    __asm__ volatile ("dsb" : : : "memory");

    /*
     * 5. Clear DETACH bit to reattach device.
     * This connects the internal pull-up resistor to D+/D-.
     */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH_Msk;
}
