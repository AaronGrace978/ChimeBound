ENTRY(_start)
MEMORY {
 ROM(rx) : ORIGIN = 0x08000000, LENGTH = 32M
 RAM(rw) : ORIGIN = 0x03000000, LENGTH = 25K
}
SECTIONS {
 .text : { KEEP(*(.start)) *(.text*) *(.rodata*) *(.glue_7*) . = ALIGN(4); } > ROM
 .data : { *(.data*) } > RAM
 .bss (NOLOAD) : { __bss = .; *(.bss*) *(COMMON) . = ALIGN(4); __end = .; } > RAM
 /DISCARD/ : { *(.comment*) *(.ARM.exidx*) *(.ARM.extab*) }
}
ASSERT(SIZEOF(.data)==0, "Initialize writable data at runtime")
