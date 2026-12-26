// Helpers shared by the classical ciphers. Fields: [text, key, mode].
#pragma once
#include <functional>
#include "../common/input.h"

namespace av {

inline bool decrypting(const Fields& in, std::size_t i) { return field(in, i) == "decrypt"; }

inline std::string message(const Fields& in) {
    const std::string& text = field(in, 0);
    require(text.size() <= 60, "Use at most 60 characters.");
    for (unsigned char c : text) require(c >= 32 && c < 127, "Use plain English characters only.");
    require(!letters(text).empty(), "The text needs at least one letter.");
    return text;
}

// A row of characters with one (or two) positions highlighted.
inline Row strip(const std::string& label, const std::string& text, int from = -1, int count = 1) {
    Row row{{label, "head"}};
    for (int i = 0; i < static_cast<int>(text.size()); ++i)
        row.push_back({text[i] == ' ' ? "_" : std::string(1, text[i]), i >= from && from >= 0 && i < from + count ? "cur" : ""});
    return row;
}

// Letter-by-letter ciphers: map(letterIndex, position in the letter stream) gives the new index.
// Non-letters pass through and case is kept.
inline std::string perLetter(const std::string& text, Recorder& r,
                             const std::function<int(int, int)>& map,
                             const std::function<std::vector<Panel>(int, int, int)>& extra,
                             const std::function<std::string(int, int, int)>& explain) {
    std::string out(text.size(), ' ');
    int seen = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const unsigned char c = text[i];
        int from = -1, to = -1;
        if (std::isalpha(c)) {
            const char base = std::isupper(c) ? 'A' : 'a';
            from = c - base;
            to = map(from, seen);
            out[i] = static_cast<char>(base + to);
        } else {
            out[i] = c;
        }
        r.frame("step", 2, from < 0 ? "Not a letter: copy it unchanged" : explain(from, to, seen), [&] {
            std::vector<Panel> panels{{"Text", {strip("input", text, i), strip("output", out.substr(0, i + 1), i)}}};
            for (auto& p : extra(from, to, seen)) panels.push_back(p);
            return view(panels);
        });
        if (from >= 0) ++seen;
    }
    return out;
}

inline std::string letterOf(int i) { return std::string(1, static_cast<char>('A' + i)); }

// Two alphabet rows showing which letter maps to which.
inline Panel mapping(const std::string& table, int active) {
    Row top{{"from", "head"}}, bottom{{"to", "head"}};
    for (int i = 0; i < 26; ++i) {
        top.push_back({letterOf(i), i == active ? "cur" : ""});
        bottom.push_back({std::string(1, table[i]), i == active ? "cur" : ""});
    }
    return {"Substitution table", {top, bottom}};
}

// Encrypts or decrypts with a fixed 26-letter table.
inline std::string tableCipher(const std::string& text, std::string table, bool reverse, Recorder& r) {
    if (reverse) {
        std::string inverse(26, ' ');
        for (int i = 0; i < 26; ++i) inverse[table[i] - 'A'] = static_cast<char>('A' + i);
        table = inverse;
    }
    return perLetter(text, r,
        [&](int c, int) { return table[c] - 'A'; },
        [&](int from, int, int) { return std::vector<Panel>{mapping(table, from)}; },
        [](int from, int to, int) { return letterOf(from) + " becomes " + letterOf(to); });
}

} // namespace av
