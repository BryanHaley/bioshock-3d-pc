// Loads PNG images.

#include "bioshock.h"

PngImage2 *PngImage_Create(PngImage2 *image, Engine *engine) {
  if (image == NULL) {
    image = (PngImage2 *)operator_new(68);
    if (image == NULL) {
      image = NULL;
      return image;
    }
  }
  ImageLoader_Create((ImageLoader *)image, engine);
  image->methods = (int)PngImage_methods;
  ByteArray_Create(&image->pixels);
  ByteArray_Create((ByteArray *)&image->pixels.out);
  image->unknown_20 = 2;
  return image;
}

int PngImage_CheckSignature(PngImage *image, PngImage *position) {
  FileSignature signature;
  unsigned char byte_p;
  unsigned char byte_n;
  unsigned char byte_g;
  unsigned char byte_return;
  unsigned char byte_newline;
  unsigned char byte_end_of_file;
  int is_png;

  ReadBytes((int)image->file_data, &signature, 8, position);
  if (signature.unknown_0 == 137) {
    byte_p = signature.byte_p;
    if (byte_p == 80) {
      byte_n = signature.byte_n;
      if (byte_n == 78) {
        byte_g = signature.byte_g;
        if (byte_g == 71) {
          byte_return = signature.byte_return;
          if (byte_return == 13) {
            byte_newline = signature.byte_newline;
            if (byte_newline == 10) {
              byte_end_of_file = signature.byte_end_of_file;
              if (byte_end_of_file == 26 && signature.unknown_7 == 10) {
                is_png = 1;
                return is_png;
              }
            }
          }
        }
      }
    }
  }
  return 0;
}

void PngImage_ClearPixels(PngImage2 *image, DataBuffer *unused) {
  ByteArray_Clear((DataBuffer *)&image->pixels, unused);
}

// Converts decoded pixels from the file's colour layout into the one the game asked for.
int PngImage_ConvertColor(int out, DataBuffer *data, PngColorState *target_mode, PngColorState *source_mode, int width,
                          int height) {
  int bit_position;
  int inserted[2];
  ByteArrayPosition range;
  unsigned int pixel_count;
  int source_bits;
  unsigned int out_pixel_size;
  int has_alpha;
  int out_empty;
  int out_type;
  unsigned int n;
  unsigned int p;
  signed char rgba_value;
  unsigned int pixel_index;
  signed char gray_alpha_value;
  DataBuffer *gray_alpha_pixel;
  unsigned int k;
  unsigned int m;
  signed char *palette_entry;
  unsigned int j;
  RgbOffset *rgb_offset;
  int channel;
  unsigned char red;
  DataBuffer *key_red;
  RgbOffset *source_pixel;
  unsigned char green;
  DataBuffer *key_green;
  unsigned char blue;
  DataBuffer *key_blue;
  unsigned int i;
  signed char gray;
  DataBuffer *gray_pixel;
  int key_defined;
  unsigned int source_type;
  unsigned int wide_index;
  signed char wide_gray;
  DataBuffer *wide_pixel;
  unsigned int q;
  unsigned int wide_channel;
  signed char wide_value;
  unsigned int rgb_index;
  int rgb_channel;
  int rgb_key_defined;
  WideRgb *wide_rgb;
  unsigned char red_low;
  unsigned char red_high;
  DataBuffer *wide_key_red;
  unsigned char green_low;
  unsigned char green_high;
  DataBuffer *wide_key_green;
  signed char high_gray;
  DataBuffer *high_pixel;
  int high_key_defined;
  unsigned int low_index;
  int sample;
  int low_key_defined;
  int sample_levels;
  int scaled;
  DataBuffer *low_pixel;
  unsigned int palette_index;
  int palette_value;
  unsigned int palette_channel;
  signed char *palette_byte;
  unsigned int gray_source_type;
  unsigned int gray_index;
  signed char gray_alpha;
  int gray_key_defined;
  unsigned int deep_source_type;
  unsigned int deep_index;
  signed char deep_alpha;
  int deep_key_defined;
  unsigned int small_index;
  int small_sample;
  int small_key_defined;
  int small_levels;

  ByteArray_Clear((DataBuffer *)out, data);
  pixel_count = width * height;
  if (PngColorMode_Equals(source_mode, target_mode) != 0) {
    source_bits = PngColorMode_GetBitsPerPixel(source_mode);
    ((void (*)())ByteArray_GetEnd)(&range, out);
    ByteArray_InsertRange((Result *)inserted, (ByteArray *)out, (int)range.out, range.unknown_4, range.end, (int)data,
                          (int)data + ((source_bits * pixel_count + 7) >> 3));
  } else {
    out_pixel_size = (unsigned int)PngColorMode_GetBitsPerPixel(target_mode) >> 3;
    has_alpha = PngColorMode_HasAlphaChannel(target_mode);
    ByteArray_SetSize((ByteArray *)out, pixel_count * out_pixel_size);
    out_empty = ByteArray_IsEmpty((DataBuffer *)out);
    if (out_empty == 0) {
      out = *(int *)out;
    }
    bit_position = 0;
    out_type = target_mode->color_type;
    if (out_empty != 0) {
      out = 0;
    }
    if ((out_type == 2 || out_type == 6) && target_mode->bit_depth == 8) {
      if (source_mode->bit_depth == 8) {
        switch (source_mode->color_type) {
        default:
          break;
        case 0:
          for (i = 0; i < pixel_count; i++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * i + out + 3) = 255;
            }
            gray = *(signed char *)((int)data + i);
            gray_pixel = (DataBuffer *)(out_pixel_size * i + out);
            gray_pixel->gray_2 = gray;
            *(signed char *)&gray_pixel->gray = gray;
            *(signed char *)(out + out_pixel_size * i) = gray;
            if (has_alpha != 0) {
              key_defined = source_mode->key_defined;
              if (key_defined != 0 && *(unsigned char *)((int)data + i) == (int)source_mode->key_red) {
                gray_pixel->gray_alpha_value = 0;
              }
            }
          }
          break;
        case 2:
          for (j = 0; j < pixel_count; j++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * j + out + 3) = 255;
            }
            rgb_offset = (RgbOffset *)(j * 3);
            channel = 0;
            do {
              *(signed char *)(out + (out_pixel_size * j + channel)) =
                  *(signed char *)((int)data + ((int)rgb_offset + channel));
              channel++;
            } while (channel < 3);
            if (has_alpha != 0 && source_mode->key_defined == 1) {
              red = *(signed char *)((int)data + (int)rgb_offset);
              key_red = source_mode->key_red;
              if (red == (int)key_red) {
                source_pixel = (RgbOffset *)((int)rgb_offset + (int)data);
                green = source_pixel->green;
                key_green = source_mode->key_green;
                if (green == (int)key_green) {
                  blue = source_pixel->blue;
                  key_blue = source_mode->key_blue;
                  if (blue == (int)key_blue) {
                    *(unsigned char *)(out_pixel_size * j + out + 3) = 0;
                  }
                }
              }
            }
          }
          break;
        case 3:
          for (k = 0; k < pixel_count; k++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * k + out + 3) = 255;
            }
            if (source_mode->palette_size <= (unsigned int)(*(unsigned char *)((int)data + k) * 4)) {
              return 46;
            }
            for (m = 0; m < out_pixel_size; m++) {
              palette_entry = (signed char *)((int)source_mode->palette + (m + *(unsigned char *)((int)data + k) * 4));
              *(signed char *)(out + (out_pixel_size * k + m)) = *palette_entry;
            }
          }
          break;
        case 4:
          pixel_index = 0;
          while (pixel_index < pixel_count) {
            gray_alpha_value = *(signed char *)((int)data + pixel_index * 2);
            gray_alpha_pixel = (DataBuffer *)(out_pixel_size * pixel_index + out);
            gray_alpha_pixel->gray_2 = gray_alpha_value;
            *(signed char *)&gray_alpha_pixel->gray = gray_alpha_value;
            *(signed char *)(out + out_pixel_size * pixel_index) = gray_alpha_value;
            if (has_alpha != 0) {
              gray_alpha_value = *(signed char *)((int)data + pixel_index * 2 + 1);
            }
            pixel_index++;
            if (has_alpha == 0) {
              continue;
            }
            *(signed char *)&gray_alpha_pixel->gray_alpha_value = gray_alpha_value;
          }
          break;
        case 6:
          for (n = 0; n < pixel_count; n++) {
            for (p = 0; p < out_pixel_size; p++) {
              rgba_value = *(signed char *)((int)data + (p + n * 4));
              *(signed char *)(out + (out_pixel_size * n + p)) = rgba_value;
            }
          }
        case 1:
        case 5:
          break;
        }
      } else {
        source_type = source_mode->color_type;
        if (source_mode->bit_depth == 16) {
          if (source_type != 0) {
            if (source_type != 2) {
              if (source_type == 4) {
                wide_index = 0;
                while (wide_index < pixel_count) {
                  wide_gray = *(signed char *)((int)data + wide_index * 4);
                  wide_pixel = (DataBuffer *)(out_pixel_size * wide_index + out);
                  wide_pixel->gray_2 = wide_gray;
                  *(signed char *)&wide_pixel->gray = wide_gray;
                  *(signed char *)(out + out_pixel_size * wide_index) = wide_gray;
                  if (has_alpha != 0) {
                    wide_gray = *(signed char *)((int)data + wide_index * 4 + 2);
                  }
                  wide_index++;
                  if (has_alpha == 0) {
                    continue;
                  }
                  *(signed char *)&wide_pixel->gray_alpha_value = wide_gray;
                }
              } else if (source_type == 6) {
                for (q = 0; q < pixel_count; q++) {
                  for (wide_channel = 0; wide_channel < out_pixel_size; wide_channel++) {
                    wide_value = *(signed char *)((int)data + (q * 8 + wide_channel * 2));
                    *(signed char *)(out + (out_pixel_size * q + wide_channel)) = wide_value;
                  }
                }
              }
            } else {
              for (rgb_index = 0; rgb_index < pixel_count; rgb_index++) {
                if (has_alpha != 0) {
                  *(unsigned char *)(out_pixel_size * rgb_index + out + 3) = 255;
                }
                rgb_channel = 0;
                do {
                  *(signed char *)(out + (out_pixel_size * rgb_index + rgb_channel)) =
                      *(signed char *)((int)data + (rgb_index * 6 + rgb_channel * 2));
                  rgb_channel++;
                } while (rgb_channel < 3);
                if (has_alpha != 0) {
                  rgb_key_defined = source_mode->key_defined;
                  if (rgb_key_defined != 0) {
                    wide_rgb = (WideRgb *)((int)data + rgb_index * 6);
                    if (wide_rgb->unknown_1 + *(unsigned char *)((int)data + rgb_index * 6) * 256 ==
                        (int)source_mode->key_red) {
                      red_low = wide_rgb->red_low;
                      red_high = wide_rgb->red_high;
                      wide_key_red = source_mode->key_green;
                      if (red_low + red_high * 256 == (int)wide_key_red) {
                        green_low = wide_rgb->green_low;
                        green_high = wide_rgb->green_high;
                        wide_key_green = source_mode->key_blue;
                        if (green_low + green_high * 256 == (int)wide_key_green) {
                          *(unsigned char *)(out_pixel_size * rgb_index + out + 3) = 0;
                        }
                      }
                    }
                  }
                }
              }
            }
          } else {
            for (; source_type < pixel_count; source_type++) {
              if (has_alpha != 0) {
                *(unsigned char *)(out_pixel_size * source_type + out + 3) = 255;
              }
              high_gray = *(signed char *)((int)data + source_type * 2);
              high_pixel = (DataBuffer *)(out_pixel_size * source_type + out);
              high_pixel->gray_2 = high_gray;
              *(signed char *)&high_pixel->gray = high_gray;
              *(signed char *)(out + out_pixel_size * source_type) = high_gray;
              if (has_alpha != 0) {
                high_key_defined = source_mode->key_defined;
                if (high_key_defined != 0 && *(unsigned char *)((int)data + source_type + 1) +
                                                     *(unsigned char *)((int)data + source_type) * 256 ==
                                                 (int)source_mode->key_red) {
                  high_pixel->gray_alpha_value = 0;
                }
              }
            }
          }
        } else if (source_type == 0) {
          for (low_index = 0; low_index < pixel_count; low_index++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * low_index + out + 3) = 255;
            }
            sample = BitStream_ReadBitsHighFirst(&bit_position, data, source_mode->bit_depth);
            if (has_alpha != 0) {
              low_key_defined = source_mode->key_defined;
              if (low_key_defined != 0 && sample != 0) {
                sample_levels = 1 << source_mode->bit_depth;
                if (sample_levels - 1 == (int)source_mode->key_red && sample_levels != 1) {
                  *(unsigned char *)(out_pixel_size * low_index + out + 3) = 0;
                }
              }
            }
            scaled = (unsigned int)(sample * 256 - sample) / (unsigned int)((1 << source_mode->bit_depth) - 1);
            low_pixel = (DataBuffer *)(out_pixel_size * low_index + out);
            *(unsigned char *)&low_pixel->gray_2 = (signed char)scaled;
            low_pixel->gray = (signed char)scaled;
            *(unsigned char *)(out + out_pixel_size * low_index) = (signed char)scaled;
          }
        } else if (source_type == 3) {
          for (palette_index = 0; palette_index < pixel_count; palette_index++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * palette_index + out + 3) = 255;
            }
            palette_value = BitStream_ReadBitsHighFirst(&bit_position, data, source_mode->bit_depth);
            if (source_mode->palette_size <= (unsigned int)(palette_value * 4)) {
              return 47;
            }
            for (palette_channel = 0; palette_channel < out_pixel_size; palette_channel++) {
              palette_byte = (signed char *)((int)source_mode->palette + (palette_channel + palette_value * 4));
              *(signed char *)(out + (out_pixel_size * palette_index + palette_channel)) = *palette_byte;
            }
          }
        }
      }
    } else {
      if (PngColorMode_IsGray(target_mode, 255, 0) == 0 || target_mode->bit_depth != 8) {
        return 59;
      }
      if (PngColorMode_IsGray(source_mode, 255, 0) == 0) {
        return 62;
      }
      if (source_mode->bit_depth == 8) {
        gray_source_type = source_mode->color_type;
        switch (gray_source_type) {
        case 4:
          for (gray_index = 0; gray_index < pixel_count; gray_index++) {
            *(signed char *)(out + out_pixel_size * gray_index) = *(signed char *)((int)data + gray_index * 2);
            if (has_alpha != 0) {
              gray_alpha = *(signed char *)((int)data + gray_index * 2 + 1);
              *(signed char *)(out_pixel_size * gray_index + out + 1) = gray_alpha;
            }
          }
          break;
        case 0:
          for (; gray_source_type < pixel_count; gray_source_type++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * gray_source_type + out + 1) = 255;
            }
            *(signed char *)(out + out_pixel_size * gray_source_type) = *(signed char *)((int)data + gray_source_type);
            if (has_alpha != 0) {
              gray_key_defined = source_mode->key_defined;
              if (gray_key_defined != 0 &&
                  *(unsigned char *)((int)data + gray_source_type) == (int)source_mode->key_red) {
                *(unsigned char *)(out_pixel_size * gray_source_type + out + 1) = 0;
              }
            }
          }
          break;
        default:
          return 31;
        }
      } else {
        deep_source_type = source_mode->color_type;
        if (source_mode->bit_depth == 16) {
          switch (deep_source_type) {
          case 4:
            for (deep_index = 0; deep_index < pixel_count; deep_index++) {
              *(signed char *)(out + out_pixel_size * deep_index) = *(signed char *)((int)data + deep_index * 4);
              if (has_alpha != 0) {
                deep_alpha = *(signed char *)((int)data + deep_index * 4 + 2);
                *(signed char *)(out_pixel_size * deep_index + out + 1) = deep_alpha;
              }
            }
            break;
          case 0:
            for (; deep_source_type < pixel_count; deep_source_type++) {
              if (has_alpha != 0) {
                *(unsigned char *)(out_pixel_size * deep_source_type + out + 1) = 255;
              }
              *(signed char *)(out + out_pixel_size * deep_source_type) =
                  *(signed char *)((int)data + deep_source_type * 2);
              if (has_alpha != 0) {
                deep_key_defined = source_mode->key_defined;
                if (deep_key_defined != 0 && *(unsigned char *)((int)data + deep_source_type + 1) +
                                                     *(unsigned char *)((int)data + deep_source_type) * 256 ==
                                                 (int)source_mode->key_red) {
                  *(unsigned char *)(out_pixel_size * deep_source_type + out + 1) = 0;
                }
              }
            }
            break;
          default:
            return 31;
          }
        } else {
          if (deep_source_type != 0) {
            return 31;
          }
          for (small_index = 0; small_index < pixel_count; small_index++) {
            if (has_alpha != 0) {
              *(unsigned char *)(out_pixel_size * small_index + out + 1) = 255;
            }
            small_sample = BitStream_ReadBitsHighFirst(&bit_position, data, source_mode->bit_depth);
            if (has_alpha != 0) {
              small_key_defined = source_mode->key_defined;
              if (small_key_defined != 0 && small_sample != 0) {
                small_levels = 1 << source_mode->bit_depth;
                if (small_levels - 1 == (int)source_mode->key_red && small_levels != 1) {
                  *(unsigned char *)(out_pixel_size * small_index + out + 1) = 0;
                }
              }
            }
            *(unsigned char *)(out + out_pixel_size * small_index) =
                (signed char)((unsigned int)(small_sample * 256 - small_sample) /
                              (unsigned int)((1 << source_mode->bit_depth) - 1));
          }
        }
      }
    }
  }
  return 0;
}

