#ifndef HOMEACCOUNTING_STORAGE_ENGINE_H
#define HOMEACCOUNTING_STORAGE_ENGINE_H
#include <stddef.h>

/**
 * Sets up the homeaccounting_storage_engine synchronously.
 * Allocates available_memory bytes. Don't forget to call graceful_shutdown before exiting the process.
 * @param available_memory How much RAM in bytes are you willing and able to dedicate to the homeaccounting storage engine? Must be at least 500 MB.
 * @param database_path Path to the directory containing database.dat without trailing slash
 * @return 0, if available_memory was an acceptable value and if allocation was successful. Otherwise -1 and errno contains more specific information about the error.
 */
int storage_engine_init(size_t available_memory, const char* database_path);
/**
 * Writes dirty pages to disk, closes file handles, frees allocated memory.
 * @return 0, if successful. Otherwise -1 and errno contains more specific information about the error.
 */
int storage_engine_graceful_shutdown();

#endif // HOMEACCOUNTING_STORAGE_ENGINE_H