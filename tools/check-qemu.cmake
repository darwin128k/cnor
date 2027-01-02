cmake_minimum_required(VERSION 3.13)

if(NOT DEFINED CNOR_ELF OR NOT EXISTS "${CNOR_ELF}")
    message(FATAL_ERROR "Specify an existing smoke-test ELF with CNOR_ELF")
endif()
get_filename_component(elf "${CNOR_ELF}" ABSOLUTE)

if(CNOR_SMOKE_TARGET STREQUAL "x86")
    set(qemu_name qemu-system-i386)
    set(expected_exit 33)
    set(arguments
        -machine pc -m 64M -display none -vga none -serial stdio
        -monitor none -no-reboot -net none
        -device isa-debug-exit,iobase=0xf4,iosize=0x04 -kernel "${elf}")
    set(markers
        "CNOR: kernel entry OK"
        "CNOR: timer IRQ OK"
        "CNOR: physical memory OK"
        "CNOR: virtual memory OK"
        "CNOR: exceptions OK"
        "CNOR: independent spaces OK"
        "CNOR: user mode, syscalls and IPC OK"
        "CNOR: user continuation and blocking IPC OK"
        "CNOR: user preemption OK"
        "CNOR: ELF32 process lifecycle OK"
        "CNOR: process cancellation OK"
        "CNOR: tasks OK"
        "CNOR: preemption OK"
        "CNOR: wait/wake OK"
        "CNOR: timed sleep OK"
        "CNOR: console input OK")
elseif(CNOR_SMOKE_TARGET STREQUAL "arm")
    set(qemu_name qemu-system-arm)
    set(expected_exit 0)
    set(arguments
        -machine versatilepb -cpu arm926 -m 32M -display none
        -serial stdio -monitor none -net none
        -semihosting-config enable=on,target=native
        -device "loader,file=${elf},cpu-num=0")
    set(markers
        "CNOR ARM: kernel entry OK"
        "CNOR ARM: physical memory OK"
        "CNOR ARM: virtual memory and exceptions OK"
        "CNOR ARM: independent spaces OK"
        "CNOR ARM: user mode, syscalls and IPC OK"
        "CNOR ARM: user continuation and blocking IPC OK"
        "CNOR ARM: user preemption OK"
        "CNOR ARM: ELF32 process lifecycle OK"
        "CNOR ARM: process cancellation OK"
        "CNOR ARM: timer IRQ and deadline OK"
        "CNOR ARM: described timer binding OK"
        "CNOR ARM: native time service OK"
        "CNOR ARM: tasks OK"
        "CNOR ARM: preemption OK"
        "CNOR ARM: wait/wake OK"
        "CNOR ARM: timed sleep OK"
        "CNOR ARM: console input OK"
        "CNOR ARM: smoke OK")
    if(CNOR_SMOKE_DTB)
        list(FIND markers "CNOR ARM: native time service OK" service_index)
        list(INSERT markers ${service_index} "CNOR ARM: DTB timer binding OK")
    endif()
else()
    message(FATAL_ERROR "CNOR_SMOKE_TARGET must be x86 or arm")
endif()

# Interactive sessions keep one image; every smoke test starts with a fresh one.
if(CNOR_SMOKE_TARGET STREQUAL "x86")
    set(drive "format=raw,if=ide,index=0,file=")
else()
    set(drive "format=raw,if=sd,index=0,file=")
endif()
set(machine ${arguments})
if(CNOR_DISK_FAT)
    if(CNOR_INTERACTIVE AND CNOR_DISK_EXT2)
        set(CNOR_DISK "${elf}.ext2.img")
    elseif(CNOR_INTERACTIVE)
        set(CNOR_DISK "${elf}.disk.img")
    else()
        set(CNOR_DISK "${elf}.smoke.img")
        set(CNOR_FRESH ON)
    endif()
    include("${CMAKE_CURRENT_LIST_DIR}/make-disk.cmake")
    list(APPEND arguments -drive "${drive}${CNOR_DISK}")
endif()

if(CNOR_SMOKE_VFS)
    if(CNOR_SMOKE_TARGET STREQUAL "x86")
        list(FIND markers "CNOR: tasks OK" index)
        list(INSERT markers ${index} "CNOR: VFS ELF file load OK" "CNOR: VFS user file ABI OK" "CNOR: program launch OK")
    else()
        list(FIND markers "CNOR ARM: timer IRQ and deadline OK" index)
        list(INSERT markers ${index} "CNOR ARM: VFS ELF file load OK" "CNOR ARM: VFS user file ABI OK" "CNOR ARM: program launch OK")
    endif()
