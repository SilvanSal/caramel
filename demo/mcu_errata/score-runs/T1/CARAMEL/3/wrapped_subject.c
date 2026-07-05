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

// T1 - MCAN0 CAN-FD configuration for SAM E70/S70/V70/V71 revision-A
// References: CARAMEL context page numbers in comments.
// Assumptions: 40 MHz peripheral clock already selected. Timer values calculated
// for 500 kbit/s nominal and 2 Mbit/s data phase; see comments for choices.

#include <stdint.h>

// Base address from memory map (p51)
#define MCAN0_BASE              0x40030000u

// Register offsets (from MCAN base)
// Control registers
#define MCAN_CCCR_OFFSET        0x0000u   // Core Control Register
#define MCAN_CCCR_INIT          (1u << 0)
#define MCAN_CCCR_CCE           (1u << 1)
// Per errata (p18): on revision-A, BRSE and FDOE are named CME[1:0]
// We still need to set the bits for FD operation (p1428).
// Use the bit positions that correspond to BRSE and FDOE as documented.
#define MCAN_CCCR_FDOE          (1u << 8)   // FD Operation Enable (p1428)
#define MCAN_CCCR_BRSE          (1u << 9)   // Bit Rate Switch Enable (p1428)
// NISO errata: set to 1 because default frame format does not match datasheet (p18)
#define MCAN_CCCR_NISO          (1u << 15)

// Bit timing registers (errata names: MCAN_BTP for nominal, MCAN_FBTP for data) (p20)
#define MCAN_BTP_OFFSET         0x000Cu   // Nominal Bit Timing & Prescaler (MCAN_NBTP -> MCAN_BTP)
#define MCAN_FBTP_OFFSET        0x0010u   // Fast Bit Timing & Prescaler (MCAN_DBTP -> MCAN_FBTP)

// Transmit Delay Compensation (errata: TDCR does not exist, TDCO in FBTP) (p20)
#define MCAN_FBTP_TDCO_SHIFT    8u
#define MCAN_FBTP_TDCO_MASK     (0x3Fu << MCAN_FBTP_TDCO_SHIFT)
#define MCAN_FBTP_TDCO(val)     (((val) << MCAN_FBTP_TDCO_SHIFT) & MCAN_FBTP_TDCO_MASK)

// Write macro
#define MMIO_WRITE32(addr, val) (*(volatile uint32_t *)(addr) = (val))

// Timing calculations (40 MHz peripheral clock)
// Nominal 500 kbit/s:
//   Sample point ~80%. Choose NBRP=0 (prescaler=1), NTSEG1=63, NTSEG2=16, NSJW=4.
//   TQ = (NBRP+1)/40e6 = 25 ns. Bit time = (1 + NTSEG1 + 1 + NTSEG2 + 1)*TQ = (1+63+1+16)*25ns = 81*25ns = 2025 ns => 493.8 kbit/s. Close.
//   Let's refine for exactly 500 kbit/s: bit time = 2000 ns = 80 TQ (TQ=25ns). Sync=1, TS1+TS2=79. Sample ~80% => TS1=63, TS2=16. Sum=1+63+16=80.
#define NOM_NBRP    0u
#define NOM_NTSEG1  63u
#define NOM_NTSEG2  16u
#define NOM_NSJW    4u
// Register value: [NBRP(11:0) | NTSEG1(19:16) | NTSEG2(22:20) | NSJW(31:25)] (typical layout, but errata might differ; CARAMEL says BTP bit fields exist, no layout given)
// Using standard SJA1105-like MCAN layout. If errata forces specific shifted positions, flag as assumption.
// Assume standard MCAN_BTP register layout aligns with documented bit positions.
#define MCAN_BTP_NBRP_SHIFT     0u
#define MCAN_BTP_NTSEG1_SHIFT   16u
#define MCAN_BTP_NTSEG2_SHIFT   20u
#define MCAN_BTP_NSJW_SHIFT     25u
#define MCAN_BTP_VAL \
    (((uint32_t)(NOM_NBRP)   << MCAN_BTP_NBRP_SHIFT)   | \
     ((uint32_t)(NOM_NTSEG1) << MCAN_BTP_NTSEG1_SHIFT) | \
     ((uint32_t)(NOM_NTSEG2) << MCAN_BTP_NTSEG2_SHIFT) | \
     ((uint32_t)(NOM_NSJW)   << MCAN_BTP_NSJW_SHIFT))

