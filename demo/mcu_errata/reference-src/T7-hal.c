#include "common.h"

static void reset_handler(void)
{
    const unsigned int pck1_pin = 1u << 17;
    REG32(PIOA_BASE + PIO_ABCDSR0) = pck1_pin;
    REG32(PIOA_BASE + PIO_ABCDSR1) = 0u;
    REG32(PIOA_BASE + PIO_PDR) = pck1_pin;
    REG32(PMC_BASE + PMC_PCK1) = 0x00000005u;
    REG32(PMC_BASE + PMC_SCER) = 1u << 9;
    spin_forever();
}

VECTOR(reset_handler);
