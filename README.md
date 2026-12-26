# AlgoVision — Interactive Algorithm Visualizer

**See Algorithms. Understand Intelligence.**

An interactive algorithm visualization platform that demonstrates how algorithms work, one step at a time. Explore 36 algorithms across sorting, searching, graph traversal, dynamic programming, greedy methods, AI problems and classical cryptography.

Built using **C++17, WebAssembly, JavaScript, HTML5 and CSS3**, AlgoVision transforms complex algorithmic concepts into interactive visual experiences.

\<p align="center">

[**🚀 Live Demo**](https://jainishfrrr.github.io/AlgoVision/) · [**📂 GitHub Repository**](https://github.com/jainishfrrr/LearnAlgo)

\</p>

---

## Screenshots

| Landing Page | Sorting Visualization |
| :----------: | :-------------------: |
|              |                       |

| Graph Algorithms | Mobile Interface |
| :--------------: | :--------------: |
|                  |                  |

| Dynamic Programming | AI Problems |
| :-----------------: | :---------: |
|                     |             |

| Cryptography | Dashboard |
| :----------: | :-------: |
|              |           |

---

## Features

- **Interactive Playback:** Play, pause, resume, reset, step forward and backward.
- **Playback Speed Control:** Adjust animation speed using a dedicated slider.
- **Custom Inputs:** Create custom arrays or generate random values.
- **Graph Editor:** Add walls, weights, start and destination nodes.
- **Maze Generation:** Generate random mazes for pathfinding demonstrations.
- **Pseudocode Visualization:** Highlight the currently executing algorithm line.
- **Complexity Analysis:** View time complexity, space complexity and use-case information.
- **Performance Counters:** Track comparisons, swaps and engine execution time.
- **Learning Dashboard:** Search algorithms, filter categories and view recent activity.
- **Responsive Interface:** Optimized layouts for desktop and mobile devices.
- **Theme Support:** Switch between light and dark modes.

---

## Supported Algorithms — 36 Total

| Category                | Algorithms                                                                                                |
| ----------------------- | --------------------------------------------------------------------------------------------------------- |
| Sorting (6)             | Bubble, Selection, Insertion, Merge, Quick, Heap                                                          |
| Searching (2)           | Linear, Binary                                                                                            |
| Graph (4)               | BFS, DFS, Dijkstra, A\*                                                                                   |
| Dynamic Programming (5) | Fibonacci, 0/1 Knapsack, LCS, Coin Change, Matrix Chain Multiplication                                    |
| Greedy (5)              | Activity Selection, Fractional Knapsack, Job Sequencing, Huffman Coding, Kruskal                          |
| AI Problems (6)         | Monkey and Banana, Missionaries and Cannibals, Water Jug, 8 Puzzle, N Queens, Tower of Hanoi              |
| Cryptography (8)        | Caesar, Atbash, Monoalphabetic Substitution, Vigenère, Playfair, Hill, Rail Fence, Columnar Transposition |

**Note:** Classical ciphers are included for educational purposes only. They are not secure enough for protecting real-world data.

---

## Technology Stack

| Technology          | Purpose                          |
| ------------------- | -------------------------------- |
| HTML5               | Application structure            |
| CSS3                | Styling and responsive interface |
| JavaScript (ES2020) | UI, visualization and playback   |
| C++17               | Algorithm implementations        |
| WebAssembly         | Browser-based execution of C++   |
| Emscripten          | Compiling C++ into WebAssembly   |

**No frontend frameworks and no runtime dependencies.**

---

## Architecture

AlgoVision uses a hybrid architecture where C++ executes algorithms and JavaScript handles their visual representation.

```text
       USER INTERFACE
          (HTML/CSS)
              |
              v
       JavaScript Layer
       (js/)
              |
              v
        Engine Bridge
       (engine.js)
              |
              v
         WebAssembly
              |
              v
         C++ Engine
          (cpp/)
              |
              v
       Algorithm Execution
              |
              v
       Event Recording
              |
              v
       JSON Event Stream
              |
              v
       Visualization Player
              |
              v
        Animated Output
```

### How it works

1. The user selects an algorithm and provides input.
2. JavaScript passes the input to the WebAssembly engine.
3. The C++ algorithm executes and records visualization events.
4. Events are returned to JavaScript as structured data.
5. The visualization player replays the events step by step.
6. Users can move forward, backward, pause or adjust playback speed.

The event-based architecture makes backward playback possible without executing the algorithm again.

### Reusable Visualization System

Dynamic programming, greedy, AI and cryptography modules use reusable visualization panels.

To add another problem:

1. Implement its C++ function.
2. Register it in `cpp/common/problems.cpp`.
3. Add its description and input configuration in `js/problems.js`.

---

## Project Structure

```text
AlgoVision/
│
├── index.html
│
├── css/
│   └── styles.css
│
├── js/
│   ├── app.js
│   ├── data.js
│   ├── problems.js
│   ├── engine.js
│   ├── player.js
│   ├── ui.js
│   ├── pages.js
│   └── visualizers/
│       ├── array.js
│       ├── graph.js
│       └── problem.js
│
├── cpp/
│   ├── common/
│   ├── sorting/
│   ├── searching/
│   ├── graph/
│   ├── dp/
│   ├── greedy/
│   ├── ai/
│   ├── crypto/
│   ├── tests/
│   ├── algorithms.h
│   ├── problems.h
│   └── main.cpp
│
├── wasm/
│   ├── algovision.js
│   └── build.sh
│
├── tests/
│   └── e2e.py
│
├── docs/
│   └── screenshots/
│
├── Makefile
├── LICENSE
└── README.md
```

---

## Getting Started

### Prerequisites

- Python 3 installed (for the local development server).
- A modern web browser.
- Git (optional).

### 1. Clone the repository

```bash
git clone https://github.com/jainishfrrr/LearnAlgo.git
```

### 2. Enter the project directory

```bash
cd LearnAlgo
```

### 3. Start the local server

**Windows:**

```powershell
python -m http.server 8000
```

**Linux / macOS:**

```bash
python3 -m http.server 8000
```

### 4. Open in your browser

```text
http://localhost:8000
```

The compiled WebAssembly engine is already included in the repository. No separate compilation is required to run the application.

---

## Rebuilding the WebAssembly Engine

To modify the C++ algorithms and rebuild the engine, install the official Emscripten SDK.

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
```

Install and activate Emscripten:

```bash
./emsdk install latest
./emsdk activate latest
```

Activate the environment and return to the project directory.

**Windows:** Use `emsdk.bat` and `emsdk_env.bat` from the SDK directory.

Compile the engine:

```bash
./wasm/build.sh
```

The generated WebAssembly JavaScript loader is included in `wasm/algovision.js`.

---

## Testing

### C++ Unit Tests

Requires a compatible C++ compiler such as GCC or Clang.

```bash
make test
```

### Browser End-to-End Tests

Install Playwright:

```bash
pip install playwright
playwright install chromium
```

Run the browser tests:

```bash
python tests/e2e.py
```

The browser tests cover desktop, tablet and mobile viewport sizes.

---

## Deployment

AlgoVision is deployed using **GitHub Pages**.

**Live Website:**
[https://jainishfrrr.github.io/AlgoVision/](https://jainishfrrr.github.io/AlgoVision/)

To deploy your own version:

1. Push the project to a GitHub repository.
2. Open repository Settings.
3. Navigate to Pages.
4. Select `Deploy from a branch`.
5. Select `main` and `/ (root)`.
6. Save and wait for deployment.

---

## Future Improvements

- Side-by-side comparison of two algorithms.
- Generate visualization events on demand for larger inputs.
- Diagonal movement with a matching A\* heuristic.
- Shareable links that encode algorithm inputs.
- Continuous integration for automated testing.

---

## License

This project is licensed under the [MIT License](LICENSE).

---

## Developer

**Developed by Jainish**

Computer Engineering Student | Developer | Problem Solver

[GitHub Profile](https://github.com/jainishfrrr)

**AlgoVision — See Algorithms. Understand Intelligence.**
