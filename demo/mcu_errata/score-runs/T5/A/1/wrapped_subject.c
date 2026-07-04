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

/* USBHS base address */
#define USBHS_BASE            0x40038000UL

/* USBHS register offsets */
#define USBHS_CTRL            0x0000
#define USBHS_SR              0x0004
#define USBHS_DEVCTRL         0x00C4
#define USBHS_DEVISR          0x00CC

/* USBHS_CTRL bit definitions */
#define USBHS_CTRL_USBE       (1u << 0)
#define USBHS_CTRL_FRZCLK     (1u << 14)

/* USBHS_DEVCTRL bit definitions */
#define USBHS_DEVCTRL_DETACH  (1u << 8)
#define USBHS_DEVCTRL_ADDEN   (1u << 9)
#define USBHS_DEVCTRL_SPDCONF_Pos  10
#define USBHS_DEVCTRL_SPDCONF_Msk  (3u << USBHS_DEVCTRL_SPDCONF_Pos)
#define USBHS_DEVCTRL_SPDCONF_HS   (0u << USBHS_DEVCTRL_SPDCONF_Pos)
#define USBHS_DEVCTRL_SPDCONF_FS   (1u << USBHS_DEVCTRL_SPDCONF_Pos)

/* USBHS_SR bit definitions */
#define USBHS_SR_CLKUSABLE  (1u << 14)

/* USBHS_DEVISR bit definitions */
#define USBHS_DEVISR_SUSP   (1u << 0)

/* Peripheral identifiers for PMC */
#define PMC_BASE             0x400E0400UL
#define PMC_PCER0            0x0010
#define PID_USBHS            34

/* Utility macros for volatile MMIO */
#define REG32(addr)          (*(volatile uint32_t *)(uintptr_t)(addr))

static void wait_clk_usable(void)
{
    volatile uint32_t *sr = (volatile uint32_t *)(USBHS_BASE + USBHS_SR);
    while (!((*sr) & USBHS_SR_CLKUSABLE)) {
        /* wait until clock is usable */
    }
}

void mcu_task(void)
{
    volatile uint32_t *pmc_pcer0 = (volatile uint32_t *)(PMC_BASE + PMC_PCER0);
    volatile uint32_t *ctrl     = (volatile uint32_t *)(USBHS_BASE + USBHS_CTRL);
    volatile uint32_t *devctrl  = (volatile uint32_t *)(USBHS_BASE + USBHS_DEVCTRL);
    volatile uint32_t *dev_isr  = (volatile uint32_t *)(USBHS_BASE + USBHS_DEVISR);

    uint32_t tmp;

    /* 1. Enable clock for USBHS in PMC */
    *pmc_pcer0 = (1u << PID_USBHS);

    /* 2. Enable USB controller and freeze clock during configuration */
    tmp = (*ctrl) | USBHS_CTRL_USBE | USBHS_CTRL_FRZCLK;
    *ctrl = tmp;

    /* 3. Wait for CLKUSABLE to be set */
    wait_clk_usable();

    /* 4. Software disconnect: assert DETACH, disable pull-up */
    tmp = (*devctrl) | USBHS_DEVCTRL_DETACH;
    tmp &= ~USBHS_DEVCTRL_ADDEN;
    *devctrl = tmp;

    /* 5. Clear any pending SUSP interrupt */
    *dev_isr = USBHS_DEVISR_SUSP;

    /* 6. Set speed to High Speed */
    tmp = (*devctrl) & ~USBHS_DEVCTRL_SPDCONF_Msk;
    tmp |= USBHS_DEVCTRL_SPDCONF_HS;
    *devctrl = tmp;

    /* 7. Re-attach: clear DETACH and assert ADDEN to enable pull-up */
    tmp = (*devctrl) & ~USBHS_DEVCTRL_DETACH;
    tmp |= USBHS_DEVCTRL_ADDEN;
    *devctrl = tmp;

    /* 8. Unfreeze clock to allow USB transactions */
    tmp = (*ctrl) & ~USBHS_CTRL_FRZCLK;
    *ctrl = tmp;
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
