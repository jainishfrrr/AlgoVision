#include "sort_utils.h"

namespace av {
// Repeatedly selects the smallest remaining value.
void selectionSort(std::vector<int>& a, Recorder& r) {
    const int n = static_cast<int>(a.size());
    for (int i = 0; i < n; ++i) {
        int smallest = i;
        for (int j = i + 1; j < n; ++j)
            if (greater(a, smallest, j, 3, r)) smallest = j;
        if (smallest != i) swapAt(a, i, smallest, 4, r);
        settle(a, i, 0, r);
    }
}
} // namespace av
