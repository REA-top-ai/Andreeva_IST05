# Чтение BMP

Консольная программа выводит поля заголовка BMP, значения RGB и яркость
четырёх угловых пикселей. Поддерживаются 24- и 32-битные BMP без сжатия
(BI_RGB) с совместимым DIB-заголовком длиной от 40 байт.

## Структура проекта

- `main.cpp` — точка входа, открытие файла, обход углов и вывод.
- `lib/include/bmp.h` — определение класса `BMP` и объявления его методов.
- `lib/src/bmp.cpp` — определения методов класса, разбор заголовка и чтение пикселей.
- `images/` — изображения для проверки.
- `CMakeLists.txt` — сборка цели `bmp_reader` на C++17 или новее.

Объект `BMP` открывает файл через `std::ifstream` в двоичном режиме и
проверяет его заголовок. При уничтожении объекта поток закрывает файл.
Поля BMP, координаты, каналы RGB и яркость хранятся во встроенных типах C++.

## Сборка в терминале

Нужны CMake 3.16 или новее и компилятор с поддержкой C++17. Для MSVC в
Visual Studio или Build Tools установите компонент «Разработка классических
приложений на C++».

Откройте терминал в папке `Dasha_BMP`, где лежит `CMakeLists.txt`, и выполните:

```sh
cmake -S . -B build
cmake --build build --config Release
```

## Запуск из корня проекта

Передайте путь к BMP первым аргументом. Без аргумента программа откроет
`images/lena.bmp` относительно рабочей папки. Если в пути есть пробелы,
заключите его в кавычки.

**macOS / Linux с одноконфигурационным генератором**

```sh
./build/bmp_reader
./build/bmp_reader images/image.bmp
```

**Windows PowerShell с генератором Visual Studio**

```powershell
.\build\Release\bmp_reader.exe
.\build\Release\bmp_reader.exe images/image.bmp
```

При сборке через Ninja или MinGW Makefiles на Windows используйте
`.\build\bmp_reader.exe`.

## Запуск в CLion

1. Откройте папку `Dasha_BMP` как проект CMake.
2. Выберите конфигурацию `bmp_reader`.
3. В **Run → Edit Configurations → bmp_reader** укажите в **Working directory**
   папку `Dasha_BMP`, внутри которой лежит `images`.
4. Оставьте **Program arguments** пустым для `images/lena.bmp` или введите
   `images/image.bmp` для демонстрации четырёх цветов.

Если появляется `fatal error: 'bmp.h' file not found`, проверьте, что
запускаете цель `bmp_reader`. Через CMake она получает путь `lib/include`
и собирает оба файла `.cpp`. При `open error: images/lena.bmp` проверьте
рабочую папку и наличие изображения. Код возврата 0 означает успешное
выполнение, 1 — ошибку.

## Пример результата

У файла `images/image.bmp` два столбца и две строки. Программа выведет:

```text
top-left: R=255 G=0 B=0, brightness=76.245
top-right: R=0 G=255 B=0, brightness=149.685
bottom-left: R=0 G=0 B=255, brightness=29.07
bottom-right: R=255 G=255 B=255, brightness=255
```

Файлы `Rufous-Hummingbird_16.bmp` и `Rufous-Hummingbird_16_colors.bmp`
можно использовать для демонстрации сообщения о неподдерживаемом формате.
