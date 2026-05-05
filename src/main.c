#include <stdio.h>
#include <stdlib.h>

#include "image.h"
#include "print_image.h"

int main(int argc, char* argv[]){
    
    if (argc < 2) {
        printf("Usage: %s <image_path> [width] [height] [character_ratio]\n", argv[0]);
        return 1;
    }

    const char* file_path = argv[1];
    size_t def_width = 64;
    size_t def_height = 48;
    double def_character_ratio = 2.0;

    if(argc >= 3) {
        def_width = (size_t)atoi(argv[2]);
    }

    if(argc >= 4) {
        def_height = (size_t)atoi(argv[3]);
    }

    if(argc >= 5) {
        def_character_ratio = atof(argv[4]);
    }

    image_t original_image = load_image(file_path);
    if(!original_image.data)
        return 1;
    
    image_t resized_image =  make_resized(&original_image, def_width, def_height, def_character_ratio);
    if(!resized_image.data){
        image_free(&original_image);
        return 1;
    }

    print_image(&resized_image);

    image_free(&original_image);
    image_free(&resized_image);

    return 0;

}