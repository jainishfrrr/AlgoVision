#!/usr/bin/env bash
# Compiles the C++ engine to wasm/algovision.js (WebAssembly embedded in one file,
# so the site also works when index.html is opened straight from disk).
set -euo pipefail
cd "$(dirname "$0")/.."
emcc -std=c++17 -O2 -fexceptions cpp/main.cpp \
  cpp/{common,sorting,searching,graph,dp,greedy,ai,crypto}/*.cpp -o wasm/algovision.js \
  -s SINGLE_FILE=1 -s MODULARIZE=1 -s EXPORT_NAME=createAlgoVision \
  -s ENVIRONMENT=web,node -s ALLOW_MEMORY_GROWTH=1 -s INITIAL_MEMORY=33554432 \
  -s EXPORTED_RUNTIME_METHODS=cwrap
echo "Built wasm/algovision.js"
