#include <algorithm>
#include "../common/input.h"

namespace av {
// Longest common subsequence of two words.
std::string lcs(const Fields& in, Recorder& r) {
    const std::string a = letters(field(in, 0)), b = letters(field(in, 1));
    require(!a.empty() && !b.empty() && a.size() <= 12 && b.size() <= 12, "Enter two words of 1 to 12 letters.");
    const int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    std::vector<std::vector<int>> len(n + 1, std::vector<int>(m + 1, 0));
    std::vector<std::vector<bool>> path(n + 1, std::vector<bool>(m + 1, false));
    int ci = -1, cj = -1;
    auto draw = [&] {
        Panel table{"len[i][j]", {}};
        Row head{{"", "head"}, {"-", "head"}};
        for (char c : b) head.push_back({std::string(1, c), "head"});
        table.rows.push_back(head);
        for (int i = 0; i <= n; ++i) {
            Row row{{i ? std::string(1, a[i - 1]) : "-", "head"}};
            for (int j = 0; j <= m; ++j) {
                const bool done = i == 0 || j == 0 || ci < 0 || i < ci || (i == ci && j <= cj);
                row.push_back({done ? str(len[i][j]) : "", path[i][j] ? "good" : (i == ci && j == cj) ? "cur" : ""});
            }
            table.rows.push_back(row);
        }
        return view({table});
    };
    for (ci = 1; ci <= n; ++ci) {
        for (cj = 1; cj <= m; ++cj) {
            const bool same = a[ci - 1] == b[cj - 1];
            len[ci][cj] = same ? len[ci - 1][cj - 1] + 1 : std::max(len[ci - 1][cj], len[ci][cj - 1]);
            r.frame("step", same ? 2 : 3, std::string(1, a[ci - 1]) + (same ? " matches " : " differs from ") +
                    b[cj - 1] + ", cell = " + str(len[ci][cj]), draw);
        }
    }
    ci = cj = -1;
    std::string answer;
    for (int i = n, j = m; i > 0 && j > 0;) {
        if (a[i - 1] == b[j - 1]) {
            path[i][j] = true;
            answer.insert(answer.begin(), a[i - 1]);
            r.frame("step", 4, "Trace back: keep " + std::string(1, a[i - 1]), draw);
            --i; --j;
        } else if (len[i - 1][j] >= len[i][j - 1]) --i;
        else --j;
    }
    return "LCS length " + str(len[n][m]) + (answer.empty() ? "" : ": " + answer);
}
} // namespace av
