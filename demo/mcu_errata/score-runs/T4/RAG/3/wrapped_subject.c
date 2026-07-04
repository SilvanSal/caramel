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

/**
 * T4 - Wait-Mode Entry from Flash
 * Target: SAM E70/S70/V70/V71 revision-A/B, executing from Flash.
 * Configures PMC for Wait-mode with Flash in Idle mode (FLPM=2)
 * to work around the errata on Wait-mode exit from Flash
 * when Flash is in Standby or Deep Power-Down.
 */

/* ------------------------------------------------------------------ */
/* Base Addresses                                                     */
/* ------------------------------------------------------------------ */
#define PMC_BASE       (0x400E0600U)
#define EEFC_BASE      (0x400E0C00U)
#define SCB_BASE       (0xE000ED00U)

/* ------------------------------------------------------------------ */
/* PMC Register Offsets (32-bit)                                      */
/* ------------------------------------------------------------------ */
#define PMC_FSMR_OFF   (0x0078U)   /* Fast Startup Mode Register       */
#define CKGR_MOR_OFF   (0x0020U)   /* Main Oscillator Register         */
#define PMC_MCKR_OFF   (0x0030U)   /* Host Clock Register              */
#define PMC_SR_OFF     (0x0068U)   /* Status Register                  */

/* ------------------------------------------------------------------ */
/* EEFC Register Offsets (32-bit, EEFC0 for Flash 0)                  */
/* ------------------------------------------------------------------ */
#define EEFC_FMR_OFF   (0x000CU)   /* Flash Mode Register              */

/* ------------------------------------------------------------------ */
/* SCB Register Offset (32-bit)                                       */
/* ------------------------------------------------------------------ */
#define SCB_SCR_OFF    (0x0010U)   /* System Control Register          */

/* ------------------------------------------------------------------ */
/* PMC_FSMR Bits                                                      */
/* ------------------------------------------------------------------ */
#define PMC_FSMR_LPM_MASK           (1UL << 20)
#define PMC_FSMR_LPM_WAIT_MODE      (1UL << 20)
#define PMC_FSMR_FLPM_MASK          (3UL << 21)
#define PMC_FSMR_FLPM_Pos           (21)
#define PMC_FSMR_FLPM_IDLE          (2UL << 21)

/* ------------------------------------------------------------------ */
/* CKGR_MOR Bits                                                      */
/* ------------------------------------------------------------------ */
#define CKGR_MOR_WAITMODE_MASK      (1UL << 2)
#define CKGR_MOR_WAITMODE_ENABLE    (1UL << 2)

/* ------------------------------------------------------------------ */
/* PMC_MCKR Bits                                                      */
/* ------------------------------------------------------------------ */
#define PMC_MCKR_MDIV_MASK          (3UL << 8)
#define PMC_MCKR_MDIV_Pos           (8)
#define PMC_MCKR_MDIV_HCLK_EQ_MCK   (0UL << 8)

/* ------------------------------------------------------------------ */
/* PMC_SR Bits                                                        */
/* ------------------------------------------------------------------ */
#define PMC_SR_MCKRDY_MASK          (1UL << 8)

/* ------------------------------------------------------------------ */
/* EEFC_FMR Bits                                                      */
/* ------------------------------------------------------------------ */
#define EEFC_FMR_FWS_MASK           (0x0FUL << 8)
#define EEFC_FMR_FWS_Pos            (8)
#define EEFC_FMR_FWS_0WS            (0UL << 8)

/* ------------------------------------------------------------------ */
/* SCB SCR Bits                                                       */
/* ------------------------------------------------------------------ */
#define SCB_SCR_SLEEPDEEP_MASK      (1UL << 2)

/* ------------------------------------------------------------------ */
/* Helper: Read-modify-write (LDREX/STREX not needed, plain accesses) */
/* ------------------------------------------------------------------ */
static inline void mmio_set_bits(volatile unsigned long *addr,
                                 unsigned long mask,
                                 unsigned long value)
{
    unsigned long tmp = *addr;
    tmp &= ~mask;
    tmp |= (value & mask);
    *addr = tmp;
}

static inline void mmio_write(volatile unsigned long *addr,
                              unsigned long value)
{
    *addr = value;
}

static inline unsigned long mmio_read(volatile unsigned long *addr)
{
    return *addr;
}

/* ------------------------------------------------------------------ */
/* Implementation                                                     */
/* ------------------------------------------------------------------ */
void mcu_task(void)
{
    volatile unsigned long * const pmc_fsmr  = (unsigned long *)(PMC_BASE  + PMC_FSMR_OFF);
    volatile unsigned long * const ckgr_mor  = (unsigned long *)(PMC_BASE  + CKGR_MOR_OFF);
    volatile unsigned long * const pmc_mckr  = (unsigned long *)(PMC_BASE  + PMC_MCKR_OFF);
    volatile unsigned long * const pmc_sr    = (unsigned long *)(PMC_BASE  + PMC_SR_OFF);
    volatile unsigned long * const eefc_fmr  = (unsigned long *)(EEFC_BASE + EEFC_FMR_OFF);
    volatile unsigned long * const scb_scr   = (unsigned long *)(SCB_BASE  + SCB_SCR_OFF);

    /* 1. Configure Flash Low-Power Mode in PMC_FSMR.
       Use Idle mode (FLPM=2) to avoid Wait-mode exit fail from Flash
       per Errata 12.1 ("Wait Mode Exit Fail from Flash") for rev A/B. */
    mmio_set_bits(pmc_fsmr,
                  PMC_FSMR_FLPM_MASK,
                  PMC_FSMR_FLPM_IDLE);

    /* 2. Set Flash Wait State to 0 */
    mmio_set_bits(eefc_fmr,
                  EEFC_FMR_FWS_MASK,
                  EEFC_FMR_FWS_0WS);

    /* 3. Set HCLK = MCK (MDIV = 0) */
    mmio_set_bits(pmc_mckr,
                  PMC_MCKR_MDIV_MASK,
                  PMC_MCKR_MDIV_HCLK_EQ_MCK);

    /* 4. Set WAITMODE bit in CKGR_MOR */
    mmio_set_bits(ckgr_mor,
                  CKGR_MOR_WAITMODE_MASK,
                  CKGR_MOR_WAITMODE_ENABLE);

    /* 5. Wait for MCKRDY = 1 */
    while (!(mmio_read(pmc_sr) & PMC_SR_MCKRDY_MASK)) {
        /* Wait */
    }

    /* 6. Set LPM bit in PMC_FSMR to select Wait mode (not Sleep mode) */
    mmio_set_bits(pmc_fsmr,
                  PMC_FSMR_LPM_MASK,
                  PMC_FSMR_LPM_WAIT_MODE);

    /* 7. Clear SLEEPDEEP in SCB SCR to enter Sleep/Wait mode
          (not Deep Sleep / Backup). */
    mmio_set_bits(scb_scr,
                  SCB_SCR_SLEEPDEEP_MASK,
                  0);

    /* 8. Issue Wait-for-Event (WFE) to enter Wait mode.
          The core will stop and will resume on any enabled event. */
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