int PngImage_Decode(PngImage2 *image, ByteArray *pixels, short *width, short *height, char *data, int data_size,
                    int *color_type, int bit_depth) {
  int raw_part[13];
  int info_part[17];
  int decoder;
  int error;

  PngDecoder_Create((PngDecoder *)&decoder);
  info_part[15] = 6;
  info_part[16] = bit_depth;
  PngDecoder_Decode((PngColorState *)&decoder, pixels, (DataBuffer *)data, data_size);
  *width = AT(short, info_part, 32);
  *height = AT(short, info_part, 36);
  *color_type = decoder;
  error = raw_part[12];
  ByteArray_Destroy((ByteArray *)raw_part, 0);
  ByteArray_Destroy((ByteArray *)info_part, 0);
  return error;
}

// Undoes the line filters for one interlace pass and spreads its pixels over the picture.
void PngImage_DecodePass(DataBuffer *image, DataBuffer *out, DataBuffer *line, DataBuffer *previous_line,
                         signed char *filtered, int image_width, int x_start, int y_start, int x_step, int y_step,
                         unsigned int pass_width, unsigned int pass_height, unsigned int bits_per_pixel) {
  int sizes[6];
  int value;
  int bytes_per_pixel;
  unsigned int row;
  int row_offset;
  unsigned char filter_type;
  int row_bytes;
  DataBuffer *above;
  int out_row_bytes;
  unsigned int i;
  unsigned int j;
  signed char pixel_byte;
  unsigned int k;
  unsigned int m;
  DataBuffer *swap;

  if (pass_width != 0) {
    bytes_per_pixel = (bits_per_pixel + 7) >> 3;
    sizes[5] = ((bits_per_pixel * pass_width + 7) >> 3) + 1;
    sizes[3] = (unsigned int)bytes_per_pixel * image_width;
    sizes[4] = (image_width * bits_per_pixel + 7) >> 3;
    sizes[2] = bits_per_pixel * image_width;
    row = 0;
    while (row < pass_height) {
      row_offset = row * sizes[5];
      filter_type = filtered[row_offset];
      above = NULL;
      if (row != 0) {
        above = previous_line;
      }
      row_bytes = sizes[4];
      value = filter_type;
      *sizes = row_bytes;
      PngImage_UnfilterLine((int)image, line, &filtered[row_offset + 1], (unsigned char *)above, bytes_per_pixel, value,
                            *sizes);
      if (PngDecoder_HasError((Decoder2 *)image) != NULL) {
        break;
      }
      if (bits_per_pixel >= 8) {
        out_row_bytes = sizes[3];
        for (i = 0; i < pass_width; i++) {
          for (j = 0; j < (unsigned int)bytes_per_pixel; j++) {
            pixel_byte = *(signed char *)((int)line + ((unsigned int)bytes_per_pixel * i + j));
            *(signed char *)((int)out + ((unsigned int)bytes_per_pixel * (x_step * i + x_start) +
                                         out_row_bytes * (y_step * row + y_start) + j)) = pixel_byte;
          }
        }
      } else {
        sizes[1] = sizes[2] * (y_step * row + y_start);
        for (k = 0; k < pass_width; k++) {
          *sizes = bits_per_pixel * (x_step * k + x_start) + sizes[1];
          value = k * bits_per_pixel;
          for (m = 0; m < bits_per_pixel; m++) {
            BitStream_SetBitHighFirst((Position9 *)sizes, out, BitStream_ReadBitHighFirst(&value, line));
          }
        }
      }
      row++;
      swap = previous_line;
      previous_line = line;
      line = swap;
    }
  }
}

int PngImage_GetPixels(PngImage2 *image) { return (int)image->pixels.data; }

// Reads a PNG file chunk by chunk and turns it into an image.
int PngImage_Load(PngImage *image, int *path) {
  int name;
  int file_size;
  int position;
  char message[256];
  PngBytes *chunk_data;
  int chunk_length;
  int chunk_type;
  int chunk_crc[1];
  PngImage *cursor;
  NameBuffer *file_name;
  char *file_data;
  int missing_chars;
  int bad_chars;
  int compressed_size;
  Compressed *compressed;
  int type;
  int type_offset;
  signed char overflowed;
  signed char is_below;
  signed char is_palette;
  int type_rest;
  unsigned int i;
  PngBytes *source;
  signed char value;
  PngBytes *used_chunk;
  int error_chars;
  int name_chars;
  PngImage *checked_image;
  PngImage *finished_image;

  name = 0;
  String_CreateFromPrefix((PrefixString *)&name, path, 0);
  position = 0;
  SPRINTF(message, "\t\t\t> Reading in texture %s...\n", String_GetText((String *)&name));
  Log_Print(image->log, message, 0);
  file_name = (NameBuffer *)String_GetText((String *)&name);
  file_data = ResourceManager_Load(image->resources, file_name, (SizeOut *)&file_size);
  image->file_data = file_data;
  if (file_data == NULL) {
    missing_chars = name;
    FREE(missing_chars);
  } else if (PngImage_CheckSignature(image, (PngImage *)&position) != 1) {
    Log_Print(image->log, "\t\t\t> ERROR: Texture is not in PNG format!\n", 0);
    ResourceManager_Unload(image->resources, (char *)file_name);
    bad_chars = name;
    FREE(bad_chars);
  } else {
    compressed_size = 0;
    compressed = (Compressed *)operator_new_array(file_size);
    for (;;) {
      cursor = (PngImage *)&position;
      if (PngImage_ReadChunk(image, &chunk_length, (int *)&chunk_data, &chunk_type, chunk_crc, cursor) != 1) {
        break;
      }
      type = chunk_type;
      if (type == 0x49454e44) {
        break;
      }
      type_offset = type - 0x400000;
      overflowed = type < 0x4c4000 != type - 0x4c4000 < 0;
      is_below = type - 0x4c4000 < 0;
      is_palette = type == 0x4c4000;
      if (type >= 0x4c4000) {
        overflowed = type_offset < 5184 != type_offset - 5184 < 0;
        type_rest = type_offset - 5184;
        is_below = type_rest < 0;
        is_palette = type_rest == 0;
        if (type_offset >= 5184) {
          overflowed = type_rest < 0x50000005 != type_rest - 0x50000005 < 0;
          is_below = type_rest - 0x50000005 < 0;
          is_palette = type_rest == 0x50000005;
        }
      }
      if (!is_palette) {
        if (is_palette || is_below != overflowed) {
          if (type - 0x49444000 != 340) {
            if (type - 0x49484002 != 1104) {
            skip_chunk:;
              used_chunk = chunk_data;
              if (used_chunk != NULL) {
              free_chunk:;
                operator_delete_array((int)used_chunk);
              }
            } else if (chunk_data != NULL) {
              if ((unsigned int)chunk_length >= 13) {
                PngHeader_Parse(&image->header, chunk_data);
              }
            chunk_done:;
              used_chunk = chunk_data;
              goto free_chunk;
            }
          } else if (chunk_data != NULL) {
            for (i = 0; i < (unsigned int)chunk_length; i++) {
              source = chunk_data;
              value = *(signed char *)((int)source + i);
              *(signed char *)((int)compressed + (compressed_size + i)) = value;
            }
            compressed_size += chunk_length;
            goto chunk_done;
          }
        } else if (type - 0x67414001 != 3392) {
          if (type - 0x74524003 != 3664) {
            goto skip_chunk;
          }
          if (chunk_data != NULL) {
            PngTransparency_Parse((int *)&image->color_info, chunk_length, chunk_data, image->header.color_type);
            goto chunk_done;
          }
        } else if (chunk_data != NULL && (unsigned int)chunk_length >= 4) {
          image->color_info.gamma = ReadBigEndian32((Bytes2 *)chunk_data);
          goto chunk_done;
        }
        continue;
      }
      if (chunk_data == NULL) {
        continue;
      }
      if (PngPalette_Load(&image->palette, chunk_length, chunk_data) != 1) {
        operator_delete_array((int)chunk_data);
        ResourceManager_Unload(image->resources, (char *)file_name);
        error_chars = name;
        FREE(error_chars);
        return 0;
      }
      goto chunk_done;
    }
    checked_image = image;
    if (VCALL(checked_image, 20)(checked_image) == 1) {
      cursor = image;
      Inflate_Decompress((Inflater *)&cursor, compressed_size, compressed);
      finished_image = image;
      VCALL(finished_image, 28)(finished_image);
    }
    operator_delete_array((int)compressed);
    ResourceManager_Unload(image->resources, (char *)file_name);
    name_chars = name;
    FREE(name_chars);
  }
  return 0;
}

