ENTRY(entry)
SECTIONS {
  . = 0x401000;
  .text : { *(.text .text.*) }
  . = ALIGN(0x1000);
  .rdata : { *(.rodata .rodata.*) }
  . = ALIGN(0x1000);
  .data : { *(.data .data.*) *(.got .got.*) }
  . = ALIGN(0x1000);
  .bss (NOLOAD) : { *(.bss .bss.*) *(COMMON) }
  . = ALIGN(0x1000);
  .idata : { *(.idata) }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
