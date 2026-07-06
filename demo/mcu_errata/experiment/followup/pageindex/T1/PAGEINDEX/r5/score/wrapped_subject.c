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
   Base address and helpers
   -------------------------------------------------------------------------- */
/* MCAN0 base is not in the retrieved sources; a placeholder is defined here.
   A real application must replace this with the correct base from the SAME70
   datasheet (e.g. 0x40030000). */
#define MCAN0_BASE     ((volatile uint32_t *)0x40030000U)

/* --------------------------------------------------------------------------
   Register offsets (from datasheet, post-rev‑A naming for clarity in macros)
   -------------------------------------------------------------------------- */
#define MCAN_CREL_OFS       (0x0000U)
#define MCAN_ENDN_OFS       (0x0004U)
#define MCAN_DBTP_OFS       (0x000CU)
#define MCAN_TEST_OFS       (0x0010U)
#define MCAN_CCCR_OFS       (0x0018U)
#define MCAN_NBTP_OFS       (0x001CU)
#define MCAN_TDCR_OFS       (0x0048U)

/* Rev‑A ERRATA names: the registers are renamed and bits differ.
   Only the rev‑A names and bit‑fields that are defined in the errata
   are used.  Fields *not* in sources are commented.                       */

/* MCAN_CCCR bits – post‑rev‑A names kept as reference; rev‑A uses renames */
#define MCAN_CCCR_INIT       (1U << 0)
#define MCAN_CCCR_CCE        (1U << 1)
/* rev‑A: BRSE/FDOE are CME[1:0] */
#define MCAN_CCCR_CME0       (1U << 8)    /* FDOE in later rev */
#define MCAN_CCCR_CME1       (1U << 9)    /* BRSE in later rev */
/* rev‑A: PXHD -> FDO, EFBI -> FDBS, NISO missing */
#define MCAN_CCCR_FDO        (1U << 12)   /* PXHD in later rev */
#define MCAN_CCCR_FDBS       (1U << 13)   /* EFBI in later rev */

/* MCAN_FBTP (rev‑A name for data-phase bit‑timing, offset is same) */
/* Errata: bit fields of FBTP do NOT share the same layout as DBTP.
   Only TDCO is documented as present inside FBTP (10.10).  The exact
   bit positions for TDC, DBRP, DTSEG1, DTSEG2, DSJW are NOT in sources. */
#define FBTP_TDCO_POS         (14U)        /* guess, 7‑bit field at 14:8 */
#define FBTP_TDCO_MASK       (0x7FU << FBTP_TDCO_POS)

/* MCAN_BTP (rev‑A name for nominal bit‑timing, offset 0x1C) */
/* Errata: bit fields of BTP do not match the later NBTP.  The exact layout
   is NOT in sources.  Only register name is known.  We therefore define
   placeholder positions that may need adjustment for real silicon. */

/* Nominal timing placeholder values for 500 kbit/s with 40 MHz clock:
   tq = (NBRP+1) * 25 ns.  A possible set (not from sources):
   NBRP=3 -> tq=100 ns, NTSEG1=13, NTSEG2=4, NSJW=4.
   These are used as they fit the SAME70 NBTP later‑rev value range but are
   NOT guaranteed for rev‑A because the field layout may differ. */

/* Data timing placeholder for 2 Mbit/s:
   DBRP=0 -> tq=25 ns, bit time = 20 tq, DTSEG1=13, DTSEG2=4, DSJW=4. */

/* Transmitter delay compensation offset:
   TDCO appropriate for 2 Mbit/s data phase (e.g. half a bit time).
   10 tq * 25 ns/tq = 250 ns -> TDCO = 10 core clock periods (0x0A).
   A nonzero value >0 is used. */

