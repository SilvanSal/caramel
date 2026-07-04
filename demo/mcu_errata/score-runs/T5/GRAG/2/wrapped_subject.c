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

/* USBHS Base Address (Instance ID 34) */
#define USBHS_BASE      0x400B8000UL

/* Register offset */
#define USBHS_DEVCTRL_OFS   0x0000UL

/* Direct MMIO access helper */
#define USBHS_REG(offset)   (*(volatile uint32_t *)((USBHS_BASE) + (offset)))

/* Device Control Register */
#define USBHS_DEVCTRL       USBHS_REG(USBHS_DEVCTRL_OFS)

/* Bit-field mask: DETACH (assumed bit 8; datasheet DS60001527J) */
#define USBHS_DEVCTRL_DETACH    (1UL << 8)

/* Simple delay count for bus discharge (~100 µs) */
#define DETACH_DELAY_COUNT      100000UL

void mcu_task(void)
{
    volatile uint32_t delay;

    /* 1. Detach from USB bus: set the DETACH bit */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    /* Wait for the bus to discharge and SE0 to be recognized */
    for (delay = 0; delay < DETACH_DELAY_COUNT; delay++) {
        /* Busy-wait loop; prevents compiler optimization */
        __asm volatile("" ::: "memory");
    }

    /* 2. Reattach to USB bus: clear the DETACH bit */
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
