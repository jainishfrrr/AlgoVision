// Native tests: make test
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include "../algorithms.h"
#include "../graph/graph_common.h"
#include "../problems.h"

static int checks = 0;
#define CHECK(cond) do { ++checks; if (!(cond)) { \
    std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n"; std::exit(1); } } while (0)

static void testSorting() {
    using Sort = void (*)(std::vector<int>&, av::Recorder&);
    const Sort sorts[] = {av::bubbleSort, av::selectionSort, av::insertionSort,
                          av::mergeSort, av::quickSort, av::heapSort};
    std::vector<std::vector<int>> cases = {{}, {1}, {2, 1}, {1, 2, 3, 4}, {4, 3, 2, 1},
                                           {5, 5, 5}, {-3, 9, 0, -3, 9}};
    std::mt19937 rng(7);
    for (int i = 0; i < 500; ++i) {
        std::vector<int> v(rng() % 101);
        for (int& x : v) x = static_cast<int>(rng() % 1999) - 999;
        cases.push_back(v);
    }
    for (Sort sort : sorts) {
        for (const auto& input : cases) {
            auto actual = input, expected = input;
            std::sort(expected.begin(), expected.end());
            av::Recorder r;
            sort(actual, r);
            CHECK(actual == expected);
            if (input.empty()) continue;
            CHECK(!r.events().empty());
            auto settled = r.events().back().sorted;
            std::sort(settled.begin(), settled.end());
            CHECK(settled.size() == input.size());
            CHECK(std::adjacent_find(settled.begin(), settled.end()) == settled.end());
        }
    }
}

static void testSearching() {
    std::mt19937 rng(11);
    for (int i = 0; i < 2000; ++i) {
        std::vector<int> v(rng() % 30);
        for (int& x : v) x = static_cast<int>(rng() % 40);
        std::sort(v.begin(), v.end());
        const int target = static_cast<int>(rng() % 45) - 2;
        const bool present = std::binary_search(v.begin(), v.end(), target);
        for (auto search : {av::linearSearch, av::binarySearch}) {
            av::Recorder r;
            const int at = search(v, target, r);
            CHECK((at >= 0) == present);
            if (present) CHECK(v[at] == target);
        }
    }
}

static void testGraphs() {
    std::mt19937 rng(3);
    for (int i = 0; i < 600; ++i) {
        av::Grid g{8, 10, std::string(80, '.')};
        const bool weighted = i % 2;
        for (char& c : g.cells) {
            const int roll = rng() % 10;
            c = roll < 3 ? '#' : (weighted && roll < 5) ? 'w' : '.';
        }
        g.cells[0] = g.cells[79] = '.';
        av::Recorder r1, r2, r3, r4;
        const auto b = av::bfs(g, 0, 79, r1), d = av::dfs(g, 0, 79, r2);
        const auto j = av::dijkstra(g, 0, 79, r3), a = av::astar(g, 0, 79, r4);
        CHECK(b.path.empty() == d.path.empty());
        CHECK(b.path.empty() == j.path.empty());
        CHECK(b.path.empty() == a.path.empty());
        if (b.path.empty()) continue;
        CHECK(a.cost == j.cost);                  // the heuristic keeps A* optimal
        CHECK(b.path.size() <= d.path.size());    // BFS has the fewest steps
        CHECK(b.path.size() <= j.path.size());
        if (!weighted) CHECK(j.cost == b.cost);
        for (const auto* p : {&b, &d, &j, &a}) {
            CHECK(p->path.front() == 0 && p->path.back() == 79);
            for (std::size_t k = 1; k < p->path.size(); ++k) {
                const auto n = g.neighbours(p->path[k - 1]);
                CHECK(std::find(n.begin(), n.end(), p->path[k]) != n.end());
            }
        }
    }
    av::Recorder r;
    const av::Grid tiny{1, 3, ".#."};
    CHECK(av::bfs(tiny, 0, 2, r).path.empty());
    CHECK(av::bfs(tiny, 0, 0, r).path.size() == 1);
    CHECK(av::astar(tiny, 0, 1, r).path.empty());  // goal is a wall
    CHECK(av::dijkstra(tiny, -1, 9, r).path.empty());
}

static std::string run(const std::string& id, const av::Fields& in) {
    av::Recorder r;
    const std::string answer = av::solve(id, in, r);
    CHECK(!r.events().empty());
    av::Recorder quiet(false); // timing mode must give the same answer
    CHECK(av::solve(id, in, quiet) == answer);
    CHECK(quiet.events().empty());
    return answer;
}

static bool rejects(const std::string& id, const av::Fields& in) {
    av::Recorder r;
    try { av::solve(id, in, r); } catch (const std::invalid_argument&) { return true; }
    return false;
}

static bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

