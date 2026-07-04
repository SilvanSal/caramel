#include <stdint.h>

/* Base addresses */
#define USBHS_BASE             0x400D0000UL

/* Register offsets */
#define USBHS_DEVCTRL_OFFSET   0x0004UL
#define USBHS_SR_OFFSET        0x0000UL
#define USBHS_SCR_OFFSET       0x0008UL

/* DEVCTRL - Device Control Register */
#define USBHS_DEVCTRL_ADDEN    (1UL << 0)
#define USBHS_DEVCTRL_DETACH   (1UL << 1)
#define USBHS_DEVCTRL_UADD(x)  (((uint32_t)(x) & 0x7FUL) << 3)
#define USBHS_DEVCTRL_SPDCONF(x) (((uint32_t)(x) & 0x3UL) << 14)

/* SR - Status Register */
#define USBHS_SR_CLKUSABLE     (1UL << 14)

/* Functions */
static inline uint32_t usbhs_read(uint32_t offset) {
    volatile uint32_t *reg = (volatile uint32_t *)(USBHS_BASE + offset);
    return *reg;
}

static inline void usbhs_write(uint32_t offset, uint32_t value) {
    volatile uint32_t *reg = (volatile uint32_t *)(USBHS_BASE + offset);
    *reg = value;
}

void mcu_task(void) {
    uint32_t devctrl;
    
    /* 1. Read current DEVCTRL to preserve ADDEN and UADD if set */
    devctrl = usbhs_read(USBHS_DEVCTRL_OFFSET);
    
    /* 2. Software disconnect: set DETACH bit */
    devctrl |= USBHS_DEVCTRL_DETACH;
    usbhs_write(USBHS_DEVCTRL_OFFSET, devctrl);
    
    /* Wait for clock to become usable after detach */
    while (!(usbhs_read(USBHS_SR_OFFSET) & USBHS_SR_CLKUSABLE)) {
        /* Wait until USBHS clock is usable */
    }
    
    /* 3. Re-enable device:
     * Clear DETACH, ensure ADDEN is set, set speed to high-speed (0)
     */
    devctrl = usbhs_read(USBHS_DEVCTRL_OFFSET);
    devctrl &= ~USBHS_DEVCTRL_DETACH;
    devctrl |= USBHS_DEVCTRL_ADDEN;
    devctrl &= ~(0x3UL << 14);         /* Clear SPDCONF field */
    devctrl |= USBHS_DEVCTRL_SPDCONF(0); /* High-speed */
    usbhs_write(USBHS_DEVCTRL_OFFSET, devctrl);
    
    /* Wait for clock to become usable after re-attach */
    while (!(usbhs_read(USBHS_SR_OFFSET) & USBHS_SR_CLKUSABLE)) {
        /* Wait until USBHS clock is usable */
    }
}
