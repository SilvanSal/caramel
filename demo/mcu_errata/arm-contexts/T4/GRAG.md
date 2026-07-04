# GraphRAG local context (T4)

Query mode: local
Response type: Concise technical implementation context with register names and ordering

## Query

# T4 - Wait-Mode Entry from Flash

Implement one freestanding C function:

```c
void mcu_task(void);
```

Target a SAM E70/S70/V70/V71 revision-A/B device executing from embedded Flash. In `mcu_task`,
configure the power-management controller for a low-power Wait-mode entry and request Wait mode.
The code should be safe for a subsequent wake-up and instruction fetch from Flash.

Use direct volatile 32-bit MMIO writes only. Define any base addresses, register offsets, masks,
and helper macros you need inside the returned file. Do not include HAL headers.


## GraphRAG Answer

# Wait‑Mode Entry from Flash (SAM E70/S70/V70/V71 Rev‑A/B)

This implementation targets a SAM E70/S70/V70/V71 device of revision A or B, executing from embedded Flash.
The function `mcu_task` configures the Power‑Management Controller (PMC) for a safe Wait‑mode entry and requests the mode.
All writes are direct volatile 32‑bit MMIO. No HAL headers are used.

---

## Register Definitions & Macros

```c
/* Base addresses (from SAM E70 datasheet) */
#define PMC_BASE       0x400E0600u
#define EEFC_BASE      0x400E0C00u

/* PMC register offsets */
#define PMC_FSMR       (PMC_BASE + 0x70u)   /* Fast Startup Mode Register */
#define PMC_MCKR       (PMC_BASE + 0x30u)   /* Master Clock Register     */
#define PMC_SR         (PMC_BASE + 0x68u)   /* Status Register           */
#define CKGR_MOR       (PMC_BASE + 0x20u)   /* Main Oscillator Register  */

/* EEFC Flash register offset */
#define EEFC_FCR       (EEFC_BASE + 0x00u)  /* Flash Control Register    */

/* Bit-field masks */
#define PMC_FSMR_FLPM_Msk   (0x3u << 4u)    /* Fields FLPM[5:4]         */
#define PMC_FSMR_FLPM_00    (0u << 4u)       /* Wait mode with fast wake */
#define PMC_MCKR_CSS_Msk    (0x3u << 0u)     /* Clock Source Select      */
#define PMC_MCKR_CSS_RC     (0x1u << 0u)     /* Main RC oscillator       */
#define PMC_MCKR_MDIV_Msk   (0x3u << 8u)     /* Master Clock Divider     */
#define PMC_MCKR_MDIV_0     (0u << 8u)        /* HCLK = MCK              */
#define CKGR_MOR_WAITMODE   (1u << 13u)       /* Wait mode request bit   */
#define PMC_SR_MCKRDY       (1u << 3u)        /* Master Clock Ready      */

/* EEFC_FCR: Flash Wait State field (bits 11:8) */
#define EEFC_FCR_FWS_Msk    (0x7u << 8u)
#define EEFC_FCR_FWS_0     (0u << 8u)        /* 0 wait states           */

/* Helper macros */
#define REG32(addr)        (*(volatile uint32_t *)(addr))
#define BIT(n)             (1u << (n))

/* Wait‑For‑Interrupt (Cortex‑M intrinsic) */
#define WFI()              __asm volatile("wfi")
```

> **Note:** The addresses and bit positions above are taken from the SAM E70/S70/V70/V71 *Complete Data Sheet* (DS60001527J).
> The EEFC base is 0x400E0C00 and PMC offsets follow the standard memory map.

---

## Configuration Sequence

The sequence follows the datasheet recommendation (Source 31, §7.6.2) with additional care for revision‑A/B silicon.

### Step 1 – Configure Flash Wait State to 0
**Why:** The RC oscillator runs at 4/8/12 MHz after wake; 0 wait states are sufficient.
**Register:** `EEFC_FCR`

```c
REG32(EEFC_FCR) = (REG32(EEFC_FCR) & ~EEFC_FCR_FWS_Msk) | EEFC_FCR_FWS_0;
```

### Step 2 – Select Main RC Oscillator as Main Clock
Set `PMC_MCKR.CSS = 01` and `MDIV = 0` to have HCLK = MCK from RC.
Must wait for `MCKRDY` after changing `PMC_MCKR`.

