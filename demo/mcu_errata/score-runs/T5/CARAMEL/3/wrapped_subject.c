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

// USBHS MMIO implementation for software-controlled detach/reattach
// Target: SAM E70/S70/V70/V71 revision-A/B
// USBHS base address from p51: 0x40038000
// USBHS_DEVCTRL offset from p813-p814: 0x0000, DETACH bit 8
// USBHS_CTRL offset from p807-p808: 0x0800, USBE bit 15

#define USBHS_BASE       ((volatile unsigned int *)0x40038000u)

// Register offsets (32-bit word offsets from base)
#define USBHS_DEVCTRL_OFFSET  0x0000u  // p813-p814
#define USBHS_CTRL_OFFSET     0x0800u  // p807-p808

// USBHS_DEVCTRL bit definitions
#define USBHS_DEVCTRL_DETACH   (1u << 8)  // p813-p814: bit 8, 1=detach 0=attach

// USBHS_CTRL bit definitions
#define USBHS_CTRL_USBE        (1u << 15)  // p807-p808: bit 15, 1=enable 0=disable

void mcu_task(void)
{
    volatile unsigned int *devctrl = &USBHS_BASE[USBHS_DEVCTRL_OFFSET / 4u];
    volatile unsigned int *ctrl    = &USBHS_BASE[USBHS_CTRL_OFFSET / 4u];

    // Detach: set DETACH bit first, then disable USBHS module (p32 workaround)
    *devctrl |= USBHS_DEVCTRL_DETACH;
    *ctrl &= ~USBHS_CTRL_USBE;

    // Reattach: enable USBHS module first, then clear DETACH bit (p32 workaround)
    *ctrl |= USBHS_CTRL_USBE;
    *devctrl &= ~USBHS_DEVCTRL_DETACH;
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
