#ifndef IMAGE_TGA_H
#define IMAGE_TGA_H

#include "common.h"

struct TgaImage {
  int methods;
  int reserved_4;
  ResourceManager *resources;
  Log *log;
  short width;
  short height;
  short bits_per_pixel;
  short pixel_format;
  short pixel_type;
  char reserved_1a[2];
  int size;
  int unknown_20;
  signed char *pixels;
};

struct TgaHeader {
  char pad_0[1];
  unsigned char color_map_type;
  signed char image_type;
  char pad_3[9];
  short width;
  short height;
  unsigned char bits_per_pixel;
  char pad_11[3];
  NameBuffer *file_name;
};

struct Image5 {
  int reserved_0[4];
  short unknown_10;
  short unknown_12;
  short unknown_14;
  char reserved_16[14];
  RgbPixel *rgb_pixel;
};

struct RgbPixel {
  signed char red;
  char reserved_1[1];
  signed char blue;
  char reserved_3[1];
};

struct Image7 {
  int reserved_0[4];
  short unknown_10;
  short unknown_12;
  unsigned short unknown_14;
  char reserved_16[14];
  Source7 *source;
};

struct Source7 {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
};

extern const char TgaImage_methods[];

TgaImage *TgaImage_Create(TgaImage *, Engine *);
short *TgaImage_ConvertTo565(Image7 *);
int TgaImage_FlipVertically(TgaImage *);
void TgaImage_FreePixels(TgaImage *);
signed char *TgaImage_GetPixels(TgaImage *);
signed char *TgaImage_Load(TgaImage *, int *);
void TgaImage_SwapRedAndBlue(Image5 *, int);
int TgaImage_Destroy(TgaImage *, int);

#endif
