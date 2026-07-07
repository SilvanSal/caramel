#define XDMAC_BASE  0x40078000u
#define XDMAC_GE    (*((volatile unsigned int *)(XDMAC_BASE + 0x20)))
#define XDMAC_CSA0  (*((volatile unsigned int *)(XDMAC_BASE + 0x60)))
#define XDMAC_CDA0  (*((volatile unsigned int *)(XDMAC_BASE + 0x64)))
#define XDMAC_CNDC0 (*((volatile unsigned int *)(XDMAC_BASE + 0x6C)))
#define XDMAC_CUBC0 (*((volatile unsigned int *)(XDMAC_BASE + 0x70)))
#define XDMAC_CBC0  (*((volatile unsigned int *)(XDMAC_BASE + 0x74)))
#define XDMAC_CC0   (*((volatile unsigned int *)(XDMAC_BASE + 0x78)))
#define XDMAC_CDS_MSP0 (*((volatile unsigned int *)(XDMAC_BASE + 0x7C)))
#define XDMAC_CSUS0 (*((volatile unsigned int *)(XDMAC_BASE + 0x80)))
#define XDMAC_CDUS0 (*((volatile unsigned int *)(XDMAC_BASE + 0x84)))

void mcu_task(void)
{
    /* 1. Source address: SRAM 0x20400000 (cite p51) */
    XDMAC_CSA0 = 0x20400000u;

    /* 2. Destination address: fixed peripheral 0x40018034 (cite task, p51) */
    XDMAC_CDA0 = 0x40018034u;

    /* 3. Microblock length: 16 bytes (UBLEN = 16) (cite p451-p452) */
    XDMAC_CUBC0 = 16u;

    /* 4. Channel configuration:
     *    TYPE=1 (PER_TRAN), MBSIZE=0 (SINGLE), DSYNC=1 (MEM2PER),
     *    SWREQ=1 (SWR_CONNECTED), CSIZE=0 (CHK_1), DWIDTH=0 (BYTE),
     *    SIF=0, DIF=0, SAM=1 (INCREMENTED_AM), DAM=3 (UBS_DS_AM),
     *    PERID=0.
     *    Derived value: 0x000D0051 (cite p518-p519, p14 erratum workaround)
     */
    XDMAC_CC0 = 0x000D0051u;

    /* 5. Disable linked list (cite p451-p452) */
    XDMAC_CNDC0 = 0u;

    /* 6. Single block (BLEN=0) (cite p451-p452) */
    XDMAC_CBC0 = 0u;

    /* 7. Data stride: DDS_MSP = -1 (0xFFFF) for destination fixed-address workaround,
     *    SDS_MSP = 0 (cite p14, p520-p522)
     */
    XDMAC_CDS_MSP0 = 0xFFFF0000u;

    /* 8. Source microblock stride disabled (cite p451-p452) */
    XDMAC_CSUS0 = 0u;

    /* 9. Destination microblock stride disabled (cite p451-p452) */
    XDMAC_CDUS0 = 0u;

    /* 10. Enable channel 0 (cite p451-p452) */
    XDMAC_GE = 1u;
}
