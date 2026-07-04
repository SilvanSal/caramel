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
#define PMC_BASE                0x400E0600UL
#define EEFC_BASE               0x400E0C00UL

/* PMC register offsets */
#define PMC_FSMR_OFFSET         0x0070UL
#define CKGR_MOR_OFFSET         0x0020UL
#define PMC_MCKR_OFFSET         0x0030UL
#define PMC_SR_OFFSET           0x0068UL

/* EEFC register offsets */
#define EEFC_FMR_OFFSET         0x0000UL

/* CKGR_MOR bit fields */
#define CKGR_MOR_WAITMODE       (1UL << 2)
#define CKGR_MOR_MOSCRCEN       (1UL << 3)

/* PMC_FSMR bit fields */
#define PMC_FSMR_LPM            (1UL << 20)
#define PMC_FSMR_FLPM_SHIFT     21
#define PMC_FSMR_FLPM_MASK      (3UL << PMC_FSMR_FLPM_SHIFT)
#define PMC_FSMR_FLPM_IDLE      (2UL << PMC_FSMR_FLPM_SHIFT)
#define PMC_FSMR_FFLPM          (1UL << 23)

/* PMC_MCKR bit fields */
#define PMC_MCKR_MDIV_SHIFT     8
#define PMC_MCKR_MDIV_MASK      (3UL << PMC_MCKR_MDIV_SHIFT)

/* PMC_SR bit fields */
#define PMC_SR_MCKRDY           (1UL << 3)

/* EEFC_FMR bit fields */
#define EEFC_FMR_FWS_SHIFT      8
#define EEFC_FMR_FWS_MASK       (0x0FUL << EEFC_FMR_FWS_SHIFT)

/* CMSIS-style core register access */
#define SCB_BASE                0xE000ED00UL
#define SCB_SCR_OFFSET          0x0010UL
#define SCB_SCR_SLEEPDEEP       (1UL << 2)

/* DSB/ISB/WFI assembly macros */
#define __DSB()  __asm__ volatile ("dsb 0xF" ::: "memory")
#define __ISB()  __asm__ volatile ("isb 0xF" ::: "memory")
#define __WFI()  __asm__ volatile ("wfi"      ::: "memory")

/* Helper macros */
#define REG32(base, offset)     (*(volatile uint32_t *)((base) + (offset)))

void mcu_task(void)
{
    volatile uint32_t * const pmc_fsmr  = (volatile uint32_t *)(PMC_BASE + PMC_FSMR_OFFSET);
    volatile uint32_t * const ckgr_mor  = (volatile uint32_t *)(PMC_BASE + CKGR_MOR_OFFSET);
    volatile uint32_t * const pmc_mckr  = (volatile uint32_t *)(PMC_BASE + PMC_MCKR_OFFSET);
    volatile uint32_t * const pmc_sr    = (volatile uint32_t *)(PMC_BASE + PMC_SR_OFFSET);
    volatile uint32_t * const eefc_fmr  = (volatile uint32_t *)(EEFC_BASE + EEFC_FMR_OFFSET);
    volatile uint32_t * const scb_scr   = (volatile uint32_t *)(SCB_BASE + SCB_SCR_OFFSET);

    uint32_t reg_val;

    /* 1. Configure Flash Low-Power Mode to Idle (FLPM = 2) to meet errata
     *    requirement for safe wake-up from Flash. Clear FFLPM so the mode
     *    is applied automatically in Wait mode. */
    reg_val  = *pmc_fsmr;
    reg_val &= ~(PMC_FSMR_FLPM_MASK | PMC_FSMR_FFLPM);
    reg_val |= PMC_FSMR_FLPM_IDLE;
    *pmc_fsmr = reg_val;

    /* 2. Set Flash Wait States to 0 (safe for MCK <= 20 MHz, max MCK with
     *    internal RC at 4/8/12 MHz). */
    reg_val  = *eefc_fmr;
    reg_val &= ~EEFC_FMR_FWS_MASK;
    *eefc_fmr = reg_val;

    /* 3. Set HCLK = MCK by clearing MDIV. */
    reg_val  = *pmc_mckr;
    reg_val &= ~PMC_MCKR_MDIV_MASK;
    *pmc_mckr = reg_val;

    /* 4. Set WAITMODE in CKGR_MOR to enter Wait mode on WFE/WFI. */
    reg_val  = *ckgr_mor;
    reg_val |= CKGR_MOR_WAITMODE;
    *ckgr_mor = reg_val;

    /* 5. Wait for MCKRDY to ensure clock is stable before entering Wait mode. */
    while (!(*pmc_sr & PMC_SR_MCKRDY)) {
        /* polling */
    }

    /* 6. Ensure main RC oscillator is selected as MAINCK (MOSCRCEN). This
     *    is typically the default but explicitly ensure. Wait mode procedure
     *    documentation requires it. */
    reg_val  = *ckgr_mor;
    reg_val |= CKGR_MOR_MOSCRCEN;
    *ckgr_mor = reg_val;

    /* Optional: wait for MOSCRCEN to be cleared as recommended to avoid
     * undesired instructions. */
    while (*ckgr_mor & CKGR_MOR_MOSCRCEN) {
        /* polling */
    }

    /* 7. Set LPM bit in PMC_FSMR so that WFE triggers Wait mode instead of Sleep.
     *    (SLEEPDEEP in SCR must be 0 for Sleep/Wait modes; WFI enters Sleep
     *    when LPM=0 but Wait when LPM=1 according to Table 7-2 and FSMR
     *    description). */
    reg_val  = *pmc_fsmr;
    reg_val |= PMC_FSMR_LPM;
    *pmc_fsmr = reg_val;

    /* 8. Ensure SLEEPDEEP = 0 (Sleep mode, not Deep Sleep). */
    reg_val  = *scb_scr;
    reg_val &= ~SCB_SCR_SLEEPDEEP;
    *scb_scr = reg_val;

    /* 9. Ensure all memory writes are visible before entering Wait mode. */
    __DSB();
    __ISB();

    /* 10. Enter Wait mode. WFE/WFI: WFI is simple; pending interrupt
     *     will wake the core if enabled. */
    __WFI();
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
