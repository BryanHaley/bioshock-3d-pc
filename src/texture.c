// Textures and the images they come from.

#include "bioshock.h"

Image *Image_Create(Image *image, Engine *engine) {
  Shell *shell;
  Shell *shell_again;
  int *name_field;

  if (image == NULL) {
    image = (Image *)operator_new(44);
    if (image == NULL) {
      image = NULL;
      return image;
    }
  }
  image->methods = (int)Image_methods;
  name_field = (int *)((int)image + 40);
  *name_field = 0;
  image->resource_id = -1;
  image->engine = engine;
  String_AssignText((String *)((int)image + 40), (char *)empty_image_name);
  shell = GetApp()->shell;
  image->unknown_20 = GetApp()->shell->unknown_0->callback(shell, 0x100100c, &image->stream);
  shell_again = GetApp()->shell;
  image->unknown_20 = GetApp()->shell->unknown_0->callback(shell_again, 0x1004004, &image->image);
  return image;
}

unsigned char *Image_CreateGrayscale(Image9 *image) {
  unsigned char *grey;
  Pixels *source;
  int row;
  int i;
  unsigned char *output;

  if (image->bits_per_pixel != 32) {
    return NULL;
  }
  grey = MALLOC(image->width * image->height);
  if (grey == NULL) {
    return NULL;
  }
  source = image->pixels;
  row = 0;
  output = grey;
  for (; image->height > row; row++) {
    for (i = 0; image->width > i; i++) {
      *output = (signed char)((unsigned int)(*(unsigned char *)&*source + *(unsigned char *)&source->unknown_1 +
                                             *(unsigned char *)&source->destination) /
                              3);
      source = (Pixels *)((int)source + 4);
      output = &output[1];
    }
  }
  return grey;
}

int Image_ConvertToRgba(Image2 *image, int alpha) {
  Source2 *pixels;
  short width;
  int row_bits;
  Source2 *source;
  int row;
  Source2 *old_pixels;
  int column;
  Source2 *destination;

  if (image->unknown_14 == 24) {
    pixels = MALLOC(image->width * image->unknown_12 * 4);
    if (pixels != NULL) {
      width = image->width;
      image->unknown_1c = width * image->unknown_12 * 4;
      row_bits = 24 * width;
      source = image->source;
      row = 0;
      destination = pixels;
      for (; image->unknown_12 > row; row = (short)(row + 1)) {
        column = 0;
        while (image->width > column) {
          *(signed char *)&*destination = *(signed char *)&*source;
          column = (short)(column + 1);
          *(signed char *)&destination->unknown_1 = *(signed char *)&source->unknown_1;
          *(signed char *)&destination->unknown_2 = *(signed char *)&source->unknown_2;
          destination->source = (signed char)alpha;
          destination = (Source2 *)((int)destination + 4);
          source = (Source2 *)&source->source;
        }
        source = (Source2 *)((int)source + (short)((unsigned int)(((row_bits + 31) & -32) - row_bits) >> 3));
      }
      old_pixels = image->source;
      FREE(old_pixels);
      image->source = pixels;
      *(short *)&image->unknown_14 = 32;
      image->unknown_18 = 5121;
      image->unknown_16 = 1;
      return 1;
    }
    return 0;
  }
  return image->unknown_14;
}

int Image_DrawFrame(ImageHolder *image, int x, int y, int source_x, int source_y) {
  Image_SetParameter(image->image, 0, image->width, image->height);
  Image_SetParameter(image->image, 1, source_x, source_y);
  return ((Function)AT(int, image->image->methods, 8))(image->image, x, y);
}

int Image_DrawRegion(Image *image, int x, int y, int source_x, int source_y, int width, int height) {
  Image_SetParameter(image->image, 0, width, height);
  Image_SetParameter(image->image, 1, source_x, source_y);
  return ((Function)AT(int, image->image->methods, 8))(image->image, x, y);
}

signed char *Image_ExtractAlpha(Image8 *image) {
  signed char *pixels;
  Source8 *source;
  int row;
  int column;
  signed char alpha;
  signed char *destination;

  if (image->unknown_14 != 32) {
    return NULL;
  }
  pixels = MALLOC(image->unknown_10 * image->unknown_12);
  if (pixels == NULL) {
    return NULL;
  }
  source = image->source;
  row = 0;
  destination = pixels;
  for (; image->unknown_12 > row; row++) {
    column = 0;
    while (image->unknown_10 > column) {
      alpha = source->alpha;
      source = (Source8 *)((int)source + 4);
      column++;
      *destination = alpha;
      destination = &destination[1];
    }
  }
  return pixels;
}

int Image_FlipRows(Image6 *image) {
  int row_bytes;
  short height;
  int bottom_offset;
  int row;
  int column;
  signed char *pixels;
  int bottom;
  signed char bottom_byte;
  int top_offset;
  int top;
  signed char top_byte;
  signed char *target_pixels;

  row_bytes = image->unknown_10 * 4;
  height = image->height;
  bottom_offset = (height - 1) * row_bytes;
  row = 0;
  top_offset = 0;
  for (; row < height >> 1; row++) {
    column = 0;
    while (column < row_bytes) {
      pixels = image->pixels;
      bottom = bottom_offset + column;
      bottom_byte = pixels[bottom];
      top = top_offset + column;
      top_byte = pixels[top];
      pixels[top] = bottom_byte;
      target_pixels = image->pixels;
      column++;
      target_pixels[bottom] = top_byte;
    }
    top_offset += row_bytes;
    bottom_offset -= row_bytes;
  }
  return 1;
}

