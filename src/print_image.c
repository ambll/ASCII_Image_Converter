// src/print_image.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "image.h"
#include "print_image.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_SQRT2
#define M_SQRT2 1.41421356237309504880
#endif

#define VALUE_CHARS " .-=+*x#$&X@"
#define N_VALUES (sizeof(VALUE_CHARS) - 1)

#define RESET_SEQ "\x1b[0m"

typedef struct {
    double hue;        // 0..360
    double saturation; // 0..1
    double value;      // 0..1
} hsv_t;

static double* get_max(double* a, double* b, double* c) {
    if ((*a >= *b) && (*a >= *c)) return a;
    else if (*b >= *c) return b;
    else return c;
}
static double* get_min(double* a, double* b, double* c) {
    if ((*a <= *b) && (*a <= *c)) return a;
    else if (*b <= *c) return b;
    else return c;
}

static hsv_t rgb_to_hsv(double red, double green, double blue) {
    hsv_t hsv;
    double* max = get_max(&red, &green, &blue);
    double* min = get_min(&red, &green, &blue);

    hsv.value = *max;
    double chroma = hsv.value - *min;

    if (fabs(hsv.value) < 1e-12) {
        hsv.saturation = 0.0;
    } else {
        hsv.saturation = chroma / hsv.value;
    }

    if (chroma < 1e-12) {
        hsv.hue = 0.0;
    } else if (max == &red) {
        double t = (green - blue) / chroma;
        double tmp = fmod(t, 6.0);
        hsv.hue = 60.0 * tmp;
        if (hsv.hue < 0.0) hsv.hue += 360.0;
    } else if (max == &green) {
        hsv.hue = 60.0 * (2.0 + (blue - red) / chroma);
    } else {
        hsv.hue = 60.0 * (4.0 + (red - green) / chroma);
    }

    return hsv;
}

static void hsv_to_rgb(const hsv_t* hsv, double* r, double* g, double* b) {
    double c = hsv->value * hsv->saturation;
    double h_prime = hsv->hue / 60.0;
    double x = c * (1.0 - fabs(fmod(h_prime, 2.0) - 1.0));

    double r1 = 0.0, g1 = 0.0, b1 = 0.0;

    if (h_prime >= 0.0 && h_prime < 1.0) {
        r1 = c; g1 = x; b1 = 0.0;
    } else if (h_prime >= 1.0 && h_prime < 2.0) {
        r1 = x; g1 = c; b1 = 0.0;
    } else if (h_prime >= 2.0 && h_prime < 3.0) {
        r1 = 0.0; g1 = c; b1 = x;
    } else if (h_prime >= 3.0 && h_prime < 4.0) {
        r1 = 0.0; g1 = x; b1 = c;
    } else if (h_prime >= 4.0 && h_prime < 5.0) {
        r1 = x; g1 = 0.0; b1 = c;
    } else {
        r1 = c; g1 = 0.0; b1 = x;
    }

    double m = hsv->value - c;
    *r = r1 + m;
    *g = g1 + m;
    *b = b1 + m;
}

static void get_retro_rgb(const hsv_t* hsv, int* out_r, int* out_g, int* out_b) {
    hsv_t q = *hsv;
    q.value = 1.0;
    q.hue = round(q.hue / 60.0) * 60.0;
    if (q.hue >= 360.0) q.hue = 0.0;
    q.saturation = (q.saturation < 0.25) ? 0.0 : 1.0;

    double rd, gd, bd;
    hsv_to_rgb(&q, &rd, &gd, &bd);

    int r = (int)(fmin(fmax(rd, 0.0), 1.0) * 255.0 + 0.5);
    int g = (int)(fmin(fmax(gd, 0.0), 1.0) * 255.0 + 0.5);
    int b = (int)(fmin(fmax(bd, 0.0), 1.0) * 255.0 + 0.5);

    *out_r = r; *out_g = g; *out_b = b;
}

static double calculate_grayscale_from_hsv(const hsv_t* hsv) {
    return hsv->value * hsv->value;
}

static char get_ascii_char(double grayscale) {
    if (grayscale < 0.0) grayscale = 0.0;
    if (grayscale > 1.0) grayscale = 1.0;
    size_t idx = (size_t)(grayscale * N_VALUES);
    if (idx >= N_VALUES) idx = N_VALUES - 1;
    return VALUE_CHARS[idx];
}

