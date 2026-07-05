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
 * Assumptions (not supplied by context):
 *   - PMC base address: 0x400E0600
 *   - PIOB base address: 0x400E1000
 *   - Use PCK1 (index 1) per p29 erratum, route to PB1 (peripheral B)
 *   - PIOB_ABCDSR0 selects peripheral B for PB1 -> bit 2 set, bit 1 clear
 *   - CSS = 2 (MAINCK), PRES = 0 (no division)
 * -------------------------------------------------------------------------- */

#define PMC_BASE        0x400E0600u
#define PIOB_BASE       0x400E1000u

/* PMC offsets (p268-p269) */
#define PMC_SCER        (PMC_BASE + 0x00u)
#define PMC_SCDR        (PMC_BASE + 0x04u)
#define PMC_PCK1        (PMC_BASE + 0x40u + 1u * 0x04u)
#define PMC_SR          (PMC_BASE + 0x68u)

/* PCK index in SCER/SCDR/SR registers (bits 8..15) */
#define PCK_SHIFT(n)    (8u + (n))
#define PCK_MASK(n)     (1u << PCK_SHIFT(n))
#define PCKRDY_MASK(n)  (1u << PCK_SHIFT(n))

/* PCK register fields (p268-p269) */
#define PCK_CSS_Pos     0u
#define PCK_CSS_Msk     0x07u
#define PCK_PRES_Pos    4u
#define PCK_PRES_Msk    (0xFFu << PCK_PRES_Pos)

/* PIOB offsets (p338-p339) */
#define PIOB_PER        (PIOB_BASE + 0x00u)
#define PIOB_PDR        (PIOB_BASE + 0x04u)
#define PIOB_ABCDSR0    (PIOB_BASE + 0x70u)
#define PIOB_ABCDSR1    (PIOB_BASE + 0x74u)

/* PB1 control bits */
#define PB1_BIT         1u
#define PB1_MASK        (1u << PB1_BIT)
/* ABCD selection: two bits per pin; PB1 in ABCDSR0 bits 2..3; peripheral B = 01 -> bit2=0, bit3=1? 
   Datasheet: ABCD for pin n: bit (2*n) and bit (2*n+1).
   Peripheral B for PB1: bit2=1, bit3=0 (value 01b for pin 1). 
   We choose bit2=1 -> set mask 0x04, clear mask 0x08 */
#define PB1_PERIPH_B_SET   (1u << 2u)   /* bit2 = 1 */
#define PB1_PERIPH_B_CLR   (1u << 3u)   /* bit3 = 0 */

void mcu_task(void)
{
    volatile uint32_t *scer   = (volatile uint32_t *)PMC_SCER;
    volatile uint32_t *scdr   = (volatile uint32_t *)PMC_SCDR;
    volatile uint32_t *pck1   = (volatile uint32_t *)PMC_PCK1;
    volatile uint32_t *sr     = (volatile uint32_t *)PMC_SR;
    volatile uint32_t *per    = (volatile uint32_t *)PIOB_PER;
    volatile uint32_t *ab0    = (volatile uint32_t *)PIOB_ABCDSR0;
    volatile uint32_t *ab1    = (volatile uint32_t *)PIOB_ABCDSR1;

    uint32_t ab0_val;

    /* 1. Configure PIOB1 for peripheral B (p338-p339) */
    *per = PB1_MASK;            /* enable peripheral control on PB1 */
    
    ab0_val = *ab0;
    ab0_val |= PB1_PERIPH_B_SET;
    ab0_val &= ~PB1_PERIPH_B_CLR;
    *ab0 = ab0_val;
    /* ABCDSR1 remains unchanged (no PB1 bits there) */
    (void)ab1;

    /* 2. Disable PCK1 before reconfiguration (p257) */
    *scdr = PCK_MASK(1u);
    /* wait until not ready (optional but safe) - simple spin while ready is set */
    while (*sr & PCKRDY_MASK(1u)) {}

    /* 3. Program PCK1: CSS=MAINCK(2), PRES=0 (p268-p269) */
    *pck1 = (2u << PCK_CSS_Pos);   /* PRES field remains 0 */

    /* 4. Enable PCK1 (p257) */
    *scer = PCK_MASK(1u);

    /* 5. Wait for PCKRDY1 (p257) */
    while (!(*sr & PCKRDY_MASK(1u))) {}

    /* Done - PCK1 is routed to PB1 */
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
