#pragma once

#include <cstdint>

#pragma pack(push, 1)

struct BitmapFileHeader {
    std::uint16_t signature = 0;
    std::uint32_t fileSize = 0;
    std::uint16_t reserved1 = 0;
    std::uint16_t reserved2 = 0;
    std::uint32_t pixelArrOffset = 0;
};

struct BitmapInfoHeader {
    std::uint32_t headerSize = 40;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::uint16_t planes = 1;
    std::uint16_t bitsPerPixel = 24;
    std::uint32_t compression = 0;
    std::uint32_t imageSize = 0;
    std::uint32_t xPixelsPerMeter = 0;
    std::uint32_t yPixelsPerMeter = 0;
    std::uint32_t colorsInColorTable = 0;
    std::uint32_t importantColorCount = 0;
};

// The member order follows the byte order used by a 24-bit BMP file (B, G, R).
// Processing code accesses the channels by their names, not by their storage order.
struct Rgb {
    std::uint8_t b = 0;
    std::uint8_t g = 0;
    std::uint8_t r = 0;
};

#pragma pack(pop)
