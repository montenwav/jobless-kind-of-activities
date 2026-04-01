#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define POOL_SIZE 1024 // Total memory pool size

typedef struct Block {
  struct Block *next;
} Block;

typedef struct {
  struct Block *freeList;
  unsigned char pool[POOL_SIZE];
} MemoryPool;

void *allocateMemory(MemoryPool *pool) {
  if (pool->freeList == NULL) {
    printf("Heap is empty\n");
    return 0;
  }

  Block *block = pool->freeList;
  pool->freeList = block->next;

  return (void *)block;
}

void freeMemory(MemoryPool *pool, void *ptr) {
  Block *block = (Block *)ptr;
  block->next = pool->freeList;
  pool->freeList = block;
  free(block);
}

void initMemory(MemoryPool *pool) {
  pool->freeList = (Block *)pool->pool;
  Block *current = pool->freeList;

  for (int i = 0; i < (POOL_SIZE / sizeof(Block)) - 1; i++) {
    current->next = (Block *)((unsigned char *)current + sizeof(Block));
    current = current->next;
  }
  current->next = NULL;
}

int main() {
  MemoryPool pool;
  initMemory(&pool);

  void *block1 = allocateMemory(&pool);
  void *block2 = allocateMemory(&pool);
  void *block3 = allocateMemory(&pool);
  void *block4 = allocateMemory(&pool);
  printf("%p\n", block1);
  printf("%p\n", block2);
  printf("%p\n", block3);
  printf("%p\n", block4);

  freeMemory(&pool, block1);
  freeMemory(&pool, block2);
  freeMemory(&pool, block3);
  freeMemory(&pool, block4);

  return 0;
}
