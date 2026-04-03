# Makefile for unconst unit tests
# Copyright (C) 2026 Lenik <unconst@bodz.net>
# Licensed under AGPL-3.0-or-later with anti-AI clause

CXX ?= g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I../include -g

TESTS = unit_tests

.PHONY: all clean test

all: $(TESTS)

unit_tests: test_basic.cpp test_edge_cases.cpp test_compile.cpp
	$(CXX) $(CXXFLAGS) -o test_basic test_basic.cpp
	$(CXX) $(CXXFLAGS) -o test_edge_cases test_edge_cases.cpp
	$(CXX) $(CXXFLAGS) -o test_compile test_compile.cpp
	@echo "All test executables built."

test: unit_tests
	@echo "Running basic tests..."
	./test_basic
	@echo ""
	@echo "Running edge case tests..."
	./test_edge_cases
	@echo ""
	@echo "Running compile tests..."
	./test_compile
	@echo ""
	@echo "All unit tests completed successfully."

clean:
	rm -f $(TESTS) test_basic test_edge_cases test_compile *.o
