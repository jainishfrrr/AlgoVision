#include "cipher_common.h"

namespace av {
// Monoalphabetic substitution. The key is a keyword or a full 26-letter alphabet:
// keyword letters come first (without repeats), then the unused letters.
std::string substitution(const Fields& in, Recorder& r) {
    const std::string text = message(in);
    std::string table;
    for (char c : letters(field(in, 1)) + "ABCDEFGHIJKLMNOPQRSTUVWXYZ")
        if (table.find(c) == std::string::npos) table += c;
    require(!letters(field(in, 1)).empty(), "The key needs at least one letter.");
    return "Result: " + tableCipher(text, table, decrypting(in, 2), r);
}
} // namespace av
