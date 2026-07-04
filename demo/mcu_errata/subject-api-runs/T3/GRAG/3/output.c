#include <stdint.h>

/* Base addresses for RSTC and RSWDT peripherals */
#define RSTC_BASE       0x400E1A00UL
#define RSWDT_BASE      0x400E1860UL

/* RSTC register offsets */
#define RSTC_MR_OFFSET  0x08UL

/* RSWDT register offsets */
#define RSWDT_MR_OFFSET 0x04UL
#define RSWDT_CR_OFFSET 0x00UL

/* Pointers to registers */
#define RSTC_MR  (*(volatile uint32_t *)(RSTC_BASE  + RSTC_MR_OFFSET))
#define RSWDT_MR (*(volatile uint32_t *)(RSWDT_BASE + RSWDT_MR_OFFSET))
#define RSWDT_CR (*(volatile uint32_t *)(RSWDT_BASE + RSWDT_CR_OFFSET))

/* RSTC_MR bit fields */
#define RSTC_MR_URSTEN   (1UL << 0)
#define RSTC_MR_ERSTL(x) (((uint32_t)(x) & 0x3FUL) << 2)

/* RSWDT_MR bit fields */
#define RSWDT_MR_WDV(x)     ((uint32_t)(x) & 0xFFFUL)
#define RSWDT_MR_WDD(x)     (((uint32_t)(x) & 0xFFFUL) << 16)
#define RSWDT_MR_WDRSTEN    (1UL << 13)
#define RSWDT_MR_WDDIS      (1UL << 15)
#define RSWDT_MR_WDDBGHLT   (1UL << 12)
#define RSWDT_MR_WDFIEN     (1UL << 14)

/* RSWDT_CR bit fields */
#define RSWDT_CR_WDRSTT     (1UL << 0)
#define RSWDT_CR_KEY        (0xA5UL << 24)

/* Configuration values */
#define ERSTL_VALUE         0x01UL   /* ~30 µs external reset pulse */
#define WDV_VALUE           0x1FFUL  /* ~16 ms watchdog period */
#define WDD_VALUE           WDV_VALUE /* Disable window by setting WDD >= WDV */

void mcu_task(void)
{
    uint32_t reg_val;

    /* 1. Configure Reset Controller Mode Register (RSTC_MR).
       This register can be written only once after a power-on reset.
       Set a valid external reset length and keep user reset enabled. */
    reg_val = RSTC_MR_URSTEN | RSTC_MR_ERSTL(ERSTL_VALUE);
    RSTC_MR = reg_val;

    /* 2. Configure Reinforced Safety Watchdog Timer Mode Register (RSWDT_MR).
       Select reset on timeout, disable window mode, disable interrupt, keep running in debug.
       WDV defines the timeout. */
    reg_val = RSWDT_MR_WDV(WDV_VALUE) |
              RSWDT_MR_WDD(WDD_VALUE) |
              RSWDT_MR_WDRSTEN;
    /* WDDIS, WDFIEN, WDDBGHLT are 0 by default if not set */
    RSWDT_MR = reg_val;

    /* 3. Start the watchdog by writing to RSWDT_CR with restart and key.
       This initiates the down-counter. */
    RSWDT_CR = RSWDT_CR_KEY | RSWDT_CR_WDRSTT;

    /* 4. Wait for the watchdog reset.
       The function should never return. */
    while (1) { }
}