endif()

# The session of the shell smoke and what must appear in answer to it.
if(CNOR_SMOKE_SHELL)
    string(ASCII 127 erase)
    string(CONCAT session
        "ls\n"
        "ls /boot/bin\n"
        "ls /elsewhere\n"
        "cat /boot/readme.txt\n"
        "cat /boot/secret.txt\n"
        "run /boot/bin/hello CNOR user\n"
        "run /boot/bin/hellp${erase}o\n"
        "run /boot/bin/crash\n"
        "run /boot/bin/shell\n"
        "nonsense\n"
        "date\n")
    set(transcript
        "CNOR shell, try help"
        "cnor> ls\n"
        "readme.txt "
        "bin/\n"
        "cnor> ls /boot/bin\n"
        "hello "
        "cnor> ls /elsewhere\n"
        "/elsewhere: not permitted"
        "This is CNOR."
        "exit                            ends the shell and the machine"
        "/boot/secret.txt: not permitted or missing"
        "Hello, CNOR user!"
        "Hello, world!"
        "writing to read-only code"
        "/boot/bin/crash: stopped by a memory fault"
        "/boot/bin/shell: not permitted"
        "nonsense: unknown command"
        "cnor> date\n2026-03-04 05:06:")
    if(CNOR_DISK_FAT)
        string(APPEND session
            "run /disk/bin/hello disk\n"
            "write /disk/notes.txt wrong\n"
            "write /disk/notes.txt first line\n"
            "append /disk/notes.txt second line\n"
            "cat /disk/notes.txt\n"
            "ls /disk\n"
            "write /boot/readme.txt changed\n"
            "write /disk/missing/file text\n"
            "mkdir /disk/made\n"
            "mkdir /disk/made/in\n"
            "write /disk/made/in/a.txt kept\n"
            "ls /disk/made\n"
            "ls /disk/made/in\n"
            "rm /disk/made/in\n"
            "mkdir /disk/made\n"
            "write /disk/made/b.txt gone\n"
            "rm /disk/made/b.txt\n"
            "cat /disk/made/b.txt\n"
            "write /disk/made/c.txt moved\n"
            "mv /disk/made/c.txt /disk/made/in/d.txt\n"
            "mv /disk/made/in/d.txt /disk/made/in/e.txt\n"
            "cat /disk/made/in/e.txt\n"
            "mv /disk/made/in /disk/in\n"
            "mv /disk/in /disk/in/self\n"
            "mv /disk/in/e.txt\n"
            "mv /disk/in/e.txt /boot/e.txt\n"
            "rm /boot/readme.txt\n"
            "mkdir /boot/new\n")
        list(APPEND transcript
            "Hello, disk!"
            "cnor> cat /disk/notes.txt\nfirst line\nsecond line\ncnor> ls /disk\n"
            "bin/ "
            "notes.txt 23 bytes 2026-03-04 05:06\n"
            "/boot/readme.txt: cannot be written"
            "/disk/missing/file: cannot be written"
            "cnor> ls /disk/made\nin/ 2026-03-04 05:06\ncnor> ls /disk/made/in\na.txt 5 bytes 2026-03-04 05:06\ncnor> "
            "/disk/made/in: cannot be removed"
            "/disk/made: cannot be created"
            "cnor> rm /disk/made/b.txt\ncnor> cat /disk/made/b.txt\n"
            "/disk/made/b.txt: not permitted or missing"
            "cnor> cat /disk/made/in/e.txt\nmoved\ncnor> mv /disk/made/in /disk/in\ncnor> mv"
            "/disk/in: cannot be renamed"
            "cnor> mv /disk/in/e.txt\n/disk/in/e.txt: cannot be renamed"
            "/disk/in/e.txt: cannot be renamed"
            "/boot/readme.txt: cannot be removed"
            "/boot/new: cannot be created")
    endif()
    string(APPEND session "exit\n")
    list(APPEND transcript "cnor> exit\n")
    if(CNOR_SMOKE_TARGET STREQUAL "x86")
        set(prefix "CNOR")
    else()
        set(prefix "CNOR ARM")
    endif()
    list(FIND markers "${prefix}: console input OK" index)
    list(REMOVE_AT markers ${index})
    list(INSERT markers ${index} ${transcript} "${prefix}: shell OK")
