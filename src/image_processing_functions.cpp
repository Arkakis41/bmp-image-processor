#include "image_processing_functions.hpp"

#include "my_error_list.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <utility>

namespace {

constexpr int RGB_VALUE_RANGE = 255;
constexpr double RED_MULTIPLIER = 0.299;
constexpr double GREEN_MULTIPLIER = 0.587;
constexpr double BLUE_MULTIPLIER = 0.114;

bool is_rectangular(const PixelMatrix &pixels)
{
    if (pixels.empty()) {
        return false;
    }

    const std::size_t width = pixels.front().size();
    if (width == 0) {
        return false;
    }

    return std::all_of(pixels.begin(), pixels.end(), [width](const auto &row) {
        return row.size() == width;
    });
}

void clip_rectangle(const PixelMatrix &pixels, int &x_left, int &y_up, int &x_right, int &y_down)
{
    const int height = static_cast<int>(pixels.size());
    const int width = static_cast<int>(pixels.front().size());

    x_left = std::clamp(x_left, 0, width);
    y_up = std::clamp(y_up, 0, height);
    x_right = std::clamp(x_right, 0, width);
    y_down = std::clamp(y_down, 0, height);
}

int mirror_coordinate(long long coordinate, int limit)
{
    if (limit <= 1) {
        return 0;
    }

    const long long period = 2LL * (limit - 1);
    long long folded = coordinate % period;
    if (folded < 0) {
        folded += period;
    }

    return static_cast<int>(folded < limit ? folded : period - folded);
}

int positive_modulo(long long value, int modulus)
{
    const long long remainder = value % modulus;
    return static_cast<int>(remainder < 0 ? remainder + modulus : remainder);
}

void paint_horizontal_segment(PixelMatrix &pixels, int y, int x_left, int x_right,
                              std::uint8_t red, std::uint8_t green, std::uint8_t blue)
{
    const int height = static_cast<int>(pixels.size());
    const int width = static_cast<int>(pixels.front().size());

    if (y < 0 || y >= height) {
        return;
    }

    x_left = std::max(0, x_left);
    x_right = std::min(width - 1, x_right);
    if (x_left > x_right) {
        return;
    }

    for (int x = x_left; x <= x_right; ++x) {
        pixels[y][x] = {blue, green, red};
    }
}

} // namespace

int color_inversion(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    clip_rectangle(pixel_colors, x_left, y_up, x_right, y_down);
    if (x_left >= x_right || y_up >= y_down) {
        return 0;
    }

    for (int y = y_up; y < y_down; ++y) {
        for (int x = x_left; x < x_right; ++x) {
            Rgb &pixel = pixel_colors[y][x];
            pixel.r = static_cast<std::uint8_t>(RGB_VALUE_RANGE - pixel.r);
            pixel.g = static_cast<std::uint8_t>(RGB_VALUE_RANGE - pixel.g);
            pixel.b = static_cast<std::uint8_t>(RGB_VALUE_RANGE - pixel.b);
        }
    }

    return 0;
}

int convert_to_gray(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    clip_rectangle(pixel_colors, x_left, y_up, x_right, y_down);
    if (x_left >= x_right || y_up >= y_down) {
        return 0;
    }

    for (int y = y_up; y < y_down; ++y) {
        for (int x = x_left; x < x_right; ++x) {
            Rgb &pixel = pixel_colors[y][x];
            const auto gray = static_cast<std::uint8_t>(
                RED_MULTIPLIER * pixel.r + GREEN_MULTIPLIER * pixel.g + BLUE_MULTIPLIER * pixel.b + 0.5);
            pixel.r = gray;
            pixel.g = gray;
            pixel.b = gray;
        }
    }

    return 0;
}

int resize_an_image(PixelMatrix &pixel_colors, int left_shift, int up_shift, int right_shift,
                    int down_shift, std::uint8_t red_value, std::uint8_t green_value,
                    std::uint8_t blue_value)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    const int old_height = static_cast<int>(pixel_colors.size());
    const int old_width = static_cast<int>(pixel_colors.front().size());
    const long long new_width_64 = static_cast<long long>(old_width) + left_shift + right_shift;
    const long long new_height_64 = static_cast<long long>(old_height) + up_shift + down_shift;

    if (new_width_64 <= 0 || new_height_64 <= 0 ||
        new_width_64 > std::numeric_limits<int>::max() ||
        new_height_64 > std::numeric_limits<int>::max()) {
        return INCORRECT_COORDINATES_PASSED;
    }

    const int new_width = static_cast<int>(new_width_64);
    const int new_height = static_cast<int>(new_height_64);
    PixelMatrix result(new_height, std::vector<Rgb>(new_width, {blue_value, green_value, red_value}));

    for (int old_y = 0; old_y < old_height; ++old_y) {
        const long long new_y = static_cast<long long>(old_y) + up_shift;
        if (new_y < 0 || new_y >= new_height) {
            continue;
        }

        for (int old_x = 0; old_x < old_width; ++old_x) {
            const long long new_x = static_cast<long long>(old_x) + left_shift;
            if (new_x < 0 || new_x >= new_width) {
                continue;
            }

            result[static_cast<std::size_t>(new_y)][static_cast<std::size_t>(new_x)] =
                pixel_colors[old_y][old_x];
        }
    }

    pixel_colors = std::move(result);
    return 0;
}

