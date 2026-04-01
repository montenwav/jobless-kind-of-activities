#include <iostream>

int main() {
  int arr[] = {9, 4, 5, 6, 7, 8, 1, 2};
  int temp;

  for (int i = 0; i < std::size(arr) - 1; i++) {
    std::cout << i << std::endl;

    for (int j = 0; j < std::size(arr) - i - 1; j++) {
      std::cout << i << std::endl;
      if (arr[j] > arr[j + 1]) {
        temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }

  for (int i = 0; i < std::size(arr); i++) {
    std::cout << arr[i] << "\n";
  }

  return 0;
}
