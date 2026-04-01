#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CAPACITY 1000

struct KeyVal {
  char *key;
  int value;
};

struct HashMap {
  struct KeyVal arr[CAPACITY];
};

void initArrValues(struct HashMap *initArr) {
  srand(time(NULL));

  int lower = 97, upper = 122;

  for (int i = 0; i < CAPACITY; i++) {
    char *res = malloc(6);

    for (int j = 0; j < 5; j++) {
      res[j] = lower + (rand() % (upper - lower + 1));
    }
    res[5] = '\0';

    initArr->arr[i].key = res;
    initArr->arr[i].value = i;
  }
}

int hash(char *key) {
  int result = 0;

  for (int i = 0; i < strlen(key); i++) {
    result += (int)key[i];
  }

  return result % CAPACITY;
}

void setValue(struct HashMap *map, char *key, int value) {
  int idx = hash(key);

  while (map->arr[idx].key != NULL) {
    idx = (idx + 1) % CAPACITY;
  }

  map->arr[idx].key = strdup(key); // копия ключа
  map->arr[idx].value = value;
}

int getValue(struct HashMap *map, char *key) {
  for (int i = 0; i < CAPACITY; i++) {
    if (map->arr[i].key && strcmp(map->arr[i].key, key) == 0)
      return map->arr[i].value;
  }
  return -1; // не найден
}

void initMap(struct HashMap *map, struct HashMap *initArr) {
  for (int i = 0; i < CAPACITY; i++) {
    setValue(map, initArr->arr[i].key, initArr->arr[i].value);
  }
}

int main() {
  struct HashMap *map = malloc(sizeof(struct HashMap));
  struct HashMap *initArr = malloc(sizeof(struct HashMap));

  initArrValues(initArr);
  initMap(map, initArr);

  clock_t start, end;
  double cpu_time_used;

  int i = 0;
  int lower = 97, upper = 122;

  start = clock();
  printf("O(n)\n");
  while (i < CAPACITY) {
    int target = rand() % CAPACITY;
    if (target == initArr->arr[i].value)
      i++;
  }
  end = clock();
  // Calculate the time difference in seconds
  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Execution time: %f seconds\n", cpu_time_used);

  start = clock();
  // printf("{\n");
  printf("O(1)\n");
  for (int j = 0; j < CAPACITY; j++) {
    getValue(map, initArr->arr[j].key);
    // struct KeyVal pair = getValue(map, initArr->arr[i].key);
    // printf("  %s: %d\n", pair.key, pair.value);
  }
  // printf("}\n");
  end = clock();

  cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Execution time: %f seconds\n", cpu_time_used);

  // free
  for (int j = 0; j < CAPACITY; j++) {
    free(map->arr[j].key);
  }
  free(map);
  free(initArr);

  return 0;
}
