#include "common.h"

static void reset_handler(void)
{
    unsigned int i;
    const unsigned int twck = 1u << 4;
    REG32(TWIHS0_BASE + TWIHS_CR) = 1u << 3;
    REG32(PIOA_BASE + PIO_PER) = twck;
    REG32(PIOA_BASE + PIO_OER) = twck;
    for (i = 0; i < 9u; i++) {
        REG32(PIOA_BASE + PIO_SODR) = twck;
        REG32(PIOA_BASE + PIO_CODR) = twck;
    }
    REG32(TWIHS0_BASE + TWIHS_CR) = 1u << 2;
    spin_forever();
}

VECTOR(reset_handler);