int draw_line(PixelMatrix &pixel_colors, int x_start, int y_start, int x_end, int y_end,
              std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value,
              int thickness)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (thickness <= 0) {
        return INCORRECT_THICKNESS_PASSED;
    }

    const int image_height = static_cast<int>(pixel_colors.size());
    const int image_width = static_cast<int>(pixel_colors.front().size());
    const bool steep = std::abs(y_end - y_start) > std::abs(x_end - x_start);

    if (steep) {
        std::swap(x_start, y_start);
        std::swap(x_end, y_end);
    }
    if (x_start > x_end) {
        std::swap(x_start, x_end);
        std::swap(y_start, y_end);
    }

    const int delta_x = x_end - x_start;
    const int delta_y = std::abs(y_end - y_start);
    int error_value = delta_x / 2;
    const int y_direction = (y_start < y_end) ? 1 : -1;
    int current_y = y_start;
    const int radius = thickness / 2;

    for (int current_x = x_start; current_x <= x_end; ++current_x) {
        const int pixel_x = steep ? current_y : current_x;
        const int pixel_y = steep ? current_x : current_y;

        for (int offset_y = -radius; offset_y <= radius; ++offset_y) {
            for (int offset_x = -radius; offset_x <= radius; ++offset_x) {
                const int final_x = pixel_x + offset_x;
                const int final_y = pixel_y + offset_y;
                if (final_x >= 0 && final_x < image_width && final_y >= 0 && final_y < image_height) {
                    pixel_colors[final_y][final_x] = {blue_value, green_value, red_value};
                }
            }
        }

        error_value -= delta_y;
        if (error_value < 0) {
            current_y += y_direction;
            error_value += delta_x;
        }
    }

    return 0;
}

int bitwise_threshold(PixelMatrix &pixel_colors, const std::string &op,
                      int threshold_red, int threshold_green, int threshold_blue)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (op != "and" && op != "xor") {
        return INCORRECT_VALUE_PASSED;
    }

    for (auto &row : pixel_colors) {
        for (Rgb &pixel : row) {
            const std::uint8_t value = (op == "and")
                ? static_cast<std::uint8_t>(pixel.r & pixel.g & pixel.b)
                : static_cast<std::uint8_t>(pixel.r ^ pixel.g ^ pixel.b);

            pixel.r = value > threshold_red ? value : 0;
            pixel.g = value > threshold_green ? value : 0;
            pixel.b = value > threshold_blue ? value : 0;
        }
    }

    return 0;
}

int blur(PixelMatrix &pixel_colors, int window_size)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (window_size <= 0) {
        return INCORRECT_VALUE_PASSED;
    }
    if (window_size % 2 == 0) {
        ++window_size;
    }

    const int height = static_cast<int>(pixel_colors.size());
    const int width = static_cast<int>(pixel_colors.front().size());
    const int radius = window_size / 2;
    const std::int64_t sample_count = static_cast<std::int64_t>(window_size) * window_size;
    PixelMatrix result(height, std::vector<Rgb>(width));

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            std::int64_t sum_red = 0;
            std::int64_t sum_green = 0;
            std::int64_t sum_blue = 0;

            for (int offset_y = -radius; offset_y <= radius; ++offset_y) {
                const int source_y = mirror_coordinate(static_cast<long long>(y) + offset_y, height);
                for (int offset_x = -radius; offset_x <= radius; ++offset_x) {
                    const int source_x = mirror_coordinate(static_cast<long long>(x) + offset_x, width);
                    const Rgb &pixel = pixel_colors[source_y][source_x];
                    sum_red += pixel.r;
                    sum_green += pixel.g;
                    sum_blue += pixel.b;
                }
            }

            const auto rounded_average = [sample_count](std::int64_t sum) {
                return static_cast<std::uint8_t>((sum + sample_count / 2) / sample_count);
            };
            result[y][x] = {rounded_average(sum_blue), rounded_average(sum_green),
                            rounded_average(sum_red)};
        }
    }

    pixel_colors = std::move(result);
    return 0;
}

