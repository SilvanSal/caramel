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
#define PMC_BASE       0x400E0600u
#define EEFC_BASE      0x400E0C00u

/* PMC register offsets */
#define CKGR_MOR_OFF   0x20u
#define PMC_MCKR_OFF   0x30u
#define PMC_SR_OFF     0x68u
#define PMC_FSMR_OFF   0x70u

/* EEFC register offset */
#define EEFC_FCR_OFF   0x00u

/* CKGR_MOR bitmask */
#define CKGR_MOR_WAITMODE  (1u << 13u)

/* PMC_MCKR bitmasks */
#define PMC_MCKR_CSS_Msk   (0x3u << 0u)
#define PMC_MCKR_CSS_RC    (0x1u << 0u)
#define PMC_MCKR_MDIV_Msk  (0x3u << 8u)
#define PMC_MCKR_MDIV_0    (0u << 8u)

/* PMC_SR bitmask */
#define PMC_SR_MCKRDY      (1u << 3u)

/* PMC_FSMR bitmasks */
#define PMC_FSMR_FLPM_Msk  (0x3u << 4u)
#define PMC_FSMR_FLPM_00   (0u << 4u)

/* EEFC_FCR bitmasks */
#define EEFC_FCR_FWS_Msk   (0x7u << 8u)
#define EEFC_FCR_FWS_0     (0u << 8u)

/* Helper macros */
#define REG32(addr)        (*(volatile uint32_t *)(addr))
#define WFI()              __asm volatile("wfi")

void mcu_task(void)
{
    /* 1. Set Flash wait states to 0 for safe operation with RC oscillator */
    REG32(EEFC_BASE + EEFC_FCR_OFF) =
        (REG32(EEFC_BASE + EEFC_FCR_OFF) & ~EEFC_FCR_FWS_Msk) | EEFC_FCR_FWS_0;

    /* 2. Switch master clock to Main RC oscillator, HCLK = MCK */
    REG32(PMC_BASE + PMC_MCKR_OFF) =
        (REG32(PMC_BASE + PMC_MCKR_OFF) & ~(PMC_MCKR_CSS_Msk | PMC_MCKR_MDIV_Msk))
        | PMC_MCKR_CSS_RC | PMC_MCKR_MDIV_0;
    while (!(REG32(PMC_BASE + PMC_SR_OFF) & PMC_SR_MCKRDY)) {}

    /* 3. Configure Fast Startup Mode for Wait mode (FLPM = 0) */
    REG32(PMC_BASE + PMC_FSMR_OFF) =
        (REG32(PMC_BASE + PMC_FSMR_OFF) & ~PMC_FSMR_FLPM_Msk) | PMC_FSMR_FLPM_00;

    /* 4. Request Wait mode */
    REG32(PMC_BASE + CKGR_MOR_OFF) |= CKGR_MOR_WAITMODE;
    while (!(REG32(PMC_BASE + PMC_SR_OFF) & PMC_SR_MCKRDY)) {}

    /* 5. Execute Wait-For-Interrupt to enter low-power state */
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
