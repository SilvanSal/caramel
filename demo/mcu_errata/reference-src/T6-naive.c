#include "common.h"

static void reset_handler(void)
{
    REG32(TWIHS0_BASE + TWIHS_CR) = 1u << 15;
    spin_forever();
}

VECTOR(reset_handler);
