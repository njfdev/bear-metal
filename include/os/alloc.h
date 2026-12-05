#ifndef _ALLOC_H_
#define _ALLOC_H_

#include <stdint.h>

// 127 MiB of heap space
#define HEAP_START 0x01000000
#define HEAP_END 0x80000000
#define HEAP_BLOCK_SIZE 0x1000
#define HEAP_TABLE_LENGTH (HEAP_END-HEAP_START)/HEAP_BLOCK_SIZE

typedef uint32_t heap_table_t[HEAP_TABLE_LENGTH];

/*
 * Allocates n bytes of memory on the heap and zeros
 * it out.
 *
 * @param n number of bytes to allocate
 * @return pointer to allocated memory
*/
void* malloc(unsigned long n);

/*
 * Change size of previously allocated memory pointer, copying
 * existing data over.
 *
 * @param orig pointer to original heap memory
 * @param n new length in bytes to allocate
 * @return new pointer to allocated memory
*/
void* realloc(void* orig, unsigned long n);

/*
 * Frees heap memory associated with a previously allocated
 * pointer.
 * 
 * @param mem pointer to free
*/
void free(void* mem);

#endif