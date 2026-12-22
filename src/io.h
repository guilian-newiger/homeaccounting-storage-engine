#ifndef IO_H
#define IO_H
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

static size_t PAGE_SIZE;
static uint32_t STX_DIO_MEM_ALIGN = 0;
static uint32_t STX_DIO_OFFSET_ALIGN = 0;
static uint32_t STX_DIO_READ_OFFSET_ALIGN = 0;

/**
 *
 * @param page base pointer to the page to flush to disk (page size is determined in PAGE_SIZE)
 * @param fd file descriptor to the file to which to flush the page
 * @param offset offset within the file fd at which to write the page (must be page-aligned)
 * @return When this function returns with 0, the page is guaranteed to be fully written to disk (no torn-write). Returns -1 in case of an error. See errno for more information in that case
 */
int flush_page(void* page, FILE* fd, int offset);

#endif // IO_H