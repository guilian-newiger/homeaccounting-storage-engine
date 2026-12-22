#include <unistd.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <linux/stat.h>
#include <linux/fcntl.h>
#include <string.h>
#include <assert.h>
#include <errno.h>

#include "../include/homeaccounting_storage_engine.h"
#include "buffer_pool_manager.h"
#include "query_execution.h"
#include "io.h"

static const float MEMORY_SPLIT_BUFFER_POOL = 0.8; // use this fraction of available memory to the buffer pool. The rest is used for querying (joins, aggregation, ...) and other

/**
 * Allocates available_memory bytes for the buffer pool, querying (joins, aggregation, ...) and other.
 * Make sure to call
 * @param available_memory How much RAM in bytes are you willing and able to dedicate to the homeaccounting storage engine? Must be at least 500 MB.
 * @return 0, if available_memory was an acceptable value and if allocation was successful. Otherwise -1 and errno contains more specific information about the error.
 */
int memory_init(size_t available_memory)
{
    BUFFER_POOL_SIZE = MEMORY_SPLIT_BUFFER_POOL * available_memory;
    size_t rest_memory_size = (1 - MEMORY_SPLIT_BUFFER_POOL) * available_memory;
    QUERY_EXECUTION_MEMORY_SIZE = rest_memory_size - OTHER_MEMORY_SIZE;

    //align the memory as required for DIRECT I/O
    BUFFER_POOL_BASE = aligned_alloc(STX_DIO_MEM_ALIGN, BUFFER_POOL_SIZE);
    if (BUFFER_POOL_BASE == NULL)
    {
        assert(errno != EINVAL); // STX_DIO_MEM_ALIGN should always be powers of two, otherwise it's a programming error
        return -1; // errno == ENOMEM here
    }

    OTHER_MEMORY_BASE = aligned_alloc(STX_DIO_MEM_ALIGN, OTHER_MEMORY_SIZE);
    if (OTHER_MEMORY_BASE == NULL)
    {
        assert(errno != EINVAL);
        return -1;
    }

    QUERY_EXECUTION_MEMORY_BASE = aligned_alloc(STX_DIO_MEM_ALIGN, QUERY_EXECUTION_MEMORY_SIZE);
    if (OTHER_MEMORY_BASE == NULL)
    {
        assert(errno != EINVAL);
        return -1;
    }
    return 0;
}

int storage_engine_init(size_t available_memory, const char* database_path)
{
    // Get info about our file system that we need for direct I/O:
    const size_t database_path_size = strlen(database_path) + 13 + 1; // 13 for "/database.dat", 1 for null terminator
    char database_dat_path[database_path_size];
    snprintf(database_dat_path, database_path_size, "%s/database.dat", database_path);
    printf("%s\n", database_dat_path);
    struct statx stx;
    constexpr unsigned int mask = STATX_DIO_READ_ALIGN | STATX_DIOALIGN; // | STATX_WRITE_ATOMIC not gonna rely on atomic writes because not all targeted file systems support it
    // Using linux/stat.h instead of sys/statx and using this weird syscall as a workaround because sys/statx kept insisting that "error: storage size of ‘statxbuf’ isn’t known". Took inspiration from https://github.com/torvalds/linux/blob/master/samples/vfs/test-statx.c
    int ret = syscall(__NR_statx, AT_FDCWD, database_dat_path, AT_SYMLINK_NOFOLLOW, mask, &stx);
    if (ret != 0)
    {
        return -1;
    }

    STX_DIO_MEM_ALIGN = stx.stx_dio_mem_align;
    STX_DIO_OFFSET_ALIGN = stx.stx_dio_offset_align;
    STX_DIO_READ_OFFSET_ALIGN = stx.stx_dio_read_offset_align;
    PAGE_SIZE = getpagesize();

    ret = memory_init(available_memory);
    if (ret == -1)
    {
        return -1;
    }
    return 0;
}

int storage_engine_graceful_shutdown()
{
    //Free all memory allocated by the homeaccounting storage engine.
    free(BUFFER_POOL_BASE);
    free(OTHER_MEMORY_BASE);
    free(QUERY_EXECUTION_MEMORY_BASE);
    return 0;
}