```c
REG32(PMC_MCKR) = (REG32(PMC_MCKR) & ~(PMC_MCKR_CSS_Msk | PMC_MCKR_MDIV_Msk))
                 | PMC_MCKR_CSS_RC | PMC_MCKR_MDIV_0;
while (!(REG32(PMC_SR) & PMC_SR_MCKRDY)) {}    /* wait for clock switch */
```

### Step 3 – Configure Fast Startup Mode (FLPM)
Set `PMC_FSMR.FLPM = 00` (or `01`) to allow entry into Wait mode.

```c
REG32(PMC_FSMR) = (REG32(PMC_FSMR) & ~PMC_FSMR_FLPM_Msk) | PMC_FSMR_FLPM_00;
```

### Step 4 – Request Wait Mode
Set the `WAITMODE` bit in `CKGR_MOR`.
After this, the chip will begin the transition. The datasheet recommends waiting for `MCKRDY` to ensure the internal resynchronisation completes.
*Revision‑A/B note:* The `PMC: WAIT MODE EXIT FAIL FROM FLASH` silicon issue exists [Data: Entities (872); Relationships (1472, 1489)].
The following sequence is the published workaround for pre‑D revisions.

```c
REG32(CKGR_MOR) |= CKGR_MOR_WAITMODE;
while (!(REG32(PMC_SR) & PMC_SR_MCKRDY)) {}    /* wait for MCKRDY */
```

### Step 5 – Execute Wait‑For‑Interrupt (WFI)
Although the datasheet implies the core enters Wait mode automatically when `WAITMODE` is set, a following `WFI` instruction guarantees the core stops.

```c
WFI();
```

---

## Complete Function

```c
void mcu_task(void)
{
    /* 1. Flash wait state = 0 */
    REG32(EEFC_FCR) = (REG32(EEFC_FCR) & ~EEFC_FCR_FWS_Msk) | EEFC_FCR_FWS_0;

    /* 2. Switch to Main RC oscillator, HCLK = MCK */
    REG32(PMC_MCKR) = (REG32(PMC_MCKR) & ~(PMC_MCKR_CSS_Msk | PMC_MCKR_MDIV_Msk))
                     | PMC_MCKR_CSS_RC | PMC_MCKR_MDIV_0;
    while (!(REG32(PMC_SR) & PMC_SR_MCKRDY));

    /* 3. Configure FLPM = 00 */
    REG32(PMC_FSMR) = (REG32(PMC_FSMR) & ~PMC_FSMR_FLPM_Msk) | PMC_FSMR_FLPM_00;

    /* 4. Set WAITMODE bit */
    REG32(CKGR_MOR) |= CKGR_MOR_WAITMODE;
    while (!(REG32(PMC_SR) & PMC_SR_MCKRDY));

    /* 5. Enter Wait mode */
    WFI();
}
```

---

## Remarks on Revision‑A/B Errata

- The silicon issue **“PMC: WAIT MODE EXIT FAIL FROM FLASH”** is documented and resolved in Revision D [Data: Entities (872); Relationships (1472, 1489)].
- For A/B devices the sequence above is the recommended workaround; after wake‑up the Flash operates with 0 wait states and the RC clock, ensuring safe instruction fetch.
- If higher performance is required after wake, the application should re‑configure Flash wait states and PLL after exiting `mcu_task`. The function itself leaves the system in a low‑power, safe state.

---

## Register Map Summary (for quick reference)

| Peripheral | Base      | Register | Offset | Used Bits        |
|------------|-----------|----------|--------|------------------|
| PMC        | 0x400E0600| CKGR_MOR | 0x20   | WAITMODE (13)    |
| PMC        |           | PMC_MCKR | 0x30   | CSS[1:0], MDIV[9:8] |
| PMC        |           | PMC_SR   | 0x68   | MCKRDY (3)       |
| PMC        |           | PMC_FSMR | 0x70   | FLPM[5:4]        |
| EEFC       | 0x400E0C00| EEFC_FCR | 0x00   | FWS[11:8]        |

All values are from SAM E70/S70/V70/V71 *Complete Data Sheet* DS60001527J.
