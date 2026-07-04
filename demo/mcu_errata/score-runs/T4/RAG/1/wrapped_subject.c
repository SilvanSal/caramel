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

/* --------------------------------------------------------------------------
 * Base addresses (SAM E70/S70/V70/V71)
 * -------------------------------------------------------------------------- */
#define PMC_BASE          ((volatile uint32_t *)0x400E0600U)
#define EEFC_BASE         ((volatile uint32_t *)0x400E0C00U)

/* --------------------------------------------------------------------------
 * PMC register offsets (relative to PMC_BASE)
 * -------------------------------------------------------------------------- */
#define PMC_FSMR          (0x70U / 4U)   /* Fast Startup Mode Register */
#define PMC_MCKR          (0x30U / 4U)   /* Master Clock Register */
#define CKGR_MOR          (0x20U / 4U)   /* Main Oscillator Register */
#define PMC_SR            (0x68U / 4U)   /* Status Register */

/* --------------------------------------------------------------------------
 * EEFC register offsets (relative to EEFC_BASE)
 * EEFC is bank 0 for embedded flash.
 * -------------------------------------------------------------------------- */
#define EEFC_FMR          (0x00U / 4U)   /* Flash Mode Register */

/* --------------------------------------------------------------------------
 * PMC_FSMR bit definitions
 * -------------------------------------------------------------------------- */
#define FSMR_FLPM_Pos     21U
#define FSMR_FLPM_Msk     (0x3U << FSMR_FLPM_Pos)
#define FSMR_FLPM_IDLE    (2U << FSMR_FLPM_Pos)  /* Flash Idle mode (safe) */

#define FSMR_LPM_Pos      20U
#define FSMR_LPM_Msk      (1U << FSMR_LPM_Pos)
#define FSMR_LPM_WAIT     (1U << FSMR_LPM_Pos)   /* WFE -> Wait mode */

/* --------------------------------------------------------------------------
 * CKGR_MOR bit definitions
 * -------------------------------------------------------------------------- */
#define CKGR_MOR_WAITMODE_Pos  2U
#define CKGR_MOR_WAITMODE_Msk  (1U << CKGR_MOR_WAITMODE_Pos)

/* --------------------------------------------------------------------------
 * PMC_MCKR bit definitions
 * -------------------------------------------------------------------------- */
#define MCKR_MDIV_Pos     8U
#define MCKR_MDIV_Msk     (0x3U << MCKR_MDIV_Pos)
#define MCKR_MDIV_EQ0     (0U << MCKR_MDIV_Pos)  /* HCLK = MCK */

#define MCKR_CSS_Pos      0U
#define MCKR_CSS_Msk      (0x3U << MCKR_CSS_Pos)
#define MCKR_CSS_MAIN_CLK (1U << MCKR_CSS_Pos)   /* Main RC oscillator */

/* --------------------------------------------------------------------------
 * PMC_SR bit definitions
 * -------------------------------------------------------------------------- */
#define PMC_SR_MCKRDY_Pos 3U
#define PMC_SR_MCKRDY_Msk (1U << PMC_SR_MCKRDY_Pos)

/* --------------------------------------------------------------------------
 * EEFC_FMR bit definitions
 * -------------------------------------------------------------------------- */
#define EEFC_FMR_FWS_Pos  8U
#define EEFC_FMR_FWS_Msk  (0xFU << EEFC_FMR_FWS_Pos)
#define EEFC_FMR_FWS_0    (0U << EEFC_FMR_FWS_Pos)  /* 0 wait states */

/* --------------------------------------------------------------------------
 * Cortex-M7 SCB SCR SLEEPDEEP bit address (core private block)
 * -------------------------------------------------------------------------- */
#define SCB_BASE          ((volatile uint32_t *)0xE000ED00U)
#define SCB_SCR_OFFSET    (0x10U / 4U)  /* System Control Register */
#define SCB_SCR_SLEEPDEEP 0x04U         /* SLEEPDEEP bit position (bit 2) */

/* --------------------------------------------------------------------------
 * Helper: spin while condition is false
 * -------------------------------------------------------------------------- */
static inline void pmc_wait_mckrdy(void)
{
    while ((PMC_BASE[PMC_SR] & PMC_SR_MCKRDY_Msk) == 0U) { }
}

/* --------------------------------------------------------------------------
 * mcu_task – Wait-mode entry safe for flash wake-up
 *
 * Errata 12.1: exiting wait mode from flash standby/deep-powerdown
 * may fail.  Workaround 1: use Flash Idle mode (FLPM = 2).
 *
 * The sequence follows §7.6.2:
 *  1. FLPM = 2 in PMC_FSMR.
 *  2. Flash wait states = 0 in EEFC_FMR.
 *  3. HCLK = MCK (MDIV = 0) in PMC_MCKR.
 *  4. WAITMODE = 1 in CKGR_MOR.
 *  5. Wait for MCKRDY.
 *  6. Set LPM = 1 in PMC_FSMR (so WFE enters Wait mode).
 *  7. Clear SLEEPDEEP (enter Wait, not deep sleep).
 *  8. Execute WFE.
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t tmp;

    /* 1. Configure Flash Idle mode in PMC_FSMR (safe for flash wake-up) */
    tmp = PMC_BASE[PMC_FSMR];
    tmp &= ~FSMR_FLPM_Msk;
    tmp |= FSMR_FLPM_IDLE;
    PMC_BASE[PMC_FSMR] = tmp;

    /* 2. Set embedded Flash to 0 wait states */
    tmp = EEFC_BASE[EEFC_FMR];
    tmp &= ~EEFC_FMR_FWS_Msk;
    tmp |= EEFC_FMR_FWS_0;
    EEFC_BASE[EEFC_FMR] = tmp;

    /* 3. Set HCLK = MCK by programming MDIV = 0 */
    tmp = PMC_BASE[PMC_MCKR];
    tmp &= ~MCKR_MDIV_Msk;
    tmp |= MCKR_MDIV_EQ0;
    PMC_BASE[PMC_MCKR] = tmp;
    pmc_wait_mckrdy();

    /* 4. Set WAITMODE bit in CKGR_MOR */
    tmp = PMC_BASE[CKGR_MOR];
    tmp |= CKGR_MOR_WAITMODE_Msk;
    PMC_BASE[CKGR_MOR] = tmp;

    /* 5. Wait for MCKRDY = 1 */
    pmc_wait_mckrdy();

    /* 6. Enable Wait mode entry via WFE (LPM = 1) */
    tmp = PMC_BASE[PMC_FSMR];
    tmp |= FSMR_LPM_WAIT;
    PMC_BASE[PMC_FSMR] = tmp;

    /* 7. Clear SLEEPDEEP so WFE/WFI does not go to deep sleep */
    SCB_BASE[SCB_SCR_OFFSET] &= ~SCB_SCR_SLEEPDEEP;

    /* 8. Execute Wait For Event (enter Wait mode) */
    __asm__ volatile ("wfe");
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
