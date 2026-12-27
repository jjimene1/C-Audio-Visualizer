#include "../../audio/analysis/peak.hpp"

#include <initializer_list>
#include <iostream>

int main()
{
    int failures = 0;
    auto check = [&](const char* name, std::initializer_list<float> input, float expected) {
        const float actual = peak(input);
        if (actual == expected) {
            std::cout << "PASS " << name << '\n';
        } else {
            ++failures;
            std::cout << "FAIL " << name << " expected " << expected
                      << ", got " << actual << '\n';
        }
    };
    check("empty", {}, 0.0f);
    check("silence", {0.0f, 0.0f}, 0.0f);
    check("single negative", {-0.5f}, 0.5f);
    check("positive peak", {0.25f, 0.75f, -0.5f}, 0.75f);
    check("negative peak", {-0.9f, 0.2f, 0.4f}, 0.9f);
    check("last sample", {0.1f, -0.2f, 1.0f}, 1.0f);
    return failures != 0;
}
