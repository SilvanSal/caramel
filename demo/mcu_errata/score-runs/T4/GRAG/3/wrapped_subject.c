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

/* -------------------------------------------------------------------------- */
/*  Base Addresses                                                            */
/* -------------------------------------------------------------------------- */
#define PMC_BASE        0x400E0600u
#define EEFC_BASE       0x400E0C00u

/* -------------------------------------------------------------------------- */
/*  PMC Register Offsets                                                      */
/* -------------------------------------------------------------------------- */
#define CKGR_MOR_OFFSET 0x20u
#define PMC_MCKR_OFFSET 0x30u
#define PMC_SR_OFFSET   0x68u
#define PMC_FSMR_OFFSET 0x70u

/* -------------------------------------------------------------------------- */
/*  EEFC Register Offset                                                      */
/* -------------------------------------------------------------------------- */
#define EEFC_FCR_OFFSET 0x00u

/* -------------------------------------------------------------------------- */
/*  Register Addresses                                                        */
/* -------------------------------------------------------------------------- */
#define CKGR_MOR        (PMC_BASE + CKGR_MOR_OFFSET)
#define PMC_MCKR        (PMC_BASE + PMC_MCKR_OFFSET)
#define PMC_SR          (PMC_BASE + PMC_SR_OFFSET)
#define PMC_FSMR        (PMC_BASE + PMC_FSMR_OFFSET)
#define EEFC_FCR        (EEFC_BASE + EEFC_FCR_OFFSET)

/* -------------------------------------------------------------------------- */
/*  Bit Definition Macros                                                     */
/* -------------------------------------------------------------------------- */
#define BIT(n)          (1u << (n))

/* CKGR_MOR bits */
#define CKGR_MOR_WAITMODE   BIT(13)

/* PMC_MCKR bits */
#define PMC_MCKR_CSS_Pos    0u
#define PMC_MCKR_CSS_Msk    (0x3u << PMC_MCKR_CSS_Pos)
#define PMC_MCKR_CSS_RC     (0x1u << PMC_MCKR_CSS_Pos)
#define PMC_MCKR_MDIV_Pos   8u
#define PMC_MCKR_MDIV_Msk   (0x3u << PMC_MCKR_MDIV_Pos)
#define PMC_MCKR_MDIV_0     (0u << PMC_MCKR_MDIV_Pos)

/* PMC_SR bits */
#define PMC_SR_MCKRDY       BIT(3)

/* PMC_FSMR bits */
#define PMC_FSMR_FLPM_Pos   4u
#define PMC_FSMR_FLPM_Msk   (0x3u << PMC_FSMR_FLPM_Pos)
#define PMC_FSMR_FLPM_00    (0u << PMC_FSMR_FLPM_Pos)

/* EEFC_FCR bits */
#define EEFC_FCR_FWS_Pos    8u
#define EEFC_FCR_FWS_Msk    (0x7u << EEFC_FCR_FWS_Pos)
#define EEFC_FCR_FWS_0      (0u << EEFC_FCR_FWS_Pos)

/* -------------------------------------------------------------------------- */
/*  MMIO Access Macro                                                         */
/* -------------------------------------------------------------------------- */
#define REG32(addr)         (*(volatile uint32_t *)(addr))

/* -------------------------------------------------------------------------- */
/*  WFI intrinsic                                                             */
/* -------------------------------------------------------------------------- */
#define WFI()               __asm volatile("wfi")

/* -------------------------------------------------------------------------- */
/*  Public API                                                                */
/* -------------------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t tmp;

    /* 1. Configure Flash for 0 wait states (safe with RC oscillator) */
    tmp  = REG32(EEFC_FCR);
    tmp &= ~EEFC_FCR_FWS_Msk;
    tmp |= EEFC_FCR_FWS_0;
    REG32(EEFC_FCR) = tmp;

    /* 2. Switch master clock to Main RC oscillator, divider = 0 (HCLK = MCK) */
    tmp  = REG32(PMC_MCKR);
    tmp &= ~(PMC_MCKR_CSS_Msk | PMC_MCKR_MDIV_Msk);
    tmp |= (PMC_MCKR_CSS_RC | PMC_MCKR_MDIV_0);
    REG32(PMC_MCKR) = tmp;
    while (!(REG32(PMC_SR) & PMC_SR_MCKRDY)) {}

    /* 3. Configure Fast Startup Mode: FLPM = 00 (Wait mode, fast wake-up) */
    tmp  = REG32(PMC_FSMR);
    tmp &= ~PMC_FSMR_FLPM_Msk;
    tmp |= PMC_FSMR_FLPM_00;
    REG32(PMC_FSMR) = tmp;

    /* 4. Request Wait mode */
    REG32(CKGR_MOR) |= CKGR_MOR_WAITMODE;
    while (!(REG32(PMC_SR) & PMC_SR_MCKRDY)) {}

    /* 5. Execute WFI to enter Wait mode */
    WFI();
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
