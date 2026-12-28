// Loads TGA images.

#include "bioshock.h"

TgaImage::TgaImage(BaseEngine *engine) : ImageLoader(engine) {
  pixels = NULL;
  unknown_20 = 1;
}

short *TgaImage::ConvertTo565() {
  short *result;
  Source7 *source;
  int row;
  int column;
  short *pixel;
  short old_value;
  int red;
  int green;

  if (*(unsigned short *)&bits_per_pixel != 24) {
    return NULL;
  }
  result = (short *)MALLOC(width * height);
  if (result == NULL) {
    return NULL;
  }
  source = (Source7 *)pixels;
  row = 0;
  pixel = result;
  for (; height > row; row++) {
    column = 0;
    while (width > column) {
      old_value = *pixel;
      column++;
      red = (unsigned int)source->unknown_0 >> 3 << 11;
      *pixel = (old_value & 2047) | (short)red;
      green = (unsigned int)source->unknown_1 >> 2 << 5;
      *pixel = ((old_value & 2047) | (short)red) & -2017 | (short)green;
      *pixel = (short)red | (short)green | (short)((unsigned int)source->unknown_2 >> 3);
      source = (Source7 *)((int)source + 3);
      pixel = &pixel[1];
    }
  }
  return result;
}

int TgaImage::FlipVertically() {
  int row_buffer;
  signed char *top_row;
  int row_bytes;
  signed char *bottom_row;
  int i;

  if (pixels == NULL) {
    return 0;
  }
  row_buffer = (int)MALLOC(width);
  if (row_buffer == 0) {
    return 0;
  }
  top_row = pixels;
  row_bytes = width * 4;
  bottom_row = &top_row[row_bytes * (height - 1)];
  for (i = 0; (int)(height + ((unsigned int)height >> 31)) >> 1 > i; i++) {
    MEMMOVE(row_buffer, top_row, row_bytes);
    MEMMOVE(top_row, bottom_row, row_bytes);
    MEMMOVE(bottom_row, row_buffer, row_bytes);
    top_row = &top_row[row_bytes];
    bottom_row = (signed char *)((int)bottom_row - row_bytes);
  }
  FREE(row_buffer);
  return 1;
}

int TgaImage::FreePixels() {
  if (pixels != NULL) {
    operator delete[]((void *)(int)pixels);
    pixels = NULL;
  }
}

int TgaImage::GetPixels() { return (int)pixels; }

