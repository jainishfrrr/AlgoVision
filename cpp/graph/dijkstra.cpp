#include "best_first.h"

namespace av {
PathResult dijkstra(const Grid& g, int start, int goal, Recorder& r) {
    return bestFirst(g, start, goal, [](int) { return 0; }, r);
}
} // namespace av
