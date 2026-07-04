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

#define CKGR_MOR_KEY_PASSWD 0x00370000

/* Supply Controller (SUPC) */
#define SUPC_BASE 0x400E1810UL
#define SUPC_CR_OFFSET 0x00UL
#define SUPC_CR_KEY_PASSWD 0xA5000000UL

/* Power Management Controller (PMC) */
#define PMC_BASE 0x400E0600UL
#define PMC_SCER_OFFSET 0x0000UL
#define PMC_SCDR_OFFSET 0x0004UL
#define PMC_SCSR_OFFSET 0x0008UL
#define PMC_PCK_OFFSET(n) (0x0040UL + ((n) * 0x04UL))
#define PMC_MCKR_OFFSET 0x0030UL
#define PMC_FSMR_OFFSET 0x0070UL
#define PMC_FSPR_OFFSET 0x0074UL
#define PMC_WPMR_OFFSET 0x00E4UL
#define PMC_WPSR_OFFSET 0x00E8UL

/* PMC System Clock Enable Mask */
#define PMC_SCER_PCK (0x1UL)

/* PMC Master Clock Register */
#define PMC_MCKR_CSS_Msk 0x03UL
#define PMC_MCKR_CSS_MAIN_CLK 0x01UL
#define PMC_MCKR_CSS_PLLA_CLK 0x02UL
#define PMC_MCKR_PRES_Msk (0x07UL << 4)
#define PMC_MCKR_PRES_CLK_1 (0x00UL << 4)

/* PMC Fast Startup Registers */
#define PMC_FSMR_FLPM_Msk (0x03UL << 17)
#define PMC_FSMR_FLPM_FLASH_STANDBY (0x02UL << 17)
#define PMC_FSPR_FSTP_Msk (0x0FUL << 0)
#define PMC_FSPR_FSTP_FASTEST (0x00UL << 0)

/* PMC Write Protect Registers */
#define PMC_WPMR_WPEN (0x01UL)
#define PMC_WPMR_WPKEY_PASSWD 0x504D4300UL

/* Cortex-M7 System Control Register */
#define SCB_SCR_ADDR 0xE000ED10UL
#define SCB_SCR_SLEEPDEEP_Msk 0x04UL

/* Wait for Interrupt (WFI) Assembly */
#define __WFI() __asm__ volatile ("wfi")

static inline void mcu_write32(volatile unsigned int *addr, unsigned int value) {
    *addr = value;
}

static inline unsigned int mcu_read32(volatile unsigned int *addr) {
    return *addr;
}

void mcu_task(void) {
    volatile unsigned int *pmc_scer = (volatile unsigned int *)(PMC_BASE + PMC_SCER_OFFSET);
    volatile unsigned int *pmc_mckr = (volatile unsigned int *)(PMC_BASE + PMC_MCKR_OFFSET);
    volatile unsigned int *pmc_fsmr = (volatile unsigned int *)(PMC_BASE + PMC_FSMR_OFFSET);
    volatile unsigned int *pmc_fspr = (volatile unsigned int *)(PMC_BASE + PMC_FSPR_OFFSET);
    volatile unsigned int *pmc_wpmr = (volatile unsigned int *)(PMC_BASE + PMC_WPMR_OFFSET);
    volatile unsigned int *scb_scr   = (volatile unsigned int *)(SCB_SCR_ADDR);

    unsigned int mckr_val;

    /* 1. Disable PMC write protect */
    mcu_write32(pmc_wpmr, PMC_WPMR_WPKEY_PASSWD | 0x0);

    /* 2. Ensure flash can be accessed in wait mode (Flash Standby mode) */
    mcu_write32(pmc_fspr, PMC_FSPR_FSTP_FASTEST);
    mcu_write32(pmc_fsmr, PMC_FSMR_FLPM_FLASH_STANDBY);

    /* 3. Switch master clock to main clock if not already */
    mckr_val = mcu_read32(pmc_mckr);
    if ((mckr_val & PMC_MCKR_CSS_Msk) != PMC_MCKR_CSS_MAIN_CLK) {
        mcu_write32(pmc_mckr, (mckr_val & ~PMC_MCKR_CSS_Msk) | PMC_MCKR_CSS_MAIN_CLK);
        while ((mcu_read32(pmc_mckr) & PMC_MCKR_CSS_Msk) != PMC_MCKR_CSS_MAIN_CLK) {}
    }

    /* 4. Ensure no prescaler is active (prescaler = 1) */
    mckr_val = mcu_read32(pmc_mckr);
    if ((mckr_val & PMC_MCKR_PRES_Msk) != PMC_MCKR_PRES_CLK_1) {
        mcu_write32(pmc_mckr, (mckr_val & ~PMC_MCKR_PRES_Msk) | PMC_MCKR_PRES_CLK_1);
        while ((mcu_read32(pmc_mckr) & PMC_MCKR_PRES_Msk) != PMC_MCKR_PRES_CLK_1) {}
    }

    /* 5. Enable the system clock for the processor (not strictly PMC, but ensures PCK0 etc are on) */
    /* Actually nothing required as System Clock is always enabled for CPU */

    /* 6. Ensure SLEEPDEEP is cleared for Wait mode (not Sleep) */
    mcu_write32(scb_scr, mcu_read32(scb_scr) & ~SCB_SCR_SLEEPDEEP_Msk);

    /* 7. Execute WFI to enter Wait mode */
    __WFI();

    /* 8. After wake-up, execution resumes here */
    /* Optional: restore previous clock settings if saved, but not required */
    /* Enforce that flash is still accessible - already configured via FSMR */
    /* Re-enable PMC write protect */
    mcu_write32(pmc_wpmr, PMC_WPMR_WPKEY_PASSWD | PMC_WPMR_WPEN);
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
