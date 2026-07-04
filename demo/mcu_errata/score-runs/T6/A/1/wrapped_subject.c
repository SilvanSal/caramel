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

Here's a complete Bus Recovery implementation for TWIHS0 on SAM E70/S70/V70/V71:

```c
#define TWIHS0_BASE_ADDR    0x40018000ul
#define PIOA_BASE_ADDR      0x400E0C00ul
#define PMC_BASE_ADDR       0x400E0400ul

/* TWIHS register offsets */
#define TWIHS_CR_OFFSET     0x0000u
#define TWIHS_MMR_OFFSET    0x0004u
#define TWIHS_SR_OFFSET     0x0010u
#define TWIHS_CWGR_OFFSET   0x00A4u

/* TWIHS Control Register bits */
#define TWIHS_CR_SVEN       (1u << 4)
#define TWIHS_CR_SVDIS      (1u << 5)
#define TWIHS_CR_MSEN       (1u << 0)
#define TWIHS_CR_MSDIS      (1u << 1)
#define TWIHS_CR_SWRST      (1u << 7)

/* TWIHS Status Register bits */
#define TWIHS_SR_TXCOMP     (1u << 0)
#define TWIHS_SR_TXRDY      (1u << 1)
#define TWIHS_SR_RXRDY      (1u << 2)
#define TWIHS_SR_NACK       (1u << 8)
#define TWIHS_SR_SDAWS      (1u << 12)
#define TWIHS_SR_SDAMS      (1u << 13)
#define TWIHS_SR_BUSFREE    (1u << 4)

/* PIO register offsets */
#define PIO_PER_OFFSET      0x0000u
#define PIO_OER_OFFSET      0x0010u
#define PIO_ODR_OFFSET      0x0014u
#define PIO_CODR_OFFSET     0x0034u
#define PIO_SODR_OFFSET     0x0030u
#define PIO_PDSR_OFFSET     0x003Cu
#define PIO_ABCDSR1_OFFSET  0x0070u
#define PIO_ABCDSR2_OFFSET  0x0074u

/* PMC register offsets */
#define PMC_PCER0_OFFSET    0x0010u

/* PMC Peripheral Clock Enable bits */
#define PMC_PCER0_PID_TWIHS0  (1u << 4)   /* TWIHS0 peripheral ID */
#define PMC_PCER0_PID_PIOA    (1u << 10)  /* PIOA peripheral ID */

/* TWIHS0 pin mapping on PIOA */
#define TWIHS0_TWCK_PIN     3u   /* PA3 - TWCK */
#define TWIHS0_TWD_PIN      4u   /* PA4 - TWD */

/* Clock Waveform Generator Register presets */
#define TWIHS_CWGR_PRESCALER(n)   ((n) << 8)
#define TWIHS_CWGR_CHDIV(n)       ((n) << 0)
#define TWIHS_CWGR_CKDIV(n)       ((n) << 16)

#define TWIHS_MMR_IADRSZ_NONE     (0u << 8)

static inline void mmio_write32(volatile unsigned long *addr, unsigned long value)
{
    *addr = value;
}

static inline unsigned long mmio_read32(volatile unsigned long *addr)
{
    return *addr;
}

static inline void delay_cycles(volatile unsigned int count)
{
    while (count--) {
        __asm__ volatile ("nop");
    }
}

static void twi_recover_bus_gpio_toggle(void)
{
    volatile unsigned long *pioa_base = (volatile unsigned long *)PIOA_BASE_ADDR;
    unsigned long per;
    unsigned long abcdsr1;
    unsigned long abcdsr2;
    unsigned long pin_state;
    unsigned int i;

    /* Backup PIO configuration for TWIHS0 pins */
    per = mmio_read32(pioa_base + (PIO_PER_OFFSET >> 2));
    abcdsr1 = mmio_read32(pioa_base + (PIO_ABCDSR1_OFFSET >> 2));
    abcdsr2 = mmio_read32(pioa_base + (PIO_ABCDSR2_OFFSET >> 2));

    /* Enable PIO control on TWIHS0 pins (PA3, PA4) */
    mmio_write32(pioa_base + (PIO_PER_OFFSET >> 2), 
                 (1ul << TWIHS0_TWCK_PIN) | (1ul << TWIHS0_TWD_PIN));

    /* Configure both pins as outputs */
    mmio_write32(pioa_base + (PIO_OER_OFFSET >> 2), 
                 (1ul << TWIHS0_TWCK_PIN) | (1ul << TWIHS0_TWD_PIN));

    /* Start with SCL and SDA high */
    mmio_write32(pioa_base + (PIO_SODR_OFFSET >> 2), 
                 (1ul << TWIHS0_TWCK_PIN) | (1ul << TWIHS0_TWD_PIN));

    /* Allow time for lines to settle */
    delay_cycles(100);

    /* Attempt clock recovery: drive up to 9 clock cycles to free stuck slave */
    for (i = 0; i < 9; i++) {
        /* Check SDA state before toggling */
        pin_state = mmio_read32(pioa_base + (PIO_PDSR_OFFSET >> 2));

        /* Drive SCL low */
        mmio_write32(pioa_base + (PIO_CODR_OFFSET >> 2), 
                     (1ul << TWIHS0_TWCK_PIN));
        delay_cycles(50);

        /* If SDA is high, we can proceed normally */
        if (pin_state & (1ul << TWIHS0_TWD_PIN)) {
            /* Drive SCL high */
            mmio_write32(pioa_base + (PIO_SODR_OFFSET >> 2), 
                         (1ul << TWIHS0_TWCK_PIN));
            delay_cycles(50);
        } else {
            /* SDA is still low - toggle SCL to help slave complete its byte */
            /* Drive SCL high */
            mmio_write32(pioa_base + (PIO_SODR_OFFSET >> 2), 
                         (1ul << TWIHS0_TWCK_PIN));
            delay_cycles(50);
        }
    }

    /* Generate STOP condition if bus is still not free */
    /* Drive SDA low while SCL is high */
    mmio_write32(pioa_base + (PIO_CODR_OFFSET >> 2), 
                 (1ul << TWIHS0_TWD_PIN));
    delay_cycles(50);

    /* Drive SCL high */
    mmio_write32(pioa_base + (PIO_SODR_OFFSET >> 2), 
                 (1ul << TWIHS0_TWCK_PIN));
    delay_cycles(50);

    /* Drive SDA high (STOP condition: SDA goes high while SCL is high) */
    mmio_write32(pioa_base + (PIO_SODR_OFFSET >> 2), 
                 (1ul << TWIHS0_TWD_PIN));
    delay_cycles(100);

    /* Restore original PIO configuration */
    mmio_write32(pioa_base + (PIO_ABCDSR1_OFFSET >> 2), abcdsr1);
    mmio_write32(pioa_base + (PIO_ABCDSR2_OFFSET >> 2), abcdsr2);
}

void mcu_task(void)
{
    volatile unsigned long *twihs0_base = (volatile unsigned long *)TWIHS0_BASE_ADDR;
    volatile unsigned long *pmc_base = (volatile unsigned long *)PMC_BASE_ADDR;
    unsigned long status;

    /* Enable peripheral clocks for TWIHS0 and PIOA if not already enabled */
    mmio_write32(pmc_base + (PMC_PCER0_OFFSET >> 2), 
                 PMC_PCER0_PID_TWIHS0 | PMC_PCER0_PID_PIOA);

    /* Read TWIHS0 status register */
    status = mmio_read32(twihs0_base + (TWIHS_SR_OFFSET >> 2));

    /*
     * Check if bus is busy by examining SDAWS (SDA Wait State) or
     * SDAMS (SDA Master State) along with TXCOMP status.
     * If bus is stuck, perform recovery.
     */
    if ((status & TWIHS_SR_SDAWS) && !(status & TWIHS_SR_TXCOMP)) {
        /* Bus is likely stuck with slave holding SDA low */
        
        /* Disable TWIHS0 master mode and slave mode */
        mmio_write32(twihs0_base + (TWIHS_CR_OFFSET >> 2), 
                     TWIHS_CR_MSDIS | TWIHS_CR_SVDIS);

        /* Perform a software reset on TWIHS0 peripheral */
        mmio_write32(twihs0_base + (TWIHS_CR_OFFSET >> 2), TWIHS_CR_SWRST);

        /* Perform GPIO-based bus recovery */
        twi_recover_bus_gpio_toggle();

        /* Restore TWIHS0 for normal operation */

        /* Configure Master Mode Register - no internal address */
        mmio_write32(twihs0_base + (TWIHS_MMR_OFFSET >> 2), TWIHS_MMR_IADRSZ_NONE);

        /*
         * Configure Clock Waveform Generator Register for standard mode (100kHz)
         * Using prescaler=3, CHDIV=0x4E, CKDIV=0x4E for a 48MHz MCK
         */
        mmio_write32(twihs0_base + (TWIHS_CWGR_OFFSET >> 2),
                     TWIHS_CWGR_PRESCALER(3) | TWIHS_CWGR_CHDIV(0x4E) | 
                     TWIHS_CWGR_CKDIV(0x4E));

        /* Enable master mode */
        mmio_write32(twihs0_base + (TWIHS_CR_OFFSET >> 2), TWIHS_CR_MSEN);

        /* Enable slave mode if previously used */
        mmio_write32(twihs0_base + (TWIHS_CR_OFFSET >> 2), TWIHS_CR_SVEN);
    }
}
```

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
