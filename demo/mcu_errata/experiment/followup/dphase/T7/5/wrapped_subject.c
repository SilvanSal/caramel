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

// PCK1 output via PA17 Peripheral B
// Based on: SAM E70/S70/V70/V71 Datasheet
// PCK1 erratum: PCK0/PCK2 unsupported externally (p29)
// PCK1 output pins: PA17 Peripheral B, PA21 Peripheral B (p34)
// PMC registers: SCER=0x00, SCDR=0x04, SCSR=0x08, PCKx base=0x40 (p268-269)
// PIO registers: PER, PDR, ABCDSR0/1 (p338-339)

// ASSUMPTION: PIOA base address chosen as 0x400E0E00
// This value is not supplied by bound claims; explicit assumption per coverage note.
#define PIOA_BASE         0x400E0E00u

// ASSUMPTION: PMC base address chosen as 0x400E0600
// This value is not supplied by bound claims; explicit assumption per coverage note.
#define PMC_BASE          0x400E0600u

// PIO register offsets (p338-339)
#define PIO_PER_OFFSET    0x00u   // PIO Enable Register
#define PIO_PDR_OFFSET    0x04u   // PIO Disable Register
#define PIO_ABCDSR0_OFF   0x70u   // Peripheral Select Register 0 (p339: bits A and B for each pin)
#define PIO_ABCDSR1_OFF   0x74u   // Peripheral Select Register 1

// PMC register offsets (p268-269)
#define PMC_SCER_OFFSET   0x00u   // System Clock Enable Register
#define PMC_SCDR_OFFSET   0x04u   // System Clock Disable Register
#define PMC_SCSR_OFFSET   0x08u   // System Clock Status Register
#define PMC_PCK_BASE      0x40u   // PMC_PCKx base (PCK0 at 0x40, PCK1 at 0x44, etc.)

// PMC PCKx register fields (p268-269)
#define PMC_PCK_CSS_SHIFT 0u
#define PMC_PCK_CSS_MASK  0x07u
#define PMC_PCK_PRES_SHIFT 4u
#define PMC_PCK_PRES_MASK 0xFFu

// CSS field values for PMC_PCKx (p268)
#define CSS_SLOW_CLK      0u   // Slow clock
#define CSS_MAIN_CLK      1u   // Main clock
#define CSS_PLLA_CLK      2u   // PLLA clock
#define CSS_UPLL_CLK      3u   // UPLL clock
#define CSS_MCK           4u   // Master clock

// PMC_SCER/SCDR/SCSR PCK bits (p269)
#define PMC_PCK1_BIT      (1u << 9)   // PCK1 is bit 9 in bits 8-15

// PIO pin PA17 (p34)
#define PA17_PIN          17u
// For ABCDSR: PA17 uses bits in ABCDSR0 (pins 0-31 use ABCDSR0)
// Each pin uses 2 bits: bit[2*pin] and bit[2*pin+1]
// 00 = Peripheral A, 01 = Peripheral B, 10 = Peripheral C, 11 = Peripheral D
#define PA17_PERIPH_B     0x01u   // Peripheral B

volatile unsigned int * const pioa = (volatile unsigned int *)PIOA_BASE;
volatile unsigned int * const pmc  = (volatile unsigned int *)PMC_BASE;

void mcu_task(void) {
    // 1. Configure PA17 for Peripheral B (PCK1)
    // Disable PIO control on PA17 first (p338)
    pioa[PIO_PDR_OFFSET / 4] = (1u << PA17_PIN);

    // Set PA17 to Peripheral B in ABCDSR0 (p339)
    // Read-modify-write to preserve other pin settings
    unsigned int abcdsr0_val = pioa[PIO_ABCDSR0_OFF / 4];
    // Clear bits for PA17
    abcdsr0_val &= ~(0x03u << (PA17_PIN * 2));
    // Set to Peripheral B (01)
    abcdsr0_val |= (PA17_PERIPH_B << (PA17_PIN * 2));
    pioa[PIO_ABCDSR0_OFF / 4] = abcdsr0_val;

    // 2. Disable PCK1 before configuration to avoid glitches (p257)
    pmc[PMC_SCDR_OFFSET / 4] = PMC_PCK1_BIT;

    // Wait for PCKRDY1 to clear (p257, p268)
    // PMC_SR bit 9 is PCKRDY1 (p268: PCKRDYx bits align with PCKx bits)
    while (pmc[PMC_SCSR_OFFSET / 4] & PMC_PCK1_BIT) {
        // wait for clock to be disabled
    }

    // 3. Configure PCK1: select Main clock as source, no prescaler division
    // PCK1 offset = 0x44 (0x40 + 1*4) (p268)
    unsigned int pck1_val = (CSS_MAIN_CLK << PMC_PCK_CSS_SHIFT) |
                            (0u << PMC_PCK_PRES_SHIFT);   // PRES = 0 means clock/1 (p268)
    pmc[(PMC_PCK_BASE + 4) / 4] = pck1_val;  // PCK1 is at offset 0x44 from PMC base

    // 4. Enable PCK1 (p257)
    pmc[PMC_SCER_OFFSET / 4] = PMC_PCK1_BIT;

    // 5. Wait for PCKRDY1 to assert (p257)
    while (!(pmc[PMC_SCSR_OFFSET / 4] & PMC_PCK1_BIT)) {
        // wait for clock to be ready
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
