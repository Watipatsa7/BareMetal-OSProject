OUTPUT_FORMAT(elf64-x86-64)
ENTRY(_start)

PHDRS
{
  text PT_LOAD FLAGS(5);   /* R_X */
  rodata PT_LOAD FLAGS(4); /* R__ */
  data PT_LOAD FLAGS(6);   /* RW_ */
}

SECTIONS
{
  . = 1M;

  .text : ALIGN(4K)
  {
    KEEP(*(.multiboot2_header))
    *(.text .text.*)
  } :text

  .rodata : ALIGN(4K)
  {
    *(.rodata .rodata.*)
  } :rodata

  .data : ALIGN(4K)
  {
    *(.data .data.*)
  } :data

  .bss : ALIGN(4K)
  {
    __bss_start = .;
    *(.bss .bss.*)
    *(COMMON)
    __bss_end = .;
  } :data

  __kernel_end = .;
}
