#include "help_n_info.hpp"

#include <iomanip>
#include <iostream>

namespace {
constexpr int INFO_WIDTH = 34;
}

void print_help()
{
    std::cout
        << "BMP Image Processor — C++17 command-line utility\n\n"
        << "Usage:\n"
        << "  ./bmp-image-processor [operation] [operation options] [input.bmp]\n\n"
        << "General options:\n"
        << "  -h, --help                         Show this help message\n"
        << "  -I, --info                         Display BMP image information\n"
        << "  -i, --input FILE                   Input BMP file (or last positional argument)\n"
        << "  -o, --output FILE                  Output BMP file (default: out.bmp)\n\n"
        << "Basic operations:\n"
        << "  -v, --inverse                      Invert colors in a rectangle\n"
        << "  -g, --gray                         Convert a rectangle to grayscale\n"
        << "      --left_up X.Y                  Top-left rectangle coordinate\n"
        << "      --right_down X.Y               Bottom-right rectangle coordinate\n"
        << "  -r, --resize                       Resize by adding/removing margins\n"
        << "      --left N                       Pixels added/removed on the left\n"
        << "      --right N                      Pixels added/removed on the right\n"
        << "      --above N                      Pixels added/removed at the top\n"
        << "      --below N                      Pixels added/removed at the bottom\n"
        << "  -l, --line                         Draw a line using Bresenham's algorithm\n"
        << "      --start X.Y                    Line start coordinate\n"
        << "      --end X.Y                      Line end coordinate\n"
        << "  -T, --thickness N                  Line thickness (positive integer)\n"
        << "  -C, --color R.G.B                  RGB color for the selected operation\n\n"
        << "Geometric operations:\n"
        << "      --paving                       Tile the image using a selected rectangle\n"
        << "      --outside_rect                 Fill everything outside a rectangle\n"
        << "      --diag_mirror                  Mirror a square region across its diagonal\n"
        << "      --rhombus                      Draw a rhombus touching the image side midpoints\n"
        << "      --square_rhombus               Draw a filled square rhombus\n"
        << "      --upper_vertex X.Y             Upper vertex for --square_rhombus\n"
        << "      --fill_color R.G.B             Fill color for --square_rhombus\n"
        << "      --frame                        Add a border on all four sides\n"
        << "      --size N                       Size for frame/filter/shape operations\n"
        << "      --shift                        Apply a cyclic image shift\n"
        << "      --step N                       Shift amount (may be negative)\n"
        << "      --axis x|y|xy                  Shift axis; concat accepts x or y\n\n"
        << "Image combination and resolution:\n"
        << "      --concat                       Interleave pixels from two images\n"
        << "      --input_second FILE            Second image for --concat\n"
        << "      --compress                     Downsample by averaging blocks\n"
        << "      --num N                        Block size for --compress (N > 1)\n\n"
        << "Color operations and filters:\n"
        << "      --blur                         Apply an averaging blur\n"
        << "      --circle_pixel                 Outline pixels matching --color\n"
        << "      --circle_color R.G.B           Outline color for --circle_pixel\n"
        << "      --contrast                     Apply new = alpha * old + beta\n"
        << "      --alpha VALUE                  Positive contrast multiplier\n"
        << "      --beta N                       Contrast offset\n"
        << "      --gamma                        Apply gamma correction\n"
        << "      --value VALUE                  Positive gamma coefficient\n"
        << "      --hsv                          Convert RGB channels to the coursework HSV layout\n"
        << "      --bitwise_threshold            Apply bitwise channel operation and thresholds\n"
        << "      --op and|xor                   Bitwise operation\n"
        << "      --threshold_red N              Red-channel threshold\n"
        << "      --threshold_green N            Green-channel threshold\n"
        << "      --threshold_blue N             Blue-channel threshold\n"
        << "      --binarization                 Convert pixels to black or white\n"
        << "      --threshold N                  Sum-of-channels threshold (1..765)\n\n"
        << "Formats and notes:\n"
        << "  Coordinates: X.Y; colors: R.G.B; channel values: 0..255.\n"
        << "  Supported files: uncompressed 24-bit BMP (BI_RGB).\n"
        << "  One image operation can be selected per run.\n\n"
        << "Examples:\n"
        << "  ./bmp-image-processor --inverse --left_up 20.20 --right_down 180.140 -i input.bmp\n"
        << "  ./bmp-image-processor --blur --size 5 input.bmp -o blurred.bmp\n"
        << "  ./bmp-image-processor --concat --input_second second.bmp --axis x --color 0.0.0 first.bmp\n"
        << "  ./bmp-image-processor --shift --step -12 --axis xy input.bmp\n";
}

void print_info(const BitmapFileHeader &bmfh, const BitmapInfoHeader &bmih)
{
    std::cout << "BMP Image Info:\n";
    std::cout << std::left << std::setw(INFO_WIDTH) << "Signature:" << "0x"
              << std::hex << std::uppercase << bmfh.signature << std::nouppercase << std::dec << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "File size (bytes):" << bmfh.fileSize << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Pixel array offset:" << bmfh.pixelArrOffset << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Header size:" << bmih.headerSize << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Width (pixels):" << bmih.width << '\n';
    const auto signed_height = static_cast<std::int32_t>(bmih.height);
    const auto displayed_height = signed_height < 0 ? -signed_height : signed_height;
    std::cout << std::left << std::setw(INFO_WIDTH) << "Height (pixels):" << displayed_height << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Orientation:"
              << (signed_height < 0 ? "top-down" : "bottom-up") << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Planes:" << bmih.planes << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Bits per pixel:" << bmih.bitsPerPixel << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Compression:" << bmih.compression << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Image size (bytes):" << bmih.imageSize << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "X pixels per meter:" << bmih.xPixelsPerMeter << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Y pixels per meter:" << bmih.yPixelsPerMeter << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Colors in color table:" << bmih.colorsInColorTable << '\n';
    std::cout << std::left << std::setw(INFO_WIDTH) << "Important color count:" << bmih.importantColorCount << '\n';
}
