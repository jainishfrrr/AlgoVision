#include "cipher_common.h"

namespace av {
// 2x2 Hill cipher: each pair of letters is multiplied by the key matrix mod 26.
std::string hill(const Fields& in, Recorder& r) {
    std::string text = letters(message(in));
    const std::string key = letters(field(in, 1));
    require(key.size() == 4, "The Hill key must be exactly 4 letters, for example HILL.");
    int a = key[0] - 'A', b = key[1] - 'A', c = key[2] - 'A', d = key[3] - 'A';
    const int det = ((a * d - b * c) % 26 + 26) % 26;
    int inverse = 0;
    for (int i = 1; i < 26; ++i)
        if (det * i % 26 == 1) inverse = i;
    require(inverse != 0, "This key matrix has no inverse mod 26. Try HILL or DDCF.");
    const bool reverse = decrypting(in, 2);
    if (reverse) {
        require(text.size() % 2 == 0, "Hill cipher text must have an even number of letters.");
        const int na = d * inverse % 26, nb = (26 - b) * inverse % 26;
        const int nc = (26 - c) * inverse % 26, nd = a * inverse % 26;
        a = na; b = nb; c = nc; d = nd;
    } else if (text.size() % 2) {
        text += 'X';
    }
    std::string out;
    int at = -1;
    auto draw = [&] {
        return view({{"Text", {strip("input", text, at, 2), strip("output", out, at, 2)}},
                     {reverse ? "Inverse key matrix" : "Key matrix",
                      {{{str(a), ""}, {str(b), ""}}, {{str(c), ""}, {str(d), ""}}}}});
    };
    r.frame("step", 0, "Turn the key into a 2x2 matrix (A = 0, B = 1 ...)", draw);
    for (std::size_t i = 0; i < text.size(); i += 2) {
        const int x = text[i] - 'A', y = text[i + 1] - 'A';
        const int u = (a * x + b * y) % 26, v = (c * x + d * y) % 26;
        out += letterOf(u) + letterOf(v);
        at = static_cast<int>(i);
        r.frame("step", 3, text.substr(i, 2) + " = (" + str(x) + ", " + str(y) + ") becomes (" + str(u) + ", " +
                str(v) + ") = " + out.substr(i, 2), draw);
    }
    return "Result: " + out;
}
} // namespace av