int Image_LoadById(Image *image, int resource_id, int transparency) {
  int size;
  Info info;
  char *source;
  int copy;
  int flag;

  size = 0;
  source = ResourceManager_LoadById(image->engine->resources, (AnyData *)resource_id, (SizeOut *)&size);
  copy = (int)MALLOC(size);
  MEMMOVE(copy, source, size);
  ResourceManager_UnloadById(image->engine->resources, (AnyData *)resource_id);
  image->resource_id = resource_id;
  image->stream->unknown_0->callback_2(image->stream, copy, size, 0, 0);
  ((Function)AT(int, image->image->methods, 32))(image->image, image->stream);
  if (transparency != 0) {
    Image_SetParameter(image->image, 3, 7, transparency);
  }
  ((Function)AT(int, image->image->methods, 16))(image->image, &info);
  image->width = info.unknown_0;
  image->height = info.unknown_2;
  image->colors = info.unknown_4;
  flag = info.flag;
  if (flag != 0) {
    flag = 1;
  }
  image->is_animated = flag;
  image->frame_width = info.unknown_8;
  return 1;
}

int Image_LoadByName(Image *image, NameBuffer *name, int transparency) {
  int size;
  Info info;
  char *source;
  int copy;
  int flag;

  size = 0;
  source = ResourceManager_Load(image->engine->resources, name, (SizeOut *)&size);
  String_AssignText((String *)((int)image + 40), (char *)name);
  copy = (int)MALLOC(size);
  MEMMOVE(copy, source, size);
  ResourceManager_Unload(image->engine->resources, (char *)name);
  image->stream->unknown_0->callback_2(image->stream, copy, size, 0, 0);
  ((Function)AT(int, image->image->methods, 32))(image->image, image->stream);
  if (transparency != 0) {
    Image_SetParameter(image->image, 3, 7, transparency);
  }
  ((Function)AT(int, image->image->methods, 16))(image->image, &info);
  image->width = info.unknown_0;
  image->height = info.unknown_2;
  image->colors = info.unknown_4;
  flag = info.flag;
  if (flag != 0) {
    flag = 1;
  }
  image->is_animated = flag;
  image->frame_width = info.unknown_8;
  return 1;
}

Pixels *Image_MakeLuminanceAlpha(Image2 *image) {
  Pixels *pixels;
  Source2 *source;
  int row;
  int i;
  Pixels *destination;

  if (image->unknown_14 == 24) {
    Image_ConvertToRgba(image, 255);
  }
  if (image->unknown_14 != 32) {
    return NULL;
  }
  pixels = MALLOC(image->width * image->unknown_12 * 2);
  if (pixels == NULL) {
    return NULL;
  }
  source = image->source;
  row = 0;
  destination = pixels;
  for (; image->unknown_12 > row; row++) {
    for (i = 0; image->width > i; i++) {
      destination->unknown_1 = *(signed char *)&source->source;
      *(unsigned char *)&*destination =
          (signed char)((unsigned int)(source->unknown_0 + source->unknown_1 + source->unknown_2) / 3);
      source = (Source2 *)((int)source + 4);
      destination = (Pixels *)&destination->destination;
    }
  }
  return pixels;
}

short *Image_MakeRgba4444(Image2 *image) {
  short *pixels;
  Source2 *source;
  int row;
  int column;
  short *destination;
  short old_pixel;
  int red;
  int green;
  int blue;

  if (image->unknown_14 == 24) {
    Image_ConvertToRgba(image, 255);
  }
  if (image->unknown_14 != 32) {
    return NULL;
  }
  pixels = (short *)operator_new_array(image->width * image->unknown_12 * 2);
  if (pixels == NULL) {
    return NULL;
  }
  source = image->source;
  row = 0;
  destination = pixels;
  for (; image->unknown_12 > row; row++) {
    column = 0;
    while (image->width > column) {
      old_pixel = *destination;
      column++;
      red = (unsigned int)source->unknown_0 >> 4 << 12;
      *destination = (old_pixel & 4095) | (short)red;
      green = (unsigned int)source->unknown_1 >> 4 << 8;
      *destination = ((old_pixel & 4095) | (short)red) & -3841 | (short)green;
      blue = (unsigned int)source->unknown_2 >> 4 << 4;
      *destination = (((old_pixel & 4095) | (short)red) & -3841 | (short)green) & -241 | (short)blue;
      *destination = (short)red | (short)green | (short)blue | (short)((unsigned int)source->source >> 4);
      source = (Source2 *)((int)source + 4);
      destination = &destination[1];
    }
  }
  return pixels;
}

short *Image_MakeRgba5551(Image2 *image) {
  short *pixels;
  Source2 *source;
  int row;
  int column;
  short *destination;
  short old_pixel;
  int red;
  int green;
  int blue;

  if (image->unknown_14 == 24) {
    Image_ConvertToRgba(image, 255);
  }
  if (image->unknown_14 != 32) {
    return NULL;
  }
  pixels = MALLOC(image->width * image->unknown_12);
  if (pixels == NULL) {
    return NULL;
  }
  source = image->source;
  row = 0;
  destination = pixels;
  for (; image->unknown_12 > row; row++) {
    column = 0;
    while (image->width > column) {
      old_pixel = *destination;
      column++;
      red = (unsigned int)source->unknown_0 >> 3 << 11;
      *destination = (old_pixel & 2047) | (short)red;
      green = (unsigned int)source->unknown_1 >> 3 << 6;
      *destination = ((old_pixel & 2047) | (short)red) & -1985 | (short)green;
      blue = (unsigned int)source->unknown_2 >> 3 << 1;
      *destination = (((old_pixel & 2047) | (short)red) & -1985 | (short)green) & -63 | (short)blue;
      *destination = (short)red | (short)green | (short)blue | (short)((unsigned int)source->source >> 7);
      source = (Source2 *)((int)source + 4);
      destination = &destination[1];
    }
  }
  return pixels;
}

