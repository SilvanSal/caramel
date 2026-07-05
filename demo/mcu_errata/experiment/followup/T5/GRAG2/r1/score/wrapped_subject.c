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
#define USBHS_BASE_ADDR     ((volatile uint32_t *)0x40038000U)

/* Register offsets */
#define USBHS_DEVCTRL_OFFSET  0x0000U  /* Device Control Register */
#define USBHS_CTRL_OFFSET     0x0800U  /* General Control Register */

/* Register addresses calculated as pointers */
#define USBHS_DEVCTRL  ((volatile uint32_t *)((uintptr_t)USBHS_BASE_ADDR + USBHS_DEVCTRL_OFFSET))
#define USBHS_CTRL     ((volatile uint32_t *)((uintptr_t)USBHS_BASE_ADDR + USBHS_CTRL_OFFSET))

/* Bit masks */
#define USBHS_DEVCTRL_DETACH_MASK   (1UL << 8)   /* Detach bit, bit 8 */
#define USBHS_CTRL_USBE_MASK         (1UL << 15)  /* USB Enable bit, bit 15 */

void mcu_task(void)
{
    /* Step 1: Physically detach the device from the bus */
    *USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH_MASK;

    /* Step 2: Disable the USBHS module */
    *USBHS_CTRL &= ~USBHS_CTRL_USBE_MASK;

    /* Step 3: Re-enable the USBHS module */
    *USBHS_CTRL |= USBHS_CTRL_USBE_MASK;

    /* Step 4: Reattach the device to the bus by clearing the DETACH bit */
    *USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH_MASK;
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
