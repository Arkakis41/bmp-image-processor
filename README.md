# BMP Image Processor

**C++17 command-line utility for processing uncompressed 24-bit BMP images.**

The project brings together a set of image-processing operations originally developed as separate coursework extensions. It supports color transformations, geometric operations, drawing, image composition, resizing, and spatial filters.

Программа также имеет русскоязычную документацию ниже.

---

## Русская версия

### О проекте

**BMP Image Processor** — консольная утилита на C++17 для обработки изображений формата BMP. Программа читает 24-битные BMP-файлы без сжатия, загружает пиксели в двумерный массив, выполняет выбранную операцию и сохраняет результат в отдельный файл.

Проект объединяет первоначальную курсовую работу и дополнительные задания, которые ранее находились в отдельных версиях исходного кода.

Основные темы проекта:

- работа с бинарным форматом BMP и его заголовками;
- хранение и изменение пикселей изображения;
- динамические двумерные массивы на основе `std::vector`;
- обработка аргументов командной строки через `getopt_long`;
- геометрические преобразования и растровые алгоритмы;
- фильтры и преобразования цветовых каналов;
- сборка проекта с помощью `make`.

### Возможности

Программа выполняет строго одну операцию за запуск.

| Категория | Операция | Флаг |
|---|---|---|
| Базовые | Инверсия цветов в прямоугольной области | `--inverse` |
| Базовые | Перевод прямоугольной области в оттенки серого | `--gray` |
| Базовые | Изменение размера с обрезкой или добавлением полей | `--resize` |
| Рисование | Отрисовка отрезка алгоритмом Брезенхема | `--line` |
| Геометрия | Замощение изображения выбранным фрагментом | `--paving` |
| Геометрия | Закрашивание области за пределами прямоугольника | `--outside_rect` |
| Геометрия | Отражение квадратной области по главной диагонали | `--diag_mirror` |
| Фигуры | Рисование ромба с вершинами в серединах сторон изображения | `--rhombus` |
| Фигуры | Рисование заполненного равностороннего ромба | `--square_rhombus` |
| Геометрия | Добавление рамки по четырём сторонам изображения | `--frame` |
| Геометрия | Циклический сдвиг изображения | `--shift` |
| Изменение разрешения | Уменьшение изображения усреднением блоков | `--compress` |
| Изменение разрешения | Попиксельное чередование двух изображений | `--concat` |
| Фильтры | Размытие усредняющим квадратным окном | `--blur` |
| Фильтры | Обводка пикселей заданного цвета квадратной окрестностью | `--circle_pixel` |
| Цветовые преобразования | Изменение контрастности | `--contrast` |
| Цветовые преобразования | Гамма-коррекция | `--gamma` |
| Цветовые преобразования | Преобразование RGB в специальное представление HSV | `--hsv` |
| Цветовые преобразования | Побитовое преобразование каналов с порогами | `--bitwise_threshold` |
| Цветовые преобразования | Бинаризация изображения | `--binarization` |

### Формат изображения и координаты

Поддерживаются BMP-файлы со следующими характеристиками:

- глубина цвета — 24 бита;
- сжатие отсутствует (`BI_RGB`, `compression = 0`);
- пиксели хранятся в порядке BGR;
- при чтении и записи учитывается выравнивание строк до границы 4 байт.

Начало координат находится в левом верхнем углу изображения: `X` увеличивается вправо, `Y` — вниз. Координаты прямоугольных областей задаются в формате `X.Y`. Левая верхняя граница включается в область, правая нижняя используется как исключающая граница.

Цвета задаются в формате `R.G.B`; каждая компонента должна находиться в диапазоне от 0 до 255.

### Параметры командной строки

Общие параметры:

| Параметр | Назначение |
|---|---|
| `-h`, `--help` | Вывести справку |
| `-I`, `--info` | Вывести информацию о BMP-файле |
| `-i`, `--input FILE` | Указать входной BMP-файл |
| `-o`, `--output FILE` | Указать выходной файл; по умолчанию `out.bmp` |

