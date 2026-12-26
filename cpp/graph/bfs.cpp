#include <queue>
#include "graph_common.h"

namespace av {
// Explores in rings, so the first path found has the fewest steps (weights ignored).
PathResult bfs(const Grid& g, int start, int goal, Recorder& r) {
    PathResult result;
    if (!g.valid(start, goal)) return result;
    std::vector<int> parent(g.cells.size(), -1);
    std::vector<bool> seen(g.cells.size(), false);
    std::queue<int> queue;
    queue.push(start);
    seen[start] = true;
    bool found = false;
    while (!queue.empty() && !found) {
        const int c = queue.front();
        queue.pop();
        visit(g, c, 2, result, r);
        if (c == goal) { found = true; break; }
        for (int next : g.neighbours(c)) {
            if (seen[next]) continue;
            seen[next] = true;
            parent[next] = c;
            queue.push(next);
            if (r.recording()) r.emit("frontier", {next}, 5, "Add " + cellName(g, next) + " to the queue");
        }
    }
    return finish(g, parent, start, goal, found, 3, result, r);
}
} // namespace av
