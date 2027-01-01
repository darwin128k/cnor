/**
 * @file
 * @brief Small command interpreter: list, print and change files, run programs.
 */
#include "targets/qemu/shell/program/line.h"
#include "targets/qemu/shell/program/print.h"
#include "targets/qemu/shell/program/exit.h"
#include "targets/qemu/shell/layout.h"
#include "targets/qemu/program/call.h"
#include "cnor/fs/entry.h"
#include "cnor/fs/mode.h"
#include "cnor/sys/user/clock/abi.h"
#include "cnor/sys/user/datetime/abi.h"
#include "cnor/sys/user/directory/abi.h"
#include "cnor/sys/user/file/abi.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/syscall/result.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Buffer for one directory entry with the longest name in bytes.
 */
#ifndef CNOR_QEMU_SHELL_ENTRY_BYTES
#    define CNOR_QEMU_SHELL_ENTRY_BYTES (CNOR_SYS_USER_DIRECTORY_HEADER_BYTES + CNOR_FS_NAME_BYTES)
#endif /* CNOR_QEMU_SHELL_ENTRY_BYTES */
/**
 * @brief Bytes of a file read or written at once.
 */
#ifndef CNOR_QEMU_SHELL_TRANSFER_BYTES
#    define CNOR_QEMU_SHELL_TRANSFER_BYTES 256u
#endif /* CNOR_QEMU_SHELL_TRANSFER_BYTES */
/**
 * @brief Size of one word in the system call records, in bytes.
 */
#ifndef CNOR_QEMU_SHELL_WORD
#    define CNOR_QEMU_SHELL_WORD 4u
#endif /* CNOR_QEMU_SHELL_WORD */

/**
 * @brief Pass an address as a system call argument.
 * @param[in] pointer Address in this program.
 * @return Scalar argument.
 */
static lh_u32_t
address(const void *pointer)
{
    return (lh_u32_t)(lh_uaddr_t)pointer;
}

/**
 * @brief Issue a call whose value is of no interest.
 * @param[in] number Call number.
 * @param[in] first First argument.
 * @return Common status.
 */
static lh_u32_t
call(lh_u32_t number, lh_u32_t first)
{
    lh_u32_t ignored;
    return cnor_qemu_program_call(number, first, 0, &ignored);
}

/**
 * @brief Print the subject of a message and the message.
 * @param[in] subject Terminated text, such as a path.
 * @param[in] message Terminated rest of the line.
 */
static void
report(const char *subject, const char *message)
{
    cnor_qemu_shell_print(subject);
    cnor_qemu_shell_print(": ");
    cnor_qemu_shell_print(message);
    cnor_qemu_shell_print("\n");
}

/**
 * @brief Cut the first word off a text. Quotation marks around it keep its spaces.
 * @param[in,out] text Text; on return it starts at the next word.
 * @return Terminated word, possibly empty.
 */
static char *
word(char **text)
{
    char *start = *text;
    while (*start == ' ')
    {
        ++start;
    }
    char stop = ' ';
    if (*start == '"')
    {
        stop = *start++;
    }
    char *end = start;
    while (*end && *end != stop)
    {
        ++end;
    }
    *text = *end ? end + 1 : end;
    while (**text == ' ')
    {
        ++*text;
    }
    *end = '\0';
    return start;
}

/**
 * @brief Print a date and a time of day to the minute.
 * @param[in] record Record with a known time.
 */
static void
print_time(const lh_u8_t *record)
{
    cnor_qemu_shell_print_number(lh_bit_unpack_le16(record + CNOR_SYS_USER_DATETIME_YEAR));
    cnor_qemu_shell_print("-");
    cnor_qemu_shell_print_pair(record[CNOR_SYS_USER_DATETIME_MONTH]);
    cnor_qemu_shell_print("-");
    cnor_qemu_shell_print_pair(record[CNOR_SYS_USER_DATETIME_DAY]);
    cnor_qemu_shell_print(" ");
    cnor_qemu_shell_print_pair(record[CNOR_SYS_USER_DATETIME_HOUR]);
    cnor_qemu_shell_print(":");
    cnor_qemu_shell_print_pair(record[CNOR_SYS_USER_DATETIME_MINUTE]);
}