// Reads a TGA picture, including the run-length packed kind.
int TgaImage::Load(int *path) {
  int name;
  int position;
  char message[256];
  TgaHeader header;
  signed char packet_header;
  signed char alpha;
  signed char blue;
  signed char green;
  signed char red;
  char *file_data;
  int missing_chars;
  signed char *result;
  unsigned char type_3_check;
  unsigned char type_10_check;
  unsigned char type_11_check;
  int type_chars;
  short width;
  short height;
  int bytes_per_pixel;
  int depth_chars;
  int size;
  unsigned char type_3_again;
  unsigned int offset;
  unsigned char packet;
  int raw_left;
  int raw_count;
  int raw_alpha_offset;
  signed char raw_alpha;
  signed char *raw_pixels;
  int run_length;
  int run_alpha_offset;
  signed char run_alpha;
  signed char *run_pixels;
  int row_bytes;
  short row_count;
  int bottom_offset;
  int row;
  int name_chars;
  BrewHelpers *helpers;
  int column;
  signed char *pixels;
  int bottom_index;
  signed char bottom_byte;
  int top_offset;
  int top_index;
  signed char top_byte;
  signed char *swapped_pixels;
  short rgba_format;
  short depth_bits;

  name = 0;
  String_CreateFromPrefix((PrefixString *)&name, path, 0);
  position = 0;
  SPRINTF(message, "\t\t\t> Reading in texture %s...\n", ((String *)&name)->GetText());
  log->Print(message, 0);
  header.file_name = (NameBuffer *)((String *)&name)->GetText();
  file_data = resources->Load(header.file_name, NULL);
  if (file_data == NULL) {
    SPRINTF(message, "\t\t\t\t> ERROR! Failed to load texture! \n");
    log->Print(message, 0);
    missing_chars = name;
    result = NULL;
    FREE(missing_chars);
    return (int)result;
  }
  ReadBytes((int)file_data, (FileSignature *)&header, 18, (BufferedImage *)&position);
  if (*(unsigned char *)&header.image_type != 2) {
    type_3_check = header.image_type;
    if (type_3_check != 3) {
      type_10_check = header.image_type;
      if (type_10_check != 10) {
        type_11_check = header.image_type;
        if (type_11_check != 11) {
        unsupported:;
          SPRINTF(message, "\t\t\t\t> ERROR! Texture type NOT supported! Texture not loaded.\n");
          log->Print(message, 0);
          resources->Unload((char *)header.file_name);
          type_chars = name;
          result = NULL;
          FREE(type_chars);
          return (int)result;
        }
      }
    }
  }
  if (header.color_map_type != 0) {
    goto unsupported;
  }
  width = header.width;
  this->width = width;
  height = header.height;
  this->height = height;
  SPRINTF(message, "\t\t\t\t> Texture width, height = %d, %d\n", width, height);
  log->Print(message, 0);
  bytes_per_pixel = (unsigned int)header.bits_per_pixel >> 3;
  SPRINTF(message, "\t\t\t\t> Texture colour mode = %d\n", bytes_per_pixel);
  log->Print(message, 0);
  if (bytes_per_pixel < 2) {
    SPRINTF(message, "\t\t\t\t> ERROR! This colour depth is NOT supported! Texture not loaded.");
    log->Print(message, 0);
    resources->Unload((char *)header.file_name);
    depth_chars = name;
    result = NULL;
    FREE(depth_chars);
    return (int)result;
  }
  size = this->width * this->height * bytes_per_pixel;
  this->size = size;
  this->pixels = (signed char *)operator new[](size);
  SPRINTF(message, "\t\t\t\t> Texture size (h*w*c) = %d\n", this->size);
  log->Print(message, 0);
  if (*(unsigned char *)&header.image_type != 2) {
    type_3_again = header.image_type;
    if (type_3_again != 3) {
      SPRINTF(message, "\t\t\t\t> Texture has RLE");
      log->Print(message, 0);
      *(int *)&red = 0;
      offset = 0;
      while (*(unsigned int *)&this->size > offset) {
        ReadBytes((int)file_data, (FileSignature *)&packet_header, 1, (BufferedImage *)&position);
        packet = packet_header;
        if (((unsigned char)packet_header & 128) == 0) {
          raw_left = packet + 1;
          while ((raw_count = raw_left & 255) != 0) {
            ReadBytes((int)file_data, (FileSignature *)&blue, 1, (BufferedImage *)&position);
            ReadBytes((int)file_data, (FileSignature *)&green, 1, (BufferedImage *)&position);
            ReadBytes((int)file_data, (FileSignature *)&red, 1, (BufferedImage *)&position);
            if (bytes_per_pixel == 4) {
              ReadBytes((int)file_data, (FileSignature *)&alpha, 1, (BufferedImage *)&position);
            }
            this->pixels[offset] = blue;
            this->pixels[offset + 1] = green;
            this->pixels[offset + 2] = red;
            raw_alpha_offset = offset + 3;
            if (bytes_per_pixel == 4) {
              raw_alpha = alpha;
              raw_pixels = this->pixels;
              offset += 4;
              raw_pixels[raw_alpha_offset] = raw_alpha;
            } else {
              offset = raw_alpha_offset;
            }
            raw_left = raw_count - 1;
          }
        } else {
          run_length = (packet - 127) & 255;
          ReadBytes((int)file_data, (FileSignature *)&blue, 1, (BufferedImage *)&position);
          ReadBytes((int)file_data, (FileSignature *)&green, 1, (BufferedImage *)&position);
          ReadBytes((int)file_data, (FileSignature *)&red, 1, (BufferedImage *)&position);
          if (bytes_per_pixel == 4) {
            ReadBytes((int)file_data, (FileSignature *)&alpha, 1, (BufferedImage *)&position);
          }
          for (; run_length != 0; run_length = (run_length - 1) & 255) {
            this->pixels[offset] = blue;
            this->pixels[offset + 1] = green;
            this->pixels[offset + 2] = red;
            run_alpha_offset = offset + 3;
            if (bytes_per_pixel == 4) {
              run_alpha = alpha;
              run_pixels = this->pixels;
              offset += 4;
              run_pixels[run_alpha_offset] = run_alpha;
            } else {
              offset = run_alpha_offset;
            }
          }
        }
      }
      goto pixels_read;
    }
  }
  ReadBytes((int)file_data, (FileSignature *)this->pixels, this->size, (BufferedImage *)&position);
pixels_read:;
  resources->Unload((char *)header.file_name);
  switch (*(unsigned char *)&header.image_type) {
  case 3:
  case 11:
    pixel_format = 6409;
    pixel_type = 5121;
    depth_bits = 8;
    bits_per_pixel = depth_bits;
    break;
  case 2:
  case 10:
    if (bytes_per_pixel == 3) {
      pixel_format = 0;
      pixel_type = 5121;
      depth_bits = 24;
    } else {
      if (bytes_per_pixel == 4) {
        rgba_format = 1;
      } else {
        rgba_format = 0;
      }
      pixel_format = rgba_format;
      if (bytes_per_pixel != 4) {
        pixel_type = 5;
        depth_bits = 16;
      } else {
        pixel_type = 5121;
        depth_bits = 32;
      }
    }
    bits_per_pixel = depth_bits;
    break;
  }
  SwapRedAndBlue(5121);
  row_bytes = this->width * bytes_per_pixel;
  row_count = this->height;
  bottom_offset = (row_count - 1) * row_bytes;
  row = 0;
  top_offset = 0;
  for (; row < row_count >> 1; row++) {
    column = 0;
    while (column < row_bytes) {
      pixels = this->pixels;
      bottom_index = bottom_offset + column;
      bottom_byte = pixels[bottom_index];
      top_index = top_offset + column;
      top_byte = pixels[top_index];
      pixels[top_index] = bottom_byte;
      swapped_pixels = this->pixels;
      column++;
      swapped_pixels[bottom_index] = top_byte;
    }
    top_offset += row_bytes;
    bottom_offset -= row_bytes;
  }
  result = this->pixels;
  name_chars = name;
  helpers = (BrewHelpers *)GET_HELPER();
  if (result != NULL) {
    result = (signed char *)1;
  }
  helpers->free(name_chars);
  return (int)result;
}

