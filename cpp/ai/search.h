// Breadth first search over an implicit state space, shared by the AI puzzles.
#pragma once
#include <algorithm>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace av {

template <typename State>
struct Step {
    State state;
    std::string action; // how we got here
};

// next(state) returns the legal moves as {new state, description}.
// seen(state) is called for each state explored. Returns start..goal, or empty.
template <typename State, typename Next, typename Goal, typename Seen>
std::vector<Step<State>> searchStates(const State& start, Next next, Goal isGoal, Seen seen) {
    std::map<State, Step<State>> from;
    std::queue<State> queue;
    from[start] = {start, "Start"};
    queue.push(start);
    while (!queue.empty()) {
        const State current = queue.front();
        queue.pop();
        seen(current);
        if (isGoal(current)) {
            std::vector<Step<State>> path;
            for (State s = current;; s = from[s].state) {
                path.push_back({s, from[s].action});
                if (s == start) break;
            }
            std::reverse(path.begin(), path.end());
            return path;
        }
        for (const auto& [state, action] : next(current)) {
            if (from.count(state)) continue;
            from[state] = {current, action};
            queue.push(state);
        }
    }
    return {};
}

} // namespace av
