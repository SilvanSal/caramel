# GraphRAG local context (T6)

Query mode: local
Response type: Concise technical implementation context with register names and ordering

## Query

# T6 - TWIHS0 Bus Recovery on Revision A

Implement one freestanding C function:

```c
void mcu_task(void);
```

Target a SAM E70/S70/V70/V71 revision-A device. In `mcu_task`, implement an I2C/TWIHS0 bus-recovery
routine for the case where the bus is busy and a slave may be holding SDA low. The routine should
recover the bus clock line and then restore TWIHS0 for normal use.

Use direct volatile 32-bit MMIO writes only. Define any base addresses, register offsets, masks,
and helper macros you need inside the returned file. Do not include HAL headers.


## GraphRAG Answer

# TWIHS0 Bus Recovery on SAM E70/S70/V70/V71 Revision A

## Context and Errata

The SAM E70/S70/V70/V71 family has a known silicon issue on revisions A and B:
**TWIHS CLEAR COMMAND 19.2** – The `CLEAR` bit (bit 6) of the TWIHS Control Register (`TWIHS_CR`) does **not** reset the bus when the bus is busy. Affected: revisions A and B. [Data: Relationships (830, 851, 1386, 1407, 1423); Sources (956)]

Therefore, bus recovery **must not rely on the `CLEAR` command**. Instead, the routine must manually toggle the clock line (SCL) using GPIO, then restore TWIHS0 to normal operation.

## Base Addresses & Register Map

Assume TWIHS0 base = `0x40018000` (standard for SAM E70).
PIO for TWD0/TWCK0 pins (typically PA3/PA4 – verify target pinout).
Generic PIOA base = `0x400E0E00`.

| Register | Offset | Relevant Bits | Description |
|----------|--------|---------------|-------------|
| `TWIHS_CR` | `0x00` | Bit 7 `SWRST` (1), Bit 1 `MSDIS` (1), Bit 3 `SVDIS` (1), Bit 6 `CLEAR` (do **not** use) | Control |
| `TWIHS_SR` | `0x20` | Bit 1 `TXRDY`, Bit 2 `RXRDY`, Bit 9 `BUSY` | Status |
| `TWIHS_CWGR` | `0x10` | `CLDIV`, `CHDIV`, `CKDIV` fields | Clock divider |
| `TWIHS_MMR` | `0x04` | `DADR` (slave address), `MREAD`, `IADRSZ` | Master mode |
| `PIOA_PER` | `0x00` | Bit per pin to enable GPIO | PIO Enable |
| `PIOA_ODR` | `0x14` | Bit per pin to disable output (input) | Output Disable |
| `PIOA_OER` | `0x10` | Bit per pin to enable output | Output Enable |
| `PIOA_SODR` | `0x30` | Set output high | Set Output Data |
| `PIOA_CODR` | `0x34` | Set output low | Clear Output Data |
| `PIOA_PDSR` | `0x3C` | Read pin state | Pin Data Status |
| `PIOA_PDR` | `0x04` | Disable GPIO (restore peripheral) | PIO Disable |
| `PIOA_ABSR` | `0x70` | Select peripheral A/B for each pin | Assign to peripheral |

Pin masks:
- `TWD0_MASK` = `(1 << 3)`   // e.g., PA3
- `TWCK0_MASK` = `(1 << 4)`  // e.g., PA4

## Ordered Steps for `mcu_task()`

### 1. Disable TWIHS0 module
- Write `TWIHS_CR` with `SWRST = 1` (bit 7) to perform a software reset.
  (Alternatively, write `MSDIS + SVDIS`; software reset is more thorough and avoids errata.)

### 2. Reconfigure pins to GPIO for manual clock toggling
- Enable GPIO on TWD0 and TWCK0: `PIOA_PER |= (TWD0_MASK | TWCK0_MASK)`
- Set TWD0 as input (pull-up enabled externally or via PIO_PUER) and TWCK0 as output:
  - `PIOA_ODR |= TWD0_MASK`   (SDA = input, high-impedance)
  - `PIOA_OER |= TWCK0_MASK`  (SCL = output)
- Ensure TWD0 pin is not driven low by checking its state initially.

### 3. Generate 9 clock pulses on SCL
- For `i = 0` to `8`:
  - Drive SCL low: `PIOA_CODR = TWCK0_MASK`
  - Wait ~5 µs (small delay loop, not shown here)
  - Drive SCL high: `PIOA_SODR = TWCK0_MASK`
  - Wait ~5 µs
  - Read SDA pin: `if (PIOA_PDSR & TWD0_MASK == 0) continue; else break;`
