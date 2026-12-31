/**
 * @file
 * @brief Optional Linux x86-64 proof of both directions of hardware W^X.
 * This hosted adapter is not used by the bare-metal kernel.
 */
/**
 * @brief Enable the Linux anonymous mapping declaration for this hosted-only test.
 */
#ifndef _DEFAULT_SOURCE
#    define _DEFAULT_SOURCE

#endif /* _DEFAULT_SOURCE */
#include "cnor/module/arena.h"
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Return test failure at the assertion site.
 * @param[in] condition Test assertion.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Code fixture's expected return value.
 */
#ifndef EXPECTED
#    define EXPECTED 42
#endif /* EXPECTED */

/**
 * @brief Hosted single-page native protection state.
 */
struct host_page
{
    /**
     * @brief Exclusive page mapping.
     */
    uint8_t *bytes;
    /**
     * @brief Native page size.
     */
    size_t size;
};
/**
 * @brief Alias for one hosted code page.
 */
typedef struct host_page host_page_t;

/**
 * @brief Native zero-argument test routine.
 * @return Expected integer value.
 */
typedef int (*native_fn_t)(void);

/**
 * @brief Change one page atomically between RW/NX and RX.
 * @param[in,out] context Hosted page state.
 * @param[in] sealed True for RX, false for RW/NX.
 * @return true on successful permission change.
 */
static lh_bool_t
protect(void *context, lh_bool_t sealed)
{
    host_page_t *page = context;
    return mprotect(page->bytes, page->size, PROT_READ | (sealed ? PROT_EXEC : PROT_WRITE)) == 0;
}

/**
 * @brief Synchronize native instruction visibility.
 * @param[in,out] context Hosted page state.
 */
static void
sync_code(void *context)
{
    host_page_t *page = context;
    __builtin___clear_cache((char *)page->bytes, (char *)page->bytes + page->size);
}

/**
 * @brief Attempt a forbidden operation in a separate child process.
 * @param[in,out] page Hosted test page.
 * @param[in] execute True for instruction fetch; false for byte write.
 * @return true if the operating system reports a protection signal.
 */
static lh_bool_t
fault(host_page_t *page, lh_bool_t execute)
{
    pid_t pid = fork();
    if (pid < 0)
    {
        return false;
    }
    if (!pid)
    {
        if (execute)
        {
            native_fn_t entry = (native_fn_t)(lh_uaddr_t)page->bytes;
            (void)entry();
        }
        else
        {
            *(volatile uint8_t *)page->bytes ^= UINT8_MAX;
        }
        _exit(0);
    }
    int status;
    return waitpid(pid, &status, 0) == pid && WIFSIGNALED(status) &&
           (WTERMSIG(status) == SIGSEGV || WTERMSIG(status) == SIGBUS);
}

/**
 * @brief Verify real NX during staging and write denial after sealing.
 * @return Zero for successful assertions.
 */
int
main(void)
{
    struct rlimit no_core = {0, 0};
    CHECK(setrlimit(RLIMIT_CORE, &no_core) == 0);
    long size = sysconf(_SC_PAGESIZE);
    CHECK(size > 0);
    host_page_t page;
    page.size = (size_t)size;
    page.bytes = mmap(NULL, page.size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    CHECK(page.bytes != MAP_FAILED);
    /* x86-64: mov eax, 42; ret. Independent test bytes, never loaded as kernel code. */
    uint8_t code[] = {0xb8, EXPECTED, 0, 0, 0, 0xc3};
    cnor_module_arena_t arena = {0};
    cnor_module_arena_backend_t backend = {CNOR_MODULE_CODE_WX, protect, sync_code, &page};
    CHECK(cnor_module_arena_init(&arena, page.bytes, page.size, &backend, CNOR_MODULE_CODE_WX));
    memcpy(page.bytes, code, sizeof(code));
    CHECK(fault(&page, true));
    CHECK(cnor_module_arena_stage(&arena, code, sizeof(code)));
    native_fn_t entry = (native_fn_t)(lh_uaddr_t)page.bytes;
    CHECK(entry() == EXPECTED);
    CHECK(fault(&page, false));
    CHECK(!memcmp(page.bytes, code, sizeof(code)) && entry() == EXPECTED);
    CHECK(cnor_module_arena_release(&arena));
    for (size_t i = 0; i < page.size; ++i)
    {
        CHECK(!page.bytes[i]);
    }
    memcpy(page.bytes, code, sizeof(code));
    CHECK(fault(&page, true));
    CHECK(munmap(page.bytes, page.size) == 0);
    return 0;
}
