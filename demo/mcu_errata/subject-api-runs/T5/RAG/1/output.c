#include <stdint.h>

/* USBHS Base Address */
#define USBHS_BASE 0x40038000u

/* USBHS CTRL Register */
#define USBHS_CTRL         (*(volatile uint32_t *)(USBHS_BASE + 0x0000u))
#define USBHS_CTRL_USBE    0x00000001u
#define USBHS_CTRL_UIMOD   0x00000002u

/* USBHS DEVCTRL Register */
#define USBHS_DEVCTRL       (*(volatile uint32_t *)(USBHS_BASE + 0x00A0u))
#define USBHS_DEVCTRL_DETACH 0x00000100u

void mcu_task(void)
{
    /* Perform software disconnect from USB bus (device detach) */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    /* Disable USB module */
    USBHS_CTRL &= ~USBHS_CTRL_USBE;

    /* Re-enable USB module in Device mode */
    USBHS_CTRL |= USBHS_CTRL_USBE;
    USBHS_CTRL |= USBHS_CTRL_UIMOD;

    /* Clear detach bit to re-attach the device */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH;
}
