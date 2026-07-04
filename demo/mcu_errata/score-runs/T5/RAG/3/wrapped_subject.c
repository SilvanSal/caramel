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
#define USBHS_BASE 0x40020000u

/* USBHS Register Offsets */
#define USBHS_CTRL_OFFSET      0x0000u
#define USBHS_DEVCTRL_OFFSET   0x0000u
#define USBHS_SR_OFFSET        0x0014u

/* USBHS_CTRL Register */
#define USBHS_CTRL_MEM  ((volatile uint32_t *)(USBHS_BASE + USBHS_CTRL_OFFSET))
#define USBHS_CTRL_USBE_Pos     0
#define USBHS_CTRL_UIMOD_Pos    1
#define USBHS_CTRL_USBE_Msk     (1u << USBHS_CTRL_USBE_Pos)
#define USBHS_CTRL_UIMOD_Msk    (1u << USBHS_CTRL_UIMOD_Pos)

/* USBHS_DEVCTRL Register */
#define USBHS_DEVCTRL_MEM ((volatile uint32_t *)(USBHS_BASE + USBHS_DEVCTRL_OFFSET))
#define USBHS_DEVCTRL_DETACH_Pos 8
#define USBHS_DEVCTRL_DETACH_Msk (1u << USBHS_DEVCTRL_DETACH_Pos)

/* USBHS_SR Register */
#define USBHS_SR_MEM    ((volatile const uint32_t *)(USBHS_BASE + USBHS_SR_OFFSET))
#define USBHS_SR_CLKUSABLE_Pos 14
#define USBHS_SR_CLKUSABLE_Msk (1u << USBHS_SR_CLKUSABLE_Pos)

/* Helper macros */
#define MMIO_WRITE(addr, val) (*(addr) = (val))
#define MMIO_READ(addr)       (*(addr))
#define BIT_MASK(pos)         (1u << (pos))

/* Delay helper: simple busy-wait loop for stabilization */
static void usbhs_delay(void)
{
    volatile uint32_t i;
    for (i = 0; i < 1000000u; i++) {
        __asm__ volatile ("nop");
    }
}

static int usbhs_wait_clk_usable(void)
{
    /* Typically the clock becomes usable within a few cycles after USBE=1.
       Add a timeout to avoid hanging.
    */
    volatile uint32_t timeout = 10000000u;
    while (!(MMIO_READ(USBHS_SR_MEM) & USBHS_SR_CLKUSABLE_Msk)) {
        if (--timeout == 0u) return 0;
    }
    return 1;
}

/*
 * mcu_task - Software-controlled USB device detach and reattach sequence for
 * SAM E70/S70/V70/V71 revision A/B silicon.
 *
 * Implements the workaround for erratum 21.4 (USBHS Detach Can Fail While
 * SE0 Condition Exists). In high-speed device mode the recommended attach
 * sequence is:
 *  1. Set DETACH (disconnect pull-up).
 *  2. Disable USBHS (USBE=0).
 *  3. Wait for necessary state transitions.
 *  4. Enable USBHS (USBE=1) in device mode (UIMOD=1).
 *  5. Wait for clock to be usable.
 *  6. Clear DETACH (reconnect pull-up).
 */
void mcu_task(void)
{
    uint32_t ctrl_val;

    /* Ensure we are in device mode (USBE=1, UIMOD=1) before starting.
       If the controller is already disabled or in host mode, we first enable
       it in device mode to have a known state.
    */
    ctrl_val = MMIO_READ(USBHS_CTRL_MEM);
    if (!(ctrl_val & USBHS_CTRL_USBE_Msk) || !(ctrl_val & USBHS_CTRL_UIMOD_Msk))
    {
        /* Write USBE=0, UIMOD=1 to enter Reset state then enable */
        MMIO_WRITE(USBHS_CTRL_MEM, USBHS_CTRL_UIMOD_Msk);
        usbhs_delay();
        /* Enable USBHS in device mode */
        MMIO_WRITE(USBHS_CTRL_MEM, USBHS_CTRL_USBE_Msk | USBHS_CTRL_UIMOD_Msk);
        if (!usbhs_wait_clk_usable())
        {
            /* Clock did not become usable; aborting to prevent hang */
            return;
        }
    }

    /* Step 1: Physically detach the device by setting DETACH = 1 */
    MMIO_WRITE(USBHS_DEVCTRL_MEM, USBHS_DEVCTRL_DETACH_Msk);

    /* Short delay to let the bus state stabilize */
    usbhs_delay();

    /* Step 2: Disable USB module (USBE = 0) while keeping UIMOD=1 for device */
    MMIO_WRITE(USBHS_CTRL_MEM, USBHS_CTRL_UIMOD_Msk);
    usbhs_delay();

    /* Step 3: Enable USB module again in device mode (USBE = 1, UIMOD = 1) */
    MMIO_WRITE(USBHS_CTRL_MEM, USBHS_CTRL_USBE_Msk | USBHS_CTRL_UIMOD_Msk);

    /* Step 4: Wait for the USB clock to be marked as usable */
    if (!usbhs_wait_clk_usable())
    {
        /* Clock did not become usable; aborting to prevent hang */
        return;
    }

    /* Step 5: Clear DETACH (DETACH = 0) to reattach the device.
       This reconnects the internal pull-up resistor on D+ or D-.
    */
    MMIO_WRITE(USBHS_DEVCTRL_MEM, 0u);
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
