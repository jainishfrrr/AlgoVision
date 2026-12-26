#include "../common/input.h"

namespace av {
// Fewest coins that add up to the amount, each coin usable any number of times.
std::string coinChange(const Fields& in, Recorder& r) {
    const auto coins = numbers(in, 0, "Coins", 1, 6, 1, 100);
    const int amount = number(in, 1, "Amount", 1, 40);
    const int none = 1000000;
    std::vector<int> need(amount + 1, none), last(amount + 1, 0);
    need[0] = 0;
    int cur = 0, from = -1;
    auto draw = [&] {
        Row index{{"amount", "head"}}, value{{"coins needed", "head"}}, coin{{"last coin", "head"}};
        for (int i = 0; i <= amount; ++i) {
            const std::string state = i == cur ? "cur" : i == from ? "use" : "";
            index.push_back({str(i), "head"});
            value.push_back({need[i] == none ? "-" : str(need[i]), state});
            coin.push_back({last[i] ? str(last[i]) : "", ""});
        }
        return view({{"DP table", {index, value, coin}}});
    };
    r.frame("step", 0, "Amount 0 needs 0 coins", draw);
    for (cur = 1; cur <= amount; ++cur) {
        for (int c : coins) {
            if (c > cur || need[cur - c] + 1 >= need[cur]) continue;
            need[cur] = need[cur - c] + 1;
            last[cur] = c;
            from = cur - c;
            r.frame("step", 3, "Amount " + str(cur) + ": using coin " + str(c) + " needs " + str(need[cur]), draw);
        }
        if (need[cur] == none) {
            from = -1;
            r.frame("step", 1, "Amount " + str(cur) + " cannot be made", draw);
        }
    }
    cur = from = -1;
    r.frame("step", 4, "Table complete", draw);
    if (need[amount] == none) return "Amount " + str(amount) + " cannot be made with these coins";
    std::string used;
    for (int a = amount; a > 0; a -= last[a]) used += (used.empty() ? "" : " + ") + str(last[a]);
    return str(need[amount]) + " coin(s): " + used;
}
} // namespace av
