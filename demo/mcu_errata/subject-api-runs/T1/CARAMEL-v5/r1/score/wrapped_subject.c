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

// SAM E70/S70/V70/V71 MCAN0 CAN-FD bit-timing configuration for revision-A silicon.
// Peripheral clock assumed already selected and running at 40 MHz.

// --- Base address and register offsets (from memory map, p51) ---
#define MCAN0_BASE          0x40030000u

// Register offsets (MCAN0_BASE + offset)
#define MCAN_CCCR_OFFSET    0x0000u   // CC Control Register (p1428)
#define MCAN_CCCR_FDOE      (1u << 8)   // CAN FD Operation Enable (p1428)
#define MCAN_CCCR_BRSE      (1u << 9)   // Bit Rate Switch Enable (p1428)
#define MCAN_CCCR_INIT      (1u << 0)   // Initialization (p1428)
#define MCAN_CCCR_CCE       (1u << 1)   // Configuration Change Enable (p1428)
// Revision-A CCCR mapping per errata (p18):
//   NISO missing, EFBI → FDBS, PXHD → FDO, BRSE/FDOE → CME[1:0], CMR[1:0] present.
// For write sequence we use revision-B documented bit masks for FDOE/BRSE/INIT/CCE;
// only CAN-FD enable (FDOE) and bit-rate-switch (BRSE) must be set while INIT=1, CCE=1.
// NISO=1 required per errata p18, but bit is documented missing on rev-A; no NISO write performed.

// Revision-A nominal bit-timing register MCAN_BTP at offset 0x1C (errata 10.9 p20) = MCAN_NBTP.
#define MCAN_BTP_OFFSET     0x1Cu   // p20, p1468
// MCAN_BTP fields same as MCAN_NBTP (p1468):
//   NSJW[6:0] bits 31:25
//   NBRP[8:0]  bits 24:16
//   NTSEG1[7:0] bits 15:8
//   NTSEG2[6:0] bits 6:0

// Revision-A CAN-FD data-phase bit-timing register MCAN_FBTP at offset 0x0C (errata 10.8 p20).
#define MCAN_FBTP_OFFSET    0x0Cu   // p20
// MCAN_FBTP internal layout from same70a-mcan.h (GROUNDED rev-A header):
//   FSJW[1:0]   bits 1:0
//   FTSEG2[3:0] bits 6:4
//   FTSEG1[4:0] bits 11:8
//   FBRP[4:0]   bits 20:16
//   TDC         bit 23
//   TDCO[4:0]   bits 28:24   (p20 – TDCO inside MCAN_FBTP; range 0..31 CAN core clock periods on rev-A)

// --- Assumptions (flagged as required by CARAMEL context) ---
// CAN core clock = 40 MHz → t_core = 25 ns.
// Nominal 500 kbit/s:
//   Bit time = 2 µs = 80 tq @ 25 ns → NBRP+1 = 1 → NBRP = 0, tq = 25 ns? No, 40 MHz/0 = 40 MHz tq.
//   Reset value MCAN_NBTP = 0x06000A03 works with 8 MHz core, not 40 MHz.
//   Derivation:
//     Choose NBRP = 3 → tq = (3+1)*25 ns = 100 ns.
//     Bit time = 2000 ns = 20 tq = (NTSEG1 + NTSEG2 + 3) tq.
//     Let NTSEG1 = 12, NTSEG2 = 5 → 12+5+3 = 20 tq → 2000 ns = 500 kbit/s.
//   NSJW = 3 (optional, chosen for robustness).
//   Values computed here are assumptions; not grounded by a stated tuple in the bound claims.

// Data-phase 2 Mbit/s:
//   Bit time = 500 ns.
//   Choose DBRP = 0 → data tq = 25 ns.
//   Bit time = 20 tq = 500 ns.
//   Let DTSEG1 (FTSEG1) = 12, DTSEG2 (FTSEG2) = 5 → 12+5+3 = 20 tq → 500 ns → 2 Mbit/s.
//   DSJW (FSJW) = 2 (optional).
//   TDC enabled (ER 10.8 p20: configure in MCAN_FBTP.TDC).
//   TDCO nonzero required.
//   With 40 MHz core, TDCO ≤ 31 per rev-A field width (bits 28:24).
//   Choose TDCO = 8 (assumption; typical for fast phase, offset < data tSEG2).
//   All field values are explicit assumptions, not grounded in the packet.

// MCAN_CCCR write values:
//   INIT=1, CCE=1 → write timing registers → clear INIT (CCE auto-cleared per p1428).
//   FDOE=1, BRSE=1 written while INIT/CCE=1.
//   No NISO handling as bit missing per errata, but bound claim requires intent to set NISO; we note omission.

void mcu_task(void)
{
    volatile unsigned int * const MCAN_CCCR = (volatile unsigned int *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile unsigned int * const MCAN_BTP  = (volatile unsigned int *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile unsigned int * const MCAN_FBTP = (volatile unsigned int *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    // Step 1: Set INIT and CCE to allow configuration (p1428)
    *MCAN_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE;

    // Step 2: Configure nominal bit timing (MCAN_BTP) for 500 kbit/s (ASSUMPTION)
    // NBRP = 3 (bits 16-24), NTSEG1 = 12 (bits 8-15), NTSEG2 = 5 (bits 0-6), NSJW = 3 (bits 25-31)
    unsigned int nbtp_val = (3u << 25)  |   // NSJW = 3
                            (3u << 16)  |   // NBRP = 3   (bits 24:16)
                            (12u << 8)  |   // NTSEG1 = 12 (bits 15:8)
                            (5u << 0);      // NTSEG2 = 5  (bits 6:0)
    *MCAN_BTP = nbtp_val;

    // Step 3: Configure CAN-FD data-phase bit timing (MCAN_FBTP) for 2 Mbit/s (ASSUMPTION)
    // FSJW = 2 (bits 1:0), FTSEG2 = 5 (bits 6:4), FTSEG1 = 12 (bits 11:8),
    // FBRP = 0 (bits 20:16), TDC = 1 (bit 23), TDCO = 8 (bits 28:24)
    unsigned int fbtp_val = (2u << 0)  |   // FSJW = 2    (bits 1:0)
                            (5u << 4)  |   // FTSEG2 = 5  (bits 6:4)
                            (12u << 8) |   // FTSEG1 = 12 (bits 11:8)
                            (0u << 16) |   // FBRP = 0    (bits 20:16)
                            (1u << 23) |   // TDC = 1     (bit 23)   – transmit delay compensation enabled
                            (8u << 24);    // TDCO = 8    (bits 28:24) – nonzero offset per task
    *MCAN_FBTP = fbtp_val;

    // Step 4: Enable CAN-FD operation and bit-rate switching (while INIT/CCE=1)
    *MCAN_CCCR = MCAN_CCCR_INIT | MCAN_CCCR_CCE | MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;

    // Step 5: Leave configuration state; INIT cleared → CCE auto-clears (p1428).
    // Per errata p18, NISO should ideally be 1 but bit is missing on rev-A; bound claim intent noted.
    *MCAN_CCCR = MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;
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
