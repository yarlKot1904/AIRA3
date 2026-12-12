#include <array>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <random>
#include <ratio>
#include <string_view>
#include <utility>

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

struct SortCase {
    std::string_view name;
    std::ptrdiff_t threshold;
};

int main(int argc, char* argv[]) {
    const std::string_view input = argc == 2 ? argv[1] : "--random";
    if (argc > 2 || (input != "--random" && input != "--sorted" &&
        input != "--reverse" && input != "--duplicates")) {
        std::cerr << "Usage: ThresholdBenchmark [--random|--sorted|--reverse|--duplicates]\n";
        return 2;
    }

    constexpr std::array kSortCases{
        SortCase{"quicksort_ns", 0},
        SortCase{"insertion_ns", -1},
        SortCase{"quick_sort_8", 8},
        SortCase{"quick_sort_16", 16},
        SortCase{"quick_sort_32", 32},
        SortCase{"quick_sort_64", 64},
        SortCase{"quick_sort_128", 128},
    };
    constexpr std::size_t kArraysPerRound = 512;
    constexpr std::size_t kRounds = kSortCases.size();

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> random_value(0, 1000000);
    std::uniform_int_distribution<int> repeated_value(0, 7);

    auto comp = [](int a, int b) {
        return a < b;
    };
    auto insertion_sort = [&](int* first, int* last) {
        InsertSort(first, last, comp);
    };

    std::cout << "size";
    for (const SortCase& sort_case : kSortCases) {
        std::cout << ',' << sort_case.name;
    }
    std::cout << '\n';

    for (std::size_t size = 7; size <= 512; ++size) {
        // Keep individual sizes around the cutoffs, then sample larger sizes.
        if (size > 72 && size % 8 != 0 && size != 127 && size != 129) {
            continue;
        }

        std::array<double, kSortCases.size()> times{};
        for (std::size_t round = 0; round < kRounds; ++round) {
            Array<int> source(size * kArraysPerRound);
            for (std::size_t i = 0; i < size * kArraysPerRound; ++i) {
                if (input == "--sorted") {
                    source.insert(static_cast<int>(i % size + 1));
                } else if (input == "--reverse") {
                    source.insert(static_cast<int>(size - i % size));
                } else if (input == "--duplicates") {
                    source.insert(repeated_value(generator));
                } else {
                    source.insert(random_value(generator));
                }
            }

            Array<int> reference;
            for (std::size_t offset = 0; offset < kSortCases.size(); ++offset) {
                // Every algorithm has each position once per size.
                const std::size_t index = (round + offset) % kSortCases.size();
                const std::ptrdiff_t threshold = kSortCases[index].threshold;
                Array<int> data(source);
                if (threshold < 0) {
                    times[index] += Measure(data, size, insertion_sort);
                } else {
                    times[index] += Measure(data, size, [&](int* first, int* last) {
                        QuickSortImpl(first, last, comp, threshold);
                    });
                }

                const Array<int>& expected = offset == 0 ? data : reference;
                if (!CheckResults(data, expected, size)) {
                    std::cerr << "Sorting error for " << kSortCases[index].name
                        << " at size " << size << '\n';
                    return 1;
                }
                if (offset == 0) {
                    reference = std::move(data);
                }
            }
        }

        std::cout << size;
        for (const double time : times) {
            std::cout << ',' << time / kRounds;
        }
        std::cout << '\n';
    }

    return 0;
}
