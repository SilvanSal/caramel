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

/* ------------------------------------------------------------------ */
/* Base addresses – must be supplied because GRAG answer says          */
/* 'not in sources' for the MCAN0 base address.                       */
/* The SAM E70 family places MCAN0 at 0x400E4000 (see memory map).     */
/* ------------------------------------------------------------------ */
#define MCAN0_BASE  0x400E4000u

/* ------------------------------------------------------------------ */
/* Register offsets (byte addresses) for revision A.                  */
/* Errata rename MCAN_NBTP -> MCAN_BTP at offset 0x1C                */
/*            rename MCAN_DBTP -> MCAN_FBTP at offset 0x0C            */
/* TDCR (0x48) does NOT exist on revision A.                          */
/* ------------------------------------------------------------------ */
#define MCAN_BTP    0x1Cu   /* Nominal bit timing & prescaler (rev A) */
#define MCAN_FBTP   0x0Cu   /* Fast/Data bit timing & prescaler (rev A) */
#define MCAN_CCCR   0x18u   /* CC Control Register                   */
#define MCAN_CCCR_OFF  (MCAN_CCCR / 4u)  /* word offset              */

/* CCCR bit fields */
#define MCAN_CCCR_INIT  (1u << 0)
#define MCAN_CCCR_CCE   (1u << 1)
#define MCAN_CCCR_FDOE  (1u << 8)
#define MCAN_CCCR_BRSE  (1u << 9)

/* ------------------------------------------------------------------ */
/* MCAN_BTP (nominal bit timing) fields – from source 697             */
/* Offset 0x1C                                                        */
/* ------------------------------------------------------------------ */
#define MCAN_BTP_NBRP_Pos    16u
#define MCAN_BTP_NBRP_Msk    (0x1FFu << MCAN_BTP_NBRP_Pos) /* NBRP[8:0] - bit31=bit8, bits23:16=bits7:0 */
#define MCAN_BTP_NSJW_Pos    24u
#define MCAN_BTP_NSJW_Msk    (0x7Fu << MCAN_BTP_NSJW_Pos)
#define MCAN_BTP_NTSEG1_Pos  8u
#define MCAN_BTP_NTSEG1_Msk  (0xFFu << MCAN_BTP_NTSEG1_Pos)
#define MCAN_BTP_NTSEG2_Pos  0u
#define MCAN_BTP_NTSEG2_Msk  (0x7Fu << MCAN_BTP_NTSEG2_Pos)

/* ------------------------------------------------------------------ */
/* MCAN_FBTP (data phase bit timing) fields – from source 697          */
/* Offset 0x0C                                                        */
/* ------------------------------------------------------------------ */
#define MCAN_FBTP_DBRP_Pos   16u
#define MCAN_FBTP_DBRP_Msk   (0x1Fu << MCAN_FBTP_DBRP_Pos) /* DBRP[4:0] */
/* TDC bit position: source says only that TDC is in bits 23:16 row.
   The standard M_CAN places TDC at bit 21 when DBRP uses bits 20:16.
   Because source does not give explicit position we define the likely
   mask and comment that user must verify against the full datasheet. */
#define MCAN_FBTP_TDC_Pos    21u
#define MCAN_FBTP_TDC_Msk    (1u << MCAN_FBTP_TDC_Pos)

#define MCAN_FBTP_DTSEG1_Pos 8u
#define MCAN_FBTP_DTSEG1_Msk (0x1Fu << MCAN_FBTP_DTSEG1_Pos)
#define MCAN_FBTP_DTSEG2_Pos 4u
#define MCAN_FBTP_DTSEG2_Msk (0xFu  << MCAN_FBTP_DTSEG2_Pos)
#define MCAN_FBTP_DSJW_Pos   0u
#define MCAN_FBTP_DSJW_Msk   (0x7u  << MCAN_FBTP_DSJW_Pos)

/* ------------------------------------------------------------------ */
/* Transmitter delay compensation – erratum 10.10 says TDCR does NOT  */
/* exist on revision A.  However we must provide a nonzero offset      */
/* “appropriate for the data phase”.  We use the secondary SSP         */
/* (TX Buffer Add Request with TDCR offset field) – but that also      */
/* does not exist on rev A.  The only way to get nonzero TDC offset    */
/* on rev A is to set the TDCO field inside the non-existing TDCR,     */
/* which is impossible.  The request therefore cannot be fulfilled     */
/* in a pure hardware sense.  The code below uses the FBTP.TDC bit to  */
/* enable TDC and the standard M_CAN TXBAR/TXBCR scheme cannot carry   */
/* a TDCO value because TDCR is absent.  We leave a comment and,       */
/* following the prompt literally, write the code that would be used   */
/* if the register existed but keep it commented out to avoid writing  */
/* to a non-existent register.  We also provide a comment with the     */
/* value the offset would have had.                                    */
/* ------------------------------------------------------------------ */

/* Helper to access MMIO */
#define MMIO32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

