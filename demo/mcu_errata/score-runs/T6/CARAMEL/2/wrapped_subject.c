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

/* 
 * Memory map base address for TWIHS0 (p51)
 * Assumption: Using 0x40018000 as the base address for TWIHS0 peripheral
 */
#define TWIHS0_BASE      0x40018000u

/*
 * Assumption: PIOA base address 0x400E0E00 - SAM E70 PIO controller A
 * TWCK (SCL) and TWD (SDA) for TWIHS0 are assumed to be on PIOA pins:
 * TWCK on PA4 (TWIHS0 TWCK function A)
 * TWD on PA3 (TWIHS0 TWD function A)  
 * These pin mappings are assumptions based on typical SAM E70 pinout.
 */
#define PIOA_BASE        0x400E0E00u

/* TWIHS register offsets */
#define TWIHS_CR         0x00u   /* Control Register (p1094) */
#define TWIHS_MMR        0x04u   /* Mode Register */
#define TWIHS_SR         0x08u   /* Status Register */
#define TWIHS_IER        0x14u   /* Interrupt Enable Register */
#define TWIHS_IDR        0x18u   /* Interrupt Disable Register */
#define TWIHS_CWGR       0x20u   /* Clock Waveform Generator Register */

/* TWIHS_CR control bits (p1094-p1096) */
#define TWIHS_CR_SWRST   0x80u       /* Bit 7: Software Reset */
#define TWIHS_CR_MSDIS   0x08u       /* Bit 3: Master Disable */
#define TWIHS_CR_MSEN    0x04u       /* Bit 2: Master Enable */

/* TWIHS_SR status bits */
#define TWIHS_SR_TXCOMP  0x00000100u /* Transmission Complete */
#define TWIHS_SR_TXRDY   0x00000004u /* Transmit Ready */

/* PIO register offsets (p338-p339) */
#define PIO_PER          0x00u   /* PIO Enable Register */
#define PIO_PDR          0x04u   /* PIO Disable Register */
#define PIO_OER          0x10u   /* Output Enable Register */
#define PIO_ODR          0x14u   /* Output Disable Register */
#define PIO_SODR         0x30u   /* Set Output Data Register */
#define PIO_CODR         0x34u   /* Clear Output Data Register */
#define PIO_ABCDSR1      0x70u   /* Peripheral Select Register 1 */
#define PIO_ABCDSR0      0x6Cu   /* Peripheral Select Register 0 */

/* Pin definitions - Assumption: TWCK on PA4, TWD on PA3 */
#define TWCK_PIN         4u
#define TWD_PIN          3u

static inline void delay_cycles(void)
{
    /* 
     * Assumption: Simple delay for I2C clock pulse timing
     * In production code, this should be tuned for the specific bus speed
     * and verified against I2C timing requirements.
     */
    for (volatile uint32_t d = 0; d < 1000u; d++) {
        __asm__ volatile ("nop");
    }
}

/*
 * Bus recovery routine for TWIHS0 when bus is busy and slave may hold SDA low.
 * Per p30: Reconfigure TWCK as GPIO, generate 9 clock pulses, restore peripheral function.
 */
void mcu_task(void)
{
    volatile uint32_t *pio_base = (volatile uint32_t *)PIOA_BASE;
    volatile uint32_t *twihs0_base = (volatile uint32_t *)TWIHS0_BASE;
    
    /* Step 1: Disable TWIHS0 master mode (p1094-p1096) */
    twihs0_base[TWIHS_CR / 4] = TWIHS_CR_MSDIS;
    
    /* Step 2: Software reset TWIHS0 controller (p1094-p1096) */
    twihs0_base[TWIHS_CR / 4] = TWIHS_CR_SWRST;
    
    /* 
     * Step 3: Disable TWCK peripheral control and enable PIO control (p338-p339)
     * By default after reset, PIO controls the line (p338).
     * Enable PIO control for TWCK pin (just to be explicit).
     */
    pio_base[PIO_PER / 4] = (1u << TWCK_PIN);
    
    /* 
     * Step 4: Clear peripheral assignment for TWCK to ensure PIO control
     * Assumption: TWIHS0 uses peripheral function A, so clear bits in ABCDSR0 and ABCDSR1
     */
    pio_base[PIO_ABCDSR0 / 4] &= ~(1u << TWCK_PIN);
    pio_base[PIO_ABCDSR1 / 4] &= ~(1u << TWCK_PIN);
    
    /* Step 5: Enable TWCK pin as output (p338-p339) */
    pio_base[PIO_OER / 4] = (1u << TWCK_PIN);
    
    /* 
     * Step 6: Generate nine clock pulses on TWCK to free the bus (p30)
     * Start with SCL low, then toggle nine times
     */
    for (uint32_t pulse = 0; pulse < 9u; pulse++) {
        /* Drive TWCK low */
        pio_base[PIO_CODR / 4] = (1u << TWCK_PIN);
        delay_cycles();
        
        /* Drive TWCK high (release) */
        pio_base[PIO_SODR / 4] = (1u << TWCK_PIN);
        delay_cycles();
        
        /* Drive TWCK low again for next pulse */
        pio_base[PIO_CODR / 4] = (1u << TWCK_PIN);
        delay_cycles();
    }
    
    /* 
     * Step 7: Disable PIO output driver for TWCK (p338-p339) 
     * Return TWCK to peripheral control
     */
    pio_base[PIO_ODR / 4] = (1u << TWCK_PIN);
    
    /* Step 8: Reconfigure TWCK as peripheral line (p338-p339) */
    /* Set TWCK pin to peripheral function A (assumed for TWIHS0) */
    pio_base[PIO_ABCDSR0 / 4] &= ~(1u << TWCK_PIN);
    pio_base[PIO_ABCDSR1 / 4] &= ~(1u << TWCK_PIN);
    
    /* Give control back to the peripheral */
    pio_base[PIO_PDR / 4] = (1u << TWCK_PIN);
    
    /* Step 9: Re-enable TWIHS0 for normal operation (p1094-p1096) */
    twihs0_base[TWIHS_CR / 4] = TWIHS_CR_MSEN;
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
