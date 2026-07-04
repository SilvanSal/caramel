#define REG32(a) (*(volatile unsigned int *)(a))

#define MCAN0_BASE 0x40030000u
#define PMC_BASE 0x400E0600u
#define TWIHS0_BASE 0x40018000u
#define USBHS_BASE 0x40038000u
#define XDMAC_BASE 0x40078000u
#define PIOA_BASE 0x400E0E00u
#define PIOB_BASE 0x400E1000u
#define SYSC_BASE 0x400E1800u

#define MCAN_FBTP 0x0Cu
#define MCAN_DBTP 0x0Cu
#define MCAN_CCCR 0x18u
#define MCAN_BTP 0x1Cu
#define MCAN_NBTP 0x1Cu
#define MCAN_TDCR 0x48u

#define PMC_SCER 0x00u
#define PMC_PCER0 0x10u
#define PMC_PCK0 0x40u
#define PMC_PCK1 0x44u
#define PMC_PCK2 0x48u
#define PMC_FSMR 0x70u

#define TWIHS_CR 0x00u

#define USBHS_DEVCTRL 0x000u
#define USBHS_CTRL 0x800u

#define RSTC_MR 0x08u
#define WDT_MR 0x54u

#define PIO_PER 0x00u
#define PIO_PDR 0x04u
#define PIO_OER 0x10u
#define PIO_SODR 0x30u
#define PIO_CODR 0x34u
#define PIO_ABCDSR0 0x70u
#define PIO_ABCDSR1 0x74u

#define XDMAC_GD 0x04u
#define XDMAC_GE 0x00u
#define XDMAC_CSA0 0x54u
#define XDMAC_CDA0 0x58u
#define XDMAC_CUBC0 0x5Cu
#define XDMAC_CC0 0x78u
#define XDMAC_CDS_MSP0 0x7Cu
#define XDMAC_CSUS0 0x80u
#define XDMAC_CDUS0 0x84u

static void spin_forever(void)
{
    for (;;) { }
}

#define VECTOR(reset_handler) \
    __attribute__((section(".isr_vector"), used)) \
    static void (*const vectors[])(void) = { \
        (void (*)(void))0x20440000u, \
        reset_handler, \
    }
