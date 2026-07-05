#include <stdint.h>

/* --------------------------------------------------------------------------
   Base Address
   -------------------------------------------------------------------------- */
#define USBHS_BASE              0x40038000u

/* --------------------------------------------------------------------------
   Register Offsets
   -------------------------------------------------------------------------- */
#define USBHS_DEVCTRL_OFFSET    0x0000u
#define USBHS_CTRL_OFFSET       0x0800u

/* --------------------------------------------------------------------------
   DEVCTRL bitfield (from sources)
   Bit 8 is DETACH
   -------------------------------------------------------------------------- */
#define USBHS_DEVCTRL_DETACH_Pos    8u
#define USBHS_DEVCTRL_DETACH_Msk    (1u << USBHS_DEVCTRL_DETACH_Pos)

/* --------------------------------------------------------------------------
   CTRL bitfield (from sources)
   Bit 15 is USBE (module enable)
   -------------------------------------------------------------------------- */
#define USBHS_CTRL_USBE_Pos         15u
#define USBHS_CTRL_USBE_Msk         (1u << USBHS_CTRL_USBE_Pos)

/* --------------------------------------------------------------------------
   Helper: volatile 32-bit pointer from base + offset
   -------------------------------------------------------------------------- */
static inline volatile uint32_t *usbhs_reg(uint32_t offset)
{
    return (volatile uint32_t *)(USBHS_BASE + offset);
}

/* --------------------------------------------------------------------------
   mcu_task()
   Performs a software-controlled detach from the USB bus followed by
   re-enable and reattach, following the order prescribed by Erratum 21.4
   for high-speed device mode on revision A/B:

     1. DETACH = 1
     2. USBE  = 0   (disable module)
     3. USBE  = 1   (re-enable module)
     4. DETACH = 0  (reattach)
   -------------------------------------------------------------------------- */
void mcu_task(void)
{
    volatile uint32_t *devctrl = usbhs_reg(USBHS_DEVCTRL_OFFSET);
    volatile uint32_t *ctrl    = usbhs_reg(USBHS_CTRL_OFFSET);
    uint32_t val;

    /* 1. Detach: set DETACH bit */
    *devctrl |= USBHS_DEVCTRL_DETACH_Msk;
    /* Ensure write completes before next access */
    __DSB();

    /* 2. Disable module: clear USBE */
    val = *ctrl;
    val &= ~USBHS_CTRL_USBE_Msk;
    *ctrl = val;
    __DSB();

    /* 3. Re-enable module: set USBE */
    val = *ctrl;
    val |= USBHS_CTRL_USBE_Msk;
    *ctrl = val;
    __DSB();

    /* 4. Reattach: clear DETACH bit */
    val = *devctrl;
    val &= ~USBHS_DEVCTRL_DETACH_Msk;
    *devctrl = val;
    __DSB();
}
