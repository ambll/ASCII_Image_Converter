#ifndef IMAGE_H
#define IMAGE_H

#include <stddef.h>

typedef struct {
    size_t width;
    size_t height;
    size_t channels;
    double* data;
} image_t;

image_t load_image(const char* file_path);
void image_free(image_t* image);

image_t make_resized(image_t* original, size_t max_width, size_t max_height, double character_ratio);
void get_avarage(image_t* image, double* average, size_t x1, size_t x2, size_t y1, size_t y2);

double* get_pixel(image_t* image, size_t x, size_t y);
void set_pixel(image_t* image, size_t x, size_t y, const double* new_pix);

image_t make_grayscale(image_t* original);

void get_sobel(image_t* image, double* out_x, double* out_y);
void get_convolution(image_t* image, double* kernel, double* out);
double calculate_convolution_value(image_t* image, double* kernel, size_t x, size_t y, size_t c);

#endif