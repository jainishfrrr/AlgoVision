#include <functional>
#include <map>
#include <queue>
#include "../common/input.h"

namespace av {
// Repeatedly merge the two rarest nodes; rare letters end up with longer codes.
std::string huffman(const Fields& in, Recorder& r) {
    const std::string text = field(in, 0);
    require(text.size() >= 2 && text.size() <= 80, "Enter 2 to 80 characters.");
    std::map<char, int> freq;
    for (unsigned char c : text) {
        require(c >= 32 && c < 127, "Use plain English characters only.");
        ++freq[static_cast<char>(c)];
    }
    require(freq.size() >= 2 && freq.size() <= 16, "Use between 2 and 16 different characters.");
    struct Node { int count; std::string name; int left, right; };
    std::vector<Node> nodes;
    auto later = [&](int a, int b) { return nodes[a].count != nodes[b].count ? nodes[a].count > nodes[b].count : a > b; };
    std::priority_queue<int, std::vector<int>, decltype(later)> queue(later);
    for (const auto& [c, count] : freq) {
        nodes.push_back({count, c == ' ' ? std::string("_") : std::string(1, c), -1, -1});
        queue.push(static_cast<int>(nodes.size()) - 1);
    }
    std::vector<std::pair<std::string, std::string>> codes;
    auto draw = [&] {
        auto copy = queue;
        Row name{{"node", "head"}}, count{{"count", "head"}};
        for (int k = 0; !copy.empty(); copy.pop(), ++k) {
            name.push_back({nodes[copy.top()].name, k < 2 && codes.empty() ? "cur" : ""});
            count.push_back({str(nodes[copy.top()].count), ""});
        }
        std::vector<Panel> panels{{"Priority queue (rarest first)", {name, count}}};
        if (!codes.empty()) {
            Panel table{"Codes", {{{"character", "head"}, {"code", "head"}}}};
            for (const auto& [c, code] : codes) table.rows.push_back({{c, ""}, {code, "good"}});
            panels.push_back(table);
        }
        return view(panels);
    };
    r.frame("step", 0, "Count each character and put it in a priority queue", draw);
    while (queue.size() > 1) {
        const int a = queue.top(); queue.pop();
        const int b = queue.top(); queue.pop();
        nodes.push_back({nodes[a].count + nodes[b].count, nodes[a].name + nodes[b].name, a, b});
        queue.push(static_cast<int>(nodes.size()) - 1);
        r.frame("step", 2, "Merge " + nodes[a].name + " and " + nodes[b].name + " into a node with count " +
                str(nodes.back().count), draw);
    }
    int bits = 0;
    std::function<void(int, std::string)> walk = [&](int i, std::string code) {
        if (nodes[i].left < 0) {
            codes.push_back({nodes[i].name, code});
            bits += nodes[i].count * static_cast<int>(code.size());
            r.frame("step", 4, "Code for " + nodes[i].name + " is " + code, draw);
            return;
        }
        walk(nodes[i].left, code + "0");
        walk(nodes[i].right, code + "1");
    };
    walk(queue.top(), "");
    return str(bits) + " bits instead of " + str(8 * static_cast<int>(text.size())) + " in 8-bit text";
}
} // namespace av
