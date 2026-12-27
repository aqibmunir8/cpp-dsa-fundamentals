#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int linear_search(const std::vector<int>& arr, int target) {
    for (std::size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) return static_cast<int>(i);
    }
    return -1;
}

int binary_search(const std::vector<int>& arr, int target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void bubble_sort(std::vector<int>& arr) {
    std::size_t n = arr.size();
    for (std::size_t i = 0; i < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selection_sort(std::vector<int>& arr) {
    std::size_t n = arr.size();
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t min_idx = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        std::swap(arr[i], arr[min_idx]);
    }
}

void merge_ranges(std::vector<int>& arr, int left, int mid, int right) {
    std::vector<int> temp;
    temp.reserve(static_cast<std::size_t>(right - left + 1));
    int i = left;
    int j = mid + 1;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
        else temp.push_back(arr[j++]);
    }
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= right) temp.push_back(arr[j++]);
    for (std::size_t k = 0; k < temp.size(); ++k) {
        arr[static_cast<std::size_t>(left) + k] = temp[k];
    }
}

void merge_sort_impl(std::vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort_impl(arr, left, mid);
    merge_sort_impl(arr, mid + 1, right);
    merge_ranges(arr, left, mid, right);
}

void merge_sort(std::vector<int>& arr) {
    if (!arr.empty()) {
        merge_sort_impl(arr, 0, static_cast<int>(arr.size()) - 1);
    }
}

int main() {
    const std::vector<int> base{38, 27, 43, 3, 9, 82, 10};
    const std::vector<int> expected{3, 9, 10, 27, 38, 43, 82};

    auto a = base; bubble_sort(a); assert(a == expected);
    auto b = base; selection_sort(b); assert(b == expected);
    auto c = base; merge_sort(c); assert(c == expected);

    assert(linear_search(base, 43) == 2);
    assert(linear_search(base, 100) == -1);
    assert(binary_search(c, 27) == 3);
    assert(binary_search(c, 5) == -1);

    std::cout << "search_and_sort tests passed\n";
    return 0;
}
