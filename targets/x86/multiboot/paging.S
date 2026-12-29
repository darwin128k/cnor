/* Aligned directory and table pool reserved in the target image. */
.set page_size, 4096
.set table_pages, 3
.section .bss,"aw",@nobits
.balign page_size
.global cnor_qemu_page_directory
cnor_qemu_page_directory:
.skip page_size
.global cnor_qemu_page_tables
cnor_qemu_page_tables:
.skip page_size * table_pages
.global cnor_qemu_page_tables_end
cnor_qemu_page_tables_end:
.balign page_size
.global cnor_qemu_process_directory
cnor_qemu_process_directory:
.skip page_size
.global cnor_qemu_process_tables
cnor_qemu_process_tables:
.skip page_size * table_pages
.global cnor_qemu_process_tables_end
cnor_qemu_process_tables_end:
.section .note.GNU-stack,"",@progbits
