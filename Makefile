CXX ?= g++
SRC = $(filter-out cpp/tests/%,$(wildcard cpp/*/*.cpp))

test:
	@mkdir -p build
	$(CXX) -std=c++17 -Wall -Wextra -Werror -O2 $(SRC) cpp/tests/test_algorithms.cpp -o build/tests
	./build/tests

wasm:
	./wasm/build.sh

serve:
	python3 -m http.server 8000

.PHONY: test wasm serve
