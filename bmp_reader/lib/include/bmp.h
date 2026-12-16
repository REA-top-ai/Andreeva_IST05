#ifndef DASHA_BMP_H
#define DASHA_BMP_H

#include <fstream>

class BMP {
public:
    explicit BMP(const char* filename);

    int width() const;
    long long height() const;
    void print_headers() const;
    void print_pixel(const char* name, long long x, long long y);
    // RGB записываются через ссылки, при ошибке выбрасывается исключение.
    void read_pixel(long long x, long long y, int& red, int& green, int& blue);

private:
    static double calc_brightness(int red, int green, int blue);
    void read_header();
    bool read_bytes(unsigned char* bytes, int count);
    long long row_size() const;

    std::ifstream file_;
    unsigned int file_size_{};
    unsigned int pixel_offset_{};
    unsigned int dib_size_{};
    int width_{};
    int height_{};
    unsigned short planes_{};
    unsigned short bits_per_pixel_{};
    unsigned int compression_{};
    unsigned int image_size_{};
    int x_pixels_per_meter_{};
    int y_pixels_per_meter_{};
    unsigned int colors_used_{};
    unsigned int colors_important_{};
};

#endif
