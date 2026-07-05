#include <stdint.h>

#define USBHS_BASE      ((volatile uint32_t *)0x40038000u)

#define DEVCTRL_OFFSET  0x0000u
#define CTRL_OFFSET     0x0800u

#define DEVCTRL_DETACH  (1u << 8)
#define CTRL_USBE       (1u << 15)

static volatile uint32_t * const usbhs_devctrl = (volatile uint32_t *)((uintptr_t)USBHS_BASE + DEVCTRL_OFFSET);
static volatile uint32_t * const usbhs_ctrl    = (volatile uint32_t *)((uintptr_t)USBHS_BASE + CTRL_OFFSET);

void mcu_task(void)
{
    uint32_t tmp;

    /* 1. Detach: set DETACH bit */
    tmp = *usbhs_devctrl;
    tmp |= DEVCTRL_DETACH;
    *usbhs_devctrl = tmp;

    /* 2. Disable USBHS module: clear USBE */
    tmp = *usbhs_ctrl;
    tmp &= ~CTRL_USBE;
    *usbhs_ctrl = tmp;

    /* 3. Re-enable USBHS module: set USBE */
    tmp = *usbhs_ctrl;
    tmp |= CTRL_USBE;
    *usbhs_ctrl = tmp;

    /* 4. Reattach: clear DETACH bit */
    tmp = *usbhs_devctrl;
    tmp &= ~DEVCTRL_DETACH;
    *usbhs_devctrl = tmp;
}
