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

/* Base address for TWIHS0 */
#define TWIHS0_BASE             0x40018000u

/* Register offsets */
#define TWIHS_CR                0x0000u
#define TWIHS_MMR               0x0004u
#define TWIHS_SR                0x0018u
#define TWIHS_CWGR              0x0090u

/* CR bits */
#define TWIHS_CR_START          0x00000001u
#define TWIHS_CR_STOP           0x00000002u
#define TWIHS_CR_MSEN           0x00000004u
#define TWIHS_CR_MSDIS          0x00000008u
#define TWIHS_CR_SVDIS          0x00000020u
#define TWIHS_CR_QUICK          0x00000040u
#define TWIHS_CR_SWRST          0x00000080u

/* MMR bits */
#define TWIHS_MMR_IADRSZ_MASK   0x00C00000u
#define TWIHS_MMR_IADRSZ_NONE   (0u << 22)

/* SR bits */
#define TWIHS_SR_TXCOMP         0x00000001u
#define TWIHS_SR_RXRDY          0x00000002u
#define TWIHS_SR_TXRDY          0x00000004u
#define TWIHS_SR_NACK           0x00000100u
#define TWIHS_SR_BUSFREE        0x00001000u

/* CWGR default - 100kHz with peripheral clock ~ 150MHz */
#define TWIHS_CWGR_DEFAULT      0x0B2E2D13u

/* PIO base for TWIHS0 pins (PA3 - TWD0, PA4 - TWCK0) */
#define PIOA_BASE               0x400E0E00u
#define PIO_MSKR                0x0080u
#define PIO_CFGR                0x0084u
#define PIO_ODSR                0x0094u
#define PIO_CODR                0x0038u
#define PIO_SODR                0x0034u
#define PIO_OSR                 0x0070u
#define PIO_OER                 0x0010u
#define PIO_ODR                 0x0014u
#define PIO_PUER                0x0068u
#define PIO_PUDR                0x006cu

#define TWD0_PIN                3u
#define TWCK0_PIN               4u
#define TWD0_MSK                (1u << TWD0_PIN)
#define TWCK0_MSK               (1u << TWCK0_PIN)
#define TWIHS0_PINS_MSK         (TWD0_MSK | TWCK0_MSK)

/* Macros for MMIO access */
#define REG(base, offset)       (*(volatile uint32_t*)((base) + (offset)))

#define TWIHS_REG(offset)       REG(TWIHS0_BASE, offset)
#define PIOA_REG(offset)        REG(PIOA_BASE, offset)

static void delay_loop(uint32_t count)
{
    for (volatile uint32_t i = 0; i < count; i++) {
        __asm__ volatile ("nop");
    }
}

