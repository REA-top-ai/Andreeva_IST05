#include "bmp.h"

#include <iostream>

int main(int argc, char** argv) {
    const char* filename = argc > 1 ? argv[1] : "images/lena.bmp";
    BMP bmp(filename);
    if (!bmp.is_open()) {
        std::cerr << "open error: " << filename << '\n';
        return 1;
    }
    if (const char* error = bmp.header_error()) {
        std::cerr << "BMP error: " << error << '\n';
        return 1;
    }

    bmp.print_headers();
    const long long last_x = bmp.width() - 1;
    const long long last_y = bmp.height() - 1;

    std::cout << "corner pixels:\n";
    if (!bmp.print_pixel("top-left", 0, 0) ||
        !bmp.print_pixel("top-right", last_x, 0) ||
        !bmp.print_pixel("bottom-left", 0, last_y) ||
        !bmp.print_pixel("bottom-right", last_x, last_y)) {
        return 1;
    }

    return 0;
}
