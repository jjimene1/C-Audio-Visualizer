CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g

.PHONY: test
test: check
	./check

check: check.cpp decode.hpp ../peak.hpp
	$(CXX) $(CXXFLAGS) check.cpp -o check
