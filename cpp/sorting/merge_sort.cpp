#include "sort_utils.h"

namespace av {
namespace {
void write(std::vector<int>& a, int k, int value, Recorder& r) {
    a[k] = value;
    r.swapped();
    if (r.recording())
        r.emit("write", {k}, 4, "Write " + num(value) + " into position " + num(k), a);
}

// Merges the sorted halves [lo, mid) and [mid, hi).
void merge(std::vector<int>& a, int lo, int mid, int hi, Recorder& r) {
    const std::vector<int> left(a.begin() + lo, a.begin() + mid);
    const std::vector<int> right(a.begin() + mid, a.begin() + hi);
    std::size_t i = 0, j = 0;
    int k = lo;
    while (i < left.size() && j < right.size()) {
        r.compared();
        if (r.recording())
            r.emit("compare", {k, mid + static_cast<int>(j)}, 3,
                   "Compare " + num(left[i]) + " (left run) and " + num(right[j]) + " (right run)", a);
        // <= keeps equal values in order (stable)
        write(a, k++, left[i] <= right[j] ? left[i++] : right[j++], r);
    }
    while (i < left.size()) write(a, k++, left[i++], r);
    while (j < right.size()) write(a, k++, right[j++], r);
}

void sortRange(std::vector<int>& a, int lo, int hi, Recorder& r) {
    if (hi - lo < 2) return;
    const int mid = lo + (hi - lo) / 2;
    sortRange(a, lo, mid, r);
    sortRange(a, mid, hi, r);
    merge(a, lo, mid, hi, r);
}
} // namespace

void mergeSort(std::vector<int>& a, Recorder& r) {
    const int n = static_cast<int>(a.size());
    sortRange(a, 0, n, r);
    for (int i = 0; i < n; ++i) settle(a, i, 0, r);
}
} // namespace av
