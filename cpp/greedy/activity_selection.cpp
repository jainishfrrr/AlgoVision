#include <algorithm>
#include <numeric>
#include "../common/input.h"

namespace av {
// Always take the compatible activity that finishes first.
std::string activitySelection(const Fields& in, Recorder& r) {
    const auto start = numbers(in, 0, "Start times", 1, 10, 0, 24);
    const auto finish = numbers(in, 1, "Finish times", 1, 10, 0, 24);
    require(start.size() == finish.size(), "Enter the same number of start and finish times.");
    const int n = static_cast<int>(start.size());
    for (int i = 0; i < n; ++i) require(start[i] < finish[i], "Each activity must finish after it starts.");
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return finish[a] < finish[b]; });
    std::vector<std::string> status(n, "waiting");
    int cur = -1;
    auto draw = [&] {
        Panel table{"Activities sorted by finish time", {{{"activity", "head"}, {"start", "head"},
                    {"finish", "head"}, {"status", "head"}}}};
        for (int i : order) {
            const std::string state = i == cur ? "cur" : status[i] == "selected" ? "good"
                                      : status[i] == "rejected" ? "dim" : "";
            table.rows.push_back({{"A" + str(i + 1), state}, {str(start[i]), state},
                                  {str(finish[i]), state}, {status[i], state}});
        }
        return view({table});
    };
    r.frame("step", 0, "Sort the activities by finish time", draw);
    int freeAt = 0, count = 0;
    std::string chosen;
    for (int i : order) {
        cur = i;
        r.frame("step", 2, "A" + str(i + 1) + " starts at " + str(start[i]) + "; we are free from " + str(freeAt), draw);
        const bool take = start[i] >= freeAt;
        status[i] = take ? "selected" : "rejected";
        if (take) {
            freeAt = finish[i];
            ++count;
            chosen += (chosen.empty() ? "A" : ", A") + str(i + 1);
        }
        cur = -1;
        r.frame("step", take ? 3 : 4, "A" + str(i + 1) + (take ? " is selected" : " overlaps, so it is rejected"), draw);
    }
    return str(count) + " activities: " + chosen;
}
} // namespace av
