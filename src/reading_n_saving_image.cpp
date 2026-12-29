#include "reading_n_saving_image.hpp"

#include "my_error_list.hpp"

#include <cstdint>
#include <fstream>
#include <limits>
#include <vector>

namespace {

constexpr std::uint16_t BMP_SIGNATURE = 0x4D42;
constexpr std::uint32_t BITMAP_INFO_HEADER_SIZE = 40;
constexpr std::uint16_t BITS_PER_PIXEL_24 = 24;

bool dimensions_are_valid(std::int32_t width, std::int32_t height)
{
    return width > 0 && height != 0 && height != std::numeric_limits<std::int32_t>::min();
}

} // namespace

int reading_image(const std::string &image_name, BitmapFileHeader &bmfh, BitmapInfoHeader &bmih,
                  PixelMatrix &pixel_colors)
{
    std::ifstream image(image_name, std::ios::binary);
    if (!image) {
        return EMPTY_IMAGE;
    }

    image.read(reinterpret_cast<char *>(&bmfh), sizeof(bmfh));
    image.read(reinterpret_cast<char *>(&bmih), sizeof(bmih));
    if (!image) {
        return WRONG_IMAGE_FORMAT;
    }

    const std::int32_t signed_width = static_cast<std::int32_t>(bmih.width);
    const std::int32_t signed_height = static_cast<std::int32_t>(bmih.height);
    if (bmfh.signature != BMP_SIGNATURE || bmih.headerSize < BITMAP_INFO_HEADER_SIZE ||
        bmih.planes != 1 || bmih.bitsPerPixel != BITS_PER_PIXEL_24 || bmih.compression != 0 ||
        !dimensions_are_valid(signed_width, signed_height) ||
        bmfh.pixelArrOffset < sizeof(BitmapFileHeader) + BITMAP_INFO_HEADER_SIZE) {
        return WRONG_IMAGE_FORMAT;
    }

    const bool top_down = signed_height < 0;
    const std::uint32_t width = static_cast<std::uint32_t>(signed_width);
    const std::uint32_t height = static_cast<std::uint32_t>(top_down ? -signed_height : signed_height);

    const std::uint64_t raw_row_size = static_cast<std::uint64_t>(width) * sizeof(Rgb);
    const std::uint64_t padding = (4 - (raw_row_size % 4)) % 4;
    const std::uint64_t total_pixel_bytes = (raw_row_size + padding) * height;
    if (width > static_cast<std::uint32_t>(std::numeric_limits<int>::max()) ||
        height > static_cast<std::uint32_t>(std::numeric_limits<int>::max()) ||
        total_pixel_bytes > std::numeric_limits<std::uint32_t>::max()) {
        return WRONG_IMAGE_FORMAT;
    }

    image.seekg(static_cast<std::streamoff>(bmfh.pixelArrOffset), std::ios::beg);
    if (!image) {
        return WRONG_IMAGE_FORMAT;
    }

    pixel_colors.assign(height, std::vector<Rgb>(width));
    for (std::uint32_t disk_y = 0; disk_y < height; ++disk_y) {
        const std::uint32_t memory_y = top_down ? disk_y : height - 1 - disk_y;
        image.read(reinterpret_cast<char *>(pixel_colors[memory_y].data()),
                   static_cast<std::streamsize>(raw_row_size));
        if (!image) {
            pixel_colors.clear();
            return WRONG_IMAGE_FORMAT;
        }
        image.ignore(static_cast<std::streamsize>(padding));
        if (!image) {
            pixel_colors.clear();
            return WRONG_IMAGE_FORMAT;
        }
    }

    return 0;
}

int saving_image(const std::string &image_name, BitmapFileHeader &bmfh, BitmapInfoHeader &bmih,
                 PixelMatrix &pixel_colors)
{
    if (pixel_colors.empty() || pixel_colors.front().empty()) {
        return FAILED_IMAGE_SAVE;
    }

    const std::size_t width = pixel_colors.front().size();
    const std::size_t height = pixel_colors.size();
    for (const auto &row : pixel_colors) {
        if (row.size() != width) {
            return FAILED_IMAGE_SAVE;
        }
    }

    if (width > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()) ||
        height > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())) {
        return FAILED_IMAGE_SAVE;
    }

    const bool top_down = static_cast<std::int32_t>(bmih.height) < 0;
    bmih.width = static_cast<std::uint32_t>(width);
    const auto signed_height = static_cast<std::int32_t>(height) * (top_down ? -1 : 1);
    bmih.height = static_cast<std::uint32_t>(signed_height);
    bmih.headerSize = BITMAP_INFO_HEADER_SIZE;
    bmih.planes = 1;
    bmih.bitsPerPixel = BITS_PER_PIXEL_24;
    bmih.compression = 0;

    const std::uint64_t raw_row_size = width * sizeof(Rgb);
    const std::uint64_t padding = (4 - (raw_row_size % 4)) % 4;
    const std::uint64_t image_size = (raw_row_size + padding) * height;
    const std::uint64_t pixel_offset = bmfh.pixelArrOffset >= sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader)
        ? bmfh.pixelArrOffset
        : sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader);
    const std::uint64_t file_size = pixel_offset + image_size;

    if (image_size > std::numeric_limits<std::uint32_t>::max() ||
        file_size > std::numeric_limits<std::uint32_t>::max()) {
        return FAILED_IMAGE_SAVE;
    }

    bmih.imageSize = static_cast<std::uint32_t>(image_size);
    bmfh.signature = BMP_SIGNATURE;
    bmfh.pixelArrOffset = static_cast<std::uint32_t>(pixel_offset);
    bmfh.fileSize = static_cast<std::uint32_t>(file_size);

    std::ofstream image(image_name, std::ios::binary | std::ios::trunc);
    if (!image) {
        return FAILED_IMAGE_SAVE;
    }

    image.write(reinterpret_cast<const char *>(&bmfh), sizeof(bmfh));
    image.write(reinterpret_cast<const char *>(&bmih), sizeof(bmih));
    if (!image) {
        return FAILED_IMAGE_SAVE;
    }

    const std::uint64_t header_bytes = sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader);
    if (pixel_offset > header_bytes) {
        std::vector<char> extra_header(static_cast<std::size_t>(pixel_offset - header_bytes), 0);
        image.write(extra_header.data(), static_cast<std::streamsize>(extra_header.size()));
    }

    const char pad[3] = {0, 0, 0};
    for (std::size_t disk_y = 0; disk_y < height; ++disk_y) {
        const std::size_t memory_y = top_down ? disk_y : height - 1 - disk_y;
        image.write(reinterpret_cast<const char *>(pixel_colors[memory_y].data()),
                    static_cast<std::streamsize>(raw_row_size));
        image.write(pad, static_cast<std::streamsize>(padding));
        if (!image) {
            return FAILED_IMAGE_SAVE;
        }
    }

    return 0;
}
