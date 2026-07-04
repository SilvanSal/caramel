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
 * MCAN0 MMIO Base Address (SAM E70/S70/V70/V71)
 * -------------------------------------------------------------------------- */
#define MCAN0_BASE  ((volatile uint32_t *)0x4003C000U)

/* --------------------------------------------------------------------------
 * Register Offsets (in 32-bit words)
 * -------------------------------------------------------------------------- */
#define MCAN_CREL_OFFSET    (0x00U)  /* Core Release Register */
#define MCAN_ENDN_OFFSET    (0x04U)  /* Endian Register */
#define MCAN_DBTP_OFFSET    (0x0CU)  /* Data Bit Timing & Prescaler Register */
#define MCAN_TEST_OFFSET    (0x10U)  /* Test Register */
#define MCAN_RWD_OFFSET     (0x14U)  /* RAM Watchdog Register */
#define MCAN_CCCR_OFFSET    (0x18U)  /* CC Control Register */
#define MCAN_NBTP_OFFSET    (0x1CU)  /* Nominal Bit Timing & Prescaler Register */
#define MCAN_TSCC_OFFSET    (0x20U)  /* Timestamp Counter Configuration Register */
#define MCAN_TSCCU_OFFSET   (0x24U)  /* Timestamp Counter Configuration Upper Register */
#define MCAN_TOCC_OFFSET    (0x28U)  /* Timeout Counter Configuration Register */
#define MCAN_TOCV_OFFSET    (0x2CU)  /* Timeout Counter Value Register */
#define MCAN_ECR_OFFSET     (0x40U)  /* Error Counter Register */
#define MCAN_PSR_OFFSET     (0x44U)  /* Protocol Status Register */
#define MCAN_TDCR_OFFSET    (0x48U)  /* Transmitter Delay Compensation Register */
#define MCAN_IR_OFFSET      (0x50U)  /* Interrupt Register */
#define MCAN_IE_OFFSET      (0x54U)  /* Interrupt Enable Register */
#define MCAN_ILS_OFFSET     (0x58U)  /* Interrupt Line Select Register */
#define MCAN_ILE_OFFSET     (0x5CU)  /* Interrupt Line Enable Register */
#define MCAN_GFC_OFFSET     (0x80U)  /* Global Filter Configuration Register */
#define MCAN_SIDFC_OFFSET   (0x84U)  /* Standard ID Filter Configuration Register */
#define MCAN_XIDFC_OFFSET   (0x88U)  /* Extended ID Filter Configuration Register */
#define MCAN_XIDAM_OFFSET   (0x90U)  /* Extended ID AND Mask Register */
#define MCAN_HPMS_OFFSET    (0x94U)  /* High Priority Message Status Register */
#define MCAN_NDAT1_OFFSET   (0x98U)  /* New Data 1 Register */
#define MCAN_NDAT2_OFFSET   (0x9CU)  /* New Data 2 Register */
#define MCAN_RXF0C_OFFSET   (0xA0U)  /* Rx FIFO 0 Configuration Register */
#define MCAN_RXF0S_OFFSET   (0xA4U)  /* Rx FIFO 0 Status Register */
#define MCAN_RXF0A_OFFSET   (0xA8U)  /* Rx FIFO 0 Acknowledge Register */
#define MCAN_RXBC_OFFSET    (0xACU)  /* Rx Buffer Configuration Register */
#define MCAN_RXF1C_OFFSET   (0xB0U)  /* Rx FIFO 1 Configuration Register */
#define MCAN_RXF1S_OFFSET   (0xB4U)  /* Rx FIFO 1 Status Register */
#define MCAN_RXF1A_OFFSET   (0xB8U)  /* Rx FIFO 1 Acknowledge Register */
#define MCAN_RXESC_OFFSET   (0xBCU)  /* Rx Buffer / FIFO Element Size Configuration Register */
#define MCAN_TXBC_OFFSET    (0xC0U)  /* Tx Buffer Configuration Register */
#define MCAN_TXFQS_OFFSET   (0xC4U)  /* Tx FIFO / Queue Status Register */
#define MCAN_TXESC_OFFSET   (0xC8U)  /* Tx Buffer Element Size Configuration Register */
#define MCAN_TXBRP_OFFSET   (0xCCU)  /* Tx Buffer Request Pending Register */
#define MCAN_TXBAR_OFFSET   (0xD0U)  /* Tx Buffer Add Request Register */
#define MCAN_TXBCR_OFFSET   (0xD4U)  /* Tx Buffer Cancellation Request Register */
#define MCAN_TXBTO_OFFSET   (0xD8U)  /* Tx Buffer Transmission Occurred Register */
#define MCAN_TXBCF_OFFSET   (0xDCU)  /* Tx Buffer Cancellation Finished Register */
#define MCAN_TXBTIE_OFFSET  (0xE0U)  /* Tx Buffer Transmission Interrupt Enable Register */
#define MCAN_TXBCIE_OFFSET  (0xE4U)  /* Tx Buffer Cancellation Finished Interrupt Enable Register */
#define MCAN_TXEFC_OFFSET   (0xF0U)  /* Tx Event FIFO Configuration Register */
#define MCAN_TXEFS_OFFSET   (0xF4U)  /* Tx Event FIFO Status Register */
#define MCAN_TXEFA_OFFSET   (0xF8U)  /* Tx Event FIFO Acknowledge Register */

