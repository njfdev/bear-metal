#include "os/alloc.h"

static heap_table_t heap_table;

void* malloc(unsigned long n) {
  if (n == 0) return 0;

  uint32_t blocks_needed = ((n-1)/HEAP_BLOCK_SIZE)+1;

  // search for contiguous number of blocks needed
  uint32_t possible_index = 0;
  uint32_t blocks_found = 0;
  for (int i = 0; i < HEAP_TABLE_LENGTH; i++) {
    // if current block allocated, try again with next
    if (heap_table[i] != 0) {
      possible_index = i+1;
      blocks_found = 0;
      continue;
    }

    blocks_found++;

    // if block allocated and long enough, then we can alloc
    if (blocks_found == blocks_needed) {
      break;
    }
  }

  if (possible_index >= HEAP_TABLE_LENGTH || blocks_found < blocks_needed) {
    return 0; // nullptr
  }

  // assign block start addresses in table
  uint32_t address = possible_index*HEAP_BLOCK_SIZE + HEAP_START;
  for (int i = possible_index; i < possible_index+blocks_needed; i++) {
    heap_table[i] = address;
  }

  // set everything to 0
  for (int i = 0; i < n; i++)
    *((char*)(address+i)) = 0;

  return (void*) address;
}

void* realloc(void* orig, unsigned long n) {
  uint32_t orig_address = (uint32_t) orig;
  uint32_t orig_block_count = 0;
  uint32_t orig_table_index = (uint32_t)((orig_address - HEAP_START) / HEAP_BLOCK_SIZE);

  // count blocks of orig
  for (int i = orig_table_index; i < HEAP_TABLE_LENGTH; i++) {
    if (heap_table[i] != orig_address) {
      break;
    }
    orig_block_count++;
  }

  void* new = malloc(n);

  if (new == 0) {
    free(orig);
    return 0;
  }

  uint32_t orig_bytes = orig_block_count * HEAP_BLOCK_SIZE;
  uint32_t bytes_to_copy = orig_bytes <= n ? orig_bytes : n;

  // copy bytes of orig block to new address
  for (int i = 0; i < bytes_to_copy; i++) {
    *((char*)new+i) = *((char*)orig+i);
  }

  free(orig);

  return new;
}

void free(void* mem) {
  uint32_t address = (uint32_t) mem;

  uint32_t table_index = (address - HEAP_START) / HEAP_BLOCK_SIZE;

  for (int i = table_index; i < HEAP_TABLE_LENGTH && heap_table[i] == address; i++) {
    heap_table[i] = 0;
  }
}