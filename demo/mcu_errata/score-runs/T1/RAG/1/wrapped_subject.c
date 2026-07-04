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

/* Base address for MCAN0 peripheral */
#define MCAN0_BASE 0x40034000u

/* Register offsets (relative to MCAN0_BASE) */
#define MCAN_CREL_OFFSET   0x000u
#define MCAN_ENDN_OFFSET   0x004u
#define MCAN_CUST_OFFSET   0x008u
#define MCAN_FBTP_OFFSET   0x00Cu   /* Data Bit Timing and Prescaler on Rev A; mapped to MCAN_FBTP per errata */
#define MCAN_TEST_OFFSET   0x010u
#define MCAN_RWD_OFFSET    0x014u
#define MCAN_CCCR_OFFSET   0x018u
#define MCAN_BTP_OFFSET    0x01Cu   /* Nominal Bit Timing and Prescaler on Rev A; mapped to MCAN_BTP per errata */
#define MCAN_TDCR_OFFSET   0x020u   /* Not present on Rev A, but offset is reserved; we set TDCO in FBTP.TDCR part */

#define MCAN_CCCR_CSR_OFFSET   0x024u
#define MCAN_CCCR_FAULT_OFFSET 0x028u

/* Pointer to each register */
#define REG32(addr) (*(volatile uint32_t *)(addr))

#define MCAN_FBTP  REG32(MCAN0_BASE + MCAN_FBTP_OFFSET)
#define MCAN_CCCR  REG32(MCAN0_BASE + MCAN_CCCR_OFFSET)
#define MCAN_BTP   REG32(MCAN0_BASE + MCAN_BTP_OFFSET)

/* CCCR register bits */
#define CCCR_INIT  (1u << 0)
#define CCCR_CCE   (1u << 1)
#define CCCR_FDOE  (1u << 8)
#define CCCR_BRSE  (1u << 9)
#define CCCR_PXHD  (1u << 12)
#define CCCR_EFBI  (1u << 13)
#define CCCR_DAR   (1u << 14)
#define CCCR_CMR   (1u << 16)
#define CCCR_CME   (1u << 17)
#define CCCR_TEST  (1u << 7)
#define CCCR_MON   (1u << 5)
#define CCCR_CSR   (1u << 4)
#define CCCR_ASM   (1u << 2)
#define CCCR_CSA   (1u << 3)

/* Nominal Bit Timing and Prescaler Register (MCAN_BTP on Rev A) layout */
#define MCAN_BTP_NBRP_Pos  16u
#define MCAN_BTP_NBRP_Msk  (0x1Fu << MCAN_BTP_NBRP_Pos)
#define MCAN_BTP_NTSEG1_Pos 8u
#define MCAN_BTP_NTSEG1_Msk (0x1Fu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos 4u
#define MCAN_BTP_NTSEG2_Msk (0x7u << MCAN_BTP_NTSEG2_Pos)
#define MCAN_BTP_NSJW_Pos  0u
#define MCAN_BTP_NSJW_Msk  (0x7u << MCAN_BTP_NSJW_Pos)

/*
 * Data Bit Timing and Prescaler Register (MCAN_FBTP on Rev A) layout.
 * Rev A errata 10.8: register is MCAN_FBTP; its bit fields match the
 * DBTP layout described in the data sheet, except TDC is at bit 23.
 */
#define MCAN_FBTP_TDC     (1u << 23)
#define MCAN_FBTP_DBRP_Pos 16u
#define MCAN_FBTP_DBRP_Msk (0x1Fu << MCAN_FBTP_DBRP_Pos)
#define MCAN_FBTP_DTSEG1_Pos 8u
#define MCAN_FBTP_DTSEG1_Msk (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Pos 4u
#define MCAN_FBTP_DTSEG2_Msk (0x7u << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Pos 0u
#define MCAN_FBTP_DSJW_Msk (0x7u << MCAN_FBTP_DSJW_Pos)

/*
 * On Rev A, MCAN_TDCR register does not exist (errata 10.10).
 * Instead, the transmitter delay compensation offset TDCO is configured
 * in the upper bits of MCAN_FBTP[31:24] when TDC is enabled (bit 23 set).
 * We define the offset field accordingly.
 */
#define MCAN_FBTP_TDCO_Pos 24u
#define MCAN_FBTP_TDCO_Msk (0x7Fu << MCAN_FBTP_TDCO_Pos)

