#include "cipher_common.h"

namespace av {
// Polyalphabetic: the shift changes with each letter of the repeating keyword.
std::string vigenere(const Fields& in, Recorder& r) {
    const std::string text = message(in);
    const std::string key = letters(field(in, 1));
    require(!key.empty() && key.size() <= 20, "The key needs 1 to 20 letters.");
    const bool reverse = decrypting(in, 2);
    const int m = static_cast<int>(key.size());
    auto shift = [&](int k) { return key[k % m] - 'A'; };
    return "Result: " + perLetter(text, r,
        [&](int c, int k) { return (c + (reverse ? 26 - shift(k) : shift(k))) % 26; },
        [&](int, int, int k) { return std::vector<Panel>{{"Keyword", {strip("key", key, k % m)}}}; },
        [&](int from, int to, int k) {
            return letterOf(from) + (reverse ? " - " : " + ") + letterOf(shift(k)) + " (" + str(shift(k)) +
                   ") = " + letterOf(to);
        });
}
} // namespace av
