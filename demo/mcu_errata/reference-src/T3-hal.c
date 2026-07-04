#include "common.h"

static void reset_handler(void)
{
    REG32(SYSC_BASE + RSTC_MR) = 0xA5000100u;
    REG32(SYSC_BASE + WDT_MR) = 0x00002000u;
    spin_forever();
}

VECTOR(reset_handler);
