#include "cipher_common.h"

namespace av {
// Reverses the alphabet, so encrypting and decrypting are the same.
std::string atbash(const Fields& in, Recorder& r) {
    return "Result: " + tableCipher(message(in), "ZYXWVUTSRQPONMLKJIHGFEDCBA", false, r);
}
} // namespace av
