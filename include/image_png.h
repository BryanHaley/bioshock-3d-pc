#ifndef IMAGE_PNG_H
#define IMAGE_PNG_H

#include "common.h"
#include "lists.h"

struct PngHeader {
  int width;
  int height;
  int bit_depth;
  int color_type;
  int compression;
  int filter_method;
  int interlace;
};

struct PngPalette {
  int color_count;
  signed char *colors;
};

struct PngColorInfo {
  int reserved_0[3];
  int gamma;
};

struct PngImage {
  Bytes *bytes;
  int reserved_4;
  ResourceManager *resources;
  Log *log;
  int reserved_10[5];
  char *file_data;
  PngHeader header;
  PngPalette palette;
  PngColorInfo color_info;
};

struct PngImage2 {
  int methods;
  int reserved_4;
  ResourceManager *resources;
  int reserved_c;
  short width;
  short height;
  char reserved_14[2];
  short has_alpha;
  short pixel_type;
  char reserved_1a[6];
  int unknown_20;
  ByteArray pixels;
};

struct PngDecoder {
  int unknown_0;
  int unknown_4;
  int reserved_8[2];
  short width;
  short height;
  int reserved_14;
  int unknown_18;
  int reserved_1c[5];
  int bit_depth;
  int color_type;
  int reserved_38[2];
  int interlace_method;
  int palette_size;
  Palette *palette;
  int transparent_red;
  int transparent_green;
  int transparent_blue;
  int reserved_58;
  Pixels *pixels;
  int reserved_60;
  int filter_type;
  int column;
  int row;
  int reserved_70;
  int row_position;
  int pixel_byte_count;
  int red_value;
  int green_value;
  int blue_value;
  int reserved_88;
  int output_offset;
  int pass;
  int unknown_94;
  CurrentRow *current_row;
  unsigned char *previous_row;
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

struct Decoder {
  int reserved_0[4];
  short image_width;
  short image_height;
  int reserved_14[5];
  int width;
  short height;
  char reserved_2e[2];
  int bit_depth;
  int color_type;
  int reserved_38[9];
  int pixels;
  int unknown_60;
  int unknown_64;
  int unknown_68;
  int unknown_6c;
  int unknown_70;
  int unknown_74;
  int unknown_78;
  int reserved_7c[4];
  int unknown_8c;
  int unknown_90;
  int row_buffers;
  int current_row;
  int previous_row;
};

struct PngColorMode {
  int unknown_0;
  int unknown_4;
  ByteArray byte_array;
};

struct RawDepth {
  int unknown_0;
  int reserved_4[4];
  int unknown_14;
};

struct PngColorState {
  int color_type;
  int bit_depth;
  signed char *palette;
  unsigned int palette_size;
  int reserved_10[2];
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
  int raw_color_type;
  int raw_bit_depth;
  int reserved_4c[8];
  int color_convert;
  int read_text_chunks;
  int ignore_crc;
  int ignore_adler;
  int error;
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

struct RgbOffset {
  char reserved_0[1];
  signed char green;
  signed char blue;
};

struct WideRgb {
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

struct Target11 {
  int reserved_0[17];
  int unknown_44;
  DataBuffer *out;
  int reserved_4c;
  int unknown_50;
  int reserved_54[2];
  int unknown_5c;
  int key_red;
  int key_green;
  int key_blue;
};

struct SourcePalette {
  signed char *palette_data;
};

struct PngBytes {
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

struct CurrentRow {
  char reserved_0[1];
  signed char green_byte;
  signed char blue_byte;
  unsigned char unknown_3;
  signed char unknown_4;
  unsigned char unknown_5;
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

extern const char PngImage_methods[];
extern char crc_checksum_object[];

PngImage2 *PngImage_Create(PngImage2 *, Engine *);
int PngImage_CheckSignature(PngImage *, PngImage *);
void PngImage_ClearPixels(PngImage2 *, DataBuffer *);
int PngImage_ConvertColor(int, DataBuffer *, PngColorState *, PngColorState *, int, int);
int PngImage_Decode(PngImage2 *, ByteArray *, short *, short *, char *, int, int *, int);
void PngImage_DecodePass(DataBuffer *, DataBuffer *, DataBuffer *, DataBuffer *, signed char *, int, int, int, int, int,
                         unsigned int, unsigned int, unsigned int);
int PngImage_GetPixels(PngImage2 *);
int PngImage_Load(PngImage *, int *);
int PngImage_Load2(PngImage2 *, int *);
signed char *PngImage_ReadBigEndian32(Bytes *);
int PngImage_ReadChunk(PngImage *, int *, int *, int *, int *, PngImage *);
int PngImage_UnfilterLine(int, DataBuffer *, signed char *, unsigned char *, int, unsigned int, int);
int PngImage_Destroy(ImageLoader *, int);
PngDecoder *PngDecoder_Create(PngDecoder *);
void PngDecoder_Decode(PngColorState *, ByteArray *, DataBuffer *, int);
void PngDecoder_DecodeArray(PngColorState *, ByteArray *, DataBuffer *);
int PngDecoder_DecodeByte(PngDecoder *, int);
void PngDecoder_DecodeData(PngColorState *, ByteArray *, DataBuffer *, unsigned int);
DataBuffer *PngDecoder_HasError(Decoder2 *);
int PngDecoder_PrepareImage(Decoder *);
void PngDecoder_ReadHeader(PngColorState *, PngFileHeader *, unsigned int);
void PngDecoder_Reset(PngColorState *);
PngColorMode *PngColorMode_Create(PngColorMode *);
int PngColorMode_CheckDepth(unsigned int, int);
void PngColorMode_Copy(Target11 *, ImageSource *);
int PngColorMode_Equals(PngColorState *, PngColorState *);
int PngColorMode_GetBitsPerPixel(PngColorState *);
int PngColorMode_GetChannelCount(unsigned int, int, int);
int PngColorMode_HasAlphaChannel(PngColorState *);
int PngColorMode_IsGray(PngColorState *, int, int);
int Crc32_Compute(int, DataBuffer *, int);
void PngHeader_Parse(PngHeader *, PngBytes *);
PngDecoder *PngInfo_Create(PngDecoder *);
int PngPalette_Load(PngPalette *, unsigned int, PngBytes *);
int PngTransparency_Parse(int *, unsigned int, PngBytes *, int);

#endif
