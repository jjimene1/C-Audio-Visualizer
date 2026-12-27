CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g

.PHONY: run test
run: meter
	./meter

test: tests
	./tests

meter: main.cpp peak.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o $@

tests: tests.cpp peak.hpp
	$(CXX) $(CXXFLAGS) tests.cpp -o $@