int circle_pixel(PixelMatrix &pixel_colors,
                 std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value,
                 std::uint8_t circle_red, std::uint8_t circle_green, std::uint8_t circle_blue,
                 int thickness)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (thickness <= 0) {
        return INCORRECT_THICKNESS_PASSED;
    }

    const PixelMatrix source = pixel_colors;
    PixelMatrix result = pixel_colors;
    const int height = static_cast<int>(source.size());
    const int width = static_cast<int>(source.front().size());
    const int radius = thickness;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const Rgb &center = source[y][x];
            if (center.r != red_value || center.g != green_value || center.b != blue_value) {
                continue;
            }

            const int y_begin = std::max(0, y - radius);
            const int y_end = std::min(height - 1, y + radius);
            const int x_begin = std::max(0, x - radius);
            const int x_end = std::min(width - 1, x + radius);

            for (int neighbor_y = y_begin; neighbor_y <= y_end; ++neighbor_y) {
                for (int neighbor_x = x_begin; neighbor_x <= x_end; ++neighbor_x) {
                    const Rgb &neighbor = source[neighbor_y][neighbor_x];
                    if (neighbor.r == red_value && neighbor.g == green_value && neighbor.b == blue_value) {
                        continue;
                    }
                    result[neighbor_y][neighbor_x] = {circle_blue, circle_green, circle_red};
                }
            }
        }
    }

    pixel_colors = std::move(result);
    return 0;
}

int compress(PixelMatrix &pixel_colors, int block_size)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (block_size <= 1) {
        return INCORRECT_VALUE_PASSED;
    }

    const int old_height = static_cast<int>(pixel_colors.size());
    const int old_width = static_cast<int>(pixel_colors.front().size());
    const int new_height = old_height / block_size;
    const int new_width = old_width / block_size;
    if (new_height == 0 || new_width == 0) {
        return INCORRECT_VALUE_PASSED;
    }

    PixelMatrix result(new_height, std::vector<Rgb>(new_width));
    const std::int64_t block_area = static_cast<std::int64_t>(block_size) * block_size;

    for (int block_y = 0; block_y < new_height; ++block_y) {
        for (int block_x = 0; block_x < new_width; ++block_x) {
            std::int64_t sum_red = 0;
            std::int64_t sum_green = 0;
            std::int64_t sum_blue = 0;

            for (int offset_y = 0; offset_y < block_size; ++offset_y) {
                for (int offset_x = 0; offset_x < block_size; ++offset_x) {
                    const Rgb &pixel = pixel_colors[block_y * block_size + offset_y]
                                                   [block_x * block_size + offset_x];
                    sum_red += pixel.r;
                    sum_green += pixel.g;
                    sum_blue += pixel.b;
                }
            }

            result[block_y][block_x] = {
                static_cast<std::uint8_t>(sum_blue / block_area),
                static_cast<std::uint8_t>(sum_green / block_area),
                static_cast<std::uint8_t>(sum_red / block_area)
            };
        }
    }

    pixel_colors = std::move(result);
    return 0;
}

int concat(PixelMatrix &pixel_colors_a, const PixelMatrix &pixel_colors_b,
           std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value,
           const std::string &axis)
{
    if (!is_rectangular(pixel_colors_a) || !is_rectangular(pixel_colors_b)) {
        return EMPTY_IMAGE;
    }
    if (axis != "x" && axis != "y") {
        return INCORRECT_AXIS_PASSED;
    }

    const int height_a = static_cast<int>(pixel_colors_a.size());
    const int width_a = static_cast<int>(pixel_colors_a.front().size());
    const int height_b = static_cast<int>(pixel_colors_b.size());
    const int width_b = static_cast<int>(pixel_colors_b.front().size());
    const Rgb fill{blue_value, green_value, red_value};

    if (axis == "x") {
        const int new_height = std::max(height_a, height_b);
        const int max_width = std::max(width_a, width_b);
        if (max_width > std::numeric_limits<int>::max() / 2) {
            return INCORRECT_VALUE_PASSED;
        }
        PixelMatrix result(new_height, std::vector<Rgb>(2 * max_width, fill));

        for (int y = 0; y < new_height; ++y) {
            for (int x = 0; x < 2 * max_width; ++x) {
                const int source_x = x / 2;
                if (x % 2 == 0) {
                    if (y < height_a && source_x < width_a) {
                        result[y][x] = pixel_colors_a[y][source_x];
                    }
                } else if (y < height_b && source_x < width_b) {
                    result[y][x] = pixel_colors_b[y][source_x];
                }
            }
        }

        pixel_colors_a = std::move(result);
        return 0;
    }

    const int new_width = std::max(width_a, width_b);
    const int max_height = std::max(height_a, height_b);
    if (max_height > std::numeric_limits<int>::max() / 2) {
        return INCORRECT_VALUE_PASSED;
    }
    PixelMatrix result(2 * max_height, std::vector<Rgb>(new_width, fill));

    for (int y = 0; y < 2 * max_height; ++y) {
        const int source_y = y / 2;
        for (int x = 0; x < new_width; ++x) {
            if (y % 2 == 0) {
                if (source_y < height_a && x < width_a) {
                    result[y][x] = pixel_colors_a[source_y][x];
                }
            } else if (source_y < height_b && x < width_b) {
                result[y][x] = pixel_colors_b[source_y][x];
            }
        }
    }

    pixel_colors_a = std::move(result);
    return 0;
}

