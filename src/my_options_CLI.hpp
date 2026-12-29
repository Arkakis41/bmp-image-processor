#pragma once

#include "my_class_bmp.hpp"

#include <set>
#include <string>
#include <vector>

struct Options {
    enum Action {
        NONE,
        HELP,
        INFO,
        INVERSE_COLOR,
        GRAY_COLOR,
        RESIZE_IMAGE,
        DRAW_LINE,
        PAVING,
        OUTSIDE_RECT,
        RHOMBUS,
        DIAG_MIRROR,
        FRAME,
        COMPRESS,
        BLUR,
        CIRCLE_PIXEL,
        CONCAT,
        CONTRAST,
        GAMMA,
        HSV,
        BITWISE_THRESHOLD,
        SHIFT,
        SQUARE_RHOMBUS,
        BINARIZATION
    } action = NONE;

    std::string input;
    std::string input_second;
    std::string output = "out.bmp";
    std::string axis;
    std::string op;

    std::vector<std::vector<Rgb>> pixel_colors;
    std::vector<std::vector<Rgb>> pixel_colors_second;

    int x_left = 0;
    int y_up = 0;
    int x_right = 0;
    int y_down = 0;

    int left_shift = 0;
    int right_shift = 0;
    int up_shift = 0;
    int down_shift = 0;

    int x_start = 0;
    int y_start = 0;
    int x_end = 0;
    int y_end = 0;
    int thickness = 0;

    int upper_vertex_x = 0;
    int upper_vertex_y = 0;

    int size = 0;
    int num = 0;
    int step = 0;

    int red_value = 0;
    int green_value = 0;
    int blue_value = 0;

    int circle_red = 0;
    int circle_green = 0;
    int circle_blue = 0;

    int fill_red = 0;
    int fill_green = 0;
    int fill_blue = 0;

    double alpha = 1.0;
    int beta = 0;
    double gamma_value = 1.0;

    int threshold = 0;
    int threshold_red = 0;
    int threshold_green = 0;
    int threshold_blue = 0;

    // Tracks which options were explicitly supplied. This is important because
    // several operations intentionally share arguments such as --color and --size.
    std::set<std::string> provided;
};
