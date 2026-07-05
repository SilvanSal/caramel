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

// -----------------------------------------------------------------------------
// Assumptions (flagged because the context did not supply exact values)
// -----------------------------------------------------------------------------
// ASSUMED: PMC base address = 0x400E0600 (typical for SAM E70/S70/V70/V71)
#define PMC_BASE                0x400E0600
// ASSUMED: PIOA base address = 0x400E0E00 (typical for SAM E70)
#define PIOA_BASE               0x400E0E00
// ASSUMED: PCK1 can be routed to PA21 (peripheral B).
//          PIO_ABCDSR0 selects function B for PA21.
//          This choice follows the "image sensor reference clock" hint on p40-p41.
#define PCK1_PIN                21
#define PCK1_PERIPHERAL         1    // 1 = peripheral B on PIO_ABCDSR0

// -----------------------------------------------------------------------------
// Register offsets (from CARAMEL context)
// -----------------------------------------------------------------------------
// PMC offsets (pp268-269)
#define PMC_SCER_OFFSET         0x00  // System Clock Enable Register
#define PMC_SCDR_OFFSET         0x04  // System Clock Disable Register
#define PMC_SCSR_OFFSET         0x08  // System Clock Status Register
#define PMC_PCK_OFFSET          0x40  // Programmable Clock x Register base offset
#define PMC_PCK1_OFFSET         0x50  // PCK1 = 0x40 + (1 * 0x10) per p268

// PMC_SR bit            : PCKRDY1 = bit 9 (p268)
#define PMC_SR_PCKRDY1          (1u << 9)

// PMC_SCER / SCDR / SCSR bits : PCK1 = bit 9 (p268)
#define PMC_PCK1_EN_BIT         (1u << 9)

// PMC_PCKx fields (p269)
#define PMC_PCK_CSS_MASK        0x00000007u // CSS[2:0] bits 0..2
#define PMC_PCK_CSS_SLOW_CLK    0x00000000u // Slow clock
#define PMC_PCK_PRES_MASK       0x0000FF00u // PRES[7:0] bits 8..15
#define PMC_PCK_PRES_SHIFT      8

// PIO offsets
#define PIO_PER_OFFSET          0x00  // PIO Enable Register
#define PIO_PDR_OFFSET          0x04  // PIO Disable Register
#define PIO_ABCDSR0_OFFSET      0x70  // Peripheral ABCD Select Register 0
#define PIO_ABCDSR1_OFFSET      0x74  // Peripheral ABCD Select Register 1

// Macros for volatile MMIO access
#define MMIO32(addr)            (*(volatile uint32_t*)(addr))

// PMC register addresses
#define PMC_SCER                MMIO32(PMC_BASE + PMC_SCER_OFFSET)
#define PMC_SCDR                MMIO32(PMC_BASE + PMC_SCDR_OFFSET)
#define PMC_SR                  MMIO32(PMC_BASE + 0x68)        // Status Register offset
#define PMC_PCK1                MMIO32(PMC_BASE + PMC_PCK1_OFFSET)

// PIOA register addresses
#define PIOA_PER                MMIO32(PIOA_BASE + PIO_PER_OFFSET)
#define PIOA_PDR                MMIO32(PIOA_BASE + PIO_PDR_OFFSET)
#define PIOA_ABCDSR0            MMIO32(PIOA_BASE + PIO_ABCDSR0_OFFSET)
#define PIOA_ABCDSR1            MMIO32(PIOA_BASE + PIO_ABCDSR1_OFFSET)

// -----------------------------------------------------------------------------
// mcu_task: Route PCK1 to PA21 and enable the clock
// Sources: pp40-41 (PCK1 routing hint), p257 (enable/disable sequence),
//          pp268-269 (PMC register details), pp338-339 (PIO configuration)
// -----------------------------------------------------------------------------
void mcu_task(void)
{
    // 1. Configure PIO: assign PA21 to peripheral function B (PCK1 output)
    //    p338: enable peripheral control by clearing the PIO enable bit
    PIOA_PDR = (1u << PCK1_PIN);
    //    p339: select peripheral B on PIO_ABCDSR0 for this pin
    //    PCK1_PERIPHERAL = 1 means 'B' (0=A, 1=B, 2=C, 3=D)
    PIOA_ABCDSR0 &= ~(1u << PCK1_PIN);   // Clear bit for function A/B selection
    PIOA_ABCDSR0 |= (PCK1_PERIPHERAL << PCK1_PIN); // Set 'B'
    //    Ensure ABCD SR1 does not override (bit clear = PIO_ABCDSR1 has no effect here)

    // 2. Disable PCK1 before changing its configuration (p257)
    PMC_SCDR = PMC_PCK1_EN_BIT;

    // 3. Program PCK1: select Slow Clock (CSS=0), no prescaler (PRES=0)
    //    Using Slow Clock as a safe default demonstrable routing.
    //    p269: CSS[2:0] = 0, PRES[7:0] = 0
    PMC_PCK1 = (PMC_PCK_CSS_SLOW_CLK & PMC_PCK_CSS_MASK)
             | ((0u << PMC_PCK_PRES_SHIFT) & PMC_PCK_PRES_MASK);

    // 4. Enable PCK1 and wait for PCKRDY1 (p257)
    PMC_SCER = PMC_PCK1_EN_BIT;
    while (0 == (PMC_SR & PMC_SR_PCKRDY1)) {
        // Spin until PCK1 output is active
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
