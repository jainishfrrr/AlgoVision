#include <map>
#include "input.h"

namespace av {

std::string solve(const std::string& id, const Fields& in, Recorder& r) {
    using Fn = std::string (*)(const Fields&, Recorder&);
    static const std::map<std::string, Fn> table = {
        {"fib", fibonacci}, {"knapsack", knapsack}, {"lcs", lcs}, {"coin", coinChange}, {"mcm", matrixChain},
        {"activity", activitySelection}, {"fractional", fractionalKnapsack}, {"jobs", jobSequencing},
        {"huffman", huffman}, {"kruskal", kruskal},
        {"monkey", monkeyBanana}, {"missionaries", missionaries}, {"waterjug", waterJug},
        {"puzzle", eightPuzzle}, {"queens", nQueens}, {"hanoi", hanoi},
        {"caesar", caesar}, {"atbash", atbash}, {"substitution", substitution}, {"vigenere", vigenere},
        {"playfair", playfair}, {"hill", hill}, {"railfence", railFence}, {"columnar", columnar}};
    const auto found = table.find(id);
    require(found != table.end(), "Unknown problem");
    return found->second(in, r);
}

} // namespace av
