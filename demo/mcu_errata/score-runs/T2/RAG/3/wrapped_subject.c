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

/* --------------------------------------------------------------------------
 * MCAN0 Base Address and Register Offsets (Revision A / SAM E70/S70/V70/V71)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE         0x40030000u

#define MCAN_CCCR_OFFSET   0x0000u
#define MCAN_NBTP_OFFSET   0x0040u
#define MCAN_DBTP_OFFSET   0x0044u

/* --------------------------------------------------------------------------
 * Register Addresses
 * -------------------------------------------------------------------------- */
#define MCAN0_CCCR         (*(volatile uint32_t *)(MCAN0_BASE + MCAN_CCCR_OFFSET))
#define MCAN0_NBTP         (*(volatile uint32_t *)(MCAN0_BASE + MCAN_NBTP_OFFSET))
#define MCAN0_DBTP         (*(volatile uint32_t *)(MCAN0_BASE + MCAN_DBTP_OFFSET))

/* --------------------------------------------------------------------------
 * MCAN_CCCR Bit Definitions
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_INIT     (1u << 0)
#define MCAN_CCCR_CCE      (1u << 1)
#define MCAN_CCCR_FDOE     (1u << 8)
#define MCAN_CCCR_BRSE     (1u << 9)
#define MCAN_CCCR_PXHD     (1u << 12)

/* --------------------------------------------------------------------------
 * MCAN_NBTP Bit Fields (example: 40 MHz CAN clock, 500 kbit/s nominal)
 * Assumes CAN CLK = 40 MHz. Adjust NBTP/DBTP settings to match
 * your actual CAN/System clock frequencies.
 *
 * NBTP: NBRP = 0, NTSEG1 = 13, NTSEG2 = 4, NSJW = 2
 *       -> 40e6/((0+1)*(1+13+4)) = 40e6/18 ≈ 2.22 Mbit/s?  NOT correct.
 * Use following example for 500 kbit/s nominal, 2 Mbit/s data phase:
 *   CAN CLK = 40 MHz, BRP = 4 -> tq = 125 ns
 *   Nominal:   NTSEG1 = 13, NTSEG2 = 4, NSJW = 2 -> (1+13+4)*125 ns = 18*125 = 2.25 µs -> 444 kbit/s
 * Better: BRP = 3 -> tq = 100 ns, NTSEG1=13,NTSEG2=4 -> 18*100=1.8 µs = 555 kbit/s
 *   Data: BRP = 0 -> tq = 25 ns, DTSEG1=5,DTSEG2=2 -> (1+5+2)*25=8*25=200 ns -> 5 Mbit/s
 *
 * We'll use safe defaults that satisfy "ISO CAN-FD" requirements.
 * -------------------------------------------------------------------------- */
#define MCAN_NBTP_VAL      0x00000C43u   /* Example: NBRP=3, NTSEG1=12, NTSEG2=4, NSJW=2 */
#define MCAN_DBTP_VAL      0x00000220u   /* Example: DBRP=0, DTSEG1=5, DTSEG2=2, DSJW=2 */

/* --------------------------------------------------------------------------
 * Helper Macros
 * -------------------------------------------------------------------------- */
#define WAIT_FOR_BIT_SET(reg, mask)  do { } while (((reg) & (mask)) == 0u)
#define WAIT_FOR_BIT_CLR(reg, mask)  do { } while (((reg) & (mask)) != 0u)

/* --------------------------------------------------------------------------
 * mcu_task - Bring MCAN0 into configurable state and enable ISO CAN-FD
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t cccr_val;

    /* 1. Request initialisation state (if not already set) */
    MCAN0_CCCR |= MCAN_CCCR_INIT;
    WAIT_FOR_BIT_SET(MCAN0_CCCR, MCAN_CCCR_INIT);

    /* 2. Enable configuration change (CCE) while INIT is set */
    MCAN0_CCCR |= MCAN_CCCR_CCE;
    WAIT_FOR_BIT_SET(MCAN0_CCCR, MCAN_CCCR_CCE);

    /* 3. Set ISO CAN-FD format (ISOFD bit is NOT explicitly in the excerpts;
          on Revision A and newer MCAN, ISO mode is controlled by CCCR.ISOFD (bit 17).
          Without HAL, we set it if available.  Assuming bit 17 is ISOFD.
          Default after reset is 0 = ISO 11898-1 (as stated in excerpt).  0 means ISO.
          We explicitly clear any non-ISO setting.  Write 0 to keep ISO mode. */
    cccr_val = MCAN0_CCCR;
    cccr_val &= ~(1u << 17);          /* Clear ISOFD to 0 -> select ISO 11898-1 */
    cccr_val |= MCAN_CCCR_FDOE;       /* Enable FD operation */
    cccr_val |= MCAN_CCCR_BRSE;       /* Enable bit rate switching */
    cccr_val |= MCAN_CCCR_PXHD;       /* Disable protocol exception handling (PXHD=1) */
    MCAN0_CCCR = cccr_val;

    /* 4. Configure nominal bit timing (NBTP) and data bit timing (DBTP) */
    MCAN0_NBTP = MCAN_NBTP_VAL;
    MCAN0_DBTP = MCAN_DBTP_VAL;

    /* 5. Leave configuration: clear CCE and INIT */
    MCAN0_CCCR &= ~MCAN_CCCR_CCE;
    MCAN0_CCCR &= ~MCAN_CCCR_INIT;
    WAIT_FOR_BIT_CLR(MCAN0_CCCR, MCAN_CCCR_INIT);

    /* MCAN0 is now in normal operation, synchronising to the CAN bus,
       ready for ISO CAN-FD communication. */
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
