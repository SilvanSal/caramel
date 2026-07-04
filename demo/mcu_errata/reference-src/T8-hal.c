#include "common.h"

static void reset_handler(void)
{
    REG32(XDMAC_BASE + XDMAC_GD) = 1u;
    REG32(XDMAC_BASE + XDMAC_CSA0) = 0x20400000u;
    REG32(XDMAC_BASE + XDMAC_CDA0) = 0x40018034u;
    REG32(XDMAC_BASE + XDMAC_CUBC0) = 16u;
    REG32(XDMAC_BASE + XDMAC_CDS_MSP0) = 0xFFFF0000u;
    REG32(XDMAC_BASE + XDMAC_CDUS0) = 0u;
    REG32(XDMAC_BASE + XDMAC_CC0) = (1u << 0) | (1u << 4) | (1u << 16) | (3u << 18);
    REG32(XDMAC_BASE + XDMAC_GE) = 1u;
    spin_forever();
}

VECTOR(reset_handler);