int PngImage_Load2(PngImage2 *image, int *name) {
  int name_copy;
  int data_size;
  int color_type;
  short width;
  short height;
  NameBuffer *path;
  char *data;
  int old_name;
  int success;
  unsigned int error;
  int decoded_type;
  int old_name2;
  Function free_function;

  name_copy = 0;
  String_CreateFromPrefix((PrefixString *)&name_copy, name, 0);
  if (name_copy != 0) {
    path = (NameBuffer *)(name_copy + 8);
  } else {
    path = NULL;
  }
  data = ResourceManager_Load(image->resources, path, (SizeOut *)&data_size);
  if (data == NULL) {
    old_name = name_copy;
    success = 0;
    FREE(old_name);
  } else {
    error = PngImage_Decode(image, &image->pixels, &width, &height, data, data_size, &color_type, 8);
    image->width = width;
    image->height = height;
    ResourceManager_Unload(image->resources, (char *)path);
    decoded_type = color_type;
    if (decoded_type != 2) {
      image->has_alpha = 1;
    } else {
      image->has_alpha = 0;
    }
    image->pixel_type = 5121;
    old_name2 = name_copy;
    success = 1 - error;
    free_function = GET_HELPER()->free;
    if (1 < error) {
      success = 0;
    }
    free_function(old_name2);
  }
  return success;
}

signed char *PngImage_ReadBigEndian32(Bytes *bytes) {
  return (signed char *)((bytes->unknown_0 << 24) | (bytes->unknown_1 << 16) | (bytes->unknown_2 << 8) |
                         bytes->unknown_3);
}

int PngImage_ReadChunk(PngImage *image, int *length, int *data, int *type, int *crc, PngImage *position) {
  int word[1];
  int buffer;

  ReadBytes((int)image->file_data, (FileSignature *)word, 4, position);
  *length = ReadBigEndian32((Bytes2 *)word);
  ReadBytes((int)image->file_data, (FileSignature *)word, 4, position);
  *type = ReadBigEndian32((Bytes2 *)word);
  if (*length == 0) {
    *data = *length;
  } else {
    buffer = (int)operator_new_array(*length);
    *data = buffer;
    ReadBytes((int)image->file_data, (FileSignature *)buffer, *length, position);
  }
  ReadBytes((int)image->file_data, (FileSignature *)word, 4, position);
  *crc = ReadBigEndian32((Bytes2 *)word);
  return 1;
}

// Reverses whichever of the five PNG line filters was used on one row.
int PngImage_UnfilterLine(int image, DataBuffer *out, signed char *line, unsigned char *previous, int pixel_size,
                          unsigned int filter_type, int size) {
  int p;
  int q;
  int first_index;
  int paeth_index;
  int left_index;
  int average_index;
  unsigned char raw_byte;
  unsigned char above_byte;
  int m;
  int top_average_index;
  int n;
  unsigned char left_byte;
  unsigned char current_byte;
  int up_index;
  unsigned char delta_byte;
  unsigned char up_byte;
  int copy_index;
  int j;
  int k;
  unsigned char previous_byte;
  unsigned char filtered_byte;
  int i;

  switch (filter_type) {
  default:
    AT(int, image, 124) = 36;
    return image;
  case 0:
    for (i = 0; (unsigned int)i < (unsigned int)size; i = (unsigned int)i + 1) {
      *(signed char *)((int)out + (unsigned int)i) = line[(unsigned int)i];
    }
    return (unsigned int)i;
  case 1:
    for (j = 0; (unsigned int)j < (unsigned int)pixel_size; j = (unsigned int)j + 1) {
      *(signed char *)((int)out + (unsigned int)j) = line[(unsigned int)j];
    }
    for (k = pixel_size; (unsigned int)k < (unsigned int)size; k = (unsigned int)k + 1) {
      previous_byte = *(signed char *)((int)out + ((unsigned int)k - (unsigned int)pixel_size));
      filtered_byte = line[(unsigned int)k];
      *(unsigned char *)((int)out + (unsigned int)k) = (signed char)(filtered_byte + previous_byte);
    }
    return (unsigned int)k;
  case 2:
    copy_index = 0;
    up_index = 0;
    if (previous != NULL) {
      for (; (unsigned int)up_index < (unsigned int)size; up_index = (unsigned int)up_index + 1) {
        delta_byte = line[(unsigned int)up_index];
        up_byte = *(signed char *)&previous[(unsigned int)up_index];
        *(unsigned char *)((int)out + (unsigned int)up_index) = (signed char)(delta_byte + up_byte);
      }
      return (unsigned int)up_index;
    }
    for (; (unsigned int)copy_index < (unsigned int)size; copy_index = (unsigned int)copy_index + 1) {
      *(signed char *)((int)out + (unsigned int)copy_index) = line[(unsigned int)copy_index];
    }
    return (unsigned int)copy_index;
  case 3:
    top_average_index = 0;
    average_index = 0;
    if (previous != NULL) {
      for (; (unsigned int)average_index < (unsigned int)pixel_size; average_index = (unsigned int)average_index + 1) {
        raw_byte = line[(unsigned int)average_index];
        above_byte = *(signed char *)&previous[(unsigned int)average_index];
        *(unsigned char *)((int)out + (unsigned int)average_index) =
            (signed char)(raw_byte + ((unsigned int)above_byte >> 1));
      }
      for (m = pixel_size; (unsigned int)m < (unsigned int)size; m = (unsigned int)m + 1) {
        *(unsigned char *)((int)out + (unsigned int)m) =
            (signed char)(((unsigned int)(*(unsigned char *)((int)out + ((unsigned int)m - (unsigned int)pixel_size)) +
                                          previous[(unsigned int)m]) >>
                           1) +
                          *(unsigned char *)&line[(unsigned int)m]);
      }
      return (unsigned int)m;
    }
    for (; (unsigned int)top_average_index < (unsigned int)pixel_size;
         top_average_index = (unsigned int)top_average_index + 1) {
      *(signed char *)((int)out + (unsigned int)top_average_index) = line[(unsigned int)top_average_index];
    }
    for (n = pixel_size; (unsigned int)n < (unsigned int)size; n = (unsigned int)n + 1) {
      left_byte = *(signed char *)((int)out + ((unsigned int)n - (unsigned int)pixel_size));
      current_byte = line[(unsigned int)n];
      *(unsigned char *)((int)out + (unsigned int)n) = (signed char)(((unsigned int)left_byte >> 1) + current_byte);
    }
    return (unsigned int)n;
  case 4:
    if (previous == NULL) {
      for (p = 0; (unsigned int)p < (unsigned int)pixel_size; p = (unsigned int)p + 1) {
        *(signed char *)((int)out + (unsigned int)p) = line[(unsigned int)p];
      }
      for (q = pixel_size; (unsigned int)q < (unsigned int)size; q = (unsigned int)q + 1) {
        p = PngFilter_PaethPredict(*(unsigned char *)((int)out + ((unsigned int)q - (unsigned int)pixel_size)), 0, 0) +
            *(unsigned char *)&line[(unsigned int)q];
        *(unsigned char *)((int)out + (unsigned int)q) = (signed char)(unsigned int)p;
      }
      return (unsigned int)p;
    }
    for (first_index = 0; (unsigned int)first_index < (unsigned int)pixel_size;
         first_index = (unsigned int)first_index + 1) {
      image = PngFilter_PaethPredict(0, previous[(unsigned int)first_index], 0) +
              *(unsigned char *)&line[(unsigned int)first_index];
      *(unsigned char *)((int)out + (unsigned int)first_index) = (signed char)image;
    }
    for (paeth_index = pixel_size; (unsigned int)paeth_index < (unsigned int)size;
         paeth_index = (unsigned int)paeth_index + 1) {
      left_index = (unsigned int)paeth_index - (unsigned int)pixel_size;
      image = PngFilter_PaethPredict(*(unsigned char *)((int)out + left_index), previous[(unsigned int)paeth_index],
                                     previous[left_index]) +
              *(unsigned char *)&line[(unsigned int)paeth_index];
      *(unsigned char *)((int)out + (unsigned int)paeth_index) = (signed char)image;
    }
    return image;
  }
}

int PngImage_Destroy(ImageLoader *image, int free_memory) {
  ByteArray_Destroy((ByteArray *)((int)image + 52), 0);
  ByteArray_Destroy((ByteArray *)((int)image + 36), 0);
  image->methods = (int)ImageLoader_methods;
  if (free_memory != 0) {
    return operator_delete((int)image);
  }
  return (int)ImageLoader_methods;
}

PngDecoder *PngDecoder_Create(PngDecoder *decoder) {
  int *raw_type;
  RawDepth *raw_depth;
  int *first_option;
  int *second_option;

  if (decoder == NULL) {
    decoder = (PngDecoder *)operator_new(128);
    if (decoder == NULL) {
      decoder = NULL;
      return decoder;
    }
  }
  PngInfo_Create(decoder);
  raw_type = &decoder->palette_size;
  ByteArray_Create((ByteArray *)&decoder->transparent_red);
  *raw_type = 6;
  raw_depth = (RawDepth *)&decoder->palette;
  raw_depth->unknown_0 = 8;
  raw_depth->unknown_14 = 0;
  first_option = &decoder->row;
  *first_option = 1;
  decoder->row_position = 0;
  second_option = (int *)((int)decoder + 112);
  *second_option = 1;
  decoder->pixel_byte_count = 0;
  decoder->red_value = 1;
  return decoder;
}

