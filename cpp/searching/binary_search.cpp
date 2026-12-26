#include "../algorithms.h"

namespace av {
// Halves the range each iteration. Event indices are {mid, low, high}.
int binarySearch(const std::vector<int>& a, int target, Recorder& r) {
    int low = 0, high = static_cast<int>(a.size()) - 1;
    while (low <= high) {
        const int mid = low + (high - low) / 2; // avoids overflow of low + high
        r.compared();
        if (r.recording()) {
            const std::string verdict = a[mid] == target ? "Match."
                : a[mid] < target ? "Too small, discard the left half."
                                  : "Too big, discard the right half.";
            r.emit("compare", {mid, low, high}, 2, "Middle index " + std::to_string(mid) + " holds " +
                   std::to_string(a[mid]) + ". Target " + std::to_string(target) + ". " + verdict, a);
        }
        if (a[mid] == target) {
            if (r.recording()) r.emit("found", {mid}, 3, "Found at index " + std::to_string(mid), a);
            return mid;
        }
        if (a[mid] < target) low = mid + 1; else high = mid - 1;
    }
    if (r.recording()) r.emit("notfound", {}, 6, std::to_string(target) + " is not in the array", a);
    return -1;
}
} // namespace av