Вместо `--input` имя входного файла можно передать последним позиционным аргументом.

#### Базовые операции

**Инверсия и grayscale** используют общие параметры:

```bash
./bmp-image-processor --inverse --left_up 20.20 --right_down 180.140 input.bmp
./bmp-image-processor --gray --left_up 20.20 --right_down 180.140 input.bmp
```

**Изменение размера** задаётся смещениями каждой стороны. Положительное значение добавляет пиксели, отрицательное обрезает изображение. При добавлении полей необходимо указать цвет:

```bash
./bmp-image-processor --resize --left 20 --right 20 --above 10 --below 10 \
    --color 255.255.255 input.bmp -o resized.bmp
```

**Рисование отрезка**:

```bash
./bmp-image-processor --line --start 10.10 --end 250.180 \
    --thickness 5 --color 255.0.0 input.bmp -o line.bmp
```

#### Геометрические операции и фигуры

```bash
# Замостить изображение выбранной областью
./bmp-image-processor --paving --left_up 20.20 --right_down 100.100 input.bmp

# Закрасить всё вне выбранного прямоугольника
./bmp-image-processor --outside_rect --left_up 40.40 --right_down 200.160 \
    --color 0.0.0 input.bmp

# Отразить квадратную область по главной диагонали
./bmp-image-processor --diag_mirror --left_up 20.20 --right_down 180.180 input.bmp

# Нарисовать ромб, вершины которого находятся в серединах сторон изображения
./bmp-image-processor --rhombus --color 0.255.0 input.bmp

# Нарисовать заполненный равносторонний ромб
./bmp-image-processor --square_rhombus --upper_vertex 130.20 \
    --size 60 --fill_color 0.0.255 input.bmp

# Добавить рамку толщиной 12 пикселей со всех сторон
./bmp-image-processor --frame --size 12 --color 255.255.255 input.bmp

# Циклический сдвиг по обеим осям
./bmp-image-processor --shift --step -15 --axis xy input.bmp
```

Для `--shift` ось принимает значения `x`, `y` или `xy`. Положительный шаг перемещает изображение вправо и/или вниз; отрицательный — влево и/или вверх.

#### Изменение разрешения и объединение изображений

```bash
# Уменьшить изображение: каждый блок 4x4 заменяется средним цветом
./bmp-image-processor --compress --num 4 input.bmp -o smaller.bmp

# Чередовать пиксели двух изображений по горизонтали
./bmp-image-processor --concat --input_second second.bmp --axis x \
    --color 0.0.0 first.bmp -o combined.bmp
```

Для `--concat` ось принимает `x` или `y`. Области, для которых в одном из изображений нет соответствующих пикселей, заполняются цветом `--color`.

#### Фильтры

```bash
# Размытие квадратным окном 5x5
./bmp-image-processor --blur --size 5 input.bmp -o blurred.bmp

# Обвести пиксели заданного цвета
./bmp-image-processor --circle_pixel --size 2 --color 255.0.0 \
    --circle_color 0.0.255 input.bmp -o outlined.bmp
```

Для `--blur` чётное значение `--size` автоматически увеличивается на единицу. На границах изображения используется зеркальное отражение координат. Усреднённые значения округляются до ближайшего целого.

В реализации `--circle_pixel` параметр `--size` задаёт радиус квадратной окрестности вокруг каждого найденного пикселя; сами пиксели исходного целевого цвета сохраняются.

#### Цветовые преобразования

```bash
# Изменение контрастности: new = alpha * old + beta
./bmp-image-processor --contrast --alpha 1.2 --beta 10 input.bmp

# Гамма-коррекция
./bmp-image-processor --gamma --value 0.8 input.bmp

# Преобразование в специальное представление HSV
./bmp-image-processor --hsv input.bmp

# Побитовая операция над каналами с отдельными порогами
./bmp-image-processor --bitwise_threshold --op and \
    --threshold_red 100 --threshold_green 100 --threshold_blue 150 input.bmp

# Бинаризация по сумме RGB-компонент
./bmp-image-processor --binarization --threshold 380 input.bmp
```