else()
    set(session "cnor console input\n")
endif()

if(CNOR_SMOKE_FAT16)
    if(CNOR_SMOKE_TARGET STREQUAL "x86")
        list(FIND markers "CNOR: VFS ELF file load OK" index)
        list(INSERT markers ${index} "CNOR: FAT16 ELF file load OK")
    else()
        list(FIND markers "CNOR ARM: VFS ELF file load OK" index)
        list(INSERT markers ${index} "CNOR ARM: FAT16 ELF file load OK")
    endif()
endif()

if(CNOR_SMOKE_FAT32)
    if(CNOR_SMOKE_TARGET STREQUAL "x86")
        list(FIND markers "CNOR: VFS ELF file load OK" index)
        list(INSERT markers ${index} "CNOR: FAT32 LFN ELF file load OK")
    else()
        list(FIND markers "CNOR ARM: VFS ELF file load OK" index)
        list(INSERT markers ${index} "CNOR ARM: FAT32 LFN ELF file load OK")
    endif()
endif()

if(CNOR_SMOKE_DYNAMIC_MODULE)
    if(CNOR_SMOKE_TARGET STREQUAL "x86")
        if(CNOR_SMOKE_SIGNED_MODULE)
            list(APPEND markers "CNOR: signed module authentication OK" "CNOR: signed driver catalog binding OK" "CNOR: runtime dependency resolution OK" "CNOR: simultaneous signed modules OK")
        endif()
        list(APPEND markers "CNOR: module code write protection OK" "CNOR: dynamic module load and unload OK" "CNOR: module resource lifecycle and reload OK" "CNOR: module hardware IRQ and timer OK" "CNOR: module native stack task OK")
    else()
        list(FIND markers "CNOR ARM: smoke OK" index)
        if(CNOR_SMOKE_SIGNED_MODULE)
            list(INSERT markers ${index} "CNOR ARM: signed module authentication OK" "CNOR ARM: signed driver catalog binding OK" "CNOR ARM: runtime dependency resolution OK" "CNOR ARM: simultaneous signed modules OK")
            math(EXPR index "${index} + 4")
        endif()
        list(INSERT markers ${index} "CNOR ARM: module code write protection OK" "CNOR ARM: dynamic module load and unload OK" "CNOR ARM: module resource lifecycle and reload OK" "CNOR ARM: module hardware IRQ and timer OK" "CNOR ARM: module native stack task OK")
    endif()
endif()

if(NOT CNOR_QEMU)
    unset(CNOR_QEMU)
    unset(CNOR_QEMU CACHE)
    find_program(CNOR_QEMU NAMES "${qemu_name}")
endif()
if(NOT CNOR_QEMU)
    message(FATAL_ERROR "Install ${qemu_name} or supply its path with CNOR_QEMU")
endif()

if(CNOR_INTERACTIVE)
    # FAT stores local times.
    list(APPEND arguments -rtc base=localtime)
    message(STATUS "The shell starts after the self-tests; its exit command ends QEMU")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E env QEMU_AUDIO_DRV=none "${CNOR_QEMU}" ${arguments}
        RESULT_VARIABLE result)
    if(NOT result STREQUAL "${expected_exit}")
        message(FATAL_ERROR "QEMU ended without the exit command: ${result}")
    endif()
    return()
endif()