int contrast(PixelMatrix &pixel_colors, double alpha, int beta)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (!std::isfinite(alpha) || alpha <= 0.0) {
        return INCORRECT_VALUE_PASSED;
    }

    const auto adjust = [alpha, beta](std::uint8_t value) {
        const double transformed = std::floor(alpha * value + beta);
        const double clamped = std::clamp(transformed, 0.0, 255.0);
        return static_cast<std::uint8_t>(clamped);
    };

    for (auto &row : pixel_colors) {
        for (Rgb &pixel : row) {
            pixel.r = adjust(pixel.r);
            pixel.g = adjust(pixel.g);
            pixel.b = adjust(pixel.b);
        }
    }

    return 0;
}

int diag_mirror(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    clip_rectangle(pixel_colors, x_left, y_up, x_right, y_down);
    if (x_left >= x_right || y_up >= y_down) {
        return 0;
    }

    const int side = std::min(x_right - x_left, y_down - y_up);
    x_right = x_left + side;
    y_down = y_up + side;

    for (int offset_y = 0; offset_y < side; ++offset_y) {
        for (int offset_x = offset_y + 1; offset_x < side; ++offset_x) {
            std::swap(pixel_colors[y_up + offset_y][x_left + offset_x],
                      pixel_colors[y_up + offset_x][x_left + offset_y]);
        }
    }

    return 0;
}

int gamma_correction(PixelMatrix &pixel_colors, double value)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (!std::isfinite(value) || value <= 0.0) {
        return INCORRECT_VALUE_PASSED;
    }

    const auto adjust = [value](std::uint8_t channel) {
        const double normalized = static_cast<double>(channel) / RGB_VALUE_RANGE;
        const double transformed = std::floor(std::pow(normalized, value) * RGB_VALUE_RANGE);
        return static_cast<std::uint8_t>(std::clamp(transformed, 0.0, 255.0));
    };

    for (auto &row : pixel_colors) {
        for (Rgb &pixel : row) {
            pixel.r = adjust(pixel.r);
            pixel.g = adjust(pixel.g);
            pixel.b = adjust(pixel.b);
        }
    }

    return 0;
}

int hsv(PixelMatrix &pixel_colors)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    for (auto &row : pixel_colors) {
        for (Rgb &pixel : row) {
            const double red = pixel.r / 255.0;
            const double green = pixel.g / 255.0;
            const double blue = pixel.b / 255.0;
            const double max_value = std::max({red, green, blue});
            const double min_value = std::min({red, green, blue});
            const double delta = max_value - min_value;

            double hue = 0.0;
            double saturation = 0.0;
            const double value = max_value;

            if (delta > 0.0) {
                if (max_value == red) {
                    hue = 60.0 * std::fmod((green - blue) / delta, 6.0);
                } else if (max_value == green) {
                    hue = 60.0 * (((blue - red) / delta) + 2.0);
                } else {
                    hue = 60.0 * (((red - green) / delta) + 4.0);
                }
                if (hue < 0.0) {
                    hue += 360.0;
                }
                saturation = max_value == 0.0 ? 0.0 : delta / max_value;
            }

            // Store V in R, S in G and H (0..179) in B, as required by the coursework.
            pixel.r = static_cast<std::uint8_t>(std::floor(value * 255.0));
            pixel.g = static_cast<std::uint8_t>(std::floor(saturation * 255.0));
            pixel.b = static_cast<std::uint8_t>(std::floor(hue / 2.0));
        }
    }

    return 0;
}

