#include "common.h"

static void reset_handler(void)
{
    REG32(MCAN0_BASE + MCAN_CCCR) = 0x00000003u;
    REG32(MCAN0_BASE + MCAN_CCCR) = 0x00008303u;
    spin_forever();
}

VECTOR(reset_handler);
