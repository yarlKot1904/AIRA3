#include <iostream>

#include "Array.hpp"
#include "QuickSort.hpp"

int main() {
    Array<int> array(2);

    array.insert(30);
    array.insert(10);
    array.insert(20);

    ::sort(array.begin(), array.end(),
        [](int a, int b) {
            return a < b;
        });

    for (int value : array) {
        std::cout << value << ' ';
    }

    return 0;
}