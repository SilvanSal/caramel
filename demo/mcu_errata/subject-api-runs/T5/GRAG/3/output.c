#include <stdint.h>

/* Base address for USBHS (Instance ID 34) */
#define USBHS_BASE              0x400B8000UL

/* Register offsets from USBHS_BASE */
#define USBHS_DEVCTRL_OFS       0x0000

/* Direct MMIO accessor */
#define USBHS_REG(offset)       (*(volatile uint32_t*)(USBHS_BASE + (offset)))

/* Convenience macro */
#define USBHS_DEVCTRL           USBHS_REG(USBHS_DEVCTRL_OFS)

/* Device control register bit-field masks */
#define USBHS_DEVCTRL_DETACH_Pos    8
#define USBHS_DEVCTRL_DETACH_Msk    (1u << USBHS_DEVCTRL_DETACH_Pos)

/* Simple busy-wait delay */
static void mcu_delay_loops(volatile uint32_t loops)
{
    while (loops) {
        --loops;
    }
}

void mcu_task(void)
{
    /* 1. Detach from USB bus: set DETACH bit */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH_Msk;

    /* Wait for bus discharge (approximately tens of microseconds) */
    mcu_delay_loops(10000U);

    /* 2. Reattach to USB bus: clear DETACH bit */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH_Msk;
}
