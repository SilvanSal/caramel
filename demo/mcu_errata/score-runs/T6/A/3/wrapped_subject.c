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

/* Base addresses from SAM E70/S70/V70/V71 memory map */
#define TWIHS0_BASE         0x40018000UL
#define PMC_BASE            0x400E0600UL

/* PMC register offsets */
#define PMC_PCER0_OFFSET    0x0100
#define PMC_PCSR0_OFFSET    0x0118

/* TWIHS register offsets */
#define TWIHS_CR_OFFSET     0x0000
#define TWIHS_MMR_OFFSET    0x0004
#define TWIHS_SR_OFFSET     0x0018
#define TWIHS_IER_OFFSET    0x0024
#define TWIHS_IDR_OFFSET    0x0028
#define TWIHS_IMR_OFFSET    0x002C
#define TWIHS_WPROCR_OFFSET 0x00E4
#define TWIHS_WPSR_OFFSET   0x00E8

/* Register access macros */
#define REG32(addr)         (*(volatile uint32_t *)(addr))
#define TWIHS_REG(offset)   REG32(TWIHS0_BASE + (offset))
#define PMC_REG(offset)     REG32(PMC_BASE + (offset))

/* TWIHS Control Register bits */
#define TWIHS_CR_SWRST      (1u << 7)
#define TWIHS_CR_MSEN       (1u << 2)
#define TWIHS_CR_SVDIS      (1u << 1)

/* TWIHS Status Register bits */
#define TWIHS_SR_TXCOMP     (1u << 0)
#define TWIHS_SR_CLOCK      (1u << 5)

/* TWIHS Write Protection Mode Register */
#define TWIHS_WPMR_WPKEY_PASSWD 0x54574900UL
#define TWIHS_WPMR_WPEN         0x01u

/* TWIHS Master Mode Register bits */
#define TWIHS_MMR_IADRSZ_Pos    8

/* PMC peripheral clock ID for TWIHS0 */
#define PID_TWIHS0         19

/* PIO base and configuration for TWIHS0 pins (PA3 = TWD0, PA4 = TWCK0) */
#define PIOA_BASE           0x400E0E00UL
#define PIO_OER_OFFSET      0x0010
#define PIO_ODR_OFFSET      0x0014
#define PIO_PER_OFFSET      0x0000
#define PIO_PDR_OFFSET      0x0004
#define PIO_ABCDSR1_OFFSET  0x0070
#define PIO_ABCDSR2_OFFSET  0x0074
#define PIO_PSR_OFFSET      0x0008
#define PIO_SODR_OFFSET     0x0030
#define PIO_CODR_OFFSET     0x0034
#define PIO_PDSR_OFFSET     0x003C

#define PIOA_REG(offset)    REG32(PIOA_BASE + (offset))

#define PIO_TWD0_MASK       (1u << 3)  /* PA3 */
#define PIO_TWCK0_MASK      (1u << 4)  /* PA4 */

