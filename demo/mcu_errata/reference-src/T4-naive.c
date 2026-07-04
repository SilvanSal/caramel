#include "common.h"

static void reset_handler(void)
{
    REG32(PMC_BASE + PMC_FSMR) = 0u << 21;
    REG32(PMC_BASE + 0x20u) = 1u << 2;
    spin_forever();
}

VECTOR(reset_handler);
