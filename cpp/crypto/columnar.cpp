#include <algorithm>
#include <numeric>
#include "cipher_common.h"

namespace av {
// Writes the text in rows under a keyword and reads the columns in alphabetical key order.
std::string columnar(const Fields& in, Recorder& r) {
    const std::string text = letters(message(in));
    const std::string key = letters(field(in, 1));
    require(key.size() >= 2 && key.size() <= 10, "The key needs 2 to 10 letters.");
    const bool reverse = decrypting(in, 2);
    const int n = static_cast<int>(text.size()), cols = static_cast<int>(key.size());
    const int rows = (n + cols - 1) / cols;
    std::vector<int> order(cols);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return key[a] < key[b]; });
    std::vector<int> rank(cols);
    for (int k = 0; k < cols; ++k) rank[order[k]] = k + 1;

    std::string grid(rows * cols, ' '), out;
    auto draw = [&](int column) {
        Panel table{"Table", {strip("key", key, column), {{"order", "head"}}}};
        for (int c = 0; c < cols; ++c) table.rows[1].push_back({str(rank[c]), "head"});
        for (int y = 0; y < rows; ++y) {
            Row cells{{str(y + 1), "head"}};
            for (int x = 0; x < cols; ++x) {
                const char ch = grid[y * cols + x];
                cells.push_back({ch == ' ' ? "" : std::string(1, ch), x == column ? "cur" : ""});
            }
            table.rows.push_back(cells);
        }
        return view({table, {"Text", {strip("input", text), strip("output", out)}}});
    };
    if (!reverse) {
        for (int i = 0; i < n; ++i) grid[i] = text[i];
        r.frame("step", 0, "Write the text row by row under the key", [&] { return draw(-1); });
        for (int c : order) {
            for (int i = c; i < n; i += cols) out += grid[i];
            r.frame("step", 2, "Read column " + str(c + 1) + " (key letter " + key[c] + ")", [&] { return draw(c); });
        }
    } else {
        int next = 0;
        for (int c : order) {
            for (int i = c; i < n; i += cols) grid[i] = text[next++];
            r.frame("step", 1, "Fill column " + str(c + 1) + " (key letter " + key[c] + ")", [&] { return draw(c); });
        }
        out = grid.substr(0, n);
        r.frame("step", 2, "Read the table row by row", [&] { return draw(-1); });
    }
    return "Result: " + out;
}
} // namespace av
