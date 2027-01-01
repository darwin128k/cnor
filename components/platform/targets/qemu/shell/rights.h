/**
 * @file
 * @brief What a program started by the shell composition may do.
 */
#ifndef CNOR_QEMU_SHELL_RIGHTS_H
#define CNOR_QEMU_SHELL_RIGHTS_H

#include "cnor/sys/user/directory/grant.h"
#include "cnor/sys/user/file/grant.h"
#include "cnor/sys/user/process/grant.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Immutable policy chosen by the kernel for one path; every program may print.
 */
struct cnor_qemu_shell_rights
{
    /**
     * @brief Files that it may open.
     */
    const cnor_sys_user_file_grant_t *files;
    /**
     * @brief Number of files.
     */
    lh_usize_t file_count;
    /**
     * @brief Directories that it may list.
     */
    const cnor_sys_user_directory_grant_t *directories;
    /**
     * @brief Number of directories.
     */
    lh_usize_t directory_count;
    /**
     * @brief Programs that it may run.
     */
    const cnor_sys_user_process_grant_t *programs;
    /**
     * @brief Number of programs.
     */
    lh_usize_t program_count;
    /**
     * @brief Whether it may read the console.
     */
    lh_bool_t input;
    /**
     * @brief Whether it may read the wall clock.
     */
    lh_bool_t clock;
};
/**
 * @brief Alias for the policy of one program.
 */
typedef struct cnor_qemu_shell_rights cnor_qemu_shell_rights_t;

#endif /* CNOR_QEMU_SHELL_RIGHTS_H */
