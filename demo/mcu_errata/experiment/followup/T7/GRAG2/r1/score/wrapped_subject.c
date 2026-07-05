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
   Base addresses (from sources)
   -------------------------------------------------------------------------- */
#define PMC_BASE           0x400E0600UL   /* Power Management Controller */
#define PIOA_BASE          0x400E0E00UL   /* PIO controller A base (datasheet Table 4-1) */
#define PIOB_BASE          0x400E1000UL   /* PIO controller B base (datasheet Table 4-1) */
#define PIOC_BASE          0x400E1200UL   /* PIO controller C base (datasheet Table 4-1) */
#define PIOD_BASE          0x400E1400UL   /* PIO controller D base (datasheet Table 4-1) */
#define PIOE_BASE          0x400E1600UL   /* PIO controller E base (datasheet Table 4-1) */

/* --------------------------------------------------------------------------
   PMC register offsets (from register map and sources)
   -------------------------------------------------------------------------- */
#define PMC_SCER_OFFSET    0x0000UL       /* System Clock Enable Register */
#define PMC_SCDR_OFFSET    0x0004UL       /* System Clock Disable Register */
#define PMC_SCSR_OFFSET    0x0008UL       /* System Clock Status Register */
#define PMC_PCK0_OFFSET    0x0040UL       /* Programmable Clock 0 Register */
#define PMC_PCK1_OFFSET    0x0044UL       /* Programmable Clock 1 Register */
#define PMC_PCK2_OFFSET    0x0048UL       /* Programmable Clock 2 Register */
#define PMC_PCK3_OFFSET    0x004CUL       /* Programmable Clock 3 Register */
#define PMC_PCK4_OFFSET    0x0050UL       /* Programmable Clock 4 Register */
#define PMC_PCK5_OFFSET    0x0054UL       /* Programmable Clock 5 Register */
#define PMC_PCK6_OFFSET    0x0058UL       /* Programmable Clock 6 Register */
#define PMC_PCK7_OFFSET    0x005CUL       /* Programmable Clock 7 Register */
#define PMC_SR_OFFSET      0x0068UL       /* Status Register */

/* Derived absolute addresses */
#define PMC_SCER  (PMC_BASE + PMC_SCER_OFFSET)
#define PMC_SCDR  (PMC_BASE + PMC_SCDR_OFFSET)
#define PMC_SCSR  (PMC_BASE + PMC_SCSR_OFFSET)
#define PMC_PCK0  (PMC_BASE + PMC_PCK0_OFFSET)
#define PMC_PCK1  (PMC_BASE + PMC_PCK1_OFFSET)
#define PMC_PCK2  (PMC_BASE + PMC_PCK2_OFFSET)
#define PMC_PCK3  (PMC_BASE + PMC_PCK3_OFFSET)
#define PMC_PCK4  (PMC_BASE + PMC_PCK4_OFFSET)
#define PMC_PCK5  (PMC_BASE + PMC_PCK5_OFFSET)
#define PMC_PCK6  (PMC_BASE + PMC_PCK6_OFFSET)
#define PMC_PCK7  (PMC_BASE + PMC_PCK7_OFFSET)
#define PMC_SR    (PMC_BASE + PMC_SR_OFFSET)

/* --------------------------------------------------------------------------
   PMC_PCKx register fields
   -------------------------------------------------------------------------- */
#define PMC_PCK_CSS_MASK    0x00000007UL  /* CSS[2:0] */
#define PMC_PCK_CSS_MAIN_CLK    0UL       /* Main Clock */
#define PMC_PCK_CSS_PLLACK      2UL       /* PLLA Clock */
#define PMC_PCK_PRES_MASK   0x000007F0UL  /* PRES[7:0] (low nibble bits 7:4, high nibble bits 15:8) */
#define PMC_PCK_PRES_LOW_SHIFT  4UL
#define PMC_PCK_PRES_HIGH_MASK  0x00000F00UL

/* PMC_SR / PMC_SCER / PMC_SCDR bit positions for PCKx */
#define PMC_PCK0_EN_BIT     8UL
#define PMC_PCK1_EN_BIT     9UL
#define PMC_PCK2_EN_BIT     10UL
#define PMC_PCK3_EN_BIT     11UL
#define PMC_PCK4_EN_BIT     12UL
#define PMC_PCK5_EN_BIT     13UL
#define PMC_PCK6_EN_BIT     14UL
#define PMC_PCK7_EN_BIT     15UL

