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

/* Base addresses (typical for SAM E70/S70/V70/V71) */
#define RSTC_BASE     0x400E1A00UL
#define RSWDT_BASE    0x400E1860UL

/* RSTC registers */
#define RSTC_MR       (*(volatile uint32_t *)(RSTC_BASE + 0x08))

/* RSTC_MR bit fields */
#define RSTC_MR_URSTEN    (1UL << 0)
#define RSTC_MR_ERSTL(n)  (((uint32_t)(n) & 0x3FU) << 2)

/* RSWDT registers */
#define RSWDT_MR      (*(volatile uint32_t *)(RSWDT_BASE + 0x04))
#define RSWDT_CR      (*(volatile uint32_t *)(RSWDT_BASE + 0x00))

/* RSWDT_MR bit fields */
#define RSWDT_MR_WDV(n)     ((uint32_t)(n) & 0xFFFU)
#define RSWDT_MR_WDDIS      (1UL << 15)
#define RSWDT_MR_WDRSTEN    (1UL << 13)
#define RSWDT_MR_WDD(n)     (((uint32_t)(n) & 0xFFFU) << 16)

/* RSWDT_CR fields */
#define RSWDT_CR_WDRSTT     (1UL << 0)
#define RSWDT_CR_KEY        0xA5000000UL

void mcu_task(void)
{
    uint32_t wdv_val;
    uint32_t rstc_mr_val;
    uint32_t rswdt_mr_val;

    /* 1. Configure RSTC_MR (write-once after POR) */
    rstc_mr_val = RSTC_MR_URSTEN            /* keep NRST as input when not driven */
                | RSTC_MR_ERSTL(0x01U);    /* minimal valid external reset pulse (~30 us) */
    RSTC_MR = rstc_mr_val;

    /* 2. Build RSWDT_MR value with a short watchdog period */
    wdv_val = 0x1FFU;   /* ~16 ms timeout at 32.768 kHz slow clock */

    rswdt_mr_val = RSWDT_MR_WDV(wdv_val)          /* timeout value */
                 | RSWDT_MR_WDD(wdv_val)          /* window disabled (WDD >= WDV) */
                 | RSWDT_MR_WDRSTEN               /* enable system reset on underflow */
                 | 0U;                            /* WDDIS=0, WDFIEN=0, WDDBGHLT=0 */

    RSWDT_MR = rswdt_mr_val;

    /* 3. Start the watchdog (restart timer + unlock key) */
    RSWDT_CR = RSWDT_CR_WDRSTT | RSWDT_CR_KEY;

    /* System reset will occur after watchdog timeout. */
    while (1) {
        /* wait for watchdog reset */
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
