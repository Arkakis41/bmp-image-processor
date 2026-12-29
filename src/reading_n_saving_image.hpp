#pragma once

#include "my_class_bmp.hpp"
#include "image_processing_functions.hpp"

#include <string>

int reading_image(const std::string &image_name, BitmapFileHeader &bmfh, BitmapInfoHeader &bmih,
                  PixelMatrix &pixel_colors);
int saving_image(const std::string &image_name, BitmapFileHeader &bmfh, BitmapInfoHeader &bmih,
                 PixelMatrix &pixel_colors);
