// Textures and the images they come from.

#include "bioshock.h"

Image::Image(GameEngine *engine) {
  Shell *shell;
  Shell *shell_again;
  int *name_field;

  name_field = (int *)((int)this + 40);
  *name_field = 0;
  source = -1;
  this->engine = engine;
  ((String *)((int)this + 40))->AssignText((char *)empty_image_name);
  shell = GetApp()->shell;
  unknown_20 = GetApp()->shell->unknown_0->callback(shell, 0x100100c, &stream);
  shell_again = GetApp()->shell;
  unknown_20 = GetApp()->shell->unknown_0->callback(shell_again, 0x1004004, &image);
}

unsigned char *Image::CreateGrayscale() {
  unsigned char *grey;
  Pixels *source;
  int row;
  int i;
  unsigned char *output;

  if (*(unsigned short *)&image != 32) {
    return NULL;
  }
  grey = (unsigned char *)MALLOC(width_2 * height_2);
  if (grey == NULL) {
    return NULL;
  }
  source = (Pixels *)this->source;
  row = 0;
  output = grey;
  for (; height_2 > row; row++) {
    for (i = 0; width_2 > i; i++) {
      *output = (signed char)((unsigned int)(*(unsigned char *)source + *(unsigned char *)&source->unknown_1 +
                                             *(unsigned char *)&source->destination) /
                              3);
      source = (Pixels *)((int)source + 4);
      output = &output[1];
    }
  }
  return grey;
}

int Image::ConvertToRgba(int alpha) {
  Source2 *pixels;
  short width;
  int row_bits;
  Source2 *source;
  int row;
  Source2 *old_pixels;
  int column;
  Source2 *destination;

  if (*(unsigned short *)&image == 24) {
    pixels = (Source2 *)MALLOC(width_2 * height_2 * 4);
    if (pixels != NULL) {
      width = width_2;
      stream = (Stream *)(width * height_2 * 4);
      row_bits = 24 * width;
      source = (Source2 *)this->source;
      row = 0;
      destination = pixels;
      for (; height_2 > row; row = (short)(row + 1)) {
        column = 0;
        while (width_2 > column) {
          *(signed char *)destination = *(signed char *)source;
          column = (short)(column + 1);
          *(signed char *)&destination->unknown_1 = *(signed char *)&source->unknown_1;
          *(signed char *)&destination->unknown_2 = *(signed char *)&source->unknown_2;
          destination->source = (signed char)alpha;
          destination = (Source2 *)((int)destination + 4);
          source = (Source2 *)&source->source;
        }
        source = (Source2 *)((int)source + (short)((unsigned int)(((row_bits + 31) & -32) - row_bits) >> 3));
      }
      old_pixels = (Source2 *)this->source;
      FREE(old_pixels);
      this->source = (int)pixels;
      *(short *)&image = 32;
      *(short *)&engine = 5121;
      AT(short, this, 22) = 1;
      return 1;
    }
    return 0;
  }
  return *(unsigned short *)&image;
}

int Image::DrawFrame(int x, int y, int source_x, int source_y) {
  image->SetParameter(0, *(unsigned short *)&width, *(unsigned short *)&height);
  image->SetParameter(1, source_x, source_y);
  return ((Function)AT(int, AT(int, image, 0), 8))(image, x, y);
}

int Image::DrawRegion(int x, int y, int source_x, int source_y, int width, int height) {
  image->SetParameter(0, width, height);
  image->SetParameter(1, source_x, source_y);
  return ((Function)AT(int, AT(int, image, 0), 8))(image, x, y);
}

signed char *Image::ExtractAlpha() {
  signed char *pixels;
  Source8 *source;
  int row;
  int column;
  signed char alpha;
  signed char *destination;

  if (*(unsigned short *)&image != 32) {
    return NULL;
  }
  pixels = (signed char *)MALLOC(width_2 * height_2);
  if (pixels == NULL) {
    return NULL;
  }
  source = (Source8 *)this->source;
  row = 0;
  destination = pixels;
  for (; height_2 > row; row++) {
    column = 0;
    while (width_2 > column) {
      alpha = source->alpha;
      source = (Source8 *)((int)source + 4);
      column++;
      *destination = alpha;
      destination = &destination[1];
    }
  }
  return pixels;
}

