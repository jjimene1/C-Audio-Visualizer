#pragma once

#include <cstdint>
#include <span>
#include <stdexcept>

using Bytes2 = std::span<const std::uint8_t, 2>;
using Bytes4 = std::span<const std::uint8_t, 4>;

// 1. Assemble an unsigned 16-bit little-endian integer.
[[nodiscard]] inline std::uint16_t readU16LE(Bytes2 bytes)
{
    /*NOTE on converting method:
    Say we were combining 45 and 22, the result would be 4522
    arithmetically what we did was multiply 45 by 10^2 and we added 22,
    we do the same below by shifting the position of the bytes to where they should be in our new number!
    */ 

    //even though our bytes are uint 8 there is no need to cast thanks to automatic C++ type conversion

    std::uint16_t assemInt = bytes[1] << 8 | bytes[0]; //since LE take last value first (this is the largest) and the smallest value second
    return assemInt;
}

// 2. Assemble an unsigned 32-bit little-endian integer.
[[nodiscard]] inline std::uint32_t readU32LE(Bytes4 bytes)
{
    //same algorithm as above but applied to each value with it's own multiplier
    std::uint32_t assemInt = bytes[3] << 24 | bytes[2] << 16 | bytes[1] << 8 | bytes[0];
    return assemInt;
}

// 3. Decode a signed, two's-complement little-endian PCM16 sample.
// Map -32768 to -1.0f, zero to 0.0f, and +32767 to 32767/32768.
[[nodiscard]] inline float decodePCM16(Bytes2 bytes)
{
    //we use are existing function and cast it into the signed type, if it overflows it becomes a negative number like it's supposed to
    std::int16_t assembledValue = static_cast<std::int16_t> (readU16LE(bytes));
    
    //normalize
    float PCM16 = assembledValue / 32768.0f;
    return PCM16;
}
