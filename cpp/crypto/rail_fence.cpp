#include <algorithm>
#include <numeric>
#include "cipher_common.h"

namespace av {
// Writes the text in a zig-zag and reads it rail by rail.
std::string railFence(const Fields& in, Recorder& r) {
    const std::string text = letters(message(in));
    const int rails = number(in, 1, "Rails", 2, 6);
    const bool reverse = decrypting(in, 2);
    const int n = static_cast<int>(text.size());
    std::vector<int> rail(n), order(n);
    for (int i = 0; i < n; ++i) {
        const int k = i % (2 * rails - 2);
        rail[i] = k < rails ? k : 2 * rails - 2 - k;
    }
    std::iota(order.begin(), order.end(), 0); // positions in cipher order
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return rail[a] < rail[b]; });

    std::vector<std::string> fence(rails, std::string(n, ' '));
    std::string out(n, '.');
    auto draw = [&](int column, int row) {
        Panel grid{"Rails", {}};
        for (int y = 0; y < rails; ++y) {
            Row cells;
            for (int x = 0; x < n; ++x)
                cells.push_back({fence[y][x] == ' ' ? "" : std::string(1, fence[y][x]),
                                 x == column && y == row ? "cur" : rail[x] == y ? "use" : ""});
            grid.rows.push_back(cells);
        }
        return view({grid, {"Text", {strip("input", text), strip("output", out)}}});
    };
    for (int k = 0; k < n; ++k) { // fill the fence: zig-zag to encrypt, rail by rail to decrypt
        const int column = reverse ? order[k] : k;
        fence[rail[column]][column] = text[k];
        r.frame("step", 1, std::string(1, text[k]) + " goes on rail " + str(rail[column] + 1),
                [&] { return draw(column, rail[column]); });
    }
    for (int k = 0; k < n; ++k) {
        const int column = reverse ? k : order[k];
        out[k] = fence[rail[column]][column];
        r.frame("step", 2, std::string("Read ") + out[k], [&] { return draw(column, rail[column]); });
    }
    return "Result: " + out;
}
} // namespace av
