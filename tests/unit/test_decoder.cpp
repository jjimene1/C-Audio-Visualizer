#include "../../audio/analysis/peak.hpp"
#include "../../audio/decoder/decode.hpp"

#include <array>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string_view>

namespace {
int failures = 0;
int checks = 0;

template<class T>
void expect(std::string_view label, T actual, T expected)
{
    ++checks;
    if (actual == expected) {
        std::cout << "  PASS  " << label << '\n';
    } else {
        ++failures;
        std::cout << "  FAIL  " << label << "  expected " << expected
                  << ", got " << actual << '\n';
    }
}

using Pair = std::array<std::uint8_t, 2>;
using Quad = std::array<std::uint8_t, 4>;

void words()
{
    expect<unsigned>("00 00", readU16LE(Pair{0, 0}), 0);
    expect<unsigned>("34 12", readU16LE(Pair{0x34, 0x12}), 0x1234);
    expect<unsigned>("00 80", readU16LE(Pair{0, 0x80}), 32768);
    expect<unsigned>("FF FF", readU16LE(Pair{0xff, 0xff}), 65535);
}

void doubleWords()
{
    expect("78 56 34 12", readU32LE(Quad{0x78, 0x56, 0x34, 0x12}), 0x12345678u);
    expect("44 AC 00 00", readU32LE(Quad{0x44, 0xac, 0, 0}), 44100u);
    expect("00 00 00 80", readU32LE(Quad{0, 0, 0, 0x80}), 0x80000000u);
    expect("FF FF FF FF", readU32LE(Quad{0xff, 0xff, 0xff, 0xff}), 0xffffffffu);
}

void samples()
{
    // These multiples of 1/32768 are exactly representable in binary float.
    expect("00 00", decodePCM16(Pair{0, 0}), 0.0f);
    expect("00 40", decodePCM16(Pair{0, 0x40}), 0.5f);
    expect("00 C0", decodePCM16(Pair{0, 0xc0}), -0.5f);
    expect("FF FF", decodePCM16(Pair{0xff, 0xff}), -1.0f / 32768);
    expect("00 80", decodePCM16(Pair{0, 0x80}), -1.0f);
    expect("FF 7F", decodePCM16(Pair{0xff, 0x7f}), 32767.0f / 32768);
}

void fixture()
{
    // Fixed offsets are specific to this test file. Other WAVs can have extra chunks.
    std::ifstream file("../../fixtures/stereo.wav", std::ios::binary);
    std::array<std::uint8_t, 76> buffer{};
    if (!file.read(reinterpret_cast<char*>(buffer.data()), buffer.size()))
        throw std::runtime_error("Cannot read all 76 bytes of stereo.wav");

    const std::span bytes{buffer};
    expect<unsigned>("channels", readU16LE(bytes.subspan<22, 2>()), 2);
    expect("sample rate (Hz)", readU32LE(bytes.subspan<24, 4>()), 48000u);
    expect<unsigned>("bits per sample", readU16LE(bytes.subspan<34, 2>()), 16);
    expect("audio data (bytes)", readU32LE(bytes.subspan<40, 4>()), 32u);

    std::array<float, 8> left{}, right{};
    for (std::size_t i = 0; i < left.size(); ++i) {
        const auto frame = bytes.subspan(44 + 4 * i, 4);
        left[i] = decodePCM16(frame.first<2>());
        right[i] = decodePCM16(frame.last<2>());
    }
    expect("left peak", peak(left), 0.75f);
    expect("right peak", peak(right), 0.5f);
}

void run(std::string_view title, void (*exercise)())
{
    std::cout << '\n' << title << '\n';
    try {
        exercise();
    } catch (const std::exception& error) {
        ++failures;
        std::cout << "  BLOCKED  " << error.what() << '\n';
    }
}
} // namespace

int main()
{
    std::cout << std::setprecision(9);
    run("1. Unsigned 16-bit", words);
    run("2. Unsigned 32-bit", doubleWords);
    run("3. Signed PCM16 to float", samples);
    run("4. Stereo WAV through your peak() function", fixture);
    if (failures != 0) {
        std::cout << "\nFix the first failing or blocked section and run again.\n";
        return 1;
    }
    std::cout << "\nAll " << checks << " checks passed.\n";
}
