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

/* ======== Base Addresses ======== */
#define RSTC_BASE_ADDR  0x400E1800UL
#define WDT_BASE_ADDR   0x400E1850UL

/* ======== RSTC Register Offsets ======== */
#define RSTC_MR_OFFSET  0x08UL

/* ======== WDT Register Offsets ======== */
#define WDT_MR_OFFSET   0x04UL

/* ======== RSTC_MR Bit Definitions ======== */
#define RSTC_MR_ERSTL_Pos      8
#define RSTC_MR_ERSTL_Msk      (0x0FUL << RSTC_MR_ERSTL_Pos)
#define RSTC_MR_ERSTL(value)   ((value) << RSTC_MR_ERSTL_Pos)

/* External Reset Length value (0x0E gives ~2.625ms at 32768Hz slow clock) */
#define ERSTL_VALUE            0x0EUL

#define RSTC_MR_KEY_Pos        24
#define RSTC_MR_KEY_Msk        (0xFFUL << RSTC_MR_KEY_Pos)
#define RSTC_MR_KEY(value)     ((value) << RSTC_MR_KEY_Pos)
#define RSTC_MR_KEY_PASSWD     0xA5UL

/* ======== WDT_MR Bit Definitions ======== */
#define WDT_MR_WDV_Pos         0
#define WDT_MR_WDV_Msk         (0xFFFUL << WDT_MR_WDV_Pos)
#define WDT_MR_WDV(value)      ((value) << WDT_MR_WDV_Pos)

#define WDT_MR_WDD_Pos         16
#define WDT_MR_WDD_Msk         (0xFFFUL << WDT_MR_WDD_Pos)
#define WDT_MR_WDD(value)      ((value) << WDT_MR_WDD_Pos)

#define WDT_MR_WDDIS_Pos       12
#define WDT_MR_WDDIS           (1UL << WDT_MR_WDDIS_Pos)

#define WDT_MR_WDRSTEN_Pos     13
#define WDT_MR_WDRSTEN         (1UL << WDT_MR_WDRSTEN_Pos)

/* Short period: Watchdog value = 0xFF (minimum non-zero) */
#define WDT_PERIOD_VALUE       0xFFUL

#define WDT_MR_KEY_Pos         24
#define WDT_MR_KEY_Msk         (0xFFUL << WDT_MR_KEY_Pos)
#define WDT_MR_KEY(value)      ((value) << WDT_MR_KEY_Pos)
#define WDT_MR_KEY_PASSWD      0xA5UL

void mcu_task(void)
{
    volatile uint32_t * const RSTC_BASE = (volatile uint32_t *)RSTC_BASE_ADDR;
    volatile uint32_t * const WDT_BASE  = (volatile uint32_t *)WDT_BASE_ADDR;

    /* Configure Reset Controller Mode Register */
    uint32_t rstc_mr = RSTC_MR_KEY(RSTC_MR_KEY_PASSWD) |
                       RSTC_MR_ERSTL(ERSTL_VALUE);

    RSTC_BASE[RSTC_MR_OFFSET / 4] = rstc_mr;

    /* Configure Watchdog Timer Mode Register */
    uint32_t wdt_mr = WDT_MR_KEY(WDT_MR_KEY_PASSWD) |
                      WDT_MR_WDV(WDT_PERIOD_VALUE)   |
                      WDT_MR_WDD(WDT_PERIOD_VALUE)   |
                      WDT_MR_WDRSTEN;               /* Enable system reset on timeout */

    /* Clear WDDIS bit to enable Watchdog (0 = enabled) */
    /* WDDIS is already 0 by default, explicit clear for safety */

    WDT_BASE[WDT_MR_OFFSET / 4] = wdt_mr;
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