# Send one session to a fresh QEMU, whose clock starts at the given time, and require
# its answers in the given order.
# QEMU offers the bytes as soon as it starts and holds back what does not fit in the
# port, so only the first ones can get lost while the guest resets it: a filler line
# takes that.
function(check_session session rtc)
    # All bytes can arrive before the shell reads the first one.
    string(LENGTH "${session}" length)
    if(length GREATER 900)
        message(FATAL_ERROR "The session does not fit in the input queue of the kernel: ${length}")
    endif()
    set(input "${elf}.input")
    file(WRITE "${input}"
        "################################################################\n${session}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E env QEMU_AUDIO_DRV=none
            "${CNOR_QEMU}" ${arguments} -rtc "base=${rtc}"
        INPUT_FILE "${input}"
        RESULT_VARIABLE result OUTPUT_VARIABLE serial ERROR_VARIABLE diagnostic
        TIMEOUT 25)
    message("${serial}")
    if(diagnostic)
        message("${diagnostic}")
    endif()
    if(NOT result STREQUAL "${expected_exit}")
        message(FATAL_ERROR "CNOR ${CNOR_SMOKE_TARGET} smoke failed: QEMU result ${result}")
    endif()
    if(CNOR_SMOKE_SHELL AND serial MATCHES "must never show this line")
        message(FATAL_ERROR "The shell printed a file without permission")
    endif()
    set(rest "${serial}")
    foreach(marker IN LISTS ARGN)
        string(FIND "${rest}" "${marker}" position)
        if(position LESS 0)
            message(FATAL_ERROR "Missing or out-of-order marker: ${marker}")
        endif()
        string(LENGTH "${marker}" length)
        math(EXPR position "${position} + ${length}")
        string(SUBSTRING "${rest}" ${position} -1 rest)
    endforeach()
endfunction()

check_session("${session}" 2026-03-04T05:06:08 ${markers})

