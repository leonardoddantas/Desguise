#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/utils/image.h"

int main(int argc, char *argv[])
{

    if(strcmp(argv[1], "codificar") == 0)
    {
        char path[256];

        snprintf(path, sizeof(path), "src/image/%s", argv[2]);

        FILE *fd = fopen(path, "rb");

        if(fd == NULL) {
            printf("error opening file");
            return 1;
        }

        struct Image *img = load_image(fd);
        fclose(fd);

        if(img == NULL) {
            printf("error oading image");
            return 1;
        }

        encode_message(img, argv[3]);

        save_image(img, "src/image/imagem_codificada.png");

        free_image(img);

    } else if(strcmp(argv[1], "decodificar") == 0)
    {
        char path[256];

        snprintf(path, sizeof(path), "src/image/%s", argv[2]);

        FILE *fd = fopen(path, "rb");

        if(fd == NULL) {
            printf("error opening file");
            return 1;
        }

        struct Image *img = load_image(fd);
        fclose(fd);

        if(img == NULL) {
            printf("error oading image");
            return 1;
        }

        char *message = decode_message(img);

        if(message == NULL) {
            printf("error decoding message");
            return 1;
        }

        printf("Decoded message: %s\n", message);

        free_image(img);
    }

    return 0;
}