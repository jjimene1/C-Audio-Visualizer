#pragma once

#include <cmath>
#include <span>

// Return the largest absolute sample value, or 0 for an empty block.
[[nodiscard]] inline float peak(std::span<const float> samples)
{
    float maxValue = 0.0f;
    //iterating using modern C++ 
    for (const auto sample : samples){
        const float magnitude = std::abs(sample); //we apply const keyword when we have variables which should not be modified after we initialize them
        maxValue = std::max(maxValue, magnitude); //compare the sample and the max value and take the highest value
    }

    return maxValue;
}
