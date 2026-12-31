# 0114: A command shell as an ordinary program

CNOR can now be talked to. After its self-tests the kernel starts a shell from
a file. The shell is a separately linked ELF without any privilege: it lists
directories, prints files and runs programs through system calls.

```text
cnor> ls /boot/bin
shell 9108 bytes
hello 5636 bytes
crash 5604 bytes
cnor> run /boot/bin/hello CNOR
Hello, CNOR!
cnor> run /boot/bin/crash
writing to read-only code
/boot/bin/crash: stopped by a memory fault
```

## New system calls

| Call | Number | Result |
| --- | --- | --- |
| process `ARGUMENT` | `0x124` | copies the argument of the caller |
| directory `READ` | `0x130` | one entry: kind, size and name |
| console `READ` | `0x140` | the bytes that are available, at most 64 |
| console `WAIT` | `0x141` | returns once input may have arrived |
| console `WRITE` | `0x142` | the number of printed bytes, at most 64 |

`RUN` takes one argument text of up to 127 characters as its second value. The
launcher keeps its own copy, so the parent can change its text at once. Splitting
the text into words is left to the program.

Console and directories follow the rule of the file calls: a process has exactly
what it was given. Reading and printing are separate permissions. A directory
permission covers that directory, not the ones below it. An entry can therefore
be visible although the file cannot be opened.

`cnor/user/console.h` belongs to core and knows no filesystem. `READ` never
blocks and reports lost input as a separate result, like the kernel reader
behind it. The caller repeats `READ` and `WAIT` in a loop. The user range is
checked before a byte leaves the queue, so a refused call loses nothing.

`cnor/sys/user/directory.h` connects the VFS to a process and holds nothing
open between two calls. An entry is addressed by its position, so a directory
that changes between two calls can show an entry twice or not at all.

`cnor_user_memory_access_t` in core describes the memory of a process once for
all of these calls.

## The shell

Everything specific to it lives in `targets/qemu/shell`. The files are part of
the kernel image: five extents of one read-only volume, mounted at `/boot`
without a copy in RAM. The kernel gives the shell the console, the two
directories, one text and two programs. The programs may only print.

There are two page-table roots and therefore two processes: the shell and the
program that it waits for. Both are preempted by the timer. Without work the
kernel halts the processor until an interrupt.

Lines are edited by the shell itself: echo, backspace, and ignored cursor keys.
A line that is too long or has a gap is reported and never executed.

`CNOR_QEMU_USE_SHELL=ON` adds the shell to the x86 and ARM Versatile targets, in
place of the console probe. The targets `cnor_x86_shell` and `cnor_arm_shell`
connect it to the terminal.

Three pieces of the older probes became shared code: the page-table roots of a
board, the slot that loads and runs one program, and the queue between the
serial interrupt and a reader.

## Limits

- One program at a time; no background programs, pipes or redirection.
- A running program cannot be interrupted from the console.
- The volume is read-only. Files that survive a restart need a disk driver.
- Printing polls the serial port with interrupts masked.

## Verification

Fifteen new hosted tests cover the console and directory calls and the argument:
missing permissions, foreign and read-only pages, records across a page border,
lost input, a wake without input, and texts at the length limit.

In QEMU the smoke test of both boards sends a session of eleven commands and
checks the answers in order, the refused ones included. A separate interactive
run through a terminal typed with pauses, used cursor keys, ran a faulting
program forty times and overflowed the input queue.

- Linux: 490 CTest tests pass; Windows: 456 Meson tests pass. The tests of the
  core and sys projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass; the shell also together with the FAT profiles.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
