#include "sort_utils.h"

namespace av {
namespace {
// Restores the max-heap property below `root` within the first `size` items.
void siftDown(std::vector<int>& a, int root, int size, Recorder& r) {
    while (2 * root + 1 < size) {
        int child = 2 * root + 1;
        if (child + 1 < size && greater(a, child + 1, child, 5, r)) ++child;
        if (!greater(a, child, root, 5, r)) return;
        swapAt(a, root, child, 5, r);
        root = child;
    }
}
} // namespace

void heapSort(std::vector<int>& a, Recorder& r) {
    const int n = static_cast<int>(a.size());
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(a, i, n, r);
    for (int end = n - 1; end > 0; --end) {
        swapAt(a, 0, end, 2, r);
        settle(a, end, 3, r);
        siftDown(a, 0, end, r);
    }
    if (n > 0) settle(a, 0, 0, r);
}
} // namespace av
