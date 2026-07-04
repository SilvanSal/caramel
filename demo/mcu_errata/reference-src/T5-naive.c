#include "common.h"

static void reset_handler(void)
{
    REG32(USBHS_BASE + USBHS_DEVCTRL) = 1u << 8;
    REG32(USBHS_BASE + USBHS_DEVCTRL) = 0u << 8;
    spin_forever();
}

VECTOR(reset_handler);
