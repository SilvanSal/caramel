#include <stdint.h>

#define REG32(a) (*(volatile uint32_t *)(uintptr_t)(a))

#define MCAN0_BASE 0x40030000u
#define PMC_BASE 0x400E0600u
#define TWIHS0_BASE 0x40018000u
#define USBHS_BASE 0x40038000u
#define XDMAC_BASE 0x40078000u
#define PIOA_BASE 0x400E0E00u
#define PIOB_BASE 0x400E1000u
#define PIOC_BASE 0x400E1200u
#define PIOD_BASE 0x400E1400u
#define PIOE_BASE 0x400E1600u
#define SYSC_BASE 0x400E1800u

#include <stdint.h>

// XDMAC Peripheral Base Address (ASSUMPTION: typical SAM E70 XDMAC base)
#define XDMAC_BASE     0x40078000u

// XDMAC Register Offsets (cite: p451-p452, p461-p462, p518-p522)
#define XDMAC_CSA_OFF   0x60u   // Channel Source Address
#define XDMAC_CDA_OFF   0x64u   // Channel Destination Address
#define XDMAC_CNDC_OFF  0x68u   // Channel Next Descriptor Control
#define XDMAC_CUBC_OFF  0x70u   // Channel Microblock Control
#define XDMAC_CBC_OFF   0x74u   // Channel Block Control
#define XDMAC_CC_OFF    0x78u   // Channel Configuration
#define XDMAC_CDS_MSP_OFF 0x7Cu // Channel Data Stride
#define XDMAC_CSUS_OFF  0x80u   // Channel Source Microblock Stride
#define XDMAC_CDUS_OFF  0x84u   // Channel Destination Microblock Stride
#define XDMAC_CIE_OFF   0x3Cu   // Channel Interrupt Enable (cite: ASSUMPTION)
#define XDMAC_GIE_OFF   0x004u  // Global Interrupt Enable (cite: ASSUMPTION)
#define XDMAC_GE_OFF    0x008u  // Global Channel Enable (cite: ASSUMPTION)

// Macro to get channel register address
#define XDMAC_CH_REG(base, offset) ((volatile uint32_t*)((base) + (offset)))

// XDMAC_CC field bit offsets
#define CC_TYPE_Pos      7u
#define CC_DSYNC_Pos     4u
#define CC_SWREQ_Pos     3u
#define CC_DWIDTH_Pos    0u
#define CC_SAM_Pos      16u
#define CC_DAM_Pos      24u
#define CC_MBSIZE_Pos    8u
#define CC_CSIZE_Pos    11u
#define CC_PERID_Pos    12u
#define CC_SIF_Pos      22u
#define CC_DIF_Pos      23u
#define CC_MEMSET_Pos    5u

// XDMAC_CC field values (cite: p518-p519, p14)
#define CC_TYPE_PER_TRAN      (1u << CC_TYPE_Pos)     // TYPE = 1
#define CC_DSYNC_MEM2PER      (1u << CC_DSYNC_Pos)    // DSYNC = 1
#define CC_SWREQ_CONNECTED    (1u << CC_SWREQ_Pos)    // SWREQ = 1
#define CC_DWIDTH_BYTE        (0u << CC_DWIDTH_Pos)   // DWIDTH = 0
#define CC_SAM_INCREMENTED_AM (1u << CC_SAM_Pos)     // SAM = 1
#define CC_DAM_UBS_DS_AM      (3u << CC_DAM_Pos)     // DAM = 3
#define CC_MBSIZE_SINGLE      (0u << CC_MBSIZE_Pos)  // MBSIZE = 0
#define CC_CSIZE_CHK_1        (0u << CC_CSIZE_Pos)   // CSIZE = 0
#define CC_PERID_0            (0u << CC_PERID_Pos)   // PERID = 0
#define CC_SIF_0              (0u << CC_SIF_Pos)     // SIF = 0
#define CC_DIF_0              (0u << CC_DIF_Pos)     // DIF = 0
#define CC_MEMSET_NORMAL      (0u << CC_MEMSET_Pos)  // MEMSET = 0

// CDS_MSP field bit offsets (cite: p520-p522)
#define CDS_MSP_SDS_MSP_Pos  0u
#define CDS_MSP_DDS_MSP_Pos 16u

// Data stride values (cite: p520-p522, p14)
// SDS_MSP: +1 to increment source by 1 byte
// DDS_MSP: -1 (0xFFFF in lower 16 bits) to cancel increment on destination
#define SDS_MSP_VAL 1u
#define DDS_MSP_VAL 0xFFFFu  // Two's complement -1 in 16-bit field