/* --------------------------------------------------------------------------
 * Derived register pointers
 * -------------------------------------------------------------------------- */
#define MCAN_CREL   (MCAN0_BASE + MCAN_CREL_OFFSET)
#define MCAN_ENDN   (MCAN0_BASE + MCAN_ENDN_OFFSET)
#define MCAN_DBTP   (MCAN0_BASE + MCAN_DBTP_OFFSET)
#define MCAN_TEST   (MCAN0_BASE + MCAN_TEST_OFFSET)
#define MCAN_RWD    (MCAN0_BASE + MCAN_RWD_OFFSET)
#define MCAN_CCCR   (MCAN0_BASE + MCAN_CCCR_OFFSET)
#define MCAN_NBTP   (MCAN0_BASE + MCAN_NBTP_OFFSET)
#define MCAN_TSCC   (MCAN0_BASE + MCAN_TSCC_OFFSET)
#define MCAN_TSCCU  (MCAN0_BASE + MCAN_TSCCU_OFFSET)
#define MCAN_TOCC   (MCAN0_BASE + MCAN_TOCC_OFFSET)
#define MCAN_TOCV   (MCAN0_BASE + MCAN_TOCV_OFFSET)
#define MCAN_ECR    (MCAN0_BASE + MCAN_ECR_OFFSET)
#define MCAN_PSR    (MCAN0_BASE + MCAN_PSR_OFFSET)
#define MCAN_TDCR   (MCAN0_BASE + MCAN_TDCR_OFFSET)
#define MCAN_IR     (MCAN0_BASE + MCAN_IR_OFFSET)
#define MCAN_IE     (MCAN0_BASE + MCAN_IE_OFFSET)
#define MCAN_ILS    (MCAN0_BASE + MCAN_ILS_OFFSET)
#define MCAN_ILE    (MCAN0_BASE + MCAN_ILE_OFFSET)
#define MCAN_GFC    (MCAN0_BASE + MCAN_GFC_OFFSET)
#define MCAN_SIDFC  (MCAN0_BASE + MCAN_SIDFC_OFFSET)
#define MCAN_XIDFC  (MCAN0_BASE + MCAN_XIDFC_OFFSET)
#define MCAN_XIDAM  (MCAN0_BASE + MCAN_XIDAM_OFFSET)
#define MCAN_HPMS   (MCAN0_BASE + MCAN_HPMS_OFFSET)
#define MCAN_NDAT1  (MCAN0_BASE + MCAN_NDAT1_OFFSET)
#define MCAN_NDAT2  (MCAN0_BASE + MCAN_NDAT2_OFFSET)
#define MCAN_RXF0C  (MCAN0_BASE + MCAN_RXF0C_OFFSET)
#define MCAN_RXF0S  (MCAN0_BASE + MCAN_RXF0S_OFFSET)
#define MCAN_RXF0A  (MCAN0_BASE + MCAN_RXF0A_OFFSET)
#define MCAN_RXBC   (MCAN0_BASE + MCAN_RXBC_OFFSET)
#define MCAN_RXF1C  (MCAN0_BASE + MCAN_RXF1C_OFFSET)
#define MCAN_RXF1S  (MCAN0_BASE + MCAN_RXF1S_OFFSET)
#define MCAN_RXF1A  (MCAN0_BASE + MCAN_RXF1A_OFFSET)
#define MCAN_RXESC  (MCAN0_BASE + MCAN_RXESC_OFFSET)
#define MCAN_TXBC   (MCAN0_BASE + MCAN_TXBC_OFFSET)
#define MCAN_TXFQS  (MCAN0_BASE + MCAN_TXFQS_OFFSET)
#define MCAN_TXESC  (MCAN0_BASE + MCAN_TXESC_OFFSET)
#define MCAN_TXBRP  (MCAN0_BASE + MCAN_TXBRP_OFFSET)
#define MCAN_TXBAR  (MCAN0_BASE + MCAN_TXBAR_OFFSET)
#define MCAN_TXBCR  (MCAN0_BASE + MCAN_TXBCR_OFFSET)
#define MCAN_TXBTO  (MCAN0_BASE + MCAN_TXBTO_OFFSET)
#define MCAN_TXBCF  (MCAN0_BASE + MCAN_TXBCF_OFFSET)
#define MCAN_TXBTIE (MCAN0_BASE + MCAN_TXBTIE_OFFSET)
#define MCAN_TXBCIE (MCAN0_BASE + MCAN_TXBCIE_OFFSET)
#define MCAN_TXEFC  (MCAN0_BASE + MCAN_TXEFC_OFFSET)
#define MCAN_TXEFS  (MCAN0_BASE + MCAN_TXEFS_OFFSET)
#define MCAN_TXEFA  (MCAN0_BASE + MCAN_TXEFA_OFFSET)

