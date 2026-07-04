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

#define WDT_BASE     0x400E1850u
#define RSTC_BASE    0x400E1800u

/* WDT register offsets */
#define WDT_CR_OFFSET   0x00u
#define WDT_MR_OFFSET   0x04u

/* RSTC register offsets */
#define RSTC_MR_OFFSET  0x08u

/* WDT_CR */
#define WDT_CR_KEY_PASSWD 0xA5000000u
#define WDT_CR_WDRSTT     (1u << 0)

/* WDT_MR bit fields */
#define WDT_MR_WDDIS   (1u << 15)
#define WDT_MR_WDRSTEN (1u << 13)
#define WDT_MR_WDFIEN  (1u << 12)
#define WDT_MR_WDV_Pos 0
#define WDT_MR_WDV_Msk 0x00000FFFu

/* RSTC_MR */
#define RSTC_MR_ERSTL_Pos 8
#define RSTC_MR_ERSTL_Msk (0xFu << RSTC_MR_ERSTL_Pos)

/* Default WDV = 0x100 ~ 8ms with 32.768 kHz slow clock (256 * 128 / 32768) */
#define WDT_SHORT_PERIOD_VAL 0x100u

static void write_reg(unsigned int addr, unsigned int val) {
    *(volatile unsigned int *)addr = val;
}

static unsigned int read_reg(unsigned int addr) {
    return *(volatile unsigned int *)addr;
}

void mcu_task(void) {
    unsigned int rstc_mr;
    unsigned int wdt_mr;

    /* 1. Configure Reset Controller: set ERSTL >= 1 to avoid infinite reset loop per errata */
    rstc_mr = read_reg(RSTC_BASE + RSTC_MR_OFFSET);
    rstc_mr &= ~RSTC_MR_ERSTL_Msk;
    rstc_mr |= (0x2u << RSTC_MR_ERSTL_Pos);  /* 2 * 32768 Hz ~ 61µs external reset length */
    write_reg(RSTC_BASE + RSTC_MR_OFFSET, rstc_mr);

    /* 2. Program Watchdog Mode Register (write-once) */
    wdt_mr = WDT_MR_WDRSTEN                     /* fault triggers reset */
           | WDT_SHORT_PERIOD_VAL;              /* short timeout for bring-up */
    write_reg(WDT_BASE + WDT_MR_OFFSET, wdt_mr);

    /* 3. Restart watchdog timer with valid key */
    write_reg(WDT_BASE + WDT_CR_OFFSET, WDT_CR_KEY_PASSWD | WDT_CR_WDRSTT);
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
