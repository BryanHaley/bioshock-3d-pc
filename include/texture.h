#ifndef TEXTURE_H
#define TEXTURE_H

#include "common.h"
#include "memory.h"
#include "strings.h"

class Image {
public:
  Image(GameEngine *engine);
  virtual ~Image();
  virtual int LoadByName(NameBuffer *name, int transparency);
  virtual int LoadById(int resource_id, int transparency);
  virtual int LoadTexture();
  virtual int DrawFrame(int x, int y, int source_x, int source_y);
  virtual int DrawRegion(int x, int y, int source_x, int source_y, int width, int height);

  unsigned char *CreateGrayscale();
  int ConvertToRgba(int alpha);
  signed char *ExtractAlpha();
  Pixels *MakeLuminanceAlpha();
  short *MakeRgba4444();
  short *MakeRgba5551();
  int SetParameter(int parameter_id, int first_value, int second_value);
  int UploadRgb565();
  int UploadRgba5551();

  short width;
  short height;
  char reserved_8[2];
  short colors;
  short frame_width;
  char reserved_e[2];
  short width_2;
  short height_2;
  Image *image;
  GameEngine *engine;
  Stream *stream;
  int unknown_20;
  int source;
  int reserved_28;
};

class Texture {
public:
  ~Texture();

  MipData *CreateSmallCopy();
  RenderState *Upload();
  void UploadImage(int is_clamped, int unused_value);

  int unknown_0;
  char reserved_4[1];
  signed char unknown_5;
  short width;
  short height;
  char reserved_a[2];
  int reserved_c;
  signed char *unknown_10;
  int reserved_14[2];
};

class ImageLoader {
public:
  ImageLoader(BaseEngine *engine);
  virtual ~ImageLoader() {}
  virtual int Load(int *path) = 0;
  virtual int FreePixels() = 0;
  virtual int FlipVertically();
  virtual int GetPixels() = 0;

  BaseEngine *engine;
  ResourceManager *resources;
  Log *log;
  short width;
  short height;
  short bits_per_pixel;
  short pixel_format;
  short pixel_type;
  char reserved_1a[2];
  int size;
};

class BufferedImage : public ImageLoader {
public:
  BufferedImage(BaseEngine *engine);
  virtual int Load(int *path);
  virtual int FlipVertically();
  virtual int GetPixels();
  virtual int PrepareImage();
  virtual int DecodeByte(int value);
  virtual int Method7();

  int CheckSignature(BufferedImage *position);
  int ReadChunk(int *length, int *data, int *type, int *crc, BufferedImage *position);
  void ResetColorLimits(int unused);

  int unknown_20;
  char *file_data;
  int width_2;
  short height_2;
  char reserved_2e[2];
  int bit_depth;
  int color_type;
  int reserved_38[2];
  int interlace_method;
  HeapArray array;
  int transparent_red;
  int transparent_green;
  int transparent_blue;
  int unknown_58;
  Pixels *pixels;
};

class OwnedImage : public BufferedImage {
public:
  OwnedImage(BaseEngine *engine);
  virtual ~OwnedImage();
  virtual int FreePixels();
  virtual int FlipVertically();
  virtual int GetPixels();
  virtual int PrepareImage();
  virtual int DecodeByte(int value);
  virtual int Method7();

  void SwapRowBuffers(Unused *unused);

  int unknown_60;
  int filter_type;
  int column;
  int row;
  int unknown_70;
  int row_position;
  int pixel_byte_count;
  int red_value;
  int green_value;
  int blue_value;
  int reserved_88;
  int output_offset;
  int pass;
  int row_buffers;
  PngImage *current_row;
  unsigned char *previous_row;
};

class BmpImage : public ImageLoader {
public:
  BmpImage(BaseEngine *engine);
  virtual ~BmpImage();
  virtual int Load(int *path);
  virtual int FreePixels();
  virtual int FlipVertically();
  virtual int GetPixels();

