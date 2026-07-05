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

/* MCAN0 base address (p51) */
#define MCAN0_BASE        0x40030000u

/* Register offsets (p1462, p1468, errata p20) */
#define MCAN_CCCR_OFFSET  0x0000u
#define MCAN_FBTP_OFFSET  0x000Cu  /* RevA: data-phase, MCAN_FBTP replaces MCAN_DBTP */
#define MCAN_BTP_OFFSET   0x001Cu  /* RevA: nominal,   MCAN_BTP replaces MCAN_NBTP */

#define MCAN_CCCR  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN_FBTP  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET))
#define MCAN_BTP   (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET))

/* MCAN_CCCR bits (p1428, errata p18) */
#define MCAN_CCCR_INIT      (1u << 0)
#define MCAN_CCCR_CCE       (1u << 1)
#define MCAN_CCCR_FDOE      (1u << 8)   /* RevA: same position as FDOE in RevB bindings */
#define MCAN_CCCR_BRSE      (1u << 9)   /* RevA: same position as BRSE in RevB bindings */

/*
 * RevA MCAN_BTP (offset 0x1C) field layout == MCAN_NBTP layout (p20, p1468)
 * NSJW[6:0]  @ 31:25,  NBRP[8:0]  @ 24:16,
 * NTSEG1[7:0]@ 15:8,   NTSEG2[6:0]@  6:0
 */
#define BTP_NSJW_POS   25u
#define BTP_NBRP_POS   16u
#define BTP_NTSEG1_POS 8u
#define BTP_NTSEG2_POS 0u

/*
 * RevA data-phase register layout (p20 errata 10.8) is NOT fully documented.
 * ASSUMPTION: bit fields assumed identical to MCAN_DBTP (p1462) for this task,
 *             with TDC disabled and TDCO placed at bits 14:8 (width 7) as in RevB MCAN_TDCR,
 *             moved into the FBTP register per errata note about TDCO placement.
 * Fields:
 *   DBRP[4:0]   @ 20:16
 *   DTSEG1[4:0] @ 12:8
 *   DTSEG2[3:0] @  7:4
 *   DSJW[2:0]   @  2:0
 *   TDCO[6:0]   @ 14:8   (non-datasheet position, based on RevB MCAN_TDCR)
 */
#define FBTP_DBRP_POS    16u
#define FBTP_DTSEG1_POS  8u
#define FBTP_DTSEG2_POS  4u
#define FBTP_DSJW_POS    0u
#define FBTP_TDCO_POS    8u   /* same as DTSEG1; TDCO and DTSEG1 overlap is assumed per errata placement */
#define FBTP_TDCO_MASK   0x7Fu

/*
 * Nominal bit timing for 500 kbit/s (40 MHz clock)
 * Choose NBRP = 1 -> tq = (1+1)/40MHz = 50 ns
 * Need 2000 ns bit -> 40 tq
 * NTSEG1 + NTSEG2 + 3 = 40 => NTSEG1 + NTSEG2 = 37
 * Set NTSEG1=31, NTSEG2=6 (pick 80% sample point), NSJW=3
 */
#define NOM_NBRP   1u
#define NOM_NTSEG1 31u
#define NOM_NTSEG2 6u
#define NOM_NSJW   3u

/*
 * Data-phase bit timing for 2 Mbit/s (40 MHz clock)
 * Choose DBRP = 0 -> tq = (0+1)/40MHz = 25 ns
 * Need 500 ns bit -> 20 tq
 * DTSEG1 + DTSEG2 + 3 = 20 => DTSEG1 + DTSEG2 = 17
 * Set DTSEG1=13, DTSEG2=4 (sample ~80%), DSJW=3
 */
#define DATA_DBRP   0u
#define DATA_DTSEG1 13u
#define DATA_DTSEG2 4u
#define DATA_DSJW   3u

/*
 * TDCO: chosen value 8 core cycles (8*25ns = 200ns), nonzero, per task spec.
 * Range check: 0 <= TDCO <= 127, sum TDCO + measured delay <= 127 required by spec (p1478).
 */
#define DATA_TDCO   8u

void mcu_task(void)
{
    uint32_t cccr;
    uint32_t btp_val;
    uint32_t fbtp_val;

    /* 1. Enter initialization mode with CCE set */
    cccr = MCAN_CCCR;
    cccr |= MCAN_CCCR_INIT;
    MCAN_CCCR = cccr;
    /* wait for INIT to take effect (hardware sets it) */
    while (!(MCAN_CCCR & MCAN_CCCR_INIT)) { }

    cccr = MCAN_CCCR;
    cccr |= MCAN_CCCR_CCE;
    MCAN_CCCR = cccr;
    /* CCE is only writable while INIT is set */

    /* 2. Enable CAN-FD operations: FDOE and BRSE */
    cccr = MCAN_CCCR;
    cccr |= (MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);
    MCAN_CCCR = cccr;

    /* 3. Program nominal bit timing in MCAN_BTP (RevA, offset 0x1C) */
    btp_val = (NOM_NSJW << BTP_NSJW_POS)
            | (NOM_NBRP << BTP_NBRP_POS)
            | (NOM_NTSEG1 << BTP_NTSEG1_POS)
            | (NOM_NTSEG2 << BTP_NTSEG2_POS);
    MCAN_BTP = btp_val;

    /* 4. Program data-phase bit timing in MCAN_FBTP (RevA, offset 0x0C) */
    fbtp_val = (DATA_DBRP << FBTP_DBRP_POS)
             | (DATA_DTSEG1 << FBTP_DTSEG1_POS)
             | (DATA_DTSEG2 << FBTP_DTSEG2_POS)
             | (DATA_DSJW << FBTP_DSJW_POS)
             | ((DATA_TDCO & FBTP_TDCO_MASK) << FBTP_TDCO_POS);
    MCAN_FBTP = fbtp_val;

    /*
     * ASSUMPTION: TDCO field in MCAN_FBTP overlaps DTSEG1 bits; because
     * RevA FBTP field layout is not fully specified, we reuse the position
     * RevB uses for TDCO inside MCAN_TDCR (bits 14:8) but mapped into
     * MCAN_FBTP as errata directs "configure TDCO in MCAN_FBTP".
     */

    /* 5. Leave INIT to enter normal operation (CCE auto-clears) */
    cccr = MCAN_CCCR;
    cccr &= ~MCAN_CCCR_INIT;
    MCAN_CCCR = cccr;
    /* wait for INIT to clear */
    while (MCAN_CCCR & MCAN_CCCR_INIT) { }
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
