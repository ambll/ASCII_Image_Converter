#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "image.h"

image_t load_image(const char* file_path){
    int width, height, channels;
    unsigned char* raw_data = stbi_load(file_path, &width, &height, &channels, 0);

    if (!raw_data){
        return (image_t) {0};
    }

    size_t total = (size_t) width * height * channels;
    double* data = calloc(total, sizeof(*data));

    if (!data){
        stbi_image_free(raw_data);
        return (image_t) {0}; 
    }

    for(size_t i = 0; i < total; i++){
        data[i] = raw_data[i] / 255.0;
    }

    stbi_image_free(raw_data);

    return (image_t) {
      .width = (size_t) width,
      .height = (size_t) height,  
      .channels = (size_t) channels,  
      .data = data  
    };

}

void image_free(image_t* image){
    if(!image) return;
    free(image->data);
    image->data = NULL;
    image->width = image->height = image->channels = 0;
}

double* get_pixel(image_t* image, size_t x, size_t y){
    return &image->data[(y * image->width + x) * image->channels];
}

void set_pixel(image_t* image, size_t x, size_t y, const double* new_pix){
    double* orig_pix = get_pixel(image, x, y);
    for(size_t c = 0; c < image->channels; c++){
        orig_pix[c] = new_pix[c];
    }
}

image_t make_resized(image_t* original, size_t max_width, size_t max_height, double character_ratio){
    size_t width, height;
    size_t channels = original->channels;

    size_t proposed_height = (original->height * max_width) / (character_ratio * original->width);

    if(proposed_height <= max_height){
        height = proposed_height;
        width = max_width;
    }else{
        height = max_height;
        width = (character_ratio * original->width * max_height) / (original->height);
    }

    double* data = calloc(width * height * channels, sizeof(*data));

    if(!data){
        return (image_t) {0};
    }

    for(size_t j = 0; j < height; j++){
        size_t y1 = (j * original->height) / height;
        size_t y2 = ((j+1) * original->height) / height;
        for(size_t i = 0; i < width; i++){
            size_t x1 = (i * original->width) / width;
            size_t x2 = ((i+1) * original->width) / width;

            get_avarage(original, &data[(i + j * width) * channels], x1, x2, y1, y2);
        }
    }

    return (image_t) {
        .width = width,
        .height = height,
        .channels = channels,
        .data = data
    };

}

void get_avarage(image_t* image, double* average, size_t x1, size_t x2, size_t y1, size_t y2){
    for(size_t c = 0; c < image->channels; c++){
        average[c] = 0;
    }

    for(size_t y = y1; y < y2; y++){
        for(size_t x = x1; x < x2; x++){
            double* pixel = get_pixel(image, x, y);
            for(size_t c = 0; c < image->channels; c++){
                average[c] += pixel[c];
            }
        }
    }

    double count_pixel = (double) (y2-y1) * (x2 - x1);
    if(count_pixel == 0) 
        count_pixel = 1;

    for(size_t c = 0; c < image->channels; c++){
        average[c] /= count_pixel;
    }
}

image_t make_grayscale(image_t* original){
    size_t width = original->width;
    size_t height = original->height;
    size_t channels = 1;

    double* data = calloc(width * height, sizeof(*data));

    if(!data){
        return (image_t) {0};
    }

    image_t new = {
        .width = width,
        .height = height,
        .channels = channels,
        .data = data
    };

    for(size_t y = 0; y < height; y++){
        for(size_t x = 0; x < width; x++){
            double* pixel = get_pixel(original, x, y);

            double grayscale = 0.2126 * pixel[0] + 0.7152 * pixel[1] + 0.0722 * pixel[2];

            set_pixel(&new, x, y, &grayscale);
        }
    }
    return new;
}

double calculate_convolution_value(image_t* image, double* kernel, size_t x, size_t y, size_t c){
    double result = 0.0;

    for(int j = -1; j < 2; j++){
        for(int i = -1; i < 2; i++){
            size_t image_index = c + ((x + i) + (y + j) * image->width) * image->channels;
            size_t kernel_index = (i + 1) + (j + 1) * 3;
            result += image->data[image_index] * kernel[kernel_index];
        }
    }

    return result;
}

void get_convolution(image_t* image, double* kernel, double* out){
    for(size_t y = 1; y < image->height; y++){
        for(size_t x = 1; x < image->width; x++){
            for(size_t c = 0; c < image->channels; c++){
                size_t image_index = c + (x + y * image->width) * image->channels;
                out[image_index] = calculate_convolution_value(image, kernel, x, y, c);
            }
        }
    }
}

void get_sobel(image_t* image, double* out_x, double* out_y){
    double Gx[] = {-1., 0., 1., -2., 0., 2., -1., 0., 1.};
    double Gy[] = {1., 2., 1., 0., 0., 0., -1., -2., -1.};
    
    get_convolution(image, Gx, out_x);
    get_convolution(image, Gy, out_y);
}

