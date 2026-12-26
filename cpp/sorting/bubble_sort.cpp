#include "sort_utils.h"

namespace av {
// Each pass bubbles the largest remaining value to the end.
void bubbleSort(std::vector<int>& a, Recorder& r) {
    const int n = static_cast<int>(a.size());
    for (int end = n - 1; end > 0; --end) {
        bool changed = false;
        for (int j = 0; j < end; ++j) {
            if (greater(a, j, j + 1, 2, r)) {
                swapAt(a, j, j + 1, 3, r);
                changed = true;
            }
        }
        if (!changed) { // already sorted: this gives the O(n) best case
            for (int i = end; i >= 0; --i) settle(a, i, 4, r);
            return;
        }
        settle(a, end, 0, r);
    }
    if (n > 0) settle(a, 0, 0, r);
}
} // namespace av
