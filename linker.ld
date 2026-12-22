OUTPUT_FORMAT("elf32-littleriscv")
ENTRY(_start)

MEMORY {
    rom : ORIGIN = 0x00000000, LENGTH = 0x00080000
    sram : ORIGIN = 0x10000000, LENGTH = 0x00080000
    csr : ORIGIN = 0xf0000000, LENGTH = 0x00010000
}

SECTIONS {
    
    .text : {
        *(.text.start)   /* Garante que o start.S inicialize no endereço 0x0 */
        *(.text .text.*)
        *(.rodata .rodata.*)
    } > rom
   
    .data : {
        *(.data .data.*)
        *(.sdata .sdata.*)
    } > sram AT > rom
  
    .bss : {
        *(.bss .bss.*)
        *(.sbss .sbss.*)
        *(COMMON)
    } > sram
    
    _stack_top = ORIGIN(sram) + LENGTH(sram);
}
