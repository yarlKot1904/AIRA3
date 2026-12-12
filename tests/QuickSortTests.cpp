#include <gtest/gtest.h>
#include <string>

#include "Array.hpp"
#include "QuickSort.hpp"

TEST(SortTest, SortsIntegers) {
    int values[] = { 4, 1, 3, 2 };

    ::sort(values, values + 4,
        [](int a, int b) {
            return a < b;
        });

    EXPECT_EQ(values[0], 1);
    EXPECT_EQ(values[1], 2);
    EXPECT_EQ(values[2], 3);
    EXPECT_EQ(values[3], 4);
}

TEST(SortTest, SortsStrings) {
    std::string values[] = { "Cherry", "Apple", "Banana" };

    ::sort(values, values + 3,
        [](const std::string& a, const std::string& b) {
            return a < b;
        });

    EXPECT_EQ(values[0], "Apple");
    EXPECT_EQ(values[1], "Banana");
    EXPECT_EQ(values[2], "Cherry");
}

TEST(SortTest, SortsDynamicArray) {
    Array<int> array(2);

    array.insert(30);
    array.insert(10);
    array.insert(20);

    ::sort(array.begin(), array.end(),
        [](int a, int b) {
            return a < b;
        });

    ASSERT_EQ(array.size(), 3u);

    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array[1], 20);
    EXPECT_EQ(array[2], 30);
}
TEST(SortTest, EqualElements) {
    int values[] = { 7, 7, 7, 7, 7, 7 };

    ::sort(values, values + 6,
        [](int a, int b) { return a < b; });

    for (int value : values) {
        EXPECT_EQ(value, 7);
    }
}
TEST(SortTest, DescendingOrder) {
    int values[] = { 1, 4, 2, 3 };

    ::sort(values, values + 4,
        [](int a, int b) { return a > b; });

    EXPECT_EQ(values[0], 4);
    EXPECT_EQ(values[1], 3);
    EXPECT_EQ(values[2], 2);
    EXPECT_EQ(values[3], 1);
}
TEST(SortTest, EmptyAndSingle) {
    auto comp = [](int a, int b) { return a < b; };

    Array<int> empty(0);
    ::sort(empty.begin(), empty.end(), comp);

    EXPECT_EQ(empty.size(), 0u);

    int value = 42;
    ::sort(&value, &value + 1, comp);

    EXPECT_EQ(value, 42);
}
TEST(SortTest, ThresholdBoundary) {
    const int threshold = static_cast<int>(kInsertionThreshold);
    for (int count = threshold - 1; count <= threshold + 1; ++count) {
        Array<int> array(count);

        for (int i = count; i > 0; --i) {
            array.insert(i);
        }

        auto comp = [](int a, int b) { return a < b; };

        for (int pass = 0; pass < 2; ++pass) {
            ::sort(array.begin(), array.end(), comp);
            for (int i = 0; i < count; ++i) {
                EXPECT_EQ(array[i], i + 1);
            }
        }
    }
}
TEST(SortTest, LargeWithDuplicates) {
    int values[1000];

    for (int i = 0; i < 1000; ++i) {
        values[i] = (i * 37) % 100;
    }

    ::sort(values, values + 1000,
        [](int a, int b) { return a < b; });

    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(values[i], i / 10);
    }

    ::sort(values, values + 1000,
        [](int a, int b) { return a > b; });

    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(values[i], 99 - i / 10);
    }
}
TEST(SortTest, LargeEqualElements) {
    int values[512];

    for (int& value : values) {
        value = 7;
    }

    ::sort(values, values + 512,
        [](int a, int b) { return a < b; });

    for (int value : values) {
        EXPECT_EQ(value, 7);
    }
}

TEST(SortTest, DynamicStringArray) {
    Array<std::string> array(1);

    for (int i = 0; i < 300; ++i) {
        array.insert(
            std::string(64, static_cast<char>('c' - i % 3))
        );
    }

    ::sort(array.begin(), array.end(),
        [](const std::string& a, const std::string& b) {
            return a < b;
        });

    ASSERT_EQ(array.size(), 300u);

    for (int i = 0; i < 300; ++i) {
        EXPECT_EQ(
            array[i],
            std::string(64, static_cast<char>('a' + i / 100))
        );
    }
}