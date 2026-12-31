#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="${ROOT}/bmp-image-processor"
INPUT="${ROOT}/examples/input/pixel-lab.bmp"
SECOND="${ROOT}/examples/input/second-scene.bmp"
OUT="${ROOT}/examples/output"

if [[ ! -x "${BIN}" ]]; then
    echo "Executable not found. Run 'make' in the repository root first." >&2
    exit 1
fi

mkdir -p "${OUT}"

"${BIN}" --inverse --left_up 24.24 --right_down 190.170 -i "${INPUT}" -o "${OUT}/01-inverse-region.bmp"
"${BIN}" --gray --left_up 192.24 --right_down 360.170 -i "${INPUT}" -o "${OUT}/02-grayscale-region.bmp"
"${BIN}" --resize --left 32 --right 32 --above 24 --below 24 --color 15.22.55 -i "${INPUT}" -o "${OUT}/03-resize-padding.bmp"
"${BIN}" --resize --left -28 --right -28 --above -20 --below -20 -i "${INPUT}" -o "${OUT}/04-resize-crop.bmp"
"${BIN}" --line --start 18.260 --end 365.42 --thickness 7 --color 255.245.80 -i "${INPUT}" -o "${OUT}/05-bresenham-line.bmp"
"${BIN}" --paving --left_up 24.24 --right_down 144.104 -i "${INPUT}" -o "${OUT}/06-paving.bmp"
"${BIN}" --outside_rect --left_up 54.42 --right_down 330.244 --color 12.18.35 -i "${INPUT}" -o "${OUT}/07-outside-rectangle.bmp"
"${BIN}" --rhombus --color 255.125.45 -i "${INPUT}" -o "${OUT}/08-rhombus.bmp"
"${BIN}" --diag_mirror --left_up 28.30 --right_down 188.190 -i "${INPUT}" -o "${OUT}/09-diagonal-mirror.bmp"
"${BIN}" --frame --size 16 --color 250.225.170 -i "${INPUT}" -o "${OUT}/10-frame.bmp"
"${BIN}" --compress --num 3 -i "${INPUT}" -o "${OUT}/11-compress.bmp"
"${BIN}" --blur --size 11 -i "${INPUT}" -o "${OUT}/12-blur.bmp"
"${BIN}" --circle_pixel --size 3 --color 255.0.180 --circle_color 0.255.255 -i "${INPUT}" -o "${OUT}/13-circle-pixel.bmp"
"${BIN}" --concat --input_second "${SECOND}" --axis x --color 8.8.8 -i "${INPUT}" -o "${OUT}/14-concat-x.bmp"
"${BIN}" --concat --input_second "${SECOND}" --axis y --color 8.8.8 -i "${INPUT}" -o "${OUT}/15-concat-y.bmp"
"${BIN}" --contrast --alpha 1.35 --beta -20 -i "${INPUT}" -o "${OUT}/16-contrast.bmp"
"${BIN}" --gamma --value 0.65 -i "${INPUT}" -o "${OUT}/17-gamma.bmp"
"${BIN}" --hsv -i "${INPUT}" -o "${OUT}/18-hsv-layout.bmp"
"${BIN}" --bitwise_threshold --op and --threshold_red=-1 --threshold_green=90 --threshold_blue=160 -i "${INPUT}" -o "${OUT}/19-bitwise-threshold.bmp"
"${BIN}" --shift --step 56 --axis xy -i "${INPUT}" -o "${OUT}/20-cyclic-shift.bmp"
"${BIN}" --square_rhombus --upper_vertex 192.28 --size 130 --fill_color 20.230.145 -i "${INPUT}" -o "${OUT}/21-square-rhombus.bmp"
"${BIN}" --binarization --threshold 390 -i "${INPUT}" -o "${OUT}/22-binarization.bmp"

echo "Generated 22 BMP examples in ${OUT}"
