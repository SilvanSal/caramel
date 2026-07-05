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

/* Base address for USBHS peripheral (p51: 0x40038000) */
#define USBHS_BASE           0x40038000u

/* Register offsets (p807-p808, p813-p814) */
/* USBHS_DEVCTRL: 0x0000 offset, DETACH at bit 8 (p813-p814) */
#define USBHS_DEVCTRL_OFFSET 0x0000u
/* USBHS_CTRL: 0x0800 offset, USBE at bit 15, FRZCLK at bit 14 (p807-p808) */
#define USBHS_CTRL_OFFSET    0x0800u

/* Register addresses (volatile 32-bit MMIO) */
#define USBHS_DEVCTRL        (*(volatile uint32_t *)(USBHS_BASE + USBHS_DEVCTRL_OFFSET))
#define USBHS_CTRL           (*(volatile uint32_t *)(USBHS_BASE + USBHS_CTRL_OFFSET))

/* Bit definitions */
/* USBHS_CTRL bits (p807-p808) */
#define USBHS_CTRL_USBE      (1u << 15)  /* USB Enable */
#define USBHS_CTRL_FRZCLK    (1u << 14)  /* Freeze Clock */

/* USBHS_DEVCTRL bits (p813-p814) */
#define USBHS_DEVCTRL_DETACH  (1u << 8)   /* Detach control: 1 = physically detach, 0 = reconnect */

/* Known reset value for DEVCTRL is 0x00000100 (p813-p814). Bit 8 (DETACH) is 0 by default. */

void mcu_task(void)
{
    /* --- Software-controlled USB disconnect sequence (p32) --- */

    /* 1. Set USBHS_DEVCTRL.DETACH to 1 to physically detach the device (p813-p814) */
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    /* 2. Disable the USB module by clearing USBHS_CTRL.USBE (p807-p808).
     *    USBHS_CTRL.USBE = 0 disables USBHS; USBE value 1 enables USBHS.
     */
    USBHS_CTRL &= ~USBHS_CTRL_USBE;

    /* --- Re-enable and reattach the USBHS device (p32) --- */

    /* 3. Set USBHS_CTRL.USBE to 1 to enable USBHS again (p807-p808) */
    USBHS_CTRL |= USBHS_CTRL_USBE;

    /* 4. Clear USBHS_DEVCTRL.DETACH to 0 to physically reconnect (p813-p814).
     *    Assumption: no explicit delay required between setting USBE and clearing DETACH.
     */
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
