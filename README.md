# Data structures practice

I use AI tools for most of my coding now. This project is a sanity check: I write
classic data structures myself, in C++, so that I keep understanding how they work
instead of only prompting for them.

## What's here

| File | What it is |
|---|---|
| `stack/stack.h` | Fixed-size array stack (`push`, `pop`, `top`, `pull`, `dump`) |
| `stack/single_linked_list.h` | Singly linked list with `append`, `insertIndex` and a merge sort |
| `stack/test.cpp` | Small driver for the stack |
| `stack/linked_list_test.cpp` | Tests for the linked list (append, insert, sort) |

## Running the linked list tests

From a "Developer Command Prompt for VS", inside the `stack` folder:

```
cl /EHsc /std:c++20 linked_list_test.cpp && linked_list_test.exe
```

It prints a `[PASS]` or `[FAIL]` line per test and a total at the end.

## Status

Work in progress. More structures will be added as I go.
