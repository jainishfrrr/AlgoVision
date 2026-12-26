#include "sort_utils.h"

namespace av {
// Grows a sorted prefix by sinking each new value into place.
// Prefix positions are not final until the end, so they are marked then.
void insertionSort(std::vector<int>& a, Recorder& r) {
    const int n = static_cast<int>(a.size());
    for (int i = 1; i < n; ++i)
        for (int j = i; j > 0 && greater(a, j - 1, j, 2, r); --j)
            swapAt(a, j - 1, j, 3, r);
    for (int i = 0; i < n; ++i) settle(a, i, 0, r);
}
} // namespace av