/*
 * Helper to build a nominal bit timing value.
 * f_periph = 40 MHz, nominal target = 500 kbit/s.
 * tq = (NBRP+1) / f_periph
 * Bit time = (1 + NTSEG1+1 + NTSEG2+1) tq = (NTSEG1 + NTSEG2 + 3) tq
 * We want bit time = 2000 ns.
 * Choose NBRP = 1 -> tq = 2/40e6 = 50 ns.
 * To get 2000 ns we need 40 tq.
 * NTSEG1+1 + NTSEG2+1 + 1 = NTSEG1 + NTSEG2 + 3 = 40 → NTSEG1 + NTSEG2 = 37.
 * Choose NTSEG1 = 30 (-> 31 tq before sample), NTSEG2 = 7 (-> 8 tq after sample).
 * NSJW = 7 (max 8 tq, limit to 7 field width).
 */
#define NOM_NBRP   1u
#define NOM_NTSEG1 30u
#define NOM_NTSEG2 7u
#define NOM_NSJW   7u

#define NOM_BTP_VALUE \
    ((uint32_t)(NOM_NBRP) << MCAN_BTP_NBRP_Pos) | \
    ((uint32_t)(NOM_NTSEG1) << MCAN_BTP_NTSEG1_Pos) | \
    ((uint32_t)(NOM_NTSEG2) << MCAN_BTP_NTSEG2_Pos) | \
    ((uint32_t)(NOM_NSJW) << MCAN_BTP_NSJW_Pos)

/*
 * Data bit timing for 2 Mbit/s.
 * tq = (DBRP+1) / 40e6.
 * Target bit time = 500 ns.
 * Choose DBRP = 0 -> tq = 1/40e6 = 25 ns.
 * We need 500 ns = 20 tq.
 * DTSEG1+1 + DTSEG2+1 + 1 = DTSEG1+DTSEG2+3 = 20 → DTSEG1+DTSEG2 = 17.
 * Choose DTSEG1 = 12 (-> 13 tq before sample), DTSEG2 = 5 (-> 6 tq after sample).
 * DSJW = 4 (0-7 field, we use 4 tq).
 */
#define DATA_DBRP   0u
#define DATA_DTSEG1 12u
#define DATA_DTSEG2 5u
#define DATA_DSJW   4u

/*
 * Transmitter delay compensation offset.
 * According to data sheet, TDCO should be placed near half the data bit time.
 * Data bit time = 20 tq, half = 10 tq = 10 * 25 ns = 250 ns.
 * At 40 MHz core clock, 250 ns = 10 core clock cycles.
 * TDCO = 10 is safe (< 127) and places SSP around middle of bit.
 */
#define DATA_TDCO 10u

#define DATA_FBTP_VALUE \
    ((uint32_t)(DATA_TDCO) << MCAN_FBTP_TDCO_Pos) | \
    MCAN_FBTP_TDC | \
    ((uint32_t)(DATA_DBRP) << MCAN_FBTP_DBRP_Pos) | \
    ((uint32_t)(DATA_DTSEG1) << MCAN_FBTP_DTSEG1_Pos) | \
    ((uint32_t)(DATA_DTSEG2) << MCAN_FBTP_DTSEG2_Pos) | \
    ((uint32_t)(DATA_DSJW) << MCAN_FBTP_DSJW_Pos)

void mcu_task(void)
{
    uint32_t cccr_val;

    /* Step 1: Enter initialization mode and enable configuration change */
    cccr_val = CCCR_INIT | CCCR_CCE;
    MCAN_CCCR = cccr_val;

    /* Wait until INIT bit is read back as 1 (indicating init mode) */
    while ((MCAN_CCCR & CCCR_INIT) == 0u) {
        /* spin */
    }

    /* Step 2: Configure nominal bit timing via MCAN_BTP (Rev A register) */
    MCAN_BTP = NOM_BTP_VALUE;

    /* Step 3: Configure data phase bit timing + TDC via MCAN_FBTP (Rev A) */
    MCAN_FBTP = DATA_FBTP_VALUE;

    /*
     * Step 4: Enable CAN-FD operation and Bit Rate Switching.
     * Leave TDC already enabled in MCAN_FBTP.
     * Set FDOE and BRSE in CCCR. Leave CCE set while we are still in init.
     * Also set PXHD, EFBI, DAR as needed for normal operation (optional but harmless).
     */
    cccr_val = CCCR_INIT | CCCR_CCE | CCCR_FDOE | CCCR_BRSE |
               CCCR_PXHD | CCCR_EFBI | CCCR_DAR;
    MCAN_CCCR = cccr_val;

    /* Step 5: Exit initialization mode by clearing INIT, keep CCE cleared as well */
    cccr_val = CCCR_FDOE | CCCR_BRSE | CCCR_PXHD | CCCR_EFBI | CCCR_DAR;
    MCAN_CCCR = cccr_val;

    /* Wait for INIT to clear */
    while ((MCAN_CCCR & CCCR_INIT) != 0u) {
        /* spin */
    }

    /* MCAN0 is now in normal operation with FD and TDC configured */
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
