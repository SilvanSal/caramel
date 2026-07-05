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

/*
 * Assumptions, peripheral base, register offsets, and masks are derived from the
 * CARAMEL context claims. Page numbers cited per the context's source references.
 */

/* USBHS base address from product memory map (source: p51) */
#define USBHS_BASE 0x40038000u

/* Register offsets (source: p807-p808, p813-p814) */
#define USBHS_DEVCTRL_OFFSET 0x0000u
#define USBHS_CTRL_OFFSET    0x0800u

/* USBHS_CTRL bits (source: p807-p808) */
#define USBHS_CTRL_USBE    (1u << 15)
#define USBHS_CTRL_FRZCLK  (1u << 14)
#define USBHS_CTRL_UIMOD   (1u << 25)
#define USBHS_CTRL_UID     (1u << 24)

/* USBHS_DEVCTRL bits (source: p813-p814) */
#define USBHS_DEVCTRL_DETACH (1u << 8)

/* Helper macro for volatile 32-bit MMIO access */
#define MMIO32(addr) (*(volatile unsigned int *)(addr))

/*
 * Software-controlled disconnect and re-attach sequence for USBHS high-speed
 * device mode based on the workaround described on p32 (source: context).
 *   1. Detach: Set DETACH=1, then disable USBE=0
 *   2. Re-attach: Set USBE=1, then clear DETACH=0
 */
void mcu_task(void)
{
    volatile unsigned int * const devctrl = (volatile unsigned int *)(USBHS_BASE + USBHS_DEVCTRL_OFFSET);
    volatile unsigned int * const ctrl    = (volatile unsigned int *)(USBHS_BASE + USBHS_CTRL_OFFSET);

    /* ---- Detach sequence (p32 source) ---- */

    /* Physically detach the device by setting DETACH bit */
    *devctrl |= USBHS_DEVCTRL_DETACH;

    /* Disable the USBHS module by clearing USBE */
    *ctrl &= ~USBHS_CTRL_USBE;

    /* ---- Re-attach sequence (p32 source) ---- */

    /* Enable the USBHS module by setting USBE */
    *ctrl |= USBHS_CTRL_USBE;

    /* Reconnect the device by clearing DETACH bit */
    *devctrl &= ~USBHS_DEVCTRL_DETACH;

    /* Assumption: UIMOD remains in its reset state (device mode).
     * No changes to UIMOD/UID are made because the task requires
     * device mode, which is the default after power-on reset.
     */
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
