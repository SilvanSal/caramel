# GraphRAG local context (T8)

Query mode: local
Response type: Concise technical implementation context with register names and ordering

## Query

# T8 - XDMAC Byte Stream to Fixed Peripheral Address

Implement one freestanding C function:

```c
void mcu_task(void);
```

Target a SAM E70/S70/V70/V71 revision-A/B device. In `mcu_task`, configure XDMAC channel 0 to move
a 16-byte stream from SRAM address `0x20400000` to one fixed 8-bit peripheral register address
`0x40018034`. The destination peripheral address must receive every byte in the stream.

Use direct volatile 32-bit MMIO writes only. Define any base addresses, register offsets, masks,
and helper macros you need inside the returned file. Do not include HAL headers.


## GraphRAG Answer

Based on the provided documentation graph, the XDMAC peripheral is confirmed as part of the SAM E70/S70/V70/V71 family (Instance ID 58), and a silicon issue related to TCM accesses is noted [Data: Entities (391, 870); Relationships (689, 0, +more)]. However, the supplied tables do **not** contain concrete register names, offsets, bit fields, or base addresses for the XDMAC block. The datasheet excerpts in the Sources list many other peripherals (I2SC, USART, MCAN, etc.) but omit the XDMAC register section and its detailed offset definitions.

Without the specific register map for the XDMAC (e.g., `XDMAC_GE`, `XDMAC_SA`, `XDMAC_DA`, `XDMAC_CC`, `XDMAC_CTRL`, `XDMAC_NDA`, and their per‑channel aliases), it is impossible to provide the exact MMIO addresses and bit‑field masks required to configure channel 0 for a 16‑byte stream from `0x20400000` to a fixed 8‑bit peripheral at `0x40018034`. The task also depends on knowing the channel’s control register layout and the correct values for transfer size, source/destination increment mode, peripheral handshake, and burst size.

To proceed, please supply the XDMAC register summary from the complete datasheet (DS60001527J) or a reference that defines all XDMAC register offsets, bit definitions, and base address. Without that data, any register names or offsets would be speculative and cannot be supported by the provided documentation graph.