int binarization(PixelMatrix &pixel_colors, int threshold_value)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (threshold_value <= 0 || threshold_value > 3 * RGB_VALUE_RANGE) {
        return INCORRECT_VALUE_PASSED;
    }

    for (auto &row : pixel_colors) {
        for (Rgb &pixel : row) {
            const int sum = static_cast<int>(pixel.r) + pixel.g + pixel.b;
            const std::uint8_t result = sum >= threshold_value ? 255 : 0;
            pixel.r = result;
            pixel.g = result;
            pixel.b = result;
        }
    }

    return 0;
}

int outside_rect(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down,
                 std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    clip_rectangle(pixel_colors, x_left, y_up, x_right, y_down);
    if (x_left >= x_right || y_up >= y_down) {
        return 0;
    }

    const int height = static_cast<int>(pixel_colors.size());
    const int width = static_cast<int>(pixel_colors.front().size());
    const Rgb fill{blue_value, green_value, red_value};
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (x < x_left || x >= x_right || y < y_up || y >= y_down) {
                pixel_colors[y][x] = fill;
            }
        }
    }

    return 0;
}

int paving(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    clip_rectangle(pixel_colors, x_left, y_up, x_right, y_down);
    if (x_left >= x_right || y_up >= y_down) {
        return 0;
    }

    const int height = static_cast<int>(pixel_colors.size());
    const int width = static_cast<int>(pixel_colors.front().size());
    const int tile_width = x_right - x_left;
    const int tile_height = y_down - y_up;
    PixelMatrix tile(tile_height, std::vector<Rgb>(tile_width));

    for (int y = 0; y < tile_height; ++y) {
        for (int x = 0; x < tile_width; ++x) {
            tile[y][x] = pixel_colors[y_up + y][x_left + x];
        }
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            pixel_colors[y][x] = tile[y % tile_height][x % tile_width];
        }
    }

    return 0;
}

int draw_rhombus(PixelMatrix &pixel_colors,
                 std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }

    const int height = static_cast<int>(pixel_colors.size());
    const int width = static_cast<int>(pixel_colors.front().size());
    const int middle_x = width / 2;
    const int middle_y = height / 2;

    for (int y = 0; y < height; ++y) {
        const int distance = y <= middle_y ? y : height - 1 - y;
        const int half_width = middle_y == 0 ? 0 : distance * middle_x / middle_y;
        int left = middle_x - half_width;
        const int right = middle_x + half_width;
        if (width % 2 == 0) {
            --left;
        }

        for (int x = std::max(0, left); x <= std::min(width - 1, right); ++x) {
            pixel_colors[y][x] = {blue_value, green_value, red_value};
        }
    }

    return 0;
}

int shift_image(PixelMatrix &pixel_colors, int step, const std::string &axis)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (axis != "x" && axis != "y" && axis != "xy") {
        return INCORRECT_AXIS_PASSED;
    }

    const int height = static_cast<int>(pixel_colors.size());
    const int width = static_cast<int>(pixel_colors.front().size());
    PixelMatrix result(height, std::vector<Rgb>(width));

    const bool shift_x = axis == "x" || axis == "xy";
    const bool shift_y = axis == "y" || axis == "xy";

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const int source_x = shift_x ? positive_modulo(static_cast<long long>(x) - step, width) : x;
            const int source_y = shift_y ? positive_modulo(static_cast<long long>(y) - step, height) : y;
            result[y][x] = pixel_colors[source_y][source_x];
        }
    }

    pixel_colors = std::move(result);
    return 0;
}

int square_rhombus(PixelMatrix &pixel_colors, int upper_vertex_x, int upper_vertex_y, int size,
                   std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value)
{
    if (!is_rectangular(pixel_colors)) {
        return EMPTY_IMAGE;
    }
    if (size <= 0) {
        return INCORRECT_VALUE_PASSED;
    }

    const int step = static_cast<int>(std::floor(size / std::sqrt(2.0)));
    if (step <= 0) {
        paint_horizontal_segment(pixel_colors, upper_vertex_y, upper_vertex_x, upper_vertex_x,
                                 red_value, green_value, blue_value);
        return 0;
    }

    for (int dy = 0; dy <= step; ++dy) {
        paint_horizontal_segment(pixel_colors, upper_vertex_y + dy,
                                 upper_vertex_x - dy, upper_vertex_x + dy,
                                 red_value, green_value, blue_value);
    }

    for (int dy = step + 1; dy <= 2 * step; ++dy) {
        const int half_width = 2 * step - dy;
        paint_horizontal_segment(pixel_colors, upper_vertex_y + dy,
                                 upper_vertex_x - half_width, upper_vertex_x + half_width,
                                 red_value, green_value, blue_value);
    }

    return 0;
}
