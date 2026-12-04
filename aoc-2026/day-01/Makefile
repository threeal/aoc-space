.PHONY: test

%: %.cpp
	@clang++ -std=c++20 $< -o $@

test: puzzle-1
	@echo "Testing Day 1: Dusty Shed..."
	@cat input.txt | ./puzzle-1
