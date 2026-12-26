#include <functional>
#include <limits>
#include "../common/input.h"

namespace av {
// Matrix i has size dims[i-1] x dims[i]. Find the cheapest order to multiply them.
std::string matrixChain(const Fields& in, Recorder& r) {
    const auto d = numbers(in, 0, "Dimensions", 3, 9, 1, 100);
    const int n = static_cast<int>(d.size()) - 1;
    std::vector<std::vector<long long>> cost(n + 1, std::vector<long long>(n + 1, -1));
    std::vector<std::vector<int>> split(n + 1, std::vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i) cost[i][i] = 0;
    int ci = 0, cj = 0, ck = 0;
    auto draw = [&] {
        Panel table{"cost[i][j]", {}};
        Row head{{"i \\ j", "head"}};
        for (int j = 1; j <= n; ++j) head.push_back({str(j), "head"});
        table.rows.push_back(head);
        for (int i = 1; i <= n; ++i) {
            Row row{{str(i), "head"}};
            for (int j = 1; j <= n; ++j) {
                std::string state = j < i ? "none" : i == ci && j == cj ? "cur"
                    : (ck && ((i == ci && j == ck) || (i == ck + 1 && j == cj))) ? "use" : "";
                row.push_back({cost[i][j] < 0 ? "" : str(cost[i][j]), state});
            }
            table.rows.push_back(row);
        }
        return view({table});
    };
    r.frame("step", 0, "A single matrix needs no multiplication", draw);
    for (int length = 2; length <= n; ++length) {
        for (ci = 1; ci + length - 1 <= n; ++ci) {
            cj = ci + length - 1;
            for (ck = ci; ck < cj; ++ck) {
                const long long q = cost[ci][ck] + cost[ck + 1][cj] + 1LL * d[ci - 1] * d[ck] * d[cj];
                const bool better = cost[ci][cj] < 0 || q < cost[ci][cj];
                if (better) { cost[ci][cj] = q; split[ci][cj] = ck; }
                r.frame("step", 4, "M" + str(ci) + " to M" + str(cj) + ", split after M" + str(ck) +
                        ": " + str(q) + (better ? " (best so far)" : " (not better)"), draw);
            }
        }
    }
    ci = cj = ck = 0;
    r.frame("step", 5, "Table complete", draw);
    std::function<std::string(int, int)> order = [&](int i, int j) {
        return i == j ? "M" + str(i) : "(" + order(i, split[i][j]) + " x " + order(split[i][j] + 1, j) + ")";
    };
    return str(cost[1][n]) + " multiplications, order " + order(1, n);
}
} // namespace av
