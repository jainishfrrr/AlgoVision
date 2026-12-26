#pragma once
#include <string>
#include <utility>
#include <vector>
#include "../algorithms.h"

namespace av {

inline std::string num(int v) { return std::to_string(v); }

inline bool greater(std::vector<int>& a, int i, int j, int line, Recorder& r) {
    r.compared();
    if (r.recording())
        r.emit("compare", {i, j}, line, "Compare " + num(a[i]) + " and " + num(a[j]), a);
    return a[i] > a[j];
}

inline void swapAt(std::vector<int>& a, int i, int j, int line, Recorder& r) {
    std::swap(a[i], a[j]);
    r.swapped();
    if (r.recording())
        r.emit("swap", {i, j}, line, "Swap: " + num(a[i]) + " and " + num(a[j]) + " change places", a);
}

inline void settle(const std::vector<int>& a, int i, int line, Recorder& r) {
    r.markSorted(i);
    if (r.recording()) r.emit("sorted", {i}, line, num(a[i]) + " is in its final position", a);
}

} // namespace av
