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

/* Base address for USBHS (Instance ID 34) */
#define USBHS_BASE          0x400B8000UL

/* Register offsets from USBHS_BASE */
#define USBHS_DEVCTRL_OFS   0x0000

/* Direct MMIO accessor */
#define USBHS_REG(offset)   (*(volatile uint32_t*)(USBHS_BASE + (offset)))

/* Convenience macro for DEVCTRL */
#define USBHS_DEVCTRL       USBHS_REG(USBHS_DEVCTRL_OFS)

/* Bit-field mask for DETACH */
#define USBHS_DEVCTRL_DETACH    (1u << 8)

void mcu_task(void)
{
    /* 1. Detach: set DETACH bit to disconnect from USB bus */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    /* 2. Wait for bus discharge (simple delay loop) */
    volatile uint32_t delay = 10000;
    while (delay--) {
        /* empty */
    }

    /* 3. Reattach: clear DETACH bit to re-enable device controller */
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH;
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