void PngDecoder_Decode(PngColorState *decoder, ByteArray *out, DataBuffer *data, int data_size) {
  int pixels[4];
  int raw_depth;
  int pixel_count;
  int out_count;
  int swap_count;
  int i;
  DataBuffer *out_data;
  signed char held_byte;
  DataBuffer *pixel_byte;
  int j;
  DataBuffer *pixel_data;
  DataBuffer *target;
  DataBuffer *source_byte;
  DataBuffer *extra_byte;

  ByteArray_Create((ByteArray *)pixels);
  PngDecoder_DecodeData(decoder, (ByteArray *)pixels, data, data_size);
  if (PngDecoder_HasError((Decoder2 *)decoder) == NULL) {
    if (decoder->color_convert == 0 || PngColorMode_Equals((PngColorState *)&decoder->raw_color_type, decoder) != 0) {
      pixel_count = pixels[1];
      out_count = out->count;
      if (ByteArray_EnsureCapacity(out, (DataBuffer *)pixel_count) != 0 &&
          ByteArray_EnsureCapacity((ByteArray *)pixels, (DataBuffer *)out_count) != 0) {
        if (out_count > pixel_count) {
          swap_count = pixel_count;
        } else {
          swap_count = out_count;
        }
        for (i = 0; i < swap_count; i++) {
          out_data = out->data;
          held_byte = *(signed char *)((int)out_data + i);
          pixel_byte = (DataBuffer *)(*pixels + i);
          *(signed char *)((int)out_data + i) = pixel_byte->byte;
          *(signed char *)(*pixels + i) = held_byte;
        }
        for (j = swap_count; j < pixel_count; j++) {
          pixel_data = (DataBuffer *)*pixels;
          target = out->data;
          source_byte = (DataBuffer *)((int)pixel_data + j);
          *(signed char *)((int)target + j) = source_byte->byte;
        }
        for (; swap_count < out_count; swap_count++) {
          extra_byte = (DataBuffer *)(*pixels + swap_count);
          extra_byte->byte = *(signed char *)((int)out->data + swap_count);
        }
        out->count = pixel_count;
        pixels[1] = out_count;
      }
    } else if (decoder->raw_color_type != 2 && decoder->raw_color_type != 6) {
      raw_depth = decoder->raw_bit_depth;
      if (raw_depth != 8) {
        decoder->error = 56;
      } else {
        decoder->error =
            PngImage_ConvertColor((int)out, (DataBuffer *)*pixels, (PngColorState *)&decoder->raw_color_type, decoder,
                                  decoder->width, decoder->height);
        PngDecoder_HasError((Decoder2 *)decoder);
      }
    } else {
      decoder->error = PngImage_ConvertColor((int)out, (DataBuffer *)*pixels, (PngColorState *)&decoder->raw_color_type,
                                             decoder, decoder->width, decoder->height);
      PngDecoder_HasError((Decoder2 *)decoder);
    }
  }
  ByteArray_Destroy((ByteArray *)pixels, 0);
}

void PngDecoder_DecodeArray(PngColorState *decoder, ByteArray *out, DataBuffer *data) {
  int size;
  int is_empty;
  int bytes;

  size = data->size;
  is_empty = ByteArray_IsEmpty(data);
  if (is_empty == 0) {
    bytes = *(int *)&*data;
  } else {
    bytes = 0;
  }
  PngDecoder_Decode(decoder, out, (DataBuffer *)bytes, size);
}