int Image_SetParameter(Image *image, int parameter_id, int first_value, int second_value) {
  return ((Function)AT(int, image->methods, 20))(image, parameter_id, first_value, second_value);
}

int Image_UploadRgb565(Image4 *image) {
  unsigned short width;
  unsigned short height;
  Source6 *source;
  short *pixels;
  int row;
  int result;
  Function free_memory;
  int i;
  short *destination;
  Image4 *self;

  width = image->width;
  height = image->height;
  self = image;
  source = (Source6 *)VCALL(self, 16)(self);
  pixels = MALLOC(width * height * 2);
  row = 0;
  destination = pixels;
  for (; row < height; row++) {
    for (i = 0; i < width; i++) {
      *destination = (short)((source->unknown_0 & 248) << 8) | (short)((source->unknown_1 & 252) << 3) |
                     (short)((unsigned int)source->unknown_2 >> 3);
      source = (Source6 *)((int)source + 4);
      destination = &destination[1];
    }
  }
  result = Renderer_SetTextureImage(1, 0, 0, *(unsigned short *)&image->width, *(unsigned short *)&image->height, 0, 0,
                                    5, pixels);
  if (pixels != NULL) {
    free_memory = GET_HELPER()->free;
    return free_memory(pixels);
  }
  return result;
}

int Image_UploadRgba5551(Image3 *image) {
  unsigned short width;
  unsigned short height;
  Source3 *source;
  short *pixels;
  int row;
  int result;
  Function free_memory;
  int i;
  int red;
  int green;
  int blue;
  Source3 *alpha_source;
  short *destination;
  short pixel;
  short opaque_pixel;
  Image3 *self;

  width = image->width;
  height = image->height;
  self = image;
  source = (Source3 *)VCALL(self, 16)(self);
  pixels = MALLOC(width * height * 2);
  row = 0;
  destination = pixels;
  for (; row < height; row++) {
    for (i = 0; i < width; i++) {
      red = (source->unknown_0 & 248) << 8;
      green = (source->alpha_source & 248) << 3;
      blue = (unsigned int)source->unknown_2 >> 2;
      pixel = (short)red | (short)green | (short)blue & 62;
      opaque_pixel = (short)red | (short)green | (short)blue & 62;
      if (image->unknown_16 == 1) {
        alpha_source = (Source3 *)&source->alpha_source;
        if (source->source > 128) {
          pixel = (short)red | (short)green | (short)blue & 62 | 1;
        } else {
          pixel = opaque_pixel;
        }
        source = alpha_source;
      }
      *destination = pixel;
      source = (Source3 *)&source->source;
      destination = &destination[1];
    }
  }
  result = Renderer_SetTextureImage(1, 0, 1, *(unsigned short *)&image->width, *(unsigned short *)&image->height, 0, 1,
                                    7, pixels);
  if (pixels != NULL) {
    free_memory = GET_HELPER()->free;
    return free_memory(pixels);
  }
  return result;
}

int Image_Destroy(Image *image, int free_memory) {
  String *name;
  int name_header;

  image->methods = (int)Image_methods;
  if (image->image != NULL) {
    ((Function)AT(int, image->image->methods, 4))(image->image);
    image->image = NULL;
  }
  if (image->stream != NULL) {
    image->stream->unknown_0->callback(image->stream);
    image->stream = NULL;
  }
  name = (String *)((int)image + 40);
  if (image->resource_id != -1) {
    ResourceManager_UnloadById(image->engine->resources, (AnyData *)image->resource_id);
    image->resource_id = -1;
  } else {
    if (String_CStr(name) != 0) {
      name_header = (int)name->data;
      if (name_header != 0) {
        name_header = *(int *)name_header;
      }
      if (name_header == (int)String_TextLength(name, (char *)*(const int *)&text_eap_used_d) &&
          STRCMP(&name->data[8], *(const int *)&text_eap_used_d) == 0) {
        goto release_name;
      }
    }
    ResourceManager_UnloadById(image->engine->resources, (AnyData *)image->resource_id);
  }
release_name:;
  String_Destroy(name, 0);
  image->methods = (int)table_19;
  if (free_memory != 0) {
    return operator_delete((int)image);
  }
  return (int)table_19;
}

BmpImage *BmpImage_Create(BmpImage *image, Engine *engine) {
  if (image == NULL) {
    image = (BmpImage *)operator_new(52);
    if (image == NULL) {
      image = NULL;
      return image;
    }
  }
  ImageLoader_Create((ImageLoader *)image, engine);
  image->methods = (int)BmpImage_methods;
  image->engine = engine;
  image->pixels = NULL;
  image->unknown_28 = NULL;
  return image;
}