Для `--bitwise_threshold` параметр `--op` принимает `and` или `xor`. Сначала вычисляется побитовая операция над тремя исходными каналами, затем полученное значение независимо сравнивается с порогами красного, зелёного и синего каналов.

Для `--binarization` сумма трёх цветовых компонент сравнивается с `--threshold`: результатом становится белый пиксель при сумме, большей или равной порогу, и чёрный пиксель в противном случае.

В варианте HSV, предусмотренном заданием, каналы сохраняются следующим образом: `R = V` в диапазоне 0..255, `G = S` в диапазоне 0..255, `B = H` в диапазоне 0..179. Это специальная договорённость проекта, а не стандартное представление BMP для HSV.

### Сборка и запуск

Необходимы компилятор C++ с поддержкой C++17, GNU Make и реализация `getopt_long` (например, в Linux, macOS или MSYS2).

```bash
git clone https://github.com/<username>/bmp-image-processor.git
cd bmp-image-processor
make
```

Запуск:

```bash
./bmp-image-processor --help
./bmp-image-processor --info examples/rack.bmp
./bmp-image-processor --blur --size 5 examples/rack.bmp -o blurred.bmp
```

Удаление результатов сборки:

```bash
make clean
```

### Структура проекта

```text
bmp-image-processor/
├── src/
│   ├── main.cpp
│   ├── main_process.cpp
│   ├── main_process.hpp
│   ├── image_processing_functions.cpp
│   ├── image_processing_functions.hpp
│   ├── reading_n_saving_image.cpp
│   ├── reading_n_saving_image.hpp
│   ├── help_n_info.cpp
│   ├── help_n_info.hpp
│   ├── my_class_bmp.hpp
│   ├── my_error_list.hpp
│   └── my_options_CLI.hpp
├── examples/
│   └── rack.bmp
├── tests/
│   └── smoke_test.py
├── Makefile
├── .gitignore
└── README.md
```

### Тестирование

В репозитории есть smoke-тесты для проверки сборки и запуска основных операций на демонстрационном BMP-файле:

```bash
make
python3 tests/smoke_test.py
```

### Ограничения и статус

- Поддерживается только несжатый 24-битный BMP; PNG, JPEG, палитровые и сжатые BMP не поддерживаются.
- За один запуск выполняется только одна операция.
- Некоторые операции используют параметры с одинаковыми именами (`--color`, `--size`, `--axis`); их назначение определяется выбранной операцией.
- `--binarization` добавлена при объединении по формулировке задания, поскольку отдельная реализация этой функции не обнаружилась в архиве исходных версий.
- Это учебный проект; перед использованием на больших или недоверенных изображениях стоит учитывать ограничения по объёму памяти и времени обработки.

---

## English version

### About

**BMP Image Processor** is a C++17 command-line utility for processing BMP images. It reads uncompressed 24-bit BMP files, loads pixels into a two-dimensional array, applies one selected operation, and writes the result to a separate file.

The repository consolidates the original coursework project and a collection of additional image-processing tasks that were previously stored in separate source-code variants.

The project covers:

- binary BMP structure and header handling;
- pixel-level image manipulation;
- dynamic two-dimensional arrays using `std::vector`;
- command-line parsing with `getopt_long`;
- geometric transformations and raster drawing algorithms;
- image filters and color-channel transformations;
- building with `make`.

### Features

Exactly one image operation is selected per program run.

