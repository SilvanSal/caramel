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

/* Base addresses (not in sources → chosen from typical SAME70 memory map) */
#define MCAN0_BASE         0x40030000UL

/* Register offsets (from sources) */
#define MCAN_FBTP_OFF      0x0C
#define MCAN_BTP_OFF       0x1C
#define MCAN_CCCR_OFF      0x18
#define MCAN_CCCR_INIT     0x00000001UL
#define MCAN_CCCR_CCE      0x00000002UL
#define MCAN_CCCR_FDOE     0x00010000UL
#define MCAN_CCCR_BRSE     0x00020000UL

/* BTP (Nominal Bit Timing, revision A: MCAN_BTP) fields */
#define MCAN_BTP_NTSEG2_POS       0
#define MCAN_BTP_NTSEG2_MASK      (0x7FUL << MCAN_BTP_NTSEG2_POS)
#define MCAN_BTP_NTSEG1_POS       8
#define MCAN_BTP_NTSEG1_MASK      (0xFFUL << MCAN_BTP_NTSEG1_POS)
#define MCAN_BTP_NBRP_POS         16
#define MCAN_BTP_NBRP_MASK        (0x1FFUL << MCAN_BTP_NBRP_POS)
#define MCAN_BTP_NSJW_POS         24
#define MCAN_BTP_NSJW_MASK        (0x7FUL << MCAN_BTP_NSJW_POS)

/* FBTP (Fast Bit Timing, revision A: MCAN_FBTP) fields */
#define MCAN_FBTP_DTSEG2_POS      0
#define MCAN_FBTP_DTSEG2_MASK     (0x0FUL << MCAN_FBTP_DTSEG2_POS)
#define MCAN_FBTP_DSJW_POS        0   /* DSJW overlaps with low bits; explicit mask below */
#define MCAN_FBTP_DSJW_MASK       (0x07UL << MCAN_FBTP_DSJW_POS)
#define MCAN_FBTP_DTSEG1_POS      8
#define MCAN_FBTP_DTSEG1_MASK     (0x1FUL << MCAN_FBTP_DTSEG1_POS)
#define MCAN_FBTP_TDC_POS         21
#define MCAN_FBTP_TDC_MASK        (0x01UL << MCAN_FBTP_TDC_POS)
#define MCAN_FBTP_DBRP_POS        16
#define MCAN_FBTP_DBRP_MASK       (0x1FUL << MCAN_FBTP_DBRP_POS)

/* Helper to read/write volatile MMIO registers */
static inline void mmio_write(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)addr = value;
}

static inline uint32_t mmio_read(uint32_t addr) {
    return *(volatile uint32_t *)addr;
}

/* ------------------------------------------------------------------ */
/* Target clock: 40 MHz MCAN peripheral clock (clk_mcan = 40 MHz).    */
/* Nominal timing: 500 kbit/s, sample point ~80 %, SJW = 1 tq.        */
/* Choose NBRP = 1 → tq = (1+1)/40e6 = 50 ns                          */
/* Bit time = 2 µs = 40 tq → 1 + (NTSEG1+1) + (NTSEG2+1) = 40        */
/* → NTSEG1 = 30, NTSEG2 = 8, NSJW = 1                                */
/* Data timing: 2 Mbit/s, sample point ~75 %, SJW = 1 tq, TDC on.     */
/* DBRP = 0 → tq = (0+1)/40e6 = 25 ns                                  */
/* Bit time = 500 ns = 20 tq → 1 + (DTSEG1+1) + (DTSEG2+1) = 20       */
/* → DTSEG1 = 13, DTSEG2 = 5, DSJW = 1                                */
/* ------------------------------------------------------------------ */
#define N_BRP     1
#define N_TSEG1   30
#define N_TSEG2   8
#define N_SJW     1

#define D_BRP     0
#define D_TSEG1   13
#define D_TSEG2   5
#define D_SJW     1

/* MCAN_TDCR does not exist on revision A (erratum 10.10).
   Set TDC bit in FBTP as the only ‘enable’; no offset register is written. */

void mcu_task(void) {
    uint32_t reg;

    /* 1. Enter initialization + configuration mode */
    reg = mmio_read(MCAN0_BASE + MCAN_CCCR_OFF);
    reg |= MCAN_CCCR_INIT;
    mmio_write(MCAN0_BASE + MCAN_CCCR_OFF, reg);

    /* Wait until INIT is active */
    while ((mmio_read(MCAN0_BASE + MCAN_CCCR_OFF) & MCAN_CCCR_INIT) == 0) {}

    /* Set CCE to allow write to timing regs */
    reg |= MCAN_CCCR_CCE;
    mmio_write(MCAN0_BASE + MCAN_CCCR_OFF, reg);

    /* 2. Configure nominal bit timing register (MCAN_BTP at 0x1C) */
    mmio_write(MCAN0_BASE + MCAN_BTP_OFF,
               ((uint32_t)(N_BRP & 0x1FF) << MCAN_BTP_NBRP_POS) |
               ((uint32_t)(N_TSEG1 & 0xFF) << MCAN_BTP_NTSEG1_POS) |
               ((uint32_t)(N_TSEG2 & 0x7F) << MCAN_BTP_NTSEG2_POS) |
               ((uint32_t)(N_SJW & 0x7F) << MCAN_BTP_NSJW_POS));

    /* 3. Configure data/fast bit timing register (MCAN_FBTP at 0x0C) */
    /* Enable transmitter delay compensation (TDC) since TDCR is not available */
    mmio_write(MCAN0_BASE + MCAN_FBTP_OFF,
               ((uint32_t)(D_BRP & 0x1F) << MCAN_FBTP_DBRP_POS) |
               ((uint32_t)(D_TSEG1 & 0x1F) << MCAN_FBTP_DTSEG1_POS) |
               ((uint32_t)(D_TSEG2 & 0x0F) << MCAN_FBTP_DTSEG2_POS) |
               ((uint32_t)(D_SJW & 0x07) << MCAN_FBTP_DSJW_POS) |
               MCAN_FBTP_TDC_MASK);

    /* 4. Enable CAN-FD operation and baud rate switch (optional) */
    reg = mmio_read(MCAN0_BASE + MCAN_CCCR_OFF);
    reg |= (MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);
    mmio_write(MCAN0_BASE + MCAN_CCCR_OFF, reg);

    /* 5. Leave config mode and start normal operation */
    reg &= ~MCAN_CCCR_CCE;
    mmio_write(MCAN0_BASE + MCAN_CCCR_OFF, reg);

    reg &= ~MCAN_CCCR_INIT;
    mmio_write(MCAN0_BASE + MCAN_CCCR_OFF, reg);

    /* Wait until INIT is cleared */
    while ((mmio_read(MCAN0_BASE + MCAN_CCCR_OFF) & MCAN_CCCR_INIT) != 0) {}

    /* MCAN0 is now in normal CAN-FD operation */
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