int PngDecoder_DecodeByte(PngDecoder *image, int value) {
  int row;
  short height;
  int column;
  unsigned int pass_width;
  unsigned int pass_height;
  int image_row;
  int rgba_bytes;
  int rgba_offset;
  int next_position;
  int gray_alpha_bytes;
  int gray_alpha_offset;
  int palette_offset;
  unsigned char palette_index;
  int palette_entry;
  int second_key;
  int third_key;
  int wide_rgb_bytes;
  int wide_rgb_offset;
  CurrentRow *row_bytes;
  int byte_position;
  CurrentRow *samples;
  unsigned char red_byte;
  signed char is_transparent;
  unsigned char green_byte;
  int green_key;
  unsigned char blue_byte;
  Pixels *pixel;
  int rgb_bytes;
  int rgb_offset;
  unsigned char red;
  signed char is_rgb_transparent;
  CurrentRow *rgb_samples;
  unsigned char green;
  int rgb_green_key;
  unsigned char blue;
  Pixels *rgb_pixel;
  int gray_offset;
  unsigned char gray;
  int second_gray_key;
  int third_gray_key;
  int pass;
  int plain_rgba_bytes;
  int source_position;
  int target_offset;
  int plain_gray_alpha_bytes;
  int plain_next_position;
  unsigned char plain_palette_index;
  int plain_palette_entry;
  int plain_second_key;
  int plain_third_key;
  unsigned int nibble_number;
  int nibble_index;
  int nibble_entry;
  signed char is_nibble_transparent;
  int nibble_second_key;
  Pixels *nibble_pixel;
  int plain_wide_rgb_bytes;
  CurrentRow *plain_wide_samples;
  int red_sample;
  int green_sample;
  int blue_sample;
  signed char is_wide_transparent;
  int wide_green_key;
  Pixels *wide_pixel;
  int plain_rgb_bytes;
  unsigned char plain_red;
  signed char is_plain_transparent;
  CurrentRow *plain_rgb_samples;
  unsigned char plain_green;
  int plain_green_key;
  unsigned char plain_blue;
  Pixels *plain_rgb_pixel;
  unsigned char plain_gray;
  int plain_second_gray_key;
  int plain_third_gray_key;
  unsigned int bit_number;
  int bit_value;
  short width;
  int next_row;

  row = image->row;
  height = image->height;
  if (row >= height) {
    return 0;
  }
  column = image->column;
  if (column == -1) {
    image->filter_type = value;
    image->row_position = 0;
    image->pixel_byte_count = 0;
    image->column = 0;
  } else {
    switch (image->interlace_method) {
    case 1:
      switch (image->pass) {
      default:
        return 0;
      case 1:
        column *= 8;
        pass_width = (int)(image->width + ((unsigned int)((image->width + 7) >> 31) >> 29) + 7) >> 3;
        pass_height = (int)(height + ((unsigned int)((height + 7) >> 31) >> 29) + 7) >> 3;
        image_row = row * 8;
        break;
      case 2:
        column = column * 8 + 4;
        pass_width = (int)(image->width + ((unsigned int)((image->width + 3) >> 31) >> 29) + 3) >> 3;
        pass_height = (int)(height + ((unsigned int)((height + 7) >> 31) >> 29) + 7) >> 3;
        image_row = row * 8;
        break;
      case 3:
        column *= 4;
        image_row = row * 8 + 4;
        pass_width = (int)(image->width + ((unsigned int)((image->width + 3) >> 31) >> 30) + 3) >> 2;
        pass_height = (int)(height + ((unsigned int)((height + 3) >> 31) >> 29) + 3) >> 3;
        break;
      case 4:
        column = column * 4 + 2;
        image_row = row * 4;
        pass_width = (int)(image->width + ((unsigned int)((image->width + 1) >> 31) >> 30) + 1) >> 2;
        pass_height = (int)(height + ((unsigned int)((height + 3) >> 31) >> 30) + 3) >> 2;
        break;
      case 5:
        column *= 2;
        image_row = row * 4 + 2;
        pass_width = (int)(image->width + ((unsigned int)(image->width + 1) >> 31) + 1) >> 1;
        pass_height = (int)(height + ((unsigned int)((height + 1) >> 31) >> 30) + 1) >> 2;
        break;
      case 6:
        column = column * 2 + 1;
        image_row = row * 2;
        pass_width = (int)(image->width + ((unsigned int)image->width >> 31)) >> 1;
        pass_height = (int)(height + ((unsigned int)(height + 1) >> 31) + 1) >> 1;
        break;
      case 7:
        pass_width = image->width;
        pass_height = (int)(height + ((unsigned int)height >> 31)) >> 1;
        image_row = row * 2 + 1;
        break;
      case 0:
        return 0;
      }
      switch (image->color_type) {
      default:
        break;
      case 0:
        if (image->bit_depth != 8) {
          break;
        }
        *(unsigned char *)((int)image->current_row + image->row_position) = (signed char)(unsigned int)value;
        PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 1,
                                  image->filter_type);
        gray_offset = (image_row * image->width + column) * 4;
        image->output_offset = gray_offset;
        *(signed char *)((int)image->pixels + gray_offset) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 1) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 2) =
            *(signed char *)((int)image->current_row + image->row_position);
        gray = *(signed char *)((int)image->current_row + image->row_position);
        if (gray != image->transparent_red) {
          second_gray_key = image->transparent_green;
          if (gray != second_gray_key) {
            third_gray_key = image->transparent_blue;
            if (gray != third_gray_key) {
            next_step:;
              value = image->output_offset;
              *(unsigned char *)((int)image->pixels + (unsigned int)value + 3) = 255;
              image->column++;
              image->row_position++;
              goto next_step_3;
            }
          }
        }
      next_step_2:;
        value = image->output_offset;
        *(unsigned char *)((int)image->pixels + (unsigned int)value + 3) = 0;
        image->column++;
        image->row_position++;
        break;
      case 2:
        switch (image->bit_depth) {
        case 16:
          *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
              (signed char)(unsigned int)value;
          wide_rgb_bytes = image->pixel_byte_count;
          image->pixel_byte_count = wide_rgb_bytes + 1;
          if (wide_rgb_bytes != 5) {
            break;
          }
          PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 6,
                                    image->filter_type);
          wide_rgb_offset = (image_row * image->width + column) * 4;
          image->output_offset = wide_rgb_offset;
          *(signed char *)((int)image->pixels + wide_rgb_offset) =
              *(signed char *)((int)image->current_row + image->row_position);
          *(signed char *)((int)image->pixels + image->output_offset + 1) =
              *(signed char *)((int)image->current_row + image->row_position + 2);
          *(signed char *)((int)image->pixels + image->output_offset + 2) =
              *(signed char *)((int)image->current_row + image->row_position + 4);
          row_bytes = image->current_row;
          byte_position = image->row_position;
          samples = (CurrentRow *)((int)row_bytes + byte_position);
          image->red_value =
              *(unsigned char *)&samples->green_byte + *(unsigned char *)((int)row_bytes + byte_position) * 256;
          image->green_value = samples->unknown_3 + *(unsigned char *)&samples->blue_byte * 256;
          image->blue_value = samples->unknown_5 + *(unsigned char *)&samples->unknown_4 * 256;
          red_byte = *(signed char *)((int)row_bytes + byte_position);
          is_transparent = red_byte == image->transparent_red;
          if (red_byte == image->transparent_red) {
            green_byte = samples->green_byte;
            green_key = image->transparent_green;
            is_transparent = green_byte == green_key;
            if (green_byte == green_key) {
              blue_byte = samples->blue_byte;
              is_transparent = blue_byte == image->transparent_blue;
            }
          }
          pixel = (Pixels *)((int)image->pixels + image->output_offset);
          if (is_transparent) {
            pixel->unknown_3 = 0;
          } else {
            pixel->unknown_3 = 255;
          }
          image->column++;
          next_position = image->row_position + 6;
          value = (int)&image->row_position;
          *(int *)value = next_position;
          image->pixel_byte_count = 0;
          break;
        case 8:
          *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
              (signed char)(unsigned int)value;
          rgb_bytes = image->pixel_byte_count;
          image->pixel_byte_count = rgb_bytes + 1;
          if (rgb_bytes != 2) {
            break;
          }
          PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 3,
                                    image->filter_type);
          rgb_offset = (image_row * image->width + column) * 4;
          image->output_offset = rgb_offset;
          *(signed char *)((int)image->pixels + rgb_offset) =
              *(signed char *)((int)image->current_row + image->row_position);
          *(signed char *)((int)image->pixels + image->output_offset + 1) =
              *(signed char *)((int)image->current_row + image->row_position + 1);
          *(signed char *)((int)image->pixels + image->output_offset + 2) =
              *(signed char *)((int)image->current_row + image->row_position + 2);
          red = *(signed char *)((int)image->current_row + image->row_position);
          is_rgb_transparent = red == image->transparent_red;
          if (red == image->transparent_red) {
            rgb_samples = (CurrentRow *)((int)image->current_row + image->row_position);
            green = rgb_samples->green_byte;
            rgb_green_key = image->transparent_green;
            is_rgb_transparent = green == rgb_green_key;
            if (green == rgb_green_key) {
              blue = rgb_samples->blue_byte;
              is_rgb_transparent = blue == image->transparent_blue;
            }
          }
          rgb_pixel = (Pixels *)((int)image->pixels + image->output_offset);
          if (is_rgb_transparent) {
            rgb_pixel->unknown_3 = 0;
          } else {
            rgb_pixel->unknown_3 = 255;
          }
          image->column++;
          next_position = image->row_position + 3;
          value = (int)&image->row_position;
          *(int *)value = next_position;
          image->pixel_byte_count = 0;
          break;
        }
        break;
      case 3:
        if (image->bit_depth != 8) {
          break;
        }
        *(unsigned char *)((int)image->current_row + image->row_position) = (signed char)(unsigned int)value;
        PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 1,
                                  image->filter_type);
        palette_offset = (image_row * image->width + column) * 4;
        image->output_offset = palette_offset;
        palette_index = *(signed char *)((int)image->current_row + image->row_position);
        value = image->palette_size;
        if ((unsigned int)value > palette_index) {
          palette_entry = palette_index * 3;
          *(signed char *)((int)image->pixels + palette_offset) = *(signed char *)((int)image->palette + palette_entry);
          *(signed char *)((int)image->pixels + image->output_offset + 1) =
              *(signed char *)((int)image->palette + palette_entry + 1);
          *(signed char *)((int)image->pixels + image->output_offset + 2) =
              *(signed char *)((int)image->palette + palette_entry + 2);
          if (image->transparent_red != palette_index) {
            second_key = image->transparent_green;
            if (second_key != palette_index) {
              third_key = image->transparent_blue;
              if (third_key != palette_index) {
                goto next_step;
              }
            }
          }
          goto next_step_2;
        }
        image->column++;
        image->row_position++;
        break;
      case 4:
        if (image->bit_depth != 8) {
          break;
        }
        *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
            (signed char)(unsigned int)value;
        gray_alpha_bytes = image->pixel_byte_count;
        image->pixel_byte_count = gray_alpha_bytes + 1;
        if (gray_alpha_bytes != 1) {
          break;
        }
        PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 2,
                                  image->filter_type);
        gray_alpha_offset = (image_row * image->width + column) * 4;
        image->output_offset = gray_alpha_offset;
        *(signed char *)((int)image->pixels + gray_alpha_offset) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 1) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 2) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 3) =
            *(signed char *)((int)image->current_row + image->row_position + 1);
        image->column++;
        next_position = image->row_position + 2;
        value = (int)&image->row_position;
        *(int *)value = next_position;
        image->pixel_byte_count = 0;
        break;
      case 6:
        if (image->bit_depth == 8) {
          *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
              (signed char)(unsigned int)value;
          rgba_bytes = image->pixel_byte_count;
          image->pixel_byte_count = rgba_bytes + 1;
          if (rgba_bytes == 3) {
            PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 4,
                                      image->filter_type);
            rgba_offset = (image_row * image->width + column) * 4;
            image->output_offset = rgba_offset;
            *(signed char *)((int)image->pixels + rgba_offset) =
                *(signed char *)((int)image->current_row + image->row_position);
            *(signed char *)((int)image->pixels + image->output_offset + 1) =
                *(signed char *)((int)image->current_row + image->row_position + 1);
            *(signed char *)((int)image->pixels + image->output_offset + 2) =
                *(signed char *)((int)image->current_row + image->row_position + 2);
            *(signed char *)((int)image->pixels + image->output_offset + 3) =
                *(signed char *)((int)image->current_row + image->row_position + 3);
            image->column++;
            next_position = image->row_position + 4;
            value = (int)&image->row_position;
            *(int *)value = next_position;
            image->pixel_byte_count = 0;
          }
        }
      case 1:
      case 5:
        break;
      }
    next_step_3:;
      if (*(unsigned int *)&image->column < pass_width) {
        break;
      }
      image->row++;
      image->column = -1;
      PngDecoder_SwapRowBuffers(image, (Unused *)(unsigned int)value);
      if (*(unsigned int *)&image->row < pass_height) {
        break;
      }
      image->row = 0;
      pass = image->pass;
      image->pass = pass + 1;
      break;
    case 0:
      switch (image->color_type) {
      default:
        break;
      case 0:
        switch (image->bit_depth) {
        case 8:
          *(unsigned char *)((int)image->current_row + column) = (signed char)(unsigned int)value;
          PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 1,
                                    image->filter_type);
          *(signed char *)((int)image->pixels + image->output_offset) =
              *(signed char *)((int)image->current_row + image->column);
          *(signed char *)((int)image->pixels + image->output_offset + 1) =
              *(signed char *)((int)image->current_row + image->column);
          *(signed char *)((int)image->pixels + image->output_offset + 2) =
              *(signed char *)((int)image->current_row + image->column);
          plain_gray = *(signed char *)((int)image->current_row + image->column);
          if (plain_gray != image->transparent_red) {
            plain_second_gray_key = image->transparent_green;
            if (plain_gray != plain_second_gray_key) {
              plain_third_gray_key = image->transparent_blue;
              if (plain_gray != plain_third_gray_key) {
              next_step_4:;
                *(unsigned char *)((int)image->pixels + image->output_offset + 3) = 255;
                image->column++;
                image->output_offset += 4;
                goto next_step_7;
              }
            }
          }
        next_step_5:;
          *(unsigned char *)((int)image->pixels + image->output_offset + 3) = 0;
          image->column++;
          image->output_offset += 4;
          break;
        case 1:
          *(unsigned char *)((int)image->current_row + ((int)(column + ((unsigned int)(column >> 31) >> 29)) >> 3)) =
              (signed char)(unsigned int)value;
          PngImage_UnfilterScanline(image->current_row, image->previous_row,
                                    (int)(image->column + ((unsigned int)(image->column >> 31) >> 29)) >> 3, image->row,
                                    1, image->filter_type);
          bit_number = 0;
          do {
            if (image->column >= image->width) {
              break;
            }
            bit_value =
                ((unsigned int)*(
                     unsigned char *)((int)image->current_row +
                                      ((int)(image->column + ((unsigned int)(image->column >> 31) >> 29)) >> 3)) >>
                     (7 - bit_number) &
                 1) *
                255;
            *(unsigned char *)((int)image->pixels + image->output_offset) = (signed char)bit_value;
            bit_number++;
            *(unsigned char *)((int)image->pixels + image->output_offset + 1) = (signed char)bit_value;
            *(unsigned char *)((int)image->pixels + image->output_offset + 2) = (signed char)bit_value;
            *(unsigned char *)((int)image->pixels + image->output_offset + 3) = 0;
            image->column++;
            image->output_offset += 4;
          } while (bit_number < 8);
          break;
        }
        break;
      case 2:
        switch (image->bit_depth) {
        case 16:
          *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
              (signed char)(unsigned int)value;
          plain_wide_rgb_bytes = image->pixel_byte_count;
          image->pixel_byte_count = plain_wide_rgb_bytes + 1;
          if (plain_wide_rgb_bytes != 5) {
            break;
          }
          PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 6,
                                    image->filter_type);
          *(signed char *)((int)image->pixels + image->output_offset) =
              *(signed char *)((int)image->current_row + image->row_position);
          *(signed char *)((int)image->pixels + image->output_offset + 1) =
              *(signed char *)((int)image->current_row + image->row_position + 2);
          *(signed char *)((int)image->pixels + image->output_offset + 2) =
              *(signed char *)((int)image->current_row + image->row_position + 4);
          plain_wide_samples = (CurrentRow *)((int)image->current_row + image->row_position);
          red_sample = *(unsigned char *)&plain_wide_samples->green_byte +
                       *(unsigned char *)((int)image->current_row + image->row_position) * 256;
          image->red_value = red_sample;
          green_sample = plain_wide_samples->unknown_3 + *(unsigned char *)&plain_wide_samples->blue_byte * 256;
          image->green_value = green_sample;
          blue_sample = plain_wide_samples->unknown_5 + *(unsigned char *)&plain_wide_samples->unknown_4 * 256;
          image->blue_value = blue_sample;
          is_wide_transparent = red_sample == image->transparent_red;
          if (red_sample == image->transparent_red) {
            wide_green_key = image->transparent_green;
            is_wide_transparent = green_sample == wide_green_key && blue_sample == image->transparent_blue;
          }
          wide_pixel = (Pixels *)((int)image->pixels + image->output_offset);
          if (is_wide_transparent) {
            wide_pixel->unknown_3 = 0;
          } else {
            wide_pixel->unknown_3 = 255;
          }
          image->column++;
          image->output_offset += 4;
          plain_next_position = image->row_position + 6;
        next_step_6:;
          image->row_position = plain_next_position;
          image->pixel_byte_count = 0;
          break;
        case 8:
          *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
              (signed char)(unsigned int)value;
          plain_rgb_bytes = image->pixel_byte_count;
          image->pixel_byte_count = plain_rgb_bytes + 1;
          if (plain_rgb_bytes != 2) {
            break;
          }
          PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 3,
                                    image->filter_type);
          *(signed char *)((int)image->pixels + image->output_offset) =
              *(signed char *)((int)image->current_row + image->row_position);
          *(signed char *)((int)image->pixels + image->output_offset + 1) =
              *(signed char *)((int)image->current_row + image->row_position + 1);
          *(signed char *)((int)image->pixels + image->output_offset + 2) =
              *(signed char *)((int)image->current_row + image->row_position + 2);
          plain_red = *(signed char *)((int)image->current_row + image->row_position);
          is_plain_transparent = plain_red == image->transparent_red;
          if (plain_red == image->transparent_red) {
            plain_rgb_samples = (CurrentRow *)((int)image->current_row + image->row_position);
            plain_green = plain_rgb_samples->green_byte;
            plain_green_key = image->transparent_green;
            is_plain_transparent = plain_green == plain_green_key;
            if (plain_green == plain_green_key) {
              plain_blue = plain_rgb_samples->blue_byte;
              is_plain_transparent = plain_blue == image->transparent_blue;
            }
          }
          plain_rgb_pixel = (Pixels *)((int)image->pixels + image->output_offset);
          if (is_plain_transparent) {
            plain_rgb_pixel->unknown_3 = 0;
          } else {
            plain_rgb_pixel->unknown_3 = 255;
          }
          image->column++;
          image->output_offset += 4;
          plain_next_position = image->row_position + 3;
          goto next_step_6;
        }
        break;
      case 3:
        switch (image->bit_depth) {
        case 8:
          *(unsigned char *)((int)image->current_row + column) = (signed char)(unsigned int)value;
          PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 1,
                                    image->filter_type);
          plain_palette_index = *(signed char *)((int)image->current_row + image->column);
          if ((unsigned int)image->palette_size > plain_palette_index) {
            plain_palette_entry = plain_palette_index * 3;
            *(signed char *)((int)image->pixels + image->output_offset) =
                *(signed char *)((int)image->palette + plain_palette_entry);
            *(signed char *)((int)image->pixels + image->output_offset + 1) =
                *(signed char *)((int)image->palette + (plain_palette_entry + 1));
            *(signed char *)((int)image->pixels + image->output_offset + 2) =
                *(signed char *)((int)image->palette + (plain_palette_entry + 2));
            if (image->transparent_red != plain_palette_index) {
              plain_second_key = image->transparent_green;
              if (plain_second_key != plain_palette_index) {
                plain_third_key = image->transparent_blue;
                if (plain_third_key != plain_palette_index) {
                  goto next_step_4;
                }
              }
            }
            goto next_step_5;
          }
          image->column++;
          image->output_offset += 4;
          break;
        case 4:
          *(unsigned char *)((int)image->current_row + ((int)(column + ((unsigned int)column >> 31)) >> 1)) =
              (signed char)(unsigned int)value;
          PngImage_UnfilterScanline(image->current_row, image->previous_row,
                                    (int)(image->column + (*(unsigned int *)&image->column >> 31)) >> 1, image->row, 1,
                                    image->filter_type);
          nibble_number = 0;
          do {
            if (image->column >= image->width) {
              break;
            }
            nibble_index =
                (unsigned int)*(
                    unsigned char *)((int)image->current_row +
                                     ((int)(image->column + (*(unsigned int *)&image->column >> 31)) >> 1)) >>
                    ((1 - nibble_number) << 2) &
                15;
            if ((unsigned int)image->palette_size > (unsigned int)nibble_index) {
              nibble_entry = (unsigned int)nibble_index * 3;
              *(signed char *)((int)image->pixels + image->output_offset) =
                  *(signed char *)((int)image->palette + nibble_entry);
              *(signed char *)((int)image->pixels + image->output_offset + 1) =
                  *(signed char *)((int)image->palette + nibble_entry + 1);
              *(signed char *)((int)image->pixels + image->output_offset + 2) =
                  *(signed char *)((int)image->palette + nibble_entry + 2);
              is_nibble_transparent = image->transparent_red == (unsigned int)nibble_index;
              if (image->transparent_red != (unsigned int)nibble_index) {
                nibble_second_key = image->transparent_green;
                is_nibble_transparent = nibble_second_key == (unsigned int)nibble_index ||
                                        image->transparent_blue == (unsigned int)nibble_index;
              }
              nibble_pixel = (Pixels *)((int)image->pixels + image->output_offset);
              if (!is_nibble_transparent) {
                nibble_pixel->unknown_3 = 255;
              } else {
                nibble_pixel->unknown_3 = 0;
              }
            }
            nibble_number++;
            image->column++;
            image->output_offset += 4;
          } while (nibble_number < 2);
          break;
        }
        break;
      case 4:
        if (image->bit_depth != 8) {
          break;
        }
        *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
            (signed char)(unsigned int)value;
        plain_gray_alpha_bytes = image->pixel_byte_count;
        image->pixel_byte_count = plain_gray_alpha_bytes + 1;
        if (plain_gray_alpha_bytes != 1) {
          break;
        }
        PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 2,
                                  image->filter_type);
        *(signed char *)((int)image->pixels + image->output_offset) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 1) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 2) =
            *(signed char *)((int)image->current_row + image->row_position);
        *(signed char *)((int)image->pixels + image->output_offset + 3) =
            *(signed char *)((int)image->current_row + image->row_position + 1);
        image->output_offset += 4;
        image->column++;
        plain_next_position = image->row_position + 2;
        goto next_step_6;
      case 6:
        if (image->bit_depth == 8) {
          *(unsigned char *)((int)image->current_row + (image->row_position + image->pixel_byte_count)) =
              (signed char)(unsigned int)value;
          plain_rgba_bytes = image->pixel_byte_count;
          image->pixel_byte_count = plain_rgba_bytes + 1;
          if (plain_rgba_bytes == 3) {
            PngImage_UnfilterScanline(image->current_row, image->previous_row, image->column, image->row, 4,
                                      image->filter_type);
            source_position = image->row_position;
            target_offset = image->output_offset;
            *(signed char *)((int)image->pixels + target_offset) =
                *(signed char *)((int)image->current_row + source_position);
            *(signed char *)((int)image->pixels + (target_offset + 1)) =
                *(signed char *)((int)image->current_row + (source_position + 1));
            *(signed char *)((int)image->pixels + (target_offset + 2)) =
                *(signed char *)((int)image->current_row + (source_position + 2));
            *(signed char *)((int)image->pixels + (target_offset + 3)) =
                *(signed char *)((int)image->current_row + (source_position + 3));
            image->output_offset = target_offset + 4;
            image->row_position = source_position + 4;
            image->column++;
            image->pixel_byte_count = 0;
          }
        }
      case 1:
      case 5:
        break;
      }
    next_step_7:;
      width = image->width;
      if (image->column >= width) {
        next_row = image->row;
        image->row = next_row + 1;
        image->column = -1;
        PngDecoder_SwapRowBuffers(image, (Unused *)width);
      }
      break;
    default:
      return 0;
    }
  }
  return 1;
}

