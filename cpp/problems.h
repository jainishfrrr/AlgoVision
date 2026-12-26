// Table, board and text problems. Each takes the form fields as strings,
// records panel snapshots and returns a one-line answer.
// Invalid input throws std::invalid_argument with a message for the user.
#pragma once
#include <string>
#include <vector>
#include "common/panels.h"

namespace av {

using Fields = std::vector<std::string>;

#define AV_PROBLEM(name) std::string name(const Fields& in, Recorder& r)
// Dynamic programming
AV_PROBLEM(fibonacci); AV_PROBLEM(knapsack); AV_PROBLEM(lcs); AV_PROBLEM(coinChange); AV_PROBLEM(matrixChain);
// Greedy
AV_PROBLEM(activitySelection); AV_PROBLEM(fractionalKnapsack); AV_PROBLEM(jobSequencing);
AV_PROBLEM(huffman); AV_PROBLEM(kruskal);
// Artificial intelligence
AV_PROBLEM(monkeyBanana); AV_PROBLEM(missionaries); AV_PROBLEM(waterJug);
AV_PROBLEM(eightPuzzle); AV_PROBLEM(nQueens); AV_PROBLEM(hanoi);
// Classical ciphers
AV_PROBLEM(caesar); AV_PROBLEM(atbash); AV_PROBLEM(substitution); AV_PROBLEM(vigenere);
AV_PROBLEM(playfair); AV_PROBLEM(hill); AV_PROBLEM(railFence); AV_PROBLEM(columnar);
#undef AV_PROBLEM

std::string solve(const std::string& id, const Fields& in, Recorder& r);

} // namespace av
