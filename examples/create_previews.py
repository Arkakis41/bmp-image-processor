#!/usr/bin/env python3
"""Create PNG previews and a contact sheet for the BMP example gallery.

Requires Pillow: python3 -m pip install Pillow
"""

from __future__ import annotations

from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

EXAMPLES_DIR = Path(__file__).resolve().parent
INPUT_DIR = EXAMPLES_DIR / "input"
OUTPUT_DIR = EXAMPLES_DIR / "output"
PREVIEW_DIR = EXAMPLES_DIR / "previews"

GALLERY_ITEMS = [
    ("original", "input/pixel-lab.bmp"),
    ("01-inverse-region", "output/01-inverse-region.bmp"),
    ("02-grayscale-region", "output/02-grayscale-region.bmp"),
    ("03-resize-padding", "output/03-resize-padding.bmp"),
    ("04-resize-crop", "output/04-resize-crop.bmp"),
    ("05-bresenham-line", "output/05-bresenham-line.bmp"),
    ("06-paving", "output/06-paving.bmp"),
    ("07-outside-rectangle", "output/07-outside-rectangle.bmp"),
    ("08-rhombus", "output/08-rhombus.bmp"),
    ("09-diagonal-mirror", "output/09-diagonal-mirror.bmp"),
    ("10-frame", "output/10-frame.bmp"),
    ("11-compress", "output/11-compress.bmp"),
    ("12-blur", "output/12-blur.bmp"),
    ("13-circle-pixel", "output/13-circle-pixel.bmp"),
    ("14-concat-x", "output/14-concat-x.bmp"),
    ("15-concat-y", "output/15-concat-y.bmp"),
    ("16-contrast", "output/16-contrast.bmp"),
    ("17-gamma", "output/17-gamma.bmp"),
    ("18-hsv-layout", "output/18-hsv-layout.bmp"),
    ("19-bitwise-threshold", "output/19-bitwise-threshold.bmp"),
    ("20-cyclic-shift", "output/20-cyclic-shift.bmp"),
    ("21-square-rhombus", "output/21-square-rhombus.bmp"),
    ("22-binarization", "output/22-binarization.bmp"),
]


def get_font(size: int, bold: bool = False):
    file_name = "DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf"
    path = Path("/usr/share/fonts/truetype/dejavu") / file_name
    try:
        return ImageFont.truetype(str(path), size)
    except OSError:
        return ImageFont.load_default()


def main():
    PREVIEW_DIR.mkdir(parents=True, exist_ok=True)

    for name, relative_path in GALLERY_ITEMS:
        source = EXAMPLES_DIR / relative_path
        if not source.exists():
            raise FileNotFoundError(f"Missing example output: {source}")
        Image.open(source).convert("RGB").save(PREVIEW_DIR / f"{name}.png", optimize=True)

    # Also add the second concat input to the preview directory.
    Image.open(INPUT_DIR / "second-scene.bmp").convert("RGB").save(
        PREVIEW_DIR / "second-source.png", optimize=True
    )

    cell_width, cell_height, columns = 240, 190, 3
    rows = (len(GALLERY_ITEMS) + columns - 1) // columns
    sheet = Image.new("RGB", (columns * cell_width, rows * cell_height), (20, 24, 36))
    draw = ImageDraw.Draw(sheet)
    label_font = get_font(11)

    for index, (name, _relative_path) in enumerate(GALLERY_ITEMS):
        preview = Image.open(PREVIEW_DIR / f"{name}.png").convert("RGB")
        preview.thumbnail((cell_width - 18, cell_height - 42), Image.Resampling.LANCZOS)
        column, row = index % columns, index // columns
        x = column * cell_width + (cell_width - preview.width) // 2
        y = row * cell_height + 8
        sheet.paste(preview, (x, y))
        label = name.replace("-", " ")
        draw.text((column * cell_width + 10, row * cell_height + cell_height - 26),
                  label, font=label_font, fill=(238, 242, 255))

    sheet.save(PREVIEW_DIR / "gallery-overview.png", optimize=True)

    featured_names = [
        "original", "05-bresenham-line", "06-paving",
        "12-blur", "14-concat-x", "22-binarization",
    ]
    featured_columns, featured_cell_width, featured_cell_height = 3, 240, 190
    featured_rows = (len(featured_names) + featured_columns - 1) // featured_columns
    featured = Image.new(
        "RGB",
        (featured_columns * featured_cell_width, featured_rows * featured_cell_height),
        (20, 24, 36),
    )
    featured_draw = ImageDraw.Draw(featured)

    for index, name in enumerate(featured_names):
        preview = Image.open(PREVIEW_DIR / f"{name}.png").convert("RGB")
        preview.thumbnail((featured_cell_width - 18, featured_cell_height - 42), Image.Resampling.LANCZOS)
        column, row = index % featured_columns, index // featured_columns
        x = column * featured_cell_width + (featured_cell_width - preview.width) // 2
        y = row * featured_cell_height + 8
        featured.paste(preview, (x, y))
        featured_draw.text(
            (column * featured_cell_width + 10, row * featured_cell_height + featured_cell_height - 26),
            name.replace("-", " "), font=label_font, fill=(238, 242, 255),
        )

    featured.save(PREVIEW_DIR / "featured-gallery.png", optimize=True)
    print(f"Created PNG previews in: {PREVIEW_DIR}")


if __name__ == "__main__":
    main()
