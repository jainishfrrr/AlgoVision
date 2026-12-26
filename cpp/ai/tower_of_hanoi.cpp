#include <functional>
#include "../common/input.h"

namespace av {
std::string hanoi(const Fields& in, Recorder& r) {
    const int n = number(in, 0, "Number of discs", 1, 7);
    std::vector<std::vector<int>> peg(3);
    for (int d = n; d >= 1; --d) peg[0].push_back(d);
    int moves = 0;
    auto draw = [&](int moved) {
        Panel pegs{"Pegs (bigger number = bigger disc)", {}};
        for (int level = n - 1; level >= 0; --level) {
            Row row;
            for (const auto& p : peg) {
                const bool filled = level < static_cast<int>(p.size());
                const int d = filled ? p[level] : 0;
                row.push_back({filled ? std::string(d, '=') + " " + str(d) + " " + std::string(d, '=') : "|",
                               d == moved && filled ? "cur" : filled ? "use" : ""});
            }
            pegs.rows.push_back(row);
        }
        pegs.rows.push_back({{"A", "head"}, {"B", "head"}, {"C", "head"}});
        return view({pegs});
    };
    r.frame("step", 0, "All discs start on peg A", [&] { return draw(0); });
    std::function<void(int, int, int, int)> solve = [&](int k, int from, int to, int spare) {
        if (k == 0) return;
        solve(k - 1, from, spare, to);
        peg[to].push_back(peg[from].back());
        peg[from].pop_back();
        ++moves;
        r.frame("step", 3, "Move " + str(moves) + ": disc " + str(k) + " from " + std::string(1, 'A' + from) +
                " to " + std::string(1, 'A' + to), [&] { return draw(k); });
        solve(k - 1, spare, to, from);
    };
    solve(n, 0, 2, 1);
    return "Solved in " + str(moves) + " moves";
}
} // namespace av
