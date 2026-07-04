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

/* Reset Controller (RSTC) base address and registers */
#define RSTC_BASE           0x400E1A00UL
#define RSTC_MR_OFFSET      0x08UL
#define RSTC_MR             (*(volatile uint32_t *)(RSTC_BASE + RSTC_MR_OFFSET))

/* Reinforced Safety Watchdog Timer (RSWDT) base address and registers */
#define RSWDT_BASE          0x400E1860UL
#define RSWDT_MR_OFFSET     0x04UL
#define RSWDT_CR_OFFSET     0x00UL
#define RSWDT_MR            (*(volatile uint32_t *)(RSWDT_BASE + RSWDT_MR_OFFSET))
#define RSWDT_CR            (*(volatile uint32_t *)(RSWDT_BASE + RSWDT_CR_OFFSET))

/* RSTC_MR bit fields */
#define RSTC_MR_URSTEN      (1UL << 0)
#define RSTC_MR_ERSTL_Pos   2
#define RSTC_MR_ERSTL_Msk   0x3FUL
#define RSTC_MR_ERSTL(n)    (((uint32_t)(n) & RSTC_MR_ERSTL_Msk) << RSTC_MR_ERSTL_Pos)

/* RSWDT_MR bit fields */
#define RSWDT_MR_WDV_Pos    0
#define RSWDT_MR_WDV_Msk    0xFFFUL
#define RSWDT_MR_WDV(n)     (((uint32_t)(n) & RSWDT_MR_WDV_Msk) << RSWDT_MR_WDV_Pos)

#define RSWDT_MR_WDD_Pos    16
#define RSWDT_MR_WDD_Msk    0xFFFUL
#define RSWDT_MR_WDD(n)     (((uint32_t)(n) & RSWDT_MR_WDD_Msk) << RSWDT_MR_WDD_Pos)

#define RSWDT_MR_WDRSTEN    (1UL << 13)
#define RSWDT_MR_WDDIS      (1UL << 15)

/* RSWDT_CR bit fields */
#define RSWDT_CR_WDRSTT     (1UL << 0)
#define RSWDT_CR_KEY        0xA5000000UL

/* Watchdog period: WDV = 0x1FF (~16 ms at 32 kHz slow clock) */
#define WDT_PERIOD_VALUE    0x1FFUL
/* External reset length: minimum valid pulse (0x01 in ERSTL field) */
#define EXTERNAL_RST_LEN    0x01UL

void mcu_task(void)
{
    uint32_t reg_val;

    /* 1. Configure Reset Controller Mode Register */
    /* Enable user reset (keep default) and set external reset length */
    reg_val = RSTC_MR_URSTEN | RSTC_MR_ERSTL(EXTERNAL_RST_LEN);
    RSTC_MR = reg_val;

    /* 2. Configure RSWDT Mode Register */
    /* WDV and WDD set to same value to disable windowed mode */
    reg_val = RSWDT_MR_WDV(WDT_PERIOD_VALUE) |
              RSWDT_MR_WDD(WDT_PERIOD_VALUE) |
              RSWDT_MR_WDRSTEN;     /* Enable watchdog reset */
    /* WDDIS = 0, WDDBGHLT = 0, WDFIEN = 0 by default */
    RSWDT_MR = reg_val;

    /* 3. Start the watchdog with key and restart command */
    RSWDT_CR = (RSWDT_CR_KEY | RSWDT_CR_WDRSTT);

    /* Wait for watchdog timeout which will generate system reset */
    while (1)
    {
        /* Busy loop */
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
