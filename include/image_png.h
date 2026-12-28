#ifndef IMAGE_PNG_H
#define IMAGE_PNG_H

#include "common.h"
#include "lists.h"
#include "texture.h"

struct PngHeader {
  int width;
  int height;
  int bit_depth;
  int color_type;
  int compression;
  int filter_method;
  int interlace;
};

struct PngColorInfo {
  int reserved_0[3];
  int gamma;
};

class PngImage : public ImageLoader {
public:
  PngImage(BaseEngine *engine);
  virtual int Load(int *path);
  virtual int FreePixels();
  virtual int FlipVertically();
  virtual int GetPixels();

  RotationKeys5 *ReadLittleEndian16();
  AnyData *ReadLittleEndian32();
  int Decode(ByteArray *pixels, short *width, short *height, char *data, int data_size, int *color_type, int bit_depth);
  signed char *ReadBigEndian32();
  int ReadStoredChecksum(DataBuffer *unused);
  void UnfilterScanline(unsigned char *previous_row, int column, int row_index, int pixel_bytes, int filter_type);

  int unknown_20;
  ByteArray pixels;
  ByteArray unknown_34;
};

class PngInfo {
public:
  PngInfo();

  int color_type;
  int bit_depth;
  ByteArray palette;
  int key_defined;
  DataBuffer *key_red;
  DataBuffer *key_green;
  DataBuffer *key_blue;
  int width;
  int height;
  signed char compression_method;
  signed char filter_method;
  unsigned char interlace_method;
  char reserved_33[1];
  int background_defined;
  int background_red;
  int background_green;
  int background_blue;
};

class PngDecoder : public PngInfo {
public:
  void Decode(ByteArray *out, DataBuffer *data, int data_size);
  void DecodeArray(ByteArray *out, DataBuffer *data);
  void DecodeData(ByteArray *out, DataBuffer *data, unsigned int data_size);
  void ReadHeader(PngFileHeader *header, unsigned int data_size);
  void Reset();
  int Equals(PngDecoder *other);
  int GetBitsPerPixel();
  int IsGray(int unused_value, int unused_flag);

  int raw_color_type;
  int palette_2;
  ByteArray transparent_red;
  int reserved_5c[4];
  int row;
  int read_text_chunks;
  int ignore_crc;
  int pixel_byte_count;
  int error;
};

struct Pixels {
  char reserved_0[1];
  signed char unknown_1;
  signed char destination;
  unsigned char unknown_3;
};

struct Unused {
  int reserved_0[64];
};

struct Bytes2 {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  unsigned char unknown_3;
};

class PngColorMode {
public:
  PngColorMode();

  void Copy(ImageSource *source);
  int HasAlphaChannel();

  int unknown_0;
  int unknown_4;
  ByteArray byte_array;
  int reserved_18[4];
};

struct RawDepth {
  int unknown_0;
  int reserved_4[4];
  int unknown_14;
};

struct Position9 {
  int unknown_0;
  int reserved_4[5];
};

struct ByteArrayPosition {
  DataBuffer *out;
  int unknown_4;
  signed char *end;
};

#ifdef PC
struct alignas(4) RgbOffset {
#else
struct RgbOffset {
#endif
  char reserved_0[1];
  signed char green;
  signed char blue;
};

#ifdef PC
struct alignas(4) WideRgb {
#else
struct WideRgb {
#endif
  char reserved_0[1];
  unsigned char unknown_1;
  signed char red_high;
  signed char red_low;
  signed char green_high;
  signed char green_low;
};

struct PassHeights {
  int unknown_0[1];
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
};

struct PassOffsets {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
};

struct Decoder2 {
  int reserved_0[31];
  DataBuffer *out;
};

struct PngFileHeader {
  unsigned char unknown_0;
  signed char second_byte;
  signed char third_byte;
  signed char fourth_byte;
  signed char fifth_byte;
  signed char sixth_byte;
  signed char seventh_byte;
  unsigned char unknown_7;
  int reserved_8;
  unsigned char chunk_type;
  signed char type_second;
  signed char type_third;
  signed char type_fourth;
  int reserved_10[2];
  unsigned char bit_depth;
  unsigned char color_type;
  signed char compression_method;
  signed char filter_method;
  signed char interlace_method;
};

struct SourcePalette {
  signed char *palette_data;
};

#ifdef PC
struct alignas(4) PngBytes {
#else
struct PngBytes {
#endif
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  unsigned char unknown_3;
  unsigned char height_bytes;
  unsigned char unknown_5;
  char reserved_6[2];
  unsigned char bit_depth;
  unsigned char color_type;
  unsigned char compression;
  unsigned char filter_method;
  unsigned char interlace;
};

struct DataBuffer {
  signed char byte;
  unsigned char gray;
  signed char gray_2;
  unsigned char gray_alpha_value;
  int size;
  int unknown_8;
  int reserved_c[61];
};

#ifndef PC
extern const char PngImage_methods[];
extern char crc_checksum_object[];
#endif

int PngImage_ConvertColor(int, DataBuffer *, PngDecoder *, PngDecoder *, int, int);
void PngImage_DecodePass(DataBuffer *, DataBuffer *, DataBuffer *, DataBuffer *, signed char *, int, int, int, int, int,
                         unsigned int, unsigned int, unsigned int);
int PngImage_UnfilterLine(int, DataBuffer *, signed char *, unsigned char *, int, unsigned int, int);
PngDecoder *PngDecoder_Create(PngDecoder *);
DataBuffer *PngDecoder_HasError(Decoder2 *);
int PngColorMode_CheckDepth(unsigned int, int);
int PngColorMode_GetChannelCount(unsigned int, int, int);
int Crc32_Compute(int, DataBuffer *, int);
void PngHeader_Parse(PngHeader *, PngBytes *);
int PngTransparency_Parse(int *, unsigned int, PngBytes *, int);

#endif
