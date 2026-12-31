# Examples / Примеры

This folder contains two purpose-made 24-bit BMP fixtures and the outputs of all image-processing operations.

В этой папке находятся две специально подготовленные 24-битные BMP-картинки и результаты работы всех операций обработки.

## Input images / Исходные изображения

<table>
<tr>
<td align="center" width="50%">
<a href="input/pixel-lab.bmp"><img src="previews/original.png" width="340" alt="Pixel Lab source image" /></a><br />
<b>Pixel Lab</b><br />
<a href="input/pixel-lab.bmp">Download BMP</a> · 384 × 288 px
</td>
<td align="center" width="50%">
<a href="input/second-scene.bmp"><img src="previews/second-source.png" width="340" alt="Second source image" /></a><br />
<b>Second Scene</b><br />
<a href="input/second-scene.bmp">Download BMP</a> · 384 × 288 px
</td>
</tr>
</table>

`pixel-lab.bmp` is a synthetic test scene with gradients, geometric shapes, a checkerboard, and exact magenta target pixels for the `--circle_pixel` operation. `second-scene.bmp` is used to demonstrate `--concat`.

`pixel-lab.bmp` — тестовая сцена с градиентами, геометрическими фигурами, шахматным узором и пикселями точного пурпурного цвета для `--circle_pixel`. `second-scene.bmp` используется для демонстрации `--concat`.

## Results gallery / Галерея результатов

[![Featured operations](previews/featured-gallery.png)](previews/gallery-overview.png)

[Open the full contact sheet](previews/gallery-overview.png) / [Открыть полную сводную картинку](previews/gallery-overview.png)

Each preview links to the corresponding full-resolution BMP output. PNG previews are included because they are displayed directly by GitHub; the actual program outputs are BMP files.

Каждое превью ведёт к соответствующему BMP-файлу полного размера. PNG используются только для отображения в GitHub; результаты самой программы сохранены в BMP.

