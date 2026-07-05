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

// ---------------------------------------------------------------------------
// Assumptions:
//   PMC_BASE  = 0x400E0600u  (assumed, because the product memory-map table
//                was corrupted in the context and no reliable value could be
//                extracted)
//   PIOB_BASE = 0x400E0E00u  (likewise an explicit assumption)
//   Page references in comments refer to the SAM E70/S70/V70/V71 datasheet.
// ---------------------------------------------------------------------------

// --- PMC register offsets (p268-p269) --------------------------------------
#define PMC_SCER   (0x00u)  // System Clock Enable Register
#define PMC_SCDR   (0x04u)  // System Clock Disable Register
#define PMC_SCSR   (0x08u)  // System Clock Status Register
#define PMC_PCK1   (0x40u)  // Programmable Clock 1 Register (PCK0 starts at 0x40)

// PMC_SCER / SCDR / SCSR bit masks (PCK0..PCK7 in bits 8..15; p268-p269)
#define PMC_PCK1_EN (1u << 9)      // PCK1 enable bit

// PMC_SR offset and bit (p257, p268)
#define PMC_SR      (0x68u)        // PMC Status Register
#define PMC_SR_PCKRDY1 (1u << 9)   // PCK1 ready

// PMC_PCKx fields (p269)
#define PMC_PCK_CSS_MASK  (0x07u)    // CSS[2:0]
#define PMC_PCK_CSS_SLOW  (0u)       // Slow clock (CSS=0), safe default

// --- PIOB register offsets (p339) ------------------------------------------
#define PIO_PER       (0x00u)      // PIO Enable Register
#define PIO_PDR       (0x04u)      // PIO Disable Register
#define PIO_ABCDSR0   (0x70u)      // Peripheral ABCD Select Register 1
#define PIO_ABCDSR1   (0x74u)      // Peripheral ABCD Select Register 2

// --- PIOB pin numbers and peripheral function (p34) ------------------------
// PCK1 is Peripheral B on PA17 and PA21.
// We choose PA21 (PIOA pin 21) as the output pin.
#define PIN_PCK1    (21u)
#define PIN_MASK     (1u << PIN_PCK1)

// ABCD select encoding for Peripheral B: ABCD bit-0=0, bit-1=1 (p338-p339)
#define ABCD_B_0    (0u << PIN_PCK1)   // value to write to PIO_ABCDSR0
#define ABCD_B_1    (1u << PIN_PCK1)   // value to write to PIO_ABCDSR1

// --- Base addresses (explicit assumptions, see top of file) ----------------
#define PMC_BASE     0x400E0600u
#define PIOA_BASE    0x400E0E00u

// --- Macro helpers ---------------------------------------------------------
#define REG32(address) (*(volatile uint32_t*)(uintptr_t)(address))

void mcu_task(void)
{
    // 1. Route PCK1 to PA21 (PIO Peripheral B, p34)
    //    a) Disable PIO control on PA21 by writing PIO_PDR (p339)
    REG32(PIOA_BASE + PIO_PDR)  = PIN_MASK;

    //    b) Select Peripheral B function (ABCDSR1=1, ABCDSR0=0) (p338)
    REG32(PIOA_BASE + PIO_ABCDSR0) &= ~PIN_MASK;          // clear bit for Peripheral B
    REG32(PIOA_BASE + PIO_ABCDSR1) |=  PIN_MASK;          // set   bit for Peripheral B

    // 2. Disable PCK1 before programming (glitch-free, p257)
    REG32(PMC_BASE + PMC_SCDR) = PMC_PCK1_EN;

    // 3. Program PCK1 source to SLOW CLK (CSS=0) (p269, safe default)
    REG32(PMC_BASE + PMC_PCK1) = PMC_PCK_CSS_SLOW;

    // 4. Enable PCK1
    REG32(PMC_BASE + PMC_SCER) = PMC_PCK1_EN;

    // 5. Wait for PCK1 ready flag (p257)
    while (0 == (REG32(PMC_BASE + PMC_SR) & PMC_SR_PCKRDY1)) { /* spin */ }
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
