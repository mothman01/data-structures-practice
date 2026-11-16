// Tests for single_Linked_List (single_linked_list.h).
// Standalone program: build and run it separately from the stack project.
//
//   From a "Developer Command Prompt for VS":
//     cl /EHsc /std:c++20 linked_list_test.cpp && linked_list_test.exe

#include <iostream>
#include <sstream>
#include <string>
#include "single_linked_list.h"

static int passed = 0;
static int failed = 0;

// Turns the list into a string like "1 -> 2 -> 3" so it can be compared.
template <typename T>
std::string contents(const single_Linked_List<T>& list) {
    std::ostringstream out;
    list.print(out);
    return out.str();
}

// Captures anything the code writes to std::cout (e.g. "Index out of bounds").
struct CaptureCout {
    std::ostringstream buffer;
    std::streambuf* old;
    CaptureCout() : old(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CaptureCout() { std::cout.rdbuf(old); }
    std::string text() const { return buffer.str(); }
};

void check(const std::string& testName, const std::string& actual, const std::string& expected) {
    if (actual == expected) {
        std::cout << "[PASS] " << testName << "\n";
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << "\n"
                  << "       expected: \"" << expected << "\"\n"
                  << "       actual:   \"" << actual << "\"\n";
        failed++;
    }
}

// ---------- append ----------

void test_new_list_is_empty() {
    single_Linked_List<int> list;
    check("new list is empty", contents(list), "");
}

void test_append_one() {
    single_Linked_List<int> list;
    list.append(5);
    check("append one value", contents(list), "5");
}

void test_append_many_keeps_order() {
    single_Linked_List<int> list;
    list.append(1);
    list.append(2);
    list.append(3);
    check("append keeps insertion order", contents(list), "1 -> 2 -> 3");
}

// ---------- insertIndex ----------

void test_insert_at_front() {
    single_Linked_List<int> list;
    list.append(2);
    list.append(3);
    list.insertIndex(1, 0);
    check("insertIndex at 0 puts value at front", contents(list), "1 -> 2 -> 3");
}

void test_insert_into_empty_list() {
    single_Linked_List<int> list;
    list.insertIndex(7, 0);
    check("insertIndex at 0 on empty list", contents(list), "7");
}

void test_insert_in_middle() {
    single_Linked_List<int> list;
    list.append(1);
    list.append(3);
    list.insertIndex(2, 1);
    check("insertIndex in the middle", contents(list), "1 -> 2 -> 3");
}

void test_insert_at_end() {
    single_Linked_List<int> list;
    list.append(1);
    list.append(2);
    list.insertIndex(3, 2); // index == size -> becomes last element
    check("insertIndex at index == size appends", contents(list), "1 -> 2 -> 3");
}

void test_insert_out_of_bounds() {
    single_Linked_List<int> list;
    list.append(1);
    list.append(2);
    std::string message;
    {
        CaptureCout capture;
        list.insertIndex(99, 5);
        message = capture.text();
    }
    check("insertIndex past end leaves list unchanged", contents(list), "1 -> 2");
    check("insertIndex past end prints error", message, "Index out of bounds\n");
}

void test_insert_out_of_bounds_on_empty() {
    single_Linked_List<int> list;
    std::string message;
    {
        CaptureCout capture;
        list.insertIndex(5, 1);
        message = capture.text();
    }
    check("insertIndex 1 on empty list leaves it empty", contents(list), "");
    check("insertIndex 1 on empty list prints error", message, "Index out of bounds\n");
}

// ---------- sort ----------

void test_sort_empty() {
    single_Linked_List<int> list;
    list.sort();
    check("sort empty list", contents(list), "");
}

void test_sort_single() {
    single_Linked_List<int> list;
    list.append(42);
    list.sort();
    check("sort single element", contents(list), "42");
}

void test_sort_two() {
    single_Linked_List<int> list;
    list.append(2);
    list.append(1);
    list.sort();
    check("sort two elements", contents(list), "1 -> 2");
}

void test_sort_unsorted() {
    single_Linked_List<int> list;
    int values[] = { 5, 3, 8, 1, 9, 2, 7 };
    for (int v : values) list.append(v);
    list.sort();
    check("sort unsorted (odd length)", contents(list), "1 -> 2 -> 3 -> 5 -> 7 -> 8 -> 9");
}

void test_sort_even_length() {
    single_Linked_List<int> list;
    int values[] = { 4, 1, 3, 2 };
    for (int v : values) list.append(v);
    list.sort();
    check("sort unsorted (even length)", contents(list), "1 -> 2 -> 3 -> 4");
}

void test_sort_already_sorted() {
    single_Linked_List<int> list;
    for (int i = 1; i <= 5; i++) list.append(i);
    list.sort();
    check("sort already sorted", contents(list), "1 -> 2 -> 3 -> 4 -> 5");
}

void test_sort_reverse() {
    single_Linked_List<int> list;
    for (int i = 5; i >= 1; i--) list.append(i);
    list.sort();
    check("sort reverse order", contents(list), "1 -> 2 -> 3 -> 4 -> 5");
}

void test_sort_duplicates_and_negatives() {
    single_Linked_List<int> list;
    int values[] = { 3, -1, 3, 0, -5, 3, 0 };
    for (int v : values) list.append(v);
    list.sort();
    check("sort duplicates and negatives", contents(list), "-5 -> -1 -> 0 -> 0 -> 3 -> 3 -> 3");
}

void test_sort_then_append() {
    single_Linked_List<int> list;
    list.append(3);
    list.append(1);
    list.append(2);
    list.sort();
    list.append(0); // tail must still be linked correctly after sort
    check("append after sort goes to the end", contents(list), "1 -> 2 -> 3 -> 0");
}

void test_sort_strings() {
    single_Linked_List<std::string> list;
    list.append("pear");
    list.append("apple");
    list.append("mango");
    list.sort();
    check("sort strings", contents(list), "apple -> mango -> pear");
}

void test_sort_large() {
    single_Linked_List<int> list;
    std::string expected;
    for (int i = 1000; i >= 1; i--) list.append(i);
    for (int i = 1; i <= 1000; i++) {
        expected += std::to_string(i);
        if (i != 1000) expected += " -> ";
    }
    list.sort();
    check("sort 1000 elements", contents(list), expected);
}

int main() {
    test_new_list_is_empty();
    test_append_one();
    test_append_many_keeps_order();

    test_insert_at_front();
    test_insert_into_empty_list();
    test_insert_in_middle();
    test_insert_at_end();
    test_insert_out_of_bounds();
    test_insert_out_of_bounds_on_empty();

    test_sort_empty();
    test_sort_single();
    test_sort_two();
    test_sort_unsorted();
    test_sort_even_length();
    test_sort_already_sorted();
    test_sort_reverse();
    test_sort_duplicates_and_negatives();
    test_sort_then_append();
    test_sort_strings();
    test_sort_large();

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
