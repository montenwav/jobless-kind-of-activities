#include <stdio.h>
#include <stdlib.h>

typedef struct Stack {
  int count;
  int capacity;
  int *data;
} Stack;

void stack_free(Stack *s) {
  if (!s)
    return;

  if (s->data)
    free(s->data);
  free(s);
}

void stack_push(Stack *s, int *obj) {
  if (s->count == s->capacity) {
    s->capacity *= 2;
    s->data = realloc(s->data, sizeof(void *) * s->capacity);
    if (!s->data)
      exit(1);
  }

  s->data[s->count] = *obj;
  s->count++;
}

int stack_pop(Stack *s) {
  if (s->count == 0)
    return 0;
  s->count--;

  return s->data[s->count];
}

int main() {
  int capacity = 5;
  Stack *s = malloc(sizeof(Stack));
  if (!s)
    exit(1);

  s->count = 0;
  s->capacity = capacity;
  s->data = malloc(sizeof(void *) * capacity);
  if (!s->data)
    exit(1);

  free(s->data);
  return 0;
}
