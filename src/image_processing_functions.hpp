#pragma once

#include "my_class_bmp.hpp"

#include <string>
#include <vector>

using PixelMatrix = std::vector<std::vector<Rgb>>;

int color_inversion(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down);
int convert_to_gray(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down);
int resize_an_image(PixelMatrix &pixel_colors, int left_shift, int up_shift, int right_shift,
                    int down_shift, std::uint8_t red_value, std::uint8_t green_value,
                    std::uint8_t blue_value);
int draw_line(PixelMatrix &pixel_colors, int x_start, int y_start, int x_end, int y_end,
              std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value,
              int thickness);
int bitwise_threshold(PixelMatrix &pixel_colors, const std::string &op,
                      int threshold_red, int threshold_green, int threshold_blue);
int blur(PixelMatrix &pixel_colors, int window_size);
int circle_pixel(PixelMatrix &pixel_colors,
                 std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value,
                 std::uint8_t circle_red, std::uint8_t circle_green, std::uint8_t circle_blue,
                 int thickness);
int compress(PixelMatrix &pixel_colors, int block_size);
int concat(PixelMatrix &pixel_colors_a, const PixelMatrix &pixel_colors_b,
           std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value,
           const std::string &axis);
int contrast(PixelMatrix &pixel_colors, double alpha, int beta);
int diag_mirror(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down);
int gamma_correction(PixelMatrix &pixel_colors, double value);
int hsv(PixelMatrix &pixel_colors);
int binarization(PixelMatrix &pixel_colors, int threshold);
int outside_rect(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down,
                 std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value);
int paving(PixelMatrix &pixel_colors, int x_left, int y_up, int x_right, int y_down);
int draw_rhombus(PixelMatrix &pixel_colors,
                 std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value);
int shift_image(PixelMatrix &pixel_colors, int step, const std::string &axis);
int square_rhombus(PixelMatrix &pixel_colors, int upper_vertex_x, int upper_vertex_y, int size,
                   std::uint8_t red_value, std::uint8_t green_value, std::uint8_t blue_value);