int OwnedImage::FlipVertically() {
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

  row_bytes = width * 4;
  height = this->height;
  bottom_offset = (height - 1) * row_bytes;
  row = 0;
  top_offset = 0;
  for (; row < height >> 1; row++) {
    column = 0;
    while (column < row_bytes) {
      pixels = (signed char *)this->pixels;
      bottom = bottom_offset + column;
      bottom_byte = pixels[bottom];
      top = top_offset + column;
      top_byte = pixels[top];
      pixels[top] = bottom_byte;
      target_pixels = (signed char *)this->pixels;
      column++;
      target_pixels[bottom] = top_byte;
    }
    top_offset += row_bytes;
    bottom_offset -= row_bytes;
  }
  return 1;
}

int Image::LoadById(int resource_id, int transparency) {
  int size;
  Info info;
  char *source;
  int copy;
  int flag;

  size = 0;
  source = engine->resources->LoadById((AnyData *)resource_id, (SizeOut *)&size);
  copy = (int)MALLOC(size);
  MEMMOVE(copy, source, size);
  engine->resources->UnloadById((AnyData *)resource_id);
  this->source = resource_id;
  stream->unknown_0->callback_2(stream, copy, size, 0, 0);
  ((Function)AT(int, AT(int, image, 0), 32))(image, stream);
  if (transparency != 0) {
    image->SetParameter(3, 7, transparency);
  }
  ((Function)AT(int, AT(int, image, 0), 16))(image, &info);
  width = info.unknown_0;
  height = info.unknown_2;
  colors = info.unknown_4;
  flag = info.flag;
  if (flag != 0) {
    flag = 1;
  }
  *(int *)&width_2 = flag;
  frame_width = info.unknown_8;
  return 1;
}

int Image::LoadByName(NameBuffer *name, int transparency) {
  int size;
  Info info;
  char *source;
  int copy;
  int flag;

  size = 0;
  source = engine->resources->Load(name, (SizeOut *)&size);
  ((String *)((int)this + 40))->AssignText((char *)name);
  copy = (int)MALLOC(size);
  MEMMOVE(copy, source, size);
  engine->resources->Unload((char *)name);
  stream->unknown_0->callback_2(stream, copy, size, 0, 0);
  ((Function)AT(int, AT(int, image, 0), 32))(image, stream);
  if (transparency != 0) {
    image->SetParameter(3, 7, transparency);
  }
  ((Function)AT(int, AT(int, image, 0), 16))(image, &info);
  width = info.unknown_0;
  height = info.unknown_2;
  colors = info.unknown_4;
  flag = info.flag;
  if (flag != 0) {
    flag = 1;
  }
  *(int *)&width_2 = flag;
  frame_width = info.unknown_8;
  return 1;
}

Pixels *Image::MakeLuminanceAlpha() {
  Pixels *pixels;
  Source2 *source;
  int row;
  int i;
  Pixels *destination;

  if (*(unsigned short *)&image == 24) {
    ConvertToRgba(255);
  }
  if (*(unsigned short *)&image != 32) {
    return NULL;
  }
  pixels = (Pixels *)MALLOC(width_2 * height_2 * 2);
  if (pixels == NULL) {
    return NULL;
  }
  source = (Source2 *)this->source;
  row = 0;
  destination = pixels;
  for (; height_2 > row; row++) {
    for (i = 0; width_2 > i; i++) {
      destination->unknown_1 = *(signed char *)&source->source;
      *(unsigned char *)destination =
          (signed char)((unsigned int)(source->unknown_0 + source->unknown_1 + source->unknown_2) / 3);
      source = (Source2 *)((int)source + 4);
      destination = (Pixels *)&destination->destination;
    }
  }
  return pixels;
}

