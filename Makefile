# Red-Black Tree with DFS Timestamps
# Build, run, and test targets.

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra
SRCS     := rbtree.cpp

.PHONY: all run test clean

all: rbtree

# CLI application
rbtree: main.cpp $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ main.cpp $(SRCS)

run: rbtree
	./rbtree input.txt

# Automated invariant test harness (returns 0 on success)
test: tests/test_rbtree.cpp $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ tests/test_rbtree.cpp $(SRCS)
	./test

clean:
	rm -f rbtree rbtree.exe test *.o