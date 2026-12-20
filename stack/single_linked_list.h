#pragma once
#include <iostream>

template <typename T> class single_Linked_List {
private:
  struct Node {
    T data;
    Node *next;
    Node(T val) {
      data = val;
      next = nullptr;
    }
  };
  Node *head;

  Node *split(Node *head) {
    Node *fast = head;
    Node *slow = head;
    while (fast != nullptr && fast->next != nullptr) {
      fast = fast->next->next;
      if (fast != nullptr) {
        slow = slow->next;
      }
    }
    Node *temp = slow->next;
    slow->next = nullptr;
    return temp;
  }
  Node *merge(Node *first, Node *second) {
    if (first == nullptr)
      return second;
    if (second == nullptr)
      return first;

    if (first->data < second->data) {
      first->next = merge(first->next, second);
      return first;
    } else {
      second->next = merge(first, second->next);
      return second;
    }
  }

  Node *mergeSort(Node *head) {
    if (head == nullptr || head->next == nullptr)
      return head;
    Node *second = split(head);
    head = mergeSort(head);
    second = mergeSort(second);
    return merge(head, second);
  }

public:
  single_Linked_List() { head = nullptr; }
  ~single_Linked_List() {
    Node *current = head;
    while (current != nullptr) {
      Node *next = current->next;
      delete current;
      current = next;
    }
  }

  void append(T val) {
    Node *newNode = new Node(val);
    if (head == nullptr) {
      head = newNode;
    } else {
      Node *current = head;
      while (current->next != nullptr) {
        current = current->next;
      }
      current->next = newNode;
    }
  }
  void insertIndex(T val, int index) {
    Node *newNode = new Node(val);
    if (index == 0) {
      newNode->next = head;
      head = newNode;
    } else {
      Node *previous = nullptr;
      Node *current = head;
      for (int i = 0; i < index; i++) {
        if (current == nullptr) {
          std::cout << "Index out of bounds" << std::endl;
          delete newNode;
          return;
        }
        previous = current;
        current = current->next;
      }
      previous->next = newNode;
      newNode->next = current;
    }
  }
  void sort() { head = mergeSort(head); }
  // Prints the list as "1 -> 2 -> 3" (empty list prints nothing).
  void print(std::ostream &os = std::cout) const {
    Node *current = head;
    while (current != nullptr) {
      os << current->data;
      if (current->next != nullptr)
        os << " -> ";
      current = current->next;
    }
  }
};