/**
 * @brief Print the current date and time.
 */
static void
print_date(void)
{
    lh_u8_t record[CNOR_SYS_USER_DATETIME_BYTES];
    lh_u32_t status = call(CNOR_SYS_USER_CLOCK_NOW, address(record));
    if (status != CNOR_SYSCALL_OK)
    {
        report("date",
               status == CNOR_SYSCALL_UNAVAILABLE ? "the clock has no time" : "not permitted");
        return;
    }
    print_time(record);
    cnor_qemu_shell_print(":");
    cnor_qemu_shell_print_pair(record[CNOR_SYS_USER_DATETIME_SECOND]);
    cnor_qemu_shell_print("\n");
}

/**
 * @brief Print the entries of a directory.
 * @param[in] path Terminated absolute path.
 */
static void
list(const char *path)
{
    static lh_u8_t entry[CNOR_QEMU_SHELL_ENTRY_BYTES];
    lh_u8_t request[CNOR_SYS_USER_DIRECTORY_REQUEST_BYTES];
    lh_bit_pack_le32(address(entry), request + CNOR_QEMU_SHELL_WORD);
    lh_bit_pack_le32(sizeof(entry), request + CNOR_QEMU_SHELL_WORD * 2u);
    for (lh_u32_t index = 0;; ++index)
    {
        lh_u32_t length;
        lh_bit_pack_le32(index, request);
        lh_u32_t status = cnor_qemu_program_call(CNOR_SYS_USER_DIRECTORY_READ, address(path),
                                                 address(request), &length);
        if (status == CNOR_SYSCALL_UNAVAILABLE)
        {
            return;
        }
        if (status != CNOR_SYSCALL_OK)
        {
            report(path, "not permitted");
            return;
        }
        cnor_qemu_shell_print_bytes((const char *)entry + CNOR_SYS_USER_DIRECTORY_HEADER_BYTES,
                                    length);
        if (lh_bit_unpack_le32(entry) == CNOR_SYS_USER_DIRECTORY_DIRECTORY)
        {
            cnor_qemu_shell_print("/");
        }
        else if (lh_bit_unpack_le32(entry + CNOR_QEMU_SHELL_WORD * 2u))
        {
            cnor_qemu_shell_print(" over 4 GiB");
        }
        else
        {
            cnor_qemu_shell_print(" ");
            cnor_qemu_shell_print_number(lh_bit_unpack_le32(entry + CNOR_QEMU_SHELL_WORD));
            cnor_qemu_shell_print(" bytes");
        }
        if (entry[CNOR_SYS_USER_DIRECTORY_WRITTEN + CNOR_SYS_USER_DATETIME_MONTH])
        {
            cnor_qemu_shell_print(" ");
            print_time(entry + CNOR_SYS_USER_DIRECTORY_WRITTEN);
        }
        cnor_qemu_shell_print("\n");
    }
}

/**
 * @brief Print a file.
 * @param[in] path Terminated absolute path.
 */
static void
print_file(const char *path)
{
    static char data[CNOR_QEMU_SHELL_TRANSFER_BYTES];
    lh_u8_t transfer[CNOR_SYS_USER_FILE_IO_BYTES];
    lh_u32_t file, size, status;
    char last = '\n';
    if (cnor_qemu_program_call(CNOR_SYS_USER_FILE_OPEN, address(path), CNOR_FS_READ, &file) !=
        CNOR_SYSCALL_OK)
    {
        report(path, "not permitted or missing");
        return;
    }
    lh_bit_pack_le32(address(data), transfer);
    lh_bit_pack_le32(sizeof(data), transfer + CNOR_QEMU_SHELL_WORD);
    while ((status = cnor_qemu_program_call(CNOR_SYS_USER_FILE_READ, file, address(transfer),
                                            &size)) == CNOR_SYSCALL_OK &&
           size)
    {
        cnor_qemu_shell_print_bytes(data, size);
        last = data[size - 1u];
    }
    if (last != '\n')
    {
        cnor_qemu_shell_print("\n");
    }
    if (status != CNOR_SYSCALL_OK)
    {
        report(path, "read error");
    }
    (void)call(CNOR_SYS_USER_FILE_CLOSE, file);
}