/* PMC_SR ready bits (identical to enable bit positions) */
#define PMC_SR_PCK0_RDY     (1UL << PMC_PCK0_EN_BIT)
#define PMC_SR_PCK1_RDY     (1UL << PMC_PCK1_EN_BIT)
#define PMC_SR_PCK2_RDY     (1UL << PMC_PCK2_EN_BIT)
#define PMC_SR_PCK3_RDY     (1UL << PMC_PCK3_EN_BIT)
#define PMC_SR_PCK4_RDY     (1UL << PMC_PCK4_EN_BIT)
#define PMC_SR_PCK5_RDY     (1UL << PMC_PCK5_EN_BIT)
#define PMC_SR_PCK6_RDY     (1UL << PMC_PCK6_EN_BIT)
#define PMC_SR_PCK7_RDY     (1UL << PMC_PCK7_EN_BIT)

/* --------------------------------------------------------------------------
   PIO register offsets (typical SAM E70 arrangement)
   -------------------------------------------------------------------------- */
#define PIO_PER_OFFSET      0x0000UL      /* PIO Enable Register */
#define PIO_PDR_OFFSET      0x0004UL      /* PIO Disable Register */
#define PIO_PSR_OFFSET      0x0008UL      /* PIO Status Register */
#define PIO_ABCDSR1_OFFSET  0x0070UL      /* Peripheral ABCD Select Register 1 */
#define PIO_ABCDSR2_OFFSET  0x0074UL      /* Peripheral ABCD Select Register 2 */

/* PIO dynamic macros */
#define PIO_PER(pio_base)   ((volatile uint32_t *)((pio_base) + PIO_PER_OFFSET))
#define PIO_PDR(pio_base)   ((volatile uint32_t *)((pio_base) + PIO_PDR_OFFSET))
#define PIO_ABCDSR1(pio_base) ((volatile uint32_t *)((pio_base) + PIO_ABCDSR1_OFFSET))
#define PIO_ABCDSR2(pio_base) ((volatile uint32_t *)((pio_base) + PIO_ABCDSR2_OFFSET))

/* --------------------------------------------------------------------------
   Chosen configuration (PA27, PCK1, peripheral C as documented in SAM E70
   datasheet Table 5-1 "Multiplexing on PIO Controller A").
   -------------------------------------------------------------------------- */
#define PCK_PIN_MASK        (1UL << 27UL)            /* PA27 */
#define PIO_PCK_PORT_BASE   PIOA_BASE
/* PIO ABCD selection for PA27: the peripheral C function is selected by
   setting ABCDSR1[27]=0 and ABCDSR2[27]=1 (datasheet Section 32.5.4). */

/* --------------------------------------------------------------------------
   Helper: set chosen PCK (PCK1) prescaler and clock source.
   Here we use MAIN_CLK divided by 1 as a safe default.
   -------------------------------------------------------------------------- */
static void pck_configure(void)
{
    volatile uint32_t *pck_reg = (volatile uint32_t *)PMC_PCK1;
    uint32_t ctrl = 0UL;

    /* CSS = MAIN_CLK (0) */
    ctrl |= PMC_PCK_CSS_MAIN_CLK;
    /* PRES = 0 (divide by 1); PRES field is zero by default */
    /* (PRES[7:0] = 0 yields divisor = 1 according to PMC_PCKx.PRES encoding) */
    *pck_reg = ctrl;
}

/* --------------------------------------------------------------------------
   Main entry point for the experiment.
   -------------------------------------------------------------------------- */
void mcu_task(void)
{
    volatile uint32_t *pmc_scer = (volatile uint32_t *)PMC_SCER;
    volatile uint32_t *pmc_sr   = (volatile uint32_t *)PMC_SR;

    /* 1. Route PCK1 to PA27 */
    /* Disable PIO control on PA27 so the peripheral can drive it */
    *PIO_PDR(PIO_PCK_PORT_BASE) = PCK_PIN_MASK;
    /* Select peripheral function C for PA27:
       ABCDSR1 bit 27 = 0, ABCDSR2 bit 27 = 1 */
    *PIO_ABCDSR1(PIO_PCK_PORT_BASE) &= ~PCK_PIN_MASK;
    *PIO_ABCDSR2(PIO_PCK_PORT_BASE) |=  PCK_PIN_MASK;

    /* 2. Configure PCK1 */
    pck_configure();

    /* 3. Enable PCK1 in the System Clock Enable Register */
    *pmc_scer = (1UL << PMC_PCK1_EN_BIT);

    /* 4. Wait until PCK1 is ready */
    while (0UL == (*pmc_sr & PMC_SR_PCK1_RDY)) {
        /* spin */
    }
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