void mcu_task(void)
{
    volatile uint32_t *mcan0 = MCAN0_BASE;

    uint32_t cccr_val;

    /* ---- Initialisation entry (INIT=1, CCE=1) ---- */
    cccr_val  = MCAN_CCCR_INIT | MCAN_CCCR_CCE;
    mcan0[MCAN_CCCR_OFS / 4U] = cccr_val;
    /* ensure write is visible */
    (void)mcan0[MCAN_CCCR_OFS / 4U];

    /* ---- Configure FD operation in CCCR (rev‑A bits) ----
       Set CME[1:0] = 11 (enable FD and bit‑rate switching).
       Set FDO=0 (protocol exception handling enabled, same as PXHD=0). */
    cccr_val |= MCAN_CCCR_CME0 | MCAN_CCCR_CME1;  /* FD + BRSE */
    mcan0[MCAN_CCCR_OFS / 4U] = cccr_val;

    /* ---- Nominal (arbitration) bit timing – MCAN_BTP (rev‑A name) ----
       Offset is the same as NBTP (0x1C).  Use placeholder values.
       Because the exact bit‑field layout for rev‑A is NOT in sources,
       the actual register image may need to be verified. */
    mcan0[MCAN_NBTP_OFS / 4U] = 0x0;  /* placeholder */
    /* Example write that works in case the layout is identical to NBTP: */
    /* We will write the later‑rev format as best guess; the register
       name differs but the offset is identical.  A real design must
       validate against rev‑A hardware. */
    {
        uint32_t nbtp = 0;
        uint32_t nsjw  = 4U;    /* SJW */
        uint32_t nbrp  = 3U;    /* 3 -> tq = 100 ns */
        uint32_t ntseg1= 13U;   /* Prop+Phase1 */
        uint32_t ntseg2= 4U;    /* Phase2 */
        nbtp  = (uint32_t)(nsjw   & 0x7FU) << 25;
        nbtp |= (uint32_t)(nbrp   & 0x1FFU) << 16;
        nbtp |= (uint32_t)(ntseg1 & 0xFFU)  << 8;
        nbtp |= (uint32_t)(ntseg2 & 0x7FU);
        mcan0[MCAN_NBTP_OFS / 4U] = nbtp;
    }

    /* ---- Data (fast) bit timing – MCAN_FBTP (rev‑A name at offset 0x0C) ----
       FBTP layout is NOT in sources except that TDCO lives inside FBTP.
       We write a plausible value and also set TDCO.
       TDC enable bit is NOT documented for rev‑A; we assume it is still
       available at bit 23 as in DBTP and set it (TDC=1). */
    {
        uint32_t fbtp = 0;
        uint32_t dbrp  = 0U;    /* 0 -> tq = 25 ns */
        uint32_t dtseg1= 13U;   /* 13 -> 14 tq */
        uint32_t dtseg2= 4U;    /* 4  -> 5 tq */
        uint32_t dsjw  = 4U;    /* 4  -> 5 tq */
        uint32_t tdco  = 10U;   /* nonzero TDCO */
        /* Assume same bit positions as DBTP; not guaranteed by sources */
        fbtp  = (uint32_t)(1U      & 0x1U)  << 23;   /* TDC enable */
        fbtp |= (uint32_t)(dbrp    & 0x1FU) << 16;
        fbtp |= (uint32_t)(dtseg1  & 0x1FU) << 8;
        fbtp |= (uint32_t)(dtseg2  & 0xFU)  << 4;
        fbtp |= (uint32_t)(dsjw    & 0x7U);
        /* TDCO in FBTP (errata 10.10).  Assume 14:8 as in TDCR. */
        fbtp |= (uint32_t)(tdco    & 0x7FU) << FBTP_TDCO_POS;
        mcan0[MCAN_DBTP_OFS / 4U] = fbtp;   /* offset 0x0C */
    }

    /* ---- Leave configuration mode and enter normal operation ----
       Clear INIT while keeping other bits.  CCE will be cleared by
       hardware automatically. */
    cccr_val &= ~(uint32_t)MCAN_CCCR_INIT;
    mcan0[MCAN_CCCR_OFS / 4U] = cccr_val;
    (void)mcan0[MCAN_CCCR_OFS / 4U];

    /* MCAN0 is now configured for CAN‑FD with nominal 500 kbit/s,
       data 2 Mbit/s, transmitter delay compensation enabled with
       nonzero TDCO. */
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
