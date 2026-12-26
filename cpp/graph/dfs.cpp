#include <stack>
#include <utility>
#include "graph_common.h"

namespace av {
// Follows one branch as deep as possible. Iterative, to avoid stack overflow.
// The path it returns is usually not the shortest.
PathResult dfs(const Grid& g, int start, int goal, Recorder& r) {
    PathResult result;
    if (!g.valid(start, goal)) return result;
    std::vector<int> parent(g.cells.size(), -1);
    std::vector<bool> seen(g.cells.size(), false);
    std::stack<std::pair<int, int>> stack; // {cell, came from}
    stack.push({start, -1});
    bool found = false;
    while (!stack.empty()) {
        const auto [c, from] = stack.top();
        stack.pop();
        if (seen[c]) continue;
        seen[c] = true;
        parent[c] = from;
        visit(g, c, 3, result, r);
        if (c == goal) { found = true; break; }
        const auto around = g.neighbours(c);
        for (auto it = around.rbegin(); it != around.rend(); ++it) { // so "up" is tried first
            if (seen[*it]) continue;
            stack.push({*it, c});
            if (r.recording()) r.emit("frontier", {*it}, 6, "Push " + cellName(g, *it) + " on the stack");
        }
    }
    return finish(g, parent, start, goal, found, 4, result, r);
}
} // namespace av
