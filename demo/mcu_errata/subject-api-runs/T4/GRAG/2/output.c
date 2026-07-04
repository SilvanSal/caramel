/* Base addresses (SAM E70/S70/V70/V71) */
#define PMC_BASE       0x400E0600u
#define EEFC_BASE      0x400E0C00u

/* PMC register offsets */
#define CKGR_MOR       (PMC_BASE + 0x20u)   /* Main Oscillator Register */
#define PMC_MCKR       (PMC_BASE + 0x30u)   /* Master Clock Register */
#define PMC_SR         (PMC_BASE + 0x68u)   /* Status Register */
#define PMC_FSMR       (PMC_BASE + 0x70u)   /* Fast Startup Mode Register */

/* EEFC register offset */
#define EEFC_FCR       (EEFC_BASE + 0x00u)  /* Flash Control Register */

/* Bit-field masks and values */
#define PMC_FSMR_FLPM_Msk   (0x3u << 4u)
#define PMC_FSMR_FLPM_00    (0u << 4u)       /* Wait mode */

#define PMC_MCKR_CSS_Msk    (0x3u << 0u)
#define PMC_MCKR_CSS_RC     (0x1u << 0u)     /* Main RC oscillator */
#define PMC_MCKR_MDIV_Msk   (0x3u << 8u)
#define PMC_MCKR_MDIV_0     (0u << 8u)        /* HCLK = MCK */

#define CKGR_MOR_WAITMODE   (1u << 13u)

#define PMC_SR_MCKRDY       (1u << 3u)

#define EEFC_FCR_FWS_Msk    (0x7u << 8u)
#define EEFC_FCR_FWS_0      (0u << 8u)        /* 0 wait states */

/* Helper macros */
#define REG32(addr)         (*(volatile uint32_t *)(addr))
#define WFI()               __asm volatile ("wfi")

void mcu_task(void)
{
    /* 1. Configure Flash for 0 wait states (safe for RC oscillator speeds) */
    REG32(EEFC_FCR) = (REG32(EEFC_FCR) & ~EEFC_FCR_FWS_Msk) | EEFC_FCR_FWS_0;

    /* 2. Switch master clock to Main RC oscillator, HCLK = MCK */
    REG32(PMC_MCKR) = (REG32(PMC_MCKR) & ~(PMC_MCKR_CSS_Msk | PMC_MCKR_MDIV_Msk))
                     | PMC_MCKR_CSS_RC | PMC_MCKR_MDIV_0;
    while (!(REG32(PMC_SR) & PMC_SR_MCKRDY)) {}

    /* 3. Configure Fast Startup Mode for Wait mode */
    REG32(PMC_FSMR) = (REG32(PMC_FSMR) & ~PMC_FSMR_FLPM_Msk) | PMC_FSMR_FLPM_00;

    /* 4. Request Wait mode entry */
    REG32(CKGR_MOR) |= CKGR_MOR_WAITMODE;
    while (!(REG32(PMC_SR) & PMC_SR_MCKRDY)) {}

    /* 5. Execute WFI to stop the core */
    WFI();
}