int BmpImage_CombinePaletteAndPixels(BmpImage *image) {
  int buffer;
  int index;
  View2 *view;

  buffer = (int)operator_new_array(image->width * image->height + 1024);
  image->pixels = (int *)buffer;
  if (buffer != 0) {
    index = 0;
    do {
      memcpy((void *)(buffer + index * 4), &image->unknown_28[index], 4);
      index++;
    } while (index < 256);
    view = (View2 *)&image->pixels;
    MEMMOVE(view->unknown_0 + 1024, view->unknown_8, image->width * image->height);
    return 1;
  }
  return 0;
}

int BmpImage_FlipVertically(BmpImage *image) {
  int *data;
  short width;
  int i;
  int j;
  int index;
  signed char swap;

  data = image->pixels;
  width = image->width;
  for (i = 0; i < image->height >> 1; i++) {
    for (j = 0; j < width; j++) {
      index = i * width + j;
      swap = *(signed char *)((int)data + index + 1024);
      *(signed char *)((int)data + index + 1024) =
          *(signed char *)((int)data + ((image->height - 1 - i) * width + j) + 1024);
      *(signed char *)((int)data + ((image->height - 1 - i) * width + j) + 1024) = swap;
    }
  }
  return 1;
}

void BmpImage_FreeBuffers(BmpImage *image) {
  if (image->pixels != NULL) {
    operator_delete((int)image->pixels);
    image->pixels = NULL;
  }
  if (image->unknown_28 != NULL) {
    operator_delete((int)image->unknown_28);
    image->unknown_28 = NULL;
  }
  if (image->unknown_2c != 0) {
    operator_delete(image->unknown_2c);
    image->unknown_2c = 0;
  }
}

int *BmpImage_GetPixels(BmpImage *image) { return image->pixels; }

int BmpImage_Load(BmpImage *image, int *path) {
  int file_name;
  int file_size;
  char *file_data;
  int old_text;
  int is_loaded;
  int old_name;

  file_name = 0;
  String_CreateFromPrefix((PrefixString *)&file_name, path, 0);
  file_data = ResourceManager_Load(image->engine->resources, (NameBuffer *)String_GetText((String *)&file_name),
                                   (SizeOut *)&file_size);
  if (file_data == NULL) {
    old_text = file_name;
    is_loaded = 0;
    FREE(old_text);
  } else {
    is_loaded = BmpImage_ReadHeader(image, file_data, file_size);
    if (is_loaded != 0) {
      is_loaded = BmpImage_ReadPalette(image, file_data, file_size);
      if (is_loaded != 0) {
        is_loaded = BmpImage_ReadPixels(image, file_data, file_size);
        if (is_loaded != 0) {
          is_loaded = BmpImage_CombinePaletteAndPixels(image);
        }
      }
    }
    image->bytes_per_pixel = 3;
    image->pixel_type = 5121;
    ResourceManager_Unload(image->engine->resources, (char *)String_GetText((String *)&file_name));
    old_name = file_name;
    FREE(old_name);
  }
  return is_loaded;
}

int BmpImage_ReadHeader(BmpImage *image, char *data, int size) {
  int offset;
  int result;

  offset = 28;
  if (BmpImage_ReadInt16(image, data, &offset) != 8) {
    return 0;
  }
  offset = 32;
  if (BmpImage_ReadInt16(image, data, &offset) != 0) {
    return 0;
  }
  offset = 10;
  image->data_offset = BmpImage_ReadInt32(image, data, &offset);
  offset = 18;
  image->width = BmpImage_ReadInt32(image, data, &offset);
  image->height = BmpImage_ReadInt32(image, data, &offset);
  result = 1;
  return result;
}

int BmpImage_ReadInt16(BmpImage *image, char *data, int *offset) {
  int position;
  unsigned char low_byte;

  position = *offset;
  *offset = position + 1;
  low_byte = *(signed char *)&data[position];
  *offset = position + 2;
  return low_byte | (data[position + 1] << 8);
}

int BmpImage_ReadInt32(BmpImage *image, char *data, int *offset) {
  int position;
  unsigned char byte_0;
  unsigned char byte_1;
  unsigned char byte_2;

  position = *offset;
  *offset = position + 1;
  byte_0 = *(signed char *)&data[position];
  *offset = position + 2;
  byte_1 = *(signed char *)&data[position + 1];
  *offset = position + 3;
  byte_2 = *(signed char *)&data[position + 2];
  *offset = position + 4;
  return byte_0 | (byte_1 << 8) | (byte_2 << 16) | (data[position + 3] << 24);
}

int BmpImage_ReadPalette(BmpImage *image, char *data, int size) {
  int offset;
  int index;

  offset = 54;
  index = 0;
  image->unknown_28 = (int *)operator_new_array(1024);
  do {
    image->unknown_28[index] = BmpImage_ReadPaletteColour(image, data, &offset);
    index++;
  } while (index < 256);
  return 1;
}

int BmpImage_ReadPaletteColour(BmpImage *image, char *data, int *offset) {
  int position;
  unsigned char byte_0;
  unsigned char byte_1;
  unsigned char byte_2;

  position = *offset;
  *offset = position + 1;
  byte_0 = *(signed char *)&data[position];
  *offset = position + 2;
  byte_1 = *(signed char *)&data[position + 1];
  *offset = position + 3;
  byte_2 = *(signed char *)&data[position + 2];
  *offset = position + 4;
  return byte_0 | (byte_1 << 8) | (byte_2 << 16) | (data[position + 3] << 24);
}

