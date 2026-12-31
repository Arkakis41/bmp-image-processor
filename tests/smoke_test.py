#!/usr/bin/env python3
"""Run CLI smoke tests against the bundled 24-bit BMP example."""

from __future__ import annotations

import shutil
import struct
import subprocess
import tempfile
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
BINARY = ROOT / "bmp-image-processor"
SAMPLE = ROOT / "examples" / "input" / "pixel-lab.bmp"
SECOND_SAMPLE = ROOT / "examples" / "input" / "second-scene.bmp"


def run_command(arguments: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [str(BINARY), *arguments],
        cwd=ROOT,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
    )


def bmp_dimensions(path: Path) -> tuple[int, int]:
    data = path.read_bytes()
    if len(data) < 54 or data[:2] != b"BM":
        raise AssertionError(f"{path.name} is not a valid BMP file")

    width, signed_height = struct.unpack_from("<ii", data, 18)
    bits_per_pixel = struct.unpack_from("<H", data, 28)[0]
    compression = struct.unpack_from("<I", data, 30)[0]
    if bits_per_pixel != 24 or compression != 0:
        raise AssertionError(f"{path.name} is not an uncompressed 24-bit BMP")

    return width, abs(signed_height)


def main() -> None:
    if not BINARY.exists():
        raise SystemExit("Build the project first by running `make`.")

    with tempfile.TemporaryDirectory(prefix="bmp-image-processor-") as temp_dir:
        temp = Path(temp_dir)
        input_image = temp / "input.bmp"
        second_image = temp / "second.bmp"
        shutil.copy2(SAMPLE, input_image)
        shutil.copy2(SECOND_SAMPLE, second_image)

        commands: list[tuple[str, list[str], tuple[int, int] | None]] = [
            ("inverse", ["--inverse", "--left_up", "10.10", "--right_down", "80.70"], None),
            ("gray", ["--gray", "--left_up", "10.10", "--right_down", "80.70"], None),
            ("resize", ["--resize", "--left", "2", "--right", "3", "--above", "4", "--below", "5", "--color", "12.34.56"], (389, 297)),
            ("line", ["--line", "--start", "10.10", "--end", "100.100", "--thickness", "3", "--color", "255.0.0"], None),
            ("paving", ["--paving", "--left_up", "10.10", "--right_down", "50.50"], None),
            ("outside", ["--outside_rect", "--left_up", "10.10", "--right_down", "80.70", "--color", "255.0.0"], None),
            ("rhombus", ["--rhombus", "--color", "0.255.0"], None),
            ("diag_mirror", ["--diag_mirror", "--left_up", "10.10", "--right_down", "100.120"], None),
            ("frame", ["--frame", "--size", "16", "--color", "255.255.255"], (416, 320)),
            ("compress", ["--compress", "--num", "3"], (128, 96)),
            ("blur", ["--blur", "--size", "4"], None),
            ("circle_pixel", ["--circle_pixel", "--size", "2", "--color", "0.0.0", "--circle_color", "255.0.0"], None),
            ("contrast", ["--contrast", "--alpha", "1.2", "--beta", "10"], None),
            ("gamma", ["--gamma", "--value", "0.8"], None),
            ("hsv", ["--hsv"], None),
            ("bitwise_threshold", ["--bitwise_threshold", "--op", "and", "--threshold_red", "-100", "--threshold_green", "100", "--threshold_blue", "200"], None),
            ("shift", ["--shift", "--step", "-12", "--axis", "xy"], None),
            ("square_rhombus", ["--square_rhombus", "--upper_vertex", "130.20", "--size", "30", "--fill_color", "0.0.255"], None),
            ("binarization", ["--binarization", "--threshold", "380"], None),
        ]

        for name, operation_arguments, expected_dimensions in commands:
            output = temp / f"{name}.bmp"
            result = run_command([*operation_arguments, "-i", str(input_image), "-o", str(output)])
            if result.returncode != 0:
                raise AssertionError(
                    f"Operation {name} failed ({result.returncode}): {result.stderr.strip()}"
                )
            dimensions = bmp_dimensions(output)
            if expected_dimensions is not None and dimensions != expected_dimensions:
                raise AssertionError(
                    f"Operation {name}: expected {expected_dimensions}, got {dimensions}"
                )

        concat_output = temp / "concat.bmp"
        concat_result = run_command([
            "--concat", "--input_second", str(second_image), "--axis", "x",
            "--color", "0.0.0", "-i", str(input_image), "-o", str(concat_output),
        ])
        if concat_result.returncode != 0:
            raise AssertionError(f"Operation concat failed: {concat_result.stderr.strip()}")
        if bmp_dimensions(concat_output) != (768, 288):
            raise AssertionError("Operation concat produced unexpected dimensions")

        concat_y_output = temp / "concat_y.bmp"
        concat_y_result = run_command([
            "--concat", "--input_second", str(second_image), "--axis", "y",
            "--color", "0.0.0", "-i", str(input_image), "-o", str(concat_y_output),
        ])
        if concat_y_result.returncode != 0:
            raise AssertionError(f"Vertical concat failed: {concat_y_result.stderr.strip()}")
        if bmp_dimensions(concat_y_output) != (384, 576):
            raise AssertionError("Vertical concat produced unexpected dimensions")

        info_result = run_command(["--info", "-i", str(input_image)])
        if info_result.returncode != 0 or "BMP Image Info" not in info_result.stdout:
            raise AssertionError("The --info command did not return BMP metadata")

        # A 1x1 BMP checks the blur boundary-reflection edge case.
        tiny = temp / "tiny.bmp"
        make_tiny_bmp(tiny)
        tiny_blur = temp / "tiny_blur.bmp"
        tiny_result = run_command(["--blur", "--size", "5", "-i", str(tiny), "-o", str(tiny_blur)])
        if tiny_result.returncode != 0 or bmp_dimensions(tiny_blur) != (1, 1):
            raise AssertionError("Blur failed on a 1x1 image")

        print("Smoke tests passed: 20 image operations, metadata output, and the 1x1 blur edge case.")


def make_tiny_bmp(path: Path) -> None:
    # 1x1, 24-bit BMP: one BGR pixel plus one padding byte.
    pixel_offset = 54
    file_size = 58
    file_header = struct.pack("<HIHHI", 0x4D42, file_size, 0, 0, pixel_offset)
    info_header = struct.pack(
        "<IiiHHIIiiII", 40, 1, 1, 1, 24, 0, 4, 2835, 2835, 0, 0
    )
    path.write_bytes(file_header + info_header + bytes((20, 40, 60, 0)))


if __name__ == "__main__":
    main()
