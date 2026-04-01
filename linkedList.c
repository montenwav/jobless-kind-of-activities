#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int value;
  struct Node *next;
  struct Node *prev;
} Node;

typedef struct {
  Node *freeList;
} List;

void removeNode(Node **head, Node *node) {
  if (!node)
    return;

  if (node->prev) {
    node->prev->next = node->next;
  } else
    *head = node->next;

  if (node->next) {
    node->next->prev = node->prev;
  }

  free(node);
}

Node *initList(List *list, int nodeCount) {
  Node *head = malloc(sizeof(Node));
  if (!head)
    exit(1);

  head->next = NULL;
  head->prev = NULL;

  list->freeList = head;
  Node *current = head;

  for (int i = 1; i < nodeCount; i++) {
    Node *newNode = malloc(sizeof(Node));
    if (!newNode)
      exit(1);

    newNode->next = NULL;
    newNode->prev = current;

    current->next = newNode;
    current = newNode;
  }
  current->next = NULL;

  return head;
}

int main() {
  int NODE_COUNT = 5;
  List *list = malloc(sizeof(List));
  Node *head = initList(list, NODE_COUNT);

  Node *current = head;
  int i = 0;

  removeNode(&head, current->next);

  while (current) {
    printf("node %d: %p\n", i++, (void *)current);
    current = current->next;
  }

  return 0;
}
