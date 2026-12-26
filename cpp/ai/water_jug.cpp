#include <array>
#include "../common/input.h"
#include "search.h"

namespace av {
std::string waterJug(const Fields& in, Recorder& r) {
    const int a = number(in, 0, "Jug A size", 1, 12);
    const int b = number(in, 1, "Jug B size", 1, 12);
    const int goal = number(in, 2, "Target", 1, 12);
    require(goal <= a || goal <= b, "The target must fit in one of the jugs.");
    using State = std::array<int, 2>;
    auto next = [&](const State& s) {
        const int x = s[0], y = s[1];
        const int ab = std::min(x, b - y), ba = std::min(y, a - x);
        return std::vector<std::pair<State, std::string>>{
            {{a, y}, "fill jug A"}, {{x, b}, "fill jug B"}, {{0, y}, "empty jug A"}, {{x, 0}, "empty jug B"},
            {{x - ab, y + ab}, "pour A into B"}, {{x + ba, y - ba}, "pour B into A"}};
    };
    auto draw = [&](const State& s) {
        const int height = std::max(a, b);
        Panel jugs{"Jugs", {}};
        for (int level = height; level >= 1; --level) {
            auto unit = [&](int size, int amount) {
                return level > size ? Cell{"", "none"} : Cell{level <= amount ? "~~" : "", level <= amount ? "cur" : ""};
            };
            jugs.rows.push_back({unit(a, s[0]), {"", "none"}, unit(b, s[1])});
        }
        jugs.rows.push_back({{"A: " + str(s[0]) + "/" + str(a), "head"}, {"", "none"},
                             {"B: " + str(s[1]) + "/" + str(b), "head"}});
        return view({jugs});
    };
    int explored = 0;
    const auto path = searchStates(State{0, 0}, next,
        [&](const State& s) { return s[0] == goal || s[1] == goal; }, [&](const State&) { ++explored; });
    if (path.empty()) {
        r.frame("step", 5, "Every reachable state has been explored", [&] { return draw({0, 0}); });
        return "Impossible to measure " + str(goal) + " with these jugs";
    }
    for (std::size_t i = 0; i < path.size(); ++i)
        r.frame("step", i ? 4 : 0, i ? "Step " + str(i) + ": " + path[i].action : "Both jugs are empty",
                [&] { return draw(path[i].state); });
    return "Measured " + str(goal) + " in " + str(path.size() - 1) + " steps (" + str(explored) + " states explored)";
}
} // namespace av
