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
