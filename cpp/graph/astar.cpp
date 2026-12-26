#include <cstdlib>
#include "best_first.h"

namespace av {
// Manhattan distance never overestimates on a 4-way grid with step cost >= 1,
// so A* still returns a cheapest path.
PathResult astar(const Grid& g, int start, int goal, Recorder& r) {
    auto manhattan = [&](int c) {
        return std::abs(c / g.cols - goal / g.cols) + std::abs(c % g.cols - goal % g.cols);
    };
    return bestFirst(g, start, goal, manhattan, r);
}
} // namespace av