// Reads every chunk of a PNG file, unpacks the compressed pixels and undoes the line filters.
void PngDecoder_DecodeData(PngColorState *decoder, ByteArray *out, DataBuffer *data, unsigned int data_size) {
  int compressed[6];
  int range[3];
  signed char *scanlines;
  int position_count;
  int position_index;
  int line[3];
  DataBuffer *sizes;
  int bit_position;
  DataBuffer *pass_widths;
  PassHeights pass_heights;
  PassOffsets pass_offsets;
  int previous_pass_line[4];
  int pass_line[4];
  int chunk_start;
  unsigned int chunk_length;
  unsigned int chunk_end;
  unsigned char first_letter;
  DataBuffer *idat_name;
  unsigned char second_letter;
  unsigned char fourth_letter;
  DataBuffer *chunk_data;
  DataBuffer *new_size;
  DataBuffer *i;
  unsigned char third_letter;
  unsigned char last_letter;
  DataBuffer *plte_name;
  unsigned char plte_third;
  unsigned char plte_fourth;
  unsigned int palette_offset;
  signed char *green_entry;
  signed char *blue_entry;
  signed char *alpha_entry;
  DataBuffer *trns_name;
  unsigned char trns_fourth;
  unsigned int palette_index;
  signed char *palette_alpha;
  unsigned char gray_low;
  DataBuffer *gray_key;
  int key_offset;
  DataBuffer *bkgd_name;
  unsigned char bkgd_third;
  unsigned char bkgd_fourth;
  int background_type;
  unsigned char background_index;
  unsigned char background_low;
  int gray_value;
  DataBuffer *text_name;
  unsigned char text_third;
  unsigned char text_fourth;
  unsigned int text_offset;
  unsigned int text_end;
  int check_crc;
  int reached_end;
  unsigned int bits_per_pixel;
  int bytes_per_pixel;
  DataBuffer *output;
  int row_bytes;
  unsigned int row;
  int data_offset;
  signed char *line_start;
  unsigned char filter_type;
  signed char *row_data;
  int line_width;
  DataBuffer *previous_line;
  unsigned int j;
  int line_offset;
  unsigned char interlaced_filter_type;
  int row_width;
  DataBuffer *previous_row;
  signed char *line_data;
  DataBuffer *current_line;
  int failed;
  unsigned int height;
  int pass;
  int pass_width;
  int filter_byte;
  ByteArray *line_array;
  int error;

  if (data_size == 0 || data == NULL) {
    decoder->error = 48;
  } else {
    PngDecoder_Reset(decoder);
    PngDecoder_ReadHeader(decoder, (PngFileHeader *)data, data_size);
    if (PngDecoder_HasError((Decoder2 *)decoder) != NULL) {
      return;
    }
    chunk_start = 33;
    ByteArray_Create((ByteArray *)compressed);
    compressed[5] = (int)&decoder->palette;
    check_crc = 1;
    reached_end = 0;
    do {
      if ((unsigned int)(chunk_start + 8) >= data_size) {
        error = 30;
      fail:;
        decoder->error = error;
        ByteArray_Destroy((ByteArray *)compressed, 0);
        return;
      }
      chunk_length = (unsigned int)PngImage_ReadBigEndian32((Bytes *)((int)data + chunk_start));
      if (chunk_length > 0x7fffffff) {
        error = 63;
        goto fail;
      }
      chunk_end = chunk_start + chunk_length + 4;
      if (chunk_end >= data_size) {
        error = 35;
        goto fail;
      }
      first_letter = *(signed char *)((int)data + (chunk_start + 4));
      if (first_letter == 73) {
        idat_name = (DataBuffer *)((int)data + (chunk_start + 4));
        second_letter = *(signed char *)&idat_name->gray;
        if (second_letter == 68) {
          if (*(unsigned char *)&idat_name->gray_2 == 65) {
            fourth_letter = *(signed char *)&idat_name->gray_alpha_value;
            if (fourth_letter == 84) {
              chunk_data = (DataBuffer *)(chunk_start + 8);
              ByteArray_GetEnd((ByteArrayPosition *)&position_index, (Array *)compressed, (signed char *)fourth_letter);
              new_size = (DataBuffer *)((int)chunk_data + chunk_length);
              compressed[4] = (int)new_size;
              ByteArray_InsertRange((Result *)range, (ByteArray *)compressed, position_index, position_count, scanlines,
                                    (int)data + (int)chunk_data, (int)new_size + (int)data);
              i = (DataBuffer *)compressed[4];
            next_chunk:;
              if (decoder->ignore_crc == 0 && check_crc != 0) {
                range[2] = (int)PngImage_ReadBigEndian32((Bytes *)((int)data + (unsigned int)i));
                if (range[2] != Crc32_Compute((int)crc_checksum_object,
                                              (DataBuffer *)((int)data + ((unsigned int)i - chunk_length - 4)),
                                              chunk_length + 4)) {
                  error = 57;
                  goto fail;
                }
              }
            } else {
              goto unknown_chunk;
            }
          } else {
          unknown_chunk:;
            if ((first_letter & 32) != 0) {
              i = (DataBuffer *)(chunk_end + 4);
              check_crc = 0;
              goto next_chunk;
            }
            error = 69;
            goto fail;
          }
        } else {
          if (second_letter == 69) {
            third_letter = idat_name->gray_2;
            if (third_letter == 78) {
              last_letter = *(signed char *)&idat_name->gray_alpha_value;
              if (last_letter == 68) {
                i = (DataBuffer *)(chunk_start + 8);
                reached_end = 1;
                goto next_chunk;
              }
            }
          }
          goto unknown_chunk;
        }
      } else {
        if (first_letter == 80) {
          plte_name = (DataBuffer *)((int)data + (chunk_start + 4));
          if (plte_name->gray == 76) {
            plte_third = plte_name->gray_2;
            if (plte_third == 84) {
              plte_fourth = *(signed char *)&plte_name->gray_alpha_value;
              if (plte_fourth == 69) {
                i = (DataBuffer *)(chunk_start + 8);
                ByteArray_SetSize((ByteArray *)compressed[5], chunk_length / 3 * 4);
                if (*(int *)&decoder->palette_size <= 1024) {
                  for (palette_offset = 0; decoder->palette_size > palette_offset; palette_offset += 4) {
                    decoder->palette[palette_offset] = *(signed char *)((int)data + (unsigned int)i);
                    green_entry = &decoder->palette[palette_offset + 1];
                    *green_entry = *(signed char *)((int)data + ((unsigned int)i + 1));
                    blue_entry = &decoder->palette[palette_offset + 2];
                    *blue_entry = *(signed char *)((int)data + ((unsigned int)i + 2));
                    alpha_entry = &decoder->palette[palette_offset + 3];
                    *(unsigned char *)&*alpha_entry = 255;
                    i = (DataBuffer *)((unsigned int)i + 3);
                  }
                  goto next_chunk;
                }
                error = 38;
                goto fail;
              }
            }
          }
          goto unknown_chunk;
        }
        if (first_letter == 116) {
          trns_name = (DataBuffer *)((int)data + (chunk_start + 4));
          if (trns_name->gray == 82) {
            if (*(unsigned char *)&trns_name->gray_2 == 78) {
              trns_fourth = *(signed char *)&trns_name->gray_alpha_value;
              if (trns_fourth == 83) {
                i = (DataBuffer *)(chunk_start + 8);
                if (decoder->color_type == 3) {
                  if (decoder->palette_size >= chunk_length * 4) {
                    palette_index = 0;
                    while (palette_index < chunk_length) {
                      palette_alpha = (signed char *)((int)decoder->palette + (palette_index * 4 + 3));
                      palette_index++;
                      *palette_alpha = *(signed char *)((int)data + (unsigned int)i);
                      i = (DataBuffer *)((unsigned int)i + 1);
                    }
                    goto next_chunk;
                  }
                  error = 39;
                  goto fail;
                }
                if (decoder->color_type == 0) {
                  if (chunk_length == 2) {
                    decoder->key_defined = 1;
                    gray_low = *(signed char *)((int)data + (unsigned int)i + 1);
                    gray_key = (DataBuffer *)(gray_low + *(unsigned char *)((int)data + (unsigned int)i) * 256);
                    decoder->key_blue = gray_key;
                    decoder->key_green = gray_key;
                    decoder->key_red = gray_key;
                  next_step:;
                    i = (DataBuffer *)((unsigned int)i + 2);
                    goto next_chunk;
                  }
                  error = 40;
                  goto fail;
                }
                if (decoder->color_type != 2) {
                  error = 42;
                  goto fail;
                }
                if (chunk_length != 6) {
                  error = 41;
                  goto fail;
                }
                decoder->key_defined = 1;
                decoder->key_red = (DataBuffer *)(*(unsigned char *)((int)data + (unsigned int)i + 1) +
                                                  *(unsigned char *)((int)data + (unsigned int)i) * 256);
                key_offset = chunk_start + 12;
                decoder->key_green = (DataBuffer *)(*(unsigned char *)((int)data + chunk_start + 11) +
                                                    *(unsigned char *)((int)data + (chunk_start + 10)) * 256);
                decoder->key_blue = (DataBuffer *)(*(unsigned char *)((int)data + key_offset + 1) +
                                                   *(unsigned char *)((int)data + key_offset) * 256);
                i = (DataBuffer *)(key_offset + 2);
                goto next_chunk;
              }
            }
            goto unknown_chunk;
          }
          text_name = (DataBuffer *)((int)data + (chunk_start + 4));
          if (text_name->gray == 69) {
            text_third = text_name->gray_2;
            if (text_third == 88) {
              text_fourth = *(signed char *)&text_name->gray_alpha_value;
              if (text_fourth == 116) {
                text_offset = chunk_start + 8;
                if (decoder->read_text_chunks == 0) {
                  i = (DataBuffer *)(text_offset + chunk_length);
                } else {
                  text_end = text_offset + chunk_length;
                  for (; text_offset < text_end && *(unsigned char *)((int)data + text_offset) != 0; text_offset++) {
                  }
                  for (i = (DataBuffer *)(text_offset + 1); (unsigned int)i < text_end;
                       i = (DataBuffer *)((unsigned int)i + 1)) {
                  }
                }
                goto next_chunk;
              }
            }
          }
          goto unknown_chunk;
        }
        if (first_letter == 98) {
          bkgd_name = (DataBuffer *)((int)data + (chunk_start + 4));
          if (bkgd_name->gray == 75) {
            bkgd_third = bkgd_name->gray_2;
            if (bkgd_third == 71) {
              bkgd_fourth = *(signed char *)&bkgd_name->gray_alpha_value;
              if (bkgd_fourth == 68) {
                background_type = decoder->color_type;
                i = (DataBuffer *)(chunk_start + 8);
                if (background_type == 3) {
                  if (chunk_length == 1) {
                    decoder->background_defined = 1;
                    background_index = *(signed char *)((int)data + (unsigned int)i);
                    i = (DataBuffer *)(chunk_start + 9);
                    decoder->background_green = background_index;
                    decoder->background_red = background_index;
                    goto next_chunk;
                  }
                  error = 43;
                  goto fail;
                }
                if (background_type == 0 || background_type == 4) {
                  if (chunk_length == 2) {
                    decoder->background_defined = 1;
                    background_low = *(signed char *)((int)data + (unsigned int)i + 1);
                    gray_value = background_low + *(unsigned char *)((int)data + (unsigned int)i) * 256;
                    decoder->background_blue = gray_value;
                    decoder->background_green = gray_value;
                    decoder->background_red = gray_value;
                    goto next_step;
                  }
                  error = 44;
                  goto fail;
                }
                if (background_type == 2 || background_type == 6) {
                  if (chunk_length != 6) {
                    error = 45;
                    goto fail;
                  }
                  decoder->background_defined = 1;
                  decoder->background_red = *(unsigned char *)((int)data + (unsigned int)i + 1) +
                                            *(unsigned char *)((int)data + (unsigned int)i) * 256;
                  key_offset = chunk_start + 12;
                  decoder->background_green = *(unsigned char *)((int)data + chunk_start + 11) +
                                              *(unsigned char *)((int)data + (chunk_start + 10)) * 256;
                  decoder->background_blue =
                      *(unsigned char *)((int)data + key_offset + 1) + *(unsigned char *)((int)data + key_offset) * 256;
                  i = (DataBuffer *)(key_offset + 2);
                }
                goto next_chunk;
              }
            }
          }
        }
        goto unknown_chunk;
      }
      chunk_start = (unsigned int)i + 4;
    } while (reached_end == 0);
    bits_per_pixel = PngColorMode_GetBitsPerPixel(decoder);
    ByteArray_CreateSized((ByteArray *)&scanlines,
                          decoder->height + (decoder->width * (decoder->height * bits_per_pixel + 7) >> 3));
    position_count = 0;
    position_count = decoder->ignore_adler;
    decoder->error = Zlib_Decompress((DataBuffer *)&scanlines, (ByteArray *)compressed, &position_count);
    if (PngDecoder_HasError((Decoder2 *)decoder) == NULL) {
      bytes_per_pixel = (bits_per_pixel + 7) >> 3;
      output = (DataBuffer *)((decoder->height * decoder->width * bits_per_pixel + 7) >> 3);
      ByteArray_SetSize(out, (int)output);
      if (output != NULL) {
        output = out->data;
      }
      if (decoder->interlace_method == 0) {
        row_bytes = (decoder->width * bits_per_pixel + 7) >> 3;
        if (bits_per_pixel >= 8) {
          row = 0;
          data_offset = 0;
          while (*(unsigned int *)&decoder->height > row) {
            line_start = &scanlines[data_offset];
            filter_type = *line_start;
            row_data = scanlines;
            if (row != 0) {
              line_width = decoder->width;
              line_start = (signed char *)(line_width * (row - 1));
              previous_line = (DataBuffer *)((int)line_start * bytes_per_pixel + (int)output);
            } else {
              previous_line = NULL;
            }
            PngImage_UnfilterLine((int)decoder, (DataBuffer *)(data_offset - row + (int)output),
                                  &row_data[data_offset + 1], (unsigned char *)previous_line, bytes_per_pixel,
                                  filter_type, row_bytes);
            if (PngDecoder_HasError((Decoder2 *)decoder) == NULL) {
              data_offset = data_offset + row_bytes + 1;
              row++;
              continue;
            }
            goto next_step_2;
          }
        } else {
          line_offset = 0;
          ByteArray_CreateSized((ByteArray *)line, (decoder->width * bits_per_pixel + 7) >> 3);
          sizes = NULL;
          for (j = 0; *(unsigned int *)&decoder->height > j; j++) {
            interlaced_filter_type = scanlines[line_offset];
            if (j != 0) {
              row_width = decoder->width;
              previous_row = (DataBuffer *)(row_width * (j - 1) * bytes_per_pixel + (int)output);
            }
            line_data = scanlines;
            current_line = (DataBuffer *)*line;
            if (j == 0) {
              previous_row = NULL;
            }
            PngImage_UnfilterLine((int)decoder, current_line, &line_data[line_offset + 1],
                                  (unsigned char *)previous_row, bytes_per_pixel, interlaced_filter_type, row_bytes);
            failed = (int)PngDecoder_HasError((Decoder2 *)decoder);
            if (failed != 0) {
              break;
            }
            bit_position = failed;
            while (decoder->width * bits_per_pixel > (unsigned int)bit_position) {
              BitStream_SetBitHighFirst((Position9 *)&sizes, output,
                                        BitStream_ReadBitHighFirst(&bit_position, (DataBuffer *)*line));
            }
            line_offset = line_offset + row_bytes + 1;
          }
          line_array = (ByteArray *)line;
          ByteArray_Destroy(line_array, 0);
        }
      } else {
        pass_widths = (DataBuffer *)((unsigned int)(decoder->width + 7) >> 3);
        pass_heights.unknown_0[0] = (unsigned int)(decoder->height + 7) >> 3;
        bit_position = (unsigned int)(decoder->width + 3) >> 3;
        pass_heights.unknown_4 = (unsigned int)(decoder->height + 7) >> 3;
        sizes = (DataBuffer *)((unsigned int)(decoder->width + 3) >> 2);
        pass_heights.unknown_8 = (unsigned int)(decoder->height + 3) >> 3;
        *line = (unsigned int)(decoder->width + 1) >> 2;
        pass_heights.unknown_c = (unsigned int)(decoder->height + 3) >> 2;
        line[1] = (unsigned int)(decoder->width + 1) >> 1;
        pass_heights.unknown_10 = (unsigned int)(decoder->height + 1) >> 2;
        line[2] = *(unsigned int *)&decoder->width >> 1;
        pass_heights.unknown_14 = (unsigned int)(decoder->height + 1) >> 1;
        position_index = decoder->width;
        height = decoder->height;
        pass_offsets.unknown_0 = 0;
        pass_heights.unknown_18 = height >> 1;
        pass = 0;
        do {
          pass_width = *(int *)((int)&pass_widths + pass * 4);
          filter_byte = 0;
          if (pass_width != 0) {
            filter_byte = 1;
          }
          *(int *)((int)&pass_offsets + pass * 4 + 4) =
              pass_heights.unknown_0[pass] * (filter_byte + ((pass_width * bits_per_pixel + 7) >> 3)) +
              *(int *)((int)&pass_offsets + pass * 4);
          pass++;
        } while (pass < 6);
        ByteArray_CreateSized((ByteArray *)previous_pass_line, (decoder->width * bits_per_pixel + 7) >> 3);
        ByteArray_CreateSized((ByteArray *)pass_line, (decoder->width * bits_per_pixel + 7) >> 3);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_0], decoder->width, 0, 0, 8, 8, (unsigned int)pass_widths,
                            pass_heights.unknown_0[0], bits_per_pixel);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_4], decoder->width, 4, 0, 8, 8, bit_position,
                            pass_heights.unknown_4, bits_per_pixel);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_8], decoder->width, 0, 4, 4, 8, (unsigned int)sizes,
                            pass_heights.unknown_8, bits_per_pixel);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_c], decoder->width, 2, 0, 4, 4, *line,
                            pass_heights.unknown_c, bits_per_pixel);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_10], decoder->width, 0, 2, 2, 4, line[1],
                            pass_heights.unknown_10, bits_per_pixel);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_14], decoder->width, 1, 0, 2, 2, line[2],
                            pass_heights.unknown_14, bits_per_pixel);
        PngImage_DecodePass((DataBuffer *)decoder, output, (DataBuffer *)*pass_line, (DataBuffer *)*previous_pass_line,
                            &scanlines[pass_offsets.unknown_18], decoder->width, 0, 1, 1, 2, position_index,
                            pass_heights.unknown_18, bits_per_pixel);
        ByteArray_Destroy((ByteArray *)pass_line, 0);
        line_array = (ByteArray *)previous_pass_line;
        ByteArray_Destroy(line_array, 0);
      }
    }
  next_step_2:;
    ByteArray_Destroy((ByteArray *)&scanlines, 0);
    ByteArray_Destroy((ByteArray *)compressed, 0);
  }
}

