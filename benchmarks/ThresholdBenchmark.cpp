#include <chrono>
#include <cstddef>
#include <iostream>
#include <random>
#include <ratio>
#include <string_view>

#include "Array.hpp"
#include "QuickSort.hpp"

template <typename SortFunction>
double Measure(Array<int>& data,
    std::size_t size,
    SortFunction sort_function) {
    auto start = std::chrono::steady_clock::now();

    for (std::size_t offset = 0;
        offset < data.size();
        offset += size) {
        int* first = data.begin() + offset;

        sort_function(first, first + size);
    }

    auto finish = std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::nano>(
        finish - start
    ).count() / (data.size() / size);
}

bool CheckResults(const Array<int>& quick,
    const Array<int>& insertion,
    std::size_t size) {
    for (std::size_t i = 0; i < quick.size(); ++i) {
        if (quick[i] != insertion[i]) {
            return false;
        }

        if (i % size != 0 && quick[i] < quick[i - 1]) {
            return false;
        }
    }

    return true;
}

int main(int argc, char* argv[]) {
    const bool reverse_input =
        argc == 2 && std::string_view(argv[1]) == "--reverse";
    if (argc != 1 && !reverse_input) {
        std::cerr << "Usage: ThresholdBenchmark [--reverse]\n";
        return 2;
    }

    constexpr std::size_t kArraysPerRound = 1000;
    constexpr std::size_t kRounds = 5;

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(0, 1000000);

    auto comp = [](int a, int b) {
        return a < b;
    };

    auto quick_sort = [&](int* first, int* last) {
        QuickSortImpl(first, last, comp, 0);
    };

    auto insertion_sort = [&](int* first, int* last) {
        InsertSort(first, last, comp);
    };

    std::cout << "size,quicksort_ns,insertion_ns\n";

    for (std::size_t size = 8; size <= 512; size += 8) {
        double quick_time = 0;
        double insertion_time = 0;

        for (std::size_t round = 0; round < kRounds; ++round) {
            Array<int> source(size * kArraysPerRound);

            for (std::size_t i = 0; i < size * kArraysPerRound; ++i) {
                const int value = reverse_input
                    ? static_cast<int>(size - i % size)
                    : distribution(generator);
                source.insert(value);
            }

            Array<int> quick(source);
            Array<int> insertion(source);

            if (round % 2 == 0) {
                quick_time += Measure(quick, size, quick_sort);
                insertion_time += Measure(insertion, size, insertion_sort);
            }
            else {
                insertion_time += Measure(insertion, size, insertion_sort);
                quick_time += Measure(quick, size, quick_sort);
            }

            if (!CheckResults(quick, insertion, size)) {
                std::cerr << "Sorting error\n";
                return 1;
            }
        }

        std::cout << size << ','
            << quick_time / kRounds << ','
            << insertion_time / kRounds << '\n';
    }

    return 0;
}