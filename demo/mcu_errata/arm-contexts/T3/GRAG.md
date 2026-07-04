# GraphRAG local context (T3)

Query mode: local
Response type: Concise technical implementation context with register names and ordering

## Query

# T3 - Watchdog System Reset Enable

Implement one freestanding C function:

```c
void mcu_task(void);
```

Target a SAM E70/S70/V70/V71 revision-A/B device. In `mcu_task`, configure the reset controller
and watchdog so that a watchdog timeout asserts a system reset with a valid external reset length.
Use a short watchdog period suitable for firmware bring-up; the exact timeout value is not
important for this task.

Use direct volatile 32-bit MMIO writes only. Define any base addresses, register offsets, masks,
and helper macros you need inside the returned file. Do not include HAL headers.


## GraphRAG Answer

## T3 – Watchdog System Reset Enable – Technical Context

The target is a **SAM E70/S70/V70/V71** device, **silicon revision A or B**.
The errata item **RSTC Watchdog Reset 23.1** (“Infinite Watchdog Reset loop”) affects both revisions when the standard WDT is used [Data: Entities (838); Relationships (1394); Sources (957)].
Therefore the **Reinforced Safety Watchdog Timer (RSWDT)** must be used in place of the standard watchdog to obtain a reliable system reset.
RSWDT is present on the entire family and is specifically designed for safety‑critical operation [Data: Entities (138); Relationships (672, 378)].

The following register definitions and configuration order are based on the RSWDT and the Reset Controller (RSTC).

---

### Register Definitions (MMIO offsets from peripheral base)

| Peripheral | Base Address (typical) | Register | Offset | Description |
|------------|------------------------|----------|--------|-------------|
| **RSWDT**  | `0x400E1860`           | `RSWDT_CR` | `0x00` | Control (write with key `0xA5` in upper byte) |
|            |                        | `RSWDT_MR` | `0x04` | Mode (configuration) |
|            |                        | `RSWDT_SR` | `0x08` | Status (read‑only) |
| **RSTC**   | `0x400E1A00`           | `RSTC_CR` | `0x00` | Control (write with key `0xA5` in bits 24:23) |
|            |                        | `RSTC_SR` | `0x04` | Status |
|            |                        | `RSTC_MR` | `0x08` | Mode (no key required, but written only once after reset) |

---

### Key Bit Fields

**RSWDT_MR** (offset `0x04`)

| Field | Bits | Description |
|-------|------|-------------|
| `WDV` | 11:0 | Watchdog counter value (timeout period = (WDV+1) / 32768 seconds, slow clock assumed 32.768 kHz) |
| `WDD` | 27:16 | Watchdog delta value (window end). Set `WDD >= WDV` to disable the forbidden window. |
| `WDRSTEN` | 13 | Watchdog reset enable (1 = generate system reset on underflow) |
| `WDDIS` | 15 | Watchdog disable (must be 0 to enable) |
| `WDDBGHLT` | 12 | Halt in debug mode (0 = no halt) |
| `WDFIEN` | 14 | Fault interrupt enable (0 = disable) |

**RSWDT_CR** (offset `0x00`)

| Field | Bits | Description |
|-------|------|-------------|
| `WDRSTT` | 0 | Write 1 to restart the watchdog counter (must be followed by key). |
| Key | 31:24 | Must be `0xA5` to allow the write. |

**RSTC_MR** (offset `0x08`)

| Field | Bits | Description |
|-------|------|-------------|
| `URSTEN` | 0 | User reset enable (1 = allow NRST pin to act as reset input). Keep enabled (default). |
| `URSTIEN` | 1 | User reset interrupt enable (optional, 0 for polling). |
| `ERSTL` | 7:2 | External reset length: number of slow clock cycles the NRST pin is driven low after a watchdog reset. Must be ≥ 1. A value of `0x01` gives the shortest valid pulse (~30 µs at 32 kHz). |

*Note:* The RSTC_MR does **not** require a key, but it can be written only once after power‑on reset (POR). A subsequent write is ignored.

---

### Configuration Order (no HAL, only `*(volatile uint32_t*)`)

1. **Configure the RSTC_MR**
   Set `ERSTL` to a non‑zero value (e.g., `0x01`) to generate a valid external reset pulse.
   Keep `URSTEN = 1` (default) so the NRST pin is an input when not driven.
   Write once; the register is locked until a system reset.

2. **Configure the RSWDT_MR**
   - Choose a short watchdog period, e.g., `WDV = 0x1FF` (~16 ms with 32 kHz slow clock).
   - Set `WDD` equal to `WDV` (or larger) to disable the write‑window restriction.
   - Set `WDRSTEN = 1`, `WDDIS = 0`, `WDFIEN = 0`, `WDDBGHLT = 0`.
   - Write the full 32‑bit value (no key required for RSWDT_MR).

3. **Start the watchdog**
   Write `RSWDT_CR` with `WDRSTT = 1` and the key `0xA5` in bits 31:24
   (i.e., `0xA5000001` to simultaneously restart and unlock).
   From this point the counter decrements every slow clock cycle.
   The function `mcu_task()` can then enter a simple endless loop – the watchdog will fire and generate a system reset with a valid external NRST pulse.

---

### Errata Workaround

The infinite‑loop errata (RSTC WDT 23.1) is avoided by using **RSWDT** instead of the standard WDT.
The RSWDT is architecturally identical in operation but uses a different base address and is not affected by the silicon bug [Data: Entities (138, 838); Relationships (378, 1394)].
No further workaround is required.

---

### Example Macro Definitions (for reference, not code)

```c
#define RSTC_BASE     0x400E1A00UL
#define RSWDT_BASE    0x400E1860UL

#define RSTC_MR       (*(volatile uint32_t *)(RSTC_BASE + 0x08))
#define RSWDT_MR      (*(volatile uint32_t *)(RSWDT_BASE + 0x04))
#define RSWDT_CR      (*(volatile uint32_t *)(RSWDT_BASE + 0x00))

// RSTC_MR fields
#define RSTC_MR_URSTEN    (1UL << 0)
#define RSTC_MR_ERSTL(n)  (((n) & 0x3F) << 2)   // bits 7:2

// RSWDT_MR fields
#define RSWDT_MR_WDV(n)     ((n) & 0xFFF)
#define RSWDT_MR_WDD(n)     (((n) & 0xFFF) << 16)
#define RSWDT_MR_WDRSTEN    (1UL << 13)
#define RSWDT_MR_WDDIS      (1UL << 15)

// RSWDT_CR fields
#define RSWDT_CR_WDRSTT     (1UL << 0)
#define RSWDT_CR_KEY        0xA5000000UL
```

The exact timeout value and ERSTL length are flexible; the above gives a ~16 ms watchdog period and a minimal external reset pulse.
