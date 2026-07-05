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

/* Base addresses (from CARAMEL: p51 for TWIHS0, PIO assumed) */
#define TWIHS0_BASE  0x40018000u
/* Assumption: PIO controller for TWIHS0 pins (PA3/PA4 for TWCK/TWD on SAM E70 Xplained).
   This is a reasonable default for the MCU family; actual pins may differ per board. */
#define PIOA_BASE    0x400E0E00u

/* TWIHS register offsets (from CARAMEL: p1094-p1096) */
#define TWIHS_CR     0x0000u
#define TWIHS_SR     0x000Cu

/* TWIHS_CR bits */
#define TWIHS_CR_SWRST  (1u << 7)
#define TWIHS_CR_MSDIS  (1u << 3)
#define TWIHS_CR_MSEN   (1u << 2)
/* CLEAR bit is erratum-affected during bus busy; not used for recovery (CARAMEL: p30) */
#define TWIHS_CR_CLEAR  (1u << 15)

/* TWIHS_SR bits */
#define TWIHS_SR_TXCOMP (1u << 0)
#define TWIHS_SR_CLOCK  (1u << 4)
/* Bus busy indicators: SDA low when arbitration lost or bus busy; 
   only SDA-low check is strictly needed; we poll both TXCOMP and CLOCK or a combination.
   Bus busy is typically indicated by TWIHS_SR lines but we do a software timeout on SDA release. */

/* PIO register offsets (from CARAMEL: p338-p339) */
#define PIO_PER       0x0000u
#define PIO_PDR       0x0004u
#define PIO_OER       0x0010u
#define PIO_ODR       0x0014u
#define PIO_SODR      0x0030u
#define PIO_CODR      0x0034u
#define PIO_PDSR      0x003Cu
#define PIO_ABCDSR0   0x0070u
#define PIO_ABCDSR1   0x0074u

/* Assumption: TWCK on PA4, TWD on PA3. 
   These are the typical pins for TWIHS0 peripheral A on SAM E70. */
#define TWIHS0_TWCK_PIN  4u
#define TWIHS0_TWD_PIN   3u
#define TWIHS0_PERIPH_A  0u   /* Select peripheral A for TWIHS0 on both pins */

/* GPIO masks */
#define TWCK_MASK  (1u << TWIHS0_TWCK_PIN)
#define TWD_MASK   (1u << TWIHS0_TWD_PIN)

/* Bus recovery constants */
#define RECOVERY_CLOCKS 9u
#define LOOP_TIMEOUT    100000u

/* Helper to write 32-bit MMIO */
static inline void mmio_write32(uintptr_t addr, uint32_t value) {
    *(volatile uint32_t *)addr = value;
}

/* Helper to read 32-bit MMIO */
static inline uint32_t mmio_read32(uintptr_t addr) {
    return *(volatile uint32_t *)addr;
}

/* Reconfigure TWCK and TWD as GPIO outputs */
static void twi_pins_to_gpio(void) {
    /* Disable TWIHS first */
    mmio_write32(TWIHS0_BASE + TWIHS_CR, TWIHS_CR_MSDIS);
    /* Reset TWIHS to clear internal state */
    mmio_write32(TWIHS0_BASE + TWIHS_CR, TWIHS_CR_SWRST);

    /* Enable PIO control on both pins (PIO_PER) */
    mmio_write32(PIOA_BASE + PIO_PER, TWCK_MASK | TWD_MASK);
    /* Disable peripheral control on both pins (PIO_PDR not needed after reset, but safe) */

    /* Clear any peripheral selection in ABCDSR0/1: ABCDSR0 bit n controls periph A/B, 
       ABCDSR1 bit n controls periph C/D. Set to zero for peripheral A. */
    mmio_write32(PIOA_BASE + PIO_ABCDSR0, 
                 mmio_read32(PIOA_BASE + PIO_ABCDSR0) & ~(TWCK_MASK | TWD_MASK));
    mmio_write32(PIOA_BASE + PIO_ABCDSR1, 
                 mmio_read32(PIOA_BASE + PIO_ABCDSR1) & ~(TWCK_MASK | TWD_MASK));

    /* Enable output driver on TWCK (clock pulsing). TWD is left as input with pull-up
       to sense releases; we do not drive TWD. */
    mmio_write32(PIOA_BASE + PIO_OER, TWCK_MASK);
    mmio_write32(PIOA_BASE + PIO_ODR, TWD_MASK); /* TWD remains input */
    /* Ensure TWCK starts high (set output data) */
    mmio_write32(PIOA_BASE + PIO_SODR, TWCK_MASK);
}

/* Generate nine software clock pulses on TWCK to unstick slave */
static void generate_clock_pulses(void) {
    for (int i = 0; i < RECOVERY_CLOCKS; i++) {
        /* Drive TWCK low */
        mmio_write32(PIOA_BASE + PIO_CODR, TWCK_MASK);
        /* Short delay: not specified, assume immediate is fine; 
           add a small volatile loop for deglitching if needed. 
           Here we just ensure the write takes effect. */
        uint32_t delay = 10;
        while (delay--) { __asm__ volatile("nop"); }
        /* Release TWCK high */
        mmio_write32(PIOA_BASE + PIO_SODR, TWCK_MASK);
        delay = 10;
        while (delay--) { __asm__ volatile("nop"); }
    }
}

/* Check if SDA (TWD) is released (high). Assumption: pin has pull-up. */
static int is_sda_high(void) {
    return (mmio_read32(PIOA_BASE + PIO_PDSR) & TWD_MASK) != 0;
}

/* Restore TWIHS peripheral control on pins and re-enable master mode */
static void restore_twi(void) {
    /* Disable PIO output on TWCK, return both pins to peripheral control */
    mmio_write32(PIOA_BASE + PIO_ODR, TWCK_MASK); /* Not strictly necessary before PIO_PDR */
    /* Move both pins back to peripheral A (TWIHS0).
       PIO_PDR enables peripheral control; ABCDSR already cleared (periph A). */
    mmio_write32(PIOA_BASE + PIO_PDR, TWCK_MASK | TWD_MASK);

    /* Re-enable TWIHS master mode */
    mmio_write32(TWIHS0_BASE + TWIHS_CR, TWIHS_CR_MSEN);
}

void mcu_task(void)
{
    /* 1. Check if bus is busy: simply attempt recovery regardless,
       or optionally poll SDA. Here we directly start recovery as per task
       description: "bus is busy and a slave may be holding SDA low". */

    /* 2. Reconfigure TWCK/TWD as GPIO */
    twi_pins_to_gpio();

    /* 3. Pulse clock to free slave */
    generate_clock_pulses();

    /* 4. Wait for SDA to go high (with timeout) */
    uint32_t timeout = LOOP_TIMEOUT;
    while (!is_sda_high() && (timeout > 0)) {
        timeout--;
        __asm__ volatile("nop");
    }

    /* 5. Restore TWIHS0 peripheral control and re-enable master */
    restore_twi();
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
