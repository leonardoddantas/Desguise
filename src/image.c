#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "utils/stb_image.h"
#include "utils/stb_image_write.h"

#include "utils/image.h"

#include <stdio.h>
#include <stdlib.h>

/**
 * Loads an image from a file
 * @param fd The file descriptor of the image file
 * @return A pointer to the loaded Image structure, or NULL if loading fails
 */
struct Image *load_image(FILE *fd)
{
    int w, h;

    unsigned char *data = stbi_load_from_file(fd, &w, &h, NULL, 4);

    if(data == NULL)
        return NULL;

    struct Image *img = malloc(sizeof(struct Image));

    if(img == NULL) {
        stbi_image_free(data);
        return NULL;
    }

    img->width = w;
    img->height = h;
    img->pixels = (struct RGBA*)data;

    return img;
}

/**
 * Saves an image to a file
 * @param img The image structure to save
 * @param filename The name of the file to save the image to
 * @return 1 if saving is successful, 0 if it fails
 */
unsigned int save_image(struct Image *img, const char *filename)
{
    if(img == NULL || filename == NULL)
        return 0;

    unsigned int result = stbi_write_png(filename, img->width, img->height, 4, img->pixels, img->width * 4);
    return result;
}

/**
 * Frees the memory allocated for an Image structure and its pixel data
 * @param img The Image structure to free
 */
void free_image(struct Image *img)
{
    stbi_image_free(img->pixels);
    free(img);
}

/**
 * Calculates the length of a message string
 * @param messagem The message string
 * @return The length of the message string
 */
unsigned int messagem_length(const char *messagem)
{
    unsigned int length = 0;

    while(messagem[length] != '\0') {
        length++;
    }
    
    return length;
}

/** 
 * Calculates the capacity of an image in bits for message encoding
 * The capacity is calculated as the total number of pixels multiplied by 3 (for the RGB channels).
 * @param img The image structure containing width and height information
 * @return The capacity of the image in bits for message encoding
*/
unsigned int image_capacity_bits(struct Image *img)
{
    return ((img->width * img->height) * 3);
}

/**
 * Gets a specific byte from a message string
 * @param messagem The message string
 * @param index The index of the byte to retrieve
 * @param length The length of the message string
 * @return The byte at the specified index, or 0 if the index is out of bounds
 */
unsigned char messagem_byte(const char *messagem, unsigned int index, unsigned int length)
{
    if(index >= length)
        return 0;   

    return (unsigned char)messagem[index];
}

/** 
 * Sets a specific bit in a pixel value
 * 0xFE = 11111110 in binary, which is used to clear the least significant bit (LSB) of the pixel value.
 * The bitwise AND operation with 0xFE clears the LSB, and then the bitwise OR operation with the provided 
 * bit sets the LSB to the desired value (0 or 1).
 * @param pixel The pixel value
 * @param bit The bit to set
 * @return The modified pixel value
 */
unsigned char set_bit(unsigned char pixel, unsigned char bit)
{
    return (pixel & 0xFE) | bit;
}

/** 
 * Gets the least significant bit (LSB) of a pixel value
 * The bitwise AND operation with 0x01 extracts the least significant bit of the pixel value.
 * 0x01 = 00000001 in binary, which is used to isolate the LSB of the pixel value.
 * @param pixel The pixel value
 * @return The least significant bit of the pixel value (0 or 1)
*/
unsigned char get_bit(unsigned char pixel)
{
    return pixel & 0x01;
}

/**
 * Encodes a message into an image using steganography
 * @param img The image structure to encode the message into
 * @param message The message to encode
 * @return 0 if encoding is successful, 1 if it fails
 */
unsigned int encode_message(struct Image *img, char *message)
{

    unsigned int messagem_size =  messagem_length(message);
    unsigned int pixel_count = img->width * img->height;
    unsigned int capacity_bits = image_capacity_bits(img);

    unsigned int required_bits = 32 + (messagem_size * 8);

    if(required_bits > capacity_bits)
        return 1;

   for(unsigned int pixel_index = 0; pixel_index < pixel_count; pixel_index++)
   {
        for(unsigned int channel_index = 0; channel_index < 3; channel_index++)
        {
            unsigned int bit_index = (pixel_index * 3) + channel_index;
            unsigned char bit;

            if(bit_index < 32)
            {
                bit = ((messagem_size >> bit_index) & 0x01);
            } else
            {
                unsigned int message_bit_index = bit_index - 32;
                unsigned int message_byte_index = message_bit_index / 8;
                unsigned int bit_position = message_bit_index % 8;

                unsigned char byte = messagem_byte(message, message_byte_index, messagem_size);

                bit = (byte >> bit_position) & 0x01;
            }

            switch (channel_index)
            {
            case 0:
                img->pixels[pixel_index].red = set_bit(img->pixels[pixel_index].red, bit);
                break;

            case 1:
                img->pixels[pixel_index].green = set_bit(img->pixels[pixel_index].green, bit);
                break;
            case 2:
                img->pixels[pixel_index].blue = set_bit(img->pixels[pixel_index].blue, bit);
                break;
            }
        }
   }
    
   return 0;
}

/**
 * Decodes a message from an image using steganography
 * @param img The image structure to decode the message from
 * @return A pointer to the decoded message, or NULL if decoding fails
 */
char *decode_message(struct Image *img)
{
    if (img == NULL)
        return NULL;

    unsigned int pixel_count = img->width * img->height;
    unsigned int capacity_bits = image_capacity_bits(img);

    if (capacity_bits < 32)
        return NULL;

    unsigned int message_size = 0;

    for (unsigned int bit_index = 0; bit_index < 32; bit_index++)
    {
        unsigned int pixel_index = bit_index / 3;
        unsigned int channel_index = bit_index % 3;

        unsigned char bit;

        switch (channel_index)
        {
            case 0:
                bit = get_bit(img->pixels[pixel_index].red);
                break;

            case 1:
                bit = get_bit(img->pixels[pixel_index].green);
                break;

            default:
                bit = get_bit(img->pixels[pixel_index].blue);
                break;
        }

        message_size |= ((unsigned int)bit << bit_index);
    }

    if (message_size > (capacity_bits - 32) / 8)
        return NULL;

    char *message = malloc(message_size + 1);

    if (message == NULL)
        return NULL;

    for (unsigned int i = 0; i < message_size; i++)
        message[i] = 0;

    for (unsigned int message_bit_index = 0; message_bit_index < message_size * 8; message_bit_index++)
    {
        unsigned int bit_index = message_bit_index + 32;

        unsigned int pixel_index = bit_index / 3;
        unsigned int channel_index = bit_index % 3;

        unsigned char bit;

        switch (channel_index)
        {
            case 0:
                bit = get_bit(img->pixels[pixel_index].red);
                break;

            case 1:
                bit = get_bit(img->pixels[pixel_index].green);
                break;

            default:
                bit = get_bit(img->pixels[pixel_index].blue);
                break;
        }

        unsigned int byte_index = message_bit_index / 8;
        unsigned int bit_position = message_bit_index % 8;

        message[byte_index] |= ((unsigned char)bit << bit_position);
    }

    message[message_size] = '\0';

    return message;
}