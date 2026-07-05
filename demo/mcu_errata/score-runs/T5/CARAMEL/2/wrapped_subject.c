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

/* Base address from memory map (p51) */
#define USBHS_BASE  0x40038000u

/* Register offsets */
#define USBHS_DEVCTRL_OFFSET  0x0000u  /* p813 */
#define USBHS_CTRL_OFFSET     0x0800u  /* p807 */

/* Register addresses */
#define USBHS_DEVCTRL  (*(volatile uint32_t *)(USBHS_BASE + USBHS_DEVCTRL_OFFSET))
#define USBHS_CTRL     (*(volatile uint32_t *)(USBHS_BASE + USBHS_CTRL_OFFSET))

/* USBHS_CTRL bits (p807-p808) */
#define USBHS_CTRL_USBE    (1u << 15)
#define USBHS_CTRL_FRZCLK  (1u << 14)
#define USBHS_CTRL_UIMOD   (1u << 25)
#define USBHS_CTRL_UID     (1u << 24)

/* USBHS_DEVCTRL bits (p813-p814) */
#define USBHS_DEVCTRL_DETACH  (1u << 8)

void mcu_task(void)
{
    /*
     * Detach sequence (p32):
     * 1. Set DETACH to 1 (physical detach)
     * 2. Clear USBE to disable the USB module
     */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;   /* Physically detach device */
    USBHS_CTRL &= ~USBHS_CTRL_USBE;          /* Disable USB module */

    /*
     * Attach sequence (p32):
     * 1. Set USBE to enable the USB module
     * 2. Clear DETACH to reconnect
     */
    USBHS_CTRL |= USBHS_CTRL_USBE;           /* Enable USB module */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH;  /* Reconnect to bus */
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
