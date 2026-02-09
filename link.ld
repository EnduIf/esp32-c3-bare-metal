/* ===========================================================================
 * Minimales Linker-Skript für ESP32-C3 Bare-Metal (Direct Boot)
 * ===========================================================================
 */

ENTRY(_start)

/* ===========================================================================
 * MEMORY: Speicher-Regionen
 * ===========================================================================
 */
MEMORY
{
  flash (rx)  : ORIGIN = 0x42000000, LENGTH = 4M      /* XIP Flash */
  sram (rwx)  : ORIGIN = 0x40380000, LENGTH = 320K    /* RAM */
}

/* ===========================================================================
 * SECTIONS: Memory Layout
 * ===========================================================================
 */
SECTIONS
{
  /* --- FLASH --- */

  /* Direct Boot Magic (MUSS als erstes kommen!) */
  .boot_header : {
    LONG(0xaedb041d);
    LONG(0xaedb041d);
  } > flash

  /* Code (läuft aus Flash via XIP) */
  .text : {
    *(.text.startup)
    *(.text*)
  } > flash

  /* Read-Only Data */
  .rodata : {
    *(.rodata*)
  } > flash

  /* Init/Fini Arrays (minimal - für crt0.o, aber leer) */
  .init_array : {
    __init_array_start = .;
    KEEP(*(.init_array*))
    __init_array_end = .;
  } > flash

  .fini_array : {
    __fini_array_start = .;
    KEEP(*(.fini_array*))
    __fini_array_end = .;
  } > flash

  /* RISC-V Global Pointer (MUSS da sein!) */
  __global_pointer$ = MIN(_data_start + 0x800, MAX(_data_start + _data_end, _bss_end - 0x800));

  /* --- SRAM --- */

  /* Initialized Data (kopiert von Flash beim Boot) */
  .data : {
    _data_start = .;
    *(.data*)
    *(.sdata*)         /* Small Data auch hier! (RISC-V Optimierung) */
    _data_end = .;
  } > sram AT > flash

  _data_load = LOADADDR(.data);

  /* Uninitialized Data (auf 0 gesetzt beim Boot) */
  .bss : {
    __bss_start = .;   /* crt0.o: .bss Clear Start */
    *(.bss*)
    *(COMMON)
    _bss_end = .;      /* malloc/_sbrk: Heap Start */
    _end = .;          /* crt0.o: .bss Clear Ende (braucht das!) */
  } > sram

  /* Stack (wächst von oben nach unten) */
  _stack_top = ORIGIN(sram) + LENGTH(sram);
}
