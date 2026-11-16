#include <iostream>
#include "stack.h"

int main() {
    Stack<int> s;
    for (int i= 1; i < 100; i++) {
		s.push(i);

    }
    for (int y = 100; y > 0; y--) {
        s.top();
        std::cout << s.top() << std::endl;
        s.pop();
    }
	return 0;
}