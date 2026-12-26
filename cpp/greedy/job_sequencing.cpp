#include <algorithm>
#include <numeric>
#include "../common/input.h"

namespace av {
// Each job takes one time slot. Place the most profitable jobs as late as their deadline allows.
std::string jobSequencing(const Fields& in, Recorder& r) {
    const auto deadline = numbers(in, 0, "Deadlines", 1, 10, 1, 10);
    const auto profit = numbers(in, 1, "Profits", 1, 10, 1, 999);
    require(deadline.size() == profit.size(), "Enter the same number of deadlines and profits.");
    const int n = static_cast<int>(deadline.size());
    const int slots = *std::max_element(deadline.begin(), deadline.end());
    std::vector<int> order(n), slot(slots, -1);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return profit[a] > profit[b]; });
    std::vector<std::string> states(n, "");
    int curSlot = -1, total = 0;
    auto draw = [&] {
        Panel jobs{"Jobs sorted by profit", {{{"job", "head"}, {"deadline", "head"}, {"profit", "head"}}}};
        for (int i : order)
            jobs.rows.push_back({{"J" + str(i + 1), states[i]}, {str(deadline[i]), states[i]}, {str(profit[i]), states[i]}});
        Row head{{"slot", "head"}}, row{{"job", "head"}};
        for (int s = 0; s < slots; ++s) {
            head.push_back({str(s + 1), "head"});
            row.push_back({slot[s] < 0 ? "-" : "J" + str(slot[s] + 1), s == curSlot ? "cur" : slot[s] < 0 ? "" : "good"});
        }
        return view({jobs, {"Schedule", {head, row}}});
    };
    r.frame("step", 0, "Sort the jobs by profit, highest first", draw);
    for (int i : order) {
        states[i] = "cur";
        bool placed = false;
        for (int s = deadline[i] - 1; s >= 0 && !placed; --s) {
            curSlot = s;
            r.frame("step", 2, "J" + str(i + 1) + ": is slot " + str(s + 1) + " free?", draw);
            if (slot[s] >= 0) continue;
            slot[s] = i;
            total += profit[i];
            placed = true;
        }
        curSlot = -1;
        states[i] = placed ? "good" : "dim";
        r.frame("step", placed ? 3 : 4, "J" + str(i + 1) + (placed ? " scheduled" : " has no free slot, skipped"), draw);
    }
    std::string sequence;
    for (int s : slot)
        if (s >= 0) sequence += (sequence.empty() ? "J" : ", J") + str(s + 1);
    return "Profit " + str(total) + " with order " + sequence;
}
} // namespace av