/**
 * @brief Extend an open file by one text.
 * @param[in] file Token of a writable file.
 * @param[in] text Bytes to add.
 * @param[in] length Number of bytes, at most one line.
 * @return true if all of them are stored.
 */
static lh_bool_t
extend(lh_u32_t file, const char *text, lh_u32_t length)
{
    lh_u8_t transfer[CNOR_SYS_USER_FILE_IO_BYTES];
    lh_u32_t end, ignored, written;
    lh_bit_pack_le32(address(text), transfer);
    lh_bit_pack_le32(length, transfer + CNOR_QEMU_SHELL_WORD);
    return cnor_qemu_program_call(CNOR_SYS_USER_FILE_SIZE, file, 0, &end) == CNOR_SYSCALL_OK &&
           cnor_qemu_program_call(CNOR_SYS_USER_FILE_RESIZE, file, end + length, &ignored) ==
               CNOR_SYSCALL_OK &&
           cnor_qemu_program_call(CNOR_SYS_USER_FILE_SEEK, file, end, &ignored) ==
               CNOR_SYSCALL_OK &&
           cnor_qemu_program_call(CNOR_SYS_USER_FILE_WRITE, file, address(transfer), &written) ==
               CNOR_SYSCALL_OK &&
           written == length;
}

/**
 * @brief Open a file for writing and create it if it does not exist.
 * @param[in] path Terminated absolute path.
 * @param[out] file Token of the file.
 * @return true if the file is open.
 */
static lh_bool_t
open_target(const char *path, lh_u32_t *file)
{
    return cnor_qemu_program_call(CNOR_SYS_USER_FILE_OPEN, address(path), CNOR_FS_WRITE, file) ==
               CNOR_SYSCALL_OK ||
           (call(CNOR_SYS_USER_FILE_CREATE, address(path)) == CNOR_SYSCALL_OK &&
            cnor_qemu_program_call(CNOR_SYS_USER_FILE_OPEN, address(path), CNOR_FS_WRITE, file) ==
                CNOR_SYSCALL_OK);
}

/**
 * @brief Store one line in a file and create the file if it does not exist.
 * @param[in] path Terminated absolute path.
 * @param[in,out] text Terminated line; its terminator becomes a line end.
 * @param[in] keep Whether the present contents stay in front of the line.
 */
static void
write_file(const char *path, char *text, lh_bool_t keep)
{
    lh_u32_t file, ignored;
    lh_u32_t length = 0;
    while (text[length])
    {
        ++length;
    }
    text[length] = '\n';
    if (!open_target(path, &file))
    {
        report(path, "cannot be written");
        return;
    }
    if ((!keep &&
         cnor_qemu_program_call(CNOR_SYS_USER_FILE_RESIZE, file, 0, &ignored) != CNOR_SYSCALL_OK) ||
        !extend(file, text, length + 1u))
    {
        report(path, "write error");
    }
    (void)call(CNOR_SYS_USER_FILE_CLOSE, file);
}

/**
 * @brief Append the contents of one open file to another, empty one.
 * @param[in] source Token of the file to read, at its start.
 * @param[in] target Token of the file to write.
 * @param[in] size Length of the file to read in bytes.
 * @return true if every byte is stored.
 */