short *Image::MakeRgba4444() {
  short *pixels;
  Source2 *source;
  int row;
  int column;
  short *destination;
  short old_pixel;
  int red;
  int green;
  int blue;

  if (*(unsigned short *)&image == 24) {
    ConvertToRgba(255);
  }
  if (*(unsigned short *)&image != 32) {
    return NULL;
  }
  pixels = (short *)operator new[](width_2 * height_2 * 2);
  if (pixels == NULL) {
    return NULL;
  }
  source = (Source2 *)this->source;
  row = 0;
  destination = pixels;
  for (; height_2 > row; row++) {
    column = 0;
    while (width_2 > column) {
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

short *Image::MakeRgba5551() {
  short *pixels;
  Source2 *source;
  int row;
  int column;
  short *destination;
  short old_pixel;
  int red;
  int green;
  int blue;

  if (*(unsigned short *)&image == 24) {
    ConvertToRgba(255);
  }
  if (*(unsigned short *)&image != 32) {
    return NULL;
  }
  pixels = (short *)MALLOC(width_2 * height_2);
  if (pixels == NULL) {
    return NULL;
  }
  source = (Source2 *)this->source;
  row = 0;
  destination = pixels;
  for (; height_2 > row; row++) {
    column = 0;
    while (width_2 > column) {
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

int Image::SetParameter(int parameter_id, int first_value, int second_value) {
  return ((Function)AT(int, AT(int, this, 0), 20))(this, parameter_id, first_value, second_value);
}

int Image::UploadRgb565() {
  unsigned short width;
  unsigned short height;
  Source6 *source;
  short *pixels;
  int row;
  int result;
  Function free_memory;
  int i;
  short *destination;
  Image *self;

  width = width_2;
  height = height_2;
  self = this;
  source = (Source6 *)VCALL(self, 16)(self);
  pixels = (short *)MALLOC(width * height * 2);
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
  result =
      Renderer_SetTextureImage(1, 0, 0, *(unsigned short *)&width_2, *(unsigned short *)&height_2, 0, 0, 5, pixels);
  if (pixels != NULL) {
    free_memory = (Function)GET_HELPER()->free;
    return free_memory(pixels);
  }
  return result;
}

int Image::UploadRgba5551() {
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
  Image *self;

  width = width_2;
  height = height_2;
  self = this;
  source = (Source3 *)VCALL(self, 16)(self);
  pixels = (short *)MALLOC(width * height * 2);
  row = 0;
  destination = pixels;
  for (; row < height; row++) {
    for (i = 0; i < width; i++) {
      red = (source->unknown_0 & 248) << 8;
      green = (source->alpha_source & 248) << 3;
      blue = (unsigned int)source->unknown_2 >> 2;
      pixel = (short)red | (short)green | (short)blue & 62;
      opaque_pixel = (short)red | (short)green | (short)blue & 62;
      if (AT(unsigned short, this, 22) == 1) {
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
  result =
      Renderer_SetTextureImage(1, 0, 1, *(unsigned short *)&width_2, *(unsigned short *)&height_2, 0, 1, 7, pixels);
  if (pixels != NULL) {
    free_memory = (Function)GET_HELPER()->free;
    return free_memory(pixels);
  }
  return result;
}

Image::~Image() {
  String *name;
  int name_header;

  if (image != NULL) {
    ((Function)AT(int, AT(int, image, 0), 4))(image);
    image = NULL;
  }
  if (stream != NULL) {
    stream->unknown_0->callback(stream);
    stream = NULL;
  }
  name = (String *)((int)this + 40);
  if (source != -1) {
    engine->resources->UnloadById((AnyData *)source);
    source = -1;
  } else {
    if (name->CStr() != 0) {
      name_header = (int)name->data;
      if (name_header != 0) {
        name_header = *(int *)name_header;
      }
#ifdef PC
      if (false) {
#else
      if (name_header == (int)name->TextLength((char *)*&text_eap_used_d) &&
          STRCMP(&name->data[8], *&text_eap_used_d) == 0) {
#endif
        goto release_name;
      }
    }
    engine->resources->UnloadById((AnyData *)source);
  }
release_name:;
  String_Destroy(name, 0);
  AT(int, this, 0) = (int)table_19;
}

BmpImage::BmpImage(BaseEngine *engine) : ImageLoader(engine) {
  this->engine = engine;
  pixels = NULL;
  unknown_28 = NULL;
}

int BmpImage::CombinePaletteAndPixels() {
  int buffer;
  int index;
  View2 *view;

  buffer = (int)operator new[](width * height + 1024);
  pixels = (int *)buffer;
  if (buffer != 0) {
    index = 0;
    do {
      memcpy((void *)(buffer + index * 4), &unknown_28[index], 4);
      index++;
    } while (index < 256);
    view = (View2 *)&pixels;
    MEMMOVE(view->unknown_0 + 1024, view->unknown_8, width * height);
    return 1;
  }
  return 0;
}

int BmpImage::FlipVertically() {
  int *data;
  short width;
  int i;
  int j;
  int index;
  signed char swap;

  data = pixels;
  width = this->width;
  for (i = 0; i < height >> 1; i++) {
    for (j = 0; j < width; j++) {
      index = i * width + j;
      swap = *(signed char *)((int)data + index + 1024);
      *(signed char *)((int)data + index + 1024) = *(signed char *)((int)data + ((height - 1 - i) * width + j) + 1024);
      *(signed char *)((int)data + ((height - 1 - i) * width + j) + 1024) = swap;
    }
  }
  return 1;
}

int BmpImage::FreePixels() {
  if (pixels != NULL) {
    operator delete((void *)(int)pixels);
    pixels = NULL;
  }
  if (unknown_28 != NULL) {
    operator delete((void *)(int)unknown_28);
    unknown_28 = NULL;
  }
  if (unknown_2c != 0) {
    operator delete((void *)unknown_2c);
    unknown_2c = 0;
  }
}

int BmpImage::GetPixels() { return (int)pixels; }

int BmpImage::Load(int *path) {
  int file_name;
  int file_size;
  char *file_data;
  int old_text;
  int is_loaded;
  int old_name;

  file_name = 0;
  String_CreateFromPrefix((PrefixString *)&file_name, path, 0);
  file_data = engine->resources->Load((NameBuffer *)((String *)&file_name)->GetText(), (SizeOut *)&file_size);
  if (file_data == NULL) {
    old_text = file_name;
    is_loaded = 0;
    FREE(old_text);
  } else {
    is_loaded = ReadHeader(file_data, file_size);
    if (is_loaded != 0) {
      is_loaded = ReadPalette(file_data, file_size);
      if (is_loaded != 0) {
        is_loaded = ReadPixels(file_data, file_size);
        if (is_loaded != 0) {
          is_loaded = CombinePaletteAndPixels();
        }
      }
    }
    pixel_format = 3;
    pixel_type = 5121;
    engine->resources->Unload((char *)((String *)&file_name)->GetText());
    old_name = file_name;
    FREE(old_name);
  }
  return is_loaded;
}

int BmpImage::ReadHeader(char *data, int size) {
  int offset;
  int result;

  offset = 28;
  if (ReadInt16(data, &offset) != 8) {
    return 0;
  }
  offset = 32;
  if (ReadInt16(data, &offset) != 0) {
    return 0;
  }
  offset = 10;
  data_offset = ReadInt32(data, &offset);
  offset = 18;
  width = ReadInt32(data, &offset);
  height = ReadInt32(data, &offset);
  result = 1;
  return result;
}

int BmpImage::ReadInt16(char *data, int *offset) {
  int position;
  unsigned char low_byte;

  position = *offset;
  *offset = position + 1;
  low_byte = *(signed char *)&data[position];
  *offset = position + 2;
  return low_byte | (data[position + 1] << 8);
}

int BmpImage::ReadInt32(char *data, int *offset) {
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

int BmpImage::ReadPalette(char *data, int size) {
  int offset;
  int index;

  offset = 54;
  index = 0;
  unknown_28 = (int *)operator new[](1024);
  do {
    unknown_28[index] = ReadPaletteColour(data, &offset);
    index++;
  } while (index < 256);
  return 1;
}

int BmpImage::ReadPaletteColour(char *data, int *offset) {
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

int BmpImage::ReadPixels(char *data, int size) {
  int data_offset;
  int row_size;
  int i;

  data_offset = this->data_offset;
  unknown_2c = (int)operator new[](width * height);
  row_size = width;
  if ((row_size & 1) != 0) {
    row_size = (short)(row_size + 1);
  }
  for (i = 0; height > i; i = (short)(i + 1)) {
    MEMMOVE(width * i + unknown_2c, row_size * i + data_offset + (int)data, width);
  }
  return 1;
}

BmpImage::~BmpImage() { BmpImage::FreePixels(); }

// Loads a picture file, choosing the reader from the file's ending.
Texture *Texture_Create(Texture *texture, GameEngine *engine, String *name, int options, int unused) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char unknown_message[8];
    char tga_message[32];
    char level_message[80];
    int extension_parts[2];
    int bmp_text;
    int png_text;
    int extension_part;
    int extension;
    char message[128];
    char bmp_path[100];
    int path_copy;
    int path;
  } together;
  auto &unknown_message = together.unknown_message;
  auto &tga_message = together.tga_message;
  auto &level_message = together.level_message;
  auto &extension_parts = together.extension_parts;
  auto &bmp_text = together.bmp_text;
  auto &png_text = together.png_text;
  auto &extension_part = together.extension_part;
  auto &extension = together.extension;
  auto &message = together.message;
  auto &bmp_path = together.bmp_path;
  auto &path_copy = together.path_copy;
  auto &path = together.path;
#else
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
#endif
  NameBuffer *name_length;
  int extension_start;
  int path_length;
  int extension_chars;
  int old_part;
  int is_tga;
  int old_tga_text;
  int is_png;
  int old_png_text;
  ImageLoader *loader;
  int is_bmp;
  int old_bmp_text;
  NameBuffer *extension_length;
  ImageLoader *image;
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
    texture = (Texture *)(int *)operator new(28);
    if (texture == NULL) {
      texture = NULL;
      return texture;
    }
  }
  ((int *)texture)[1] = 0;
  String_CopyConstruct((String *)&path_copy, (String *)&path);
  name_length = (NameBuffer *)((String *)&path)->GetLength();
  MEMMOVE(bmp_path, ((String *)&path)->CStr(), name_length);
  *(signed char *)((int)bmp_path + ((String *)&path)->GetLength() - 1) = 112;
  *(signed char *)((int)bmp_path + ((String *)&path)->GetLength() - 2) = 109;
  *(signed char *)((int)bmp_path + ((String *)&path)->GetLength() - 3) = 98;
  bmp_path[((String *)&path)->GetLength()] = 0;
  ((String *)&path)->AssignText(bmp_path);
  ((BoundingBox *)&((int *)texture)[1])->StringAssign(&path_copy);
  ((int *)texture)[6] = (int)engine;
  SPRINTF(message, "\t\t> Entering texture constructor  ");
  ((Log *)AT(int, ((int *)texture)[6], 12))->Print(message, 0);
  extension_start = ((String *)&path)->GetLength() - 3;
  path_length = ((String *)&path)->GetLength();
  if ((unsigned int)extension_start >= (unsigned int)path_length ||
      (unsigned int)((String *)&path)->GetLength() < (unsigned int)path_length) {
    extension_part = 0;
  } else {
    extension_chars = path + (unsigned int)extension_start;
    png_text = extension_chars + 8;
    extension_part = 0;
    extension_parts[1] = extension_chars + 8;
    bmp_text = 0;
    *extension_parts = extension_chars + 8;
    ((String *)&extension_part)
        ->AssignLimited((ImageSource *)extension_parts, (unsigned int)path_length - (unsigned int)extension_start);
    if (bmp_text != 0) {
      operator delete[]((void *)extension_parts[1]);
    }
  }
  String_CopyConstruct((String *)&extension, (String *)&extension_part);
  old_part = extension_part;
  FREE(old_part);
  ((Log *)AT(int, ((int *)texture)[6], 12))->PrintString(&extension, 0);
  String_CreateBounded((String *)&extension_part, "tga", NULL);
  is_tga = ((String *)&extension)->Equals((String *)&extension_part);
  old_tga_text = extension_part;
  FREE(old_tga_text);
  if (is_tga != 0) {
    ((int *)texture)[2] = (int)new TgaImage((BaseEngine *)((int *)texture)[6]);
    SPRINTF(tga_message, "\t\t> Texture is Tga  ");
    ((Log *)AT(int, ((int *)texture)[6], 12))->Print(tga_message, 0);
  load_image:;
    if (((String *)&extension)->CStr() != 0) {
      extension_length = (NameBuffer *)((String *)&extension)->GetLength();
#ifdef PC
      // The original compares with a bad address, which never matches.
      if (false) {
#else
      if (extension_length == ((String *)&extension)->TextLength((char *)*(int *)"itc") &&
          STRCMP(extension + 8, *(int *)"itc") == 0) {
#endif
        VCALL(((int *)texture)[2], 4)(((int *)texture)[2], &path);
        texture->Upload();
      } else {
        goto load_plain;
      }
    } else {
    load_plain:;
      VCALL(((int *)texture)[2], 4)(((int *)texture)[2], &path);
      texture->UploadImage(options, 1);
      image = (ImageLoader *)((int *)texture)[2];
      ((int *)texture)[3] = *(unsigned short *)&image->height;
      ((int *)texture)[4] = *(unsigned short *)&image->width;
      ((int *)texture)[5] = image->bits_per_pixel;
    }
    if (((int *)texture)[2] != 0) {
      loader_methods = (Header *)*(int *)((int *)texture)[2];
      destructor = loader_methods->destructor;
      METHOD(METHOD_ADDRESS(destructor, loader_methods))(((int *)texture)[2], 1);
    }
    zero = 0;
    ((int *)texture)[2] = 0;
    path_chars = (NameBuffer *)((String *)&path)->CStr();
    SPRINTF(level_message, "level %d Texture %05s %09d ...\r\n", GetApp()->game->level_number, path_chars, zero);
    GetApp()->game->engine->log->Print(level_message, 1);
    old_extension = extension;
    FREE(old_extension);
    old_path_copy = path_copy;
    FREE(old_path_copy);
    old_path = path;
    FREE(old_path);
    return texture;
  }
  String_CreateBounded((String *)&png_text, "png", NULL);
  is_png = ((String *)&extension)->Equals((String *)&png_text);
  old_png_text = png_text;
  FREE(old_png_text);
  if (is_png != 0) {
    loader = new PngImage((BaseEngine *)((int *)texture)[6]);
  keep_loader:;
    ((int *)texture)[2] = (int)loader;
    goto load_image;
  }
  String_CreateBounded((String *)&bmp_text, "bmp", NULL);
  is_bmp = ((String *)&extension)->Equals((String *)&bmp_text);
  old_bmp_text = bmp_text;
  FREE(old_bmp_text);
  if (is_bmp != 0) {
    loader = new BmpImage((BaseEngine *)((int *)texture)[6]);
    goto keep_loader;
  }
  SPRINTF(unknown_message, "\t\t> What extension Do you have\?  ");
  ((Log *)AT(int, ((int *)texture)[6], 12))->Print(unknown_message, 0);
  old_extension2 = extension;
  FREE(old_extension2);
  old_path_copy2 = path_copy;
  FREE(old_path_copy2);
  old_path2 = path;
  FREE(old_path2);
  return texture;
}

MipData *Texture::CreateSmallCopy() {
  unsigned short height;
  unsigned short width;
  signed char *pixels;
  int row;
  int i;
  MipData *copy;
  unsigned short size;
  int size_class;

  height = this->height;
  if (height <= 32) {
    return NULL;
  }
  width = this->width;
  if (width <= 32) {
    return NULL;
  }
  pixels = (signed char *)operator new[](1536);
  MEMMOVE(pixels, unknown_10, 512);
  row = 0;
  do {
    for (i = 0; i < 32; i++) {
      *(signed char *)((int)pixels + (i + row * 32 + 512)) =
          *(signed char *)((int)unknown_10 +
                           ((i * (height * 0x10000 / 32) >> 16) +
                            (row * (width * 0x10000 / 32) >> 16) * *(unsigned short *)&this->height + 512));
    }
    row++;
  } while (row < 32);
  copy = (MipData *)operator new(60);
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
  copy->unknown_5 = unknown_5;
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

RenderState *Weapon::RenderIcon() {
  App *app;

  if (is_owned != 0) {
    app = GetApp();
    return (RenderState *)VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, model, 1);
  }
  return (RenderState *)is_owned;
}

RenderState *Texture::Upload() {
  Renderer_GenerateTextureIds(1, this);
  VCALL(AT(int, ((int *)this)[6], 24), 68)(AT(int, ((int *)this)[6], 24), *(int *)this);
  Renderer_SetTextureParameter(1, 1, 1);
  Renderer_SetTextureParameter(1, 0, 1);
  Renderer_SetTextureParameter(1, 2, 4);
  Renderer_SetTextureParameter(1, 3, 4);
  return Renderer_SetState(0, 0, 2);
}

void Texture::UploadImage(int is_clamped, int unused_value) {
  int mode;
  ImageLoader *image_data;
  int format;

  Renderer_GenerateTextureIds(1, this);
  VCALL(AT(int, ((int *)this)[6], 24), 68)(AT(int, ((int *)this)[6], 24), *(int *)this);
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
  image_data = (ImageLoader *)((int *)this)[2];
  format = *(unsigned short *)&image_data->pixel_format;
  if (format != 3) {
    format = 1;
  }
  Renderer_SetTextureImage(1, 0, 1, AT(unsigned short, ((int *)this)[2], 16), AT(unsigned short, ((int *)this)[2], 18),
                           0, format, AT(unsigned short, ((int *)this)[2], 24), (short *)image_data->GetPixels());
}

Texture::~Texture() {
  Renderer_DeleteTextures(1, this);
  ((String *)&((int *)this)[1])->AssignText((char *)table_49);
  String_Destroy((String *)&((int *)this)[1], 0);
}

Texture *TextureManager::Load(String *name, int flags, int format) {
  WantedName *wanted_name;
  char message[128];
  int memory_before;
  unsigned int i;
  Texture *texture;
  int memory_taken;
  WantedName *old_name;
  Slot5 *entry;
  String *entry_name;
  int length;
  Slot5 *found_entry;
  int *cached_texture;
  WantedName *cached_chars;

  String_CopyConstruct((String *)&wanted_name, name);
  memory_before = VCALL(engine, 12)(engine);
  for (i = 0; *(unsigned int *)(PointerList *)((int)&(*(IntList *)textures.list) + 4) > i; i++) {
    entry = (Slot5 *)(AT(int, &(*(IntList *)textures.list), 0) + i * 4);
    entry_name = (String *)&entry->cached_texture[1];
    if (((String *)&wanted_name)->CStr() != 0) {
      if (wanted_name != NULL) {
        length = wanted_name->length;
      } else {
        length = 0;
      }
      if (length == ((String *)&wanted_name)->GetTextLength(entry_name) &&
          STRCMP(wanted_name->unknown_8, &entry_name->data[8]) == 0) {
        SPRINTF(message, "\t\t> Texture %s already loaded. Skipping.\n", ((String *)&wanted_name)->CStr());
        ((Log *)AT(int, engine, 12))->Print(message, 0);
        found_entry = (Slot5 *)(AT(int, &(*(IntList *)textures.list), 0) + i * 4);
        cached_texture = found_entry->cached_texture;
        cached_chars = wanted_name;
        FREE(cached_chars);
        return (Texture *)cached_texture;
      }
    }
  }
  texture = Texture_Create(NULL, (GameEngine *)(BaseEngine *)engine, (String *)&wanted_name, flags, format);
  ((PtrList *)&textures)->Append(texture);
  memory_taken = VCALL(engine, 12)(engine) - memory_before;
  total_bytes += memory_taken;
  SPRINTF(message, "\t\t> TextureManager %s taken %d total %d. \n", ((String *)&wanted_name)->CStr(), memory_taken,
          total_bytes);
  ((Log *)AT(int, engine, 12))->Print(message, 0);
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
  count = AT(PointerList, &(*(IntList *)textures->list), 4).items;
  for (i = 0; i < count; i++) {
    slot = (Slot7 *)(AT(PointerList, &(*(IntList *)textures->list), 4).unknown_0 + i * 4);
    if (slot->unknown_0->unknown_8.Equals((String *)&wanted_name) != 0) {
      found_slot = (Slot7 *)(AT(PointerList, &(*(IntList *)textures->list), 4).unknown_0 + i * 4);
      if (found_slot->unknown_0 != NULL) {
        method_table = found_slot->unknown_0->method_table;
        method_offset = method_table->method_offset_2;
        METHOD(METHOD_ADDRESS(method_offset, method_table))(found_slot->unknown_0, 1);
      }
      empty_slot = (Slot7 *)(AT(PointerList, &(*(IntList *)textures->list), 4).unknown_0 + i * 4);
      empty_slot->unknown_0 = NULL;
      ((PointerList *)(IntList *)textures->list)->RemoveAt(i);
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

void TextureManager::Destroy(int should_free) {
  int result;

  engine = (int)TextureManager_methods;
  result = total_bytes;
  if (result != 0) {
    FREE(result);
    total_bytes = 0;
    result = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void TextureManager_Destroy2(Textures *manager, int free_self) {
  char message[128];
  unsigned int i;
  Result2 *result;
  Entry *entry;

  for (i = 0; *(unsigned int *)&AT(PointerList, &(*(IntList *)manager->list), 4).count > i; i++) {
    entry = (Entry *)(AT(PointerList, &(*(IntList *)manager->list), 4).items + i * 4);
    if (entry->message != NULL) {
      delete (Texture *)(int *)entry->message;
    }
  }
  AT(PointerList, &(*(IntList *)manager->list), 4).count = 0;
  SPRINTF(message, "TextureManager heap used %d \r\n", AT(int, &(*(IntList *)manager->list), 0));
  manager->unknown_0->log->Print(message, 0);
  AT(int, &(*(IntList *)manager->list), 0) = 0;
  AT(PointerList, &(*(IntList *)manager->list), 4).unknown_0 = (int)TextureManager_methods;
  result = (Result2 *)AT(PointerList, &(*(IntList *)manager->list), 4).items;
  if (result != NULL) {
    result = (Result2 *)FREE(result);
    AT(PointerList, &(*(IntList *)manager->list), 4).items = 0;
  }
  if (free_self != 0) {
    operator delete((void *)(int)manager);
    return;
  }
  return;
}

BufferedImage::BufferedImage(BaseEngine *engine) : ImageLoader(engine) {
  HeapArray *buffer_size;
  int *buffer;

  buffer_size = (HeapArray *)(int *)((int)this + 68);
  *(int *)buffer_size = 0;
  buffer = (int *)((int)this + 72);
  *buffer = 0;
  ResetColorLimits(0);
  unknown_20 = 2;
}

void BufferedImage::ResetColorLimits(int unused) {
  unknown_58 = 100000;
  transparent_red = 0x7fffffff;
  transparent_green = 0x7fffffff;
  transparent_blue = 0x7fffffff;
}

OwnedImage::OwnedImage(BaseEngine *engine) : BufferedImage(engine) {
  width = 0;
  height = 0;
  AT(int, &AT(Array, this, 68), 24) = 0;
  row_buffers = 0;
  current_row = NULL;
  previous_row = NULL;
  AT(int, &AT(Array, this, 68), 28) = 1;
}

OwnedImage::~OwnedImage() {
  if (AT(int, &AT(Array, this, 68), 28) == 1 && AT(int, &AT(Array, this, 68), 24) != 0) {
    operator delete[]((void *)AT(int, &AT(Array, this, 68), 24));
  }
  if (row_buffers != 0) {
    operator delete[]((void *)row_buffers);
  }
}

ImageLoader::ImageLoader(BaseEngine *engine) {
  this->engine = engine;
  resources = engine->resources;
  log = engine->log;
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
    buffer = (short *)operator new[](height * width + 512);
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
  destination = (short *)operator new[](height * width * 2);
  texture->buffer = destination;
  texture->unknown_14 = 0;
  for (i = 0; i < width; i++) {
    row = 0;
    while (row < height) {
      *destination = (short)((*(unsigned char *)source & 248) << 8) |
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

Block207 *IntList::TextureListFind(int id, int width, int format) {
  int count;
  int i;
  Slot10 *slot;
  short item_width;
  unsigned char item_format;
  Slot10 *found;

  count = AT(PointerList, this, 4).count;
  for (i = 0; i < count; i++) {
    slot = (Slot10 *)(AT(PointerList, this, 4).items + i * 4);
    if (slot->unknown_0->unknown_c == id) {
      item_width = slot->unknown_0->unknown_14;
      if (item_width == width) {
        item_format = slot->unknown_0->unknown_10;
        if (item_format == format) {
          found = (Slot10 *)(AT(PointerList, this, 4).items + i * 4);
          return found->unknown_0;
        }
      }
    }
  }
  return NULL;
}