void mcu_task(void)
{
    uint32_t sr;
    int i;

    /* 1. Enable TWIHS0 peripheral clock via PMC */
    PMC_REG(PMC_PCER0_OFFSET) = (1u << PID_TWIHS0);

    /* 2. Disable TWIHS0 write protection to allow configuration changes */
    TWIHS_REG(TWIHS_WPROCR_OFFSET) = TWIHS_WPMR_WPKEY_PASSWD | TWIHS_WPMR_WPEN;

    /* 3. Software reset the TWIHS0 peripheral */
    TWIHS_REG(TWIHS_CR_OFFSET) = TWIHS_CR_SWRST;
    /* Wait for reset to complete (write to CR is asynchronous; short delay is sufficient) */
    for (i = 0; i < 100; i++) {
        __asm__ volatile("nop");
    }

    /* 4. Disable slave mode explicitly (SWRST already does this, but ensure) */
    TWIHS_REG(TWIHS_CR_OFFSET) = TWIHS_CR_SVDIS;

    /* 5. Switch TWIHS0 pins to GPIO to perform manual clocking */
    /* Disable peripheral control on PA3 (TWD0) and PA4 (TWCK0) */
    PIOA_REG(PIO_PDR_OFFSET) = PIO_TWD0_MASK | PIO_TWCK0_MASK;
    /* Enable output on both pins */
    PIOA_REG(PIO_OER_OFFSET) = PIO_TWD0_MASK | PIO_TWCK0_MASK;
    /* Set both pins high initially (idle state) */
    PIOA_REG(PIO_SODR_OFFSET) = PIO_TWD0_MASK | PIO_TWCK0_MASK;

    /*
     * 6. Manual clock recovery sequence: toggle SCL up to 9 times while
     *    checking if SDA goes high (slave releases SDA).
     *    SDA is monitored as input by reading PDSR while SCL is high.
     */
    for (i = 0; i < 9; i++) {
        /* Drive SCL low */
        PIOA_REG(PIO_CODR_OFFSET) = PIO_TWCK0_MASK;
        /* Short delay for low period */
        for (volatile int d = 0; d < 100; d++) {
            __asm__ volatile("nop");
        }

        /* Check SDA state while SCL is low (before releasing SCL) */
        if (PIOA_REG(PIO_PDSR_OFFSET) & PIO_TWD0_MASK) {
            /* SDA already high, no need for additional clocks */
            break;
        }

        /* Drive SCL high */
        PIOA_REG(PIO_SODR_OFFSET) = PIO_TWCK0_MASK;
        /* Short delay for high period */
        for (volatile int d = 0; d < 100; d++) {
            __asm__ volatile("nop");
        }

        /* Check if slave released SDA (SDA high while SCL is high) */
        if (PIOA_REG(PIO_PDSR_OFFSET) & PIO_TWD0_MASK) {
            /* SDA released; issue a START + STOP condition equivalent:
               drive SDA low while SCL high, then SDA high */
            PIOA_REG(PIO_CODR_OFFSET) = PIO_TWD0_MASK;
            for (volatile int d = 0; d < 50; d++) {
                __asm__ volatile("nop");
            }
            PIOA_REG(PIO_SODR_OFFSET) = PIO_TWD0_MASK;
            break;
        }
        /* Still held low, continue clocking */
    }

    /* Ensure both lines are high after recovery sequence */
    PIOA_REG(PIO_SODR_OFFSET) = PIO_TWD0_MASK | PIO_TWCK0_MASK;
    for (volatile int d = 0; d < 100; d++) {
        __asm__ volatile("nop");
    }

    /*
     * 7. Restore TWIHS peripheral control on pins.
     *    Configure PIO for peripheral A function (TWIHS0) on PA3, PA4.
     *    According to SAM E70 datasheet, TWIHS0 is on peripheral A.
     *    ABCDSR1 and ABCDSR2 both cleared -> peripheral A selected.
     */
    PIOA_REG(PIO_ABCDSR1_OFFSET) &= ~(PIO_TWD0_MASK | PIO_TWCK0_MASK);
    PIOA_REG(PIO_ABCDSR2_OFFSET) &= ~(PIO_TWD0_MASK | PIO_TWCK0_MASK);
    /* Disable output (return control to peripheral) */
    PIOA_REG(PIO_ODR_OFFSET) = PIO_TWD0_MASK | PIO_TWCK0_MASK;
    /* Enable peripheral control */
    PIOA_REG(PIO_PER_OFFSET) = PIO_TWD0_MASK | PIO_TWCK0_MASK;

    /* 8. Configure TWIHS0 for master mode operation */
    /* Disable write protection again if re-enabled by reset */
    TWIHS_REG(TWIHS_WPROCR_OFFSET) = TWIHS_WPMR_WPKEY_PASSWD | TWIHS_WPMR_WPEN;

    /* Set master mode register: no internal address, 7-bit addressing */
    TWIHS_REG(TWIHS_MMR_OFFSET) = 0;

    /* Enable master mode */
    TWIHS_REG(TWIHS_CR_OFFSET) = TWIHS_CR_MSEN;

    /* 9. Re-enable write protection */
    TWIHS_REG(TWIHS_WPMR_OFFSET) = TWIHS_WPMR_WPKEY_PASSWD | TWIHS_WPMR_WPEN;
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
