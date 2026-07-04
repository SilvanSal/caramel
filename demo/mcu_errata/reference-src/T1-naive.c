#include "common.h"

static void reset_handler(void)
{
    REG32(PMC_BASE + PMC_PCER0) = 1u << 29;
    REG32(MCAN0_BASE + MCAN_CCCR) = 0x00000003u;
    REG32(MCAN0_BASE + MCAN_DBTP) = (2u << 16) | (14u << 8) | (5u << 4) | 2u | (1u << 23);
    REG32(MCAN0_BASE + MCAN_NBTP) = (3u << 25) | (5u << 16) | (63u << 8) | 15u;
    REG32(MCAN0_BASE + MCAN_TDCR) = (5u << 8);
    REG32(MCAN0_BASE + MCAN_CCCR) = 0x00000300u;
    spin_forever();
}

VECTOR(reset_handler);
