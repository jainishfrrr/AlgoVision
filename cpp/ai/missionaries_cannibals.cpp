#include <array>
#include "../common/input.h"
#include "search.h"

namespace av {
// State: {missionaries on the left, cannibals on the left, boat on the left}.
std::string missionaries(const Fields& in, Recorder& r) {
    const int total = number(in, 0, "Number of each", 1, 6);
    const int seats = number(in, 1, "Boat seats", 2, 5);
    using State = std::array<int, 3>;
    auto safe = [&](int m, int c) { // on both banks cannibals must not outnumber missionaries
        return (m == 0 || m >= c) && (total - m == 0 || total - m >= total - c);
    };
    auto next = [&](const State& s) {
        std::vector<std::pair<State, std::string>> moves;
        const int sign = s[2] ? -1 : 1;
        for (int m = 0; m <= seats; ++m) {
            for (int c = 0; m + c <= seats; ++c) {
                if (m + c == 0 || (m > 0 && c > m)) continue; // the boat must be safe too
                const State t{s[0] + sign * m, s[1] + sign * c, 1 - s[2]};
                if (t[0] < 0 || t[1] < 0 || t[0] > total || t[1] > total || !safe(t[0], t[1])) continue;
                moves.push_back({t, std::string("boat rows ") + (s[2] ? "right" : "left") +
                                    " with missionaries: " + str(m) + ", cannibals: " + str(c)});
            }
        }
        return moves;
    };
    auto draw = [&](const State& s) {
        auto people = [](int count, const std::string& tag) {
            std::string text;
            for (int i = 0; i < count; ++i) text += (i ? " " : "") + tag;
            return text.empty() ? std::string("-") : text;
        };
        return view({{"River", {
            {{"", "head"}, {"Left bank", "head"}, {"Boat", "head"}, {"Right bank", "head"}},
            {{"Missionaries", "head"}, {people(s[0], "M"), ""}, {s[2] ? "<boat" : "", s[2] ? "cur" : ""},
             {people(total - s[0], "M"), ""}},
            {{"Cannibals", "head"}, {people(s[1], "C"), ""}, {s[2] ? "" : "boat>", s[2] ? "" : "cur"},
             {people(total - s[1], "C"), ""}}}}});
    };
    int explored = 0;
    const auto path = searchStates(State{total, total, 1}, next,
        [](const State& s) { return s == State{0, 0, 0}; }, [&](const State&) { ++explored; });
    if (path.empty()) {
        r.frame("step", 5, "Every safe state has been explored", [&] { return draw({total, total, 1}); });
        return "No solution with " + str(total) + " of each and a boat for " + str(seats);
    }
    for (std::size_t i = 0; i < path.size(); ++i)
        r.frame("step", i ? 4 : 0, i ? "Crossing " + str(i) + ": " + path[i].action : "Everyone is on the left bank",
                [&] { return draw(path[i].state); });
    return "Solved in " + str(path.size() - 1) + " crossings (" + str(explored) + " states explored)";
}
} // namespace av
