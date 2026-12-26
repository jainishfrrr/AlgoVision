# AlgoVision

**See Algorithms. Understand Intelligence.**

An interactive website that shows how algorithms work, one step at a time. It covers 36 algorithms across sorting, searching, graphs, dynamic programming, greedy methods, AI problems and classical ciphers. They are written in C++17, compiled to WebAssembly, and drawn by plain JavaScript with no framework.

## Screenshots

| Landing | Sorting |
|---|---|
| ![Landing page](docs/screenshots/landing.png) | ![Quick Sort](docs/screenshots/sorting.png) |

| Path finding | Mobile |
|---|---|
| ![Dijkstra on a maze](docs/screenshots/graph.png) | ![BFS on a phone](docs/screenshots/mobile.png) |

| Dynamic programming | AI problem |
|---|---|
| ![0/1 Knapsack](docs/screenshots/dp.png) | ![Missionaries and Cannibals](docs/screenshots/ai.png) |

| Cipher | Dashboard |
|---|---|
| ![Playfair cipher](docs/screenshots/cipher.png) | ![Dashboard](docs/screenshots/dashboard.png) |

## Features

- Play, pause, resume, reset, step forward, step backward and a speed slider
- Custom or random arrays (up to 100 values), with comparison, swap and engine-time counters
- Grid editor with walls, weights, start and destination, plus a random maze generator
- Pseudocode that highlights the line being run, with complexity and use-case notes
- Dashboard with search, category filters, recent history and learning progress
- Black-and-white design with light and dark modes, keyboard controls and a responsive layout

## Supported algorithms

| Category | Algorithms |
|---|---|
| Sorting | Bubble, Selection, Insertion, Merge, Quick, Heap |
| Searching | Linear, Binary |
| Graph | BFS, DFS, Dijkstra, A* (Manhattan heuristic) |
| Dynamic programming | Fibonacci, 0/1 Knapsack, Longest Common Subsequence, Coin Change, Matrix Chain Multiplication |
| Greedy | Activity Selection, Fractional Knapsack, Job Sequencing, Huffman Coding, Kruskal |
| AI problems | Monkey and Banana, Missionaries and Cannibals, Water Jug, 8 Puzzle (A*), N Queens, Tower of Hanoi |
| Ciphers | Caesar, Atbash, Monoalphabetic Substitution, Vigenère, Playfair, Hill (2×2), Rail Fence, Columnar Transposition |

The ciphers are for learning only. None of them is secure enough to protect real data.

## Technology stack

HTML5, CSS3, JavaScript (ES2020), C++17, WebAssembly, Emscripten. There are no runtime dependencies.

## Architecture

```
 UI (js/)  ──values or grid──▶  engine.js  ──cwrap──▶  cpp/main.cpp
    ▲                                                      │
    └────── Player steps through events ◀──── JSON ◀── algorithm + Recorder
```

The dynamic programming, greedy, AI and cipher modules send their events as small tables ("panels"), so one page (`js/visualizers/problem.js`) draws all 24 of them. To add another, write one C++ function, register it in `cpp/common/problems.cpp` and describe it in `js/problems.js`.

A C++ algorithm runs to completion and records a list of events (`type`, `indices`, `array`, `sorted`, pseudocode `line`, counters, `message`). The browser then replays that list. Stepping backward is therefore just moving to an earlier event, and only one animation timer exists at a time.

**Engine time** is measured in a separate pass with event recording switched off, averaged over many runs. It excludes animation. Browser timers are coarse, so treat it as approximate.

## Folder structure

```
algovision/
├── index.html
├── css/styles.css
├── js/
│   ├── app.js            routing, theme, shortcuts
│   ├── data.js           sorting, searching and graph descriptions
│   ├── problems.js       DP, greedy, AI and cipher descriptions and inputs
│   ├── engine.js         WebAssembly bridge
│   ├── player.js         playback controller
│   ├── ui.js             shared components
│   ├── pages.js          landing and dashboard
│   └── visualizers/      array.js, graph.js, problem.js
├── cpp/
│   ├── common/           event recorder
│   ├── sorting/  searching/  graph/
│   ├── dp/  greedy/  ai/  crypto/
│   ├── tests/            native C++ tests
│   ├── algorithms.h  problems.h
│   └── main.cpp          exported functions and input validation
├── wasm/                 build.sh and the compiled algovision.js
├── tests/e2e.py          browser tests
├── docs/screenshots/
└── Makefile
```

## Run it

The compiled engine is included, so no build step is needed. Open `index.html`, or serve the folder:

```bash
python3 -m http.server 8000     # then visit http://localhost:8000
```

On Windows, use `python` instead of `python3`.

## Rebuild the C++ engine

Install Emscripten with the official SDK:

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
cd ..
```

On Windows, run `emsdk.bat install latest`, `emsdk.bat activate latest` and `emsdk_env.bat`, then run the build script from Git Bash or WSL.

Compile:

```bash
./wasm/build.sh
```

The included build was made with Emscripten 3.1.6. The WebAssembly is embedded in `wasm/algovision.js`, which is why opening the file directly works. Rebuild after changing anything in `cpp/`.

## Tests

```bash
make test                                   # C++ tests (needs g++ or clang++)

pip install playwright                      # browser tests
playwright install chromium
python3 tests/e2e.py
```

The C++ tests cover empty, single, reversed, duplicate and random inputs, check that A* and Dijkstra agree on path cost, compare DP, greedy and AI results with known textbook answers, and confirm that each cipher decrypts what it encrypts. The browser tests run at 1280, 768 and 375 px in Chromium. Firefox and Safari have not been tested.

## Publish with GitHub Pages

Push the folder to a repository, then choose **Settings → Pages → Deploy from a branch → main / root**. Replace `YOUR_USERNAME` in the footer link in `js/pages.js`.

## Future improvements

- Side-by-side comparison of two algorithms
- Generate events on demand for much larger inputs
- Diagonal movement with a matching A* heuristic
- Shareable links that encode the input
- Continuous integration for the tests

## License

[MIT](LICENSE)
