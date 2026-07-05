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

// Base address for USBHS (from memory map p51)
#define USBHS_BASE  (0x40038000u)

// USBHS register offsets
#define USBHS_DEVCTRL_OFFSET  (0x0000u)  // p813-p814
#define USBHS_CTRL_OFFSET     (0x0800u)  // p807-p808

// USBHS_CTRL bit definitions (p807-p808)
#define USBHS_CTRL_USBE    (15u)  // USB Enable
#define USBHS_CTRL_FRZCLK  (14u)  // Freeze Clock
#define USBHS_CTRL_UIMOD   (25u)  // USB Interface Mode
#define USBHS_CTRL_UID     (24u)  // USB ID

// USBHS_DEVCTRL bit definitions (p813-p814)
#define USBHS_DEVCTRL_DETACH (8u)  // Detach control

// Macros for register access
#define USBHS_REG(offset)  (*(volatile uint32_t *)(USBHS_BASE + (offset)))

#define USBHS_DEVCTRL  USBHS_REG(USBHS_DEVCTRL_OFFSET)
#define USBHS_CTRL     USBHS_REG(USBHS_CTRL_OFFSET)

// Assumption: UIMOD (bit 25) is already configured to 1 (device mode) 
// and FRZCLK (bit 14) is cleared to 0 before calling this function.
// No additional clock or pin configuration is performed here.

// Per p32 workaround for high-speed device detach/attach:
// 1) Detach: set DETACH=1, then clear USBE
// 2) Attach: set USBE=1, then clear DETACH

void mcu_task(void)
{
    // --- Detach from USB bus ---
    // Set DETACH to 1 to physically detach the device (p814)
    USBHS_DEVCTRL |= (1u << USBHS_DEVCTRL_DETACH);

    // Disable the USBHS module by clearing USBE (p808)
    USBHS_CTRL &= ~(1u << USBHS_CTRL_USBE);

    // --- Re-enable and reattach ---
    // Enable the USBHS module by setting USBE (p808)
    USBHS_CTRL |= (1u << USBHS_CTRL_USBE);

    // Clear DETACH to 0 to reconnect the device (p814)
    USBHS_DEVCTRL &= ~(1u << USBHS_DEVCTRL_DETACH);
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
