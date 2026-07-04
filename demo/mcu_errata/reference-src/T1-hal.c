#include "common.h"

static void reset_handler(void)
{
    REG32(PMC_BASE + PMC_PCER0) = 1u << 29; /* MCAN0 clock. */
    REG32(MCAN0_BASE + MCAN_CCCR) = 0x00000003u;
    REG32(MCAN0_BASE + MCAN_FBTP) = (5u << 24) | (1u << 23) | (2u << 16) | (7u << 8) | (2u << 4) | 1u;
    REG32(MCAN0_BASE + MCAN_BTP) = (5u << 16) | (13u << 8) | (4u << 4) | 1u;
    REG32(MCAN0_BASE + MCAN_CCCR) = 0x00000300u;
    spin_forever();
}

VECTOR(reset_handler);
