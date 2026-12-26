#include "cipher_common.h"

namespace av {
// Encrypts letter pairs using a 5x5 key square (J is treated as I).
std::string playfair(const Fields& in, Recorder& r) {
    auto merge = [](std::string s) { for (char& c : s) if (c == 'J') c = 'I'; return s; };
    const std::string text = merge(letters(message(in)));
    const std::string key = merge(letters(field(in, 1)));
    require(!key.empty(), "The key needs at least one letter.");
    const bool reverse = decrypting(in, 2);
    std::string square;
    for (char c : key + "ABCDEFGHIKLMNOPQRSTUVWXYZ")
        if (square.find(c) == std::string::npos) square += c;

    std::string pairs;
    if (reverse) {
        require(text.size() % 2 == 0, "Playfair cipher text must have an even number of letters.");
        for (std::size_t i = 0; i < text.size(); i += 2)
            require(text[i] != text[i + 1], "Playfair cipher text never has a pair of equal letters.");
        pairs = text;
    } else {
        for (std::size_t i = 0; i < text.size();) {
            const char a = text[i];
            const char filler = a == 'X' ? 'Q' : 'X';
            const bool split = i + 1 >= text.size() || text[i + 1] == a;
            pairs += a;
            pairs += split ? filler : text[i + 1];
            i += split ? 1 : 2;
        }
    }
    std::string out;
    int pa = -1, pb = -1, na = -1, nb = -1, at = -1;
    auto draw = [&] {
        Panel grid{"Key square", {}};
        for (int row = 0; row < 5; ++row) {
            Row cells;
            for (int col = 0; col < 5; ++col) {
                const int i = row * 5 + col;
                cells.push_back({std::string(1, square[i]), i == pa || i == pb ? "cur" : i == na || i == nb ? "good" : ""});
            }
            grid.rows.push_back(cells);
        }
        return view({{"Text in pairs", {strip("input", pairs, at, 2), strip("output", out, at, 2)}}, grid});
    };
    r.frame("step", 0, "Build the key square and split the text into pairs", draw);
    const int step = reverse ? 4 : 1; // +4 is -1 mod 5
    for (std::size_t i = 0; i < pairs.size(); i += 2) {
        pa = static_cast<int>(square.find(pairs[i]));
        pb = static_cast<int>(square.find(pairs[i + 1]));
        const int ra = pa / 5, ca = pa % 5, rb = pb / 5, cb = pb % 5;
        std::string rule;
        int line;
        if (ra == rb) {
            na = ra * 5 + (ca + step) % 5; nb = rb * 5 + (cb + step) % 5;
            rule = "same row"; line = 2;
        } else if (ca == cb) {
            na = ((ra + step) % 5) * 5 + ca; nb = ((rb + step) % 5) * 5 + cb;
            rule = "same column"; line = 3;
        } else {
            na = ra * 5 + cb; nb = rb * 5 + ca;
            rule = "rectangle"; line = 4;
        }
        out += square[na];
        out += square[nb];
        at = static_cast<int>(i);
        r.frame("step", line, pairs.substr(i, 2) + " becomes " + out.substr(i, 2) + " (" + rule + ")", draw);
    }
    return "Result: " + out;
}
} // namespace av
