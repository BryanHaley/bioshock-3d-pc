#ifndef IMAGE_TGA_H
#define IMAGE_TGA_H

#include "common.h"
#include "texture.h"

class TgaImage : public ImageLoader {
public:
  TgaImage(BaseEngine *engine);
  virtual ~TgaImage();
  virtual int Load(int *path);
  virtual int FreePixels();
  virtual int FlipVertically();
  virtual int GetPixels();

  short *ConvertTo565();
  void SwapRedAndBlue(int data_type);

  int unknown_20;
  signed char *pixels;
  int reserved_28[3];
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

struct RgbPixel {
  signed char red;
  char reserved_1[1];
  signed char blue;
  char reserved_3[1];
};

#ifdef PC
struct alignas(4) Source7 {
#else
struct Source7 {
#endif
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
};

#ifndef PC
extern const char TgaImage_methods[];
#endif

#endif
