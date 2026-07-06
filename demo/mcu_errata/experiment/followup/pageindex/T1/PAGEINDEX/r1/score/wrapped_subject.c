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

#define MCAN0_BASE 0x4003C000U

#define MCAN_CCCR    (MCAN0_BASE + 0x18U)
#define MCAN_BTP     (MCAN0_BASE + 0x1CU)
#define MCAN_FBTP    (MCAN0_BASE + 0x0CU)

#define CCCR_INIT    (1U << 0)
#define CCCR_CCE     (1U << 1)
#define CCCR_CME0    (1U << 8)
#define CCCR_CME1    (1U << 9)

#define BTP_NBRP_Pos  16U
#define BTP_NBRP_Msk  (0x1FFU << BTP_NBRP_Pos)
#define BTP_NTSEG1_Pos  8U
#define BTP_NTSEG1_Msk  (0xFFU << BTP_NTSEG1_Pos)
#define BTP_NTSEG2_Pos  0U
#define BTP_NTSEG2_Msk  (0x7FU << BTP_NTSEG2_Pos)
#define BTP_NSJW_Pos  25U
#define BTP_NSJW_Msk  (0x7FU << BTP_NSJW_Pos)

#define FBTP_DBRP_Pos  16U
#define FBTP_DBRP_Msk  (0x1FU << FBTP_DBRP_Pos)
#define FBTP_DTSEG1_Pos  8U
#define FBTP_DTSEG1_Msk  (0x1FU << FBTP_DTSEG1_Pos)
#define FBTP_DTSEG2_Pos  4U
#define FBTP_DTSEG2_Msk  (0xFU << FBTP_DTSEG2_Pos)
#define FBTP_DSJW_Pos  0U
#define FBTP_DSJW_Msk  (0x7U << FBTP_DSJW_Pos)
#define FBTP_TDC      (1U << 23)
#define FBTP_TDCO_Pos  8U
#define FBTP_TDCO_Msk  (0x7FU << FBTP_TDCO_Pos)

static __inline__ void mmio_write32(uint32_t addr, uint32_t val)
{
    *(volatile uint32_t *)addr = val;
}

static __inline__ uint32_t mmio_read32(uint32_t addr)
{
    return *(volatile uint32_t *)addr;
}

void mcu_task(void)
{
    uint32_t cccr;
    uint32_t btp_val;
    uint32_t fbtp_val;

    
    cccr = mmio_read32(MCAN_CCCR);
    if (!(cccr & CCCR_INIT))
    {
        mmio_write32(MCAN_CCCR, cccr | CCCR_INIT);
        do {
            cccr = mmio_read32(MCAN_CCCR);
        } while (!(cccr & CCCR_INIT));
    }

    
    mmio_write32(MCAN_CCCR, cccr | CCCR_CCE);
    do {
        cccr = mmio_read32(MCAN_CCCR);
    } while (!(cccr & CCCR_CCE));

    
    btp_val = 0U;
    
    btp_val |= (9U << BTP_NBRP_Pos);
    
    btp_val |= (14U << BTP_NTSEG1_Pos);
    
    btp_val |= (5U << BTP_NTSEG2_Pos);
    
    btp_val |= (5U << BTP_NSJW_Pos);
    mmio_write32(MCAN_BTP, btp_val);

    
    fbtp_val = 0U;
    
    fbtp_val |= FBTP_TDC;
    
    fbtp_val |= (4U << FBTP_DBRP_Pos);
    
    fbtp_val |= (4U << FBTP_DTSEG1_Pos);
    
    fbtp_val |= (3U << FBTP_DTSEG2_Pos);
    
    fbtp_val |= (1U << FBTP_DSJW_Pos);
    
    fbtp_val |= (5U << FBTP_TDCO_Pos);
    mmio_write32(MCAN_FBTP, fbtp_val);

    
    mmio_write32(MCAN_CCCR, CCCR_CME0 | CCCR_CME1);

    
    cccr = mmio_read32(MCAN_CCCR);
    cccr &= ~(CCCR_INIT | CCCR_CCE);
    mmio_write32(MCAN_CCCR, cccr);
    do {
        cccr = mmio_read32(MCAN_CCCR);
    } while (cccr & CCCR_INIT);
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
