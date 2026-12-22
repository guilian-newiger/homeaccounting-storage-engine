#ifndef BUFFER_POOL_MANAGER_H
#define BUFFER_POOL_MANAGER_H
#include <stddef.h>

static size_t BUFFER_POOL_SIZE;
static void* BUFFER_POOL_BASE;

static constexpr size_t OTHER_MEMORY_SIZE = 4096; // fixed amount of memory needed for all the other stuff.
static void* OTHER_MEMORY_BASE;

#endif // BUFFER_POOL_MANAGER_H