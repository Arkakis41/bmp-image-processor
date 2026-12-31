# BMP Image Processor

**C++17 command-line utility for processing uncompressed 24-bit BMP images.**

[Русская версия](#русская-версия) · [English version](#english-version) · [Examples gallery](examples/README.md)

[![Examples gallery preview](examples/previews/featured-gallery.png)](examples/README.md)

The repository combines the original programming coursework with additional image-processing tasks. It includes 20 image operations, a command-line interface, sample BMP inputs, generated output files, and smoke tests.

---

## Русская версия

### О проекте

**BMP Image Processor** — консольная утилита на C++17 для чтения, анализа и обработки BMP-изображений. Программа загружает пиксели в двумерный массив, выполняет одну выбранную операцию и сохраняет результат в отдельный BMP-файл.

Проект объединяет первоначальную курсовую работу и дополнительные задания по обработке изображений, которые ранее находились в отдельных версиях исходного кода.

Основные темы проекта: бинарные форматы, обработка пикселей, двумерные массивы на `std::vector`, CLI на `getopt_long`, геометрические преобразования, растровые алгоритмы и фильтры.

### Возможности

Программа выполняет **строго одну операцию за запуск**.

| Категория | Операция | Флаг |
|---|---|---|
| Базовые | Инверсия цветов в прямоугольной области | `--inverse` |
| Базовые | Перевод прямоугольной области в оттенки серого | `--gray` |
| Геометрия | Изменение размера с обрезкой или добавлением полей | `--resize` |
| Рисование | Отрисовка отрезка алгоритмом Брезенхема | `--line` |
| Геометрия | Замощение изображения выбранным фрагментом | `--paving` |
| Геометрия | Закрашивание области за пределами прямоугольника | `--outside_rect` |
| Геометрия | Отражение квадратной области по главной диагонали | `--diag_mirror` |
| Фигуры | Ромб с вершинами в серединах сторон изображения | `--rhombus` |
| Фигуры | Заполненный равносторонний ромб | `--square_rhombus` |
| Геометрия | Добавление рамки по четырём сторонам изображения | `--frame` |
| Геометрия | Циклический сдвиг изображения | `--shift` |
| Изменение разрешения | Уменьшение усреднением блоков | `--compress` |
| Композиция | Попиксельное чередование двух изображений | `--concat` |
| Фильтры | Размытие усредняющим квадратным окном | `--blur` |
| Фильтры | Обводка пикселей заданного цвета квадратной окрестностью | `--circle_pixel` |
| Цвет | Изменение контрастности | `--contrast` |
| Цвет | Гамма-коррекция | `--gamma` |
| Цвет | Преобразование RGB в специальное представление HSV | `--hsv` |
| Цвет | Побитовое преобразование каналов с порогами | `--bitwise_threshold` |
| Цвет | Бинаризация изображения | `--binarization` |

### Примеры работы

Для демонстрации используются две собственные тестовые картинки: [Pixel Lab](examples/input/pixel-lab.bmp) и [Second Scene](examples/input/second-scene.bmp). Галерея содержит превью всех операций и ссылки на BMP-файлы полного размера.

- **[Открыть галерею примеров](examples/README.md)**
- [Скрипт запуска всех операций](examples/generate_examples.sh)
- [Превью исходного изображения](examples/previews/original.png)
- [Все BMP-результаты](examples/output/)

Пример инвертирования области:

```bash
./bmp-image-processor --inverse \
    --left_up 24.24 --right_down 190.170 \
    --input examples/input/pixel-lab.bmp \
    --output inverted.bmp
```

Пример объединения двух изображений чередованием пикселей по горизонтали:

```bash
./bmp-image-processor --concat \
    --input_second examples/input/second-scene.bmp \
    --axis x --color 8.8.8 \
    --input examples/input/pixel-lab.bmp \
    --output combined.bmp
```

Для воспроизведения всей галереи после сборки выполните `./examples/generate_examples.sh` из корня репозитория.

### Поддерживаемый формат и координаты

Программа рассчитана на BMP-файлы со следующими характеристиками:

- 24 бита на пиксель (по 8 бит на цветовой канал);
- отсутствие сжатия (`BI_RGB`, `compression = 0`);
- один цветовой план (`planes = 1`);
- стандартный информационный заголовок BMP размером не менее 40 байт;
- пиксельные данные с выравниванием каждой строки до границы 4 байт.

При чтении учитывается порядок байтов BGR в файле. Внутри программы доступ к компонентам осуществляется через поля `r`, `g`, `b`. Поддерживаются как обычные BMP со строками снизу вверх, так и BMP с отрицательной высотой (top-down).

Начало координат находится в левом верхнем углу: `X` увеличивается вправо, `Y` — вниз. Координаты задаются в формате `X.Y`. Для прямоугольных областей левая и верхняя границы включаются, правая и нижняя используются как исключающие границы. Цвет задаётся в формате `R.G.B`, каждая компонента — от 0 до 255.

Полезные ссылки: [BITMAPFILEHEADER](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapfileheader) · [BITMAPINFOHEADER](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapinfoheader).

### Аргументы командной строки

Общие параметры:

| Параметр | Назначение |
|---|---|
| `-h`, `--help` | Вывести справку |
| `-I`, `--info` | Вывести информацию о BMP-файле |
| `-i FILE`, `--input FILE` | Указать входной BMP-файл |
| `-o FILE`, `--output FILE` | Указать выходной файл; по умолчанию `out.bmp` |

Имя входного файла также можно передать последним позиционным аргументом. Входной и выходной файлы должны иметь разные имена.

Краткие примеры операций:

| Флаг | Дополнительные параметры | Пример |
|---|---|---|
| `--inverse`, `--gray` | `--left_up X.Y --right_down X.Y` | `--inverse --left_up 20.20 --right_down 180.140` |
| `--resize` | `--left N --right N --above N --below N`; при расширении — `--color R.G.B` | `--resize --left 20 --right 20 --color 255.255.255` |
| `--line` | `--start X.Y --end X.Y --thickness N --color R.G.B` | `--line --start 10.10 --end 250.180 --thickness 5 --color 255.0.0` |
| `--paving` | `--left_up X.Y --right_down X.Y` | `--paving --left_up 24.24 --right_down 144.104` |
| `--outside_rect` | `--left_up X.Y --right_down X.Y --color R.G.B` | `--outside_rect --left_up 40.40 --right_down 200.160 --color 0.0.0` |
| `--diag_mirror` | `--left_up X.Y --right_down X.Y` | `--diag_mirror --left_up 20.20 --right_down 180.180` |
| `--rhombus` | `--color R.G.B` | `--rhombus --color 0.255.0` |
| `--square_rhombus` | `--upper_vertex X.Y --size N --fill_color R.G.B` | `--square_rhombus --upper_vertex 130.20 --size 60 --fill_color 0.0.255` |
| `--frame` | `--size N --color R.G.B` | `--frame --size 12 --color 255.255.255` |
| `--shift` | `--step N --axis x\|y\|xy` | `--shift --step -15 --axis xy` |
| `--compress` | `--num N` (`N > 1`) | `--compress --num 4` |
| `--concat` | `--input_second FILE --axis x\|y --color R.G.B` | `--concat --input_second second.bmp --axis x --color 0.0.0` |
| `--blur` | `--size N` | `--blur --size 5` |
| `--circle_pixel` | `--size N --color R.G.B --circle_color R.G.B` | `--circle_pixel --size 2 --color 255.0.180 --circle_color 0.255.255` |
| `--contrast` | `--alpha VALUE --beta N` | `--contrast --alpha 1.2 --beta 10` |
| `--gamma` | `--value VALUE` | `--gamma --value 0.8` |
| `--hsv` | — | `--hsv` |
| `--bitwise_threshold` | `--op and\|xor --threshold_red N --threshold_green N --threshold_blue N` | `--bitwise_threshold --op and --threshold_red 100 --threshold_green 100 --threshold_blue 150` |
| `--binarization` | `--threshold N` (`1..765`) | `--binarization --threshold 380` |

Подробные команды для всех операций собраны в [скрипте генерации примеров](examples/generate_examples.sh), а визуальные результаты — в [галерее](examples/README.md).

### Особенности отдельных операций

- **`--resize`**: положительные смещения добавляют поля, отрицательные обрезают соответствующие края. Если добавляется хотя бы один край, необходимо указать `--color`.
- **`--frame`**: добавляет рамку толщиной `size` пикселей с каждой стороны, поэтому ширина и высота увеличиваются на `2 * size`.
- **`--paving`**: выбранный прямоугольный фрагмент копируется и повторяется по всему изображению; исходные размеры сохраняются.
- **`--diag_mirror`**: если выбранная область не квадратная, она ограничивается квадратом со стороной, равной меньшей стороне исходной области.
- **`--shift`**: ось принимает `x`, `y` или `xy`. Положительный шаг перемещает изображение вправо и/или вниз, отрицательный — влево и/или вверх.
- **`--compress`**: каждый полный блок `num × num` заменяется средним цветом. Неполные блоки у правого и нижнего краёв отбрасываются; усреднение использует целочисленное деление.
- **`--concat`**: пиксели двух изображений чередуются по столбцам (`x`) или строкам (`y`). Недостающие пиксели заполняются цветом `--color`.
- **`--blur`**: используется квадратное окно `size × size`; чётное значение автоматически увеличивается на единицу. За границами применяется зеркальное отражение координат, среднее округляется до ближайшего целого.
- **`--circle_pixel`**: вокруг каждого пикселя точного заданного цвета закрашивается квадратная окрестность радиуса `size`; исходные пиксели целевого цвета сохраняются.
- **`--contrast`**: каждый канал преобразуется по формуле `floor(alpha * old + beta)` и ограничивается диапазоном 0..255.
- **`--gamma`**: каждый канал преобразуется по формуле `floor((old / 255)^value * 255)`.
- **`--bitwise_threshold`**: `--op` принимает `and` или `xor`. Сначала операция применяется к исходным RGB-каналам, затем результат независимо сравнивается с порогом каждого канала.
- **`--binarization`**: если сумма RGB-компонент не меньше `threshold`, пиксель становится белым; иначе — чёрным.
- **`--hsv`**: используется соглашение из задания: `R = V` (0..255), `G = S` (0..255), `B = H` (0..179). Это специальная раскладка каналов проекта, а не стандартное представление BMP для HSV.

### Сборка и запуск

Необходимы компилятор C++ с поддержкой C++17, GNU Make и реализация `getopt_long` (например, Linux, macOS или MSYS2). В проекте используются стандартные средства C++ и [GNU `getopt_long`](https://www.gnu.org/software/libc/manual/html_node/Getopt-Long-Options.html).

В Debian / Ubuntu:

```bash
sudo apt install build-essential
```

Клонирование и сборка:

```bash
git clone https://github.com/<username>/bmp-image-processor.git
cd bmp-image-processor
make
```

Примеры запуска:

```bash
./bmp-image-processor --help
./bmp-image-processor --info --input examples/input/pixel-lab.bmp
./bmp-image-processor --blur --size 5 \
    --input examples/input/pixel-lab.bmp --output blurred.bmp
```

Удаление результатов сборки:

```bash
make clean
```

Документация: [C++17 reference](https://en.cppreference.com/w/cpp/17.html) · [GNU Make manual](https://www.gnu.org/software/make/manual/).

### Структура репозитория

```text
bmp-image-processor/
├── src/                         # исходный код приложения
│   ├── main.cpp
│   ├── main_process.cpp/.hpp
│   ├── image_processing_functions.cpp/.hpp
│   ├── reading_n_saving_image.cpp/.hpp
│   ├── help_n_info.cpp/.hpp
│   ├── my_class_bmp.hpp
│   ├── my_options_CLI.hpp
│   └── my_error_list.hpp
├── examples/
│   ├── input/                   # исходные демонстрационные BMP
│   ├── output/                  # результаты операций в BMP
│   ├── previews/                # PNG-превью для GitHub
│   ├── generate_examples.sh
│   ├── create_demo_inputs.py
│   ├── create_previews.py
│   └── README.md                # галерея примеров
├── tests/
│   └── smoke_test.py
├── Makefile
├── .gitignore
└── README.md
```

### Тестирование

В репозитории есть smoke-тесты, проверяющие основные операции, чтение метаданных, размеры выходных файлов и граничный случай размытия изображения 1×1:

```bash
make
python3 tests/smoke_test.py
```

Тесты не заменяют исчерпывающую проверку каждого возможного изображения и набора параметров, но позволяют быстро проверить, что программа собирается и основные режимы запускаются.

### Ограничения и статус

- Поддерживаются только BMP с 24 битами на пиксель и без сжатия. PNG, JPEG, палитровые и сжатые BMP не поддерживаются.
- За один запуск можно выбрать только одну операцию.
- Некоторые параметры (`--color`, `--size`, `--axis`) используются несколькими операциями; их назначение зависит от выбранного действия.
- `--binarization` была добавлена при объединении по формулировке задания, поскольку отдельную реализацию этой функции среди сохранённых вариантов исходников обнаружить не удалось.
- Это учебный проект; при обработке больших изображений следует учитывать расход оперативной памяти и время выполнения.

---

## English version

### About

**BMP Image Processor** is a C++17 command-line utility for reading, inspecting, and processing BMP images. It loads pixels into a two-dimensional array, applies one selected operation, and saves the result as a separate BMP file.

The repository consolidates the original coursework project and additional image-processing tasks that were previously stored in separate source-code variants.

### Features

The application performs **exactly one operation per execution**.

| Category | Operation | Option |
|---|---|---|
| Basic | Invert colors in a rectangular region | `--inverse` |
| Basic | Convert a rectangular region to grayscale | `--gray` |
| Geometry | Resize by adding margins or cropping | `--resize` |
| Drawing | Draw a line using Bresenham's algorithm | `--line` |
| Geometry | Tile the image using a selected region | `--paving` |
| Geometry | Fill the area outside a rectangle | `--outside_rect` |
| Geometry | Mirror a square region across its main diagonal | `--diag_mirror` |
| Shapes | Draw a rhombus touching the image side midpoints | `--rhombus` |
| Shapes | Draw a filled equilateral rhombus | `--square_rhombus` |
| Geometry | Add a border on all four sides | `--frame` |
| Geometry | Apply a cyclic image shift | `--shift` |
| Resolution | Downsample by averaging blocks | `--compress` |
| Composition | Interleave pixels from two images | `--concat` |
| Filters | Apply a square averaging blur | `--blur` |
| Filters | Outline pixels matching a selected color | `--circle_pixel` |
| Color | Adjust contrast | `--contrast` |
| Color | Apply gamma correction | `--gamma` |
| Color | Convert RGB to the coursework HSV layout | `--hsv` |
| Color | Apply a bitwise operation and channel thresholds | `--bitwise_threshold` |
| Color | Convert the image to black and white | `--binarization` |

### Examples

The repository includes two purpose-made BMP fixtures: [Pixel Lab](examples/input/pixel-lab.bmp) and [Second Scene](examples/input/second-scene.bmp). The gallery contains previews for all operations and links to the full-size BMP outputs.

- **[Open the examples gallery](examples/README.md)**
- [Script that runs all operations](examples/generate_examples.sh)
- [Source image preview](examples/previews/original.png)
- [All BMP outputs](examples/output/)

Clickable gallery preview:

[![Open BMP examples](examples/previews/featured-gallery.png)](examples/README.md)

### Supported image format and coordinates

The program supports BMP files with 24 bits per pixel, no compression (`BI_RGB`), one color plane, and an information header of at least 40 bytes. Row padding to a 4-byte boundary is handled during reading and writing.

BMP pixels are stored as BGR bytes. The program accesses channels through the `r`, `g`, and `b` fields. Both bottom-up and top-down BMP images are supported.

The coordinate origin is the top-left corner: `X` grows to the right and `Y` grows downward. Coordinates use the `X.Y` syntax. Rectangle regions include the left and top boundaries and exclude the right and bottom boundaries. Colors use `R.G.B`, with each channel in the range 0..255.

References: [BITMAPFILEHEADER](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapfileheader) · [BITMAPINFOHEADER](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapinfoheader).

### Command-line options

General options:

| Option | Description |
|---|---|
| `-h`, `--help` | Print help |
| `-I`, `--info` | Display BMP metadata |
| `-i FILE`, `--input FILE` | Specify the input BMP file |
| `-o FILE`, `--output FILE` | Specify the output file; defaults to `out.bmp` |

The input filename may also be supplied as the last positional argument. Input and output filenames must be different.

| Operation | Required parameters |
|---|---|
| `--inverse`, `--gray` | `--left_up X.Y --right_down X.Y` |
| `--resize` | One or more of `--left N --right N --above N --below N`; `--color R.G.B` is required when adding margins |
| `--line` | `--start X.Y --end X.Y --thickness N --color R.G.B` |
| `--paving`, `--diag_mirror` | `--left_up X.Y --right_down X.Y` |
| `--outside_rect` | `--left_up X.Y --right_down X.Y --color R.G.B` |
| `--rhombus` | `--color R.G.B` |
| `--square_rhombus` | `--upper_vertex X.Y --size N --fill_color R.G.B` |
| `--frame` | `--size N --color R.G.B` |
| `--shift` | `--step N --axis x\|y\|xy` |
| `--compress` | `--num N` (`N > 1`) |
| `--concat` | `--input_second FILE --axis x\|y --color R.G.B` |
| `--blur` | `--size N` |
| `--circle_pixel` | `--size N --color R.G.B --circle_color R.G.B` |
| `--contrast` | `--alpha VALUE --beta N` |
| `--gamma` | `--value VALUE` |
| `--hsv` | No additional parameters |
| `--bitwise_threshold` | `--op and\|xor --threshold_red N --threshold_green N --threshold_blue N` |
| `--binarization` | `--threshold N` (`1..765`) |

The [example generation script](examples/generate_examples.sh) contains complete executable command lines for every operation.

### Operation notes

- **`--resize`**: positive offsets add margins; negative offsets crop the corresponding sides. `--color` is required when any margin is added.
- **`--frame`**: adds a border of `size` pixels on every side, increasing width and height by `2 * size`.
- **`--paving`**: copies the selected rectangle and repeats it over the image without changing the original dimensions.
- **`--diag_mirror`**: a non-square selection is reduced to a square using the smaller side length, starting at the selected top-left corner.
- **`--shift`**: axis is `x`, `y`, or `xy`. Positive steps move pixels right and/or down; negative steps move them left and/or up.
- **`--compress`**: each complete `num × num` block is replaced by its average color. Incomplete blocks at the right and bottom edges are discarded; channel averages use integer division.
- **`--concat`**: pixels from two images are interleaved by columns (`x`) or rows (`y`). Missing pixels are filled with `--color`.
- **`--blur`**: uses a `size × size` square window; an even size is increased by one. Coordinates outside the image are mirrored, and averages are rounded to the nearest integer.
- **`--circle_pixel`**: paints a square neighborhood of radius `size` around each pixel matching the target color; the original matching pixels are preserved.
- **`--contrast`**: each channel becomes `floor(alpha * old + beta)` and is clamped to 0..255.
- **`--gamma`**: each channel becomes `floor((old / 255)^value * 255)`.
- **`--bitwise_threshold`**: `--op` accepts `and` or `xor`. The bitwise operation is applied to the original RGB channels, then compared independently with each channel threshold.
- **`--binarization`**: a pixel becomes white when the sum of its RGB channels is greater than or equal to `threshold`; otherwise it becomes black.
- **`--hsv`**: follows the coursework-specific layout `R = V` (0..255), `G = S` (0..255), `B = H` (0..179). This is a project-specific channel convention, not a standard BMP HSV encoding.

### Build and run

Requirements: a C++ compiler with C++17 support, GNU Make, and an implementation of `getopt_long` (for example, Linux, macOS, or MSYS2). The project uses standard C++ facilities and [GNU `getopt_long`](https://www.gnu.org/software/libc/manual/html_node/Getopt-Long-Options.html).

On Debian / Ubuntu:

```bash
sudo apt install build-essential
```

Clone and build:

```bash
git clone https://github.com/<username>/bmp-image-processor.git
cd bmp-image-processor
make
```

Run the application:

```bash
./bmp-image-processor --help
./bmp-image-processor --info --input examples/input/pixel-lab.bmp
./bmp-image-processor --blur --size 5 \
    --input examples/input/pixel-lab.bmp --output blurred.bmp
```

Clean build artifacts:

```bash
make clean
```

References: [C++17 reference](https://en.cppreference.com/w/cpp/17.html) · [GNU Make manual](https://www.gnu.org/software/make/manual/).

### Repository structure

```text
bmp-image-processor/
├── src/                         # application source code
│   ├── main.cpp
│   ├── main_process.cpp/.hpp
│   ├── image_processing_functions.cpp/.hpp
│   ├── reading_n_saving_image.cpp/.hpp
│   ├── help_n_info.cpp/.hpp
│   ├── my_class_bmp.hpp
│   ├── my_options_CLI.hpp
│   └── my_error_list.hpp
├── examples/
│   ├── input/                   # sample BMP inputs
│   ├── output/                  # generated BMP results
│   ├── previews/                # PNG previews for GitHub
│   ├── generate_examples.sh
│   ├── create_demo_inputs.py
│   ├── create_previews.py
│   └── README.md                # examples gallery
├── tests/
│   └── smoke_test.py
├── Makefile
├── .gitignore
└── README.md
```

### Testing

The repository contains smoke tests for the main operations, BMP metadata output, output dimensions, and the 1×1 blur boundary case:

```bash
make
python3 tests/smoke_test.py
```

These tests provide a quick regression check; they are not an exhaustive proof of correctness for every image and parameter combination.

### Limitations and status

- Only uncompressed 24-bit BMP files are supported. PNG, JPEG, paletted BMP, and compressed BMP files are not supported.
- Exactly one operation can be selected per run.
- Some parameters (`--color`, `--size`, and `--axis`) are shared by multiple operations; their meaning depends on the selected action.
- `--binarization` was added during consolidation from the coursework specification because no separate implementation was found among the archived source variants.
- This is an educational project; large images may require considerable memory and processing time.

---

## References

- [Microsoft Learn — BITMAPFILEHEADER](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapfileheader)
- [Microsoft Learn — BITMAPINFOHEADER](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapinfoheader)
- [GNU C Library — Getopt Long Options](https://www.gnu.org/software/libc/manual/html_node/Getopt-Long-Options.html)
- [Bresenham's line algorithm](https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm)
- [cppreference — C++17](https://en.cppreference.com/w/cpp/17.html)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
