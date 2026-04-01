#include <iostream>
#include <vector>
using namespace std;

#define CAPACITY 10

void push_back(int *&arr, size_t &size, size_t &capacity, size_t value) {
  cout << arr << endl;
  if (size >= capacity) {
    capacity *= 2;

    int *newArr = new int[capacity];

    for (size_t j = 0; j < size; j++) {
      newArr[j] = arr[j];
    }

    delete[] arr;
    arr = newArr;
  }

  arr[size] = value;
  size++;
}

int main() {
  size_t capacity = CAPACITY;
  size_t size = 0;

  int *arr = new int[capacity];
  cout << arr << endl;
  push_back(arr, size, capacity, 42);

  for (size_t i = 0; i < capacity; i++) {
    cout << arr[i] << endl;
  }

  delete[] arr;
  return 0;
}
