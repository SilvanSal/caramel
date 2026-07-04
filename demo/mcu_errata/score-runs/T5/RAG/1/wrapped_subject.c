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