| Category | Operation | Flag |
|---|---|---|
| Basic | Invert colors in a rectangular region | `--inverse` |
| Basic | Convert a rectangular region to grayscale | `--gray` |
| Basic | Resize by cropping or adding margins | `--resize` |
| Drawing | Draw a line using Bresenham's algorithm | `--line` |
| Geometry | Tile the image using a selected region | `--paving` |
| Geometry | Fill the area outside a rectangle | `--outside_rect` |
| Geometry | Mirror a square region across its main diagonal | `--diag_mirror` |
| Shapes | Draw a rhombus whose vertices touch the side midpoints | `--rhombus` |
| Shapes | Draw a filled square rhombus | `--square_rhombus` |
| Geometry | Add a border around all four sides | `--frame` |
| Geometry | Apply a cyclic image shift | `--shift` |
| Resolution | Downsample by averaging pixel blocks | `--compress` |
| Resolution | Interleave pixels from two images | `--concat` |
| Filters | Apply a square averaging blur | `--blur` |
| Filters | Outline pixels matching a selected color using a square neighborhood | `--circle_pixel` |
| Color transforms | Adjust contrast | `--contrast` |
| Color transforms | Apply gamma correction | `--gamma` |
| Color transforms | Convert RGB values to the coursework HSV layout | `--hsv` |
| Color transforms | Apply a bitwise channel operation and thresholds | `--bitwise_threshold` |
| Color transforms | Convert the image to black and white | `--binarization` |

### Image format and coordinates

Supported input files:

- 24-bit BMP;
- uncompressed `BI_RGB` data (`compression = 0`);
- BGR pixel storage;
- row padding aligned to a 4-byte boundary.

The coordinate origin is at the top-left corner: `X` increases to the right and `Y` increases downward. Rectangle coordinates use the `X.Y` format. The top-left boundary is included; the bottom-right boundary is exclusive.

Colors use the `R.G.B` format, with each component in the range 0..255.

### Command-line options

General options:

| Option | Description |
|---|---|
| `-h`, `--help` | Print help |
| `-I`, `--info` | Display BMP file information |
| `-i`, `--input FILE` | Specify the input BMP file |
| `-o`, `--output FILE` | Specify the output file; defaults to `out.bmp` |

The input filename may also be supplied as the last positional argument instead of using `--input`.

#### Basic operations

```bash
# Invert a rectangular region
./bmp-image-processor --inverse --left_up 20.20 --right_down 180.140 input.bmp

# Convert a rectangular region to grayscale
./bmp-image-processor --gray --left_up 20.20 --right_down 180.140 input.bmp

# Add or remove margins; positive values add pixels and negative values crop
./bmp-image-processor --resize --left 20 --right 20 --above 10 --below 10 \
    --color 255.255.255 input.bmp -o resized.bmp

# Draw a line segment
./bmp-image-processor --line --start 10.10 --end 250.180 \
    --thickness 5 --color 255.0.0 input.bmp -o line.bmp
```

#### Geometry and shapes

```bash
# Tile the image using a selected region
./bmp-image-processor --paving --left_up 20.20 --right_down 100.100 input.bmp

# Fill everything outside a selected rectangle
./bmp-image-processor --outside_rect --left_up 40.40 --right_down 200.160 \
    --color 0.0.0 input.bmp

# Mirror a square region across its main diagonal
./bmp-image-processor --diag_mirror --left_up 20.20 --right_down 180.180 input.bmp

# Draw a rhombus touching the side midpoints
./bmp-image-processor --rhombus --color 0.255.0 input.bmp

# Draw a filled square rhombus
./bmp-image-processor --square_rhombus --upper_vertex 130.20 \
    --size 60 --fill_color 0.0.255 input.bmp

# Add a border on all four sides
./bmp-image-processor --frame --size 12 --color 255.255.255 input.bmp

# Apply a cyclic shift on both axes
./bmp-image-processor --shift --step -15 --axis xy input.bmp
```

For `--shift`, the axis can be `x`, `y`, or `xy`. A positive step moves the image to the right and/or downward; a negative step moves it left and/or upward.

#### Resolution and image composition