static char get_sobel_angle_char(double sobel_angle) {
    if ((22.5 <= sobel_angle && sobel_angle <= 67.5) || (-157.5 <= sobel_angle && sobel_angle <= -112.5))
        return '\\';
    else if ((67.5 <= sobel_angle && sobel_angle <= 112.5) || (-112.5 <= sobel_angle && sobel_angle <= -67.5))
        return '_';
    else if ((112.5 <= sobel_angle && sobel_angle <= 157.5) || (-67.5 <= sobel_angle && sobel_angle <= -22.5))
        return '/';
    else
        return '|';
}


void print_image_opts(image_t* image, double edge_threshold_norm, int use_retro_colors) {
    if (!image || !image->data) return;

    int created_gray = 0;
    image_t gray;

    if (image->channels == 1) {
        gray = *image; 
    } else {
        gray = make_grayscale(image);
        if (!gray.data) {
            fprintf(stderr, "Error: failed to create grayscale image\n");
            return;
        }
        created_gray = 1;
    }

    size_t w = gray.width;
    size_t h = gray.height;
    if (w == 0 || h == 0) {
        if (created_gray) image_free(&gray);
        return;
    }

    double* sobel_x = calloc(w * h, sizeof(*sobel_x));
    double* sobel_y = calloc(w * h, sizeof(*sobel_y));
    if (!sobel_x || !sobel_y) {
        fprintf(stderr, "Error: failed to allocate sobel buffers\n");
        free(sobel_x); free(sobel_y);
        if (created_gray) image_free(&gray);
        return;
    }

    int edges_enabled = (edge_threshold_norm >= 0.0 && edge_threshold_norm <= 1.0) ? 1 : 0;
    if (edges_enabled) {
        get_sobel(&gray, sobel_x, sobel_y);
    } else {

    }

    const double max_sobel = 4.0 * M_SQRT2; // ≈ 5.657

    for (size_t y = 0; y < h; ++y) {
        for (size_t x = 0; x < w; ++x) {
            size_t idx = y * w + x;

            double* pix = get_pixel(image, x, y);

            double grayscale_value = 0.0;
            int r = 255, g = 255, b = 255; 

            if (image->channels <= 2) {
                grayscale_value = pix[0];
                int v = (int)(fmin(fmax(pix[0], 0.0), 1.0) * 255.0 + 0.5);
                r = g = b = v;
            } else {
                hsv_t hsv = rgb_to_hsv(pix[0], pix[1], pix[2]);
                grayscale_value = calculate_grayscale_from_hsv(&hsv);

                hsv.value = 1.0;

                if (use_retro_colors) {
                    get_retro_rgb(&hsv, &r, &g, &b);
                } else {
                    double rd, gd, bd;
                    hsv_to_rgb(&hsv, &rd, &gd, &bd);
                    r = (int)(fmin(fmax(rd, 0.0), 1.0) * 255.0 + 0.5);
                    g = (int)(fmin(fmax(gd, 0.0), 1.0) * 255.0 + 0.5);
                    b = (int)(fmin(fmax(bd, 0.0), 1.0) * 255.0 + 0.5);
                }
            }

            char ascii_char = get_ascii_char(grayscale_value);

            if (edges_enabled) {
                double sx = sobel_x[idx];
                double sy = sobel_y[idx];
                double mag = sqrt(sx * sx + sy * sy);
                double mag_norm = mag / max_sobel;

                if (mag_norm >= edge_threshold_norm) {
                    double angle = atan2(sy, sx) * 180.0 / M_PI;
                    ascii_char = get_sobel_angle_char(angle);
                }
            }

            printf("\x1b[38;2;%d;%d;%dm%c", r, g, b, ascii_char);
        }
        printf("\n");
    }

    printf("%s", RESET_SEQ);

    free(sobel_x);
    free(sobel_y);
    if (created_gray) image_free(&gray);
}

void print_image(image_t* image) {
    const double default_threshold = 0.18; 
    const int default_retro = 0;
    print_image_opts(image, default_threshold, default_retro);
}
