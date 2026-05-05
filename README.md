# ASCII Image Converter

## Русский

**ASCII Image Converter** — это консольная утилита на C, которая преобразует растровые изображения в ASCII-графику.

Проект умеет:

* загружать изображения в популярных форматах;
* уменьшать изображение под размеры вывода;
* преобразовывать яркость пикселей в символы ASCII;
* выводить результат прямо в терминал.

### Как это работает

1. Изображение загружается в память.
2. Картинка масштабируется под заданные размеры.
3. Каждый блок пикселей переводится в значение яркости.
4. Яркость сопоставляется символу из ASCII-шкалы.
5. На выходе получается текстовое изображение.

### Сборка

```bash
git clone https://github.com/ambll/ASCII_Image_Converter.git
cd ASCII_Image_Converter
make
```

### Запуск

```bash
./image_converter test_images/test1.jpg
./image_converter test_images/test1.jpg 80 48 2.0
```

Аргументы:

* `image_path` — путь к изображению;
* `width` — ширина вывода в символах;
* `height` — высота вывода в символах;
* `character_ratio` — соотношение сторон символов.

### Структура проекта

```text
image_converter/
├── include/
│   ├── image.h
│   ├── print_image.h
│   └── stb_image.h
├── src/
│   ├── image.c
│   ├── main.c
│   └── print_image.c
├── test_images/
├── Makefile
└── README.md
```

### Скриншоты

![Главный пример работы](images/SourceImage.jpg)


![ASCII output](images/ResultImage.png)

---

## English

**ASCII Image Converter** is a small C-based command-line utility that converts raster images into ASCII art.

The project can:

* load common image formats;
* resize images to match the output dimensions;
* convert pixel brightness into ASCII characters;
* print the result directly in the terminal.

### How it works

1. The image is loaded into memory.
2. The picture is resized to the target dimensions.
3. Each block of pixels is converted into brightness values.
4. Brightness is mapped to a character from the ASCII palette.
5. The final result is printed as text art.

### Build

```bash
git clone https://github.com/ambll/ASCII_Image_Converter.git
cd ASCII_Image_Converter
make
```

### Run

```bash
./image_converter test_images/test1.jpg
./image_converter test_images/test1.jpg 80 48 2.0
```

Arguments:

* `image_path` — path to the image file;
* `width` — output width in characters;
* `height` — output height in characters;
* `character_ratio` — character aspect ratio.

### Project structure

```text
image_converter/
├── include/
│   ├── image.h
│   ├── print_image.h
│   └── stb_image.h
├── src/
│   ├── image.c
│   ├── main.c
│   └── print_image.c
├── test_images/
├── Makefile
└── README.md
```

### Screenshots

![Working example](images/SourceImage.jpg)

![ASCII output](images/ResultImage.png)