```bash
# Downsample: replace every 4x4 block with its average color
./bmp-image-processor --compress --num 4 input.bmp -o smaller.bmp

# Interleave pixels from two images horizontally
./bmp-image-processor --concat --input_second second.bmp --axis x \
    --color 0.0.0 first.bmp -o combined.bmp
```

For `--concat`, the axis must be `x` or `y`. Areas without a corresponding pixel in one of the source images are filled with the `--color` value.

#### Filters

```bash
# Apply a 5x5 averaging blur
./bmp-image-processor --blur --size 5 input.bmp -o blurred.bmp

# Outline pixels matching the selected color
./bmp-image-processor --circle_pixel --size 2 --color 255.0.0 \
    --circle_color 0.0.255 input.bmp -o outlined.bmp
```

For `--blur`, an even `--size` is increased by one. Image boundaries are handled using mirrored coordinates. Average channel values are rounded to the nearest integer.

For `--circle_pixel`, `--size` acts as the radius of a square neighborhood around every matching pixel. Original pixels with the target color are preserved.

#### Color transformations

```bash
# Contrast: new = alpha * old + beta
./bmp-image-processor --contrast --alpha 1.2 --beta 10 input.bmp

# Gamma correction
./bmp-image-processor --gamma --value 0.8 input.bmp

# Convert to the coursework HSV representation
./bmp-image-processor --hsv input.bmp

# Bitwise operation with per-channel thresholds
./bmp-image-processor --bitwise_threshold --op and \
    --threshold_red 100 --threshold_green 100 --threshold_blue 150 input.bmp

# Binarize according to the sum of RGB components
./bmp-image-processor --binarization --threshold 380 input.bmp
```

For `--bitwise_threshold`, `--op` accepts `and` or `xor`. The selected bitwise operation is applied to the three original color channels. The result is then compared independently against the red, green, and blue thresholds.

For `--binarization`, the sum of the three color components is compared with `--threshold`. A pixel becomes white when the sum is greater than or equal to the threshold, and black otherwise.

The coursework HSV layout stores `V` in the red channel (0..255), `S` in the green channel (0..255), and `H` in the blue channel (0..179). This is a project-specific storage convention, not a standard BMP HSV encoding.

### Build and run

Requirements: a C++ compiler with C++17 support, GNU Make, and an implementation of `getopt_long` (for example, Linux, macOS, or MSYS2).

```bash
git clone https://github.com/<username>/bmp-image-processor.git
cd bmp-image-processor
make
```

Run the program:

```bash
./bmp-image-processor --help
./bmp-image-processor --info examples/rack.bmp
./bmp-image-processor --blur --size 5 examples/rack.bmp -o blurred.bmp
```

Clean build artifacts:

```bash
make clean
```

### Project structure

```text
bmp-image-processor/
├── src/
│   ├── main.cpp
│   ├── main_process.cpp
│   ├── main_process.hpp
│   ├── image_processing_functions.cpp
│   ├── image_processing_functions.hpp
│   ├── reading_n_saving_image.cpp
│   ├── reading_n_saving_image.hpp
│   ├── help_n_info.cpp
│   ├── help_n_info.hpp
│   ├── my_class_bmp.hpp
│   ├── my_error_list.hpp
│   └── my_options_CLI.hpp
├── examples/
│   └── rack.bmp
├── tests/
│   └── smoke_test.py
├── Makefile
├── .gitignore
└── README.md
```

### Testing

The repository includes smoke tests that build and run the main operations against the sample BMP image:

```bash
make
python3 tests/smoke_test.py
```

### Limitations and status

- Only uncompressed 24-bit BMP files are supported. PNG, JPEG, paletted BMP, and compressed BMP files are not supported.
- Only one operation can be selected per run.
- Some options (`--color`, `--size`, and `--axis`) are shared by multiple operations; their meaning depends on the selected operation.
- `--binarization` was implemented during consolidation from the coursework specification because no separate implementation was found in the archived source variants.
- This is an educational project. Memory and processing-time requirements should be considered when using very large or untrusted images.
