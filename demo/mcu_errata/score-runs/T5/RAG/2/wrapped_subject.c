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