int BmpImage_ReadPixels(BmpImage *image, char *data, int size) {
  int data_offset;
  int row_size;
  int i;

  data_offset = image->data_offset;
  image->unknown_2c = (int)operator_new_array(image->width * image->height);
  row_size = image->width;
  if ((row_size & 1) != 0) {
    row_size = (short)(row_size + 1);
  }
  for (i = 0; image->height > i; i = (short)(i + 1)) {
    MEMMOVE(image->width * i + image->unknown_2c, row_size * i + data_offset + (int)data, image->width);
  }
  return 1;
}

int BmpImage_Destroy(BmpImage *image, int should_free) {
  image->methods = (int)BmpImage_methods;
  BmpImage_FreeBuffers(image);
  image->methods = (int)ImageLoader_methods;
  if (should_free != 0) {
    return operator_delete((int)image);
  }
  return (int)ImageLoader_methods;
}

// Loads a picture file, choosing the reader from the file's ending.
int *Texture_Create(int *texture, Engine *engine, String *name, int options, int unused) {
  int path;
  int path_copy;
  char bmp_path[100];
  char message[128];
  int extension;
  int extension_part;
  int png_text;
  int bmp_text;
  int extension_parts[2];
  char level_message[80];
  char tga_message[32];
  char unknown_message[8];
  NameBuffer *name_length;
  int extension_start;
  int path_length;
  int extension_chars;
  int old_part;
  int is_tga;
  int old_tga_text;
  int is_png;
  int old_png_text;
  ImageData *loader;
  int is_bmp;
  int old_bmp_text;
  NameBuffer *extension_length;
  ImageData *image;
  Header *loader_methods;
  int destructor;
  int zero;
  NameBuffer *path_chars;
  int old_extension;
  int old_path_copy;
  int old_path;
  int old_extension2;
  int old_path_copy2;
  int old_path2;

  String_CopyConstruct((String *)&path, name);
  if (texture == NULL) {
    texture = (int *)operator_new(28);
    if (texture == NULL) {
      texture = NULL;
      return texture;
    }
  }
  texture[1] = 0;
  String_CopyConstruct((String *)&path_copy, (String *)&path);
  name_length = (NameBuffer *)String_GetLength((String *)&path);
  MEMMOVE(bmp_path, String_CStr((String *)&path), name_length);
  *(signed char *)((int)bmp_path + String_GetLength((String *)&path) - 1) = 112;
  *(signed char *)((int)bmp_path + String_GetLength((String *)&path) - 2) = 109;
  *(signed char *)((int)bmp_path + String_GetLength((String *)&path) - 3) = 98;
  bmp_path[String_GetLength((String *)&path)] = 0;
  String_AssignText((String *)&path, bmp_path);
  String_Assign((BoundingBox *)&texture[1], &path_copy);
  texture[6] = (int)engine;
  SPRINTF(message, "\t\t> Entering texture constructor  ");
  Log_Print((Log *)AT(int, texture[6], 12), message, 0);
  extension_start = String_GetLength((String *)&path) - 3;
  path_length = String_GetLength((String *)&path);
  if ((unsigned int)extension_start >= (unsigned int)path_length ||
      (unsigned int)String_GetLength((String *)&path) < (unsigned int)path_length) {
    extension_part = 0;
  } else {
    extension_chars = path + (unsigned int)extension_start;
    png_text = extension_chars + 8;
    extension_part = 0;
    extension_parts[1] = extension_chars + 8;
    bmp_text = 0;
    *extension_parts = extension_chars + 8;
    String_AssignLimited((String *)&extension_part, (ImageSource *)extension_parts,
                         (unsigned int)path_length - (unsigned int)extension_start);
    if (bmp_text != 0) {
      operator_delete_array(extension_parts[1]);
    }
  }
  String_CopyConstruct((String *)&extension, (String *)&extension_part);
  old_part = extension_part;
  FREE(old_part);
  Log_PrintString((Log *)AT(int, texture[6], 12), &extension, 0);
  String_CreateBounded((String *)&extension_part, "tga", NULL);
  is_tga = String_Equals((String *)&extension, (String *)&extension_part);
  old_tga_text = extension_part;
  FREE(old_tga_text);
  if (is_tga != 0) {
    texture[2] = (int)TgaImage_Create(NULL, (Engine *)texture[6]);
    SPRINTF(tga_message, "\t\t> Texture is Tga  ");
    Log_Print((Log *)AT(int, texture[6], 12), tga_message, 0);
  load_image:;
    if (String_CStr((String *)&extension) != 0) {
      extension_length = (NameBuffer *)String_GetLength((String *)&extension);
      if (extension_length == String_TextLength((String *)&extension, (char *)*(int *)"itc") &&
          STRCMP(extension + 8, *(int *)"itc") == 0) {
        VCALL(texture[2], 4)(texture[2], &path);
        Texture_Upload(texture);
      } else {
        goto load_plain;
      }
    } else {
    load_plain:;
      VCALL(texture[2], 4)(texture[2], &path);
      Texture_UploadImage(texture, options, 1);
      image = (ImageData *)texture[2];
      texture[3] = image->unknown_12;
      texture[4] = image->unknown_10;
      texture[5] = image->unknown_14;
    }
    if (texture[2] != 0) {
      loader_methods = (Header *)*(int *)texture[2];
      destructor = loader_methods->destructor;
      ((Function)(destructor + (int)loader_methods))(texture[2], 1);
    }
    zero = 0;
    texture[2] = 0;
    path_chars = (NameBuffer *)String_CStr((String *)&path);
    SPRINTF(level_message, "level %d Texture %05s %09d ...\r\n", GetApp()->game->level_number, path_chars, zero);
    Log_Print(GetApp()->game->engine->log, level_message, 1);
    old_extension = extension;
    FREE(old_extension);
    old_path_copy = path_copy;
    FREE(old_path_copy);
    old_path = path;
    FREE(old_path);
    return texture;
  }
  String_CreateBounded((String *)&png_text, "png", NULL);
  is_png = String_Equals((String *)&extension, (String *)&png_text);
  old_png_text = png_text;
  FREE(old_png_text);
  if (is_png != 0) {
    loader = (ImageData *)PngImage_Create(NULL, (Engine *)texture[6]);
  keep_loader:;
    texture[2] = (int)loader;
    goto load_image;
  }
  String_CreateBounded((String *)&bmp_text, "bmp", NULL);
  is_bmp = String_Equals((String *)&extension, (String *)&bmp_text);
  old_bmp_text = bmp_text;
  FREE(old_bmp_text);
  if (is_bmp != 0) {
    loader = (ImageData *)BmpImage_Create(NULL, (Engine *)texture[6]);
    goto keep_loader;
  }
  SPRINTF(unknown_message, "\t\t> What extension Do you have\?  ");
  Log_Print((Log *)AT(int, texture[6], 12), unknown_message, 0);
  old_extension2 = extension;
  FREE(old_extension2);
  old_path_copy2 = path_copy;
  FREE(old_path_copy2);
  old_path2 = path;
  FREE(old_path2);
  return texture;
}

