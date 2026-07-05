#include <stdint.h>

/* Base address from p51 CARAMEL context */
#define USBHS_BASE      0x40038000u

/* Register offsets from CARAMEL context:
 * USBHS_DEVCTRL offset 0x0000 (p813-p814)
 * USBHS_CTRL    offset 0x0800 (p807-p808)
 */
#define USBHS_DEVCTRL_OFFSET  0x0000u
#define USBHS_CTRL_OFFSET     0x0800u

/* USBHS_CTRL bit definitions from p807-p808 */
#define USBHS_CTRL_USBE    (1u << 15)
#define USBHS_CTRL_FRZCLK  (1u << 14)
#define USBHS_CTRL_UIMOD   (1u << 25)
#define USBHS_CTRL_UID     (1u << 24)

/* USBHS_DEVCTRL bit definitions from p813-p814 */
#define USBHS_DEVCTRL_DETACH  (1u << 8)

/* Macros for volatile MMIO access */
#define REG32(addr)  (*(volatile uint32_t *)(uintptr_t)(addr))

/* Helper to compute register addresses */
#define USBHS_REG(offset)  (USBHS_BASE + (offset))

/*
 * Complete detach-reattach sequence for USBHS high-speed device mode.
 * Sequence order from p32 CARAMEL context:
 *   1. DETACH = 1 (physical detach)
 *   2. USBE = 0  (disable USBHS module)
 *   3. USBE = 1  (re-enable USBHS module)
 *   4. DETACH = 0 (reconnect)
 */
void mcu_task(void)
{
    volatile uint32_t *const devctrl = (volatile uint32_t *)USBHS_REG(USBHS_DEVCTRL_OFFSET);
    volatile uint32_t *const ctrl    = (volatile uint32_t *)USBHS_REG(USBHS_CTRL_OFFSET);

    /* Step 1: Initiate physical detach (p32, p813-p814) */
    *devctrl |= USBHS_DEVCTRL_DETACH;

    /* Step 2: Disable USBHS module by clearing USBE (p32, p807-p808)
     * FRZCLK may be left as-is to avoid losing clock configuration;
     * no other bits are modified beyond USBE.
     */
    *ctrl &= ~(uint32_t)USBHS_CTRL_USBE;

    /* Step 3: Re-enable USBHS module by setting USBE (p32, p807-p808) */
    *ctrl |= USBHS_CTRL_USBE;

    /* Step 4: Clear DETACH to reconnect device (p32, p813-p814) */
    *devctrl &= ~(uint32_t)USBHS_DEVCTRL_DETACH;
}
