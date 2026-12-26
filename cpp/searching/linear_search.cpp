#include "../algorithms.h"

namespace av {
int linearSearch(const std::vector<int>& a, int target, Recorder& r) {
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        r.compared();
        const bool hit = a[i] == target;
        if (r.recording())
            r.emit("compare", {i}, 1, "Index " + std::to_string(i) + ": is " + std::to_string(a[i]) +
                   " equal to " + std::to_string(target) + "? " + (hit ? "Yes." : "No, move right."), a);
        if (hit) {
            if (r.recording()) r.emit("found", {i}, 2, "Found at index " + std::to_string(i), a);
            return i;
        }
    }
    if (r.recording()) r.emit("notfound", {}, 3, std::to_string(target) + " is not in the array", a);
    return -1;
}
} // namespace av
