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

/* ========================================================================
 * Assumptions (not covered by the provided context or explicitly chosen)
 * ========================================================================
 * 1. Base addresses:
 *    - PMC base: 0x400E0600  (typical for SAM E70/S70/V70/V71; source:
 *      SAM E70 datasheet section "Peripheral Identifiers" and memory map,
 *      not provided in the bound claims).
 *    - PIOB base: 0x400E1000  (PIOB is chosen as an example; the bound
 *      claims indicate PCK1 has no dedicated signal but we must still route
 *      it through a PIO line.  PB13 is often function C (peripheral C) for
 *      PCK1 on 144-pin packages.  This is an assumption.)
 * 2. PIO function mux: We assume PCK1 is on PB13 peripheral C (ABCDSR0[13]
 *    and ABCDSR1[13] both set to 1 selects peripheral C; source not in
 *    bound claims, flagged as assumption).
 * 3. PCK1 output frequency: We run the master clock (MCK) divided by 4 as
 *    an example (PRES = 2 gives divisor of 4; CSS = 4 selects MCK).
 * ======================================================================== */

/* ---------- PMC register definitions (from p268-p269) ---------- */
#define PMC_BASE      0x400E0600u
#define PMC_SCER      (*(volatile uint32_t *)(PMC_BASE + 0x00u)) /* p268 */
#define PMC_SCDR      (*(volatile uint32_t *)(PMC_BASE + 0x04u)) /* p268 */
#define PMC_SR        (*(volatile uint32_t *)(PMC_BASE + 0x08u)) /* p268 */
#define PMC_PCK_BASE  (PMC_BASE + 0x40u)                        /* p269 */
#define PMC_PCK(n)    (*(volatile uint32_t *)(PMC_PCK_BASE + ((n) * 4u)))

/* ---------- PIOB register definitions (p338-p339) ---------- */
#define PIOB_BASE     0x400E1000u
#define PIOB_PER      (*(volatile uint32_t *)(PIOB_BASE + 0x00u))  /* p338 */
#define PIOB_PDR      (*(volatile uint32_t *)(PIOB_BASE + 0x04u))
#define PIOB_ABCDSR0  (*(volatile uint32_t *)(PIOB_BASE + 0x70u))  /* p339 */
#define PIOB_ABCDSR1  (*(volatile uint32_t *)(PIOB_BASE + 0x74u))

/* ---------- Bit masks ---------- */
#define PMC_SCER_PCK1 (1u << 9u)    /* PCK1 is bit 9 (p268: PCK0..PCK7 in bits 8..15) */
#define PMC_SR_PCKRDY1 (1u << 9u)   /* PCKRDY1 is bit 9 */
/* PMC_PCKx fields (p269) */
#define PMC_PCK_CSS_SHIFT 0u
#define PMC_PCK_CSS_MASK  0x7u
#define PMC_PCK_PRES_SHIFT 4u
#define PMC_PCK_PRES_MASK 0xFFu

/* ---------- Peripheral selection (assumption) ---------- */
#define PIO_PB13_BIT (1u << 13u)

void mcu_task(void)
{
    /* 1. Disable PCK1 before changing its configuration (p257). */
    PMC_SCDR = PMC_SCER_PCK1;

    /* 2. Configure PCK1 clock source (CSS) and prescaler (PRES).
     *    CSS = 4: master clock (MCK) -- assumption.
     *    PRES = 2: divisor = PRES+1 = 3 ? Wait, SAM E70 PCK PRES field:
     *    PRES=0 -> divisor=1, PRES=1 -> divisor=2, PRES=2 -> divisor=4, ...
     *    We want /4, so PRES = 2. This is an assumption. */
    uint32_t pck1_val = (4u << PMC_PCK_CSS_SHIFT)         /* CSS = MCK */
                      | (2u << PMC_PCK_PRES_SHIFT);       /* PRES = 4 */

    PMC_PCK(1) = pck1_val;      /* PCK1 is at index 1 in the PCK array (p269) */

    /* 3. Route PCK1 to the external pin.
     *    We choose PB13 as the output pin (assumption).
     *    Disable PIO control on PB13 (p338) and configure it for peripheral C. */
    PIOB_PDR = PIO_PB13_BIT;     /* hand control to peripheral */
    PIOB_ABCDSR0 |= PIO_PB13_BIT;  /* ABCDSR0[13] = 1 */
    PIOB_ABCDSR1 |= PIO_PB13_BIT;  /* ABCDSR1[13] = 1  -> Peripheral C (PCK1) */

    /* 4. Enable PCK1 (p257). */
    PMC_SCER = PMC_SCER_PCK1;

    /* 5. Wait until PCK1 is ready (p257). */
    while (!(PMC_SR & PMC_SR_PCKRDY1)) {
        /* spin */
    }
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