static void testProblems() {
    // known textbook answers
    CHECK(run("fib", {"10"}) == "F(10) = 55");
    CHECK(run("knapsack", {"1 3 4 5", "1 4 5 7", "7"}) == "Best value 9 using items: 2, 3");
    CHECK(run("lcs", {"ABCBDAB", "BDCABA"}).rfind("LCS length 4", 0) == 0);
    CHECK(run("coin", {"1 3 4", "6"}) == "2 coin(s): 3 + 3");
    CHECK(has(run("coin", {"5", "3"}), "cannot be made"));
    CHECK(has(run("mcm", {"10 30 5 60"}), "4500 multiplications"));
    CHECK(has(run("activity", {"1 3 0 5 8 5", "2 4 6 7 9 9"}), "4 activities"));
    CHECK(run("fractional", {"10 20 30", "60 100 120", "50"}) == "Maximum value 240.00");
    CHECK(has(run("jobs", {"2 1 2 1 3", "100 19 27 25 15"}), "Profit 142"));
    CHECK(has(run("huffman", {"aaaabbc"}), "10 bits"));
    CHECK(has(run("kruskal", {"A-B 10, A-C 6, A-D 5, B-D 15, C-D 4"}), "weight 19"));
    CHECK(has(run("monkey", {"door", "window", "middle"}), "in 4 actions"));
    CHECK(has(run("missionaries", {"3", "2"}), "in 11 crossings"));
    CHECK(has(run("missionaries", {"4", "2"}), "No solution"));
    CHECK(has(run("waterjug", {"4", "3", "2"}), "in 4 steps"));
    CHECK(has(run("waterjug", {"4", "2", "3"}), "Impossible"));
    CHECK(has(run("puzzle", {"1 2 3 4 5 6 0 7 8"}), "in 2 moves"));
    CHECK(has(run("puzzle", {"8 6 7 2 5 4 3 0 1"}), "in 31 moves"));
    CHECK(has(run("puzzle", {"1 2 3 4 5 6 7 8 0"}), "in 0 moves"));
    for (int n = 4; n <= 8; ++n) CHECK(has(run("queens", {std::to_string(n)}), "Columns"));
    CHECK(run("hanoi", {"5"}) == "Solved in 31 moves");
    CHECK(run("caesar", {"Hello, World!", "3", "encrypt"}) == "Result: Khoor, Zruog!");
    CHECK(run("atbash", {"abc", "", "encrypt"}) == "Result: zyx");
    CHECK(run("vigenere", {"ATTACKATDAWN", "LEMON", "encrypt"}) == "Result: LXFOPVEFRNHR");
    CHECK(run("playfair", {"HIDETHEGOLDINTHETREESTUMP", "PLAYFAIREXAMPLE", "encrypt"}) == "Result: BMODZBXDNABEKUDMUIXMMOUVIF");
    CHECK(run("hill", {"HELP", "DDCF", "encrypt"}) == "Result: HIAT");
    CHECK(run("railfence", {"WEAREDISCOVEREDFLEEATONCE", "3", "encrypt"}) == "Result: WECRLTEERDSOEEFEAOCAIVDEN");
    CHECK(run("columnar", {"WEAREDISCOVERED", "ZEBRAS", "encrypt"}) == "Result: EVACDESERODEWIR");

    // every cipher must decrypt what it encrypted
    const std::vector<std::pair<std::string, std::string>> ciphers = {{"caesar", "7"}, {"atbash", "x"},
        {"substitution", "ZEBRA"}, {"vigenere", "KEY"}, {"playfair", "SECRET"}, {"hill", "HILL"},
        {"railfence", "4"}, {"columnar", "MODASA"}};
    for (const auto& [id, key] : ciphers) {
        for (const std::string plain : {"A", "ATTACKATDAWN", "SECURITY", "XYZZY"}) {
            const std::string secret = run(id, {plain, key, "encrypt"}).substr(8);
            const std::string back = run(id, {secret, key, "decrypt"}).substr(8);
            if (id == "playfair") CHECK(back.size() >= plain.size()); // keeps filler letters
            else if (id == "hill") CHECK(back.rfind(plain, 0) == 0);  // may keep one padding X
            else CHECK(back == plain);
        }
    }

    CHECK(rejects("fib", {"0"}));
    CHECK(rejects("fib", {"abc"}));
    CHECK(rejects("fib", {}));
    CHECK(rejects("knapsack", {"1 2", "3", "5"}));
    CHECK(rejects("activity", {"5", "2"}));
    CHECK(rejects("kruskal", {"A to B"}));
    CHECK(rejects("puzzle", {"1 2 3 4 5 6 8 7 0"}));
    CHECK(rejects("puzzle", {"1 1 3 4 5 6 7 8 0"}));
    CHECK(rejects("hill", {"HELLO", "AAAA", "encrypt"}));
    CHECK(rejects("playfair", {"AAB", "KEY", "decrypt"}));
    CHECK(rejects("caesar", {"123", "3", "encrypt"}));
    CHECK(rejects("nothing", {"1"}));
}

int main() {
    testProblems();
    testSorting();
    testSearching();
    testGraphs();
    std::cout << "All " << checks << " checks passed\n";
}
