/* Minimal SAME70 bare-metal layout: flash at its real base, SRAM at its real base. */
MEMORY
{
  FLASH (rx) : ORIGIN = 0x00400000, LENGTH = 2M
  RAM  (rwx) : ORIGIN = 0x20400000, LENGTH = 256K
}
SECTIONS
{
  .text : {
    KEEP(*(.isr_vector))
    *(.text*)
    *(.rodata*)
  } > FLASH
}