static lh_bool_t
append_all(lh_u32_t source, lh_u32_t target, lh_u32_t size)
{
    static char data[CNOR_QEMU_SHELL_TRANSFER_BYTES];
    lh_u8_t transfer[CNOR_SYS_USER_FILE_IO_BYTES];
    lh_u32_t done = 0;
    lh_u32_t reserved = 0;
    lh_bit_pack_le32(address(data), transfer);
    while (done < size)
    {
        lh_u32_t actual, written;
        if (done == reserved)
        {
            /* One call adds a limited length, which the following writes then fill. */
            lh_u32_t rest = size - reserved;
            reserved +=
                rest < CNOR_SYS_USER_FILE_GROWTH_BYTES ? rest : CNOR_SYS_USER_FILE_GROWTH_BYTES;
            if (cnor_qemu_program_call(CNOR_SYS_USER_FILE_RESIZE, target, reserved, &written) !=
                CNOR_SYSCALL_OK)
            {
                return lh_bool_false;
            }
        }
        lh_u32_t room = reserved - done;
        lh_bit_pack_le32(room < sizeof(data) ? room : (lh_u32_t)sizeof(data),
                         transfer + CNOR_QEMU_SHELL_WORD);
        if (cnor_qemu_program_call(CNOR_SYS_USER_FILE_READ, source, address(transfer), &actual) !=
                CNOR_SYSCALL_OK ||
            !actual || actual > reserved - done)
        {
            return lh_bool_false;
        }
        lh_bit_pack_le32(actual, transfer + CNOR_QEMU_SHELL_WORD);
        if (cnor_qemu_program_call(CNOR_SYS_USER_FILE_WRITE, target, address(transfer), &written) !=
                CNOR_SYSCALL_OK ||
            written != actual)
        {
            return lh_bool_false;
        }
        done += actual;
    }
    return lh_bool_true;
}

/**
 * @brief Copy a file. An existing target is replaced, an incomplete one is removed.
 * @param[in] from Terminated absolute path of the file to read.
 * @param[in] to Terminated absolute path of the copy.
 */
static void
copy(const char *from, const char *to)
{
    lh_u32_t source, target, size, ignored;
    if (cnor_qemu_program_call(CNOR_SYS_USER_FILE_OPEN, address(from), CNOR_FS_READ, &source) !=
        CNOR_SYSCALL_OK)
    {
        report(from, "not permitted or missing");
        return;
    }
    if (!open_target(to, &target))
    {
        report(to, "cannot be written");
        (void)call(CNOR_SYS_USER_FILE_CLOSE, source);
        return;
    }
    /* While the source is open its length is fixed. This refuses a copy onto itself,
     * whatever its path looks like, before anything is lost. */
    lh_bool_t emptied =
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_SIZE, source, 0, &size) == CNOR_SYSCALL_OK &&
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_RESIZE, target, 0, &ignored) == CNOR_SYSCALL_OK;
    lh_bool_t complete = emptied && append_all(source, target, size);
    (void)call(CNOR_SYS_USER_FILE_CLOSE, target);
    (void)call(CNOR_SYS_USER_FILE_CLOSE, source);
    if (!complete)
    {
        report(to, emptied ? "copy error" : "cannot be replaced");
        if (emptied)
        {
            (void)call(CNOR_SYS_USER_FILE_REMOVE, address(to));
        }
    }
}

/**
 * @brief Run a program and sleep until it has ended.
 * @param[in] path Terminated absolute path.
 * @param[in] argument Terminated argument text, possibly empty.
 */
static void
run(const char *path, const char *argument)
{
    lh_u32_t token, state, code;
    lh_usize_t length = 0;
    while (argument[length])
    {
        ++length;
    }
    if (length >= CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES)
    {
        report(path, "the text is too long");
        return;
    }
    lh_u32_t status =
        cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_RUN, address(path), address(argument), &token);
    if (status != CNOR_SYSCALL_OK)
    {
        report(path, status == CNOR_SYSCALL_UNAVAILABLE ? "no room for another program"
                                                        : "not permitted");
        return;
    }
    if (call(CNOR_SYS_USER_PROCESS_WAIT, token) != CNOR_SYSCALL_OK ||
        cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_STATUS, token, 0, &state) != CNOR_SYSCALL_OK ||
        cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0, &code) != CNOR_SYSCALL_OK)
    {
        report(path, "lost");
        return;
    }
    switch (state)
    {
    case CNOR_SYS_USER_PROCESS_EXITED:
        if (code != CNOR_QEMU_SHELL_SUCCESS)
        {
            cnor_qemu_shell_print(path);
            cnor_qemu_shell_print(": exit code ");
            cnor_qemu_shell_print_number(code);
            cnor_qemu_shell_print("\n");
        }
        return;
    case CNOR_SYS_USER_PROCESS_FAULTED:
        report(path, "stopped by a memory fault");
        return;
    case CNOR_SYS_USER_PROCESS_CANCELLED:
        report(path, "cancelled");
        return;
    default:
        report(path, "cannot be started");
        return;
    }
}

