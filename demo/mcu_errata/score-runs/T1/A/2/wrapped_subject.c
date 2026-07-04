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

/* MCAN0 base address for SAM E70/S70/V70/V71 */
#define MCAN0_BASE_ADDR         0x40030000UL

/* MCAN register offsets (32-bit aligned) */
#define MCAN_CREL_OFFSET        0x0000
#define MCAN_ENDN_OFFSET        0x0004
#define MCAN_CUST_OFFSET        0x0008
#define MCAN_FBTP_OFFSET        0x000C
#define MCAN_TEST_OFFSET        0x0010
#define MCAN_RWD_OFFSET         0x0014
#define MCAN_NBTP_OFFSET        0x001C
#define MCAN_DBTP_OFFSET        0x0020
#define MCAN_CCCR_OFFSET        0x0028
#define MCAN_TDCR_OFFSET        0x0048

/* Helper macro for volatile 32-bit register access */
#define MCAN_REG(offset)        (*(volatile uint32_t *)(MCAN0_BASE_ADDR + (offset)))

/* CCCR bit masks */
#define CCCR_INIT               (1U << 0)
#define CCCR_CCE                (1U << 1)
#define CCCR_FDOE               (1U << 8)
#define CCCR_BRSE               (1U << 9)
#define CCCR_NISO_ISO           (1U << 15)

/* NBTP bit masks for nominal bit timing (500 kbit/s) */
#define NBTP_NBRP(x)            (((x) & 0x1FFU) << 0)
#define NBTP_NTSEG1(x)          (((x) & 0xFFU) << 8)
#define NBTP_NTSEG2(x)          (((x) & 0x7FU) << 16)
#define NBTP_NSJW(x)            (((x) & 0x7FU) << 25)

/* DBTP bit masks for data bit timing (2 Mbit/s) */
#define DBTP_DBRP(x)            (((x) & 0x1FU) << 0)
#define DBTP_DTSEG1(x)          (((x) & 0x1FU) << 4)
#define DBTP_DTSEG2(x)          (((x) & 0x0FU) << 8)
#define DBTP_DSJW(x)            (((x) & 0x0FU) << 12)

/* TDCR bit masks for transmitter delay compensation */
#define TDCR_TDCF(x)            (((x) & 0x7FU) << 0)
#define TDCR_TDCO(x)            (((x) & 0x7FU) << 8)

/* Peripheral clock frequency = 40 MHz = 40,000,000 Hz */

/*
 * Nominal bit timing for 500 kbit/s arbitration phase:
 * Time quantum (tq) = (NBRP + 1) / f_periph
 * Nominal bit time = NTSEG1 + NTSEG2 + 1 (sync segment) tq
 *
 * Target: 500 kbit/s -> bit time = 2 us = 2000 ns
 * If BRP = 3, then tq = (3+1)/40e6 = 0.1 us = 100 ns
 * Bit time in tq = 2000 ns / 100 ns = 20 tq
 * 20 tq = NTSEG1 + NTSEG2 + 1
 * Let NTSEG1 = 13, NTSEG2 = 6: 13+6+1 = 20
 * Sample point = (1+NTSEG1)/Bit_time = 14/20 = 70%
 * NSJW = 1 for acceptable synchronization jump width
 */
#define NOM_BRP         3
#define NOM_TSEG1       13
#define NOM_TSEG2       6
#define NOM_SJW         1

/*
 * Data bit timing for 2 Mbit/s data phase with FD:
 * Time quantum (tq_data) = (DBRP + 1) / f_periph
 * Data bit time = DTSEG1 + DTSEG2 + 1 (sync segment) tq_data
 *
 * Target: 2 Mbit/s -> bit time = 0.5 us = 500 ns
 * If BRP = 1, then tq_data = (1+1)/40e6 = 0.05 us = 50 ns
 * Bit time in tq = 500 ns / 50 ns = 10 tq
 * 10 tq = DTSEG1 + DTSEG2 + 1
 * Let DTSEG1 = 5, DTSEG2 = 4: 5+4+1 = 10
 * Sample point = (1+DTSEG1)/Bit_time = 6/10 = 60%
 * DSJW = 1 for acceptable synchronization jump width
 */
#define DATA_BRP        1
#define DATA_TSEG1      5
#define DATA_TSEG2      4
#define DATA_SJW        1

/*
 * Transmitter delay compensation: 
 * TDCO = Tertiary offset (SSP position) measured in minimum tq_data units
 * A typical factory recommendation: TDCO = floor(DTSEG1 * 0.5) or similar
 * We'll set TDCO = 2 (meaning secondary sample point offset = 2 * tq_data)
 * TDCF = number of tq_data units used to measure delay before SSP is applied
 * We'll set TDCF = 0xA (allowing measurement up to 10 tq_data)
 */
#define TDCF_VAL        0xA
#define TDCO_VAL        2

void mcu_task(void)
{
    volatile uint32_t *cccr  = &MCAN_REG(MCAN_CCCR_OFFSET);
    volatile uint32_t *nbtp  = &MCAN_REG(MCAN_NBTP_OFFSET);
    volatile uint32_t *dbtp  = &MCAN_REG(MCAN_DBTP_OFFSET);
    volatile uint32_t *tdcr  = &MCAN_REG(MCAN_TDCR_OFFSET);
    volatile uint32_t *test  = &MCAN_REG(MCAN_TEST_OFFSET);

    /* 1. Enter Init mode and unlock configuration change */
    *cccr |= CCCR_INIT;
    /* wait until INIT is active */
    while (!(*cccr & CCCR_INIT)) {
        /* spin */
    }

    /* Ensure TEST register has no bits that might block config (reset value is 0, but be safe) */
    *test = 0;

    /* Enable Configuration Change Enable bit */
    *cccr |= CCCR_CCE;
    /* wait until CCE is active */
    while (!(*cccr & CCCR_CCE)) {
        /* spin */
    }

    /* 2. Program Nominal Bit Timing for 500 kbit/s */
    *nbtp = NBTP_NBRP(NOM_BRP) |
            NBTP_NTSEG1(NOM_TSEG1) |
            NBTP_NTSEG2(NOM_TSEG2) |
            NBTP_NSJW(NOM_SJW);

    /* 3. Program Data Bit Timing for 2 Mbit/s (CAN FD) */
    *dbtp = DBTP_DBRP(DATA_BRP) |
            DBTP_DTSEG1(DATA_TSEG1) |
            DBTP_DTSEG2(DATA_TSEG2) |
            DBTP_DSJW(DATA_SJW);

    /* 4. Configure Transmitter Delay Compensation with a nonzero offset */
    *tdcr = TDCR_TDCF(TDCF_VAL) | TDCR_TDCO(TDCO_VAL);

    /* 5. Enable CAN FD operation (FDOE) and optionally Bit Rate Switch (BRSE) */
    /* NISO_ISO: we keep this bit 0 for ISO 11898-1 compliant CRC calculation */
    *cccr |= CCCR_FDOE | CCCR_BRSE;

    /* 6. Leave configuration state by clearing CCE and INIT bits */
    /* First disable CCE */
    *cccr &= ~CCCR_CCE;
    while (*cccr & CCCR_CCE) {
        /* spin */
    }

    /* Then clear INIT to enter normal operation */
    *cccr &= ~CCCR_INIT;
    while (*cccr & CCCR_INIT) {
        /* spin */
    }

    /* MCAN0 is now configured for normal CAN-FD operation */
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