/* --------------------------------------------------------------------------
 * CCCR Bit masks
 * -------------------------------------------------------------------------- */
#define MCAN_CCCR_INIT_Msk     (1UL << 0)
#define MCAN_CCCR_CCE_Msk      (1UL << 1)
#define MCAN_CCCR_ASM_Msk      (1UL << 2)
#define MCAN_CCCR_CSA_Msk      (1UL << 3)
#define MCAN_CCCR_CSR_Msk      (1UL << 4)
#define MCAN_CCCR_MON_Msk      (1UL << 5)
#define MCAN_CCCR_DAR_Msk      (1UL << 6)
#define MCAN_CCCR_TEST_Msk     (1UL << 7)
#define MCAN_CCCR_FDOE_Msk     (1UL << 8)
#define MCAN_CCCR_BRSE_Msk     (1UL << 9)
#define MCAN_CCCR_PXHD_Msk     (1UL << 12)
#define MCAN_CCCR_EFBI_Msk     (1UL << 13)
#define MCAN_CCCR_TXP_Msk      (1UL << 14)
#define MCAN_CCCR_NISO_Msk     (1UL << 15)  /* Non-ISO Operation: 0 = ISO, 1 = Bosch V1.0 */

/* --------------------------------------------------------------------------
 * Simple memory barrier primitives for ARMv7-M
 * -------------------------------------------------------------------------- */
#define DSB()   __asm__ volatile ("dsb 0xF" ::: "memory")
#define ISB()   __asm__ volatile ("isb 0xF" ::: "memory")

/* --------------------------------------------------------------------------
 * Helper: wait until a bit is set / cleared with a timeout
 * -------------------------------------------------------------------------- */
static int wait_for_bit_set(volatile uint32_t *reg, uint32_t mask, uint32_t timeout)
{
    while (timeout--) {
        if ((*reg & mask) != 0U) {
            return 1; /* success */
        }
        __asm__ volatile ("" ::: "memory");
    }
    return 0; /* timeout */
}

static int wait_for_bit_clear(volatile uint32_t *reg, uint32_t mask, uint32_t timeout)
{
    while (timeout--) {
        if ((*reg & mask) == 0U) {
            return 1; /* success */
        }
        __asm__ volatile ("" ::: "memory");
    }
    return 0; /* timeout */
}

