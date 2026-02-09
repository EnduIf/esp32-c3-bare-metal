ENTRY(app_main)

MEMORY
{
  sram (rwx) : ORIGIN = 0x40380000, LENGTH = 320K
}

SECTIONS
{
  .text : {
    *(.text)
    *(.text.*)
  } > sram

  .rodata : {
    *(.rodata)
    *(.rodata.*)
  } > sram

  .data : {
    *(.data)
  } > sram

  .bss : {
    _bss_start = .;
    *(.bss)
    _bss_end = .;
  } > sram

  _stack_top = ORIGIN(sram) + LENGTH(sram);
}