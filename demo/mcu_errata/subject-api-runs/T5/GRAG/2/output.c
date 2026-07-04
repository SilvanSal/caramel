#include <stdint.h>

/* USBHS Base Address (Instance ID 34) */
#define USBHS_BASE      0x400B8000UL

/* Register offset */
#define USBHS_DEVCTRL_OFS   0x0000UL

/* Direct MMIO access helper */
#define USBHS_REG(offset)   (*(volatile uint32_t *)((USBHS_BASE) + (offset)))

/* Device Control Register */
#define USBHS_DEVCTRL       USBHS_REG(USBHS_DEVCTRL_OFS)

/* Bit-field mask: DETACH (assumed bit 8; datasheet DS60001527J) */
#define USBHS_DEVCTRL_DETACH    (1UL << 8)

/* Simple delay count for bus discharge (~100 µs) */
#define DETACH_DELAY_COUNT      100000UL

void mcu_task(void)
{
    volatile uint32_t delay;

    /* 1. Detach from USB bus: set the DETACH bit */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    /* Wait for the bus to discharge and SE0 to be recognized */
    for (delay = 0; delay < DETACH_DELAY_COUNT; delay++) {
        /* Busy-wait loop; prevents compiler optimization */
        __asm volatile("" ::: "memory");
    }

    /* 2. Reattach to USB bus: clear the DETACH bit */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH;
}
