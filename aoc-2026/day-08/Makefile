.PHONY: test

%: %.cpp
	@clang++ -std=c++20 $< -o $@

test: puzzle-1
	@echo "Testing Day 8: Word Pass..."
	@cat input.txt | ./puzzle-1
