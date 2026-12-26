#include "graph_common.h"
#include <algorithm>

namespace av {

std::vector<int> Grid::neighbours(int c) const {
    const int row = c / cols, col = c % cols;
    std::vector<int> out;
    if (row > 0 && open(c - cols)) out.push_back(c - cols);        // up
    if (col + 1 < cols && open(c + 1)) out.push_back(c + 1);       // right
    if (row + 1 < rows && open(c + cols)) out.push_back(c + cols); // down
    if (col > 0 && open(c - 1)) out.push_back(c - 1);              // left
    return out;
}

bool Grid::valid(int start, int goal) const {
    const int n = rows * cols;
    return rows > 0 && cols > 0 && static_cast<int>(cells.size()) == n &&
           start >= 0 && start < n && goal >= 0 && goal < n && open(start) && open(goal);
}

std::string cellName(const Grid& g, int c) {
    return "row " + std::to_string(c / g.cols + 1) + ", column " + std::to_string(c % g.cols + 1);
}

void visit(const Grid& g, int c, int line, PathResult& result, Recorder& r) {
    ++result.visited;
    if (r.recording()) r.emit("visit", {c}, line, "Visit " + cellName(g, c));
}

PathResult finish(const Grid& g, const std::vector<int>& parent, int start, int goal,
                  bool found, int line, PathResult result, Recorder& r) {
    if (!found) {
        r.emit("notfound", {}, -1, "No path: the destination is walled off");
        return result;
    }
    for (int c = goal; c != start; c = parent[c]) {
        result.path.push_back(c);
        result.cost += g.cost(c);
    }
    result.path.push_back(start);
    std::reverse(result.path.begin(), result.path.end());
    if (!r.recording()) return result;
    for (int c : result.path) r.emit("path", {c}, line, "Path goes through " + cellName(g, c));
    r.emit("found", {}, line, "Done: " + std::to_string(result.path.size() - 1) +
           " steps, total cost " + std::to_string(result.cost));
    return result;
}

} // namespace av
