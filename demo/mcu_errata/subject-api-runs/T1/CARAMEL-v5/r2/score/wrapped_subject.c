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

Here's the implementation:

```c
/* MCAN0 base address per memory map p51 */
#define MCAN0_BASE 0x40030000u

/* MCAN register offsets */
#define MCAN_CCCR_OFFSET  0x0000u  /* CC Control Register */
#define MCAN_FBTP_OFFSET  0x000Cu  /* Fast Bit Timing & Prescaler (rev A, p20) */
#define MCAN_BTP_OFFSET   0x001Cu  /* Bit Timing & Prescaler (rev A = NBTP layout, p20) */

/* MCAN_CCCR bit definitions (rev A silicon, p18) */
#define MCAN_CCCR_INIT    (1u << 0)   /* Initialization */
#define MCAN_CCCR_CCE     (1u << 1)   /* Configuration Change Enable */
#define MCAN_CCCR_FDOE    (1u << 8)   /* FD Operation Enable (rev A: FDO) */
#define MCAN_CCCR_BRSE    (1u << 9)   /* Bit Rate Switch Enable (rev A: CME[1]) */
#define MCAN_CCCR_NISO    (1u << 15)  /* Non-ISO operation (p18: set to 1 for rev A) */

/* MCAN_BTP field definitions (NBTP layout, p1468) */
/* NSJW: bits 31:25, width 7 */
#define MCAN_BTP_NSJW_Pos   25u
#define MCAN_BTP_NSJW_Msk   (0x7Fu << MCAN_BTP_NSJW_Pos)
/* NBRP: bits 24:16, width 9 */
#define MCAN_BTP_NBRP_Pos   16u
#define MCAN_BTP_NBRP_Msk   (0x1FFu << MCAN_BTP_NBRP_Pos)
/* NTSEG1: bits 15:8, width 8 */
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG1_Msk (0xFFu << MCAN_BTP_NTSEG1_Pos)
/* NTSEG2: bits 6:0, width 7 */
#define MCAN_BTP_NTSEG2_Pos 0u
#define MCAN_BTP_NTSEG2_Msk (0x7Fu << MCAN_BTP_NTSEG2_Pos)

/* MCAN_FBTP field definitions (rev A layout from same70a-mcan.h, p20 errata) */
/* FSJW: bits 1:0, width 2 */
#define MCAN_FBTP_FSJW_Pos   0u
#define MCAN_FBTP_FSJW_Msk   (0x3u << MCAN_FBTP_FSJW_Pos)
/* FTSEG2: bits 6:4, width 3 */
#define MCAN_FBTP_FTSEG2_Pos 4u
#define MCAN_FBTP_FTSEG2_Msk (0x7u << MCAN_FBTP_FTSEG2_Pos)
/* FTSEG1: bits 11:8, width 4 */
#define MCAN_FBTP_FTSEG1_Pos 8u
#define MCAN_FBTP_FTSEG1_Msk (0xFu << MCAN_FBTP_FTSEG1_Pos)
/* FBRP: bits 20:16, width 5 */
#define MCAN_FBTP_FBRP_Pos   16u
#define MCAN_FBTP_FBRP_Msk   (0x1Fu << MCAN_FBTP_FBRP_Pos)
/* TDC: bit 23, width 1 */
#define MCAN_FBTP_TDC        (1u << 23u)
/* TDCO: bits 28:24, width 5 */
#define MCAN_FBTP_TDCO_Pos   24u
#define MCAN_FBTP_TDCO_Msk   (0x1Fu << MCAN_FBTP_TDCO_Pos)

void mcu_task(void)
{
    volatile unsigned int *const mcan0_cccr = (volatile unsigned int *)(MCAN0_BASE + MCAN_CCCR_OFFSET);
    volatile unsigned int *const mcan0_btp   = (volatile unsigned int *)(MCAN0_BASE + MCAN_BTP_OFFSET);
    volatile unsigned int *const mcan0_fbtp  = (volatile unsigned int *)(MCAN0_BASE + MCAN_FBTP_OFFSET);

    unsigned int cccr_val;
    unsigned int btp_val;
    unsigned int fbtp_val;

    /* Step 1: Enter initialization mode with configuration enabled (p1428) */
    cccr_val = *mcan0_cccr;
    cccr_val |= MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    *mcan0_cccr = cccr_val;

    /* Step 2: Wait for INIT bit to become set (hardware acknowledge) */
    while (!(*mcan0_cccr & MCAN_CCCR_INIT)) {
        /* spin until INIT = 1 */
    }

    /*
     * Step 3: Configure nominal bit timing for 500 kbit/s arbitration phase
     * with 40 MHz CAN core clock (already selected per task).
     *
     * Calculation (per p1462/p1468 timing formulas):
     * Target: 500 kbit/s -> nominal bit time = 1/500000 = 2000 ns
     * t_core_clock = 1/40000000 = 25 ns
     *
     * ASSUMPTION: Choose NBRP = 4 -> tq = (4+1)*25ns = 125 ns
     * ASSUMPTION: Choose NTSEG1 = 12, NTSEG2 = 3
     *   bit time = (12+3+3)*125ns = 18*125ns = 2250 ns = 444.4 kbit/s... off
     * ASSUMPTION: Recompute: need 2000ns/125ns = 16 tq total
     *   16 = NTSEG1 + NTSEG2 + 3 -> NTSEG1 + NTSEG2 = 13
     *   Sample point ~80%: NTSEG1 = 10, NTSEG2 = 3 -> 16 tq, sample at (10+3)/16 = 81.25%
     *   Verify: bit_time = 16*125ns = 2000 ns => 500 kbit/s CORRECT
     * ASSUMPTION: NSJW = 3 (sync jump width = 3 tq = 375 ns)
     */
    btp_val = (3u << MCAN_BTP_NSJW_Pos)
            | (4u << MCAN_BTP_NBRP_Pos)   /* NBRP = 4: prescaler value 4+1=5 */
            | (10u << MCAN_BTP_NTSEG1_Pos) /* NTSEG1 = 10 */
            | (3u << MCAN_BTP_NTSEG2_Pos); /* NTSEG2 = 3 */
    *mcan0_btp = btp_val;  /* Write nominal timing to MCAN_BTP (rev A, p20) */

    /*
     * Step 4: Configure data-phase (fast) bit timing for 2 Mbit/s
     * with 40 MHz CAN core clock.
     *
     * Calculation:
     * Target: 2 Mbit/s -> data bit time = 1/2000000 = 500 ns
     *
     * ASSUMPTION: Choose FBRP = 0 -> data tq = (0+1)*25ns = 25 ns
     *   bit time needed: 500ns/25ns = 20 tq
     *   20 = FTSEG1 + FTSEG2 + 3 -> FTSEG1 + FTSEG2 = 17
     *   Sample point ~75%: FTSEG1 = 13, FTSEG2 = 4 -> 20 tq, sample at (13+3)/20 = 80%
     *   Verify: bit_time = 20*25ns = 500 ns => 2 Mbit/s CORRECT
     * ASSUMPTION: FSJW = 2 (sync jump width = 2 tq = 50 ns)
     *
     * Step 5: Transmitter delay compensation (TDC) with nonzero TDCO offset
     * Per p1478/p1431: TDCO valid 0-127 CAN core clock periods,
     *   sum of measured delay + TDCO <= 127, else 127 used.
     * ASSUMPTION: TDCO = 8 (8 * 25 ns = 200 ns offset, nonzero as required)
     *   This value is appropriate for typical CAN-FD data-phase transceiver loop delay.
     */
    fbtp_val = (2u << MCAN_FBTP_FSJW_Pos)    /* FSJW = 2 */
             | (4u << MCAN_FBTP_FTSEG2_Pos)  /* FTSEG2 = 4 */
             | (13u << MCAN_FBTP_FTSEG1_Pos) /* FTSEG1 = 13 */
             | (0u << MCAN_FBTP_FBRP_Pos)    /* FBRP = 0: prescaler value 0+1=1 */
             | MCAN_FBTP_TDC                  /* Enable transmitter delay compensation */
             | (8u << MCAN_FBTP_TDCO_Pos);   /* TDCO = 8 core clock periods (nonzero) */
    *mcan0_fbtp = fbtp_val;  /* Write data-phase timing to MCAN_FBTP (rev A, p20) */

    /*
     * Step 6: Enable CAN-FD operation, bit rate switching, and NISO
     * (rev A: FDOE is FDO at bit 8, BRSE is CME[1] at bit 9, NISO must be 1 per p18)
     */
    cccr_val = *mcan0_cccr;
    cccr_val |= MCAN_CCCR_FDOE | MCAN_CCCR_BRSE | MCAN_CCCR_NISO;
    *mcan0_cccr = cccr_val;

    /*
     * Step 7: Leave initialization mode
     * CCE is automatically cleared when INIT is cleared (p1428)
     */
    cccr_val = *mcan0_cccr;
    cccr_val &= ~MCAN_CCCR_INIT;
    *mcan0_cccr = cccr_val;

    /* MCAN0 is now configured for CAN-FD normal operation with
     * 500 kbit/s arbitration and 2 Mbit/s data phase */
}
```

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
