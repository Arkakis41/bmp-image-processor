#include "main_process.hpp"

#include "help_n_info.hpp"
#include "image_processing_functions.hpp"
#include "reading_n_saving_image.hpp"

#include <getopt.h>
#include <cmath>
#include <exception>
#include <initializer_list>
#include <limits>
#include <string>
#include <unordered_map>

namespace {

enum LongOptionCode {
    OPT_PAVING = 1000,
    OPT_OUTSIDE_RECT,
    OPT_RHOMBUS,
    OPT_DIAG_MIRROR,
    OPT_FRAME,
    OPT_COMPRESS,
    OPT_NUM,
    OPT_BLUR,
    OPT_SIZE,
    OPT_CIRCLE_PIXEL,
    OPT_CIRCLE_COLOR,
    OPT_CONCAT,
    OPT_INPUT_SECOND,
    OPT_AXIS,
    OPT_CONTRAST,
    OPT_ALPHA,
    OPT_BETA,
    OPT_GAMMA,
    OPT_VALUE,
    OPT_HSV,
    OPT_BITWISE_THRESHOLD,
    OPT_OP,
    OPT_THRESHOLD_RED,
    OPT_THRESHOLD_GREEN,
    OPT_THRESHOLD_BLUE,
    OPT_SHIFT,
    OPT_STEP,
    OPT_SQUARE_RHOMBUS,
    OPT_UPPER_VERTEX,
    OPT_FILL_COLOR,
    OPT_BINARIZATION,
    OPT_THRESHOLD
};

constexpr const char *SHORT_OPTIONS = "hIi:o:vgU:D:rL:R:A:B:C:lS:E:T:";

const option LONG_OPTIONS[] = {
    {"help", no_argument, nullptr, 'h'},
    {"info", no_argument, nullptr, 'I'},
    {"input", required_argument, nullptr, 'i'},
    {"output", required_argument, nullptr, 'o'},

    {"inverse", no_argument, nullptr, 'v'},
    {"gray", no_argument, nullptr, 'g'},
    {"left_up", required_argument, nullptr, 'U'},
    {"right_down", required_argument, nullptr, 'D'},

    {"resize", no_argument, nullptr, 'r'},
    {"left", required_argument, nullptr, 'L'},
    {"right", required_argument, nullptr, 'R'},
    {"above", required_argument, nullptr, 'A'},
    {"below", required_argument, nullptr, 'B'},
    {"color", required_argument, nullptr, 'C'},

    {"line", no_argument, nullptr, 'l'},
    {"start", required_argument, nullptr, 'S'},
    {"end", required_argument, nullptr, 'E'},
    {"thickness", required_argument, nullptr, 'T'},

    {"paving", no_argument, nullptr, OPT_PAVING},
    {"outside_rect", no_argument, nullptr, OPT_OUTSIDE_RECT},
    {"rhombus", no_argument, nullptr, OPT_RHOMBUS},
    {"diag_mirror", no_argument, nullptr, OPT_DIAG_MIRROR},
    {"frame", no_argument, nullptr, OPT_FRAME},
    {"compress", no_argument, nullptr, OPT_COMPRESS},
    {"num", required_argument, nullptr, OPT_NUM},
    {"blur", no_argument, nullptr, OPT_BLUR},
    {"size", required_argument, nullptr, OPT_SIZE},
    {"circle_pixel", no_argument, nullptr, OPT_CIRCLE_PIXEL},
    {"circle_color", required_argument, nullptr, OPT_CIRCLE_COLOR},
    {"concat", no_argument, nullptr, OPT_CONCAT},
    {"input_second", required_argument, nullptr, OPT_INPUT_SECOND},
    {"axis", required_argument, nullptr, OPT_AXIS},
    {"contrast", no_argument, nullptr, OPT_CONTRAST},
    {"alpha", required_argument, nullptr, OPT_ALPHA},
    {"beta", required_argument, nullptr, OPT_BETA},
    {"gamma", no_argument, nullptr, OPT_GAMMA},
    {"value", required_argument, nullptr, OPT_VALUE},
    {"hsv", no_argument, nullptr, OPT_HSV},
    {"bitwise_threshold", no_argument, nullptr, OPT_BITWISE_THRESHOLD},
    {"op", required_argument, nullptr, OPT_OP},
    {"threshold_red", required_argument, nullptr, OPT_THRESHOLD_RED},
    {"threshold_green", required_argument, nullptr, OPT_THRESHOLD_GREEN},
    {"threshold_blue", required_argument, nullptr, OPT_THRESHOLD_BLUE},
    {"shift", no_argument, nullptr, OPT_SHIFT},
    {"step", required_argument, nullptr, OPT_STEP},
    {"square_rhombus", no_argument, nullptr, OPT_SQUARE_RHOMBUS},
    {"upper_vertex", required_argument, nullptr, OPT_UPPER_VERTEX},
    {"fill_color", required_argument, nullptr, OPT_FILL_COLOR},
    {"binarization", no_argument, nullptr, OPT_BINARIZATION},
    {"threshold", required_argument, nullptr, OPT_THRESHOLD},
    {nullptr, 0, nullptr, 0}
};

bool mark_option(Options &opt, const std::string &name)
{
    return opt.provided.insert(name).second;
}

int set_action(Options &opt, Options::Action action, const std::string &name)
{
    if (opt.action != Options::NONE) {
        return NOT_SINGLE_ACTION;
    }
    opt.action = action;
    return mark_option(opt, name) ? 0 : INVALID_COMMAND_LINE_OPTION;
}

int parse_integer(const std::string &text, int &value, int error_code)
{
    try {
        std::size_t parsed = 0;
        const int result = std::stoi(text, &parsed);
        if (parsed != text.size()) {
            return error_code;
        }
        value = result;
    } catch (const std::exception &) {
        return error_code;
    }
    return 0;
}

int parse_real(const std::string &text, double &value, int error_code)
{
    try {
        std::size_t parsed = 0;
        const double result = std::stod(text, &parsed);
        if (parsed != text.size() || !std::isfinite(result)) {
            return error_code;
        }
        value = result;
    } catch (const std::exception &) {
        return error_code;
    }
    return 0;
}

int parse_pair(const std::string &text, int &first, int &second)
{
    const std::size_t separator = text.find('.');
    if (separator == std::string::npos || text.find('.', separator + 1) != std::string::npos) {
        return INCORRECT_COORDINATES_PASSED;
    }

    if (parse_integer(text.substr(0, separator), first, INCORRECT_COORDINATES_PASSED)) {
        return INCORRECT_COORDINATES_PASSED;
    }
    return parse_integer(text.substr(separator + 1), second, INCORRECT_COORDINATES_PASSED);
}

int parse_color(const std::string &text, int &red, int &green, int &blue)
{
    const std::size_t first_separator = text.find('.');
    if (first_separator == std::string::npos) {
        return INCORRECT_COLORS_PASSED;
    }
    const std::size_t second_separator = text.find('.', first_separator + 1);
    if (second_separator == std::string::npos || text.find('.', second_separator + 1) != std::string::npos) {
        return INCORRECT_COLORS_PASSED;
    }

    if (parse_integer(text.substr(0, first_separator), red, INCORRECT_COLORS_PASSED) ||
        parse_integer(text.substr(first_separator + 1, second_separator - first_separator - 1),
                      green, INCORRECT_COLORS_PASSED) ||
        parse_integer(text.substr(second_separator + 1), blue, INCORRECT_COLORS_PASSED)) {
        return INCORRECT_COLORS_PASSED;
    }

    if (red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255) {
        return INCORRECT_COLORS_PASSED;
    }

    return 0;
}

bool has(const Options &opt, const char *name)
{
    return opt.provided.find(name) != opt.provided.end();
}

bool only_options(const Options &opt, std::initializer_list<const char *> allowed_names)
{
    for (const std::string &name : opt.provided) {
        bool allowed = name == "input" || name == "output";
        for (const char *candidate : allowed_names) {
            if (name == candidate) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    return true;
}

bool has_any(const Options &opt, std::initializer_list<const char *> names)
{
    for (const char *name : names) {
        if (has(opt, name)) {
            return true;
        }
    }
    return false;
}

bool has_all(const Options &opt, std::initializer_list<const char *> names)
{
    for (const char *name : names) {
        if (!has(opt, name)) {
            return false;
        }
    }
    return true;
}

int validate_options(const Options &opt)
{
    switch (opt.action) {
        case Options::HELP:
            return 0;

        case Options::INFO:
            return only_options(opt, {"info"}) ? 0 : NOT_SINGLE_ACTION;

        case Options::INVERSE_COLOR:
        case Options::GRAY_COLOR:
            return has_all(opt, {opt.action == Options::INVERSE_COLOR ? "inverse" : "gray",
                                 "left_up", "right_down"}) &&
                   only_options(opt, {"inverse", "gray", "left_up", "right_down"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::RESIZE_IMAGE: {
            const bool any_shift = has_any(opt, {"left", "right", "above", "below"});
            const bool needs_color = opt.left_shift > 0 || opt.right_shift > 0 ||
                                     opt.up_shift > 0 || opt.down_shift > 0;
            if (!any_shift || !only_options(opt, {"resize", "left", "right", "above", "below", "color"})) {
                return NOT_SINGLE_ACTION;
            }
            return needs_color && !has(opt, "color") ? INCORRECT_COLORS_PASSED : 0;
        }

        case Options::DRAW_LINE:
            return has_all(opt, {"line", "start", "end", "thickness", "color"}) &&
                   only_options(opt, {"line", "start", "end", "thickness", "color"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::PAVING:
            return has_all(opt, {"paving", "left_up", "right_down"}) &&
                   only_options(opt, {"paving", "left_up", "right_down"}) ? 0 : NOT_SINGLE_ACTION;

        case Options::OUTSIDE_RECT:
            return has_all(opt, {"outside_rect", "left_up", "right_down", "color"}) &&
                   only_options(opt, {"outside_rect", "left_up", "right_down", "color"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::RHOMBUS:
            return has_all(opt, {"rhombus", "color"}) &&
                   only_options(opt, {"rhombus", "color"}) ? 0 : NOT_SINGLE_ACTION;

        case Options::DIAG_MIRROR:
            return has_all(opt, {"diag_mirror", "left_up", "right_down"}) &&
                   only_options(opt, {"diag_mirror", "left_up", "right_down"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::FRAME:
            return has_all(opt, {"frame", "size", "color"}) && opt.size > 0 &&
                   only_options(opt, {"frame", "size", "color"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::COMPRESS:
            return has_all(opt, {"compress", "num"}) && opt.num > 1 &&
                   only_options(opt, {"compress", "num"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::BLUR:
            return has_all(opt, {"blur", "size"}) && opt.size > 0 &&
                   only_options(opt, {"blur", "size"}) ? 0 : NOT_SINGLE_ACTION;

        case Options::CIRCLE_PIXEL:
            return has_all(opt, {"circle_pixel", "size", "color", "circle_color"}) && opt.size > 0 &&
                   only_options(opt, {"circle_pixel", "size", "color", "circle_color"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::CONCAT:
            return has_all(opt, {"concat", "input_second", "axis", "color"}) &&
                   (opt.axis == "x" || opt.axis == "y") &&
                   only_options(opt, {"concat", "input_second", "axis", "color"})
                ? 0 : (opt.axis != "x" && opt.axis != "y" ? INCORRECT_AXIS_PASSED : NOT_SINGLE_ACTION);

        case Options::CONTRAST:
            return has_all(opt, {"contrast", "alpha", "beta"}) && opt.alpha > 0.0 &&
                   only_options(opt, {"contrast", "alpha", "beta"})
                ? 0 : INCORRECT_VALUE_PASSED;

        case Options::GAMMA:
            return has_all(opt, {"gamma", "value"}) && opt.gamma_value > 0.0 &&
                   only_options(opt, {"gamma", "value"}) ? 0 : INCORRECT_VALUE_PASSED;

        case Options::HSV:
            return has(opt, "hsv") && only_options(opt, {"hsv"}) ? 0 : NOT_SINGLE_ACTION;

        case Options::BITWISE_THRESHOLD:
            if (!has_all(opt, {"bitwise_threshold", "op", "threshold_red", "threshold_green", "threshold_blue"}) ||
                !only_options(opt, {"bitwise_threshold", "op", "threshold_red", "threshold_green", "threshold_blue"})) {
                return NOT_SINGLE_ACTION;
            }
            return (opt.op == "and" || opt.op == "xor") ? 0 : INCORRECT_VALUE_PASSED;

        case Options::SHIFT:
            return has_all(opt, {"shift", "axis", "step"}) &&
                   (opt.axis == "x" || opt.axis == "y" || opt.axis == "xy") &&
                   only_options(opt, {"shift", "axis", "step"})
                ? 0 : INCORRECT_AXIS_PASSED;

        case Options::SQUARE_RHOMBUS:
            return has_all(opt, {"square_rhombus", "upper_vertex", "size", "fill_color"}) && opt.size > 0 &&
                   only_options(opt, {"square_rhombus", "upper_vertex", "size", "fill_color"})
                ? 0 : NOT_SINGLE_ACTION;

        case Options::BINARIZATION:
            return has_all(opt, {"binarization", "threshold"}) && opt.threshold > 0 && opt.threshold <= 765 &&
                   only_options(opt, {"binarization", "threshold"})
                ? 0 : INCORRECT_VALUE_PASSED;

        case Options::NONE:
        default:
            return NO_ACTION_PASSED;
    }
}

int parse_option_value(Options &opt, int option_code, const char *argument)
{
    int return_code = 0;
    switch (option_code) {
        case 'i':
            if (!mark_option(opt, "input")) return INVALID_COMMAND_LINE_OPTION;
            opt.input = argument;
            break;
        case 'o':
            if (!mark_option(opt, "output")) return INVALID_COMMAND_LINE_OPTION;
            opt.output = argument;
            break;
        case 'U':
            if (!mark_option(opt, "left_up")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_pair(argument, opt.x_left, opt.y_up);
            break;
        case 'D':
            if (!mark_option(opt, "right_down")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_pair(argument, opt.x_right, opt.y_down);
            break;
        case 'L':
            if (!mark_option(opt, "left")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.left_shift, INCORRECT_COORDINATES_PASSED);
            break;
        case 'R':
            if (!mark_option(opt, "right")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.right_shift, INCORRECT_COORDINATES_PASSED);
            break;
        case 'A':
            if (!mark_option(opt, "above")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.up_shift, INCORRECT_COORDINATES_PASSED);
            break;
        case 'B':
            if (!mark_option(opt, "below")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.down_shift, INCORRECT_COORDINATES_PASSED);
            break;
        case 'C':
            if (!mark_option(opt, "color")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_color(argument, opt.red_value, opt.green_value, opt.blue_value);
            break;
        case 'S':
            if (!mark_option(opt, "start")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_pair(argument, opt.x_start, opt.y_start);
            break;
        case 'E':
            if (!mark_option(opt, "end")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_pair(argument, opt.x_end, opt.y_end);
            break;
        case 'T':
            if (!mark_option(opt, "thickness")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.thickness, INCORRECT_THICKNESS_PASSED);
            if (!return_code && opt.thickness <= 0) return INCORRECT_THICKNESS_PASSED;
            break;

        case OPT_NUM:
            if (!mark_option(opt, "num")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.num, INCORRECT_VALUE_PASSED);
            break;
        case OPT_SIZE:
            if (!mark_option(opt, "size")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.size, INCORRECT_VALUE_PASSED);
            break;
        case OPT_CIRCLE_COLOR:
            if (!mark_option(opt, "circle_color")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_color(argument, opt.circle_red, opt.circle_green, opt.circle_blue);
            break;
        case OPT_INPUT_SECOND:
            if (!mark_option(opt, "input_second")) return INVALID_COMMAND_LINE_OPTION;
            opt.input_second = argument;
            break;
        case OPT_AXIS:
            if (!mark_option(opt, "axis")) return INVALID_COMMAND_LINE_OPTION;
            opt.axis = argument;
            break;
        case OPT_ALPHA:
            if (!mark_option(opt, "alpha")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_real(argument, opt.alpha, INCORRECT_VALUE_PASSED);
            break;
        case OPT_BETA:
            if (!mark_option(opt, "beta")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.beta, INCORRECT_VALUE_PASSED);
            break;
        case OPT_VALUE:
            if (!mark_option(opt, "value")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_real(argument, opt.gamma_value, INCORRECT_VALUE_PASSED);
            break;
        case OPT_OP:
            if (!mark_option(opt, "op")) return INVALID_COMMAND_LINE_OPTION;
            opt.op = argument;
            break;
        case OPT_THRESHOLD_RED:
            if (!mark_option(opt, "threshold_red")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.threshold_red, INCORRECT_VALUE_PASSED);
            break;
        case OPT_THRESHOLD_GREEN:
            if (!mark_option(opt, "threshold_green")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.threshold_green, INCORRECT_VALUE_PASSED);
            break;
        case OPT_THRESHOLD_BLUE:
            if (!mark_option(opt, "threshold_blue")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.threshold_blue, INCORRECT_VALUE_PASSED);
            break;
        case OPT_STEP:
            if (!mark_option(opt, "step")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.step, INCORRECT_VALUE_PASSED);
            break;
        case OPT_UPPER_VERTEX:
            if (!mark_option(opt, "upper_vertex")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_pair(argument, opt.upper_vertex_x, opt.upper_vertex_y);
            break;
        case OPT_FILL_COLOR:
            if (!mark_option(opt, "fill_color")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_color(argument, opt.fill_red, opt.fill_green, opt.fill_blue);
            break;
        case OPT_THRESHOLD:
            if (!mark_option(opt, "threshold")) return INVALID_COMMAND_LINE_OPTION;
            return_code = parse_integer(argument, opt.threshold, INCORRECT_VALUE_PASSED);
            break;
        default:
            return INVALID_COMMAND_LINE_OPTION;
    }

    return return_code;
}

} // namespace

int opt_parsing(int argc, char *argv[], Options &opt)
{
    opterr = 0;
    optind = 1;
    int option_code = 0;
    int option_index = 0;

    while ((option_code = getopt_long(argc, argv, SHORT_OPTIONS, LONG_OPTIONS, &option_index)) != -1) {
        switch (option_code) {
            case 'h':
                if (set_action(opt, Options::HELP, "help")) return NOT_SINGLE_ACTION;
                break;
            case 'I':
                if (set_action(opt, Options::INFO, "info")) return NOT_SINGLE_ACTION;
                break;
            case 'v':
                if (set_action(opt, Options::INVERSE_COLOR, "inverse")) return NOT_SINGLE_ACTION;
                break;
            case 'g':
                if (set_action(opt, Options::GRAY_COLOR, "gray")) return NOT_SINGLE_ACTION;
                break;
            case 'r':
                if (set_action(opt, Options::RESIZE_IMAGE, "resize")) return NOT_SINGLE_ACTION;
                break;
            case 'l':
                if (set_action(opt, Options::DRAW_LINE, "line")) return NOT_SINGLE_ACTION;
                break;
            case OPT_PAVING:
                if (set_action(opt, Options::PAVING, "paving")) return NOT_SINGLE_ACTION;
                break;
            case OPT_OUTSIDE_RECT:
                if (set_action(opt, Options::OUTSIDE_RECT, "outside_rect")) return NOT_SINGLE_ACTION;
                break;
            case OPT_RHOMBUS:
                if (set_action(opt, Options::RHOMBUS, "rhombus")) return NOT_SINGLE_ACTION;
                break;
            case OPT_DIAG_MIRROR:
                if (set_action(opt, Options::DIAG_MIRROR, "diag_mirror")) return NOT_SINGLE_ACTION;
                break;
            case OPT_FRAME:
                if (set_action(opt, Options::FRAME, "frame")) return NOT_SINGLE_ACTION;
                break;
            case OPT_COMPRESS:
                if (set_action(opt, Options::COMPRESS, "compress")) return NOT_SINGLE_ACTION;
                break;
            case OPT_BLUR:
                if (set_action(opt, Options::BLUR, "blur")) return NOT_SINGLE_ACTION;
                break;
            case OPT_CIRCLE_PIXEL:
                if (set_action(opt, Options::CIRCLE_PIXEL, "circle_pixel")) return NOT_SINGLE_ACTION;
                break;
            case OPT_CONCAT:
                if (set_action(opt, Options::CONCAT, "concat")) return NOT_SINGLE_ACTION;
                break;
            case OPT_CONTRAST:
                if (set_action(opt, Options::CONTRAST, "contrast")) return NOT_SINGLE_ACTION;
                break;
            case OPT_GAMMA:
                if (set_action(opt, Options::GAMMA, "gamma")) return NOT_SINGLE_ACTION;
                break;
            case OPT_HSV:
                if (set_action(opt, Options::HSV, "hsv")) return NOT_SINGLE_ACTION;
                break;
            case OPT_BITWISE_THRESHOLD:
                if (set_action(opt, Options::BITWISE_THRESHOLD, "bitwise_threshold")) return NOT_SINGLE_ACTION;
                break;
            case OPT_SHIFT:
                if (set_action(opt, Options::SHIFT, "shift")) return NOT_SINGLE_ACTION;
                break;
            case OPT_SQUARE_RHOMBUS:
                if (set_action(opt, Options::SQUARE_RHOMBUS, "square_rhombus")) return NOT_SINGLE_ACTION;
                break;
            case OPT_BINARIZATION:
                if (set_action(opt, Options::BINARIZATION, "binarization")) return NOT_SINGLE_ACTION;
                break;
            case '?':
                return INVALID_COMMAND_LINE_OPTION;
            default:
                if (const int code = parse_option_value(opt, option_code, optarg)) {
                    return code;
                }
                break;
        }
    }

    if (opt.input.empty() && opt.action != Options::HELP && optind < argc) {
        opt.input = argv[optind++];
        if (!mark_option(opt, "input")) {
            return INVALID_COMMAND_LINE_OPTION;
        }
    }
    if (optind < argc) {
        return INVALID_COMMAND_LINE_OPTION;
    }

    if (opt.action == Options::HELP) {
        return 0;
    }
    if (opt.input.empty()) {
        return NO_INPUT_IMAGE_NAME;
    }
    if (opt.input == opt.output || (!opt.input_second.empty() && opt.input_second == opt.output)) {
        return SAME_INPUT_AND_OUTPUT_IMAGE_NAME;
    }
    if (!opt.input_second.empty() && opt.input_second == opt.input) {
        return SECOND_INPUT_IMAGE_ERROR;
    }

    return 0;
}

int checking_required_args(const Options &opt)
{
    return validate_options(opt);
}

int calling_processing_function(Options &opt)
{
    if (opt.action == Options::HELP) {
        print_help();
        return 0;
    }

    if (const int return_code = checking_required_args(opt)) {
        return return_code;
    }

    BitmapFileHeader bmfh{};
    BitmapInfoHeader bmih{};
    if (const int return_code = reading_image(opt.input, bmfh, bmih, opt.pixel_colors)) {
        return return_code;
    }

    switch (opt.action) {
        case Options::INFO:
            print_info(bmfh, bmih);
            return 0;

        case Options::INVERSE_COLOR:
            if (const int code = color_inversion(opt.pixel_colors, opt.x_left, opt.y_up, opt.x_right, opt.y_down)) return code;
            break;
        case Options::GRAY_COLOR:
            if (const int code = convert_to_gray(opt.pixel_colors, opt.x_left, opt.y_up, opt.x_right, opt.y_down)) return code;
            break;
        case Options::RESIZE_IMAGE:
            if (const int code = resize_an_image(opt.pixel_colors, opt.left_shift, opt.up_shift,
                                                 opt.right_shift, opt.down_shift,
                                                 static_cast<std::uint8_t>(opt.red_value),
                                                 static_cast<std::uint8_t>(opt.green_value),
                                                 static_cast<std::uint8_t>(opt.blue_value))) return code;
            break;
        case Options::DRAW_LINE:
            if (const int code = draw_line(opt.pixel_colors, opt.x_start, opt.y_start, opt.x_end, opt.y_end,
                                           static_cast<std::uint8_t>(opt.red_value),
                                           static_cast<std::uint8_t>(opt.green_value),
                                           static_cast<std::uint8_t>(opt.blue_value), opt.thickness)) return code;
            break;
        case Options::PAVING:
            if (const int code = paving(opt.pixel_colors, opt.x_left, opt.y_up, opt.x_right, opt.y_down)) return code;
            break;
        case Options::OUTSIDE_RECT:
            if (const int code = outside_rect(opt.pixel_colors, opt.x_left, opt.y_up, opt.x_right, opt.y_down,
                                              static_cast<std::uint8_t>(opt.red_value),
                                              static_cast<std::uint8_t>(opt.green_value),
                                              static_cast<std::uint8_t>(opt.blue_value))) return code;
            break;
        case Options::RHOMBUS:
            if (const int code = draw_rhombus(opt.pixel_colors,
                                              static_cast<std::uint8_t>(opt.red_value),
                                              static_cast<std::uint8_t>(opt.green_value),
                                              static_cast<std::uint8_t>(opt.blue_value))) return code;
            break;
        case Options::DIAG_MIRROR:
            if (const int code = diag_mirror(opt.pixel_colors, opt.x_left, opt.y_up, opt.x_right, opt.y_down)) return code;
            break;
        case Options::FRAME:
            if (const int code = resize_an_image(opt.pixel_colors, opt.size, opt.size, opt.size, opt.size,
                                                 static_cast<std::uint8_t>(opt.red_value),
                                                 static_cast<std::uint8_t>(opt.green_value),
                                                 static_cast<std::uint8_t>(opt.blue_value))) return code;
            break;
        case Options::COMPRESS:
            if (const int code = compress(opt.pixel_colors, opt.num)) return code;
            break;
        case Options::BLUR:
            if (const int code = blur(opt.pixel_colors, opt.size)) return code;
            break;
        case Options::CIRCLE_PIXEL:
            if (const int code = circle_pixel(opt.pixel_colors,
                                              static_cast<std::uint8_t>(opt.red_value),
                                              static_cast<std::uint8_t>(opt.green_value),
                                              static_cast<std::uint8_t>(opt.blue_value),
                                              static_cast<std::uint8_t>(opt.circle_red),
                                              static_cast<std::uint8_t>(opt.circle_green),
                                              static_cast<std::uint8_t>(opt.circle_blue), opt.size)) return code;
            break;
        case Options::CONCAT: {
            BitmapFileHeader second_bmfh{};
            BitmapInfoHeader second_bmih{};
            if (const int code = reading_image(opt.input_second, second_bmfh, second_bmih, opt.pixel_colors_second)) {
                return code == EMPTY_IMAGE ? SECOND_INPUT_IMAGE_ERROR : code;
            }
            if (const int code = concat(opt.pixel_colors, opt.pixel_colors_second,
                                        static_cast<std::uint8_t>(opt.red_value),
                                        static_cast<std::uint8_t>(opt.green_value),
                                        static_cast<std::uint8_t>(opt.blue_value), opt.axis)) return code;
            break;
        }
        case Options::CONTRAST:
            if (const int code = contrast(opt.pixel_colors, opt.alpha, opt.beta)) return code;
            break;
        case Options::GAMMA:
            if (const int code = gamma_correction(opt.pixel_colors, opt.gamma_value)) return code;
            break;
        case Options::HSV:
            if (const int code = hsv(opt.pixel_colors)) return code;
            break;
        case Options::BITWISE_THRESHOLD:
            if (const int code = bitwise_threshold(opt.pixel_colors, opt.op,
                                                   opt.threshold_red, opt.threshold_green,
                                                   opt.threshold_blue)) return code;
            break;
        case Options::SHIFT:
            if (const int code = shift_image(opt.pixel_colors, opt.step, opt.axis)) return code;
            break;
        case Options::SQUARE_RHOMBUS:
            if (const int code = square_rhombus(opt.pixel_colors, opt.upper_vertex_x, opt.upper_vertex_y,
                                                opt.size, static_cast<std::uint8_t>(opt.fill_red),
                                                static_cast<std::uint8_t>(opt.fill_green),
                                                static_cast<std::uint8_t>(opt.fill_blue))) return code;
            break;
        case Options::BINARIZATION:
            if (const int code = binarization(opt.pixel_colors, opt.threshold)) return code;
            break;
        case Options::NONE:
        case Options::HELP:
        default:
            return NO_ACTION_PASSED;
    }

    return saving_image(opt.output, bmfh, bmih, opt.pixel_colors);
}

void error_handling(std::string &error_message, int return_code)
{
    switch (return_code) {
        case EMPTY_IMAGE:
            error_message = "The input image is empty or the specified file could not be opened.\n";
            break;
        case WRONG_IMAGE_FORMAT:
            error_message = "Unsupported or corrupted image. Only uncompressed 24-bit BMP files are supported.\n";
            break;
        case FAILED_IMAGE_SAVE:
            error_message = "Could not save the output BMP image.\n";
            break;
        case INCORRECT_COORDINATES_PASSED:
            error_message = "Invalid coordinates. Use X.Y format and check the specified region.\n";
            break;
        case INCORRECT_COLORS_PASSED:
            error_message = "Invalid color. Use R.G.B format with every channel in the range 0..255.\n";
            break;
        case NOT_SINGLE_ACTION:
            error_message = "Choose exactly one operation and provide only the parameters required by it.\n";
            break;
        case NO_INPUT_IMAGE_NAME:
            error_message = "Input image name was not specified.\n";
            break;
        case SAME_INPUT_AND_OUTPUT_IMAGE_NAME:
            error_message = "Input and output image paths must be different.\n";
            break;
        case NO_ACTION_PASSED:
            error_message = "No operation was specified. Use --help to see available operations.\n";
            break;
        case INCORRECT_THICKNESS_PASSED:
            error_message = "Thickness must be a positive integer.\n";
            break;
        case INCORRECT_VALUE_PASSED:
            error_message = "One or more numeric parameters have invalid values.\n";
            break;
        case INCORRECT_AXIS_PASSED:
            error_message = "Invalid axis. Use x or y for concat, and x, y or xy for shift.\n";
            break;
        case SECOND_INPUT_IMAGE_ERROR:
            error_message = "Could not read the second input image, or its path conflicts with another file.\n";
            break;
        case INVALID_COMMAND_LINE_OPTION:
            error_message = "Unknown, duplicate, or malformed command-line option. Use --help for usage.\n";
            break;
        default:
            error_message = "Unknown error.\n";
            break;
    }
}
