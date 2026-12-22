#include <errno.h>
#include <stdio.h>

#include "homeaccounting_storage_engine.h"

int main()
{
    int ret = storage_engine_init(500000000, "example/data");
    if (ret == -1)
    {
        int err = errno; // save previous errno because the next line might override it
        printf("Error: %d\n", errno);
        errno = err;
        return -1;
    }
    ret = storage_engine_graceful_shutdown();
    if (ret == -1)
    {
        int err = errno; // save previous errno because the next line might override it
        printf("Error: %d\n", errno);
        errno = err;
        return -1;
    }
    return 0;
}