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

/* Base address for USBHS controller */
#define USBHS_BASE_ADDR         0x40038000u

/* USBHS Register offsets */
#define USBHS_CTRL_OFFSET       0x0000u
#define USBHS_SR_OFFSET         0x001Cu
#define USBHS_DEVCTRL_OFFSET    0x0060u
#define USBHS_DEVISR_OFFSET     0x006Cu

/* USBHS_CTRL register */
#define USBHS_CTRL_ADDEN_Pos    13u
#define USBHS_CTRL_ADDEN_Msk    (1u << USBHS_CTRL_ADDEN_Pos)

/* USBHS_DEVCTRL register */
#define USBHS_DEVCTRL_DETACH_Pos    18u
#define USBHS_DEVCTRL_DETACH_Msk    (1u << USBHS_DEVCTRL_DETACH_Pos)

/* USBHS_SR register */
#define USBHS_SR_CLKUSABLE_Pos  14u
#define USBHS_SR_CLKUSABLE_Msk  (1u << USBHS_SR_CLKUSABLE_Pos)

/* USBHS_DEVISR register */
#define USBHS_DEVISR_SUSP_Pos   3u
#define USBHS_DEVISR_SUSP_Msk   (1u << USBHS_DEVISR_SUSP_Pos)

/* Helper macro for volatile MMIO access */
#define MMIO_REG32(addr)        (*(volatile uint32_t*)(uintptr_t)(addr))

void mcu_task(void)
{
    volatile uint32_t *usbhs_ctrl    = (volatile uint32_t*)(USBHS_BASE_ADDR + USBHS_CTRL_OFFSET);
    volatile uint32_t *usbhs_sr      = (volatile uint32_t*)(USBHS_BASE_ADDR + USBHS_SR_OFFSET);
    volatile uint32_t *usbhs_devctrl = (volatile uint32_t*)(USBHS_BASE_ADDR + USBHS_DEVCTRL_OFFSET);
    volatile uint32_t *usbhs_devisr  = (volatile uint32_t*)(USBHS_BASE_ADDR + USBHS_DEVISR_OFFSET);

    uint32_t ctrl_val;
    uint32_t timeout;

    /* --- Detach from USB bus --- */
    /* Set DETACH bit in DEVCTRL to force disconnect */
    *usbhs_devctrl |= USBHS_DEVCTRL_DETACH_Msk;

    /* Clear ADDEN bit in CTRL to disable device attachment */
    ctrl_val = *usbhs_ctrl;
    ctrl_val &= ~USBHS_CTRL_ADDEN_Msk;
    *usbhs_ctrl = ctrl_val;

    /* Wait for clocks to become usable (indicates PHY settled) */
    timeout = 1000000u;
    while (timeout > 0u) {
        if ((*usbhs_sr & USBHS_SR_CLKUSABLE_Msk) != 0u) {
            break;
        }
        timeout--;
    }

    /* --- Clear any pending SUSPEND interrupt flag --- */
    *usbhs_devisr = USBHS_DEVISR_SUSP_Msk;

    /* --- Reattach to USB bus --- */
    /* Clear DETACH to reconnect pull-up on DP */
    *usbhs_devctrl &= ~USBHS_DEVCTRL_DETACH_Msk;

    /* Set ADDEN to attach the device to the bus */
    *usbhs_ctrl |= USBHS_CTRL_ADDEN_Msk;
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