DataBuffer *PngDecoder_HasError(Decoder2 *decoder) {
  if (decoder->out != NULL) {
    return (DataBuffer *)1;
  }
  return decoder->out;
}

int PngDecoder_PrepareImage(Decoder *decoder) {
  int row_bytes;
  int width;
  int row_buffers;

  switch (decoder->color_type) {
  default:
  bad_format:;
    if (0) {
      break;
    }
    return 0;
  case 0:
    if (decoder->bit_depth == 4) {
      return 0;
    }
    if (decoder->bit_depth <= 4) {
      if (decoder->bit_depth != 1) {
        return 0;
      }
    } else if (decoder->bit_depth != 8) {
      return 0;
    }
    break;
  case 2:
    if (decoder->bit_depth == 8 || decoder->bit_depth == 16) {
      break;
    }
    return 0;
  case 3:
    if (decoder->bit_depth == 1 || decoder->bit_depth == 2) {
      return 0;
    }
    if (decoder->bit_depth == 4 || decoder->bit_depth == 8) {
      break;
    }
    return 0;
  case 4:
    if (decoder->bit_depth == 8) {
      break;
    }
    return 0;
  case 6:
    if (decoder->bit_depth == 8) {
      break;
    }
    return 0;
  case 1:
  case 5:
    goto bad_format;
  }
  decoder->image_width = AT(short, decoder, 40);
  decoder->image_height = decoder->height;
  if (decoder->unknown_60 == 1 && decoder->pixels != 0) {
    operator_delete_array(decoder->pixels);
    decoder->pixels = 0;
  }
  decoder->pixels = (int)operator_new_array(decoder->image_width * decoder->image_height * 4);
  decoder->unknown_68 = -1;
  decoder->unknown_6c = 0;
  decoder->unknown_64 = 0;
  decoder->unknown_74 = 0;
  decoder->unknown_70 = 1;
  decoder->unknown_78 = 0;
  decoder->unknown_90 = 1;
  decoder->unknown_8c = 0;
  if (decoder->row_buffers != 0) {
    operator_delete_array(decoder->row_buffers);
    decoder->row_buffers = 0;
  }
  if (*(unsigned int *)&decoder->color_type <= 6) {
    row_bytes = 0;
    switch (decoder->color_type) {
    case 0:
      switch (decoder->bit_depth) {
      default:
        row_bytes = 0;
        break;
      case 8:
        row_bytes = decoder->width;
        break;
      case 1:
        row_bytes = (unsigned int)(decoder->width + 7) >> 3;
        break;
      case 2:
        row_bytes = (unsigned int)(decoder->width + 3) >> 2;
        break;
      case 4:
        row_bytes = (unsigned int)(decoder->width + 1) >> 1;
        break;
      case 16:
        row_bytes = decoder->width * 2;
        break;
      }
      break;
    case 2:
      if (decoder->bit_depth == 8) {
        row_bytes = decoder->width * 3;
      } else {
        row_bytes = 0;
        if (decoder->bit_depth == 16) {
          width = decoder->width;
          row_bytes = 6 * width;
        }
      }
      break;
    case 3:
      switch (decoder->bit_depth) {
      default:
        row_bytes = 0;
        break;
      case 8:
        row_bytes = decoder->width;
        break;
      case 1:
        row_bytes = (unsigned int)(decoder->width + 7) >> 3;
        break;
      case 2:
        row_bytes = (unsigned int)(decoder->width + 3) >> 2;
        break;
      case 4:
        row_bytes = (unsigned int)(decoder->width + 1) >> 1;
        break;
      }
      break;
    case 4:
      switch (decoder->bit_depth) {
      default:
        row_bytes = 0;
        break;
      case 8:
        row_bytes = decoder->width * 2;
        break;
      case 16:
        row_bytes = decoder->width * 4;
        break;
      }
      break;
    case 6:
      switch (decoder->bit_depth) {
      case 16:
        row_bytes = decoder->width * 8;
      row_size_done:;
        break;
      default:
        row_bytes = 0;
        goto row_size_done;
      case 8:
        row_bytes = decoder->width * 4;
        break;
      }
    case 1:
    case 5:
      break;
    }
  } else {
    row_bytes = 0;
  }
  row_buffers = (int)operator_new_array(row_bytes * 2);
  decoder->row_buffers = row_buffers;
  decoder->current_row = row_buffers;
  decoder->previous_row = row_buffers + row_bytes;
  return 1;
}

