#include <stdio.h>
#include <stdlib.h>

void resize(int **arr, size_t new_capacity) {
  int *tmp = realloc(*arr, new_capacity * sizeof(int));
  if (!tmp) {
    printf("Reallocation failed\n");
    exit(1);
  }
  *arr = tmp;
}

int main() {
  size_t capacity = 10;
  int count = 0;

  int *arr = malloc(capacity * sizeof(int));
  if (!arr)
    return 1;

  for (int i = 0; i < 50; i++) {
    if (count >= capacity) {
      capacity *= 2;
      resize(&arr, capacity);
    }

    arr[count++] = 42;
  }

  for (int i = 0; i < capacity; i++) {
    printf("%d\n", arr[i]);
  }

  printf("Capacity: %zu\n", capacity);

  free(arr);
  return 0;
}
