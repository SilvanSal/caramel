#include <stdint.h>

/* Base addresses */
#define RSTC_BASE  0x400E1A00u
#define WDT_BASE   0x400E1850u

/* Register offsets */
#define RSTC_MR_OFFSET  0x08u
#define WDT_MR_OFFSET   0x04u

/* Register addresses */
#define RSTC_MR  (*(volatile uint32_t *)(RSTC_BASE + RSTC_MR_OFFSET))
#define WDT_MR   (*(volatile uint32_t *)(WDT_BASE + WDT_MR_OFFSET))

/* RSTC_MR bitfields */
#define RSTC_MR_ERSTL_Pos    8
#define RSTC_MR_ERSTL_Msk    0xFu
#define RSTC_MR_ERSTL(x)     ((uint32_t)(x) << RSTC_MR_ERSTL_Pos)
#define RSTC_MR_KEY_Pos      24
#define RSTC_MR_KEY_Msk      (0xFFu << RSTC_MR_KEY_Pos)
#define RSTC_MR_KEY_PASSWD   ((uint32_t)0xA5u << RSTC_MR_KEY_Pos)

/* WDT_MR bitfields */
#define WDT_MR_WDV_Pos       0
#define WDT_MR_WDV_Msk       0xFFFu
#define WDT_MR_WDV(x)        ((uint32_t)(x) & WDT_MR_WDV_Msk)
#define WDT_MR_WDFIEN        (0u << 12)   /* disable interrupt */
#define WDT_MR_WDRSTEN       (1u << 13)   /* enable reset on fault */
#define WDT_MR_WDDIS         (0u << 15)   /* enable watchdog */
#define WDT_MR_WDD_Pos       16
#define WDT_MR_WDD_Msk       (0xFFFu << WDT_MR_WDD_Pos)
#define WDT_MR_WDD(x)        ((uint32_t)((x) & 0xFFFu) << WDT_MR_WDD_Pos)
#define WDT_MR_WDDBGHLT      (1u << 28)   /* halt in debug */
#define WDT_MR_WDIDLEHLT     (1u << 29)   /* halt in idle */

void mcu_task(void)
{
    /* Configure Reset Controller: set ERSTL to non-zero (>=2 for valid pulse) */
    RSTC_MR = RSTC_MR_KEY_PASSWD | RSTC_MR_ERSTL(2);

    /* Configure Watchdog: 
     * - Enabled (WDDIS=0)
     * - Reset enabled (WDRSTEN=1)
     * - Interrupt disabled (WDFIEN=0)
     * - Delta value = max (allows reload at any counter value)
     * - Halt in debug/idle enabled
     * - Counter value: 0xFF >> 2 gives ~125ms period (approx 32kHz/128 clock)
     */
    WDT_MR = WDT_MR_WDV(0xFFu)        /* short timeout ~1 second */
           | WDT_MR_WDFIEN
           | WDT_MR_WDRSTEN
           | WDT_MR_WDDIS             /* enable WDT (0 = enabled) */
           | WDT_MR_WDD(0xFFFu)       /* max delta */
           | WDT_MR_WDDBGHLT
           | WDT_MR_WDIDLEHLT;
}
