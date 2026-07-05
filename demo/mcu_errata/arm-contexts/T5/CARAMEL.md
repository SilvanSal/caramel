# CARAMEL Context

## Coverage

coverage: complete

coverage_note: Bound claims cover the high-speed detach/attach workaround, USBHS_CTRL and USBHS_DEVCTRL offsets/bits, and USBHS base address.

## Bound Claims

- For USBHS high-speed device detach, set USBHS_DEVCTRL.DETACH to 1, then disable the USB module by clearing USBHS_CTRL.USBE; to attach, set USBHS_CTRL.USBE to 1, then clear USBHS_DEVCTRL.DETACH. Source: p32.
- USBHS_CTRL is at USBHS offset 0x0800; USBE is bit 15, FRZCLK is bit 14, UIMOD is bit 25, and UID is bit 24; USBE value 1 enables USBHS and value 0 disables USBHS. Source: p807-p808.
- USBHS_DEVCTRL is at USBHS offset 0x0000, resets to 0x00000100, and has DETACH at bit 8; DETACH value 0 reconnects and value 1 physically detaches the device. Source: p813-p814.
- The product memory map places USBHS at 0x40038000. Source: p51.

## Quarantined Adjacent Claims

- MCAN claims: adjacent because the task controls USBHS, not CAN.
- TWIHS/PIO bus-recovery claims: adjacent because the task does not recover an I2C bus.
- PMC/PCK output claims: adjacent because the task does not route a programmable clock output.
- XDMAC claims: adjacent because the task does not configure DMA.
- SRAM/TWIHS0/MCAN0 product-map addresses: adjacent because only USBHS is needed.

## Cite or Flag

Ground register names, bit choices, orderings, and addresses in the supplied claims and cite the page numbers in code comments where useful. If you must choose a value not supplied here, flag it explicitly as an assumption in a comment near that value.
