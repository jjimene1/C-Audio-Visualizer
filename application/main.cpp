#include "audio/analysis/peak.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

int main()
{
    using namespace std::chrono_literals;
    constexpr int width = 40;
    std::array<float, 256> block{};

    // A silent test signal with a changing amplitude.
    for (int frame = 0; frame < 120; ++frame) {
        const float amplitude = 0.5f - 0.5f * std::cos(frame * 0.16f);
        for (std::size_t i = 0; i < block.size(); ++i) {
            block[i] = amplitude * std::sin(static_cast<float>(i) * 0.1f);
        }

        const float level = std::clamp(peak(block), 0.0f, 1.0f);
        const int filled = static_cast<int>(std::round(level * width));
        std::cout << "\rPeak [" << std::string(filled, '#')
                  << std::string(width - filled, ' ') << "]" << std::flush;
        std::this_thread::sleep_for(33ms);
    }
    std::cout << '\n';
}
