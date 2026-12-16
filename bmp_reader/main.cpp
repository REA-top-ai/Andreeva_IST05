#include "bmp.h"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    const char* filename = argc > 1 ? argv[1] : "images/lena.bmp";
    try {
        BMP bmp(filename);
        bmp.print_headers();
        // Координаты начинаются с нуля, поэтому вычитаю 1.
        const long long last_x = bmp.width() - 1;
        const long long last_y = bmp.height() - 1;

        std::cout << "corner pixels:\n";
        bmp.print_pixel("top-left", 0, 0);
        bmp.print_pixel("top-right", last_x, 0);
        bmp.print_pixel("bottom-left", 0, last_y);
        bmp.print_pixel("bottom-right", last_x, last_y);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
