#include <array>
#include "../common/input.h"
#include "search.h"

namespace av {
// State: {monkey position, box position, on the box, has the banana}.
std::string monkeyBanana(const Fields& in, Recorder& r) {
    const char* place[] = {"door", "middle", "window"};
    auto position = [&](std::size_t i) {
        const std::string text = field(in, i);
        for (int p = 0; p < 3; ++p)
            if (text == place[p]) return p;
        require(false, "Positions must be door, middle or window.");
        return 0;
    };
    const int monkey = position(0), box = position(1), banana = position(2);
    using State = std::array<int, 4>;
    auto next = [&](const State& s) {
        std::vector<std::pair<State, std::string>> moves;
        const auto [m, b, up, has] = s;
        if (has) return moves;
        if (up) {
            if (b == banana) moves.push_back({{m, b, 1, 1}, "grasp the banana"});
            moves.push_back({{m, b, 0, 0}, "climb down"});
            return moves;
        }
        for (int p = 0; p < 3; ++p) {
            if (p == m) continue;
            moves.push_back({{p, b, 0, 0}, std::string("walk to the ") + place[p]});
            if (m == b) moves.push_back({{p, p, 0, 0}, std::string("push the box to the ") + place[p]});
        }
        if (m == b) moves.push_back({{m, b, 1, 0}, "climb onto the box"});
        return moves;
    };
    auto draw = [&](const State& s) {
        const auto [m, b, up, has] = s;
        Row head, high, mid, floor;
        for (int p = 0; p < 3; ++p) {
            head.push_back({place[p], "head"});
            high.push_back({!has && p == banana ? "BANANA" : "", ""});
            mid.push_back({up && p == m ? (has ? "MONKEY + BANANA" : "MONKEY") : "", up && p == m ? "cur" : ""});
            std::string here = p == b ? "BOX" : "";
            if (!up && p == m) here = here.empty() ? "MONKEY" : "MONKEY + BOX";
            floor.push_back({here, !up && p == m ? "cur" : p == b ? "use" : ""});
        }
        return view({{"Room", {head, high, mid, floor}}});
    };
    const State start{monkey, box, 0, 0};
    int explored = 0;
    const auto path = searchStates(start, next, [](const State& s) { return s[3] == 1; },
                                   [&](const State&) { ++explored; });
    for (std::size_t i = 0; i < path.size(); ++i)
        r.frame("step", i ? 4 : 0, i ? "Step " + str(i) + ": " + path[i].action : "Initial state",
                [&] { return draw(path[i].state); });
    return "Banana reached in " + str(path.size() - 1) + " actions (" + str(explored) + " states explored)";
}
} // namespace av