MipData *Texture_CreateSmallCopy(Texture28 *texture) {
  unsigned short height;
  unsigned short width;
  signed char *pixels;
  int row;
  int i;
  MipData *copy;
  unsigned short size;
  int size_class;

  height = texture->height;
  if (height <= 32) {
    return NULL;
  }
  width = texture->width;
  if (width <= 32) {
    return NULL;
  }
  pixels = (signed char *)operator_new_array(1536);
  MEMMOVE(pixels, texture->unknown_10, 512);
  row = 0;
  do {
    for (i = 0; i < 32; i++) {
      *(signed char *)((int)pixels + (i + row * 32 + 512)) =
          *(signed char *)((int)texture->unknown_10 +
                           ((i * (height * 0x10000 / 32) >> 16) +
                            (row * (width * 0x10000 / 32) >> 16) * *(unsigned short *)&texture->height + 512));
    }
    row++;
  } while (row < 32);
  copy = (MipData *)operator_new(60);
  if (copy != NULL) {
    copy->unknown_c = 0;
    copy->pixels = NULL;
    copy->unknown_14 = 0;
    copy->unknown_2c = 8;
    copy->size_class = 0;
    copy->unknown_34 = 65280;
    copy->unknown_38 = 0xffffff;
  }
  copy->unknown_6 = 32;
  copy->size = 32;
  copy->pixels = pixels;
  copy->unknown_5 = texture->unknown_5;
  size = copy->size;
  if (size == 64) {
    size_class = 2;
  } else if (size <= 64) {
    if (size == 8) {
      size_class = 5;
    } else if (size == 16) {
      size_class = 4;
    } else {
      size_class = 0;
      if (size == 32) {
        size_class = 3;
      }
    }
  } else {
    size_class = 0;
    if (size == 128) {
      size_class = 1;
    }
  }
  copy->size_class = size_class;
  copy->unknown_2c = size_class * 2 + 8;
  copy->unknown_34 = *(unsigned short *)&copy->size * (*(unsigned short *)&copy->size - 1);
  copy->unknown_38 = *(unsigned short *)&copy->size - 1;
  return copy;
}

RenderContext *Texture_Bind(Texture *texture) {
  App *app;

  if (texture->unknown_5b != 0) {
    app = GetApp();
    return (RenderContext *)VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, texture->model, 1);
  }
  return (RenderContext *)texture->unknown_5b;
}

RenderContext *Texture_Upload(int *texture) {
  Renderer_GenerateTextureIds(1, texture);
  VCALL(AT(int, texture[6], 24), 68)(AT(int, texture[6], 24), *texture);
  Renderer_SetTextureParameter(1, 1, 1);
  Renderer_SetTextureParameter(1, 0, 1);
  Renderer_SetTextureParameter(1, 2, 4);
  Renderer_SetTextureParameter(1, 3, 4);
  return Renderer_SetState(0, 0, 2);
}

void Texture_UploadImage(int *texture, int is_clamped, int unused_value) {
  int mode;
  ImageData *image_data;
  int format;
  Header *header;
  int data_offset;

  Renderer_GenerateTextureIds(1, texture);
  VCALL(AT(int, texture[6], 24), 68)(AT(int, texture[6], 24), *texture);
  if (is_clamped != 0) {
    Renderer_SetTextureParameter(1, 1, 0);
    mode = 0;
  } else {
    Renderer_SetTextureParameter(1, 1, 1);
    mode = 1;
  }
  Renderer_SetTextureParameter(1, 0, mode);
  Renderer_SetTextureParameter(1, 2, 4);
  Renderer_SetTextureParameter(1, 3, 4);
  Renderer_SetState(0, 0, 2);
  Renderer_SetHint(1, 4);
  image_data = (ImageData *)texture[2];
  format = image_data->format;
  header = image_data->header;
  data_offset = header->data_offset;
  if (format != 3) {
    format = 1;
  }
  Renderer_SetTextureImage(1, 0, 1, AT(unsigned short, texture[2], 16), AT(unsigned short, texture[2], 18), 0, format,
                           AT(unsigned short, texture[2], 24),
                           (short *)((Function)(data_offset + (int)header))(image_data));
}

