// The boundary between JavaScript and C++. Every function returns a JSON string.
#include <algorithm>
#include <chrono>
#include <sstream>
#include <string>
#include <vector>
#include "algorithms.h"
#include "problems.h"
#include "graph/graph_common.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

namespace {
constexpr std::size_t kMaxValues = 100;
constexpr int kMaxCells = 2500;
std::string reply; // keeps the returned pointer alive until the next call

const char* fail(const std::string& message) {
    reply = "{\"error\":\"" + av::escapeJson(message) + "\"}";
    return reply.c_str();
}

bool parse(const char* csv, std::vector<int>& out) {
    std::stringstream in(csv);
    std::string item;
    while (std::getline(in, item, ',')) {
        try {
            std::size_t used = 0;
            const int value = std::stoi(item, &used);
            if (used != item.size() || value < -999 || value > 999) return false;
            out.push_back(value);
        } catch (...) { return false; }
        if (out.size() > kMaxValues) return false;
    }
    return !out.empty();
}

// Average time of one run with recording off; repeats to beat browser timer resolution.
template <typename Run>
double timeMicros(Run run) {
    using Clock = std::chrono::steady_clock;
    const auto begin = Clock::now();
    int runs = 0;
    double elapsed = 0;
    do {
        run();
        ++runs;
        elapsed = std::chrono::duration<double, std::micro>(Clock::now() - begin).count();
    } while (elapsed < 4000 && runs < 100000);
    return elapsed / runs;
}
} // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE const char* runSort(const char* id, const char* csv) {
    using Sort = void (*)(std::vector<int>&, av::Recorder&);
    const std::string name = id;
    const Sort sort = name == "bubble" ? av::bubbleSort : name == "selection" ? av::selectionSort
        : name == "insertion" ? av::insertionSort : name == "merge" ? av::mergeSort
        : name == "quick" ? av::quickSort : name == "heap" ? av::heapSort : nullptr;
    std::vector<int> input;
    if (!sort) return fail("Unknown sorting algorithm");
    if (!parse(csv, input)) return fail("Enter 1 to 100 whole numbers from -999 to 999");

    const double micros = timeMicros([&] {
        std::vector<int> copy = input;
        av::Recorder quiet(false);
        sort(copy, quiet);
    });
    std::vector<int> values = input;
    av::Recorder r;
    r.emit("start", {}, -1, "Ready. Press Play or step through.", values);
    sort(values, r);
    r.emit("done", {}, -1, "Sorted!", values);
    reply = "{\"micros\":" + std::to_string(micros) + ",\"events\":" + r.toJson() + "}";
    return reply.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* runSearch(const char* id, const char* csv, int target) {
    const std::string name = id;
    std::vector<int> values;
    if (name != "linear" && name != "binary") return fail("Unknown searching algorithm");
    if (!parse(csv, values)) return fail("Enter 1 to 100 whole numbers from -999 to 999");
    const bool binary = name == "binary";
    if (binary) std::sort(values.begin(), values.end());
    const auto search = binary ? av::binarySearch : av::linearSearch;

    const double micros = timeMicros([&] {
        av::Recorder quiet(false);
        volatile int sink = search(values, target, quiet);
        (void)sink;
    });
    av::Recorder r;
    r.emit("start", {}, -1, binary ? "The array is sorted. Press Play or step through."
                                   : "Ready. Press Play or step through.", values);
    search(values, target, r);
    reply = "{\"micros\":" + std::to_string(micros) + ",\"events\":" + r.toJson() + "}";
    return reply.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* runGraph(const char* id, int rows, int cols, const char* cells,
                                          int start, int goal) {
    const std::string name = id;
    const auto find = name == "bfs" ? av::bfs : name == "dfs" ? av::dfs
        : name == "dijkstra" ? av::dijkstra : name == "astar" ? av::astar : nullptr;
    if (!find) return fail("Unknown graph algorithm");
    if (rows < 1 || cols < 1 || rows > kMaxCells / cols) return fail("Invalid grid size");
    const av::Grid grid{rows, cols, cells};
    if (!grid.valid(start, goal)) return fail("Start and destination must be open cells");

    const double micros = timeMicros([&] {
        av::Recorder quiet(false);
        find(grid, start, goal, quiet);
    });
    av::Recorder r;
    r.emit("start", {}, -1, "Ready. Press Play or step through.");
    const av::PathResult result = find(grid, start, goal, r);
    reply = "{\"micros\":" + std::to_string(micros) +
            ",\"visited\":" + std::to_string(result.visited) +
            ",\"pathLength\":" + std::to_string(result.path.empty() ? -1 : static_cast<int>(result.path.size()) - 1) +
            ",\"cost\":" + std::to_string(result.cost) + ",\"events\":" + r.toJson() + "}";
    return reply.c_str();
}

// `input` holds the form fields, one per line.
EMSCRIPTEN_KEEPALIVE const char* runProblem(const char* id, const char* input) {
    av::Fields fields;
    std::stringstream in(input);
    for (std::string line; std::getline(in, line);) fields.push_back(line);
    try {
        av::Recorder r;
        const std::string answer = av::solve(id, fields, r);
        const double micros = timeMicros([&] {
            av::Recorder quiet(false);
            av::solve(id, fields, quiet);
        });
        reply = "{\"micros\":" + std::to_string(micros) + ",\"result\":\"" + av::escapeJson(answer) +
                "\",\"events\":" + r.toJson() + "}";
    } catch (const std::invalid_argument& error) {
        return fail(error.what());
    } catch (const std::exception&) {
        return fail("Could not run with that input.");
    }
    return reply.c_str();
}

} // extern "C"