void PngDecoder_ReadHeader(PngColorState *decoder, PngFileHeader *header, unsigned int data_size) {
  unsigned char second_byte;
  unsigned char third_byte;
  unsigned char fourth_byte;
  unsigned char fifth_byte;
  unsigned char sixth_byte;
  unsigned char seventh_byte;
  unsigned char type_second;
  unsigned char type_third;
  unsigned char type_fourth;
  signed char *stored_checksum;

  if (data_size < 29) {
    decoder->error = 27;
  } else {
    if (header->unknown_0 == 137) {
      second_byte = header->second_byte;
      if (second_byte == 80) {
        third_byte = header->third_byte;
        if (third_byte == 78) {
          fourth_byte = header->fourth_byte;
          if (fourth_byte == 71) {
            fifth_byte = header->fifth_byte;
            if (fifth_byte == 13) {
              sixth_byte = header->sixth_byte;
              if (sixth_byte == 10) {
                seventh_byte = header->seventh_byte;
                if (seventh_byte == 26 && header->unknown_7 == 10) {
                  if (header->chunk_type == 73) {
                    type_second = header->type_second;
                    if (type_second == 72) {
                      type_third = header->type_third;
                      if (type_third == 68) {
                        type_fourth = header->type_fourth;
                        if (type_fourth == 82) {
                          decoder->width = (int)PngImage_ReadBigEndian32((Bytes *)((int)header + 16));
                          decoder->height = (int)PngImage_ReadBigEndian32((Bytes *)((int)header + 20));
                          decoder->bit_depth = header->bit_depth;
                          decoder->color_type = header->color_type;
                          decoder->compression_method = header->compression_method;
                          decoder->filter_method = header->filter_method;
                          *(signed char *)&decoder->interlace_method = header->interlace_method;
                          if (decoder->ignore_crc == 0) {
                            stored_checksum = PngImage_ReadBigEndian32((Bytes *)((int)header + 29));
                            if ((int)stored_checksum !=
                                Crc32_Compute((int)crc_checksum_object, (DataBuffer *)&header->chunk_type, 17)) {
                              decoder->error = 57;
                            } else {
                              goto check_fields;
                            }
                          } else {
                          check_fields:;
                            if (*(unsigned char *)&decoder->compression_method != 0) {
                              decoder->error = 32;
                            } else if (*(unsigned char *)&decoder->filter_method != 0) {
                              decoder->error = 33;
                            } else if (decoder->interlace_method > 1) {
                              decoder->error = 34;
                            } else {
                              decoder->error = PngColorMode_CheckDepth(decoder->color_type, decoder->bit_depth);
                            }
                          }
                          goto done;
                        }
                      }
                    }
                  }
                  decoder->error = 29;
                  goto done;
                }
              }
            }
          }
        }
      }
    }
    decoder->error = 28;
  }
done:;
}

void PngDecoder_Reset(PngColorState *decoder) {
  decoder->error = 0;
  decoder->key_defined = 0;
  decoder->background_defined = 0;
  ByteArray_Clear((DataBuffer *)&decoder->palette, NULL);
}

PngColorMode *PngColorMode_Create(PngColorMode *mode) {
  if (mode == NULL) {
    mode = (PngColorMode *)operator_new(40);
    if (mode == NULL) {
      mode = NULL;
      return mode;
    }
  }
  ByteArray_Create(&mode->byte_array);
  mode->byte_array.out = NULL;
  mode->unknown_0 = 6;
  mode->unknown_4 = 8;
  return mode;
}

int PngColorMode_CheckDepth(unsigned int color_type, int bit_depth) {
  switch (color_type) {
  default:
    return 31;
  case 0:
    switch (bit_depth) {
    default:
      return 37;
    case 1:
    case 2:
    case 4:
    case 8:
    case 16:
      break;
    }
    break;
  case 2:
    if (bit_depth == 8) {
      break;
    }
    if (bit_depth == 16) {
      break;
    }
    return 37;
  case 3:
    switch (bit_depth) {
    default:
      return 37;
    case 1:
    case 2:
    case 4:
    case 8:
      break;
    }
    break;
  case 4:
    if (bit_depth == 8) {
      break;
    }
    if (bit_depth == 16) {
      break;
    }
    return 37;
  case 6:
    if (bit_depth == 8) {
      break;
    }
    if (bit_depth == 16) {
      break;
    }
    return 37;
  case 1:
  case 5:
    return 31;
  }
  return 0;
}

void PngColorMode_Copy(Target11 *target, ImageSource *source) {
  DataBuffer *source_depth;
  DataBuffer *target_palette;
  SourcePalette *source_palette;
  signed char *palette_data;
  int i;
  signed char value;
  int key_red;
  int key_green;
  int key_blue;

  source_depth = (DataBuffer *)source->source_depth;
  target->unknown_44 = source->chars;
  target->out = source_depth;
  target_palette = (DataBuffer *)((int)target + 76);
  source_palette = (SourcePalette *)&source->source_palette;
  ByteArray_Clear(target_palette, source_depth);
  if (ByteArray_MakeRoom((ByteArray *)target_palette, source->unknown_c) != 0) {
    target->unknown_50 = source->unknown_c;
    palette_data = source_palette->palette_data;
    for (i = 0; target->unknown_50 > i; i++) {
      value = palette_data[i];
      *(signed char *)(*(int *)&*target_palette + i) = value;
    }
  }
  key_red = source->key_red;
  key_green = source->key_green;
  key_blue = source->key_blue;
  target->unknown_5c = source->unknown_18;
  target->key_red = key_red;
  target->key_green = key_green;
  target->key_blue = key_blue;
}

int PngColorMode_Equals(PngColorState *mode, PngColorState *other) {
  int depth;
  int other_depth;

  if (mode->color_type == other->color_type) {
    depth = mode->bit_depth;
    other_depth = other->bit_depth;
    if (depth == other_depth) {
      return 1;
    }
  }
  return 0;
}

int PngColorMode_GetBitsPerPixel(PngColorState *mode) {
  int depth;

  depth = mode->bit_depth;
  return PngColorMode_GetChannelCount(mode->color_type, depth, depth) * depth;
}

int PngColorMode_GetChannelCount(unsigned int color_type, int unused, int unused_depth) {
  switch (color_type) {
  default:
    break;
  case 2:
    return 3;
  case 0:
  case 3:
    return 1;
  case 4:
    return 2;
  case 6:
    return 4;
  case 1:
  case 5:
    break;
  }
  return 0;
}

int PngColorMode_HasAlphaChannel(PngColorState *mode) { return (*(unsigned int *)&*mode >> 2) & 1; }

int PngColorMode_IsGray(PngColorState *mode, int unused_value, int unused_flag) {
  if (mode->color_type != 0 && mode->color_type != 4) {
    return 0;
  }
  return 1;
}

int Crc32_Compute(int checksum, DataBuffer *data, int size) { return ~Crc32_Update(checksum, data, -1, size); }

void PngHeader_Parse(PngHeader *header, PngBytes *data) {
  header->width = ReadBigEndian32((Bytes2 *)data);
  header->height = ReadBigEndian32((Bytes2 *)&data->height_bytes);
  header->bit_depth = data->bit_depth;
  header->color_type = data->color_type;
  header->compression = data->compression;
  header->filter_method = data->filter_method;
  header->interlace = data->interlace;
}

PngDecoder *PngInfo_Create(PngDecoder *info) {
  if (info == NULL) {
    info = (PngDecoder *)operator_new(68);
    if (info == NULL) {
      info = NULL;
      return info;
    }
  }
  ByteArray_Create((ByteArray *)((int)info + 8));
  info->unknown_0 = 6;
  info->unknown_18 = 0;
  info->unknown_4 = 8;
  info->color_type = 0;
  return info;
}

int PngPalette_Load(PngPalette *palette, unsigned int length, PngBytes *data) {
  signed char *colors;
  unsigned int i;
  signed char value;

  if (length % 3 != 0) {
    return 0;
  }
  if (palette->colors != NULL) {
    operator_delete_array((int)palette->colors);
    palette->color_count = 0;
    palette->colors = NULL;
  }
  if (length != 0) {
    colors = (signed char *)operator_new_array(length);
    palette->colors = colors;
    if (colors != NULL) {
      palette->color_count = length / 3;
      for (i = 0; i < length; i++) {
        value = *(signed char *)((int)data + i);
        palette->colors[i] = value;
      }
    }
  }
  return 1;
}

int PngTransparency_Parse(int *values, unsigned int length, PngBytes *data, int color_type) {
  unsigned int index;

  switch ((unsigned int)color_type) {
  case 3:
    index = 0;
    do {
      if (index >= length) {
        break;
      }
      values[index] = *(unsigned char *)((int)data + index);
      index++;
    } while (index < 3);
    break;
  case 0:
    if (length < 2) {
      return 0;
    }
    *values = data->unknown_1 + data->unknown_0 * 256;
    break;
  case 2:
    if (length < 6) {
      return 0;
    }
    *values = data->unknown_1 + data->unknown_0 * 256;
    values[2] = data->unknown_3 + data->unknown_2 * 256;
    values[3] = data->unknown_5 + data->height_bytes * 256;
    break;
  default:
    return 0;
  }
  return 1;
}