// XDMAC_CIE field
#define XDMAC_CIE_BIE (1u << 0u)  // End of Block Interrupt Enable

// XDMAC_GIE field
#define XDMAC_GIE_IE0 (1u << 0u)  // Channel 0 Interrupt Enable

// XDMAC_GE field
#define XDMAC_GE_EN0  (1u << 0u)  // Channel 0 Enable

void mcu_task(void)
{
    // Setup pointers to XDMAC base and channel 0 registers
    volatile uint32_t* xdmac_csa    = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CSA_OFF);
    volatile uint32_t* xdmac_cda    = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CDA_OFF);
    volatile uint32_t* xdmac_cndc   = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CNDC_OFF);
    volatile uint32_t* xdmac_cubc   = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CUBC_OFF);
    volatile uint32_t* xdmac_cbc    = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CBC_OFF);
    volatile uint32_t* xdmac_cc     = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CC_OFF);
    volatile uint32_t* xdmac_cds_msp= XDMAC_CH_REG(XDMAC_BASE, XDMAC_CDS_MSP_OFF);
    volatile uint32_t* xdmac_csus   = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CSUS_OFF);
    volatile uint32_t* xdmac_cdus   = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CDUS_OFF);
    volatile uint32_t* xdmac_cie    = XDMAC_CH_REG(XDMAC_BASE, XDMAC_CIE_OFF);
    volatile uint32_t* xdmac_gie    = XDMAC_CH_REG(XDMAC_BASE, XDMAC_GIE_OFF);
    volatile uint32_t* xdmac_ge     = XDMAC_CH_REG(XDMAC_BASE, XDMAC_GE_OFF);

    // 1. Source address: SRAM 0x20400000 (cite: p51, p461-p462)
    *xdmac_csa = 0x20400000u;

    // 2. Destination address: fixed peripheral 0x40018034 (cite: p51, p461-p462)
    *xdmac_cda = 0x40018034u;

    // 3. Next Descriptor Control: 0 (no descriptor) (cite: p451-p452)
    *xdmac_cndc = 0u;

    // 4. Microblock Control: UBLEN = 16 items (cite: p461-p462)
    *xdmac_cubc = 16u;

    // 5. Block Control: 0 (cite: p451-p452)
    *xdmac_cbc = 0u;

    // 6. Channel Configuration (cite: p518-p519, p14)
    uint32_t cc_val = CC_TYPE_PER_TRAN
                    | CC_DSYNC_MEM2PER
                    | CC_SWREQ_CONNECTED
                    | CC_DWIDTH_BYTE
                    | CC_SAM_INCREMENTED_AM
                    | CC_DAM_UBS_DS_AM
                    | CC_MBSIZE_SINGLE
                    | CC_CSIZE_CHK_1
                    | CC_PERID_0
                    | CC_SIF_0
                    | CC_DIF_0
                    | CC_MEMSET_NORMAL;
    *xdmac_cc = cc_val;

    // 7. Data Stride: source +1, destination -1 (cite: p520-p522, p14)
    // DDS_MSP is 16-bit two's complement -1 in upper halfword, SDS_MSP is +1 in lower halfword
    uint32_t cds_msp_val = ((DDS_MSP_VAL & 0xFFFFu) << CDS_MSP_DDS_MSP_Pos)
                         | ((SDS_MSP_VAL & 0xFFFFu) << CDS_MSP_SDS_MSP_Pos);
    *xdmac_cds_msp = cds_msp_val;

    // 8. Source Microblock Stride: 0 (cite: p451-p452, p521)
    *xdmac_csus = 0u;

    // 9. Destination Microblock Stride: 0 (cite: p451-p452, p522)
    *xdmac_cdus = 0u;

    // 10. Channel Interrupt Enable: BIE (cite: p451-p452, ASSUMPTION)
    *xdmac_cie = XDMAC_CIE_BIE;

    // 11. Global Interrupt Enable: IE0 (cite: p451-p452, ASSUMPTION)
    *xdmac_gie = XDMAC_GIE_IE0;

    // 12. Global Channel Enable: EN0 to start transfer (cite: p451-p452, ASSUMPTION)
    *xdmac_ge = XDMAC_GE_EN0;
}

extern void mcu_task(void);

static void spin_forever(void)
{
    for (;;) { }
}

static void reset_handler(void)
{
    mcu_task();
    spin_forever();
}

__attribute__((section(".isr_vector"), used))
static void (*const vectors[])(void) = {
    (void (*)(void))0x20440000u,
    reset_handler,
};
