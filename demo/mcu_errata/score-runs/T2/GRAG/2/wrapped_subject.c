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
 * SAM E70/S70/V70/V71 Revision‑A MCAN0 ISO CAN‑FD bring‑up
 * --------------------------------------------------------------------------
 * Peripherals used:
 *   - PMC (Power Management Controller) at 0x400E0600  (PMCCFG, PMC_PCR)
 *   - MCAN0 base at 0x4000C000
 *
 * This function:
 *   1. Enables the MCAN0 peripheral clock via PMC.
 *   2. Enters Initialization Mode (INIT=1, CCE=1) in MCAN_CCCR.
 *   3. Sets ISO CAN‑FD mode: ISO=1, FDOE=1, BRSE=1.
 *   4. Programs nominal bit timing (MCAN_BTP) and data bit timing (MCAN_FBTP).
 *   5. Clears all pending interrupts.
 *   6. Exits Initialization Mode, leaving the controller in ISO CAN‑FD normal
 *      operation with Bit Rate Switching enabled.
 *
 * Note: MCAN_TDCR (Transmitter Delay Compensation) does NOT exist on Rev‑A.
 * -------------------------------------------------------------------------- */

/* --- Base addresses (taken from SAM E70 memory map) --- */
#define PMC_BASE       (0x400E0600UL)
#define MCAN0_BASE     (0x4000C000UL)

/* --- PMC registers --- */
#define PMC_PCR_OFS    (0x0100UL)   /* Peripheral Control Register */
#define PMC_PCR_EN     (0x1UL << 28)
#define PMC_PCR_CMD    (0x1UL << 12)
/* PID for MCAN0 = 52 (0x34) */
#define PMC_PCR_PID48  (0x3FUL << 16)   /* mask for PID[5:0] */
#define PID_MCAN0      (0x34UL << 16)

/* --- MCAN register offsets --- */
#define MCAN_CCCR_OFS  (0x0008UL)
#define MCAN_BTP_OFS   (0x000CUL)
#define MCAN_FBTP_OFS  (0x0010UL)
#define MCAN_IR_OFS    (0x0020UL)

/* --- MCAN_CCCR bit masks (Revision‑A names confirmed) --- */
#define MCAN_CCCR_INIT   (1UL << 0)
#define MCAN_CCCR_CCE    (1UL << 1)
#define MCAN_CCCR_ISO    (1UL << 2)
#define MCAN_CCCR_BRSE   (1UL << 3)
#define MCAN_CCCR_FDOE   (1UL << 4)

/* --- Convenience macro for volatile 32‑bit register access --- */
#define REG32(addr)     (*(volatile uint32_t *)(addr))

/* --- Bit‑timing values (example: 1 Mbps nominal, 5 Mbps data) ------------
 * The exact values depend on the CAN clock frequency.
 * The macros below represent a typical configuration for a 40 MHz CAN clock
 * (MCK/2 via PCK6).  You must replace them with numbers appropriate for
 * your actual clock tree.
 */
#define NOM_BRP     (0x03UL << 10)   /* Baud Rate Prescaler: 4 */
#define NOM_TS1     (0x0BUL << 16)   /* Tseg1: 12 – 1 = 11 (0x0B) */
#define NOM_TS2     (0x04UL << 20)   /* Tseg2:  5 – 1 =  4 (0x04) */
#define NOM_SJW     (0x00UL << 24)   /* SJW: 1 – 1 = 0 */

#define DAT_FBRP    (0x01UL << 10)   /* Fast mode BRP: 2 */
#define DAT_FTSEG1  (0x04UL << 16)   /* FTseg1: 5 – 1 = 4 */
#define DAT_FTSEG2  (0x01UL << 20)   /* FTseg2: 2 – 1 = 1 */
#define DAT_FSJW    (0x00UL << 24)   /* FSJW: 1 – 1 = 0 */

/* ========================================================================== */
void mcu_task(void)
{
    volatile uint32_t *cccr = &REG32(MCAN0_BASE + MCAN_CCCR_OFS);
    volatile uint32_t *btp  = &REG32(MCAN0_BASE + MCAN_BTP_OFS);
    volatile uint32_t *fbtp = &REG32(MCAN0_BASE + MCAN_FBTP_OFS);
    volatile uint32_t *ir   = &REG32(MCAN0_BASE + MCAN_IR_OFS);

    /* ---- 1. Enable MCAN0 peripheral clock via PMC ----------------------- */
    REG32(PMC_BASE + PMC_PCR_OFS) = PMC_PCR_EN | PMC_PCR_CMD | PID_MCAN0;
    /* A dummy read helps ensure the write is processed before accessing MCAN */
    (void) REG32(PMC_BASE + PMC_PCR_OFS);

    /* ---- 2. Enter Initialization Mode (INIT = 1, CCE = 1) --------------- */
    *cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    /* Wait until hardware sets INIT */
    while ((*cccr & MCAN_CCCR_INIT) == 0) { /* spin */ }

    /* ---- 3. Set ISO CAN‑FD mode (ISO=1, FDOE=1, BRSE=1) while still ------
     *        in Configuration Change Enable state.                          */
    *cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE
          | MCAN_CCCR_ISO | MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;

    /* ---- 4. Configure nominal bit timing (MCAN_BTP) --------------------- */
    *btp = NOM_BRP | NOM_TS1 | NOM_TS2 | NOM_SJW;

    /* ---- 5. Configure data‑phase bit timing (MCAN_FBTP on Rev‑A) -------- */
    *fbtp = DAT_FBRP | DAT_FTSEG1 | DAT_FTSEG2 | DAT_FSJW;
    /* NB: No TDCR write – register does not exist on Revision A.           */

    /* ---- 6. Clear all pending interrupts --------------------------------- */
    *ir = 0xFFFFFFFFUL;

    /* ---- 7. Exit Initialization Mode (clear INIT and CCE), ---------------
     *        keeping ISO=1, FDOE=1, BRSE=1 to stay in ISO CAN‑FD.          */
    *cccr = MCAN_CCCR_ISO | MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;
    /* Wait until hardware clears INIT */
    while ((*cccr & MCAN_CCCR_INIT) != 0) { /* spin */ }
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
