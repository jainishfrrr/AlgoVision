#include <algorithm>
#include <numeric>
#include <regex>
#include "../common/input.h"

namespace av {
// Minimum spanning tree: take the cheapest edge that does not form a cycle.
std::string kruskal(const Fields& in, Recorder& r) {
    struct Edge { int u, v, w; std::string state, note; };
    std::vector<Edge> edges;
    std::stringstream stream(field(in, 0));
    const std::regex pattern(R"(\s*([A-Ha-h])\s*-\s*([A-Ha-h])\s+(\d{1,3})\s*)");
    std::string part;
    while (std::getline(stream, part, ',')) {
        std::smatch m;
        require(std::regex_match(part, m, pattern), "Write edges like  A-B 4, B-C 2  using vertices A to H.");
        const int u = std::toupper(m[1].str()[0]) - 'A', v = std::toupper(m[2].str()[0]) - 'A';
        require(u != v, "An edge cannot join a vertex to itself.");
        edges.push_back({u, v, std::stoi(m[3].str()), "", ""});
        require(edges.size() <= 16, "Use at most 16 edges.");
    }
    require(!edges.empty(), "Enter at least one edge.");
    std::stable_sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    std::vector<int> parent(8);
    std::iota(parent.begin(), parent.end(), 0);
    std::vector<bool> used(8, false);
    for (const auto& e : edges) used[e.u] = used[e.v] = true;
    auto find = [&](int x) { while (parent[x] != x) x = parent[x]; return x; };
    int total = 0;
    auto draw = [&] {
        Panel table{"Edges sorted by weight", {{{"edge", "head"}, {"weight", "head"}, {"result", "head"}}}};
        for (const auto& e : edges)
            table.rows.push_back({{std::string(1, 'A' + e.u) + "-" + std::string(1, 'A' + e.v), e.state},
                                  {str(e.w), e.state}, {e.note, e.state}});
        Row vertex{{"vertex", "head"}}, set{{"set", "head"}};
        for (int i = 0; i < 8; ++i) {
            if (!used[i]) continue;
            vertex.push_back({std::string(1, 'A' + i), "head"});
            set.push_back({std::string(1, 'A' + find(i)), ""});
        }
        return view({table, {"Disjoint sets (union-find)", {vertex, set}}});
    };
    r.frame("step", 0, "Sort the edges by weight", draw);
    for (auto& e : edges) {
        e.state = "cur";
        r.frame("step", 2, "Check whether both ends are already connected", draw);
        const int a = find(e.u), b = find(e.v);
        if (a != b) {
            parent[std::max(a, b)] = std::min(a, b);
            total += e.w;
            e.state = "good";
            e.note = "added";
        } else {
            e.state = "dim";
            e.note = "cycle";
        }
        r.frame("step", a != b ? 3 : 4, a != b ? "Edge added to the tree" : "It would form a cycle, skip it", draw);
    }
    int groups = 0;
    for (int i = 0; i < 8; ++i)
        if (used[i] && find(i) == i) ++groups;
    return std::string(groups == 1 ? "Minimum spanning tree weight " : "Graph is disconnected; forest weight ") + str(total);
}
} // namespace av
