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

#define MCAN0_BASE       0x40030000u   /* p51 */
#define MCAN_CCCR_OFFSET 0x0000u
#define MCAN_FBTP_OFFSET 0x000Cu       /* revision-A errata p20 */
#define MCAN_BTP_OFFSET  0x001Cu       /* revision-A errata p20 */

#define MCAN_CCCR (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN_FBTP (*(volatile uint32_t *)(MCAN0_BASE + MCAN_FBTP_OFFSET))
#define MCAN_BTP  (*(volatile uint32_t *)(MCAN0_BASE + MCAN_BTP_OFFSET))

/* MCAN_CCCR bits (revision-A naming per errata p18) */
#define CCCR_INIT   (1u << 0)
#define CCCR_CCE    (1u << 1)
#define CCCR_CME_0  (1u << 9)   /* BRSE */
#define CCCR_CME_1  (1u << 12)  /* FDOE */
#define CCCR_FDBS   (1u << 16)  /* EFBI */
#define CCCR_FDO    (1u << 17)  /* PXHD */
#define CCCR_NISO   (1u << 15)  /* p18: set to 1 */

/* MCAN_FBTP fields (revision-A layout from CARAMEL, offset 0x0C) */
#define FBTP_FSJW_POS   0u
#define FBTP_FSJW_MASK  (0x3u << FBTP_FSJW_POS)   /* bits 1:0 */
#define FBTP_FTSEG2_POS 4u
#define FBTP_FTSEG2_MASK (0x7u << FBTP_FTSEG2_POS) /* bits 6:4 */
#define FBTP_FTSEG1_POS 8u
#define FBTP_FTSEG1_MASK (0xFu << FBTP_FTSEG1_POS) /* bits 11:8 */
#define FBTP_FBRP_POS   16u
#define FBTP_FBRP_MASK  (0x1Fu << FBTP_FBRP_POS)   /* bits 20:16 */
#define FBTP_TDC        (1u << 23)                  /* bit 23 */
#define FBTP_TDCO_POS   24u
#define FBTP_TDCO_MASK  (0x1Fu << FBTP_TDCO_POS)   /* bits 28:24 */

/* MCAN_BTP fields (revision-A uses MCAN_NBTP layout, offset 0x1C, p1468) */
#define BTP_NTSEG2_POS 0u
#define BTP_NTSEG2_MASK (0x7Fu << BTP_NTSEG2_POS)  /* bits 6:0 */
#define BTP_NTSEG1_POS 8u
#define BTP_NTSEG1_MASK (0xFFu << BTP_NTSEG1_POS)  /* bits 15:8 */
#define BTP_NBRP_POS   16u
#define BTP_NBRP_MASK  (0x1FFu << BTP_NBRP_POS)    /* bits 24:16 */
#define BTP_NSJW_POS   25u
#define BTP_NSJW_MASK  (0x7Fu << BTP_NSJW_POS)     /* bits 31:25 */

void mcu_task(void)
{
    uint32_t cccr_val;

    /* Enter initialization mode and enable configuration change (p1428) */
    cccr_val = CCCR_INIT | CCCR_CCE;
    MCAN_CCCR = cccr_val;
    /* Wait until INIT is acknowledged */
    while ((MCAN_CCCR & CCCR_INIT) == 0u) { }

    /* Now all configuration registers are writable (CCCR.CCE==1 && CCCR.INIT==1) */

    /*
     * Nominal 500 kbit/s timing with 40 MHz CAN core clock.
     * Goal: bit rate = 40e6 / ((NBRP+1) * (NTSEG1 + NTSEG2 + 3)).
     * Assumption: choose NBRP=19 (prescaler=20) -> tq = 20/40e6 = 500 ns.
     * Bit time = 1 / 500e3 = 2000 ns = 4 tq.
     *  4 tq - 3 (sync seg + fixed offset) = 1, so NTSEG1 + NTSEG2 = 1.
     * Assumption: choose NTSEG1=0, NTSEG2=1 (bit sample at 75% of bit time).
     * NSJW: assume 0 for simplicity.
     * Calculated fields:
     *   NBRP  = 19
     *   NTSEG1 = 0
     *   NTSEG2 = 1
     *   NSJW   = 0
     */
    uint32_t nominal_val = ((0u  << BTP_NSJW_POS)   & BTP_NSJW_MASK) |
                           ((19u << BTP_NBRP_POS)   & BTP_NBRP_MASK)  |
                           ((0u  << BTP_NTSEG1_POS) & BTP_NTSEG1_MASK)|
                           ((1u  << BTP_NTSEG2_POS) & BTP_NTSEG2_MASK);
    MCAN_BTP = nominal_val; /* p20: revision-A uses MCAN_BTP */

    /*
     * Data-phase 2 Mbit/s timing with 40 MHz CAN core clock.
     * Goal: data bit rate = 40e6 / ((FBRP+1) * (FTSEG1 + FTSEG2 + 3)).
     * Assumption: choose FBRP=3 (prescaler=4) -> tq = 4/40e6 = 100 ns.
     * Bit time = 1 / 2e6 = 500 ns = 5 tq.
     *  5 tq - 3 = 2, so FTSEG1 + FTSEG2 = 2.
     * Assumption: choose FTSEG1=1, FTSEG2=1 (bit sample at 80% of bit time).
     * FSJW: assume 0.
     * TDC: enabled.
     * TDCO: assume 7 CAN clock periods (valid range 0-31 in this register, core-bound <=127 p1478).
     */
    uint32_t data_val = ((0u  << FBTP_FSJW_POS)  & FBTP_FSJW_MASK) |
                        ((3u  << FBTP_FBRP_POS)  & FBTP_FBRP_MASK)  |
                        ((1u  << FBTP_FTSEG1_POS)& FBTP_FTSEG1_MASK)|
                        ((1u  << FBTP_FTSEG2_POS)& FBTP_FTSEG2_MASK)|
                        FBTP_TDC                                     |
                        ((7u  << FBTP_TDCO_POS) & FBTP_TDCO_MASK);   /* nonzero TDCO p20 */
    MCAN_FBTP = data_val; /* p20: revision-A uses MCAN_FBTP for data phase */

    /*
     * Configure CCCR for normal operation:
     * - NISO = 1 (p18)
     * - FDBS = 1 (EFBI) keep
     * - FDO  = 1 (PXHD) keep
     * - CME[1:0] = 1,1 (FDOE + BRSE) enable FD operation and bit rate switching
     * - Clear INIT and CCE
     */
    cccr_val = CCCR_NISO | CCCR_FDBS | CCCR_FDO | CCCR_CME_0 | CCCR_CME_1;
    MCAN_CCCR = cccr_val;
    /* Wait until INIT is cleared */
    while ((MCAN_CCCR & CCCR_INIT) != 0u) { }

    /* MCAN0 now configured for normal CAN-FD operation */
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
