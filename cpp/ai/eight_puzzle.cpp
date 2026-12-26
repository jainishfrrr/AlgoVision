#include <algorithm>
#include <cstdlib>
#include <map>
#include <queue>
#include <tuple>
#include "../common/input.h"

namespace av {
// A* with the Manhattan distance heuristic. The goal is 123456780 (0 = blank).
std::string eightPuzzle(const Fields& in, Recorder& r) {
    const auto tiles = numbers(in, 0, "Board", 9, 9, 0, 8);
    std::string start;
    for (int t : tiles) {
        require(start.find(static_cast<char>('0' + t)) == std::string::npos, "Use each digit 0 to 8 exactly once.");
        start += static_cast<char>('0' + t);
    }
    int inversions = 0;
    for (int i = 0; i < 9; ++i)
        for (int j = i + 1; j < 9; ++j)
            if (tiles[i] && tiles[j] && tiles[i] > tiles[j]) ++inversions;
    require(inversions % 2 == 0, "This board cannot be solved. Swap any two numbered tiles and try again.");

    auto h = [](const std::string& s) {
        int total = 0;
        for (int i = 0; i < 9; ++i) {
            const int t = s[i] - '1';
            if (t >= 0) total += std::abs(i / 3 - t / 3) + std::abs(i % 3 - t % 3);
        }
        return total;
    };
    auto draw = [&](const std::string& s, int g) {
        Panel board{"Board", {}};
        for (int row = 0; row < 3; ++row) {
            Row cells;
            for (int col = 0; col < 3; ++col) {
                const int i = row * 3 + col;
                const char c = s[i];
                cells.push_back({c == '0' ? "" : std::string(1, c), c == '0' ? "cur" : c - '1' == i ? "good" : ""});
            }
            board.rows.push_back(cells);
        }
        return view({board, {"A* values", {labelled("g (moves)", {str(g)}), labelled("h (distance)", {str(h(s))}),
                                          labelled("f = g + h", {str(g + h(s))})}}});
    };

    using Entry = std::tuple<int, int, std::string>; // {f, h, board}
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    std::map<std::string, int> best{{start, 0}};
    std::map<std::string, std::string> parent;
    open.push({h(start), h(start), start});
    const std::string goal = "123456780";
    int expanded = 0;
    r.frame("step", 0, "Start state", [&] { return draw(start, 0); });
    while (!open.empty()) {
        const auto [f, hs, s] = open.top();
        open.pop();
        const int g = best[s];
        if (f != g + hs) continue; // stale entry
        ++expanded;
        if (s == goal) break;
        const int blank = static_cast<int>(s.find('0'));
        for (auto [dr, dc] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
            const int row = blank / 3 + dr, col = blank % 3 + dc;
            if (row < 0 || row > 2 || col < 0 || col > 2) continue;
            std::string t = s;
            std::swap(t[blank], t[row * 3 + col]);
            if (best.count(t) && best[t] <= g + 1) continue;
            best[t] = g + 1;
            parent[t] = s;
            open.push({g + 1 + h(t), h(t), t});
        }
    }
    std::vector<std::string> path{goal};
    while (path.back() != start) path.push_back(parent[path.back()]);
    std::reverse(path.begin(), path.end());
    for (std::size_t i = 1; i < path.size(); ++i)
        r.frame("step", 5, "Move " + str(i) + ": slide tile " + path[i - 1][path[i].find('0')],
                [&] { return draw(path[i], static_cast<int>(i)); });
    return "Solved in " + str(path.size() - 1) + " moves (" + str(expanded) + " states expanded)";
}
} // namespace av
