#include <algorithm>
#include <cstdio>
#include <numeric>
#include "../common/input.h"

namespace av {
static std::string two(double v) {
    char text[32];
    std::snprintf(text, sizeof text, "%.2f", v);
    return text;
}

// Items may be cut, so taking the best value per kg first is optimal.
std::string fractionalKnapsack(const Fields& in, Recorder& r) {
    const auto weight = numbers(in, 0, "Weights", 1, 10, 1, 100);
    const auto value = numbers(in, 1, "Values", 1, 10, 1, 999);
    int left = number(in, 2, "Capacity", 1, 500);
    require(weight.size() == value.size(), "Enter the same number of weights and values.");
    const int n = static_cast<int>(weight.size());
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return 1LL * value[a] * weight[b] > 1LL * value[b] * weight[a]; // compare ratios exactly
    });
    std::vector<std::string> taken(n, "");
    std::vector<std::string> states(n, "");
    double total = 0;
    auto draw = [&] {
        Panel table{"Items sorted by value / weight", {{{"item", "head"}, {"weight", "head"}, {"value", "head"},
                    {"ratio", "head"}, {"taken", "head"}}}};
        for (int i : order)
            table.rows.push_back({{str(i + 1), states[i]}, {str(weight[i]), states[i]}, {str(value[i]), states[i]},
                                  {two(1.0 * value[i] / weight[i]), states[i]}, {taken[i], states[i]}});
        return view({table, {"Knapsack", {labelled("space left", {str(left)}), labelled("total value", {two(total)})}}});
    };
    r.frame("step", 0, "Sort the items by value per unit of weight", draw);
    for (int i : order) {
        if (left == 0) break;
        states[i] = "cur";
        r.frame("step", 2, "Look at item " + str(i + 1), draw);
        const int amount = std::min(left, weight[i]);
        const double part = 1.0 * amount / weight[i];
        total += part * value[i];
        left -= amount;
        taken[i] = two(part * 100) + "%";
        states[i] = "good";
        r.frame("step", amount == weight[i] ? 3 : 4, "Take " + taken[i] + " of item " + str(i + 1), draw);
    }
    return "Maximum value " + two(total);
}
} // namespace av
