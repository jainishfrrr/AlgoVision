#include "cipher_common.h"

namespace av {
std::string caesar(const Fields& in, Recorder& r) {
    const std::string text = message(in);
    const int shift = number(in, 1, "Shift", 1, 25);
    std::string table(26, 'A');
    for (int i = 0; i < 26; ++i) table[i] = static_cast<char>('A' + (i + shift) % 26);
    return "Result: " + tableCipher(text, table, decrypting(in, 2), r);
}
} // namespace av
