// Dijkstra and A* are the same loop; only the heuristic differs.
#pragma once
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include "graph_common.h"

namespace av {
template <typename Heuristic>
PathResult bestFirst(const Grid& g, int start, int goal, Heuristic h, Recorder& r) {
    PathResult result;
    if (!g.valid(start, goal)) return result;
    using Entry = std::tuple<int, int, int>; // {priority, heuristic (tie-break), cell}
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    std::vector<int> best(g.cells.size(), std::numeric_limits<int>::max());
    std::vector<int> parent(g.cells.size(), -1);
    std::vector<bool> closed(g.cells.size(), false);
    best[start] = 0;
    open.push({h(start), h(start), start});
    bool found = false;
    while (!open.empty()) {
        const int c = std::get<2>(open.top());
        open.pop();
        if (closed[c]) continue; // stale queue entry
        closed[c] = true;
        visit(g, c, 2, result, r);
        if (c == goal) { found = true; break; }
        for (int next : g.neighbours(c)) {
            const int cost = best[c] + g.cost(next);
            if (closed[next] || cost >= best[next]) continue;
            best[next] = cost;
            parent[next] = c;
            open.push({cost + h(next), h(next), next});
            if (r.recording()) r.emit("frontier", {next}, 6, cellName(g, next) + " now costs " + std::to_string(cost));
        }
    }
    return finish(g, parent, start, goal, found, 3, result, r);
}
} // namespace av