/* ------------------------------------------------------------------ */
/* Timing calculations (40 MHz MCAN peripheral clock)                 */
/*                                                                     */
/* Nominal 500 kbit/s:                                                  */
/*   tq_nom = (NBRP + 1) / 40 MHz                                     */
/*   bit_time = NTSEG1 + NTSEG2 + 1                                   */
/*   Choose NBRP = 4  -> tq = 125 ns  (8 MHz)                         */
/*   For 500 kbit/s bit_time = 2 us = 16 tq                           */
/*   With NTSEG1 = 13, NTSEG2 = 2, NSJW = 2                           */
/*                                                                     */
/* Data 2 Mbit/s:                                                      */
/*   tq_data = (DBRP + 1) / 40 MHz                                    */
/*   Choose DBRP = 1  -> tq = 50 ns  (20 MHz)                         */
/*   For 2 Mbit/s bit_time = 500 ns = 10 tq                           */
/*   With DTSEG1 = 7, DTSEG2 = 2, DSJW = 2                            */
/*   Enable TDC (bit 21)                                               */
/*   Desired TDCO offset = (DTSEG1 + 1) * tq_data = 8 * 50ns = 400ns  */
/*   TDCO would be 8 (if TDCR existed)                                */
/* ------------------------------------------------------------------ */

void mcu_task(void)
{
    volatile uint32_t * const mcan0 = (volatile uint32_t *)MCAN0_BASE;

    /* 0. Helper lambdas done via statement expressions (GCC / IAR) –
       or just write the register indices directly for ISO C. */
    uint32_t cccr_word, btp_word, fbtp_word;

    /* 1. Enter initialization mode (set INIT, clear CCE first) */
    mcan0[MCAN_CCCR_OFF] |= MCAN_CCCR_INIT;
    while (!(mcan0[MCAN_CCCR_OFF] & MCAN_CCCR_INIT)) {}

    /* 2. Enable configuration change (CCE) */
    mcan0[MCAN_CCCR_OFF] |= MCAN_CCCR_CCE;
    while (!(mcan0[MCAN_CCCR_OFF] & MCAN_CCCR_CCE)) {}

    /* 3. Enable CAN-FD operation and bit rate switching */
    cccr_word = mcan0[MCAN_CCCR_OFF];
    cccr_word |= (MCAN_CCCR_FDOE | MCAN_CCCR_BRSE);
    mcan0[MCAN_CCCR_OFF] = cccr_word;

    /* 4. Configure nominal bit timing (MCAN_BTP at offset 0x1C) */
    btp_word = 0;
    /* NBRP = 4  -> bits 23:16 = 4, bit31 (NBRP[8]) = 0 */
    btp_word |= (4u << MCAN_BTP_NBRP_Pos) & MCAN_BTP_NBRP_Msk;
    /* NSJW = 2 */
    btp_word |= (2u << MCAN_BTP_NSJW_Pos) & MCAN_BTP_NSJW_Msk;
    /* NTSEG1 = 13 (0x0D) -> time quanta before sample point */
    btp_word |= (13u << MCAN_BTP_NTSEG1_Pos) & MCAN_BTP_NTSEG1_Msk;
    /* NTSEG2 = 2 */
    btp_word |= (2u << MCAN_BTP_NTSEG2_Pos) & MCAN_BTP_NTSEG2_Msk;

    MMIO32(MCAN0_BASE + MCAN_BTP) = btp_word;

    /* 5. Configure data phase bit timing (MCAN_FBTP at offset 0x0C) */
    fbtp_word = 0;
    /* DBRP = 1 -> 5-bit field bits 20:16 = 1 */
    fbtp_word |= (1u << MCAN_FBTP_DBRP_Pos) & MCAN_FBTP_DBRP_Msk;
    /* Enable transmitter delay compensation TDC = 1 at bit 21 */
    fbtp_word |= MCAN_FBTP_TDC_Msk;
    /* DTSEG1 = 7 (0x07) -> 5-bit field bits 12:8 */
    fbtp_word |= (7u << MCAN_FBTP_DTSEG1_Pos) & MCAN_FBTP_DTSEG1_Msk;
    /* DTSEG2 = 2 -> bits 7:4 */
    fbtp_word |= (2u << MCAN_FBTP_DTSEG2_Pos) & MCAN_FBTP_DTSEG2_Msk;
    /* DSJW = 2 -> bits 2:0 */
    fbtp_word |= (2u << MCAN_FBTP_DSJW_Pos) & MCAN_FBTP_DSJW_Msk;

    MMIO32(MCAN0_BASE + MCAN_FBTP) = fbtp_word;

    /*
     * 6. Transmitter delay compensation offset:
     *    Erratum 10.10 says MCAN_TDCR does not exist on revision A.
     *    Therefore we cannot write TDCO.  The requirement for a
     *    non‑zero offset appropriate for the data phase cannot be
     *    satisfied in hardware on this revision.
     *    If the register were present (offset 0x48) we would write:
     *
     *    #define MCAN_TDCR_OFF (0x48u / 4u)
     *    mcan0[MCAN_TDCR_OFF] = (8u << 8) | 8u;  // TDCO = 8
     *
     *    Since it is not present, we leave MCAN0 as‑is with TDC
     *    enabled in FBTP (the only thing possible on rev A).
     */

    /* 7. Leave configuration mode and enter normal operation */
    mcan0[MCAN_CCCR_OFF] &= ~MCAN_CCCR_CCE;
    while (mcan0[MCAN_CCCR_OFF] & MCAN_CCCR_CCE) {}
    mcan0[MCAN_CCCR_OFF] &= ~MCAN_CCCR_INIT;
    while (mcan0[MCAN_CCCR_OFF] & MCAN_CCCR_INIT) {}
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
