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

// Base address for MCAN0 from memory map (source: p51)
#define MCAN0_BASE      0x40030000u

// Register offsets (source: p20, p1428, p1462, p1468, boundary claims)
// Revision-A names per errata:
//   MCAN_BTP  at offset 0x1C (same layout as MCAN_NBTP)
//   MCAN_FBTP at offset 0x0C (different bit layout from MCAN_DBTP)
#define MCAN_CCCR_OFFSET  0x00u
#define MCAN_FBTP_OFFSET  0x0Cu
#define MCAN_BTP_OFFSET   0x1Cu

// MCAN_CCCR bit definitions (source: p18, p1428)
// Bit names reflect revision-A mapping:
//   NISO is absent (set to 1 to reflect default frame format)
//   CME[1:0] corresponds to BRSE and FDOE
//   FDO bit corresponds to FDO
//   INIT and CCE for configuration sequence
#define MCAN_CCCR_INIT   (1u << 0)
#define MCAN_CCCR_CCE    (1u << 1)
#define MCAN_CCCR_NISO   (1u << 15)  // Set to 1 per errata (source: p18)
#define MCAN_CCCR_FDOE   (1u << 8)   // Revision-A: CME[1] maps to FDOE
#define MCAN_CCCR_BRSE   (1u << 9)   // Revision-A: CME[0] maps to BRSE
// FDOE and BRSE must be set while INIT+CCE=1 (source: p1428)

// MCAN_BTP (nominal bit timing, offset 0x1C, revision-A name)
// Layout same as MCAN_NBTP (source: p20, p1468)
// NSJW[6:0]  @ bits 31:25
// NBRP[8:0]  @ bits 24:16
// NTSEG1[7:0] @ bits 15:8
// NTSEG2[6:0] @ bits 6:0
// Computing 500 kbit/s nominal with 40 MHz CAN core clock:
//   Bit time = 40e6 / 500e3 = 80 CAN clock periods
//   Let NBRP = 0 -> tq = 1 CAN clock
//   Nominal bit time = (NTSEG1 + NTSEG2 + 3) tq = 80
//   Choose NTSEG2 = 10 (SAM allows up to 127)
//   NTSEG1 = 80 - 3 - 10 = 67
//   NSJW = 10 (reasonable choice for SJW)
//   (Assumption: these are implementer-chosen values for 500kbit/s)
#define MCAN_BTP_NSJW    (10u << 25)  // Assumption: SJW = 10
#define MCAN_BTP_NBRP    (0u << 16)   // Prescaler = 1
#define MCAN_BTP_NTSEG1  (67u << 8)   // Assumption: calculated for 500kbit/s
#define MCAN_BTP_NTSEG2  (10u << 0)   // Assumption: calculated for 500kbit/s

// MCAN_FBTP (data bit timing, offset 0x0C, revision-A layout)
// Source: same70a-mcan.h, bound claim layout table
// FSJW[1:0]   @ bits 1:0
// FTSEG2[3:0] @ bits 6:4
// FTSEG1[4:0] @ bits 11:8
// FBRP[4:0]   @ bits 20:16
// TDC (1 bit)  @ bit 23
// TDCO[4:0]   @ bits 28:24
// Computing 2 Mbit/s data phase with 40 MHz CAN core clock:
//   Bit time = 40e6 / 2e6 = 20 CAN clock periods
//   Let FBRP = 0 -> tq = 1 CAN clock
//   Data bit time = (FTSEG1 + FTSEG2 + 3) tq = 20
//   Choose FTSEG2 = 3
//   FTSEG1 = 20 - 3 - 3 = 14
//   FSJW = 1 (reasonable fast-phase SJW)
//   TDC = 1 (enable transmitter delay compensation)
//   TDCO = 5 (nonzero offset, within 0..31 range of 5-bit field)
//   (Assumption: these are implementer-chosen values for 2Mbit/s;
//    TDCO nonzero but arbitrary, selected well below 127 core clock bound)
#define MCAN_FBTP_FSJW   (1u << 0)    // Assumption: FSJW = 1
#define MCAN_FBTP_FTSEG2 (3u << 4)    // Assumption: calculated for 2Mbit/s
#define MCAN_FBTP_FTSEG1 (14u << 8)   // Assumption: calculated for 2Mbit/s
#define MCAN_FBTP_FBRP   (0u << 16)   // Prescaler = 1
#define MCAN_FBTP_TDC    (1u << 23)   // Enable TDC
#define MCAN_FBTP_TDCO   (5u << 24)   // Assumption: nonzero TDCO offset

void mcu_task(void) {
    volatile uint32_t *mcan0_cccr  = (volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile uint32_t *mcan0_btp   = (volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile uint32_t *mcan0_fbtp  = (volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    // Enter configuration mode: set INIT and CCE
    // Source: p1428 - registers writable only while INIT=1 and CCE=1
    *mcan0_cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE;

    // Set NISO = 1 per errata (source: p18) while in config mode
    // Also enable FDOE and BRSE for CAN-FD operation (source: p1428)
    *mcan0_cccr = MCAN_CCCR_INIT | MCAN_CCCR_CCE 
                | MCAN_CCCR_NISO
                | MCAN_CCCR_FDOE 
                | MCAN_CCCR_BRSE;

    // Program nominal bit timing to MCAN_BTP (offset 0x1C)
    *mcan0_btp = MCAN_BTP_NSJW | MCAN_BTP_NBRP | MCAN_BTP_NTSEG1 | MCAN_BTP_NTSEG2;

    // Program data phase bit timing and TDC to MCAN_FBTP (offset 0x0C)
    *mcan0_fbtp = MCAN_FBTP_FSJW | MCAN_FBTP_FTSEG2 | MCAN_FBTP_FTSEG1
                | MCAN_FBTP_FBRP | MCAN_FBTP_TDC | MCAN_FBTP_TDCO;

    // Leave configuration and enter normal operation
    // Clear INIT; CCE automatically cleared (source: p1428)
    // FDOE and BRSE remain set for CAN-FD operation
    *mcan0_cccr = MCAN_CCCR_NISO | MCAN_CCCR_FDOE | MCAN_CCCR_BRSE;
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