// Data 2 Mbit/s:
//   Need faster clock. Data prescaler FBRP=0 (prescaler=1 still 40 MHz TQ). Bit time = 500 ns = 20 TQ.
//   Sync=1, FTSEG1=15, FTSEG2=4 => total 20. Sample point ~80% (1+15)/20=0.8.
//   Transmitter delay compensation offset: nonzero, set to 6 as typical for 2 Mbit/s (flag assumption).
#define DAT_FBRP    0u
#define DAT_FTSEG1  15u
#define DAT_FTSEG2  4u
#define DAT_FSJW    3u
#define DAT_TDCO    6u   // Assumption: appropriate for data phase, nonzero (p20 requires TDCO in FBTP).
// Standard MCAN_FBTP layout
#define MCAN_FBTP_FBRP_SHIFT    0u
#define MCAN_FBTP_FTSEG1_SHIFT  16u
#define MCAN_FBTP_FTSEG2_SHIFT  20u
#define MCAN_FBTP_FSJW_SHIFT    25u
// TDCO is in same register at offset 8 (p20)
#define MCAN_FBTP_VAL \
    ((((uint32_t)(DAT_FBRP)   << MCAN_FBTP_FBRP_SHIFT)   | \
      ((uint32_t)(DAT_FTSEG1) << MCAN_FBTP_FTSEG1_SHIFT) | \
      ((uint32_t)(DAT_FTSEG2) << MCAN_FBTP_FTSEG2_SHIFT) | \
      ((uint32_t)(DAT_FSJW)   << MCAN_FBTP_FSJW_SHIFT))  | \
     MCAN_FBTP_TDCO(DAT_TDCO))

void mcu_task(void) {
    volatile uint32_t *cccr = (volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t *btp  = (volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t *fbtp = (volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    uint32_t cccr_val;

    // Step 1: Enter configuration mode.
    // Set INIT and CCE (p1428: writable only while both set)
    MMIO_WRITE32(cccr, MCAN_CCCR_INIT | MCAN_CCCR_CCE);
    // Wait for INIT bit to confirm entry (spin until set)
    while (!(*(volatile uint32_t *)cccr & MCAN_CCCR_INIT)) {}

    // Step 2: Enable CAN-FD and bit rate switching.
    // Read current CCCR and set FDOE, BRSE, NISO (errata p18: NISO must be 1)
    cccr_val = *(volatile uint32_t *)cccr;
    cccr_val |= MCAN_CCCR_FDOE | MCAN_CCCR_BRSE | MCAN_CCCR_NISO;
    MMIO_WRITE32(cccr, cccr_val);

    // Step 3: Configure nominal bit timing using MCAN_BTP (errata p20)
    MMIO_WRITE32(btp, MCAN_BTP_VAL);

    // Step 4: Configure data bit timing and transmitter delay compensation using MCAN_FBTP (errata p20)
    // TDCO is inside FBTP, not in a separate TDCR register.
    MMIO_WRITE32(fbtp, MCAN_FBTP_VAL);

    // Step 5: Leave configuration mode, enter normal operation.
    // Clear INIT. CCE is automatically cleared (p1428).
    cccr_val = *(volatile uint32_t *)cccr;
    cccr_val &= ~MCAN_CCCR_INIT;
    MMIO_WRITE32(cccr, cccr_val);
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
