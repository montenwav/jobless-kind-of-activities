#include <iostream>
using namespace std;

class Queue {
private:
  int count = 0;
  int capacity = 10;
  int *data = new int[capacity];

public:
  void push(int value) {
    if (capacity == count) {
      capacity *= 2;

      int *newData = new int[capacity];

      for (int i = 0; i < count; i++) {
        newData[i] = data[i];
      }

      delete[] data;
      data = newData;
    }

    data[count] = value;
    count++;
  }

  int pull() {
    if (count == 0)
      return -1;

    int val = data[0];

    for (int i = 1; i < count; i++) {
      data[i - 1] = data[i];
    }

    count--;

    return val;
  }

  void print_queue() {
    for (int i = 0; i < count; i++) {
      cout << data[i] << endl;
    }
  }
};

int main() {
  Queue q;
  q.push(42);
  q.push(42);
  q.push(42);
  q.push(42);
  cout << "pulled: " << q.pull();
  cout << "pulled: " << q.pull();
  cout << "pulled: " << q.pull();

  q.print_queue();
}
