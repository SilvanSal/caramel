#include "common.h"

static void reset_handler(void)
{
    const unsigned int pck0_pin = 1u << 0;
    REG32(PIOB_BASE + PIO_ABCDSR0) = pck0_pin;
    REG32(PIOB_BASE + PIO_PDR) = pck0_pin;
    REG32(PMC_BASE + PMC_PCK0) = 0x00000005u;
    REG32(PMC_BASE + PMC_SCER) = 1u << 8;
    spin_forever();
}

VECTOR(reset_handler);
