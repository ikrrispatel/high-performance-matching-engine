CXX ?= c++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -Wpedantic -Wconversion -Wshadow
BUILD := build

all: $(BUILD)/engine_tests $(BUILD)/engine_demo $(BUILD)/bench

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/order_book.o: src/order_book.cpp include/matching/order_book.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -Iinclude -c $< -o $@

$(BUILD)/engine_tests: $(BUILD)/order_book.o tests/test_order_book.cpp
	$(CXX) $(CXXFLAGS) -Iinclude $^ -o $@

$(BUILD)/engine_demo: $(BUILD)/order_book.o src/main.cpp
	$(CXX) $(CXXFLAGS) -Iinclude $^ -o $@

$(BUILD)/bench: $(BUILD)/order_book.o benchmarks/bench.cpp
	$(CXX) $(CXXFLAGS) -Iinclude $^ -o $@

test: $(BUILD)/engine_tests
	./$(BUILD)/engine_tests

benchmark: $(BUILD)/bench
	./$(BUILD)/bench

clean:
	rm -rf $(BUILD)

.PHONY: all test benchmark clean

