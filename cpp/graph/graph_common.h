// Grid model shared by the four path finders. Cells are numbered row * cols + column.
#pragma once
#include <string>
#include <vector>
#include "../common/visualization_events.h"

namespace av {

struct Grid {
    int rows, cols;
    std::string cells; // '.' open (cost 1), '#' wall, 'w' weight (cost 5)

    bool open(int c) const { return cells[c] != '#'; }
    int cost(int c) const { return cells[c] == 'w' ? 5 : 1; }
    std::vector<int> neighbours(int c) const;
    bool valid(int start, int goal) const;
};

struct PathResult {
    std::vector<int> path; // start..goal, empty when unreachable
    int visited = 0;
    int cost = 0;
};

PathResult bfs(const Grid& g, int start, int goal, Recorder& r);
PathResult dfs(const Grid& g, int start, int goal, Recorder& r);
PathResult dijkstra(const Grid& g, int start, int goal, Recorder& r);
PathResult astar(const Grid& g, int start, int goal, Recorder& r);

// Shared helpers
std::string cellName(const Grid& g, int c);
void visit(const Grid& g, int c, int line, PathResult& result, Recorder& r);
PathResult finish(const Grid& g, const std::vector<int>& parent, int start, int goal,
                  bool found, int line, PathResult result, Recorder& r);

} // namespace av
