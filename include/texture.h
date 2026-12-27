#ifndef TEXTURE_H
#define TEXTURE_H

#include "common.h"
#include "lists.h"

struct Image {
  int methods;
  short width;
  short height;
  char reserved_8[2];
  short colors;
  short frame_width;
  char reserved_e[2];
  int is_animated;
  Image *image;
  Engine *engine;
  Stream *stream;
  int unknown_20;
  int resource_id;
};

struct Texture {
  int reserved_0;
  Model *model;
  char reserved_8[83];
  unsigned char unknown_5b;
};

struct OwnedImage {
  int methods;
  int reserved_4[3];
  short unknown_10;
  short unknown_12;
  int reserved_14[12];
  Array array;
  int unknown_94;
  int unknown_98;
  int unknown_9c;
};

struct BmpImage {
  int methods;
  Engine *engine;
  int reserved_8[2];
  short width;
  short height;
  char reserved_14[2];
  short bytes_per_pixel;
  short pixel_type;
  char reserved_1a[10];
  int *pixels;
  int *unknown_28;
  int unknown_2c;
  int data_offset;
};

struct BufferedImage {
  int methods;
  int reserved_4[7];
  int unknown_20;
  int reserved_24[10];
  int unknown_4c;
  int unknown_50;
  int unknown_54;
  int unknown_58;
};

struct Textures {
  Block152 *unknown_0;
  List list;
};

struct TextureManager {
  int engine;
  int total_bytes;
  Textures textures;
};

struct ImageLoader {
  int methods;
  Engine *engine;
  ResourceManager *resources;
  Log *log;
  int reserved_10[13];
  Array array;
};

struct ImageData {
  Header *header;
  int reserved_4[3];
  unsigned short unknown_10;
  unsigned short unknown_12;
  short unknown_14;
  unsigned short format;
  int reserved_18;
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

struct ImageHolder {
  int reserved_0;
  unsigned short width;
  unsigned short height;
  int reserved_8[3];
  Image *image;
};

struct TextureData {
  short unknown_0;
  char pad_2[510];
  unsigned char unknown_200;
};

struct Image2 {
  int reserved_0[4];
  short width;
  short unknown_12;
  unsigned short unknown_14;
  short unknown_16;
  short unknown_18;
  char reserved_1a[2];
  int unknown_1c;
  int reserved_20;
  Source2 *source;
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

struct Texture28 {
  char reserved_0[5];
  signed char unknown_5;
  short width;
  short height;
  char reserved_a[6];
  signed char *unknown_10;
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

struct Image3 {
  int reserved_0[4];
  short width;
  short height;
  char reserved_14[2];
  unsigned short unknown_16;
};

struct Source3 {
  unsigned char unknown_0;
  unsigned char alpha_source;
  unsigned char unknown_2;
  unsigned char source;
};

struct Image4 {
  int reserved_0[4];
  short width;
  short height;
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

struct Image6 {
  int reserved_0[4];
  short unknown_10;
  short height;
  int reserved_14[18];
  signed char *pixels;
};

struct Image8 {
  int reserved_0[4];
  short unknown_10;
  short unknown_12;
  unsigned short unknown_14;
  char reserved_16[14];
  Source8 *source;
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

struct Image9 {
  int reserved_0[4];
  short width;
  short height;
  unsigned short bits_per_pixel;
  char reserved_16[14];
  Pixels *pixels;
};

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

Image *Image_Create(Image *, Engine *);
unsigned char *Image_CreateGrayscale(Image9 *);
int Image_ConvertToRgba(Image2 *, int);
int Image_DrawFrame(ImageHolder *, int, int, int, int);
int Image_DrawRegion(Image *, int, int, int, int, int, int);
signed char *Image_ExtractAlpha(Image8 *);
int Image_FlipRows(Image6 *);
int Image_LoadById(Image *, int, int);
int Image_LoadByName(Image *, NameBuffer *, int);
Pixels *Image_MakeLuminanceAlpha(Image2 *);
short *Image_MakeRgba4444(Image2 *);
short *Image_MakeRgba5551(Image2 *);
int Image_SetParameter(Image *, int, int, int);
int Image_UploadRgb565(Image4 *);
int Image_UploadRgba5551(Image3 *);
int Image_Destroy(Image *, int);
BmpImage *BmpImage_Create(BmpImage *, Engine *);
int BmpImage_CombinePaletteAndPixels(BmpImage *);
int BmpImage_FlipVertically(BmpImage *);
void BmpImage_FreeBuffers(BmpImage *);
int *BmpImage_GetPixels(BmpImage *);
int BmpImage_Load(BmpImage *, int *);
int BmpImage_ReadHeader(BmpImage *, char *, int);
int BmpImage_ReadInt16(BmpImage *, char *, int *);
int BmpImage_ReadInt32(BmpImage *, char *, int *);
int BmpImage_ReadPalette(BmpImage *, char *, int);
int BmpImage_ReadPaletteColour(BmpImage *, char *, int *);
int BmpImage_ReadPixels(BmpImage *, char *, int);
int BmpImage_Destroy(BmpImage *, int);
int *Texture_Create(int *, Engine *, String *, int, int);
MipData *Texture_CreateSmallCopy(Texture28 *);
RenderContext *Texture_Bind(Texture *);
RenderContext *Texture_Upload(int *);
void Texture_UploadImage(int *, int, int);
int Texture_Destroy(int *, int);
int *TextureManager_Load(TextureManager *, String *, int, int);
int TextureManager_RemoveByName(Textures *, String *);
int TextureManager_Destroy(TextureManager *, int);
Result2 *TextureManager_Destroy2(Textures *, int);
BufferedImage *BufferedImage_Create(BufferedImage *, Engine *);
void BufferedImage_ResetColorLimits(BufferedImage *, int);
void BufferedImage_Destroy(ImageLoader *);
OwnedImage *OwnedImage_Create(OwnedImage *, Engine *);
int OwnedImage_Destroy(OwnedImage *, int);
void ImageLoader_Create(ImageLoader *, Engine *);
void PixelImage_SetAlpha(PixelImage *, KeyColour *, int);
short *TextureData_ConvertTo16Bit(Texture29 *, int);
Block207 *TextureList_Find(List *, int, int, int);

#endif
