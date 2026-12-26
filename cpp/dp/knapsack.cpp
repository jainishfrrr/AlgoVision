#include <algorithm>
#include "../common/input.h"

namespace av {
// 0/1 knapsack: best[i][w] = best value using the first i items with capacity w.
std::string knapsack(const Fields& in, Recorder& r) {
    const auto weight = numbers(in, 0, "Weights", 1, 8, 1, 30);
    const auto value = numbers(in, 1, "Values", 1, 8, 1, 999);
    const int capacity = number(in, 2, "Capacity", 1, 25);
    require(weight.size() == value.size(), "Enter the same number of weights and values.");
    const int n = static_cast<int>(weight.size());
    std::vector<std::vector<int>> best(n + 1, std::vector<int>(capacity + 1, 0));
    std::vector<std::vector<bool>> filled(n + 1, std::vector<bool>(capacity + 1, false));
    filled[0].assign(capacity + 1, true);
    std::vector<int> picked;

    auto draw = [&](int ci, int cw, int skipW, int takeW) {
        Panel table{"best[item][capacity]", {}};
        Row head{{"item \\ cap", "head"}};
        for (int w = 0; w <= capacity; ++w) head.push_back({str(w), "head"});
        table.rows.push_back(head);
        for (int i = 0; i <= n; ++i) {
            const bool chosen = std::find(picked.begin(), picked.end(), i) != picked.end();
            Row row{{i ? str(i) + " (w" + str(weight[i - 1]) + ", v" + str(value[i - 1]) + ")" : "none",
                     chosen ? "good" : "head"}};
            for (int w = 0; w <= capacity; ++w) {
                std::string state = i == ci && w == cw ? "cur" : i == ci - 1 && (w == skipW || w == takeW) ? "use" : "";
                row.push_back({filled[i][w] ? str(best[i][w]) : "", state});
            }
            table.rows.push_back(row);
        }
        return view({table});
    };

    r.frame("step", 0, "With no items the best value is 0", [&] { return draw(-1, -1, -1, -1); });
    for (int i = 1; i <= n; ++i) {
        for (int w = 0; w <= capacity; ++w) {
            const bool fits = weight[i - 1] <= w;
            const int skip = best[i - 1][w];
            const int take = fits ? value[i - 1] + best[i - 1][w - weight[i - 1]] : 0;
            best[i][w] = std::max(skip, take);
            filled[i][w] = true;
            r.frame("step", fits ? 4 : 3, fits
                    ? "Item " + str(i) + ", capacity " + str(w) + ": skip = " + str(skip) + ", take = " + str(take)
                    : "Item " + str(i) + " is too heavy for capacity " + str(w) + ", copy " + str(skip),
                    [&] { return draw(i, w, w, fits ? w - weight[i - 1] : -1); });
        }
    }
    for (int i = n, w = capacity; i > 0; --i) {
        if (best[i][w] == best[i - 1][w]) continue;
        picked.push_back(i);
        w -= weight[i - 1];
        r.frame("step", 5, "Trace back: item " + str(i) + " was taken", [&] { return draw(-1, -1, -1, -1); });
    }
    std::string items;
    for (auto it = picked.rbegin(); it != picked.rend(); ++it) items += (items.empty() ? "" : ", ") + str(*it);
    return "Best value " + str(best[n][capacity]) + " using items: " + (items.empty() ? "none" : items);
}
} // namespace av
