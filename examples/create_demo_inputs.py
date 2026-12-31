#!/usr/bin/env python3
"""Create the two small 24-bit BMP fixtures used by the examples gallery.

Requires Pillow: python3 -m pip install Pillow
"""

from __future__ import annotations

from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

INPUT_DIR = Path(__file__).resolve().parent / "input"
WIDTH, HEIGHT = 384, 288


def load_fonts():
    candidates = (
        ("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 9),
        ("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 11),
        ("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 22),
    )
    fonts = []
    for path, size in candidates:
        try:
            fonts.append(ImageFont.truetype(path, size))
        except OSError:
            fonts.append(ImageFont.load_default())
    return fonts


def create_pixel_lab(font_small, font_label, font_title):
    image = Image.new("RGB", (WIDTH, HEIGHT))
    pixels = image.load()

    for y in range(HEIGHT):
        for x in range(WIDTH):
            horizontal = x / (WIDTH - 1)
            vertical = y / (HEIGHT - 1)
            pixels[x, y] = (
                int(17 + 22 * horizontal + 12 * vertical),
                int(22 + 15 * horizontal + 26 * vertical),
                int(58 + 42 * (1 - horizontal) + 32 * vertical),
            )

    draw = ImageDraw.Draw(image)
    for x in range(0, WIDTH, 24):
        draw.line((x, 0, x, HEIGHT), fill=(42, 54, 91), width=1)
    for y in range(0, HEIGHT, 24):
        draw.line((0, y, WIDTH, y), fill=(42, 54, 91), width=1)

    draw.rounded_rectangle((12, 12, 166, 45), radius=8,
                           fill=(13, 19, 42), outline=(110, 135, 205), width=1)
    draw.text((22, 18), "PIXEL LAB", font=font_title, fill=(245, 248, 255))
    draw.text((178, 23), "BMP / 24-bit / RGB test scene",
              font=font_small, fill=(202, 212, 242))

    draw.ellipse((35, 67, 151, 183), fill=(255, 166, 65),
                 outline=(255, 225, 160), width=4)
    draw.ellipse((59, 91, 127, 159), outline=(255, 242, 210), width=3)
    draw.arc((20, 52, 166, 198), start=200, end=340,
             fill=(255, 211, 121), width=3)

    draw.polygon([(18, 230), (94, 135), (163, 230)],
                 fill=(52, 185, 143), outline=(141, 246, 200))
    draw.polygon([(91, 230), (182, 112), (274, 230)],
                 fill=(45, 114, 198), outline=(126, 190, 255))
    draw.polygon([(186, 230), (261, 151), (350, 230)],
                 fill=(178, 83, 171), outline=(250, 158, 238))

    palette = [(255, 70, 90), (255, 155, 60), (245, 220, 70),
               (75, 210, 130), (50, 180, 235), (125, 105, 245)]
    for index, color in enumerate(palette):
        x = 18 + index * 25
        draw.rounded_rectangle((x, 244, x + 19, 266), radius=4, fill=color)

    for row in range(4):
        for column in range(5):
            color = (245, 245, 250) if (row + column) % 2 == 0 else (28, 35, 62)
            x0, y0 = 284 + column * 16, 105 + row * 16
            draw.rectangle((x0, y0, x0 + 15, y0 + 15), fill=color)
    draw.rounded_rectangle((278, 99, 367, 177), radius=7,
                           outline=(225, 230, 255), width=2)
    draw.text((282, 181), "CHECKER", font=font_label, fill=(225, 230, 255))

    # Pure magenta is intentionally used as the exact target for --circle_pixel.
    for center_x, center_y, radius in ((314, 216, 10), (350, 216, 7)):
        draw.ellipse((center_x - radius, center_y - radius,
                      center_x + radius, center_y + radius),
                     fill=(255, 0, 180), outline=(255, 220, 245), width=2)
    draw.text((273, 247), "TARGET: MAGENTA", font=font_small, fill=(255, 190, 235))

    draw.rectangle((177, 64, 209, 94), fill=(28, 220, 230),
                   outline=(235, 255, 255), width=2)
    draw.polygon([(220, 68), (251, 68), (236, 98)],
                 fill=(255, 90, 110), outline=(255, 220, 230))
    draw.line((12, 277, 371, 277), fill=(195, 205, 235), width=2)
    draw.text((14, 268), "384 x 288", font=font_small, fill=(225, 230, 255))

    image.save(INPUT_DIR / "pixel-lab.bmp")


def create_second_scene(font_small, font_label, _font_title):
    image = Image.new("RGB", (WIDTH, HEIGHT))
    pixels = image.load()

    for y in range(HEIGHT):
        for x in range(WIDTH):
            horizontal = x / (WIDTH - 1)
            vertical = y / (HEIGHT - 1)
            pixels[x, y] = (
                int(12 + 28 * vertical),
                int(65 + 95 * horizontal),
                int(48 + 34 * (1 - vertical)),
            )

    draw = ImageDraw.Draw(image)
    ribbons = [(255, 210, 74), (250, 128, 72), (237, 88, 125), (157, 105, 220)]
    for index, color in enumerate(ribbons):
        offset = index * 22
        draw.polygon([(0, 48 + offset), (WIDTH, offset),
                      (WIDTH, 35 + offset), (0, 83 + offset)], fill=color)

    for radius, color, width in (
        (94, (226, 250, 195), 5),
        (70, (110, 235, 180), 4),
        (45, (255, 239, 160), 4),
    ):
        draw.ellipse((192 - radius, 160 - radius, 192 + radius, 160 + radius),
                     outline=color, width=width)

    draw.polygon([(0, 235), (74, 145), (150, 235)],
                 fill=(17, 91, 117), outline=(142, 230, 226))
    draw.polygon([(105, 270), (220, 125), (330, 270)],
                 fill=(29, 130, 115), outline=(180, 246, 190))
    draw.rectangle((18, 195, 82, 258), fill=(246, 202, 75),
                   outline=(255, 246, 194), width=3)
    draw.rectangle((31, 208, 69, 246), fill=(58, 76, 115))

    palette = [(245, 80, 80), (245, 160, 50), (235, 220, 80),
               (90, 220, 140), (70, 190, 230)]
    for index, color in enumerate(palette):
        draw.rounded_rectangle((306, 202 + index * 13, 367, 211 + index * 13),
                               radius=3, fill=color)

    draw.rounded_rectangle((12, 12, 178, 42), radius=8,
                           fill=(9, 36, 44), outline=(172, 235, 207), width=1)
    draw.text((22, 18), "SECOND IMAGE", font=font_label, fill=(245, 255, 238))
    image.save(INPUT_DIR / "second-scene.bmp")


def main():
    INPUT_DIR.mkdir(parents=True, exist_ok=True)
    font_small, font_label, font_title = load_fonts()
    create_pixel_lab(font_small, font_label, font_title)
    create_second_scene(font_small, font_label, font_title)
    print(f"Created 24-bit BMP fixtures in: {INPUT_DIR}")


if __name__ == "__main__":
    main()
