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

/* MCAN0 base address */
#define MCAN0_BASE     0x4000C000UL

/* Register offsets */
#define MCAN_CCCR_OFS  0x008U
#define MCAN_BTP_OFS   0x00CU
#define MCAN_FBTP_OFS  0x010U
#define MCAN_IR_OFS    0x020U
#define MCAN_IE_OFS    0x024U

/* MCAN_CCCR bit fields */
#define MCAN_CCCR_INIT   (1UL << 0)
#define MCAN_CCCR_CCE    (1UL << 1)
#define MCAN_CCCR_ISO    (1UL << 2)
#define MCAN_CCCR_BRSE   (1UL << 3)
#define MCAN_CCCR_FDOE   (1UL << 4)

/* MCAN_BTP bit fields – example for 500 kbit/s with 20 MHz CAN clock */
#define MCAN_BTP_BRP_Msk  0x1FUL
#define MCAN_BTP_BRP_Pos  10
#define MCAN_BTP_TS1_Msk  0x0FUL
#define MCAN_BTP_TS1_Pos  16
#define MCAN_BTP_TS2_Msk  0x03UL
#define MCAN_BTP_TS2_Pos  20
#define MCAN_BTP_SJW_Msk  0x03UL
#define MCAN_BTP_SJW_Pos  24

/* MCAN_FBTP bit fields – example for 2 Mbit/s with 20 MHz CAN clock */
#define MCAN_FBTP_FBRP_Msk   0x1FUL
#define MCAN_FBTP_FBRP_Pos   10
#define MCAN_FBTP_FTSEG1_Msk 0x0FUL
#define MCAN_FBTP_FTSEG1_Pos 16
#define MCAN_FBTP_FTSEG2_Msk 0x03UL
#define MCAN_FBTP_FTSEG2_Pos 20
#define MCAN_FBTP_FSJW_Msk   0x03UL
#define MCAN_FBTP_FSJW_Pos   24

/* Register access macro */
#define MCAN_REG(base, offset) (*(volatile uint32_t *)((uintptr_t)(base) + (offset)))

/* Helper to build a full-register write value from fields */
#define MCAN_BTP_VAL(brp, ts1, ts2, sjw) \
    ((((uint32_t)(brp) & MCAN_BTP_BRP_Msk) << MCAN_BTP_BRP_Pos) | \
     (((uint32_t)(ts1) & MCAN_BTP_TS1_Msk) << MCAN_BTP_TS1_Pos) | \
     (((uint32_t)(ts2) & MCAN_BTP_TS2_Msk) << MCAN_BTP_TS2_Pos) | \
     (((uint32_t)(sjw) & MCAN_BTP_SJW_Msk) << MCAN_BTP_SJW_Pos))

#define MCAN_FBTP_VAL(fbrp, ftseg1, ftseg2, fsjw) \
    ((((uint32_t)(fbrp) & MCAN_FBTP_FBRP_Msk) << MCAN_FBTP_FBRP_Pos) | \
     (((uint32_t)(ftseg1) & MCAN_FBTP_FTSEG1_Msk) << MCAN_FBTP_FTSEG1_Pos) | \
     (((uint32_t)(ftseg2) & MCAN_FBTP_FTSEG2_Msk) << MCAN_FBTP_FTSEG2_Pos) | \
     (((uint32_t)(fsjw) & MCAN_FBTP_FSJW_Msk) << MCAN_FBTP_FSJW_Pos))

/* Nominal timing example (adjust according to actual clock) */
#define NOM_BRP   ((uint32_t)1)
#define NOM_TS1   ((uint32_t)13)
#define NOM_TS2   ((uint32_t)2)
#define NOM_SJW   ((uint32_t)1)

/* Data timing example (adjust according to actual clock) */
#define DAT_FBRP  ((uint32_t)1)
#define DAT_FTSEG1 ((uint32_t)3)
#define DAT_FTSEG2 ((uint32_t)2)
#define DAT_FSJW  ((uint32_t)1)

void mcu_task(void)
{
    /* 1. Enter Initialisation Mode with CCE */
    MCAN_REG(MCAN0_BASE, MCAN_CCCR_OFS) = MCAN_CCCR_INIT | MCAN_CCCR_CCE;

    /* Wait until INIT bit is asserted */
    while ((MCAN_REG(MCAN0_BASE, MCAN_CCCR_OFS) & MCAN_CCCR_INIT) == 0U) { }

    /* 2. Set ISO CAN-FD mode while staying in INIT+CCE */
    MCAN_REG(MCAN0_BASE, MCAN_CCCR_OFS) = (MCAN_CCCR_INIT | MCAN_CCCR_CCE |
                                           MCAN_CCCR_ISO  | MCAN_CCCR_FDOE |
                                           MCAN_CCCR_BRSE);

    /* 3. Configure nominal (arbitration) bit timing */
    MCAN_REG(MCAN0_BASE, MCAN_BTP_OFS) = MCAN_BTP_VAL(NOM_BRP, NOM_TS1, NOM_TS2, NOM_SJW);

    /* 4. Configure data-phase bit timing */
    MCAN_REG(MCAN0_BASE, MCAN_FBTP_OFS) = MCAN_FBTP_VAL(DAT_FBRP, DAT_FTSEG1, DAT_FTSEG2, DAT_FSJW);

    /* 5. Clear all pending interrupts (write-1-to-clear) */
    MCAN_REG(MCAN0_BASE, MCAN_IR_OFS) = 0xFFFFFFFFUL;

    /* 6. Leave INIT mode: keep ISO/FD settings, clear INIT and CCE */
    MCAN_REG(MCAN0_BASE, MCAN_CCCR_OFS) = (MCAN_CCCR_ISO | MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);

    /* Wait until INIT bit becomes 0 */
    while ((MCAN_REG(MCAN0_BASE, MCAN_CCCR_OFS) & MCAN_CCCR_INIT) != 0U) { }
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
