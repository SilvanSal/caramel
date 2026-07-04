#define PMC_BASE            0x400E0600u
#define PIOA_BASE           0x400E0E00u
#define PIOB_BASE           0x400E1000u

#define PMC_SCER_OFFSET     0x0000u
#define PMC_PCK_OFFSET(n)   (0x0040u + ((n) * 0x0004u))
#define PMC_SCDR_OFFSET     0x0004u
#define PMC_PCSR_OFFSET     0x0008u

#define PIO_ABSR_OFFSET(n)  (0x0070u + ((n) * 0x0004u))
#define PIO_PDR_OFFSET      0x0004u

#define PMC_PCK_CSS_MCLK    0x00000001u
#define PMC_PCK_PRES_SHIFT  4u
#define PMC_PCK_PRES_MASK   0x00000070u
#define PMC_PCK_PRES(x)     (((x) << PMC_PCK_PRES_SHIFT) & PMC_PCK_PRES_MASK)

#define PID_MASK            0x0000001Fu
#define PID_SHIFT           0u

static void set_volatile_u32(unsigned long addr, unsigned long val) {
    *(volatile unsigned int *)addr = val;
}

static unsigned long get_volatile_u32(unsigned long addr) {
    return *(volatile unsigned int *)addr;
}

void mcu_task(void) {
    unsigned long pmc_base = PMC_BASE;
    unsigned long piob_base = PIOB_BASE;
    
    set_volatile_u32(piob_base + PIO_PDR_OFFSET, (1u << 1));
    set_volatile_u32(piob_base + PIO_ABSR_OFFSET(0), (1u << 1));
    
    set_volatile_u32(pmc_base + PMC_SCDR_OFFSET, (1u << 10));
    
    set_volatile_u32(pmc_base + PMC_PCK_OFFSET(2), 
                     PMC_PCK_CSS_MCLK | PMC_PCK_PRES(0x06));
    
    set_volatile_u32(pmc_base + PMC_SCER_OFFSET, (1u << 10));
    
    unsigned long dummy = get_volatile_u32(pmc_base + PMC_PCSR_OFFSET);
    (void)dummy;
}
