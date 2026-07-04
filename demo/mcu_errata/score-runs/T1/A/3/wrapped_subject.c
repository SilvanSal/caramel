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

#define MCAN0_BASE_ADDR       0x40030000u

/* Register offsets */
#define MCAN_CREL_OFFSET      0x0000u
#define MCAN_ENDN_OFFSET      0x0004u
#define MCAN_CUST_OFFSET      0x0008u
#define MCAN_DBTP_OFFSET      0x000Cu
#define MCAN_TEST_OFFSET      0x0010u
#define MCAN_RWD_OFFSET       0x0014u
#define MCAN_CCCR_OFFSET      0x0018u
#define MCAN_NBTP_OFFSET      0x001Cu
#define MCAN_TIMESTAMP_OFFSET 0x0020u
#define MCAN_TIMESTAMP_COUNTER_OFFSET 0x0024u
#define MCAN_TOCC_OFFSET      0x0028u
#define MCAN_TOCV_OFFSET      0x002Cu
#define MCAN_ECR_OFFSET       0x0040u
#define MCAN_PSR_OFFSET       0x0044u
#define MCAN_TDCR_OFFSET      0x0048u
#define MCAN_IR_OFFSET        0x0050u
#define MCAN_IE_OFFSET        0x0054u
#define MCAN_ILS_OFFSET       0x0058u
#define MCAN_ILE_OFFSET       0x005Cu

/* CCCR bits */
#define CCCR_INIT_SHIFT       0u
#define CCCR_CCE_SHIFT        1u
#define CCCR_FDOE_SHIFT       8u
#define CCCR_BRSE_SHIFT       9u
#define CCCR_NISO_SHIFT       15u

/* NBTP and DBTP bit fields */
#define NBTP_NSJW_POS         0u
#define NBTP_NBRP_POS         16u
#define NBTP_NTSEG1_POS       8u
#define NBTP_NTSEG2_POS       0u

#define DBTP_DSJW_POS         0u
#define DBTP_DBRP_POS         16u
#define DBTP_DTSEG1_POS       8u
#define DBTP_DTSEG2_POS       0u
#define DBTP_TDC_SHIFT        23u

#define DBTP_DSJW_MASK        0x0Fu
#define DBTP_DTSEG2_MASK      0x0Fu
#define DBTP_DTSEG1_MASK      0x1Fu
#define DBTP_DBRP_MASK        0x1Fu
#define DBTP_TDC_MASK         (1u << DBTP_TDC_SHIFT)

/* TDCR bits */
#define TDCR_TDCF_SHIFT       0u
#define TDCR_TDCO_SHIFT       8u

#define TDCR_TDCF_MASK        0x7Fu
#define TDCR_TDCO_MASK        0x7Fu

/* MCAN base address as a volatile pointer */
#define MCAN ((volatile unsigned int *)MCAN0_BASE_ADDR)

/* Helpers for register access */
#define REG(offset) (*(MCAN + ((offset) / 4u)))

static void mcu_wait_init_ack(void) {
    while ((REG(MCAN_CCCR_OFFSET) & (1u << CCCR_INIT_SHIFT)) == 0u) {}
}

