#pragma once
#include <iostream>

template <typename T> class Stack {
private:
  static const int MAX = 100;
  T can[MAX];
  int topIndex;

public:
  Stack() { topIndex = -1; }
  ~Stack() { delete[] can; }
  bool isEmpty() { return (topIndex == -1); }
  bool isFull() { return (topIndex == MAX - 1); }
  void push(T val) {
    if (isFull()) {
      std::cout << "Stack Overflow" << std::endl;
      return;
    }
    can[++topIndex] = val;
  }
  void pop() {
    if (isEmpty()) {
      std::cout << "Stack Underflow" << std::endl;
      return;
    }
    --topIndex;
  }
  T top() {
    if (isEmpty()) {
      std::cout << "Stack is empty" << std::endl;
      return;
    }
    return can[topIndex];
  }

  T pull() {
    if (isEmpty()) {
      std::cout << "Stack is empty" << std::endl;
      return;
    }
    T chip = can[topIndex];
    --topIndex;
    return chip;
  }
  void dump() {
    while (topIndex >= 0) {
      std::cout << pull() << std::endl;
    }
  }
};
