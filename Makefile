CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror

.PHONY: all test clean

all: paging_sim test_paging

paging_sim: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o paging_sim

test_paging: tests/test_paging.cpp main.cpp
	$(CXX) $(CXXFLAGS) tests/test_paging.cpp -o test_paging

test: test_paging
	./test_paging

clean:
	rm -f paging_sim test_paging
