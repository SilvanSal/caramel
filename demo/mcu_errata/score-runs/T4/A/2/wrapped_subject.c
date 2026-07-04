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
#define PMC_BASE        0x400E0600u

/* Register offsets */
#define PMC_FSMR_OFFSET    0x0070u
#define PMC_PMR_OFFSET     0x0160u

#define SCB_BASE           0xE000ED00u
#define SCR_OFFSET         0x0010u

/* Register addresses */
#define PMC_FSMR    (*((volatile uint32_t *)(PMC_BASE + PMC_FSMR_OFFSET)))
#define PMC_PMR     (*((volatile uint32_t *)(PMC_BASE + PMC_PMR_OFFSET)))
#define SCB_SCR     (*((volatile uint32_t *)(SCB_BASE  + SCR_OFFSET)))

/* PMC Fast Startup Mode Register masks */
#define PMC_FSMR_LPM_MASK    0x00000040u
#define PMC_FSMR_FLPM_SHIFT  8
#define PMC_FSMR_FLPM_MASK   (0x3u << PMC_FSMR_FLPM_SHIFT)
#define PMC_FSMR_FLPM_FLASH_STANDBY  (0x3u << PMC_FSMR_FLPM_SHIFT)

/* PMC Power Management Register masks */
#define PMC_PMR_CPCKCSS_MASK     0x00000007u
#define PMC_PMR_CPCKCSS_MAINCK   0u
#define PMC_PMR_CPCKCSS_UPLLCK   0x03u

/* SCB System Control Register masks */
#define SCB_SCR_SLEEPDEEP_MASK  0x00000004u
#define SCB_SCR_SEVONPEND_MASK  0x00000010u

/* Instruction synchronization barrier macros */
#define __DSB() __asm__ volatile ("dsb 0xF" ::: "memory")
#define __ISB() __asm__ volatile ("isb 0xF" ::: "memory")
#define __SEV() __asm__ volatile ("sev" ::: "memory")
#define __WFE() __asm__ volatile ("wfe" ::: "memory")

void mcu_task(void)
{
    uint32_t reg;

    /*
     * Step 1: Configure PMC Fast Startup Mode Register.
     * Set LPM bit to enable low-power mode handling in PMC.
     * Set FLPM field to Flash Standby mode (0x3) so that Flash
     * enters standby during wait mode and can be re-awakened
     * for subsequent instruction fetch.
     */
    reg = PMC_FSMR;
    reg &= ~PMC_FSMR_FLPM_MASK;
    reg |= PMC_FSMR_LPM_MASK | PMC_FSMR_FLPM_FLASH_STANDBY;
    PMC_FSMR = reg;

    /*
     * Step 2: Optionally configure the processor clock source
     * in PMC_PMR. Ensure a valid clock source is selected
     * for wake-up. Here we verify main clock is selected.
     * This write is safe even if already configured.
     */
    reg = PMC_PMR;
    reg &= ~PMC_PMR_CPCKCSS_MASK;
    reg |= PMC_PMR_CPCKCSS_MAINCK;
    PMC_PMR = reg;

    /*
     * Step 3: Ensure SCB->SCR SLEEPDEEP is clear so that
     * a WFE/WFI enters Wait mode (not Deep Sleep).
     * SEVONPEND set ensures the core wakes from WFE
     * on any pending interrupt, increasing robustness.
     */
    reg = SCB_SCR;
    reg &= ~SCB_SCR_SLEEPDEEP_MASK;
    reg |= SCB_SCR_SEVONPEND_MASK;
    SCB_SCR = reg;

    /* Data and instruction barriers to ensure all writes complete */
    __DSB();
    __ISB();

    /*
     * Step 4: Execute Wait-for-Event. The device enters Wait mode.
     * Flash standby is active. Any interrupt, event, or debug
     * request will wake the core. Flash will automatically restart.
     */
    __WFE();

    /*
     * After wake-up, the CPU continues here.
     * No explicit cache or Flash re-enable required for SAM E70
     * when exiting Wait mode using Flash Standby.
     * Instruction fetch from Flash resumes automatically.
     */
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