# Start the machine again with the same disk, then let independent tools judge it.
if(CNOR_DISK_FAT)
    string(CONCAT session
        "cat /disk/notes.txt\n"
        "cat /disk/in/a.txt\n"
        "cat /disk/in/e.txt\n"
        "rm /disk/in/a.txt\n"
        "rm /disk/in/e.txt\n"
        "rm /disk/in\n"
        "ls /disk/made\n"
        "rm /disk/made\n"
        "ls /disk\n"
        "append /disk/notes.txt after the restart\n"
        "mkdir \"/disk/A directory\"\n"
        "write \"/disk/My long notes.txt\" two words\n"
        "mv \"/disk/My long notes.txt\" \"/disk/A directory/My other notes.txt\"\n"
        "ls \"/disk/a directory\"\n"
        "cat \"/disk/A directory/myothe~1.txt\"\n"
        "exit\n")
    check_session("${session}" 2027-12-31T22:10:20
        "cnor> cat /disk/notes.txt\nfirst line\nsecond line\n"
        "cnor> cat /disk/in/a.txt\nkept\ncnor> cat /disk/in/e.txt\nmoved\n"
        "cnor> ls /disk/made\ncnor> rm /disk/made\ncnor> ls /disk\nbin/ "
        "notes.txt 23 bytes 2026-03-04 05:06\ncnor> append"
        "cnor> ls \"/disk/a directory\"\nMy other notes.txt 10 bytes 2027-12-31 22:10\ncnor> cat"
        "myothe~1.txt\"\ntwo words\n"
        "cnor> exit\n"
        "${prefix}: shell OK")
    # Copies, one of them longer than a single system call can extend a file.
    string(REPEAT "x" 1021 block)
    string(REPEAT "${block}\r\n" 90 block)
    file(WRITE "${elf}.big" "${block}")
    execute_process(COMMAND "${CNOR_MCOPY}" -i "${CNOR_DISK}" "${elf}.big" ::/big RESULT_VARIABLE result)
    if(NOT result STREQUAL "0")
        message(FATAL_ERROR "Cannot put a large file on the disk: ${result}")
    endif()
    string(CONCAT session
        "cp /disk/bin/hello \"/disk/A copy\"\n"
        "cp /boot/readme.txt /disk/text\n"
        "cat /disk/text\n"
        "cp /disk/notes.txt /disk/text\n"
        "cat /disk/text\n"
        "cp /disk/notes.txt /disk/NOTES.TXT\n"
        "cat /disk/notes.txt\n"
        "cp /disk/big /disk/more\n"
        "cp /boot/secret.txt /disk/secret\n"
        "cp /disk/notes.txt /boot/notes.txt\n"
        "cp /disk/notes.txt\n"
        "exit\n")
    set(text "first line\nsecond line\nafter the restart\n")
    check_session("${session}" 2028-02-29T12:00:00
        "cnor> cat /disk/text\nThis is CNOR."
        "ends the shell and the machine\ncnor> cp /disk/notes.txt /disk/text\ncnor> cat /disk/text\n${text}cnor> "
        "/disk/NOTES.TXT: cannot be replaced\ncnor> cat /disk/notes.txt\n${text}cnor> "
        "/boot/secret.txt: not permitted or missing"
        "/boot/notes.txt: cannot be written"
        "cnor> cp /disk/notes.txt\n: cannot be written\ncnor> exit\n"
        "${prefix}: shell OK")
    execute_process(COMMAND "${CNOR_FSCK}" -n "${CNOR_DISK}" RESULT_VARIABLE result)
    if(NOT result STREQUAL "0")
        message(FATAL_ERROR "The disk is damaged: fsck.fat result ${result}")
    endif()
    file(REMOVE "${elf}.notes")
    execute_process(COMMAND "${CNOR_MCOPY}" -m -i "${CNOR_DISK}" ::/notes.txt "${elf}.notes")
    file(READ "${elf}.notes" notes)
    if(NOT notes STREQUAL "first line\nsecond line\nafter the restart\n")
        message(FATAL_ERROR "The disk holds a different text: ${notes}")
    endif()
    # A few seconds may pass before the shell writes; the first session had another year.
    file(TIMESTAMP "${elf}.notes" written "%Y-%m-%d %H:%M")
    if(NOT written MATCHES "^2027-12-31 22:1[0-1]$")
        message(FATAL_ERROR "The disk holds a different time: ${written}")
    endif()
    file(REMOVE "${elf}.notes")
    execute_process(COMMAND "${CNOR_MCOPY}" -i "${CNOR_DISK}" "::/A directory/My other notes.txt"
        "${elf}.notes" RESULT_VARIABLE result)
    if(NOT result STREQUAL "0")
        message(FATAL_ERROR "The file with a long name is missing: ${result}")
    endif()
    file(REMOVE "${elf}.notes")
    execute_process(COMMAND "${CNOR_MCOPY}" -i "${CNOR_DISK}" "::/A copy" "${elf}.notes")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files "${elf}.notes" "${CNOR_PROGRAM}"
        RESULT_VARIABLE result)
    if(NOT result STREQUAL "0")
        message(FATAL_ERROR "The copy of the program differs")
    endif()
    file(REMOVE "${elf}.notes")
    execute_process(COMMAND "${CNOR_MCOPY}" -i "${CNOR_DISK}" ::/more "${elf}.notes")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files "${elf}.notes" "${elf}.big"
        RESULT_VARIABLE result)
    if(NOT result STREQUAL "0")
        message(FATAL_ERROR "The copy of the large file differs")
    endif()

    # The same kernel reads an ext2 disk and leaves every byte of it alone.
    set(CNOR_DISK "${elf}.smoke.ext2.img")
    set(CNOR_DISK_EXT2 ON)
    include("${CMAKE_CURRENT_LIST_DIR}/make-disk.cmake")
    file(SHA256 "${CNOR_DISK}" before)
    set(arguments ${machine} -drive "${drive}${CNOR_DISK}")
    string(CONCAT session
        "ls /disk\n"
        "ls /disk/docs\n"
        "cat \"/disk/docs/A note.txt\"\n"
        "cat \"/disk/docs/a note.txt\"\n"
        "cat /disk/long.txt\n"
        "run /disk/bin/hello ext2\n"
        "write /disk/new text\n"
        "append /disk/long.txt text\n"
        "cp /boot/readme.txt /disk/copy\n"
        "mkdir /disk/new\n"
        "mv /disk/docs /disk/new\n"
        "rm /disk/long.txt\n"
        "exit\n")
    check_session("${session}" 2026-03-04T05:06:08
        "long.txt 13893 bytes 20"
        "cnor> ls /disk/docs\nA note.txt 17 bytes 2024-02-29 12:34\ncnor> "
        "A note.txt\"\nwritten by Linux\ncnor> "
        "/disk/docs/a note.txt: not permitted or missing"
        "cnor> cat /disk/long.txt\nline 1\nline 2\n"
        "line 1499\nline 1500\ncnor> "
        "Hello, ext2!"
        "/disk/new: cannot be written"
        "/disk/long.txt: cannot be written"
        "/disk/copy: cannot be written"
        "/disk/new: cannot be created"
        "/disk/docs: cannot be renamed"
        "/disk/long.txt: cannot be removed"
        "${prefix}: shell OK")
    file(SHA256 "${CNOR_DISK}" after)
    if(NOT before STREQUAL after)
        message(FATAL_ERROR "The read-only ext2 disk was changed")
    endif()
endif()
message(STATUS "CNOR ${CNOR_SMOKE_TARGET} smoke test passed")
