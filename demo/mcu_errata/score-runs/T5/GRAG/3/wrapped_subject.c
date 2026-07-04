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
#define USBHS_BASE              0x400B8000UL

/* Register offsets from USBHS_BASE */
#define USBHS_DEVCTRL_OFS       0x0000

/* Direct MMIO accessor */
#define USBHS_REG(offset)       (*(volatile uint32_t*)(USBHS_BASE + (offset)))

/* Convenience macro */
#define USBHS_DEVCTRL           USBHS_REG(USBHS_DEVCTRL_OFS)

/* Device control register bit-field masks */
#define USBHS_DEVCTRL_DETACH_Pos    8
#define USBHS_DEVCTRL_DETACH_Msk    (1u << USBHS_DEVCTRL_DETACH_Pos)

/* Simple busy-wait delay */
static void mcu_delay_loops(volatile uint32_t loops)
{
    while (loops) {
        --loops;
    }
}

void mcu_task(void)
{
    /* 1. Detach from USB bus: set DETACH bit */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH_Msk;

    /* Wait for bus discharge (approximately tens of microseconds) */
    mcu_delay_loops(10000U);

    /* 2. Reattach to USB bus: clear DETACH bit */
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