  int CombinePaletteAndPixels();
  int ReadHeader(char *data, int size);
  int ReadInt16(char *data, int *offset);
  int ReadInt32(char *data, int *offset);
  int ReadPalette(char *data, int size);
  int ReadPaletteColour(char *data, int *offset);
  int ReadPixels(char *data, int size);

  int reserved_20;
  int *pixels;
  int *unknown_28;
  int unknown_2c;
  int data_offset;
};

struct Textures {
  Block152 *unknown_0;
  int list[46];
};

class TextureManager {
public:
  Texture *Load(String *name, int flags, int format);
  void Destroy(int should_free);

  int engine;
  int total_bytes;
  Textures textures;
};

struct Header {
  int destructor;
  int reserved_4[3];
  int data_offset;
};

struct Info {
  short unknown_0;
  short unknown_2;
  short unknown_4;
  unsigned char flag;
  char pad_7[1];
  short unknown_8;
  char pad_a[2];
};

struct SizeOut {
  AnyData *size;
};

struct WantedName {
  int length;
  int reserved_4;
  char unknown_8[1];
  char reserved_9[3];
};

struct Slot7 {
  Block25 *unknown_0;
};

struct TextureData {
  short unknown_0;
  char pad_2[510];
  unsigned char unknown_200;
};

struct Source2 {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  unsigned char source;
};

struct PixelImage {
  int reserved_0[4];
  short unknown_10;
  short unknown_12;
  unsigned short unknown_14;
  char reserved_16[14];
  Pixel *pixel;
};

struct KeyColour {
  unsigned char unknown_0;
  signed char key_red;
  signed char key_green;
};

struct Pixel {
  unsigned char unknown_0;
  signed char red;
  signed char green;
  unsigned char alpha;
};

struct Result2 {
  int reserved_0;
};

struct View2 {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Block25 {
  MethodOffsets2 *method_table;
  int reserved_4;
  String unknown_8;
};

struct Source3 {
  unsigned char unknown_0;
  unsigned char alpha_source;
  unsigned char unknown_2;
  unsigned char source;
};

struct Source6 {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
};

struct Texture29 {
  char reserved_0[5];
  unsigned char unknown_5;
  short width;
  short height;
  char reserved_a[2];
  Palette *palette;
  short *buffer;
  int unknown_14;
  unsigned short unknown_18;
  char reserved_1a[2];
};

struct Palette {
  char reserved_0[1];
  signed char source;
  signed char unknown_2;
  char reserved_3[1];
};

struct Block186 {
  int reserved_0;
  Function callback;
  int reserved_8[3];
  Function callback_2;
};

struct MipData {
  char reserved_0[5];
  signed char unknown_5;
  short unknown_6;
  short size;
  char reserved_a[2];
  int unknown_c;
  signed char *pixels;
  int unknown_14;
  int reserved_18[5];
  int unknown_2c;
  int size_class;
  int unknown_34;
  int unknown_38;
};

struct Slot5 {
  int *cached_texture;
};

struct Source8 {
  char reserved_0[3];
  signed char alpha;
};

struct Slot10 {
  Block207 *unknown_0;
};

struct Block207 {
  int reserved_0[3];
  int unknown_c;
  signed char unknown_10;
  char reserved_11[3];
  short unknown_14;
  char reserved_16[2];
};

#ifndef PC
extern const char Image_methods[];
extern const char OwnedImage_methods[];
extern const char BmpImage_methods[];
extern const char BufferedImage_methods[];
extern const char TextureManager_methods[];
extern const char ImageLoader_methods[];
extern const char table_19[];
extern const char table_49[];
extern const char empty_image_name[];
extern const int text_eap_used_d;
#endif

Texture *Texture_Create(Texture *, GameEngine *, String *, int, int);
int TextureManager_RemoveByName(Textures *, String *);
void TextureManager_Destroy2(Textures *, int);
void PixelImage_SetAlpha(PixelImage *, KeyColour *, int);
short *TextureData_ConvertTo16Bit(Texture29 *, int);

#endif
