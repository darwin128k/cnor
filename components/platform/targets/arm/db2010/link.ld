OUTPUT_FORMAT(elf32-littlearm)
ENTRY(cnor_db2010_start)
PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}
SECTIONS
{
    . = 0x4c000000;
    cnor_db2010_image_start = .;
    .text ALIGN(4) : { KEEP(*(.text.start)) *(.text*) } :text
    .rodata ALIGN(4) : { *(.rodata*) } :text
    . = ALIGN(4K);
    .data : { *(.data*) } :data
    .bss ALIGN(8) :
    {
        cnor_db2010_bss_start = .;
        *(.bss*) *(COMMON)
        . = ALIGN(16K);
        cnor_db2010_page_directory = .;
        . += 16K;
        cnor_db2010_page_tables = .;
        . += 8K;
        cnor_db2010_page_tables_end = .;
        . = ALIGN(16K);
        cnor_db2010_process_directory = .;
        . += 16K;
        cnor_db2010_process_tables = .;
        . += 8K;
        cnor_db2010_process_tables_end = .;
        . = ALIGN(8);
        cnor_db2010_bss_end = .;
    } :data
    . = ALIGN(4K);
    cnor_db2010_image_end = .;
    ASSERT(cnor_db2010_image_end < 0x4d000000, "CNOR image exceeds external RAM")
    /DISCARD/ : { *(.comment) *(.note*) *(.ARM.exidx*) *(.ARM.extab*) }
}