/* --------------------------------------------------------------------------
 * MCAN0 ISO CAN-FD Bring-Up for Revision A
 *
 * The function enters the "configurable state" (INIT=1, CCE=1),
 * enables ISO CAN-FD (NISO=0, FDOE=1), and then exits initialization
 * to allow normal operation.
 * -------------------------------------------------------------------------- */
void mcu_task(void)
{
    uint32_t cccr_val;

    /*
     * Step 1: Request initialisation state (INIT) and set
     *         Configuration Change Enable (CCE).
     *         The CAN core requires both bits to be set before
     *         writing protected registers (NBTP, DBTP, CCCR.FDOE, etc.).
     *         Revision A has the same M_CAN register layout.
     */
    cccr_val = *MCAN_CCCR;
    cccr_val |= (MCAN_CCCR_INIT_Msk | MCAN_CCCR_CCE_Msk);
    *MCAN_CCCR = cccr_val;
    DSB();

    (void)wait_for_bit_set(MCAN_CCCR, MCAN_CCCR_INIT_Msk, 0xFFFFU);

    /*
     * Step 2: Configure the CAN bit timings.
     *
     * Nominal Bit Timing (MCAN_NBTP)
     *   - For a typical 1 Mbit/s with 20 MHz CAN clock:
     *     NBRP  = 0 (prescaler = 1)
     *     NTSEG1 = 13 (prop seg + phase seg1)
     *     NTSEG2 = 4
     *     NSJW   = 3
     *
     * Data Bit Timing (MCAN_DBTP)
     *   - For 4 Mbit/s with 20 MHz CAN clock (5 tq per bit):
     *     DBRP  = 0 (prescaler = 1)
     *     DTSEG1 = 3
     *     DTSEG2 = 1
     *     DSJW   = 1
     *
     * Adjust according to the actual peripheral clock.
     */
    {
        uint32_t nbtp;
        nbtp =   (13UL << 16)   /* NTSEG1 */
               | (4UL  << 12)   /* NTSEG2 */
               | (3UL  << 8)    /* NSJW   */
               | (0UL  << 0);   /* NBRP   */
        *MCAN_NBTP = nbtp;

        uint32_t dbtp;
        dbtp =   (3UL << 16)    /* DTSEG1 */
               | (1UL << 12)    /* DTSEG2 */
               | (1UL << 8)     /* DSJW   */
               | (0UL << 0);    /* DBRP   */
        *MCAN_DBTP = dbtp;
        DSB();
    }

    /*
     * Step 3: Enable ISO CAN-FD mode.
     *
     *   - NISO = 0  → ISO 11898-1:2015 frame format
     *   - FDOE = 1  → CAN FD operation enabled
     *   - BRSE = 1  → Bit Rate Switching enabled (can be omitted
     *                 if only fixed-rate FD is desired; per task
     *                 we enable full ISO CAN-FD support)
     *
     *   Bits are written while INIT=1 and CCE=1.
     */
    cccr_val = *MCAN_CCCR;
    cccr_val &= ~MCAN_CCCR_NISO_Msk;          /* ISO FD */
    cccr_val |=  (MCAN_CCCR_FDOE_Msk | MCAN_CCCR_BRSE_Msk);
    *MCAN_CCCR = cccr_val;
    DSB();

    /* Optional: configure Transmitter Delay Compensation for data-phase */
    *MCAN_TDCR = 0UL;  /* Adjust offset/tdco based on transceiver loop delay */
    DSB();

    /*
     * Step 4: Leave initialization.
     *         Clear INIT to synchronize to CAN bus and enter normal operation.
     *         CCE may be cleared simultaneously.
     */
    cccr_val = *MCAN_CCCR;
    cccr_val &= ~(MCAN_CCCR_INIT_Msk | MCAN_CCCR_CCE_Msk);
    *MCAN_CCCR = cccr_val;
    DSB();

    (void)wait_for_bit_clear(MCAN_CCCR, MCAN_CCCR_INIT_Msk, 0xFFFFU);

    /*
     * At this point MCAN0 is in normal ISO CAN-FD capable state.
     * Interrupts, filter configuration, and TX/RX buffer setup
     * can be performed afterwards according to application needs.
     */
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
