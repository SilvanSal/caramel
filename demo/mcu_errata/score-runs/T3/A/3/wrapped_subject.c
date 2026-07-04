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
#define RSTC_BASE           (0x400E1800u)
#define WDT_BASE            (0x400E1850u)

/* Register offsets relative to base */
#define RSTC_MR_OFFSET      (0x08u)
#define WDT_MR_OFFSET       (0x04u)

/* Complete register addresses */
#define RSTC_MR             (*(volatile uint32_t*)(RSTC_BASE + RSTC_MR_OFFSET))
#define WDT_MR              (*(volatile uint32_t*)(WDT_BASE  + WDT_MR_OFFSET))

/* RSTC_MR bit fields */
#define RSTC_MR_ERSTL_Pos    8
#define RSTC_MR_ERSTL_Msk    (0xFu << RSTC_MR_ERSTL_Pos)
#define RSTC_MR_ERSTL(val)   ((val) << RSTC_MR_ERSTL_Pos)
#define RSTC_MR_URSTEN       (1u << 0)

/* WDT_MR bit fields */
#define WDT_MR_WDV_Pos       0
#define WDT_MR_WDV_Msk       (0xFFFu << WDT_MR_WDV_Pos)
#define WDT_MR_WDV(val)      ((val) << WDT_MR_WDV_Pos)

#define WDT_MR_WDD_Pos       16
#define WDT_MR_WDD_Msk       (0xFFFu << WDT_MR_WDD_Pos)
#define WDT_MR_WDD(val)      ((val) << WDT_MR_WDD_Pos)

#define WDT_MR_WDRSTEN       (1u << 13)
#define WDT_MR_WDFIEN        (1u << 12)

/* Watchdog timeout value (tolerated; short period for bring-up) */
#define WDT_TIMEOUT          (0xFFFu)  /* ~4095 * 1/32768 Hz ≈ 125 ms */

/* Password for WDT_MR write (WDT_MR bit 15..30 in WDT_MR) */
#define WDT_MR_WDKEY_Pos     15
#define WDT_MR_WDKEY_Msk     (0xFFu << WDT_MR_WDKEY_Pos)
#define WDT_MR_WDKEY(val)    ((val) << WDT_MR_WDKEY_Pos)
#define WDT_PASSWD           0xA5u

/* Helper */
static inline void wdt_write_mr(uint32_t val) {
    WDT_MR = val | WDT_MR_WDKEY(WDT_PASSWD);
}

void mcu_task(void) {
    /* --- Configure Reset Controller ---
     * Enable user reset and set external reset length to a valid value (2 cycles of slow RC).
     */
    RSTC_MR = RSTC_MR_URSTEN | RSTC_MR_ERSTL(0x02u);

    /* --- Configure Watchdog ---
     * - Watchdog reset enable (WDRSTEN)
     * - Disable fault interrupt, rely on reset (WDFIEN = 0)
     * - Use identical WDV and WDD for a single threshold timeout.
     */
    uint32_t wdt_mr_val = WDT_MR_WDV(WDT_TIMEOUT) | WDT_MR_WDD(WDT_TIMEOUT) | WDT_MR_WDRSTEN;
    wdt_write_mr(wdt_mr_val);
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
