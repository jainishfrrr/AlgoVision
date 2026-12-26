#include "sort_utils.h"

namespace av {
namespace {
// Lomuto partition with a middle pivot, so sorted input is not the worst case.
void sortRange(std::vector<int>& a, int lo, int hi, Recorder& r) {
    if (lo > hi) return;
    if (lo == hi) { settle(a, lo, 0, r); return; }
    const int mid = lo + (hi - lo) / 2;
    if (mid != hi) swapAt(a, mid, hi, 1, r);
    int boundary = lo;
    for (int j = lo; j < hi; ++j) {
        if (!greater(a, j, hi, 3, r)) {
            if (boundary != j) swapAt(a, boundary, j, 4, r);
            ++boundary;
        }
    }
    if (boundary != hi) swapAt(a, boundary, hi, 5, r);
    settle(a, boundary, 5, r);
    sortRange(a, lo, boundary - 1, r);
    sortRange(a, boundary + 1, hi, r);
}
} // namespace

void quickSort(std::vector<int>& a, Recorder& r) {
    sortRange(a, 0, static_cast<int>(a.size()) - 1, r);
}
} // namespace av
