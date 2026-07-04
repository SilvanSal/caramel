#include <stdint.h>

/* Base address for USBHS (Instance ID 34) */
#define USBHS_BASE          0x400B8000UL

/* Register offsets from USBHS_BASE */
#define USBHS_DEVCTRL_OFS   0x0000

/* Direct MMIO accessor */
#define USBHS_REG(offset)   (*(volatile uint32_t*)(USBHS_BASE + (offset)))

/* Convenience macro for DEVCTRL */
#define USBHS_DEVCTRL       USBHS_REG(USBHS_DEVCTRL_OFS)

/* Bit-field mask for DETACH */
#define USBHS_DEVCTRL_DETACH    (1u << 8)

void mcu_task(void)
{
    /* 1. Detach: set DETACH bit to disconnect from USB bus */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    /* 2. Wait for bus discharge (simple delay loop) */
    volatile uint32_t delay = 10000;
    while (delay--) {
        /* empty */
    }

    /* 3. Reattach: clear DETACH bit to re-enable device controller */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH;
}
