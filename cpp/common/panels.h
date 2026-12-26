// A tiny drawing model: a view is a list of titled grids of text cells.
// Cell states: "" plain, head, cur (being looked at), use (read), good (chosen), dim, none.
#pragma once
#include <string>
#include <vector>
#include "visualization_events.h"

namespace av {

struct Cell {
    std::string text;
    std::string state;
};
using Row = std::vector<Cell>;
struct Panel {
    std::string title;
    std::vector<Row> rows;
};

inline std::string view(const std::vector<Panel>& panels) {
    std::string out = "[";
    for (std::size_t p = 0; p < panels.size(); ++p) {
        out += std::string(p ? "," : "") + "{\"title\":\"" + escapeJson(panels[p].title) + "\",\"rows\":[";
        for (std::size_t r = 0; r < panels[p].rows.size(); ++r) {
            out += r ? ",[" : "[";
            const Row& row = panels[p].rows[r];
            for (std::size_t c = 0; c < row.size(); ++c)
                out += std::string(c ? "," : "") + "[\"" + escapeJson(row[c].text) + "\",\"" + row[c].state + "\"]";
            out += "]";
        }
        out += "]}";
    }
    return out + "]";
}

} // namespace av