int Texture_Destroy(int *texture, int free_self) {
  int result;

  Renderer_DeleteTextures(1, texture);
  String_AssignText((String *)&texture[1], (char *)table_49);
  result = String_Destroy((String *)&texture[1], 0);
  if (free_self != 0) {
    return operator_delete((int)texture);
  }
  return result;
}

int *TextureManager_Load(TextureManager *textures, String *name, int flags, int format) {
  WantedName *wanted_name;
  char message[128];
  int memory_before;
  unsigned int i;
  int *texture;
  int memory_taken;
  WantedName *old_name;
  Slot5 *entry;
  String *entry_name;
  int length;
  Slot5 *found_entry;
  int *cached_texture;
  WantedName *cached_chars;

  String_CopyConstruct((String *)&wanted_name, name);
  memory_before = VCALL(textures->engine, 12)(textures->engine);
  for (i = 0; *(unsigned int *)&textures->textures.list.items > i; i++) {
    entry = (Slot5 *)(textures->textures.list.methods + i * 4);
    entry_name = (String *)&entry->cached_texture[1];
    if (String_CStr((String *)&wanted_name) != 0) {
      if (wanted_name != NULL) {
        length = wanted_name->length;
      } else {
        length = 0;
      }
      if (length == String_GetTextLength((String *)&wanted_name, entry_name) &&
          STRCMP(wanted_name->unknown_8, &entry_name->data[8]) == 0) {
        SPRINTF(message, "\t\t> Texture %s already loaded. Skipping.\n", String_CStr((String *)&wanted_name));
        Log_Print((Log *)AT(int, textures->engine, 12), message, 0);
        found_entry = (Slot5 *)(textures->textures.list.methods + i * 4);
        cached_texture = found_entry->cached_texture;
        cached_chars = wanted_name;
        FREE(cached_chars);
        return cached_texture;
      }
    }
  }
  texture = Texture_Create(NULL, (Engine *)textures->engine, (String *)&wanted_name, flags, format);
  PtrList_Append(&textures->textures, texture);
  memory_taken = VCALL(textures->engine, 12)(textures->engine) - memory_before;
  textures->total_bytes += memory_taken;
  SPRINTF(message, "\t\t> TextureManager %s taken %d total %d. \n", String_CStr((String *)&wanted_name), memory_taken,
          textures->total_bytes);
  Log_Print((Log *)AT(int, textures->engine, 12), message, 0);
  old_name = wanted_name;
  FREE(old_name);
  return texture;
}

int TextureManager_RemoveByName(Textures *textures, String *name) {
  int wanted_name;
  int count;
  int i;
  int last_name;
  int result;
  Slot7 *slot;
  Slot7 *found_slot;
  MethodOffsets2 *method_table;
  int method_offset;
  Slot7 *empty_slot;
  int found_name;

  String_CopyConstruct((String *)&wanted_name, name);
  count = textures->list.items.items;
  for (i = 0; i < count; i++) {
    slot = (Slot7 *)(textures->list.items.methods + i * 4);
    if (String_Equals(&slot->unknown_0->unknown_8, (String *)&wanted_name) != 0) {
      found_slot = (Slot7 *)(textures->list.items.methods + i * 4);
      if (found_slot->unknown_0 != NULL) {
        method_table = found_slot->unknown_0->method_table;
        method_offset = method_table->method_offset_2;
        ((Function)(method_offset + (int)method_table))(found_slot->unknown_0, 1);
      }
      empty_slot = (Slot7 *)(textures->list.items.methods + i * 4);
      empty_slot->unknown_0 = NULL;
      PointerList_RemoveAt(&textures->list, i);
      found_name = wanted_name;
      result = 1;
      FREE(found_name);
      return result;
    }
  }
  last_name = wanted_name;
  result = 0;
  FREE(last_name);
  return result;
}

int TextureManager_Destroy(TextureManager *manager, int should_free) {
  int result;

  manager->engine = (int)TextureManager_methods;
  result = manager->total_bytes;
  if (result != 0) {
    FREE(result);
    manager->total_bytes = 0;
    result = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)manager);
  }
  return result;
}

Result2 *TextureManager_Destroy2(Textures *manager, int free_self) {
  char message[128];
  unsigned int i;
  Result2 *result;
  Entry *entry;

  for (i = 0; *(unsigned int *)&manager->list.items.count > i; i++) {
    entry = (Entry *)(manager->list.items.items + i * 4);
    if (entry->message != NULL) {
      Texture_Destroy((int *)entry->message, 1);
    }
  }
  manager->list.items.count = 0;
  SPRINTF(message, "TextureManager heap used %d \r\n", manager->list.methods);
  Log_Print(manager->unknown_0->log, message, 0);
  manager->list.methods = 0;
  manager->list.items.methods = (int)TextureManager_methods;
  result = (Result2 *)manager->list.items.items;
  if (result != NULL) {
    result = (Result2 *)FREE(result);
    manager->list.items.items = 0;
  }
  if (free_self != 0) {
    return (Result2 *)operator_delete((int)manager);
  }
  return result;
}

BufferedImage *BufferedImage_Create(BufferedImage *image, Engine *engine) {
  int *buffer_size;
  int *buffer;

  ImageLoader_Create((ImageLoader *)image, engine);
  image->methods = (int)BufferedImage_methods;
  buffer_size = (int *)((int)image + 68);
  *buffer_size = 0;
  buffer = (int *)((int)image + 72);
  *buffer = 0;
  BufferedImage_ResetColorLimits(image, 0);
  image->unknown_20 = 2;
  return image;
}

