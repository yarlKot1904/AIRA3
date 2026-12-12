#ifndef QUICKSORT_INCLUDE_QUICK_SORT_HPP_
#define QUICKSORT_INCLUDE_QUICK_SORT_HPP_

#include <utility>
#include <cstddef>


inline constexpr std::ptrdiff_t kInsertionThreshold = 232;

template <typename T, typename Compare>
void InsertSort(T* first, T* last, Compare& comp) {
	if (first == last)
		return;
	for (T* current = first + 1; current != last; ++current)
	{
		T value(std::move(*current));
		T* pos = current;
		while (pos != first && comp(value, *(pos - 1))) {
			*pos = std::move(*(pos-1));
			pos--;
		}
		*pos = std::move(value);
	}
}

template <typename T>
void MoveSwap(T* a, T* b) {
	if (a == b) {
		return;
	}

	T tmp(std::move(*a));
	*a = std::move(*b);
	*b = std::move(tmp);
}

template <typename T, typename Compare>
T* Partition(T* first, T* last, Compare& comp) {
	T* middle = first + (last - first) / 2;
	T* pivot = last - 1;

	if (comp(*middle, *first)) {
		MoveSwap(first, middle);
	}

	if (comp(*pivot, *first)) {
		MoveSwap(first, pivot);
	}

	if (comp(*pivot, *middle)) {
		MoveSwap(middle, pivot);
	}

	MoveSwap(middle, pivot);

	T* left = first;
	T* right = pivot;

	while (left < right) {
		while (left < right && comp(*left, *pivot)) {
			++left;
		}

		while (left < right && comp(*pivot, *(right - 1))) {
			--right;
		}

		if (left < right) {
			--right;

			if (left < right) {
				MoveSwap(left, right);
				++left;
			}
		}
	}

	MoveSwap(left, pivot);

	return left;
}
template <typename T, typename Compare>
void QuickSortImpl(T* first, T* last,
	Compare& comp,
	std::ptrdiff_t insertion_threshold) {
	while (first != last && last - first > 1) {
		if (last - first <= insertion_threshold) {
			InsertSort(first, last, comp);
			return;
		}

		if (last - first == 2) {
			if (comp(*(first + 1), *first)) {
				MoveSwap(first, first + 1);
			}
			return;
		}

		T* pivot = Partition(first, last, comp);

		auto left_size = pivot - first;
		auto right_size = last - (pivot + 1);

		if (left_size < right_size) {
			QuickSortImpl(first, pivot, comp, insertion_threshold);
			first = pivot + 1;
		}
		else {
			QuickSortImpl(pivot + 1, last, comp, insertion_threshold);
			last = pivot;
		}
	}
}

template <typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
	QuickSortImpl(first, last, comp, kInsertionThreshold);
}


#endif // !QUICKSORT_INCLUDE_QUICK_SORT_HPP_