void TgaImage::SwapRedAndBlue(int data_type) {
  int i;
  signed char byte;
  int index;
  int offset;
  RgbPixel *color;
  signed char blue;
  int j;
  RgbPixel *rgba_color;
  signed char rgba_blue;

  if (bits_per_pixel == 16) {
    for (i = 0; width * height > i; i++) {
      byte = *(signed char *)((int)pixels + i * 2 + 1);
      *(signed char *)((int)pixels + i * 2) = *(signed char *)((int)pixels + i * 2);
      *(signed char *)((int)pixels + i * 2 + 1) = byte;
    }
  } else if (bits_per_pixel == 24) {
    index = 0;
    while (width * height > index) {
      offset = index * 3;
      color = (RgbPixel *)((int)pixels + offset);
      blue = color->blue;
      index++;
      color->blue = *(signed char *)((int)pixels + offset);
      *(signed char *)((int)pixels + offset) = blue;
    }
  } else if (bits_per_pixel == 32) {
    for (j = 0; width * height > j; j++) {
      rgba_color = &((RgbPixel *)pixels)[j];
      rgba_blue = rgba_color->blue;
      rgba_color->blue = ((RgbPixel *)pixels)[j].red;
      ((RgbPixel *)pixels)[j].red = rgba_blue;
    }
  }
}

TgaImage::~TgaImage() {
  operator delete[]((void *)(int)pixels);
  pixels = NULL;
}
