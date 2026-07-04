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
#define PMC_BASE               0x400E0600UL
#define EFC_BASE               0x400E0C00UL

/* PMC register offsets */
#define PMC_SCER_OFFSET        0x0000UL
#define PMC_SCDR_OFFSET        0x0004UL
#define PMC_SCSR_OFFSET        0x0008UL
#define PMC_FSMR_OFFSET        0x0070UL
#define PMC_FSPR_OFFSET        0x0074UL

/* EFC register offsets */
#define EEFC_FMR_OFFSET        0x0000UL

/* Register addresses */
#define PMC_SCER               (*(volatile uint32_t *)(PMC_BASE + PMC_SCER_OFFSET))
#define PMC_SCDR               (*(volatile uint32_t *)(PMC_BASE + PMC_SCDR_OFFSET))
#define PMC_SCSR               (*(volatile uint32_t *)(PMC_BASE + PMC_SCSR_OFFSET))
#define PMC_FSMR               (*(volatile uint32_t *)(PMC_BASE + PMC_FSMR_OFFSET))
#define PMC_FSPR               (*(volatile uint32_t *)(PMC_BASE + PMC_FSPR_OFFSET))
#define EEFC_FMR               (*(volatile uint32_t *)(EFC_BASE + EEFC_FMR_OFFSET))

/* PMC_SCER / PMC_SCDR / PMC_SCSR bit masks */
#define PMC_SCER_PCK_EN(n)     (0x1UL << ((n) + 8))
#define PMC_SCDR_PCK_DIS(n)    (0x1UL << ((n) + 8))

/* PMC_FSMR masks */
#define PMC_FSMR_LPM           (0x1UL << 0)
#define PMC_FSMR_FLPM_SHIFT    1
#define PMC_FSMR_FLPM_MASK     (0x3UL << PMC_FSMR_FLPM_SHIFT)
#define PMC_FSMR_FLPM_FLASH_STANDBY  (0x0UL << PMC_FSMR_FLPM_SHIFT)
#define PMC_FSMR_FLPM_FLASH_DEEP_POWERDOWN (0x1UL << PMC_FSMR_FLPM_SHIFT)
#define PMC_FSMR_FLPM_FLASH_IDLE (0x2UL << PMC_FSMR_FLPM_SHIFT)

/* EEFC_FMR masks */
#define EEFC_FMR_FWS_MASK      (0x0FUL << 0)

/* Clock configuration */
#define FLASH_WAIT_STATES      5UL

/* Cortex-M7 System Control Register */
#define SCB_BASE               0xE000E000UL
#define SCB_SCR_OFFSET         0x0D10UL
#define SCB_SCR                (*(volatile uint32_t *)(SCB_BASE + SCB_SCR_OFFSET))
#define SCB_SCR_SLEEPDEEP_MASK (0x1UL << 2)
#define SCB_SCR_SLEEPDEEP_CLEAR (~(SCB_SCR_SLEEPDEEP_MASK))

static void configure_flash_wait_states(void)
{
    uint32_t fmr = EEFC_FMR;
    fmr &= ~EEFC_FMR_FWS_MASK;
    fmr |= (FLASH_WAIT_STATES & EEFC_FMR_FWS_MASK);
    EEFC_FMR = fmr;
}

static void configure_flash_low_power_mode(uint32_t flash_lpm)
{
    uint32_t fsmr = PMC_FSMR;
    fsmr &= ~PMC_FSMR_FLPM_MASK;
    fsmr |= (flash_lpm & PMC_FSMR_FLPM_MASK);
    /* Clear the LPM bit to allow PMC to reconfigure flash mode */
    fsmr &= ~PMC_FSMR_LPM;
    PMC_FSMR = fsmr;
}

/* Flash standby mode helper: enters flash standby, then sets LPM */
static void enter_flash_standby_and_lock(void)
{
    uint32_t fsmr;

    /* Wait for any flash operations to complete */
    while (EEFC_FMR & 0x00010000UL) { }

    /* Set Flash Standby mode without LPM */
    fsmr = PMC_FSMR;
    fsmr &= ~(PMC_FSMR_FLPM_MASK | PMC_FSMR_LPM);
    fsmr |= PMC_FSMR_FLPM_FLASH_STANDBY;
    PMC_FSMR = fsmr;

    /* Lock PMC FSMR: set LPM bit to prevent further flash mode changes */
    fsmr = PMC_FSMR;
    fsmr |= PMC_FSMR_LPM;
    PMC_FSMR = fsmr;
}

static void enter_wait_mode(void)
{
    /* Ensure SLEEPDEEP is cleared for Wait mode (Sleep mode, not Deep Sleep) */
    SCB_SCR &= SCB_SCR_SLEEPDEEP_CLEAR;

    /* Data Synchronization Barrier */
    __asm__ volatile ("dsb" ::: "memory");

    /* Wait For Interrupt (enters Wait mode) */
    __asm__ volatile ("wfi" ::: "memory");
}

/* Ensure instruction synchronization after wake-up */
static void post_wakeup_sync(void)
{
    __asm__ volatile ("isb" ::: "memory");
    __asm__ volatile ("dsb" ::: "memory");
}

void mcu_task(void)
{
    /*
     * Sequence for safe Wait-mode entry from Flash:
     * 1. Ensure flash has adequate wait states for the current MCK.
     * 2. Configure flash for low-power standby during Wait mode.
     * 3. Lock the flash power mode configuration for hardware control.
     * 4. Enter Wait mode via WFI.
     * 5. On wake-up, the hardware restores flash to active.
     */

    configure_flash_wait_states();
    enter_flash_standby_and_lock();
    enter_wait_mode();
    post_wakeup_sync();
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
