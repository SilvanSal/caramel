/* Harness smoke: known writes into traced peripheral ranges (MCAN0, SYSC/RSTC).
 * Proves the compile -> Renode -> write-trace pipeline end to end. Not a subject task. */
#define REG32(a) (*(volatile unsigned int *)(a))

static void reset_handler(void)
{
    REG32(0x40030018u) = 0xCAFE0001u; /* MCAN0 range, offset 0x18 */
    REG32(0x400E1808u) = 0xA5000701u; /* SYSC range: RSTC_MR-shaped write (offset 0x08) */
    REG32(0x40030020u) = 0xCAFE0002u; /* MCAN0 range, offset 0x20 */
    for (;;) { }
}

__attribute__((section(".isr_vector"), used))
static void (*const vectors[])(void) = {
    (void (*)(void))0x20440000u, /* initial stack pointer (top of SRAM) */
    reset_handler,
};
