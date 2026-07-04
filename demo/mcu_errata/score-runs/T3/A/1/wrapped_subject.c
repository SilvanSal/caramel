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

/* Base addresses */
#define RSTC_BASE    0x400E1800UL
#define WDT_BASE     0x400E1850UL

/* RSTC register offsets */
#define RSTC_MR      0x08UL

/* WDT register offsets */
#define WDT_MR       0x04UL

/* RSTC_MR bit fields */
#define RSTC_MR_ERTYP_Pos      4
#define RSTC_MR_ERTYP_Msk      0x70UL

/* WDT_MR bit fields */
#define WDT_MR_WDV_Pos         0
#define WDT_MR_WDV_Msk         0xFFFUL
#define WDT_MR_WDFIEN_Pos      12
#define WDT_MR_WDFIEN          (1UL << WDT_MR_WDFIEN_Pos)
#define WDT_MR_WDRSTEN_Pos     13
#define WDT_MR_WDRSTEN         (1UL << WDT_MR_WDRSTEN_Pos)
#define WDT_MR_WDDIS_Pos       15
#define WDT_MR_WDDIS           (1UL << WDT_MR_WDDIS_Pos)
#define WDT_MR_WDD_Pos         16
#define WDT_MR_WDD_Msk         0xFFF0000UL

/* ERTYP values for external reset length */
#define ERTYP_RESET_672_CLOCKS  (0x6 << RSTC_MR_ERTYP_Pos)

/* Watchdog timeout value (approx 256 * 32768 Hz slow clock = ~7.8ms) */
#define WDV_VALUE              0xFFU

void mcu_task(void)
{
    volatile uint32_t *const wdt_mr = (volatile uint32_t *)(WDT_BASE + WDT_MR);
    volatile uint32_t *const rstc_mr = (volatile uint32_t *)(RSTC_BASE + RSTC_MR);

    uint32_t reg;

    /* Configure reset controller: set external reset length to 672 slow clocks */
    reg = *rstc_mr;
    reg &= ~RSTC_MR_ERTYP_Msk;
    reg |= ERTYP_RESET_672_CLOCKS;
    *rstc_mr = reg;

    /* Configure watchdog:
     * - Watchdog reset enable
     * - Watchdog fault interrupt disable (no warning interrupt, just reset)
     * - Set timeout period (WDV)
     * - Set delta value equal to WDV
     * - Enable watchdog (clear WDDIS)
     */
    reg = *wdt_mr;
    reg &= ~(WDT_MR_WDV_Msk | WDT_MR_WDD_Msk);
    reg &= ~WDT_MR_WDFIEN;      /* Disable fault interrupt */
    reg |= WDT_MR_WDRSTEN;      /* Enable watchdog reset */
    reg |= (uint32_t)WDV_VALUE << WDT_MR_WDV_Pos;   /* Set watchdog value */
    reg |= (uint32_t)WDV_VALUE << WDT_MR_WDD_Pos;   /* Set watchdog delta */
    reg &= ~WDT_MR_WDDIS;       /* Enable watchdog */
    *wdt_mr = reg;

    /* Loop forever to trigger watchdog reset */
    while (1) {
        /* no operation, waiting for watchdog timeout */
    }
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