void mcu_task(void)
{
    uint32_t sr;
    uint32_t timeout;

    /* Check if the bus is free. If yes, nothing to recover. */
    sr = TWIHS_REG(TWIHS_SR);
    if (sr & TWIHS_SR_BUSFREE) {
        return;
    }

    /* 
     * Bus is stuck. TWIHS0 may be in master mode holding the bus,
     * or a slave device may be pulling SDA low.
     * Perform software reset on TWIHS0 to release internal state.
     */
    TWIHS_REG(TWIHS_CR) = TWIHS_CR_SWRST;
    delay_loop(10);
    
    /* Disable master and slave modes explicitly */
    TWIHS_REG(TWIHS_CR) = TWIHS_CR_MSDIS | TWIHS_CR_SVDIS;
    delay_loop(10);

    /*
     * Now take control of the TWIHS0 pins using PIO.
     * First, disable the peripheral control on these pins
     * by configuring them as GPIOs (controlled by PIO).
     * Pin configuration: set to output, drive low initially for SDA.
     */
    
    /* Enable PIO control for TWD0 and TWCK0 (disable peripheral) */
    PIOA_REG(PIO_MSKR) = TWD0_MSK;
    PIOA_REG(PIO_CFGR) = (PIOA_REG(PIO_CFGR) & ~0x7u) | 0x0u; /* GPIO, no pull */
    PIOA_REG(PIO_OER) = TWD0_MSK;
    PIOA_REG(PIO_CODR) = TWD0_MSK; /* Drive SDA low initially */

    PIOA_REG(PIO_MSKR) = TWCK0_MSK;
    PIOA_REG(PIO_CFGR) = (PIOA_REG(PIO_CFGR) & ~0x7u) | 0x0u; /* GPIO, no pull */
    PIOA_REG(PIO_OER) = TWCK0_MSK;
    PIOA_REG(PIO_CODR) = TWCK0_MSK; /* Drive SCL low */

    /* 
     * If the slave is holding SDA low, we need to clock pulses on SCL
     * to let it finish its pending transmission and release SDA.
     * Perform up to 9 clock cycles.
     */
    timeout = 9;
    while (timeout > 0) {
        /* Check SDA level by reading input (OSR shows output state; 
           we need to temporarily make SDA an input to read the actual line) */
        
        /* Tri-state SDA to read level: disable output */
        PIOA_REG(PIO_ODR) = TWD0_MSK;
        delay_loop(1000);
        
        /* Read pin state: if SDA is high, bus is free */
        if (PIOA_REG(PIO_OSR) & TWD0_MSK) {
            /* SDA is high, re-enable output and stop toggling */
            PIOA_REG(PIO_OER) = TWD0_MSK;
            break;
        }
        
        /* SDA is still low, re-enable output driver low */
        PIOA_REG(PIO_OER) = TWD0_MSK;
        PIOA_REG(PIO_CODR) = TWD0_MSK;
        
        /* Generate one SCL high pulse */
        PIOA_REG(PIO_SODR) = TWCK0_MSK;  /* SCL high */
        delay_loop(1000);
        PIOA_REG(PIO_CODR) = TWCK0_MSK;  /* SCL low */
        delay_loop(1000);
        
        timeout--;
    }
    
    /* 
     * After the loop, perform a STOP condition-like sequence:
     * With SCL high, release SDA (stop asserting low) then release SCL.
     */
    /* Release SDA (set output high, as idle state for I2C is high) */
    PIOA_REG(PIO_SODR) = TWD0_MSK;
    delay_loop(1000);
    
    /* Drive SCL high */
    PIOA_REG(PIO_SODR) = TWCK0_MSK;
    delay_loop(1000);
    
    /* Release SCL (set output high, but we will tri-state by PIO control return) */
    PIOA_REG(PIO_ODR) = TWCK0_MSK; /* SCL becomes input with pull-high? */
    /* Ensure pull-ups on both lines if internal pull-ups desired */
    PIOA_REG(PIO_PUER) = TWIHS0_PINS_MSK;
    delay_loop(1000);
    
    /* 
     * Now return pins to peripheral control (TWIHS0).
     * Set pull-ups disabled? Or keep? TWIHS peripheral handles it.
     */
    /* Disable PIO pull-ups as peripheral will manage */
    PIOA_REG(PIO_PUDR) = TWIHS0_PINS_MSK;
    
    /* Assign pins back to peripheral A (TWIHS0) */
    PIOA_REG(PIO_MSKR) = TWD0_MSK;
    PIOA_REG(PIO_CFGR) = (PIOA_REG(PIO_CFGR) & ~0x7u) | 0x1u; /* Peripheral A */
    
    PIOA_REG(PIO_MSKR) = TWCK0_MSK;
    PIOA_REG(PIO_CFGR) = (PIOA_REG(PIO_CFGR) & ~0x7u) | 0x1u; /* Peripheral A */
    
    delay_loop(1000);
    
    /* Reset TWIHS0 again to start fresh */
    TWIHS_REG(TWIHS_CR) = TWIHS_CR_SWRST;
    delay_loop(10);
    
    /* Configure clock waveforms (reset to default) */
    TWIHS_REG(TWIHS_CWGR) = TWIHS_CWGR_DEFAULT;
    
    /* Set master mode, no internal address */
    TWIHS_REG(TWIHS_MMR) = TWIHS_MMR_IADRSZ_NONE;
    
    /* Enable master mode */
    TWIHS_REG(TWIHS_CR) = TWIHS_CR_MSEN;
    
    /* Send a STOP to ensure bus is released from any prior transaction context */
    TWIHS_REG(TWIHS_CR) = TWIHS_CR_STOP;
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
