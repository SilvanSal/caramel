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
