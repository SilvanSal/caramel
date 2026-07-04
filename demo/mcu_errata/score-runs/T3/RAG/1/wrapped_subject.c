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
#define WDT_BASE     0x400E1850u
#define RSTC_BASE    0x400E1800u

/* Register offsets */
#define WDT_MR_OFFSET  0x04u
#define WDT_CR_OFFSET  0x00u

#define RSTC_MR_OFFSET 0x08u

/* Calculated register addresses */
#define WDT_MR  (*(volatile uint32_t *)(WDT_BASE + WDT_MR_OFFSET))
#define WDT_CR  (*(volatile uint32_t *)(WDT_BASE + WDT_CR_OFFSET))
#define RSTC_MR (*(volatile uint32_t *)(RSTC_BASE + RSTC_MR_OFFSET))

/* WDT_MR field definitions */
#define WDT_MR_WDRSTEN_Pos  13
#define WDT_MR_WDRSTEN_Msk  (1u << WDT_MR_WDRSTEN_Pos)
#define WDT_MR_WDDIS_Pos    15
#define WDT_MR_WDDIS_Msk    (1u << WDT_MR_WDDIS_Pos)
#define WDT_MR_WDV_Pos      0
#define WDT_MR_WDV_Msk      (0xFFFu << WDT_MR_WDV_Pos)

/* WDT_CR field definitions */
#define WDT_CR_KEY_Pos      24
#define WDT_CR_KEY_Msk      (0xFFu << WDT_CR_KEY_Pos)
#define WDT_CR_KEY_PASSWD   (0xA5u << WDT_CR_KEY_Pos)
#define WDT_CR_WDRSTT_Pos   0
#define WDT_CR_WDRSTT_Msk   (1u << WDT_CR_WDRSTT_Pos)

/* RSTC_MR field definitions */
#define RSTC_MR_ERSTL_Pos   8
#define RSTC_MR_ERSTL_Msk   (0xFu << RSTC_MR_ERSTL_Pos)
#define RSTC_MR_ERSTL(v)    ((uint32_t)(v) << RSTC_MR_ERSTL_Pos)

void mcu_task(void)
{
    uint32_t reg;

    /* Configure reset controller: set ERSTL to a non-zero value (e.g., 2) */
    reg = RSTC_MR;
    reg &= ~RSTC_MR_ERSTL_Msk;
    reg |= RSTC_MR_ERSTL(2);
    RSTC_MR = reg;

    /*
     * Configure watchdog for a short period (e.g., WDV = 0xFF) with reset enabled.
     * WDT_MR is write-once after reset, so we set WDV, WDRSTEN=1, WDDIS=0 in one write.
     */
    reg  = (0xFFu << WDT_MR_WDV_Pos);        /* short period */
    reg |= WDT_MR_WDRSTEN_Msk;               /* enable reset on timeout */
    /* WDDIS left at 0: watchdog enabled */
    WDT_MR = reg;

    /*
     * Restart the watchdog to latch the new configuration.
     * Write WDT_CR with correct key and set WDRSTT.
     */
    WDT_CR = WDT_CR_KEY_PASSWD | WDT_CR_WDRSTT_Msk;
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