/**
 * @brief Execute one line.
 * @param[in,out] line Terminated line, cut into words.
 * @return false when the shell shall end.
 */
static lh_bool_t
execute(char *line)
{
    const char *command = word(&line);
    if (!*command || *command == '#')
    {
        return lh_bool_true;
    }
    if (lh_str_ptr_equals(command, "exit", lh_bool_false))
    {
        return lh_bool_false;
    }
    if (lh_str_ptr_equals(command, "help", lh_bool_false))
    {
        cnor_qemu_shell_print("help                  show this list\n"
                              "ls [directory]        list files, " CNOR_QEMU_SHELL_ROOT
                              " by default\n"
                              "cat file              print a file\n"
                              "write file text       replace a file by one line\n"
                              "append file text      add one line to a file\n"
                              "cp file new           copy a file, replacing an existing one\n"
                              "rm path               remove a file or an empty directory\n"
                              "mkdir path            create a directory\n"
                              "mv path new           rename or move a file or a directory\n"
                              "run program [text]    run a program and wait for it\n"
                              "date                  show the date and the time\n"
                              "exit                  end the shell\n"
                              "Put a path with spaces in quotation marks.\n");
        return lh_bool_true;
    }
    if (lh_str_ptr_equals(command, "date", lh_bool_false))
    {
        print_date();
        return lh_bool_true;
    }
    const char *path = word(&line);
    if (lh_str_ptr_equals(command, "ls", lh_bool_false))
    {
        list(*path ? path : CNOR_QEMU_SHELL_ROOT);
    }
    else if (lh_str_ptr_equals(command, "cat", lh_bool_false) && *path)
    {
        print_file(path);
    }
    else if (lh_str_ptr_equals(command, "write", lh_bool_false) && *path)
    {
        write_file(path, line, lh_bool_false);
    }
    else if (lh_str_ptr_equals(command, "append", lh_bool_false) && *path)
    {
        write_file(path, line, lh_bool_true);
    }
    else if (lh_str_ptr_equals(command, "cp", lh_bool_false) && *path)
    {
        copy(path, word(&line));
    }
    else if (lh_str_ptr_equals(command, "rm", lh_bool_false) && *path)
    {
        if (call(CNOR_SYS_USER_FILE_REMOVE, address(path)) != CNOR_SYSCALL_OK)
        {
            report(path, "cannot be removed");
        }
    }
    else if (lh_str_ptr_equals(command, "mkdir", lh_bool_false) && *path)
    {
        if (call(CNOR_SYS_USER_FILE_MKDIR, address(path)) != CNOR_SYSCALL_OK)
        {
            report(path, "cannot be created");
        }
    }
    else if (lh_str_ptr_equals(command, "mv", lh_bool_false) && *path)
    {
        lh_u32_t ignored;
        if (cnor_qemu_program_call(CNOR_SYS_USER_FILE_RENAME, address(path), address(word(&line)),
                                   &ignored) != CNOR_SYSCALL_OK)
        {
            report(path, "cannot be renamed");
        }
    }
    else if (lh_str_ptr_equals(command, "run", lh_bool_false) && *path)
    {
        run(path, line);
    }
    else
    {
        report(command, "unknown command or missing path, try help");
    }
    return lh_bool_true;
}

void
cnor_qemu_program_main(void)
{
    static char line[CNOR_QEMU_SHELL_LINE_BYTES];
    cnor_qemu_shell_print("CNOR shell, try help\n");
    for (;;)
    {
        cnor_qemu_shell_print("cnor> ");
        switch (cnor_qemu_shell_line_read(line))
        {
        case CNOR_QEMU_SHELL_LINE_READY:
            if (!execute(line))
            {
                cnor_qemu_shell_exit(CNOR_QEMU_SHELL_SUCCESS);
            }
            break;
        case CNOR_QEMU_SHELL_LINE_LONG:
            report("line dropped", "too long");
            break;
        case CNOR_QEMU_SHELL_LINE_LOST:
            report("line dropped", "some input was lost");
            break;
        default:
            cnor_qemu_shell_exit(CNOR_QEMU_SHELL_FAILURE);
        }
    }
}