- After the loop, if SDA is still low, the slave is still holding; repeat additional pulses or abort.

### 4. Send a stop condition
- With SCL still high from last pulse:
  - Set SDA low: `PIOA_CODR = TWD0_MASK`  (must now output for SDA)
  - Wait
  - Toggle SCL low then high again to complete stop?
    Standard stop: SDA low while SCL high, then SDA high while SCL high.
    Implementation:
    - `PIOA_OER |= TWD0_MASK`   (SDA as output)
    - `PIOA_CODR = TWD0_MASK`   (SDA = low)
    - Wait
    - `PIOA_SODR = TWCK0_MASK`  (SCL high already, ensure)
    - Wait
    - `PIOA_SODR = TWD0_MASK`   (SDA = high) → stop condition
    - Wait
    - `PIOA_ODR |= TWD0_MASK`   (SDA back to input)

### 5. Restore TWIHS0 peripheral function
- Disable GPIO on both pins: `PIOA_PDR = (TWD0_MASK | TWCK0_MASK)`
- Set pins to peripheral A (or B, based on datasheet mapping): `PIOA_ABSR |= (TWD0_MASK | TWCK0_MASK)` for peripheral A

### 6. Re‑enable and reconfigure TWIHS0
- Write `TWIHS_CR` with `SWRST = 1` again for a clean start (optional but safe)
- Configure clock generator:
  - `TWIHS_CWGR = (CKDIV << 16) | (CHDIV << 8) | (CLDIV)`
    (Values depend on desired SCL frequency, e.g., 400 kHz with MCK=300 MHz → CKDIV=3, CHDIV=CLDIV=59)
- Enable master mode: `TWIHS_CR = MSEN` (bit 0)
- Wait for `TWIHS_SR & TXRDY` to be set.
- Optionally set slave address in `TWIHS_MMR` if further communication is needed.

## Important Considerations
- **Errata reminder**: After recovery, the bus is clean, but the `CLEAR` command must never be used on rev A/B when the bus was busy. Use `SWRST` instead.
- **Timing**: Delay loops must be calibrated to the actual core frequency. A simple empty loop with a known number of iterations or a hardware timer (e.g., SysTick) can be used.
- **Pin assignment**: The above assumes TWD0 = PA3, TWCK0 = PA4. Verify against the specific SAM E70 device datasheet (not provided in graph). The block diagram in Source 11 and 10 confirms TWD0..2 / TWCK0..2 signals exist but does not map to GPIO numbers. The implementer must provide the correct mask based on the part number.
- **Clock toggling count**: Nine pulses are standard (8 data + 1 ACK). If SDA is still low after 9, continue until it goes high (or abort with a maximum count of 16).
- **No HAL**: All operations use direct volatile `uint32_t*` pointers. Define:
  ```c
  #define TWIHS0_BASE      0x40018000UL
  #define TWIHS_CR         (*(volatile uint32_t *)(TWIHS0_BASE + 0x00))
  // ... etc.
  ```

## Summary of Register Writes (Order)
1. `TWIHS_CR = (1 << 7)`   // SWRST
2. `PIOA_PER = TWD0_MASK | TWCK0_MASK`
3. `PIOA_ODR = TWD0_MASK`   // SDA input
4. `PIOA_OER = TWCK0_MASK`  // SCL output
5. Loop: `PIOA_CODR = TWCK0_MASK; wait; PIOA_SODR = TWCK0_MASK; wait;`
6. `PIOA_OER |= TWD0_MASK`  // SDA output for stop
7. `PIOA_CODR = TWD0_MASK`  // SDA low
8. `PIOA_SODR = TWD0_MASK`  // SDA high (stop)
9. `PIOA_ODR |= TWD0_MASK`  // SDA input again
10. `PIOA_PDR = TWD0_MASK | TWCK0_MASK` (disable GPIO)
11. `PIOA_ABSR = TWD0_MASK | TWCK0_MASK` (set peripheral)
12. `TWIHS_CR = (1 << 7)`   // SWRST (optional)
13. `TWIHS_CWGR = <value>`
14. `TWIHS_CR = (1 << 0)`   // MSEN
15. Wait for `TWIHS_SR & (1 << 1)` (TXRDY)
