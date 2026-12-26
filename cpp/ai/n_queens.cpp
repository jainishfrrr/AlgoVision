#include <cstdlib>
#include <functional>
#include "../common/input.h"

namespace av {
// Backtracking: one queen per row, undo a choice when a later row has no safe square.
std::string nQueens(const Fields& in, Recorder& r) {
    const int n = number(in, 0, "Board size", 4, 8);
    std::vector<int> queen(n, -1);
    int curRow = -1, curCol = -1, backtracks = 0;
    auto draw = [&] {
        Panel board{"Board", {}};
        for (int row = 0; row < n; ++row) {
            Row cells;
            for (int col = 0; col < n; ++col) {
                const bool here = row == curRow && col == curCol;
                cells.push_back({queen[row] == col || here ? "Q" : "", here ? "cur" : queen[row] == col ? "good"
                                 : (row + col) % 2 ? "use" : ""});
            }
            board.rows.push_back(cells);
        }
        return view({board});
    };
    std::function<bool(int)> place = [&](int row) {
        if (row == n) return true;
        for (int col = 0; col < n; ++col) {
            bool safe = true;
            for (int k = 0; k < row; ++k)
                if (queen[k] == col || std::abs(queen[k] - col) == row - k) safe = false;
            curRow = row;
            curCol = col;
            r.frame("step", safe ? 3 : 2, "Row " + str(row + 1) + ", column " + str(col + 1) +
                    (safe ? " is safe: place a queen" : " is attacked"), draw);
            if (!safe) continue;
            queen[row] = col;
            if (place(row + 1)) return true;
            queen[row] = -1;
            ++backtracks;
            curRow = curCol = -1;
            r.frame("step", 5, "Dead end: remove the queen from row " + str(row + 1), draw);
        }
        return false;
    };
    place(0);
    curRow = curCol = -1;
    r.frame("step", 0, "All queens placed", draw);
    std::string columns;
    for (int c : queen) columns += (columns.empty() ? "" : ", ") + str(c + 1);
    return "Columns by row: " + columns + " (" + str(backtracks) + " backtracks)";
}
} // namespace av