void BufferedImage_ResetColorLimits(BufferedImage *image, int unused) {
  image->unknown_58 = 100000;
  image->unknown_4c = 0x7fffffff;
  image->unknown_50 = 0x7fffffff;
  image->unknown_54 = 0x7fffffff;
}

void BufferedImage_Destroy(ImageLoader *image) {
  HeapArray_Destroy(&image->array, 0);
  image->methods = (int)ImageLoader_methods;
}

OwnedImage *OwnedImage_Create(OwnedImage *image, Engine *engine) {
  if (image == NULL) {
    image = (OwnedImage *)operator_new(160);
    if (image == NULL) {
      image = NULL;
      return image;
    }
  }
  BufferedImage_Create((BufferedImage *)image, engine);
  image->methods = (int)OwnedImage_methods;
  image->unknown_10 = 0;
  image->unknown_12 = 0;
  image->array.unknown_18 = 0;
  image->unknown_94 = 0;
  image->unknown_98 = 0;
  image->unknown_9c = 0;
  image->array.unknown_1c = 1;
  return image;
}

int OwnedImage_Destroy(OwnedImage *image, int free_memory) {
  image->methods = (int)OwnedImage_methods;
  if (image->array.unknown_1c == 1 && image->array.unknown_18 != 0) {
    operator_delete_array(image->array.unknown_18);
  }
  if (image->unknown_94 != 0) {
    operator_delete_array(image->unknown_94);
  }
  HeapArray_Destroy(&image->array, 0);
  image->methods = (int)ImageLoader_methods;
  if (free_memory != 0) {
    return operator_delete((int)image);
  }
  return (int)ImageLoader_methods;
}

void ImageLoader_Create(ImageLoader *loader, Engine *engine) {
  loader->engine = engine;
  loader->methods = (int)ImageLoader_methods;
  loader->resources = engine->resources;
  loader->log = engine->log;
}

void PixelImage_SetAlpha(PixelImage *image, KeyColour *key_colour, int alpha) {
  Pixel *pixel;
  int i;
  unsigned char red;
  unsigned char key_red;
  unsigned char green;
  unsigned char key_green;

  if (image->unknown_14 == 32) {
    pixel = image->pixel;
    for (i = 0; image->unknown_10 * image->unknown_12 > i; i++) {
      if (key_colour != NULL) {
        if (pixel->unknown_0 == key_colour->unknown_0) {
          red = pixel->red;
          key_red = key_colour->key_red;
          if (red == key_red) {
            green = pixel->green;
            key_green = key_colour->key_green;
            if (green != key_green) {
              goto next_pixel;
            }
          } else {
            goto next_pixel;
          }
        } else {
          goto next_pixel;
        }
      }
      pixel->alpha = (signed char)alpha;
    next_pixel:;
      pixel = (Pixel *)((int)pixel + 4);
    }
  }
}

short *TextureData_ConvertTo16Bit(Texture29 *texture, int unused_value) {
  unsigned short width;
  unsigned short height;
  short *buffer;
  Palette *palette;
  int index;
  Palette *colour;
  Palette *source;
  short *destination;
  int i;
  int row;

  width = texture->width;
  height = texture->height;
  if (texture != NULL && texture->unknown_5 == 3) {
    buffer = (short *)operator_new_array(height * width + 512);
    texture->buffer = buffer;
    palette = texture->palette;
    index = 0;
    do {
      colour = &palette[index];
      buffer[index] = (short)((*(unsigned char *)&colour->unknown_2 & 248) << 8) |
                      (short)((*(unsigned char *)&colour->source & 252) << 3) |
                      (short)((unsigned int)*(unsigned char *)&palette[index] >> 3);
      index++;
    } while (index < 256);
    return (short *)MEMMOVE(&texture->buffer[256], &texture->palette[256],
                            *(unsigned short *)&texture->height * *(unsigned short *)&texture->width);
  }
  source = texture->palette;
  destination = (short *)operator_new_array(height * width * 2);
  texture->buffer = destination;
  texture->unknown_14 = 0;
  for (i = 0; i < width; i++) {
    row = 0;
    while (row < height) {
      *destination = (short)((*(unsigned char *)&*source & 248) << 8) |
                     (short)((*(unsigned char *)&source->source & 252) << 3) |
                     (short)((unsigned int)*(unsigned char *)&source->unknown_2 >> 3);
      destination = &destination[1];
      row++;
      if (texture->unknown_18 == 4) {
        source = (Palette *)&source->source;
      }
      source = (Palette *)((int)source + 3);
    }
  }
  return destination;
}

Block207 *TextureList_Find(List *list, int id, int width, int format) {
  int count;
  int i;
  Slot10 *slot;
  short item_width;
  unsigned char item_format;
  Slot10 *found;

  count = list->items.count;
  for (i = 0; i < count; i++) {
    slot = (Slot10 *)(list->items.items + i * 4);
    if (slot->unknown_0->unknown_c == id) {
      item_width = slot->unknown_0->unknown_14;
      if (item_width == width) {
        item_format = slot->unknown_0->unknown_10;
        if (item_format == format) {
          found = (Slot10 *)(list->items.items + i * 4);
          return found->unknown_0;
        }
      }
    }
  }
  return NULL;
}
