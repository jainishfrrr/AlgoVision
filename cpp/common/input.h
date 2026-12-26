// Input validation shared by the problem modules.
#pragma once
#include <cctype>
#include <sstream>
#include <stdexcept>
#include "../problems.h"

namespace av {

inline void require(bool ok, const std::string& message) {
    if (!ok) throw std::invalid_argument(message);
}

inline const std::string& field(const Fields& in, std::size_t i) {
    require(i < in.size() && !in[i].empty(), "Please fill in every box.");
    return in[i];
}

// Whole numbers separated by spaces or commas, each within [lo, hi].
inline std::vector<int> numbers(const Fields& in, std::size_t i, const std::string& label,
                                std::size_t minCount, std::size_t maxCount, int lo, int hi) {
    std::string text = field(in, i);
    for (char& c : text) if (c == ',') c = ' ';
    std::istringstream stream(text);
    std::vector<int> out;
    std::string word;
    const std::string rule = label + ": enter " + std::to_string(minCount) +
        (minCount == maxCount ? "" : " to " + std::to_string(maxCount)) + " whole number(s) from " +
        std::to_string(lo) + " to " + std::to_string(hi) + ".";
    while (stream >> word) {
        require(word.size() <= 6 && word.find_first_not_of("0123456789") == std::string::npos, rule);
        const int value = std::stoi(word);
        require(value >= lo && value <= hi && out.size() < maxCount, rule);
        out.push_back(value);
    }
    require(out.size() >= minCount, rule);
    return out;
}

inline int number(const Fields& in, std::size_t i, const std::string& label, int lo, int hi) {
    return numbers(in, i, label, 1, 1, lo, hi)[0];
}

// Upper-case letters only.
inline std::string letters(const std::string& text) {
    std::string out;
    for (unsigned char c : text)
        if (c < 128 && std::isalpha(c)) out += static_cast<char>(std::toupper(c));
    return out;
}

inline std::string str(long long v) { return std::to_string(v); }

// One row made of a heading cell followed by values.
inline Row labelled(const std::string& head, const std::vector<std::string>& values) {
    Row row{{head, "head"}};
    for (const auto& v : values) row.push_back({v, ""});
    return row;
}

} // namespace av