<table>
<tr>
<td align="center" width="33%"><a href="output/01-inverse-region.bmp"><img src="previews/01-inverse-region.png" width="240" alt="Color inversion" /></a><br /><b>01. Color inversion</b><br /><a href="output/01-inverse-region.bmp">BMP output</a></td>
<td align="center" width="33%"><a href="output/02-grayscale-region.bmp"><img src="previews/02-grayscale-region.png" width="240" alt="Grayscale region" /></a><br /><b>02. Grayscale region</b><br /><a href="output/02-grayscale-region.bmp">BMP output</a></td>
<td align="center" width="33%"><a href="output/03-resize-padding.bmp"><img src="previews/03-resize-padding.png" width="240" alt="Resize with padding" /></a><br /><b>03. Resize / padding</b><br /><a href="output/03-resize-padding.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/04-resize-crop.bmp"><img src="previews/04-resize-crop.png" width="240" alt="Crop" /></a><br /><b>04. Crop</b><br /><a href="output/04-resize-crop.bmp">BMP output</a></td>
<td align="center"><a href="output/05-bresenham-line.bmp"><img src="previews/05-bresenham-line.png" width="240" alt="Bresenham line" /></a><br /><b>05. Bresenham line</b><br /><a href="output/05-bresenham-line.bmp">BMP output</a></td>
<td align="center"><a href="output/06-paving.bmp"><img src="previews/06-paving.png" width="240" alt="Paving" /></a><br /><b>06. Paving</b><br /><a href="output/06-paving.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/07-outside-rectangle.bmp"><img src="previews/07-outside-rectangle.png" width="240" alt="Outside rectangle fill" /></a><br /><b>07. Outside rectangle</b><br /><a href="output/07-outside-rectangle.bmp">BMP output</a></td>
<td align="center"><a href="output/08-rhombus.bmp"><img src="previews/08-rhombus.png" width="240" alt="Rhombus" /></a><br /><b>08. Rhombus</b><br /><a href="output/08-rhombus.bmp">BMP output</a></td>
<td align="center"><a href="output/09-diagonal-mirror.bmp"><img src="previews/09-diagonal-mirror.png" width="240" alt="Diagonal mirror" /></a><br /><b>09. Diagonal mirror</b><br /><a href="output/09-diagonal-mirror.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/10-frame.bmp"><img src="previews/10-frame.png" width="240" alt="Frame" /></a><br /><b>10. Frame</b><br /><a href="output/10-frame.bmp">BMP output</a></td>
<td align="center"><a href="output/11-compress.bmp"><img src="previews/11-compress.png" width="240" alt="Block compression" /></a><br /><b>11. Block averaging</b><br /><a href="output/11-compress.bmp">BMP output</a></td>
<td align="center"><a href="output/12-blur.bmp"><img src="previews/12-blur.png" width="240" alt="Blur" /></a><br /><b>12. Blur</b><br /><a href="output/12-blur.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/13-circle-pixel.bmp"><img src="previews/13-circle-pixel.png" width="240" alt="Circle pixel outline" /></a><br /><b>13. Circle pixel outline</b><br /><a href="output/13-circle-pixel.bmp">BMP output</a></td>
<td align="center"><a href="output/14-concat-x.bmp"><img src="previews/14-concat-x.png" width="240" alt="Horizontal concatenation" /></a><br /><b>14. Concat along X</b><br /><a href="output/14-concat-x.bmp">BMP output</a></td>
<td align="center"><a href="output/15-concat-y.bmp"><img src="previews/15-concat-y.png" width="240" alt="Vertical concatenation" /></a><br /><b>15. Concat along Y</b><br /><a href="output/15-concat-y.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/16-contrast.bmp"><img src="previews/16-contrast.png" width="240" alt="Contrast" /></a><br /><b>16. Contrast</b><br /><a href="output/16-contrast.bmp">BMP output</a></td>
<td align="center"><a href="output/17-gamma.bmp"><img src="previews/17-gamma.png" width="240" alt="Gamma correction" /></a><br /><b>17. Gamma correction</b><br /><a href="output/17-gamma.bmp">BMP output</a></td>
<td align="center"><a href="output/18-hsv-layout.bmp"><img src="previews/18-hsv-layout.png" width="240" alt="HSV channel layout" /></a><br /><b>18. HSV layout</b><br /><a href="output/18-hsv-layout.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/19-bitwise-threshold.bmp"><img src="previews/19-bitwise-threshold.png" width="240" alt="Bitwise threshold" /></a><br /><b>19. Bitwise threshold</b><br /><a href="output/19-bitwise-threshold.bmp">BMP output</a></td>
<td align="center"><a href="output/20-cyclic-shift.bmp"><img src="previews/20-cyclic-shift.png" width="240" alt="Cyclic shift" /></a><br /><b>20. Cyclic shift</b><br /><a href="output/20-cyclic-shift.bmp">BMP output</a></td>
<td align="center"><a href="output/21-square-rhombus.bmp"><img src="previews/21-square-rhombus.png" width="240" alt="Square rhombus" /></a><br /><b>21. Square rhombus</b><br /><a href="output/21-square-rhombus.bmp">BMP output</a></td>
</tr>
<tr>
<td align="center"><a href="output/22-binarization.bmp"><img src="previews/22-binarization.png" width="240" alt="Binarization" /></a><br /><b>22. Binarization</b><br /><a href="output/22-binarization.bmp">BMP output</a></td>
<td align="center"><a href="previews/gallery-overview.png"><img src="previews/gallery-overview.png" width="240" alt="All operations overview" /></a><br /><b>Gallery overview</b><br /><a href="previews/gallery-overview.png">Open PNG</a></td>
<td align="center"><a href="../README.md">Back to project README</a><br /><b>Project documentation</b></td>
</tr>
</table>

## Regenerate outputs / Повторное создание результатов

From the repository root:

```bash
make
./examples/generate_examples.sh
python3 examples/create_previews.py
```

The first command builds the application. The shell script runs all operations and writes the BMP files into `examples/output/`. The preview script converts those results to PNG and builds featured and full contact sheets; it requires Pillow.

Из корневой папки репозитория:

```bash
make
./examples/generate_examples.sh
python3 examples/create_previews.py
```

Скрипт `generate_examples.sh` выполняет все операции и сохраняет BMP в `examples/output/`. Скрипт `create_previews.py` создаёт PNG-превью, компактную подборку и полную картинку-обзор; для него требуется Pillow.

To recreate the two input fixtures as well:

```bash
python3 -m pip install Pillow
python3 examples/create_demo_inputs.py
```
