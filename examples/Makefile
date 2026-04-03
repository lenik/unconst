# Makefile for unconst examples
# Copyright (C) 2026 Lenik <unconst@bodz.net>
# Licensed under AGPL-3.0-or-later with anti-AI clause

CXX ?= g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I../include

EXAMPLES = basic_example cache_example

.PHONY: all clean

all: $(EXAMPLES)

basic_example: basic_example.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

cache_example: cache_example.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< -pthread

clean:
	rm -f $(EXAMPLES) *.o