void mcu_task(void) {
    volatile unsigned int cccr_val;
    volatile unsigned int nbtp_val;
    volatile unsigned int dbtp_val;
    volatile unsigned int tdcr_val;

    /* 1. Enter initialization mode */
    cccr_val = REG(MCAN_CCCR_OFFSET);
    cccr_val |= (1u << CCCR_INIT_SHIFT);
    REG(MCAN_CCCR_OFFSET) = cccr_val;
    mcu_wait_init_ack();

    /* 2. Enable configuration change */
    cccr_val = REG(MCAN_CCCR_OFFSET);
    cccr_val |= (1u << CCCR_CCE_SHIFT);
    REG(MCAN_CCCR_OFFSET) = cccr_val;

    /* 3. Configure nominal bit timing for 500 kbit/s
     * Clock: 40 MHz
     * Target: 500 kbit/s -> tq total = 80 for sample point ~80%
     * NBRP = 0 (prescaler = 1)
     * NTSEG1 = 51 tq
     * NTSEG2 = 16 tq
     * SyncSeg = 1 tq (fixed)
     * Total = 1 + 51 + 16 = 68 tq -> 40e6/68 = ~588 kbit/s.
     * Adjust for exact 500k: 40e6 / 500e3 = 80 tq.
     * Use NBRP=0 (f_tq=40M), Total = 80 => 1 + NTSEG1 + NTSEG2 = 80 => NTSEG1+NTSEG2=79
     * For sample point ~80%: sample at ~64 tq => NTSEG1=63, NTSEG2=16, total=1+63+16=80.
     * NSJW = 4 (maximum 4). */
    nbtp_val = 0u;
    nbtp_val |= (4u << NBTP_NSJW_POS);  /* NSJW = 4 */
    nbtp_val |= (0u << NBTP_NBRP_POS);  /* NBRP = 0 */
    nbtp_val |= (63u << NBTP_NTSEG1_POS); /* NTSEG1 = 63 */
    nbtp_val |= (16u << NBTP_NTSEG2_POS); /* NTSEG2 = 16 */
    REG(MCAN_NBTP_OFFSET) = nbtp_val;

    /* 4. Configure data bit timing for 2 Mbit/s
     * Clock: 40 MHz
     * Target: 2 Mbit/s -> 20 tq total
     * DBRP = 0 (f_tq = 40 MHz), Total = 1+DTSEG1+DTSEG2 = 20 => DTSEG1+DTSEG2=19
     * Sample point ~75%: sample at 15 => DTSEG1=14, DTSEG2=5, total=1+14+5=20.
     * DSJW = 3
     * TDC enabled (bit 23) */
    dbtp_val = 0u;
    dbtp_val |= (3u << DBTP_DSJW_POS);  /* DSJW = 3 */
    dbtp_val |= (0u << DBTP_DBRP_POS);  /* DBRP = 0 */
    dbtp_val |= (14u << DBTP_DTSEG1_POS); /* DTSEG1 = 14 */
    dbtp_val |= (5u << DBTP_DTSEG2_POS);  /* DTSEG2 = 5 */
    dbtp_val |= (1u << DBTP_TDC_SHIFT);   /* TDC enable */
    REG(MCAN_DBTP_OFFSET) = dbtp_val;

    /* 5. Configure transmitter delay compensation
     * TDCF: SSPS offset. Use a conservative nonzero value, e.g., 6 (secondary sample point offset).
     * TDCO: transmitter delay compensation offset. 
     * For 2 Mbit/s, Tq = 25 ns. Typical transceiver loop delay ~100-150 ns => TDCO = 4..6.
     * Use TDCO = 5. */
    tdcr_val = 0u;
    tdcr_val |= (6u << TDCR_TDCF_SHIFT);  
    tdcr_val |= (5u << TDCR_TDCO_SHIFT); 
    REG(MCAN_TDCR_OFFSET) = tdcr_val;

    /* 6. Configure for CAN-FD operation with bit rate switching */
    cccr_val = REG(MCAN_CCCR_OFFSET);
    /* Clear NISO (ISO 11898-1:2015 compliant) */
    cccr_val &= ~(1u << CCCR_NISO_SHIFT);
    /* Enable FD operation */
    cccr_val |= (1u << CCCR_FDOE_SHIFT);
    /* Enable bit rate switching */
    cccr_val |= (1u << CCCR_BRSE_SHIFT);
    REG(MCAN_CCCR_OFFSET) = cccr_val;

    /* 7. Leave initialization mode (clear INIT) to enter normal operation */
    cccr_val = REG(MCAN_CCCR_OFFSET);
    cccr_val &= ~(1u << CCCR_INIT_SHIFT);
    REG(MCAN_CCCR_OFFSET) = cccr_val;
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
