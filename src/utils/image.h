
struct RGBA {
    unsigned char red; 
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;    
};

struct Image {
    unsigned int width;
    unsigned int height;
    struct RGBA *pixels;
};

struct Image *load_image(FILE *fd);

unsigned int save_image(struct Image *img, const char *filename);

void free_image(struct Image *img);

unsigned int messagem_length(const char *messagem);

unsigned int image_capacity_bits(struct Image *img);

unsigned char messagem_byte(const char *messagem, unsigned int index, unsigned int length);

unsigned char set_bit(unsigned char pixel, unsigned char bit);

unsigned char get_bit(unsigned char pixel);

unsigned int encode_message(struct Image *img, char *message);

char *decode_message(struct Image *img);
