// The inner loops that fill triangles, one for each mix of texture, shading and blending.

#include "bioshock.h"

int Triangle_ContainsPoint(int x, int z, int x0, int z0, int x1, int z1, int x2, int z2) {
  int corners[9];
  int current;
  int current_z;
  int previous;
  int previous_z;
  int edge_end_z;
  int previous_x;
  int current_x;
  int height;
  int cross_x;
  int is_inside;

  ((void (*)())Array_Construct)((int)corners, (int)&corners[9], 12, (int)Vec3_Create);
  corners[5] = z1;
  corners[6] = x2;
  corners[3] = x1;
  corners[8] = z2;
  *corners = x0;
  corners[2] = z0;
  current = 0;
  previous = 2;
  is_inside = 0;
  do {
    current_z = *(int *)((int)corners + current * 12 + 8);
    if (current_z <= z) {
      previous_z = *(int *)((int)corners + previous * 12 + 8);
      if (z < previous_z) {
      test_crossing:;
        edge_end_z = *(int *)((int)corners + previous * 12 + 8);
        if (edge_end_z == current_z) {
          cross_x = 0x10000;
        } else {
          previous_x = *(int *)((int)corners + previous * 12);
          current_x = *(int *)((int)corners + current * 12);
          height = edge_end_z - current_z;
          if (height < 4096) {
            height = 4096;
          }
          cross_x = (((previous_x - current_x) >> 6) * ((z - current_z) >> 6) >> 10) * 1024 / (height >> 12);
        }
        if (cross_x + *(int *)((int)corners + current * 12) > x) {
          is_inside = 1 - is_inside;
        }
        goto next_edge;
      }
    }
    if (*(int *)((int)corners + previous * 12 + 8) <= z && z < current_z) {
      goto test_crossing;
    }
  next_edge:;
    previous = current;
    current++;
  } while (current < 3);
  ((void (*)())Array_Destruct)((int)&corners[6], (int)corners - 12, -12, (int)PointSlot_Destroy);
  return is_inside;
}

void Triangle_FillAlphaDepth(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Texture26 *texture,
                             unsigned short *screen, int unused_value, unsigned short *depth_buffer,
                             SoftwareRenderer *renderer) {
  int pitch;
  short *pixels;
  signed char *alpha_map;
  int left_x_step;
  int left_x;
  int row_offset;
  int span;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int left_u_step;
  int left_v_step;
  int left_w_step;
  int left_depth_step;
  int left_u;
  int rows;
  int left_v;
  int left_w;
  int left_depth;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  int start;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_span;
  int count;
  int u;
  int w;
  int v;
  int texel_index;
  int depth;
  unsigned char alpha;
  unsigned int inverse_alpha;
  unsigned short texel;
  int alpha_bits;
  int inverse_bits;

  pitch = (int)renderer->width;
  pixels = texture->pixels;
  alpha_map = texture->alpha_map;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = steps->depth_dx;
  u_step = steps->u_step_2;
  v_step = steps->v_step_2;
  w_step = steps->w_step;
  left_u_step = left_edge->u_row_step;
  left_v_step = left_edge->v_row_step;
  left_w_step = left_edge->left_inv_w_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u_over_w;
  rows = left_edge->unknown_c - 1;
  left_v = left_edge->left_v_over_w;
  left_w = left_edge->left_inv_w;
  left_depth = left_edge->left_depth;
  u_shift = texture->u_shift;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows == -1) {
    return;
  }
  do {
    start = row_offset + (left_x >> 16);
    pixel = &screen[start];
    depth_pixel = &depth_buffer[start];
    next_span = span + (right_x_step - left_x_step);
    count = ((span + 65535) >> 16) - 1;
    u = left_u;
    w = left_w;
    v = left_v;
    depth = left_depth;
    for (; count != -1; count--) {
      texel_index = ((v / w * 0x10000 >> u_shift) & u_mask) + ((short)(u / w) >> v_shift & v_mask);
      if (*depth_pixel > depth) {
        alpha = alpha_map[texel_index];
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          texel = pixels[texel_index];
          alpha_bits = (unsigned int)alpha >> 3;
          inverse_bits = inverse_alpha >> 3;
          *(short *)&*pixel =
              (short)(((unsigned int)*pixel >> 11) * inverse_bits + alpha_bits * ((unsigned int)texel >> 11) >>
                      5 << 11) |
              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          ((unsigned int)alpha >> 2) * ((unsigned int)(texel * 0x200000) >> 26) >>
                      6 << 5) |
              (short)((unsigned int)((*pixel & 31) * inverse_bits + alpha_bits * (texel & 31)) >> 5);
        }
        *(short *)&*depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pixel = &depth_pixel[1];
      v += v_step;
      w += w_step;
      depth += depth_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_w += left_w_step;
    left_depth += left_depth_step;
    rows--;
    span = next_span;
  } while (rows != -1);
}

void Triangle_FillBlended(int steps, LeftEdge *left_edge, RightEdge *right_edge, unsigned short *screen,
                          int unused_value, int unused_value_2, SoftwareRenderer *renderer) {
  int pitch;
  int rows;
  int left_x_step;
  int left_x;
  int row_offset;
  int right_x_step;
  int span;
  int red;
  int green;
  int blue;
  int alpha_fixed;
  unsigned short *pixel;
  int count;
  unsigned int alpha;
  int alpha_bits;
  unsigned int inverse_alpha;
  int inverse_bits;

  pitch = (int)renderer->width;
  rows = left_edge->unknown_c - 1;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  right_x_step = right_edge->right_x_step;
  span = right_edge->unknown_0 - left_x;
  red = left_edge->left_red;
  green = left_edge->left_green;
  blue = left_edge->left_blue;
  alpha_fixed = left_edge->alpha_value;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    count = ((span + 65535) >> 16) - 1;
    span += right_x_step - left_x_step;
    alpha = (alpha_fixed + 32767) >> 16;
    alpha_bits = alpha >> 3;
    inverse_alpha = 255 - alpha;
    inverse_bits = inverse_alpha >> 3;
    for (; count != -1; count--) {
      if (alpha != 0) {
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * inverse_bits +
                        alpha_bits * ((unsigned int)((red + 32767) << 8) >> 27) >>
                    5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        (alpha >> 2) * ((unsigned int)((green + 32767) << 8) >> 26) >>
                    6 << 5) |
            (short)((*pixel & 31) * inverse_bits + alpha_bits * ((unsigned int)((blue + 32767) << 8) >> 27) >> 5);
      }
      pixel = &pixel[1];
    }
    left_x += left_x_step;
    row_offset += pitch;
    rows--;
  } while (rows != -1);
}

void Triangle_FillGradient(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, short *screen, int unused_value,
                           int unused_value_2, SoftwareRenderer *renderer) {
  int pitch;
  int left_x_step;
  int left_x;
  int row_offset;
  int right_x_step;
  int span;
  int red_step;
  int green_step;
  int blue_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int *left_red_start;
  int left_red;
  LeftStart *left_start;
  int left_green;
  int left_blue;
  int rows;
  short *pixel;
  int count;
  int red;
  int green;
  int blue;

  pitch = (int)renderer->width;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  right_x_step = right_edge->right_x_step;
  span = right_edge->unknown_0 - left_x;
  red_step = steps->red_dx;
  green_step = steps->green_dx;
  blue_step = steps->blue_dx;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_red_start = &left_edge->left_red;
  left_red = *left_red_start;
  left_start = (LeftStart *)&left_red_start[2];
  left_green = left_start->left_green;
  left_blue = left_start->left_blue;
  rows = left_edge->unknown_c - 1;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    count = ((span + 65535) >> 16) - 1;
    span += right_x_step - left_x_step;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; count != -1; count--) {
      *pixel = (short)((unsigned int)((red + 32767) << 8) >> 27 << 11) |
               (short)((unsigned int)((green + 32767) << 8) >> 26 << 5) |
               (short)((unsigned int)((blue + 32767) << 8) >> 27);
      red += red_step;
      green += green_step;
      blue += blue_step;
      pixel = &pixel[1];
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    rows--;
  } while (rows != -1);
}

void Triangle_FillKeyed(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture,
                        unsigned short *screen, State4 *state, int unused_value, SoftwareRenderer *renderer) {
  int pitch;
  int rows;
  short *pixels;
  int left_x_step;
  int left_x;
  int row_offset;
  int right_x_step;
  int span;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  LeftStart *left_start;
  int left_u;
  int left_v;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  unsigned short transparent_colour;
  unsigned short *pixel;
  int count;
  int u;
  int v;
  unsigned short texel;

  pitch = (int)renderer->width;
  rows = left_edge->unknown_c - 1;
  pixels = (short *)texture->texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  right_x_step = right_edge->right_x_step;
  span = right_edge->unknown_0 - left_x;
  u_step = steps->u_step;
  v_step = steps->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_start = (LeftStart *)&left_edge->left_u;
  left_u = left_start->left_green;
  left_v = left_start->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  transparent_colour = state->transparent_colour;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    count = ((span + 65535) >> 16) - 1;
    span += right_x_step - left_x_step;
    u = left_u;
    v = left_v;
    for (; count != -1; count--) {
      texel = pixels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
      if (texel != transparent_colour) {
        *pixel = texel;
      }
      pixel = &pixel[1];
      u += u_step;
      v += v_step;
    }
    rows--;
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
  } while (rows != -1);
}

void Triangle_FillKeyedDepth(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture, Screen *screen,
                             State3 *state, DepthBuffer *depth_buffer, SoftwareRenderer *renderer) {
  int pitch;
  TextureData *texture_data;
  int left_x_step;
  int span;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_depth_step;
  int *left_depth_start;
  LeftStart *left_start;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short transparent_colour;
  int left_x;
  int row_offset;
  int left_u;
  int left_v;
  int left_depth;
  int rows;
  int start;
  int next_span;
  int count;
  int pixel_address;
  int u;
  int depth_address;
  int v;
  int remaining;
  int depth;
  unsigned int depth_value;
  int scale;
  unsigned short texel;

  pitch = (int)renderer->width;
  texture_data = (TextureData *)texture->texels;
  left_x_step = left_edge->left_x_step;
  span = right_edge->unknown_0 - left_edge->left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = steps->depth_dx;
  u_step = steps->u_step_2;
  v_step = steps->v_step_2;
  left_u_step = left_edge->u_row_step;
  left_v_step = left_edge->v_row_step;
  left_depth_step = left_edge->left_depth_step;
  left_depth_start = &left_edge->left_depth;
  left_start = (LeftStart *)&left_depth_start[4];
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  transparent_colour = state->transparent_colour;
  left_x = left_edge->left_x - left_x_step;
  row_offset = left_edge->unknown_8 * pitch - pitch;
  left_u = left_start->left_green - left_u_step;
  left_v = left_start->left_blue - left_v_step;
  left_depth = *left_depth_start - left_depth_step;
  rows = left_edge->unknown_c - 1;
  if (rows == -1) {
    return;
  }
  do {
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_depth += left_depth_step;
    start = row_offset + (left_x >> 16);
    next_span = span + (right_x_step - left_x_step);
    count = (span + 65535) >> 16;
    if (count != 0) {
      pixel_address = (int)screen + start * 2 + -2;
      u = left_u - u_step;
      depth_address = (int)depth_buffer + start * 2 + -2;
      v = left_v - v_step;
      remaining = count - 1;
      depth = left_depth - depth_step;
      do {
        u += u_step;
        v += v_step;
        depth_value = (unsigned int)((depth >> 16) * 0x10000) >> 16;
        depth += depth_step;
        depth_address += 2;
        pixel_address += 2;
        if (*(unsigned short *)depth_address < depth_value) {
          scale = *(int *)(reciprocal_table + depth_value * 4) >> 8;
          texel = *(short *)((int)texture_data + *(unsigned char *)((int)texture_data +
                                                                    (((v * scale >> 7 >> u_shift) & u_mask) +
                                                                     ((u * scale >> 23 >> v_shift) & v_mask)) +
                                                                    512) *
                                                     2);
          if (texel != transparent_colour) {
            *(unsigned short *)pixel_address = texel;
            *(short *)depth_address = depth_value;
          }
        }
        remaining--;
      } while (remaining != -1);
    }
    rows--;
    span = next_span;
  } while (rows != -1);
}

void Triangle_FillLitAlpha(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Texture21 *texture,
                           unsigned short *screen, int unused_value, int unused_value_2, SoftwareRenderer *renderer) {
  int pitch;
  short *pixels;
  unsigned char *alpha_map;
  int left_x_step;
  int left_x;
  int row_offset;
  int span;
  int right_x_step;
  int u_step;
  int v_step;
  int w_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u_step;
  int left_v_step;
  int left_w_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int left_u;
  int rows;
  int left_v;
  int left_w;
  int left_red;
  int left_green;
  int left_blue;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short *pixel;
  int next_span;
  int count;
  int u;
  int w;
  int v;
  int blue;
  int texel_index;
  int red;
  unsigned short texel;
  int green;
  int texel_blue;
  int texel_red;
  unsigned int inverse_alpha;
  int inverse_bits;
  int texel_green;

  pitch = (int)renderer->width;
  pixels = texture->pixels;
  alpha_map = texture->alpha_map;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  u_step = steps->u_step_2;
  v_step = steps->v_step_2;
  w_step = steps->w_step;
  red_step = steps->red_dx;
  green_step = steps->green_dx;
  blue_step = steps->blue_dx;
  left_u_step = left_edge->u_row_step;
  left_v_step = left_edge->v_row_step;
  left_w_step = left_edge->left_inv_w_step;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_u = left_edge->left_u_over_w;
  rows = left_edge->unknown_c - 1;
  left_v = left_edge->left_v_over_w;
  left_w = left_edge->left_inv_w;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  left_blue = left_edge->left_blue;
  u_shift = texture->u_shift;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    next_span = span + (right_x_step - left_x_step);
    count = ((span + 65535) >> 16) - 1;
    u = left_u;
    w = left_w;
    v = left_v;
    blue = left_blue;
    red = left_red;
    green = left_green;
    for (; count != -1; count--) {
      texel_index = ((v / w * 0x10000 >> u_shift) & u_mask) + ((short)(u / w) >> v_shift & v_mask);
      texel = pixels[texel_index];
      texel_blue = ((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
      texel_red = ((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
      inverse_alpha = 255 - alpha_map[texel_index];
      inverse_bits = inverse_alpha >> 3;
      texel_green = ((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
      *(short *)&*pixel =
          (short)(((unsigned int)*pixel >> 11) * inverse_bits + (texel_red * 32 - texel_red) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (texel_green * 64 - texel_green) >>
                  6 << 5) |
          (short)((unsigned int)((*pixel & 31) * inverse_bits + (texel_blue * 32 - texel_blue)) >> 5);
      u += u_step;
      v += v_step;
      w += w_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      pixel = &pixel[1];
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_w += left_w_step;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    rows--;
    span = next_span;
  } while (rows != -1);
}

// Fills a triangle with a see-through, shaded texture, hidden behind nearer things.
void Triangle_FillLitAlphaDepth(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Texture24 *texture,
                                unsigned short *screen, int unused_value, unsigned short *depth_buffer,
                                SoftwareRenderer *renderer) {
  int pitch;
  short *pixels;
  signed char *alpha_map;
  int left_x_step;
  int left_x;
  int row_offset;
  int span;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u_step;
  int left_v_step;
  int left_w_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int left_depth_step;
  int left_u;
  int left_v;
  int rows;
  int left_w;
  int left_red;
  int left_green;
  int left_blue;
  int left_depth;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  int start;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int count;
  int w;
  int u;
  int v;
  int texel_index;
  int depth;
  int red;
  int green;
  int blue;
  unsigned short texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_bits;
  int inverse_bits;

  pitch = (int)renderer->width;
  pixels = texture->pixels;
  alpha_map = texture->alpha_map;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = steps->depth_dx;
  u_step = steps->u_step_2;
  v_step = steps->v_step_2;
  w_step = steps->w_step;
  red_step = steps->red_dx;
  green_step = steps->green_dx;
  blue_step = steps->blue_dx;
  left_u_step = left_edge->u_row_step;
  left_v_step = left_edge->v_row_step;
  left_w_step = left_edge->left_inv_w_step;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u_over_w;
  left_v = left_edge->left_v_over_w;
  rows = left_edge->unknown_c - 1;
  left_w = left_edge->left_inv_w;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  left_blue = left_edge->left_blue;
  left_depth = left_edge->left_depth;
  u_shift = texture->u_shift;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows == -1) {
    return;
  }
  do {
    start = row_offset + (left_x >> 16);
    pixel = &screen[start];
    depth_pixel = &depth_buffer[start];
    count = ((span + 65535) >> 16) - 1;
    span += right_x_step - left_x_step;
    w = left_w;
    u = left_u;
    v = left_v;
    depth = left_depth;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; count != -1; count--) {
      texel_index = ((v / w * 0x10000 >> u_shift) & u_mask) + ((short)(u / w) >> v_shift & v_mask);
      if (*depth_pixel > depth) {
        texel = pixels[texel_index];
        alpha = alpha_map[texel_index];
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          alpha_bits = (unsigned int)alpha >> 3;
          inverse_bits = inverse_alpha >> 3;
          *(short *)&*pixel =
              (short)(((unsigned int)*pixel >> 11) * inverse_bits +
                          alpha_bits *
                              (((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5) >>
                      5 << 11) |
              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          ((unsigned int)alpha >> 2) * (((unsigned int)((green + 32767) << 8) >> 26) *
                                                            ((unsigned int)(texel * 0x200000) >> 26) >>
                                                        6) >>
                      6 << 5) |
              (short)((*pixel & 31) * inverse_bits +
                          alpha_bits * (((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5) >>
                      5);
        }
        *(short *)&*depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pixel = &depth_pixel[1];
      v += v_step;
      w += w_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      depth += depth_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_w += left_w_step;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    left_depth += left_depth_step;
    rows--;
  } while (rows != -1);
}

void Triangle_FillTinted(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture, short *screen,
                         int unused_value, int unused_value_2, SoftwareRenderer *renderer) {
  int pitch;
  short *pixels;
  int left_x_step;
  int left_x;
  int row_offset;
  int right_x_step;
  int span;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int red;
  int left_u;
  int left_v;
  int green;
  int blue;
  int v_shift;
  int u_shift;
  int rows;
  int v_mask;
  int u_mask;
  short *pixel;
  int count;
  int v;
  int u;
  unsigned short texel;

  pitch = (int)renderer->width;
  pixels = (short *)texture->texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  right_x_step = right_edge->right_x_step;
  span = right_edge->unknown_0 - left_x;
  u_step = steps->u_step;
  v_step = steps->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  red = left_edge->left_red;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  green = left_edge->left_green;
  blue = left_edge->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  rows = left_edge->unknown_c - 1;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    count = ((span + 65535) >> 16) - 1;
    span += right_x_step - left_x_step;
    v = left_v;
    u = left_u;
    for (; count != -1; count--) {
      texel = pixels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
      *pixel =
          (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
          (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
          (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
      u += u_step;
      v += v_step;
      pixel = &pixel[1];
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    rows--;
  } while (rows != -1);
}

void Triangle_FillTintedAlpha(Steps *steps, LeftEdge *left_edge, RightEdge *right_edge, Texture6 *texture,
                              unsigned short *screen, int unused_value, int unused_value_2,
                              SoftwareRenderer *renderer) {
  int pitch;
  short *pixels;
  signed char *alpha_map;
  int left_x_step;
  int left_x;
  int row_offset;
  int span;
  int right_x_step;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_u;
  int left_v;
  int red;
  int green;
  int blue;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int rows;
  unsigned short *pixel;
  int next_span;
  int count;
  int v;
  int u;
  int texel_index;
  unsigned short texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_bits;
  int inverse_bits;

  pitch = (int)renderer->width;
  pixels = texture->pixels;
  alpha_map = texture->alpha_map;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  u_step = steps->u_step;
  v_step = steps->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  red = left_edge->left_red;
  green = left_edge->left_green;
  blue = left_edge->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  rows = left_edge->unknown_c - 1;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    next_span = span + (right_x_step - left_x_step);
    count = ((span + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    for (; count != -1; count--) {
      texel_index = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      texel = pixels[texel_index];
      alpha = alpha_map[texel_index];
      inverse_alpha = 255 - alpha;
      if (alpha != 0) {
        alpha_bits = (unsigned int)alpha >> 3;
        inverse_bits = inverse_alpha >> 3;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * inverse_bits +
                        alpha_bits * (((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5) >>
                    5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        ((unsigned int)alpha >> 2) *
                            (((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >>
                             6) >>
                    6 << 5) |
            (short)((*pixel & 31) * inverse_bits +
                        alpha_bits * (((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5) >>
                    5);
      }
      pixel = &pixel[1];
      u += u_step;
      v += v_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    rows--;
    span = next_span;
  } while (rows != -1);
}

int Triangle_IsFrontFacing(int triangle) {
  int first_dx;
  int second_dx;
  int first_dy;
  int second_dy;
  int second_dz;
  int first_dz;
  int visible_corner;
  Vec3 *corner;

  first_dx = *(int *)triangle - AT(int, triangle, 64);
  second_dx = AT(int, triangle, 32) - AT(int, triangle, 64);
  first_dy = AT(int, triangle, 4) - AT(int, triangle, 68);
  second_dy = AT(int, triangle, 36) - AT(int, triangle, 68);
  second_dz = AT(int, triangle, 40) - AT(int, triangle, 72);
  first_dz = AT(int, triangle, 8) - AT(int, triangle, 72);
  if (AT(int, triangle, 8) > text_ure_s_already_loaded) {
    visible_corner = 0;
  test_facing:;
    corner = (Vec3 *)(triangle + visible_corner * 32);
    if ((second_dx * first_dy - second_dy * first_dx) * -corner->z +
            ((second_dz * first_dx - second_dx * first_dz) * -corner->y +
             -*(int *)(triangle + visible_corner * 32) * (second_dy * first_dz - second_dz * first_dy)) >=
        0) {
      return 1;
    }
    return 0;
  }
  if (AT(int, triangle, 40) > text_ure_s_already_loaded) {
    visible_corner = 1;
    goto test_facing;
  }
  if (AT(int, triangle, 72) <= text_ure_s_already_loaded) {
    return 1;
  }
  visible_corner = 2;
  goto test_facing;
}

void Triangle_Render(Triangle *triangle) {
  int vertices[6];
  int colours[8];
  short indices;

  Array_Construct((int)vertices, (int)&vertices[6], 12, (int)Vec3_Create);
  Array_Construct((int)colours, (int)&colours[8], 16, (int)ColourSlot_Create);
  indices = *(const short *)&table_50;
  colours[1] = 0;
  colours[2] = 0;
  *colours = 0x10000;
  colours[3] = 0;
  colours[4] = 0x10000;
  colours[5] = 0;
  colours[6] = 0;
  colours[7] = 0;
  *vertices = triangle->first_word;
  vertices[1] = triangle->corner_b.x;
  vertices[2] = triangle->corner_b.y;
  vertices[3] = triangle->corner_b.z;
  vertices[4] = triangle->corner_c.x;
  vertices[5] = triangle->corner_c.y;
  EnableClientState(1);
  EnableClientState(2);
  Render_SetVertexPointer(2, 5132, 0, (Vec3 *)vertices);
  Render_SetColourPointer(2, 5132, 0, colours);
  Render_DrawElements(3, 2, 5121, (TriangleIndex *)&indices);
  Array_Destruct((int)&colours[4], (int)colours - 16, -16, (int)ColourSlot_Destroy);
  Array_Destruct((int)&vertices[3], (int)vertices - 12, -12, (int)PointSlot_Destroy);
}

// Works out the start values and per-row steps for one side of a textured triangle.
void Triangle_SetUpEdge(Edge *edge, Triangle3 *triangle, ClipPoint *vertices, int top_index, int bottom_index) {
  ClipPoint *top;
  int top_y;
  ClipPoint *bottom;
  int height;
  int bottom_y;
  int start_y;
  int top_x;
  int bottom_x;
  int x_step;
  TopVertex *top_vertex;
  int step_shifted;
  Triangle3 *top_bytes;

  top = &vertices[top_index];
  top_y = top->y;
  bottom = &vertices[bottom_index];
  edge->top_y = top_y;
  height = bottom->y - top_y;
  edge->height = height;
  if (height == 0) {
    return;
  }
  bottom_y = bottom->y;
  start_y = top->y;
  top_x = (int)vertices[top_index].x;
  bottom_x = (int)vertices[bottom_index].x;
  edge->left_x = top_x * 0x10000;
  x_step = (bottom_x - top_x) * 0x10000 / (bottom_y - start_y);
  top_vertex = (TopVertex *)((int)triangle + top_index * 4);
  edge->x_step = x_step;
  step_shifted = x_step >> 6;
  edge->unknown_50 = top_vertex->unknown_78 * 0x10000;
  edge->unknown_54 = (int)&triangle->unknown_9c[step_shifted * (triangle->unknown_98 >> 6) >> 10];
  edge->unknown_58 = top_vertex->unknown_84 * 0x10000;
  edge->unknown_5c = (int)&triangle->unknown_a4[step_shifted * (triangle->unknown_a0 >> 6) >> 10];
  edge->unknown_48 = top_vertex->unknown_6c * 0x10000;
  edge->unknown_4c = (int)&triangle->unknown_94[step_shifted * (triangle->unknown_90 >> 6) >> 10];
  top_bytes = (Triangle3 *)((int)triangle + top_index);
  edge->unknown_20 = top_bytes->unknown_1c * 0x10000;
  edge->unknown_24 = (int)&triangle->unknown_48[step_shifted * (triangle->unknown_44 >> 6) >> 10];
  edge->unknown_28 = top_bytes->unknown_1f * 0x10000;
  edge->unknown_2c = (int)&triangle->unknown_50[step_shifted * (triangle->unknown_4c >> 6) >> 10];
  edge->unknown_30 = top_bytes->unknown_22 * 0x10000;
  edge->unknown_34 = (int)&triangle->unknown_58[step_shifted * (triangle->unknown_54 >> 6) >> 10];
  edge->unknown_38 = top_bytes->unknown_25 * 0x10000;
  edge->unknown_3c = (int)&triangle->unknown_60[step_shifted * (triangle->unknown_5c >> 6) >> 10];
}

// Fills a triangle with a blended colour and no texture.
void TriangleDrawer_FillColourFadeDepth(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                        unsigned short *pixels, int unused_value, unsigned short *depth_buffer,
                                        Entity *target) {
  int pitch;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int depth_step;
  int red_step;
  int green_step;
  int blue_step;
  int alpha_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int left_alpha_step;
  int left_depth_step;
  int left_red;
  int left_green;
  int rows_left;
  int left_blue;
  int left_alpha;
  int left_depth;
  int row_start;
  unsigned short *pixel;
  unsigned short *depth;
  int next_span;
  int pixels_left;
  int pixel_depth;
  int red;
  int green;
  int blue;
  int alpha_fixed;
  unsigned int alpha;
  unsigned int inverse_alpha;
  int source_weight;
  int target_weight;

  pitch = target->state_id;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  alpha_step = gradients->alpha_step;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_alpha_step = left_edge->alpha_edge_step;
  left_depth_step = left_edge->left_depth_step;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  rows_left = left_edge->unknown_c - 1;
  left_blue = left_edge->left_blue;
  left_alpha = left_edge->alpha_value;
  left_depth = left_edge->left_depth;
  if (rows_left == -1) {
    return;
  }
  do {
    row_start = row_offset + (left_x >> 16);
    pixel = &pixels[row_start];
    depth = &depth_buffer[row_start];
    next_span = span_edge + (right_x_step - left_x_step);
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    pixel_depth = left_depth;
    red = left_red;
    green = left_green;
    blue = left_blue;
    alpha_fixed = left_alpha;
    for (; pixels_left != -1; pixels_left--) {
      if (*depth > pixel_depth) {
        alpha = (alpha_fixed + 32767) >> 16;
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          source_weight = alpha >> 3;
          target_weight = inverse_alpha >> 3;
          *(short *)&*pixel =
              (short)(((unsigned int)*pixel >> 11) * target_weight +
                          source_weight * ((unsigned int)((red + 32767) << 8) >> 27) >>
                      5 << 11) |
              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          (alpha >> 2) * ((unsigned int)((green + 32767) << 8) >> 26) >>
                      6 << 5) |
              (short)((*pixel & 31) * target_weight + source_weight * ((unsigned int)((blue + 32767) << 8) >> 27) >> 5);
        }
        *(short *)&*depth = pixel_depth;
      }
      pixel = &pixel[1];
      red += red_step;
      depth = &depth[1];
      green += green_step;
      blue += blue_step;
      alpha_fixed += alpha_step;
      pixel_depth += depth_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    left_alpha += left_alpha_step;
    left_depth += left_depth_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void TriangleDrawer_FillHalfTransparentDepth(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                             Pistol *texture, Pixels *pixels, ColourKey *colour_key,
                                             DepthBuffer *depth_buffer, Entity *target) {
  int pitch;
  Texels *texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_depth_step;
  int left_u;
  int left_v;
  int left_depth;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short transparent_colour;
  int rows_left;
  int row_start;
  int next_span;
  int u;
  int span_length;
  int v;
  int depth;
  int pixel;
  int pixel_depth;
  int pixels_left;
  int depth_value;
  unsigned short texel;

  pitch = target->state_id;
  texels = (Texels *)texture->texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  left_depth = left_edge->left_depth;
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  transparent_colour = colour_key->transparent_colour;
  rows_left = left_edge->unknown_c - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    row_start = row_offset + (left_x >> 16);
    next_span = span_edge + (right_x_step - left_x_step);
    u = left_u - u_step;
    span_length = (span_edge + 65535) >> 16;
    v = left_v - v_step;
    depth = (int)depth_buffer + row_start * 2 + -2;
    pixel = (int)pixels + row_start * 2 + -2;
    pixel_depth = left_depth - depth_step;
    if (span_length != 0) {
      pixels_left = span_length - 1;
      do {
        pixel += 2;
        u += u_step;
        v += v_step;
        pixel_depth += depth_step;
        depth += 2;
        depth_value = pixel_depth >> 16;
        if (*(unsigned short *)depth < depth_value) {
          texel = *(short *)((int)texels +
                             *(unsigned char *)((int)texels +
                                                ((u_mask & (v >> u_shift)) + ((u >> 16 >> v_shift) & v_mask)) + 512) *
                                 2);
          if (texel != transparent_colour) {
            *(short *)pixel =
                (short)((unsigned int)((*(unsigned short *)pixel & 2016) + (texel & 2016)) >> 1) & 2016 |
                (short)((unsigned int)((*(unsigned short *)pixel & 31) + (texel & 31)) >> 1) |
                (short)((unsigned int)((*(unsigned short *)pixel & 63488) + (texel & 63488)) >> 1) & -2048;
            *(short *)depth = depth_value;
          }
        }
        pixels_left--;
      } while (pixels_left != -1);
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_depth += left_depth_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void TriangleDrawer_FillPerspective(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture,
                                    short *pixels, int unused_value, int unused_depth, Entity *target) {
  int pitch;
  short *texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int u_over_w_step;
  int v_over_w_step;
  int inv_w_step;
  int left_u_over_w_step;
  int left_v_over_w_step;
  int left_inv_w_step;
  int left_u_over_w;
  int rows_left;
  int left_v_over_w;
  int left_inv_w;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  short *pixel;
  int next_span;
  int pixels_left;
  int u_over_w;
  int inv_w;
  int v_over_w;

  pitch = target->state_id;
  texels = (short *)texture->texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  u_over_w_step = gradients->u_over_w_step;
  v_over_w_step = gradients->v_over_w_step;
  inv_w_step = gradients->inv_w_step;
  left_u_over_w_step = left_edge->u_row_step;
  left_v_over_w_step = left_edge->v_row_step;
  left_inv_w_step = left_edge->left_inv_w_step;
  left_u_over_w = left_edge->left_u_over_w;
  rows_left = left_edge->unknown_c - 1;
  left_v_over_w = left_edge->left_v_over_w;
  left_inv_w = left_edge->left_inv_w;
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_offset + (left_x >> 16)];
    next_span = span_edge + (right_x_step - left_x_step);
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    u_over_w = left_u_over_w;
    inv_w = left_inv_w;
    v_over_w = left_v_over_w;
    while (pixels_left != -1) {
      pixels_left--;
      *pixel =
          texels[((v_over_w / inv_w * 0x10000 >> u_shift) & u_mask) + ((short)(u_over_w / inv_w) >> v_shift & v_mask)];
      u_over_w += u_over_w_step;
      v_over_w += v_over_w_step;
      inv_w += inv_w_step;
      pixel = &pixel[1];
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u_over_w += left_u_over_w_step;
    left_v_over_w += left_v_over_w_step;
    left_inv_w += left_inv_w_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void TriangleDrawer_FillPerspectiveAlpha(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                         Texture15 *texture, unsigned short *pixels, int unused_value, int unused_depth,
                                         Entity *target) {
  int pitch;
  short *texels;
  unsigned char *alpha_texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int u_over_w_step;
  int v_over_w_step;
  int inv_w_step;
  int left_u_over_w_step;
  int left_v_over_w_step;
  int left_inv_w_step;
  int left_u_over_w;
  int rows_left;
  int left_v_over_w;
  int left_inv_w;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short *pixel;
  int next_span;
  int pixels_left;
  int u_over_w;
  int inv_w;
  int v_over_w;
  int texel_index;
  unsigned int inverse_alpha;
  unsigned short texel;
  int texel_red;
  int target_weight;
  int texel_green;
  int texel_blue;

  pitch = target->state_id;
  texels = texture->texels;
  alpha_texels = texture->alpha_texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  u_over_w_step = gradients->u_over_w_step;
  v_over_w_step = gradients->v_over_w_step;
  inv_w_step = gradients->inv_w_step;
  left_u_over_w_step = left_edge->u_row_step;
  left_v_over_w_step = left_edge->v_row_step;
  left_inv_w_step = left_edge->left_inv_w_step;
  left_u_over_w = left_edge->left_u_over_w;
  rows_left = left_edge->unknown_c - 1;
  left_v_over_w = left_edge->left_v_over_w;
  left_inv_w = left_edge->left_inv_w;
  u_shift = texture->u_shift;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_offset + (left_x >> 16)];
    next_span = span_edge + (right_x_step - left_x_step);
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    u_over_w = left_u_over_w;
    inv_w = left_inv_w;
    v_over_w = left_v_over_w;
    while (pixels_left != -1) {
      pixels_left--;
      texel_index =
          ((v_over_w / inv_w * 0x10000 >> u_shift) & u_mask) + ((short)(u_over_w / inv_w) >> v_shift & v_mask);
      inverse_alpha = 255 - alpha_texels[texel_index];
      texel = texels[texel_index];
      texel_red = (unsigned int)texel >> 11;
      target_weight = inverse_alpha >> 3;
      texel_green = (unsigned int)(texel * 0x200000) >> 26;
      texel_blue = texel & 31;
      *(short *)&*pixel =
          (short)(((unsigned int)*pixel >> 11) * target_weight + (texel_red * 32 - texel_red) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (texel_green * 64 - texel_green) >>
                  6 << 5) |
          (short)((unsigned int)((*pixel & 31) * target_weight + (texel_blue * 32 - texel_blue)) >> 5);
      u_over_w += u_over_w_step;
      v_over_w += v_over_w_step;
      inv_w += inv_w_step;
      pixel = &pixel[1];
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u_over_w += left_u_over_w_step;
    left_v_over_w += left_v_over_w_step;
    left_inv_w += left_inv_w_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void TriangleDrawer_FillPerspectiveShadedAlpha(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                               Texture22 *texture, unsigned short *pixels, int unused_value,
                                               int unused_depth, Entity *target) {
  int pitch;
  short *texels;
  signed char *alpha_texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int u_over_w_step;
  int v_over_w_step;
  int inv_w_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u_over_w_step;
  int left_v_over_w_step;
  int left_inv_w_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int left_u_over_w;
  int rows_left;
  int left_v_over_w;
  int left_inv_w;
  int left_red;
  int left_green;
  int left_blue;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short *pixel;
  int next_span;
  int pixels_left;
  int u_over_w;
  int inv_w;
  int v_over_w;
  int texel_index;
  int red;
  int green;
  int blue;
  unsigned short texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int source_weight;
  int target_weight;

  pitch = target->state_id;
  texels = texture->texels;
  alpha_texels = texture->alpha_texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  u_over_w_step = gradients->u_over_w_step;
  v_over_w_step = gradients->v_over_w_step;
  inv_w_step = gradients->inv_w_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  left_u_over_w_step = left_edge->u_row_step;
  left_v_over_w_step = left_edge->v_row_step;
  left_inv_w_step = left_edge->left_inv_w_step;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_u_over_w = left_edge->left_u_over_w;
  rows_left = left_edge->unknown_c - 1;
  left_v_over_w = left_edge->left_v_over_w;
  left_inv_w = left_edge->left_inv_w;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  left_blue = left_edge->left_blue;
  u_shift = texture->u_shift;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_offset + (left_x >> 16)];
    next_span = span_edge + (right_x_step - left_x_step);
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    u_over_w = left_u_over_w;
    inv_w = left_inv_w;
    v_over_w = left_v_over_w;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; pixels_left != -1; pixels_left--) {
      texel_index =
          ((v_over_w / inv_w * 0x10000 >> u_shift) & u_mask) + ((short)(u_over_w / inv_w) >> v_shift & v_mask);
      texel = texels[texel_index];
      alpha = alpha_texels[texel_index];
      inverse_alpha = 255 - alpha;
      if (alpha != 0) {
        source_weight = (unsigned int)alpha >> 3;
        target_weight = inverse_alpha >> 3;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * target_weight +
                        source_weight *
                            (((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5) >>
                    5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        ((unsigned int)alpha >> 2) *
                            (((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >>
                             6) >>
                    6 << 5) |
            (short)((*pixel & 31) * target_weight +
                        source_weight * (((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5) >>
                    5);
      }
      pixel = &pixel[1];
      u_over_w += u_over_w_step;
      v_over_w += v_over_w_step;
      inv_w += inv_w_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u_over_w += left_u_over_w_step;
    left_v_over_w += left_v_over_w_step;
    left_inv_w += left_inv_w_step;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void TriangleDrawer_FillPerspectiveShadedDepth(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                               Pistol *texture, short *pixels, int unused_value,
                                               unsigned short *depth_buffer, Entity *target) {
  int pitch;
  short *texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int depth_step;
  int u_over_w_step;
  int v_over_w_step;
  int inv_w_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u_over_w_step;
  int left_v_over_w_step;
  int left_inv_w_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int left_depth_step;
  int left_u_over_w;
  int left_v_over_w;
  int rows_left;
  int left_inv_w;
  int left_red;
  int left_green;
  int left_blue;
  int left_depth;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  int row_start;
  short *pixel;
  unsigned short *depth;
  int pixels_left;
  int inv_w;
  int u_over_w;
  int v_over_w;
  int pixel_depth;
  int red;
  int green;
  int blue;
  unsigned short texel;

  pitch = target->state_id;
  texels = (short *)texture->texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_over_w_step = gradients->u_over_w_step;
  v_over_w_step = gradients->v_over_w_step;
  inv_w_step = gradients->inv_w_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  left_u_over_w_step = left_edge->u_row_step;
  left_v_over_w_step = left_edge->v_row_step;
  left_inv_w_step = left_edge->left_inv_w_step;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_depth_step = left_edge->left_depth_step;
  left_u_over_w = left_edge->left_u_over_w;
  left_v_over_w = left_edge->left_v_over_w;
  rows_left = left_edge->unknown_c - 1;
  left_inv_w = left_edge->left_inv_w;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  left_blue = left_edge->left_blue;
  left_depth = left_edge->left_depth;
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    row_start = row_offset + (left_x >> 16);
    pixel = &pixels[row_start];
    depth = &depth_buffer[row_start];
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    span_edge += right_x_step - left_x_step;
    inv_w = left_inv_w;
    u_over_w = left_u_over_w;
    v_over_w = left_v_over_w;
    pixel_depth = left_depth;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; pixels_left != -1; pixels_left--) {
      if (*depth > pixel_depth) {
        texel = texels[((v_over_w / inv_w * 0x10000 >> u_shift) & u_mask) +
                       ((short)(u_over_w / inv_w) >> v_shift & v_mask)];
        *pixel =
            (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
            (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
            (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
        *(short *)&*depth = pixel_depth;
      }
      pixel = &pixel[1];
      u_over_w += u_over_w_step;
      depth = &depth[1];
      v_over_w += v_over_w_step;
      inv_w += inv_w_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      pixel_depth += depth_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u_over_w += left_u_over_w_step;
    left_v_over_w += left_v_over_w_step;
    left_inv_w += left_inv_w_step;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    left_depth += left_depth_step;
    rows_left--;
  } while (rows_left != -1);
}

// Draws a textured triangle with perspective, working from both ends of each row.
void TriangleDrawer_FillPerspectiveTextured(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                            Pistol *texture, Pixels2 *pixels, int unused_value,
                                            DepthBuffer *depth_buffer, Entity *target) {
  int pitch;
  short *texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int inv_w_step;
  int u_over_w_step;
  int v_over_w_step;
  int left_u_over_w_step;
  int left_v_over_w_step;
  int left_inv_w_step;
  int left_u_over_w;
  int u_over_w_high;
  int left_v_over_w;
  int v_over_w_high;
  int u_step;
  int v_step;
  int left_inv_w;
  int u_shift;
  int rows_left;
  int v_shift;
  int u_mask;
  int v_mask;
  int row_start;
  Pixels2 *row_pixels;
  DepthBuffer *row_depth;
  int span_length;
  unsigned int w_value;
  long long u_product;
  long long v_product;
  int left_u;
  int left_v;
  int far_inv_w;
  unsigned int far_w_value;
  int last_step;
  long long u_span;
  long long v_span;
  long long far_u_product;
  long long far_v_product;
  int far_u;
  int half_length;
  int far_v;
  int pairs_left;
  int far_pixel;
  int far_depth;
  int near_inv_w;
  unsigned int near_depth;
  int far_depth_value;
  unsigned int middle_depth;
  int next_u_over_w;
  int next_v_over_w;

  pitch = target->state_id;
  texels = (short *)texture->texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  inv_w_step = gradients->depth_step;
  u_over_w_step = gradients->u_over_w_step;
  v_over_w_step = gradients->v_over_w_step;
  left_u_over_w_step = left_edge->u_row_step;
  left_v_over_w_step = left_edge->v_row_step;
  left_inv_w_step = left_edge->left_depth_step;
  left_u_over_w = left_edge->left_u_over_w;
  u_over_w_high = left_u_over_w >> 31;
  left_v_over_w = left_edge->left_v_over_w;
  v_over_w_high = left_v_over_w >> 31;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_inv_w = left_edge->left_depth;
  u_shift = texture->v_shift;
  rows_left = left_edge->unknown_c - 1;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    row_start = row_offset + (left_x >> 16);
    row_pixels = (Pixels2 *)((int)pixels + row_start * 2);
    row_depth = (DepthBuffer *)((int)depth_buffer + row_start * 2);
    span_length = (span_edge + 65535) >> 16;
    span_edge += right_x_step - left_x_step;
    w_value = *(int *)(reciprocal_table + (left_inv_w >> 16) * 4);
    u_product = (unsigned long long)w_value * (unsigned long long)(unsigned int)left_u_over_w;
    v_product = (unsigned long long)w_value * (unsigned long long)(unsigned int)left_v_over_w;
    left_u = (unsigned int)u_product >> 15 | (u_over_w_high * w_value + (int)(u_product >> 32)) << 17;
    left_v = (unsigned int)v_product >> 15 | (v_over_w_high * w_value + (int)(v_product >> 32)) << 17;
    far_inv_w = inv_w_step * span_length + left_inv_w;
    far_w_value = *(int *)(reciprocal_table + (far_inv_w >> 16) * 4);
    last_step = span_length - 1;
    u_span = (unsigned long long)(unsigned int)u_over_w_step * (unsigned long long)(unsigned int)last_step;
    v_span = (unsigned long long)(unsigned int)v_over_w_step * (unsigned long long)(unsigned int)last_step;
    far_u_product = (unsigned long long)far_w_value * (unsigned long long)(unsigned int)((int)u_span + left_u_over_w);
    far_v_product = (unsigned long long)far_w_value * (unsigned long long)(unsigned int)((int)v_span + left_v_over_w);
    far_u = (u_over_w_step * (last_step >> 31) + ((u_over_w_step >> 31) * last_step + (int)(u_span >> 32)) +
             u_over_w_high + ((unsigned int)((int)u_span + left_u_over_w) < (unsigned int)u_span)) *
                        far_w_value +
                    (int)(far_u_product >> 32)
                << 17 |
            (unsigned int)far_u_product >> 15;
    half_length = span_length >> 1;
    far_v = (v_over_w_step * (last_step >> 31) + ((v_over_w_step >> 31) * last_step + (int)(v_span >> 32)) +
             v_over_w_high + ((unsigned int)((int)v_span + left_v_over_w) < (unsigned int)v_span)) *
                        far_w_value +
                    (int)(far_v_product >> 32)
                << 17 |
            (unsigned int)far_v_product >> 15;
    pairs_left = half_length - 1;
    far_pixel = (int)row_pixels + span_length * 2 - 2;
    far_depth = (int)row_depth + span_length * 2 - 2;
    near_inv_w = left_inv_w;
    for (; pairs_left != -1; pairs_left--) {
      near_depth = (unsigned int)((near_inv_w >> 16) * 0x10000) >> 16;
      if (row_depth->unknown_0 < near_depth) {
        row_pixels->unknown_0 = texels[(u_mask & (left_v >> u_shift)) + ((left_u >> 16 >> v_shift) & v_mask)];
        *(short *)&*row_depth = near_depth;
      }
      row_pixels = (Pixels2 *)((int)row_pixels + 2);
      left_u += u_step;
      row_depth = (DepthBuffer *)((int)row_depth + 2);
      left_v += v_step;
      near_inv_w += inv_w_step;
      far_depth_value = far_inv_w >> 16;
      if (*(unsigned short *)far_depth < far_depth_value) {
        *(short *)far_pixel = texels[(u_mask & (far_v >> u_shift)) + ((far_u >> 16 >> v_shift) & v_mask)];
        *(short *)far_depth = far_depth_value;
      }
      far_pixel -= 2;
      far_u -= u_step;
      far_depth -= 2;
      far_v -= v_step;
      far_inv_w -= inv_w_step;
    }
    if (span_length != half_length * 2) {
      middle_depth = (unsigned int)((near_inv_w >> 16) * 0x10000) >> 16;
      if (row_depth->unknown_0 < middle_depth) {
        row_pixels->unknown_0 = texels[(u_mask & (left_v >> u_shift)) + ((left_u >> 16 >> v_shift) & v_mask)];
        *(short *)&*row_depth = middle_depth;
      }
    }
    left_x += left_x_step;
    row_offset += pitch;
    next_u_over_w = left_u_over_w + left_u_over_w_step;
    u_over_w_high = u_over_w_high + (left_u_over_w_step >> 31) +
                    ((unsigned int)(left_u_over_w + left_u_over_w_step) < (unsigned int)left_u_over_w);
    next_v_over_w = left_v_over_w + left_v_over_w_step;
    v_over_w_high = v_over_w_high + (left_v_over_w_step >> 31) +
                    ((unsigned int)(left_v_over_w + left_v_over_w_step) < (unsigned int)left_v_over_w);
    left_inv_w += left_inv_w_step;
    rows_left--;
    left_u_over_w = next_u_over_w;
    left_v_over_w = next_v_over_w;
  } while (rows_left != -1);
}

void TriangleDrawer_FillShadedAlphaDepth(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                         Texture12 *texture, unsigned short *pixels, int unused_value,
                                         unsigned short *depth_buffer, Entity *target) {
  int pitch;
  short *texels;
  signed char *alpha_texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u_step;
  int left_v_step;
  int left_red_step;
  int left_green_step;
  int left_blue_step;
  int left_depth_step;
  int left_u;
  int left_v;
  int left_red;
  int left_green;
  int left_blue;
  int left_depth;
  int u_shift;
  int v_shift;
  int rows_left;
  int u_mask;
  int v_mask;
  int row_start;
  unsigned short *pixel;
  unsigned short *depth;
  int next_span;
  int pixels_left;
  int v;
  int u;
  int texel_index;
  int pixel_depth;
  int red;
  int green;
  unsigned short texel;
  unsigned char alpha;
  int blue;
  unsigned int inverse_alpha;
  int source_weight;
  int target_weight;

  pitch = target->state_id;
  texels = texture->texels;
  alpha_texels = texture->alpha_texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_red_step = left_edge->left_red_step;
  left_green_step = left_edge->left_green_step;
  left_blue_step = left_edge->left_blue_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  left_blue = left_edge->left_blue;
  left_depth = left_edge->left_depth;
  u_shift = texture->u_shift;
  v_shift = texture->v_shift;
  rows_left = left_edge->unknown_c - 1;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    row_start = row_offset + (left_x >> 16);
    pixel = &pixels[row_start];
    depth = &depth_buffer[row_start];
    next_span = span_edge + (right_x_step - left_x_step);
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    pixel_depth = left_depth;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = (u_mask & (v >> u_shift)) + ((u >> 16 >> v_shift) & v_mask);
      if (*depth > pixel_depth) {
        texel = texels[texel_index];
        alpha = alpha_texels[texel_index];
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          source_weight = (unsigned int)alpha >> 3;
          target_weight = inverse_alpha >> 3;
          *(short *)&*pixel =
              (short)(((unsigned int)*pixel >> 11) * target_weight +
                          source_weight *
                              (((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5) >>
                      5 << 11) |
              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          ((unsigned int)alpha >> 2) * (((unsigned int)((green + 32767) << 8) >> 26) *
                                                            ((unsigned int)(texel * 0x200000) >> 26) >>
                                                        6) >>
                      6 << 5) |
              (short)((*pixel & 31) * target_weight +
                          source_weight * (((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5) >>
                      5);
        }
        *(short *)&*depth = pixel_depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth = &depth[1];
      v += v_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      pixel_depth += depth_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_red += left_red_step;
    left_green += left_green_step;
    left_blue += left_blue_step;
    left_depth += left_depth_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void TriangleDrawer_FillShadedPremultipliedDepth(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                                 Texture7 *texture, unsigned short *pixels, int unused_value,
                                                 unsigned short *depth_buffer, Entity *target) {
  int pitch;
  short *texels;
  unsigned char *alpha_texels;
  int left_x_step;
  int left_x;
  int row_offset;
  int span_edge;
  int right_x_step;
  int depth_step;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_depth_step;
  int left_u;
  int left_v;
  int left_red;
  int left_green;
  int left_blue;
  int left_depth;
  int u_shift;
  int rows_left;
  int v_shift;
  int u_mask;
  int v_mask;
  int row_start;
  unsigned short *pixel;
  unsigned short *depth;
  int next_span;
  int pixels_left;
  int v;
  int u;
  int texel_index;
  int pixel_depth;
  unsigned short texel;
  int shaded_red;
  unsigned int inverse_alpha;
  int target_weight;
  int shaded_blue;
  int shaded_green;

  pitch = target->state_id;
  texels = texture->texels;
  alpha_texels = texture->alpha_texels;
  left_x_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span_edge = right_edge->unknown_0 - left_x;
  right_x_step = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  left_red = left_edge->left_red;
  left_green = left_edge->left_green;
  left_blue = left_edge->left_blue;
  left_depth = left_edge->left_depth;
  u_shift = texture->u_shift;
  rows_left = left_edge->unknown_c - 1;
  v_shift = texture->v_shift;
  u_mask = texture->u_mask;
  v_mask = texture->v_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    row_start = row_offset + (left_x >> 16);
    pixel = &pixels[row_start];
    depth = &depth_buffer[row_start];
    next_span = span_edge + (right_x_step - left_x_step);
    pixels_left = ((span_edge + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    pixel_depth = left_depth;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = (u_mask & (v >> u_shift)) + ((u >> 16 >> v_shift) & v_mask);
      if (*depth > pixel_depth) {
        texel = texels[texel_index];
        shaded_red = ((unsigned int)((left_red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
        inverse_alpha = 255 - alpha_texels[texel_index];
        target_weight = inverse_alpha >> 3;
        shaded_blue = ((unsigned int)((left_blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
        shaded_green =
            ((unsigned int)((left_green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * target_weight + (shaded_red * 32 - shaded_red) >> 5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        (shaded_green * 64 - shaded_green) >>
                    6 << 5) |
            (short)((unsigned int)((*pixel & 31) * target_weight + (shaded_blue * 32 - shaded_blue)) >> 5);
        *(short *)&*depth = pixel_depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth = &depth[1];
      v += v_step;
      pixel_depth += depth_step;
    }
    left_x += left_x_step;
    row_offset += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_depth += left_depth_step;
    rows_left--;
    span_edge = next_span;
  } while (rows_left != -1);
}

void DrawSpans_FlatAlphaDepth(Steps *steps, LeftSpanEdge *left, Vec3 *right, unsigned short *screen, int unused,
                              unsigned short *depth_buffer, Entity *target) {
  int pitch;
  int left_step;
  int left_x;
  int row_offset;
  int right_step;
  int width;
  int depth_dx;
  int depth_step;
  int left_red;
  int left_green;
  int left_blue;
  int left_alpha;
  int left_depth;
  int rows_left;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int pixels_left;
  unsigned int inverse_alpha;
  int red_value;
  int blue_value;
  int green_value;
  int keep;
  int depth;

  pitch = target->state_id;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  right_step = right->y;
  width = right->x - left_x;
  depth_dx = steps->depth_dx;
  depth_step = left->depth_step;
  left_red = left->left_red;
  left_green = left->left_green;
  left_blue = left->left_blue;
  left_alpha = left->left_alpha;
  left_depth = left->row_depth;
  rows_left = left->row_count - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &screen[offset];
    depth_pixel = &depth_buffer[offset];
    pixels_left = ((width + 65535) >> 16) - 1;
    width += right_step - left_step;
    inverse_alpha = 255 - ((left_alpha + 32767) >> 16);
    red_value = (unsigned int)((left_red + 32767) << 8) >> 27;
    blue_value = (unsigned int)((left_blue + 32767) << 8) >> 27;
    green_value = (unsigned int)((left_green + 32767) << 8) >> 26;
    keep = inverse_alpha >> 3;
    depth = left_depth;
    for (; pixels_left != -1; pixels_left--) {
      if (*depth_pixel > depth) {
        *(short *)&*pixel = (short)(((unsigned int)*pixel >> 11) * keep + (red_value * 32 - red_value) >> 5 << 11) |
                            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                                        (green_value * 64 - green_value) >>
                                    6 << 5) |
                            (short)((unsigned int)((*pixel & 31) * keep + (blue_value * 32 - blue_value)) >> 5);
        *(short *)&*depth_pixel = depth;
      }
      pixel = &pixel[1];
      depth_pixel = &depth_pixel[1];
      depth += depth_dx;
    }
    left_x += left_step;
    row_offset += pitch;
    left_depth += depth_step;
    rows_left--;
  } while (rows_left != -1);
}

void DrawSpans_PerspectiveTexturedShaded(Steps *steps, LeftSpanEdge *left, Vec3 *right, Pistol *texture, short *screen,
                                         int unused_first, int unused_second, Entity *target) {
  int pitch;
  short *texels;
  int left_step;
  int left_x;
  int row_offset;
  int width;
  int right_step;
  int u_dx;
  int v_dx;
  int w_dx;
  int red_dx;
  int green_dx;
  int blue_dx;
  int u_step;
  int v_step;
  int w_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u;
  int rows_left;
  int left_v;
  int left_w;
  int left_red;
  int left_green;
  int left_blue;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  short *pixel;
  int next_width;
  int pixels_left;
  int u;
  int w;
  int v;
  int red;
  int green;
  int blue;
  unsigned short texel;

  pitch = target->state_id;
  texels = (short *)texture->texels;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  width = right->x - left_x;
  right_step = right->y;
  u_dx = steps->u_step_2;
  v_dx = steps->v_step_2;
  w_dx = steps->w_step;
  red_dx = steps->red_dx;
  green_dx = steps->green_dx;
  blue_dx = steps->blue_dx;
  u_step = left->u_row_step;
  v_step = left->v_row_step_2;
  w_step = left->w_row_step;
  red_step = left->red_step;
  green_step = left->green_step;
  blue_step = left->blue_step;
  left_u = left->row_u_2;
  rows_left = left->row_count - 1;
  left_v = left->row_v_2;
  left_w = left->row_w;
  left_red = left->left_red;
  left_green = left->left_green;
  left_blue = left->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    next_width = width + (right_step - left_step);
    pixels_left = ((width + 65535) >> 16) - 1;
    u = left_u;
    w = left_w;
    v = left_v;
    red = left_red;
    green = left_green;
    blue = left_blue;
    while (pixels_left != -1) {
      pixels_left--;
      texel = texels[((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask)];
      *pixel =
          (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
          (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
          (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
      u += u_dx;
      v += v_dx;
      w += w_dx;
      red += red_dx;
      green += green_dx;
      blue += blue_dx;
      pixel = &pixel[1];
    }
    left_x += left_step;
    row_offset += pitch;
    left_u += u_step;
    left_v += v_step;
    left_w += w_step;
    left_red += red_step;
    left_green += green_step;
    left_blue += blue_step;
    rows_left--;
    width = next_width;
  } while (rows_left != -1);
}

void DrawSpans_ShadedAlpha(Steps *steps, LeftSpanEdge *left, Vec3 *right, unsigned short *screen, int unused_first,
                           int unused_second, Entity *target) {
  int pitch;
  int left_step;
  int left_x;
  int row_offset;
  int width;
  int right_step;
  int red_dx;
  int green_dx;
  int blue_dx;
  int alpha_dx;
  int red_step;
  int green_step;
  int blue_step;
  int alpha_step;
  int left_red;
  int left_green;
  int left_blue;
  int left_alpha;
  int rows_left;
  unsigned short *pixel;
  int next_width;
  int pixels_left;
  int red;
  int red_value;
  int green;
  int green_value;
  int blue;
  int blue_value;
  int alpha;
  unsigned int inverse_alpha;
  int keep;

  pitch = target->state_id;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  width = right->x - left_x;
  right_step = right->y;
  red_dx = steps->red_dx;
  green_dx = steps->green_dx;
  blue_dx = steps->blue_dx;
  alpha_dx = steps->alpha_dx;
  red_step = left->red_step;
  green_step = left->green_step;
  blue_step = left->blue_step;
  alpha_step = left->alpha_step;
  left_red = left->left_red;
  left_green = left->left_green;
  left_blue = left->left_blue;
  left_alpha = left->left_alpha;
  rows_left = left->row_count - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    next_width = width + (right_step - left_step);
    pixels_left = ((width + 65535) >> 16) - 1;
    red = left_red;
    green = left_green;
    blue = left_blue;
    alpha = left_alpha;
    for (; pixels_left != -1; pixels_left--) {
      red_value = (unsigned int)((red + 32767) << 8) >> 27;
      green_value = (unsigned int)((green + 32767) << 8) >> 26;
      blue_value = (unsigned int)((blue + 32767) << 8) >> 27;
      inverse_alpha = 255 - ((alpha + 32767) >> 16);
      keep = inverse_alpha >> 3;
      *(short *)&*pixel =
          (short)(((unsigned int)*pixel >> 11) * keep + (red_value * 32 - red_value) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (green_value * 64 - green_value) >>
                  6 << 5) |
          (short)((unsigned int)((*pixel & 31) * keep + (blue_value * 32 - blue_value)) >> 5);
      red += red_dx;
      green += green_dx;
      blue += blue_dx;
      alpha += alpha_dx;
      pixel = &pixel[1];
    }
    left_x += left_step;
    row_offset += pitch;
    left_red += red_step;
    left_green += green_step;
    left_blue += blue_step;
    left_alpha += alpha_step;
    rows_left--;
    width = next_width;
  } while (rows_left != -1);
}

void DrawSpans_ShadedDepth(Steps *steps, LeftSpanEdge *left, Vec3 *right, short *screen, int unused,
                           unsigned short *depth_buffer, Entity *target) {
  int pitch;
  int left_step;
  int left_x;
  int row_offset;
  int width;
  int right_step;
  int depth_dx;
  int red_dx;
  int green_dx;
  int blue_dx;
  int red_step;
  int green_step;
  int blue_step;
  int depth_step;
  int left_red;
  int rows_left;
  int *green_edge;
  int left_green;
  BlueEdge *blue_edge;
  int left_blue;
  int left_depth;
  int offset;
  short *pixel;
  unsigned short *depth_pixel;
  int next_width;
  int pixels_left;
  int depth;
  int red;
  int green;
  int blue;

  pitch = target->state_id;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  width = right->x - left_x;
  right_step = right->y;
  depth_dx = steps->depth_dx;
  red_dx = steps->red_dx;
  green_dx = steps->green_dx;
  blue_dx = steps->blue_dx;
  red_step = left->red_step;
  green_step = left->green_step;
  blue_step = left->blue_step;
  depth_step = left->depth_step;
  left_red = left->left_red;
  rows_left = left->row_count - 1;
  green_edge = &left->left_green;
  left_green = *green_edge;
  blue_edge = (BlueEdge *)&green_edge[2];
  left_blue = blue_edge->left_blue;
  left_depth = blue_edge->left_depth;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &screen[offset];
    depth_pixel = &depth_buffer[offset];
    next_width = width + (right_step - left_step);
    pixels_left = ((width + 65535) >> 16) - 1;
    depth = left_depth;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; pixels_left != -1; pixels_left--) {
      if (*depth_pixel < depth >> 16) {
        *pixel = (short)((unsigned int)((red + 32767) << 8) >> 27 << 11) |
                 (short)((unsigned int)((green + 32767) << 8) >> 26 << 5) |
                 (short)((unsigned int)((blue + 32767) << 8) >> 27);
        *(short *)&*depth_pixel = depth >> 16;
      }
      pixel = &pixel[1];
      red += red_dx;
      depth_pixel = &depth_pixel[1];
      green += green_dx;
      blue += blue_dx;
      depth += depth_dx;
    }
    left_x += left_step;
    row_offset += pitch;
    left_red += red_step;
    left_green += green_step;
    left_blue += blue_step;
    left_depth += depth_step;
    rows_left--;
    width = next_width;
  } while (rows_left != -1);
}

void DrawSpans_TexturedDepth(Steps *steps, LeftSpanEdge *left, Vec3 *right, Pistol *texture, Screen *screen, int unused,
                             DepthBuffer *depth_buffer, Entity *target) {
  int pitch;
  unsigned short *texels;
  int left_step;
  int left_x;
  int row_offset;
  int width;
  int right_step;
  int depth_dx;
  int u_dx;
  int v_dx;
  int u_step;
  int v_step;
  int depth_step;
  int left_u;
  int left_v;
  int left_depth;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  int next_width;
  int u;
  int v;
  int depth;
  int pixels_left;
  int depth_address;
  int pixel_address;
  int depth_value;
  unsigned short *texel;
  int red;
  int green;
  int blue;

  pitch = target->state_id;
  texels = texture->texels;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  width = right->x - left_x;
  right_step = right->y;
  depth_dx = steps->depth_dx * 0x10000;
  u_dx = steps->u_step;
  v_dx = steps->v_step;
  u_step = (int)left->first_corner;
  v_step = left->v_row_step;
  depth_step = left->depth_step;
  left_u = left->row_u;
  left_v = left->row_v;
  left_depth = left->row_depth;
  v_shift = texture->v_shift;
  rows_left = left->row_count - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    next_width = width + (right_step - left_step);
    u = left_u - u_dx;
    v = left_v - v_dx;
    depth = left_depth - depth_dx;
    pixels_left = ((width + 65535) >> 16) - 1;
    depth_address = (int)depth_buffer + offset * 2 - 2;
    pixel_address = (int)screen + offset * 2 - 2;
    for (; pixels_left != -1; pixels_left--) {
      pixel_address += 2;
      u += u_dx;
      v += v_dx;
      depth += depth_dx;
      depth_address += 2;
      depth_value = depth >> 16;
      if (*(unsigned short *)depth_address > depth_value) {
        texel = &texels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
        red = (unsigned int)*texel >> 8 & 0xfffff8;
        green = (unsigned int)*texel >> 3 & 248;
        blue = (unsigned int)(*texel * 0x8000000) >> 24;
        *(short *)pixel_address =
            (short)(((int)(((unsigned int)*(unsigned short *)pixel_address >> 8 & 0xfffff8) * 128 +
                           (red * 128 - red)) >>
                         8 &
                     248)
                    << 8) |
            (short)(((int)(((unsigned int)*(unsigned short *)pixel_address >> 3 & 248) * 128 + (green * 128 - green)) >>
                         8 &
                     248)
                    << 3) |
            (short)((unsigned int)((int)(((unsigned int)(*(unsigned short *)pixel_address * 0x8000000) >> 24) * 128 +
                                         (blue * 128 - blue)) >>
                                   8) >>
                    3) &
                31;
        *(short *)pixel_address = *(short *)&*texel;
        *(short *)depth_address = depth_value;
      }
    }
    left_x += left_step;
    row_offset += pitch;
    left_u += u_step;
    left_v += v_step;
    left_depth += depth_step;
    rows_left--;
    width = next_width;
  } while (rows_left != -1);
}

void DrawSpans_TexturedShadedAlpha(Steps *steps, LeftSpanEdge *left, Vec3 *right, Texture10 *texture,
                                   unsigned short *screen, int unused_first, int unused_second, Entity *target) {
  int pitch;
  short *texels;
  signed char *alphas;
  int left_step;
  int left_x;
  int row_offset;
  int width;
  int right_step;
  int u_dx;
  int v_dx;
  int red_dx;
  int green_dx;
  int blue_dx;
  int u_step;
  int v_step;
  int red_step;
  int green_step;
  int blue_step;
  int left_u;
  int left_v;
  int left_red;
  int left_green;
  int left_blue;
  int v_shift;
  int u_shift;
  int rows_left;
  int v_mask;
  int u_mask;
  unsigned short *pixel;
  int next_width;
  int pixels_left;
  int v;
  int u;
  int texel_index;
  int red;
  int green;
  int blue;
  unsigned short texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_part;
  int keep;

  pitch = target->state_id;
  texels = texture->texels;
  alphas = texture->alphas;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  width = right->x - left_x;
  right_step = right->y;
  u_dx = steps->u_step;
  v_dx = steps->v_step;
  red_dx = steps->red_dx;
  green_dx = steps->green_dx;
  blue_dx = steps->blue_dx;
  u_step = (int)left->first_corner;
  v_step = left->v_row_step;
  red_step = left->red_step;
  green_step = left->green_step;
  blue_step = left->blue_step;
  left_u = left->row_u;
  left_v = left->row_v;
  left_red = left->left_red;
  left_green = left->left_green;
  left_blue = left->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  rows_left = left->row_count - 1;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &screen[row_offset + (left_x >> 16)];
    next_width = width + (right_step - left_step);
    pixels_left = ((width + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      texel = texels[texel_index];
      alpha = alphas[texel_index];
      inverse_alpha = 255 - alpha;
      if (alpha != 0) {
        alpha_part = (unsigned int)alpha >> 3;
        keep = inverse_alpha >> 3;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * keep +
                        alpha_part * (((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5) >>
                    5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        ((unsigned int)alpha >> 2) *
                            (((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >>
                             6) >>
                    6 << 5) |
            (short)((*pixel & 31) * keep +
                        alpha_part * (((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5) >>
                    5);
      }
      pixel = &pixel[1];
      u += u_dx;
      v += v_dx;
      red += red_dx;
      green += green_dx;
      blue += blue_dx;
    }
    left_x += left_step;
    row_offset += pitch;
    left_u += u_step;
    left_v += v_step;
    left_red += red_step;
    left_green += green_step;
    left_blue += blue_step;
    rows_left--;
    width = next_width;
  } while (rows_left != -1);
}

// Fills the rows of a textured, lit, see-through triangle that respects depth.
void DrawSpans_TexturedShadedAlphaDepth(Steps *steps, LeftSpanEdge *left, Vec3 *right, Texture11 *texture,
                                        unsigned short *screen, int unused, unsigned short *depth_buffer,
                                        Entity *target) {
  int pitch;
  short *texels;
  unsigned char *alphas;
  int left_step;
  int left_x;
  int row_offset;
  int width;
  int right_step;
  int depth_dx;
  int u_dx;
  int v_dx;
  int red_dx;
  int green_dx;
  int blue_dx;
  int u_step;
  int v_step;
  int red_step;
  int green_step;
  int blue_step;
  int depth_step;
  int left_u;
  int left_v;
  int left_red;
  int left_green;
  int left_blue;
  int left_depth;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_width;
  int pixels_left;
  int v;
  int u;
  int texel_index;
  int depth;
  int red;
  int green;
  int blue;
  unsigned short texel;
  unsigned int inverse_alpha;
  int red_value;
  int green_value;
  int blue_value;
  int keep;

  pitch = target->state_id;
  texels = texture->texels;
  alphas = texture->alphas;
  left_step = left->left_step;
  left_x = left->left_x;
  row_offset = left->unknown_8 * pitch;
  width = right->x - left_x;
  right_step = right->y;
  depth_dx = steps->depth_dx;
  u_dx = steps->u_step;
  v_dx = steps->v_step;
  red_dx = steps->red_dx;
  green_dx = steps->green_dx;
  blue_dx = steps->blue_dx;
  u_step = (int)left->first_corner;
  v_step = left->v_row_step;
  red_step = left->red_step;
  green_step = left->green_step;
  blue_step = left->blue_step;
  depth_step = left->depth_step;
  left_u = left->row_u;
  left_v = left->row_v;
  left_red = left->left_red;
  left_green = left->left_green;
  left_blue = left->left_blue;
  left_depth = left->row_depth;
  v_shift = texture->v_shift;
  rows_left = left->row_count - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &screen[offset];
    depth_pixel = &depth_buffer[offset];
    next_width = width + (right_step - left_step);
    pixels_left = ((width + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    depth = left_depth;
    red = left_red;
    green = left_green;
    blue = left_blue;
    for (; pixels_left != -1; pixels_left--) {
      texel_index = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      if (*depth_pixel > depth) {
        texel = texels[texel_index];
        inverse_alpha = 255 - alphas[texel_index];
        red_value = ((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
        green_value = ((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
        blue_value = ((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
        keep = inverse_alpha >> 3;
        *(short *)&*pixel = (short)(((unsigned int)*pixel >> 11) * keep + (red_value * 32 - red_value) >> 5 << 11) |
                            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                                        (green_value * 64 - green_value) >>
                                    6 << 5) |
                            (short)((unsigned int)((*pixel & 31) * keep + (blue_value * 32 - blue_value)) >> 5);
        *(short *)&*depth_pixel = depth;
      }
      pixel = &pixel[1];
      u += u_dx;
      depth_pixel = &depth_pixel[1];
      v += v_dx;
      red += red_dx;
      green += green_dx;
      blue += blue_dx;
      depth += depth_dx;
    }
    left_x += left_step;
    row_offset += pitch;
    left_u += u_step;
    left_v += v_step;
    left_red += red_step;
    left_green += green_step;
    left_blue += blue_step;
    left_depth += depth_step;
    rows_left--;
    width = next_width;
  } while (rows_left != -1);
}

void Span_DrawAlpha(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Texture4 *texture,
                    unsigned short *pixels, int unused_depth, int unused_arg, Entity *target) {
  int pitch;
  short *colours;
  signed char *alphas;
  int left_step;
  int left_x;
  int row_start;
  int span_fixed;
  int right_x;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_u;
  int left_v;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int rows_left;
  unsigned short *output;
  int next_span;
  int columns;
  int v;
  int u;
  int texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_small;
  unsigned short source;
  int inverse_alpha_small;

  pitch = target->state_id;
  colours = texture->colours;
  alphas = texture->alphas;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_start = left_edge->unknown_8 * pitch;
  span_fixed = right_edge->unknown_0 - left_x;
  right_x = right_edge->right_x_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  rows_left = left_edge->unknown_c - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    output = &pixels[row_start + (left_x >> 16)];
    next_span = span_fixed + (right_x - left_step);
    columns = ((span_fixed + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    for (; columns != -1; columns--) {
      texel = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      alpha = alphas[texel];
      inverse_alpha = 255 - alpha;
      if (alpha != 0) {
        alpha_small = (unsigned int)alpha >> 3;
        source = colours[texel];
        inverse_alpha_small = inverse_alpha >> 3;
        *(short *)&*output =
            (short)(((unsigned int)*output >> 11) * inverse_alpha_small + alpha_small * ((unsigned int)source >> 11) >>
                    5 << 11) |
            (short)(((unsigned int)(*output * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        ((unsigned int)alpha >> 2) * ((unsigned int)(source * 0x200000) >> 26) >>
                    6 << 5) |
            (short)((unsigned int)((*output & 31) * inverse_alpha_small + alpha_small * (source & 31)) >> 5);
      }
      output = &output[1];
      u += u_step;
      v += v_step;
    }
    left_x += left_step;
    row_start += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    rows_left--;
    span_fixed = next_span;
  } while (rows_left != -1);
}

void Span_DrawAlphaDepth(DepthSpanGradients *gradients, SpanEdge *left_edge, RightEdge *right_edge, Texture14 *texture,
                         unsigned short *pixels, int unused_arg, unsigned short *depth_buffer, Entity *target) {
  int pitch;
  short *colours;
  signed char *alphas;
  int left_step;
  int left_x;
  int row_start;
  int span_fixed;
  int right_x;
  int depth_step;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_depth_step;
  int left_u;
  int left_v;
  int left_depth;
  int v_shift;
  int u_shift;
  int rows_left;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *output;
  unsigned short *depth_output;
  int next_span;
  int columns;
  int v;
  int u;
  int texel;
  int depth;
  unsigned char alpha;
  unsigned int inverse_alpha;
  unsigned short source;
  int alpha_small;
  int inverse_alpha_small;

  pitch = target->state_id;
  colours = texture->colours;
  alphas = texture->alphas;
  left_step = left_edge->left_step;
  left_x = left_edge->left_x;
  row_start = left_edge->unknown_8 * pitch;
  span_fixed = right_edge->unknown_0 - left_x;
  right_x = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u;
  left_v = left_edge->left_v;
  left_depth = left_edge->left_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  rows_left = left_edge->unknown_c - 1;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    output = &pixels[offset];
    depth_output = &depth_buffer[offset];
    next_span = span_fixed + (right_x - left_step);
    columns = ((span_fixed + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    depth = left_depth;
    for (; columns != -1; columns--) {
      texel = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      if (*depth_output > depth) {
        alpha = alphas[texel];
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          source = colours[texel];
          alpha_small = (unsigned int)alpha >> 3;
          inverse_alpha_small = inverse_alpha >> 3;
          *(short *)&*output =
              (short)(((unsigned int)*output >> 11) * inverse_alpha_small +
                          alpha_small * ((unsigned int)source >> 11) >>
                      5 << 11) |
              (short)(((unsigned int)(*output * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          ((unsigned int)alpha >> 2) * ((unsigned int)(source * 0x200000) >> 26) >>
                      6 << 5) |
              (short)((unsigned int)((*output & 31) * inverse_alpha_small + alpha_small * (source & 31)) >> 5);
        }
        *(short *)&*depth_output = depth;
      }
      output = &output[1];
      u += u_step;
      depth_output = &depth_output[1];
      v += v_step;
      depth += depth_step;
    }
    left_x += left_step;
    row_start += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_depth += left_depth_step;
    rows_left--;
    span_fixed = next_span;
  } while (rows_left != -1);
}

void Span_DrawAlphaTinted(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Texture5 *texture,
                          unsigned short *pixels, int unused_depth, int unused_arg, Entity *target) {
  int pitch;
  short *colours;
  unsigned char *alphas;
  int left_step;
  int left_x;
  int row_start;
  int span_fixed;
  int right_x;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_u;
  int tint_red;
  int left_v;
  int tint_green;
  int tint_blue;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int rows_left;
  unsigned short *output;
  int next_span;
  int columns;
  int v;
  int u;
  int texel;
  unsigned short source;
  int red;
  unsigned int inverse_alpha;
  int inverse_alpha_small;
  int blue;
  int green;

  pitch = target->state_id;
  colours = texture->colours;
  alphas = texture->alphas;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_start = left_edge->unknown_8 * pitch;
  span_fixed = right_edge->unknown_0 - left_x;
  right_x = right_edge->right_x_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_u = left_edge->left_u;
  tint_red = left_edge->left_red;
  left_v = left_edge->left_v;
  tint_green = left_edge->left_green;
  tint_blue = left_edge->left_blue;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  rows_left = left_edge->unknown_c - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    output = &pixels[row_start + (left_x >> 16)];
    next_span = span_fixed + (right_x - left_step);
    columns = ((span_fixed + 65535) >> 16) - 1;
    v = left_v;
    u = left_u;
    while (columns != -1) {
      texel = (v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask);
      source = colours[texel];
      columns--;
      red = ((unsigned int)((tint_red + 32767) << 8) >> 27) * ((unsigned int)source >> 11) >> 5;
      inverse_alpha = 255 - alphas[texel];
      inverse_alpha_small = inverse_alpha >> 3;
      blue = ((unsigned int)((tint_blue + 32767) << 8) >> 27) * (source & 31) >> 5;
      green = ((unsigned int)((tint_green + 32767) << 8) >> 26) * ((unsigned int)(source * 0x200000) >> 26) >> 6;
      *(short *)&*output =
          (short)(((unsigned int)*output >> 11) * inverse_alpha_small + (red * 32 - red) >> 5 << 11) |
          (short)(((unsigned int)(*output * 0x200000) >> 26) * (inverse_alpha >> 2) + (green * 64 - green) >> 6 << 5) |
          (short)((unsigned int)((*output & 31) * inverse_alpha_small + (blue * 32 - blue)) >> 5);
      u += u_step;
      v += v_step;
      output = &output[1];
    }
    left_x += left_step;
    row_start += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    rows_left--;
    span_fixed = next_span;
  } while (rows_left != -1);
}

void Span_DrawFlatColour(int unused_gradients, LeftEdge *left_edge, RightEdge *right_edge, short *pixels,
                         int unused_depth, int unused_arg, Entity *target) {
  int pitch;
  int left_x;
  int left_step;
  int right_step;
  int row_start;
  int *edge_values;
  int red;
  LaterValues *later_values;
  int green;
  int blue;
  int rows_left;
  int span_fixed;
  short *output;
  int columns;

  pitch = target->state_id;
  left_x = left_edge->left_x;
  left_step = left_edge->left_x_step;
  right_step = right_edge->right_x_step;
  row_start = left_edge->unknown_8 * pitch;
  edge_values = &left_edge->left_red;
  red = *edge_values;
  later_values = (LaterValues *)&edge_values[2];
  green = later_values->green;
  blue = later_values->blue;
  rows_left = left_edge->unknown_c - 1;
  span_fixed = right_edge->unknown_0 - left_x;
  if (rows_left == -1) {
    return;
  }
  do {
    output = &pixels[row_start + (left_x >> 16)];
    columns = ((span_fixed + 65535) >> 16) - 1;
    span_fixed += right_step - left_step;
    for (; columns != -1; columns--) {
      *output = (short)((unsigned int)((red + 32767) << 8) >> 27 << 11) |
                (short)((unsigned int)((green + 32767) << 8) >> 26 << 5) |
                (short)((unsigned int)((blue + 32767) << 8) >> 27);
      output = &output[1];
    }
    left_x += left_step;
    row_start += pitch;
    rows_left--;
  } while (rows_left != -1);
}

void Span_DrawPalettedDepthKeyed(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture,
                                 Pixels *pixels, Renderer9 *renderer, DepthBuffer *depth_buffer, Entity *target) {
  int pitch;
  Palette2 *palette;
  int left_step;
  int left_x;
  int row_start;
  int span_fixed;
  int right_x;
  int depth_step;
  int u_step;
  int v_step;
  int left_u_step;
  int left_v_step;
  int left_depth_step;
  int *edge_values;
  int left_u;
  LaterValues *later_values;
  int left_v;
  int left_depth;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  unsigned short see_through;
  int rows_left;
  int offset;
  int columns;
  int depth_output;
  int output;
  int depth_accumulator;
  int u;
  int v;
  int remaining;
  int depth;
  unsigned short colour;

  pitch = target->state_id;
  palette = (Palette2 *)texture->texels;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_start = left_edge->unknown_8 * pitch;
  span_fixed = right_edge->unknown_0 - left_x;
  right_x = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  left_u_step = left_edge->left_u_step;
  left_v_step = left_edge->left_v_step;
  left_depth_step = left_edge->left_depth_step;
  edge_values = &left_edge->left_u;
  left_u = *edge_values;
  later_values = (LaterValues *)&edge_values[2];
  left_v = later_values->green;
  left_depth = later_values->left_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  see_through = renderer->see_through;
  rows_left = left_edge->unknown_c - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    columns = (span_fixed + 65535) >> 16;
    span_fixed += right_x - left_step;
    depth_output = (int)depth_buffer + offset * 2 + -2;
    output = (int)pixels + offset * 2 + -2;
    depth_accumulator = left_depth - depth_step;
    u = left_u - u_step;
    v = left_v - v_step;
    if (columns != 0) {
      remaining = columns - 1;
      do {
        output += 2;
        u += u_step;
        v += v_step;
        depth_output += 2;
        depth_accumulator += depth_step;
        depth = depth_accumulator >> 16;
        if (*(unsigned short *)depth_output < depth) {
          colour = *(short *)((int)palette +
                              *(unsigned char *)((int)palette +
                                                 ((v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)) + 512) *
                                  2);
          if (colour != see_through) {
            *(unsigned short *)output = colour;
            *(short *)depth_output = depth;
          }
        }
        remaining--;
      } while (remaining != -1);
    }
    left_x += left_step;
    row_start += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_depth += left_depth_step;
    rows_left--;
  } while (rows_left != -1);
}

void Span_DrawPerspectiveAlphaTinted(SpanGradients *gradients, SpanEdge *left_edge, RightEdge *right_edge,
                                     Texture18 *texture, unsigned short *pixels, int unused_depth, int unused_arg,
                                     Entity *target) {
  int pitch;
  short *colours;
  signed char *alphas;
  int left_step;
  int left_x;
  int row_start;
  int span_fixed;
  int right_x;
  int u_step;
  int v_step;
  int w_step;
  int left_u_step;
  int left_v_step;
  int left_w_step;
  int left_u;
  int left_v;
  int left_w;
  int tint_red;
  int tint_green;
  int tint_blue;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  unsigned short *output;
  int next_span;
  int columns;
  int u;
  int w;
  int v;
  int texel;
  unsigned short source;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_small;
  int inverse_alpha_small;

  pitch = target->state_id;
  colours = texture->colours;
  alphas = texture->alphas;
  left_step = left_edge->left_step;
  left_x = left_edge->left_x;
  row_start = left_edge->unknown_8 * pitch;
  span_fixed = right_edge->unknown_0 - left_x;
  right_x = right_edge->right_x_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  w_step = gradients->w_step;
  left_u_step = left_edge->left_u_step_2;
  left_v_step = left_edge->left_v_step_2;
  left_w_step = left_edge->left_w_step;
  left_u = left_edge->left_u_2;
  left_v = left_edge->left_v_2;
  left_w = left_edge->left_w;
  tint_red = left_edge->tint_red;
  tint_green = left_edge->tint_green;
  tint_blue = left_edge->tint_blue;
  v_shift = texture->v_shift;
  rows_left = left_edge->unknown_c - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    output = &pixels[row_start + (left_x >> 16)];
    next_span = span_fixed + (right_x - left_step);
    columns = ((span_fixed + 65535) >> 16) - 1;
    u = left_u;
    w = left_w;
    v = left_v;
    for (; columns != -1; columns--) {
      texel = ((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask);
      source = colours[texel];
      alpha = alphas[texel];
      inverse_alpha = 255 - alpha;
      if (alpha != 0) {
        alpha_small = (unsigned int)alpha >> 3;
        inverse_alpha_small = inverse_alpha >> 3;
        *(short *)&*output =
            (short)(((unsigned int)*output >> 11) * inverse_alpha_small +
                        alpha_small *
                            (((unsigned int)((tint_red + 32767) << 8) >> 27) * ((unsigned int)source >> 11) >> 5) >>
                    5 << 11) |
            (short)(((unsigned int)(*output * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        ((unsigned int)alpha >> 2) * (((unsigned int)((tint_green + 32767) << 8) >> 26) *
                                                          ((unsigned int)(source * 0x200000) >> 26) >>
                                                      6) >>
                    6 << 5) |
            (short)((*output & 31) * inverse_alpha_small +
                        alpha_small * (((unsigned int)((tint_blue + 32767) << 8) >> 27) * (source & 31) >> 5) >>
                    5);
      }
      output = &output[1];
      u += u_step;
      v += v_step;
      w += w_step;
    }
    left_x += left_step;
    row_start += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_w += left_w_step;
    rows_left--;
    span_fixed = next_span;
  } while (rows_left != -1);
}

void Span_DrawPerspectiveDepthTinted(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture,
                                     short *pixels, int unused_arg, unsigned short *depth_buffer, Entity *target) {
  int pitch;
  short *colours;
  int left_step;
  int left_x;
  int row_start;
  int span_fixed;
  int right_x;
  int depth_step;
  int u_step;
  int v_step;
  int w_step;
  int left_u_step;
  int left_v_step;
  int left_w_step;
  int left_depth_step;
  int left_u;
  int left_v;
  int left_w;
  int tint_red;
  int tint_green;
  int tint_blue;
  int left_depth;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  short *output;
  unsigned short *depth_output;
  int next_span;
  int columns;
  int u;
  int w;
  int v;
  int depth;
  unsigned short source;

  pitch = target->state_id;
  colours = (short *)texture->texels;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_start = left_edge->unknown_8 * pitch;
  span_fixed = right_edge->unknown_0 - left_x;
  right_x = right_edge->right_x_step;
  depth_step = gradients->depth_step;
  u_step = gradients->u_over_w_step;
  v_step = gradients->v_over_w_step;
  w_step = gradients->inv_w_step;
  left_u_step = left_edge->u_row_step;
  left_v_step = left_edge->v_row_step;
  left_w_step = left_edge->left_inv_w_step;
  left_depth_step = left_edge->left_depth_step;
  left_u = left_edge->left_u_over_w;
  left_v = left_edge->left_v_over_w;
  left_w = left_edge->left_inv_w;
  tint_red = left_edge->left_red;
  tint_green = left_edge->left_green;
  tint_blue = left_edge->left_blue;
  left_depth = left_edge->left_depth;
  v_shift = texture->v_shift;
  rows_left = left_edge->unknown_c - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    output = &pixels[offset];
    depth_output = &depth_buffer[offset];
    next_span = span_fixed + (right_x - left_step);
    columns = ((span_fixed + 65535) >> 16) - 1;
    u = left_u;
    w = left_w;
    v = left_v;
    depth = left_depth;
    for (; columns != -1; columns--) {
      if (*depth_output > depth) {
        source = colours[((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask)];
        *output =
            (short)(((unsigned int)((tint_red + 32767) << 8) >> 27) * ((unsigned int)source >> 11) >> 5 << 11) |
            (short)(((unsigned int)((tint_green + 32767) << 8) >> 26) * ((unsigned int)(source * 0x200000) >> 26) >>
                    6 << 5) |
            (short)(((unsigned int)((tint_blue + 32767) << 8) >> 27) * (source & 31) >> 5);
        *(short *)&*depth_output = depth;
      }
      output = &output[1];
      u += u_step;
      depth_output = &depth_output[1];
      v += v_step;
      w += w_step;
      depth += depth_step;
    }
    left_x += left_step;
    row_start += pitch;
    left_u += left_u_step;
    left_v += left_v_step;
    left_w += left_w_step;
    left_depth += left_depth_step;
    rows_left--;
    span_fixed = next_span;
  } while (rows_left != -1);
}

// Draws a see-through textured triangle with correct perspective.
void FillTriangle_PerspectiveBlended(Gradients *gradients, LeftSpanEdge *left, Vec3 *right, Texture17 *texture,
                                     unsigned short *pixels, int unused, int unused2, SoftwareRenderer *renderer) {
  int width;
  short *texels;
  unsigned char *alpha_map;
  int left_step;
  int left_x;
  int row_start;
  int right_x;
  int right_edge;
  int u_step;
  int v_step;
  int w_step;
  int u_row_step;
  int v_row_step;
  int w_row_step;
  int row_u;
  int row_v;
  int row_w;
  int red;
  int green;
  int blue;
  int v_shift;
  int rows_left;
  int u_shift;
  int v_mask;
  int u_mask;
  unsigned short *pixel;
  int next_right;
  int remaining;
  int u;
  int w;
  int v;
  int texel_index;
  unsigned short texel;
  int source_red;
  unsigned int inverse_alpha;
  int five_bit_alpha;
  int source_blue;
  int source_green;

  width = (int)renderer->width;
  texels = texture->texels;
  alpha_map = texture->alpha_map;
  left_step = left->left_step;
  left_x = left->left_x;
  row_start = left->unknown_8 * width;
  right_x = right->x - left_x;
  right_edge = right->y;
  u_step = gradients->u_over_w_step;
  v_step = gradients->v_over_w_step;
  w_step = gradients->inv_w_step;
  u_row_step = left->u_row_step;
  v_row_step = left->v_row_step_2;
  w_row_step = left->w_row_step;
  row_u = left->row_u_2;
  row_v = left->row_v_2;
  row_w = left->row_w;
  red = left->left_red;
  green = left->left_green;
  blue = left->left_blue;
  v_shift = texture->v_shift;
  rows_left = left->row_count - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    pixel = &pixels[row_start + (left_x >> 16)];
    next_right = right_x + (right_edge - left_step);
    remaining = ((right_x + 65535) >> 16) - 1;
    u = row_u;
    w = row_w;
    v = row_v;
    while (remaining != -1) {
      texel_index = ((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask);
      texel = texels[texel_index];
      remaining--;
      source_red = ((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5;
      inverse_alpha = 255 - alpha_map[texel_index];
      five_bit_alpha = inverse_alpha >> 3;
      source_blue = ((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5;
      source_green = ((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6;
      *(short *)&*pixel =
          (short)(((unsigned int)*pixel >> 11) * five_bit_alpha + (source_red * 32 - source_red) >> 5 << 11) |
          (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                      (source_green * 64 - source_green) >>
                  6 << 5) |
          (short)((unsigned int)((*pixel & 31) * five_bit_alpha + (source_blue * 32 - source_blue)) >> 5);
      u += u_step;
      v += v_step;
      w += w_step;
      pixel = &pixel[1];
    }
    left_x += left_step;
    row_start += width;
    row_u += u_row_step;
    row_v += v_row_step;
    row_w += w_row_step;
    rows_left--;
    right_x = next_right;
  } while (rows_left != -1);
}

int FillTriangle_ShadedBlend(Gradients *gradients, LeftSpanEdge *left, Vec3 *right, unsigned short *pixels, int unused,
                             int unused2, SoftwareRenderer *renderer) {
  int width;
  int left_step;
  int left_x;
  int row_start;
  int right_x;
  int right_edge;
  int red_step;
  int green_step;
  int blue_step;
  int alpha_step;
  int red_row_step;
  int green_row_step;
  int blue_row_step;
  int alpha_row_step;
  int row_red;
  int row_green;
  int row_blue;
  int rows_left;
  int row_alpha;
  unsigned short *pixel;
  int next_right;
  int remaining;
  int red;
  int green;
  int blue;
  int alpha;
  unsigned int opacity;
  unsigned int inverse;
  int five_bit_opacity;
  int five_bit_inverse;

  width = (int)renderer->width;
  left_step = left->left_step;
  left_x = left->left_x;
  row_start = left->unknown_8 * width;
  right_x = right->x - left_x;
  right_edge = right->y;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  alpha_step = gradients->alpha_step;
  red_row_step = left->red_step;
  green_row_step = left->green_step;
  blue_row_step = left->blue_step;
  alpha_row_step = left->alpha_step;
  row_red = left->left_red;
  row_green = left->left_green;
  row_blue = left->left_blue;
  rows_left = left->row_count - 1;
  row_alpha = left->left_alpha;
  if (rows_left == -1) {
    return 0;
  }
  do {
    pixel = &pixels[row_start + (left_x >> 16)];
    next_right = right_x + (right_edge - left_step);
    remaining = ((right_x + 65535) >> 16) - 1;
    red = row_red;
    green = row_green;
    blue = row_blue;
    alpha = row_alpha;
    for (; remaining != -1; remaining--) {
      opacity = (alpha + 32767) >> 16;
      inverse = 255 - opacity;
      if (opacity != 0) {
        five_bit_opacity = opacity >> 3;
        five_bit_inverse = inverse >> 3;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * five_bit_inverse +
                        five_bit_opacity * ((unsigned int)((red + 32767) << 8) >> 27) >>
                    5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse >> 2) +
                        (opacity >> 2) * ((unsigned int)((green + 32767) << 8) >> 26) >>
                    6 << 5) |
            (short)((*pixel & 31) * five_bit_inverse + five_bit_opacity * ((unsigned int)((blue + 32767) << 8) >> 27) >>
                    5);
      }
      pixel = &pixel[1];
      red += red_step;
      green += green_step;
      blue += blue_step;
      alpha += alpha_step;
    }
    left_x += left_step;
    row_start += width;
    row_red += red_row_step;
    row_green += green_row_step;
    row_blue += blue_row_step;
    row_alpha += alpha_row_step;
    rows_left--;
    right_x = next_right;
  } while (rows_left != -1);
  return rows_left;
}

void FillTriangle_ShadedBlendDepth(Gradients *gradients, LeftSpanEdge *left, Vec3 *right, unsigned short *pixels,
                                   int unused, unsigned short *depth_buffer, SoftwareRenderer *renderer) {
  int width;
  int left_step;
  int left_x;
  int row_start;
  int right_step;
  int right_x;
  int depth_step;
  int depth_row_step;
  int red;
  int green;
  int blue;
  int alpha;
  int row_depth;
  int rows_left;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pointer;
  int remaining;
  unsigned int opacity;
  unsigned int inverse;
  int five_bit_inverse;
  int five_bit_opacity;
  int depth;

  width = (int)renderer->width;
  left_step = left->left_step;
  left_x = left->left_x;
  row_start = left->unknown_8 * width;
  right_step = right->y;
  right_x = right->x - left_x;
  depth_step = gradients->depth_step;
  depth_row_step = left->depth_step;
  red = left->left_red;
  green = left->left_green;
  blue = left->left_blue;
  alpha = left->left_alpha;
  row_depth = left->row_depth;
  rows_left = left->row_count - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    pixel = &pixels[offset];
    depth_pointer = &depth_buffer[offset];
    remaining = ((right_x + 65535) >> 16) - 1;
    right_x += right_step - left_step;
    opacity = (alpha + 32767) >> 16;
    inverse = 255 - opacity;
    five_bit_inverse = inverse >> 3;
    five_bit_opacity = opacity >> 3;
    depth = row_depth;
    for (; remaining != -1; remaining--) {
      if (*depth_pointer > depth) {
        if (opacity != 0) {
          *(short *)&*pixel = (short)(((unsigned int)*pixel >> 11) * five_bit_inverse +
                                          five_bit_opacity * ((unsigned int)((red + 32767) << 8) >> 27) >>
                                      5 << 11) |
                              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse >> 2) +
                                          (opacity >> 2) * ((unsigned int)((green + 32767) << 8) >> 26) >>
                                      6 << 5) |
                              (short)((*pixel & 31) * five_bit_inverse +
                                          five_bit_opacity * ((unsigned int)((blue + 32767) << 8) >> 27) >>
                                      5);
        }
        *(short *)&*depth_pointer = depth;
      }
      pixel = &pixel[1];
      depth_pointer = &depth_pointer[1];
      depth += depth_step;
    }
    left_x += left_step;
    row_start += width;
    row_depth += depth_row_step;
    rows_left--;
  } while (rows_left != -1);
}

void FillTriangle_ShadedTexturedDepth(Gradients *gradients, LeftSpanEdge *left, Vec3 *right, Pistol *texture,
                                      short *pixels, int unused, unsigned short *depth_buffer,
                                      SoftwareRenderer *renderer) {
  int width;
  short *texels;
  int left_step;
  int left_x;
  int row_start;
  int right_x;
  int right_edge;
  int depth_step;
  int u_step;
  int v_step;
  int u_row_step;
  int v_row_step;
  int depth_row_step;
  int row_u;
  int row_v;
  int red;
  int rows_left;
  int green;
  int blue;
  int row_depth;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  short *pixel;
  unsigned short *depth_pointer;
  int next_right;
  int remaining;
  int v;
  int u;
  int depth;
  unsigned short texel;

  width = (int)renderer->width;
  texels = (short *)texture->texels;
  left_step = left->left_step;
  left_x = left->left_x;
  row_start = left->unknown_8 * width;
  right_x = right->x - left_x;
  right_edge = right->y;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  u_row_step = (int)left->first_corner;
  v_row_step = left->v_row_step;
  depth_row_step = left->depth_step;
  row_u = left->row_u;
  row_v = left->row_v;
  red = left->left_red;
  rows_left = left->row_count - 1;
  green = left->left_green;
  blue = left->left_blue;
  row_depth = left->row_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    pixel = &pixels[offset];
    depth_pointer = &depth_buffer[offset];
    next_right = right_x + (right_edge - left_step);
    remaining = ((right_x + 65535) >> 16) - 1;
    v = row_v;
    u = row_u;
    depth = row_depth;
    for (; remaining != -1; remaining--) {
      if (*depth_pointer > depth) {
        texel = texels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
        *pixel =
            (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
            (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
            (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
        *(short *)&*depth_pointer = depth;
      }
      pixel = &pixel[1];
      u += u_step;
      depth_pointer = &depth_pointer[1];
      v += v_step;
      depth += depth_step;
    }
    left_x += left_step;
    row_start += width;
    row_u += u_row_step;
    row_v += v_row_step;
    row_depth += depth_row_step;
    rows_left--;
    right_x = next_right;
  } while (rows_left != -1);
}

void FillTriangle_ShadedTexturedInverseDepth(Gradients *gradients, LeftSpanEdge *left, Vec3 *right, Pistol *texture,
                                             Pixels *pixels, int unused, DepthBuffer *depth_buffer,
                                             SoftwareRenderer *renderer) {
  int width;
  short *texels;
  int left_step;
  int left_x;
  int row_start;
  int right_x;
  int right_edge;
  int depth_step;
  int u_step;
  int v_step;
  int red_step;
  int green_step;
  int blue_step;
  int u_row_step;
  int v_row_step;
  int red_row_step;
  int green_row_step;
  int blue_row_step;
  int depth_row_step;
  int row_u;
  int row_v;
  int row_red;
  int rows_left;
  int row_green;
  int row_blue;
  int row_depth;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  int next_right;
  int u;
  int depth_pointer;
  int v;
  int pixel_pointer;
  int red;
  int green;
  int blue;
  int depth;
  int remaining;
  unsigned short texel;

  width = (int)renderer->width;
  texels = (short *)texture->texels;
  left_step = left->left_step;
  left_x = left->left_x;
  row_start = left->unknown_8 * width;
  right_x = right->x - left_x;
  right_edge = right->y;
  depth_step = gradients->depth_step;
  u_step = gradients->u_step;
  v_step = gradients->v_step;
  red_step = gradients->red_step;
  green_step = gradients->green_step;
  blue_step = gradients->blue_step;
  u_row_step = (int)left->first_corner;
  v_row_step = left->v_row_step;
  red_row_step = left->red_step;
  green_row_step = left->green_step;
  blue_row_step = left->blue_step;
  depth_row_step = left->depth_step;
  row_u = left->row_u;
  row_v = left->row_v;
  row_red = left->left_red;
  rows_left = left->row_count - 1;
  row_green = left->left_green;
  row_blue = left->left_blue;
  row_depth = left->row_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    next_right = right_x + (right_edge - left_step);
    u = row_u - u_step;
    depth_pointer = (int)depth_buffer + offset * 2 - 2;
    v = row_v - v_step;
    pixel_pointer = (int)pixels + offset * 2 - 2;
    red = row_red - red_step;
    green = row_green - green_step;
    blue = row_blue - blue_step;
    depth = row_depth - depth_step;
    for (remaining = ((right_x + 65535) >> 16) - 1; remaining != -1; remaining--) {
      depth_pointer += 2;
      u += u_step;
      pixel_pointer += 2;
      v += v_step;
      red += red_step;
      green += green_step;
      blue += blue_step;
      depth += depth_step;
      if (*(unsigned short *)depth_pointer < depth >> 16) {
        texel = texels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
        *(short *)pixel_pointer =
            (short)(((unsigned int)((red + 32767) << 8) >> 27) * ((unsigned int)texel >> 11) >> 5 << 11) |
            (short)(((unsigned int)((green + 32767) << 8) >> 26) * ((unsigned int)(texel * 0x200000) >> 26) >> 6 << 5) |
            (short)(((unsigned int)((blue + 32767) << 8) >> 27) * (texel & 31) >> 5);
        *(short *)depth_pointer = depth >> 16;
      }
    }
    left_x += left_step;
    row_start += width;
    row_u += u_row_step;
    row_v += v_row_step;
    row_red += red_row_step;
    row_green += green_row_step;
    row_blue += blue_row_step;
    row_depth += depth_row_step;
    rows_left--;
    right_x = next_right;
  } while (rows_left != -1);
}

// Draws a textured triangle, keeping whichever pixel has the larger depth value.
void FillTriangle_TexturedInverseDepth(Gradients *gradients, LeftSpanEdge *left, Vec3 *right, Pistol *texture,
                                       Pixels *pixels, int unused, DepthBuffer *depth_buffer,
                                       SoftwareRenderer *renderer) {
  unsigned int row_count;
  int width;
  short *texels;
  int left_step;
  int left_x;
  int row_start;
  int right_x;
  int right_step;
  int u_step;
  int depth_step;
  int v_step;
  int u_row_step;
  int v_row_step;
  int depth_row_step;
  int row_u;
  int row_v;
  int row_depth;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int last_row;
  DepthBuffer *last_depth;
  unsigned short top_hidden;
  int last_right;
  unsigned int last_left_depth;
  unsigned short last_right_depth;
  int visible;
  int rows_left;
  int offset;
  int next_right;
  int span;
  int u;
  int depth;
  int depth_pointer;
  int pixel_pointer;
  int v;
  int remaining;
  int new_depth;

  row_count = left->row_count;
  width = (int)renderer->width;
  texels = (short *)texture->texels;
  left_step = left->left_step;
  left_x = left->left_x;
  row_start = left->unknown_8 * width;
  right_x = right->x - left_x;
  right_step = right->y - left_step;
  u_step = gradients->u_step;
  depth_step = gradients->depth_step;
  v_step = gradients->v_step;
  u_row_step = (int)left->first_corner;
  v_row_step = left->v_row_step;
  depth_row_step = left->depth_step;
  row_u = left->row_u;
  row_v = left->row_v;
  row_depth = left->row_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (row_count > 3) {
    last_row = row_count - 1;
    last_depth =
        (DepthBuffer *)((int)depth_buffer +
                        (((unsigned int)(left_step * last_row + left_x) >> 16) + (width * last_row + row_start)) * 2);
    top_hidden = *(short *)&*last_depth;
    visible = 0;
    if (*(unsigned short *)((int)depth_buffer + (row_start + (left_x >> 16)) * 2) <= (unsigned int)(row_depth >> 16)) {
      visible = 1;
    }
    last_right = (unsigned int)(right_step * last_row + 0x10000) >> 16;
    last_left_depth = depth_row_step * last_row + row_depth;
    last_right_depth = *(short *)((int)last_depth + last_right * 2);
    if (top_hidden <= last_left_depth >> 16) {
      visible = 1;
    }
    if (last_right_depth <= (last_right * depth_step + last_left_depth) >> 16) {
      visible = 1;
    }
    if (visible == 0) {
      return;
    }
    row_count = last_row + 1;
  }
  rows_left = row_count - 1;
  if (rows_left == -1) {
    return;
  }
  do {
    offset = row_start + (left_x >> 16);
    next_right = right_x + right_step;
    span = (right_x + 65535) >> 16;
    u = row_u - u_step;
    depth = row_depth - depth_step;
    depth_pointer = (int)depth_buffer + offset * 2 - 2;
    pixel_pointer = (int)pixels + offset * 2 - 2;
    v = row_v - v_step;
    if (span != 0) {
      remaining = span - 1;
      do {
        depth += depth_step;
        u += u_step;
        depth_pointer += 2;
        v += v_step;
        new_depth = depth >> 16;
        pixel_pointer += 2;
        if (*(unsigned short *)depth_pointer < new_depth) {
          *(short *)pixel_pointer = texels[(v_mask & (v >> v_shift)) + ((u >> 16 >> u_shift) & u_mask)];
          *(short *)depth_pointer = new_depth;
        }
        remaining--;
      } while (remaining != -1);
    }
    row_start += width;
    left_x += left_step;
    row_u += u_row_step;
    row_v += v_row_step;
    rows_left--;
    row_depth += depth_row_step;
    right_x = next_right;
  } while (rows_left != -1);
}

Gradients *TriangleGradients_Create(Gradients *gradients, Triangle *triangle, Renderer2 *renderer) {
  int area;
  int first_u;
  int first_v;
  int second_u;
  int second_v;
  int third_u;
  int third_v;
  int inverse_area;
  int negative_inverse_area;
  int first_dx;
  int second_dx;
  int first_dy;
  int second_dy;
  int second_du;
  int first_du;
  int second_dv;
  int first_dv;
  int second_dz;
  int first_dz;
  int first_red;
  int first_green;
  int first_blue_word;
  int second_red;
  int second_green;
  int second_blue_word;
  int third_red;
  int second_red_delta;
  int third_green;
  int first_red_delta;
  int third_blue;
  int second_green_delta;
  int first_green_delta;
  int second_blue_delta;
  int first_blue_delta;

  if (gradients == NULL) {
    gradients = (Gradients *)operator_new(176);
    if (gradients == NULL) {
      return gradients;
    }
  }
  area = (triangle->unknown_30 - triangle->unknown_60) * (triangle->first_y - triangle->third_y) -
         (triangle->unknown_0 - triangle->unknown_60) * (triangle->second_y - triangle->third_y);
  gradients->area = area;
  if (area == 0) {
    return gradients;
  }
  first_u = triangle->corner_b.z;
  gradients->first_u = first_u;
  first_v = triangle->corner_c.x;
  gradients->first_v = first_v;
  second_u = triangle->second_u;
  gradients->second_u = second_u;
  second_v = triangle->second_word_4;
  gradients->second_v = second_v;
  third_u = triangle->third_u;
  gradients->third_u = third_u;
  third_v = triangle->third_word_4;
  gradients->third_v = third_v;
  inverse_area = 0x40000000 / area;
  negative_inverse_area = 0x40000000 / -area;
  first_dx = triangle->unknown_0 - triangle->unknown_60;
  second_dx = triangle->unknown_30 - triangle->unknown_60;
  first_dy = triangle->first_y - triangle->third_y;
  second_dy = triangle->second_y - triangle->third_y;
  second_du = second_u - third_u;
  first_du = first_u - third_u;
  second_dv = second_v - third_v;
  first_dv = first_v - third_v;
  gradients->u_step = (long long)(second_du * first_dy - first_du * second_dy) * (long long)inverse_area >> 14;
  gradients->unknown_38 =
      (Block68 *)((long long)(second_du * first_dx - first_du * second_dx) * (long long)negative_inverse_area >> 14);
  gradients->v_step = (long long)(second_dv * first_dy - first_dv * second_dy) * (long long)inverse_area >> 14;
  gradients->unknown_40 =
      (Block70 *)((long long)(second_dv * first_dx - first_dv * second_dx) * (long long)negative_inverse_area >> 14);
  gradients->unknown_28 = triangle->first_word;
  gradients->unknown_2c = triangle->second_word;
  gradients->unknown_30 = triangle->third_word;
  second_dz = triangle->second_word - triangle->third_word;
  first_dz = triangle->first_word - triangle->third_word;
  gradients->depth_step = (long long)(second_dz * first_dy - first_dz * second_dy) * (long long)inverse_area >> 14;
  gradients->unknown_68 =
      (long long)(second_dz * first_dx - first_dz * second_dx) * (long long)negative_inverse_area >> 14;
  if (renderer->has_vertex_colors != 0) {
    first_red = (unsigned int)(triangle->corner_b.y * 256) >> 24;
    gradients->first_red = (signed char)first_red;
    first_green = (unsigned int)(triangle->corner_b.y * 0x10000) >> 24;
    gradients->first_green = (signed char)first_green;
    first_blue_word = triangle->corner_b.y;
    gradients->first_blue_word = (signed char)first_blue_word;
    second_red = (unsigned int)(triangle->second_word_3 * 256) >> 24;
    gradients->second_red = (signed char)second_red;
    second_green = (unsigned int)(triangle->second_word_3 * 0x10000) >> 24;
    gradients->second_green = (signed char)second_green;
    second_blue_word = triangle->second_word_3;
    gradients->second_blue_word = (signed char)second_blue_word;
    third_red = (unsigned int)(triangle->third_word_3 * 256) >> 24;
    gradients->third_red = (signed char)third_red;
    second_red_delta = second_red - third_red;
    third_green = (unsigned int)(triangle->third_word_3 * 0x10000) >> 24;
    gradients->third_green = (signed char)third_green;
    first_red_delta = first_red - third_red;
    third_blue = triangle->third_word_3 & 255;
    gradients->unknown_24 = AT(signed char, triangle, 112);
    gradients->red_step =
        (long long)(second_red_delta * first_dy - first_red_delta * second_dy) * (long long)inverse_area >> 14;
    gradients->unknown_48 =
        (long long)(second_red_delta * first_dx - first_red_delta * second_dx) * (long long)negative_inverse_area >> 14;
    second_green_delta = second_green - third_green;
    first_green_delta = first_green - third_green;
    gradients->green_step =
        (long long)(second_green_delta * first_dy - first_green_delta * second_dy) * (long long)inverse_area >> 14;
    gradients->unknown_50 =
        (long long)(second_green_delta * first_dx - first_green_delta * second_dx) * (long long)negative_inverse_area >>
        14;
    second_blue_delta = (second_blue_word & 255) - third_blue;
    first_blue_delta = (first_blue_word & 255) - third_blue;
    gradients->blue_step =
        (long long)(second_blue_delta * first_dy - first_blue_delta * second_dy) * (long long)inverse_area >> 14;
    gradients->unknown_58 =
        (long long)(second_blue_delta * first_dx - first_blue_delta * second_dx) * (long long)negative_inverse_area >>
        14;
  }
  return gradients;
}

// Works out how colour and depth change across a triangle before it is filled.
void TriangleGradients_Setup(TriangleGradients *gradients, Triangle2D *triangle) {
  int area;
  int first_depth;
  int negative_area;
  int second_depth;
  int third_depth;
  int second_depth_delta;
  int first_depth_delta;
  int third_x;
  int first_x;
  int second_x;
  int vertex;
  ImageSource *source;
  TriangleGradients *target;
  int red_second;
  int red_first;
  int green_second;
  int green_first;
  int blue_second;
  int blue_first;
  int alpha_second;
  int alpha_first;

  area = (triangle->second_x - triangle->third_x) * (triangle->unknown_4 - triangle->unknown_64) -
         (triangle->first_x - triangle->third_x) * (triangle->unknown_34 - triangle->unknown_64);
  gradients->area = area;
  if (area == 0) {
    return;
  }
  first_depth = triangle->first_depth;
  negative_area = -area;
  gradients->z0 = first_depth;
  second_depth = triangle->second_depth;
  gradients->z1 = second_depth;
  third_depth = triangle->third_depth;
  gradients->z2 = third_depth;
  second_depth_delta = second_depth - third_depth;
  first_depth_delta = first_depth - third_depth;
  third_x = triangle->third_x;
  first_x = triangle->first_x;
  second_x = triangle->second_x;
  gradients->dz_dx = (long long)(second_depth_delta * (triangle->unknown_4 - triangle->unknown_64) -
                                 first_depth_delta * (triangle->unknown_34 - triangle->unknown_64)) *
                     65536LL / (long long)area;
  gradients->dz_dy = (long long)(second_depth_delta * (first_x - third_x) - first_depth_delta * (second_x - third_x)) *
                     65536LL / (long long)negative_area;
  vertex = 0;
  do {
    source = (ImageSource *)((int)triangle + vertex * 48);
    target = (TriangleGradients *)((int)gradients + vertex);
    target->unknown_25 = (signed char)(*(unsigned int *)&source->unknown_10 >> 24);
    vertex++;
    target->red0 = (signed char)((unsigned int)(source->unknown_10 * 256) >> 24);
    target->green0 = (signed char)((unsigned int)(source->unknown_10 * 0x10000) >> 24);
    *(signed char *)&target->blue0 = AT(signed char, source, 16);
  } while (vertex < 3);
  red_second = gradients->red1 - gradients->red2;
  red_first = gradients->red0 - gradients->red2;
  gradients->dred_dx = (red_second * (triangle->unknown_4 - triangle->unknown_64) -
                        red_first * (triangle->unknown_34 - triangle->unknown_64)) *
                       4096 / area * 16;
  gradients->dred_dy =
      (red_second * (triangle->first_x - triangle->third_x) - red_first * (triangle->second_x - triangle->third_x)) *
      4096 / negative_area * 16;
  green_second = gradients->green1 - gradients->green2;
  green_first = gradients->green0 - gradients->green2;
  gradients->dgreen_dx = (green_second * (triangle->unknown_4 - triangle->unknown_64) -
                          green_first * (triangle->unknown_34 - triangle->unknown_64)) *
                         4096 / area * 16;
  gradients->dgreen_dy = (green_second * (triangle->first_x - triangle->third_x) -
                          green_first * (triangle->second_x - triangle->third_x)) *
                         4096 / negative_area * 16;
  blue_second = gradients->blue1 - gradients->blue2;
  blue_first = gradients->blue0 - gradients->blue2;
  gradients->dblue_dx = (blue_second * (triangle->unknown_4 - triangle->unknown_64) -
                         blue_first * (triangle->unknown_34 - triangle->unknown_64)) *
                        4096 / area * 16;
  gradients->dblue_dy =
      (blue_second * (triangle->first_x - triangle->third_x) - blue_first * (triangle->second_x - triangle->third_x)) *
      4096 / negative_area * 16;
  alpha_second = gradients->unknown_26 - gradients->unknown_27;
  alpha_first = gradients->unknown_25 - gradients->unknown_27;
  gradients->unknown_5c = (alpha_second * (triangle->unknown_4 - triangle->unknown_64) -
                           alpha_first * (triangle->unknown_34 - triangle->unknown_64)) *
                          4096 / area * 16;
  gradients->unknown_60 = (alpha_second * (triangle->first_x - triangle->third_x) -
                           alpha_first * (triangle->second_x - triangle->third_x)) *
                          4096 / negative_area * 16;
}

void TriangleGradients_SetupAffine(TriangleGradients *gradients, ScreenTriangle *triangle, RenderContext *unused_state,
                                   int inverse_area) {
  int u0;
  int v0;
  int u1;
  int v1;
  int negated_inverse;
  int u2;
  int v2;
  int du1;
  int dx0;
  int dx1;
  int dv1;
  int du0;
  int dv0;
  int dy0;
  int dy1;
  int dz1;
  int dz0;

  u0 = triangle->u0;
  gradients->u0 = u0;
  v0 = triangle->v0;
  gradients->v0 = v0;
  u1 = triangle->u1;
  gradients->u1 = u1;
  v1 = triangle->v1;
  negated_inverse = -inverse_area;
  gradients->v1 = v1;
  u2 = triangle->u2;
  gradients->u2 = u2;
  v2 = triangle->v2;
  du1 = u1 - u2;
  gradients->v2 = v2;
  dx0 = triangle->x0 - triangle->x2;
  dx1 = triangle->x1 - triangle->x2;
  dv1 = v1 - v2;
  du0 = u0 - u2;
  dv0 = v0 - v2;
  dy0 = triangle->y0 - triangle->y2;
  dy1 = triangle->y1 - triangle->y2;
  gradients->du_dx = (long long)(du1 * dy0 - du0 * dy1) * (long long)inverse_area >> 14;
  gradients->du_dy = (long long)(du1 * dx0 - du0 * dx1) * (long long)negated_inverse >> 14;
  gradients->dv_dx = (long long)(dv1 * dy0 - dv0 * dy1) * (long long)inverse_area >> 14;
  gradients->dv_dy = (long long)(dv1 * dx0 - dv0 * dx1) * (long long)negated_inverse >> 14;
  gradients->z0 = triangle->z0;
  gradients->z1 = triangle->z1;
  gradients->z2 = triangle->z2;
  dz1 = triangle->z1 - triangle->z2;
  dz0 = triangle->z0 - triangle->z2;
  gradients->dz_dx = (long long)(dz1 * dy0 - dz0 * dy1) * (long long)inverse_area >> 14;
  gradients->dz_dy = (long long)(dz1 * dx0 - dz0 * dx1) * (long long)negated_inverse >> 14;
}

// Works out how depth and texture change across a triangle, corrected for perspective.
void TriangleGradients_SetupPerspective(TriangleGradients *gradients, ScreenTriangle *triangle,
                                        RenderContext *unused_state, int unused_limit) {
  int area;
  int z0;
  int z1;
  int z2;
  int dz1;
  int dz0;
  int z_cross_x;
  int z_cross_y;
  int inverse_area;
  int negated_inverse;
  unsigned int scaled_cross_x;
  long long product_x;
  int z_gradient_x;
  unsigned int scaled_cross_y;
  long long product_y;
  int z_gradient_y;
  int corner;
  ScreenVertex *vertex;
  int vertex_z;
  Column *column;
  int u_delta1;
  int u_delta0;
  int u_cross_x;
  int u_cross_y;
  long long u_product_x;
  long long u_product_y;
  int v_delta1;
  int v_delta0;
  int v_cross_x;
  int v_cross_y;
  long long v_product_x;
  long long v_product_y;

  area = (triangle->x1 - triangle->x2) * (triangle->y0 - triangle->y2) -
         (triangle->x0 - triangle->x2) * (triangle->y1 - triangle->y2);
  gradients->area = area;
  if (area == 0) {
    return;
  }
  z0 = triangle->z0;
  gradients->z0 = z0;
  z1 = triangle->z1;
  gradients->z1 = z1;
  z2 = triangle->z2;
  gradients->z2 = z2;
  dz1 = z1 - z2;
  dz0 = z0 - z2;
  z_cross_x = dz1 * (triangle->y0 - triangle->y2) - dz0 * (triangle->y1 - triangle->y2);
  z_cross_y = dz1 * (triangle->x0 - triangle->x2) - dz0 * (triangle->x1 - triangle->x2);
  inverse_area = 0x40000000 / area;
  negated_inverse = -inverse_area;
  scaled_cross_x = z_cross_x * 0x10000;
  product_x = (unsigned long long)scaled_cross_x * (unsigned long long)(unsigned int)inverse_area;
  z_gradient_x = (scaled_cross_x * (inverse_area >> 31) +
                  (((z_cross_x >> 31) << 16 | (unsigned int)z_cross_x >> 16) * inverse_area + (int)(product_x >> 32)))
                     << 2 |
                 (unsigned int)product_x >> 30;
  gradients->dz_dx = z_gradient_x;
  scaled_cross_y = z_cross_y * 0x10000;
  product_y = (unsigned long long)scaled_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  z_gradient_y =
      (scaled_cross_y * (negated_inverse >> 31) +
       (((z_cross_y >> 31) << 16 | (unsigned int)z_cross_y >> 16) * negated_inverse + (int)(product_y >> 32)))
          << 2 |
      (unsigned int)product_y >> 30;
  gradients->dz_dy = z_gradient_y;
  gradients->perspective_dz_dx = z_gradient_x;
  gradients->perspective_dz_dy = z_gradient_y;
  corner = 0;
  do {
    vertex = (ScreenVertex *)((int)triangle + corner * 48);
    vertex_z = vertex->z;
    column = (Column *)((int)gradients + corner * 4);
    column->z = vertex_z;
    corner++;
    column->u_over_z = vertex->u * vertex_z;
    column->v_over_z = vertex->v * vertex_z;
  } while (corner < 3);
  u_delta1 = gradients->u_over_z1 - gradients->u_over_z2;
  u_delta0 = gradients->u_over_z0 - gradients->u_over_z2;
  u_cross_x = u_delta1 * (triangle->y0 - triangle->y2) - u_delta0 * (triangle->y1 - triangle->y2);
  u_cross_y = u_delta1 * (triangle->x0 - triangle->x2) - u_delta0 * (triangle->x1 - triangle->x2);
  u_product_x = (unsigned long long)(unsigned int)u_cross_x * (unsigned long long)(unsigned int)inverse_area;
  gradients->du_over_z_dx =
      (u_cross_x * (inverse_area >> 31) + ((u_cross_x >> 31) * inverse_area + (int)(u_product_x >> 32))) << 2 |
      (unsigned int)u_product_x >> 30;
  u_product_y = (unsigned long long)(unsigned int)u_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  gradients->du_over_z_dy =
      (u_cross_y * (negated_inverse >> 31) + ((u_cross_y >> 31) * negated_inverse + (int)(u_product_y >> 32))) << 2 |
      (unsigned int)u_product_y >> 30;
  v_delta1 = gradients->v_over_z1 - gradients->v_over_z2;
  v_delta0 = gradients->v_over_z0 - gradients->v_over_z2;
  v_cross_x = v_delta1 * (triangle->y0 - triangle->y2) - v_delta0 * (triangle->y1 - triangle->y2);
  v_cross_y = v_delta1 * (triangle->x0 - triangle->x2) - v_delta0 * (triangle->x1 - triangle->x2);
  v_product_x = (unsigned long long)(unsigned int)v_cross_x * (unsigned long long)(unsigned int)inverse_area;
  gradients->dv_over_z_dx =
      (v_cross_x * (inverse_area >> 31) + ((v_cross_x >> 31) * inverse_area + (int)(v_product_x >> 32))) << 2 |
      (unsigned int)v_product_x >> 30;
  v_product_y = (unsigned long long)(unsigned int)v_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  gradients->dv_over_z_dy =
      (v_cross_y * (negated_inverse >> 31) + ((v_cross_y >> 31) * negated_inverse + (int)(v_product_y >> 32))) << 2 |
      (unsigned int)v_product_y >> 30;
  gradients->du_dx = (long long)((triangle->u1 - triangle->u2) * (triangle->y0 - triangle->y2) -
                                 (triangle->u0 - triangle->u2) * (triangle->y1 - triangle->y2)) *
                         (long long)inverse_area >>
                     14;
  gradients->dv_dx = (long long)((triangle->v1 - triangle->v2) * (triangle->y0 - triangle->y2) -
                                 (triangle->v0 - triangle->v2) * (triangle->y1 - triangle->y2)) *
                         (long long)inverse_area >>
                     14;
}

void TriangleGradients_SetupPerspectiveWithArea(TriangleGradients *gradients, ScreenTriangle *triangle,
                                                RenderContext *unused_state, int inverse_area) {
  int z0;
  int z1;
  int z2;
  int dz1;
  int dz0;
  int z_cross_x;
  int negated_inverse;
  int z_cross_y;
  unsigned int scaled_cross_x;
  unsigned int scaled_cross_y;
  long long product_x;
  int z_gradient_x;
  long long product_y;
  int z_gradient_y;
  int corner;
  ScreenVertex *vertex;
  int vertex_z;
  Column *column;
  int u_delta1;
  int u_delta0;
  int u_cross_x;
  int u_cross_y;
  long long u_product_x;
  long long u_product_y;
  int v_delta1;
  int v_delta0;
  int v_cross_x;
  int v_cross_y;
  long long v_product_x;
  long long v_product_y;

  z0 = triangle->z0;
  gradients->z0 = z0;
  z1 = triangle->z1;
  gradients->z1 = z1;
  z2 = triangle->z2;
  gradients->z2 = z2;
  dz1 = z1 - z2;
  dz0 = z0 - z2;
  z_cross_x = dz1 * (triangle->y0 - triangle->y2) - dz0 * (triangle->y1 - triangle->y2);
  negated_inverse = -inverse_area;
  z_cross_y = dz1 * (triangle->x0 - triangle->x2) - dz0 * (triangle->x1 - triangle->x2);
  scaled_cross_x = z_cross_x * 0x10000;
  scaled_cross_y = z_cross_y * 0x10000;
  product_x = (unsigned long long)scaled_cross_x * (unsigned long long)(unsigned int)inverse_area;
  z_gradient_x = (scaled_cross_x * (inverse_area >> 31) +
                  (((z_cross_x >> 31) << 16 | (unsigned int)z_cross_x >> 16) * inverse_area + (int)(product_x >> 32)))
                     << 2 |
                 (unsigned int)product_x >> 30;
  gradients->dz_dx = z_gradient_x;
  product_y = (unsigned long long)scaled_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  z_gradient_y =
      (scaled_cross_y * (negated_inverse >> 31) +
       (((z_cross_y >> 31) << 16 | (unsigned int)z_cross_y >> 16) * negated_inverse + (int)(product_y >> 32)))
          << 2 |
      (unsigned int)product_y >> 30;
  gradients->dz_dy = z_gradient_y;
  gradients->perspective_dz_dx = z_gradient_x;
  gradients->perspective_dz_dy = z_gradient_y;
  corner = 0;
  do {
    vertex = (ScreenVertex *)((int)triangle + corner * 48);
    vertex_z = vertex->z;
    column = (Column *)((int)gradients + corner * 4);
    column->z = vertex_z;
    corner++;
    column->u_over_z = vertex->u * vertex_z;
    column->v_over_z = vertex->v * vertex_z;
  } while (corner < 3);
  u_delta1 = gradients->u_over_z1 - gradients->u_over_z2;
  u_delta0 = gradients->u_over_z0 - gradients->u_over_z2;
  u_cross_x = u_delta1 * (triangle->y0 - triangle->y2) - u_delta0 * (triangle->y1 - triangle->y2);
  u_cross_y = u_delta1 * (triangle->x0 - triangle->x2) - u_delta0 * (triangle->x1 - triangle->x2);
  u_product_x = (unsigned long long)(unsigned int)u_cross_x * (unsigned long long)(unsigned int)inverse_area;
  gradients->du_over_z_dx =
      (u_cross_x * (inverse_area >> 31) + ((u_cross_x >> 31) * inverse_area + (int)(u_product_x >> 32))) << 2 |
      (unsigned int)u_product_x >> 30;
  u_product_y = (unsigned long long)(unsigned int)u_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  gradients->du_over_z_dy =
      (u_cross_y * (negated_inverse >> 31) + ((u_cross_y >> 31) * negated_inverse + (int)(u_product_y >> 32))) << 2 |
      (unsigned int)u_product_y >> 30;
  v_delta1 = gradients->v_over_z1 - gradients->v_over_z2;
  v_delta0 = gradients->v_over_z0 - gradients->v_over_z2;
  v_cross_x = v_delta1 * (triangle->y0 - triangle->y2) - v_delta0 * (triangle->y1 - triangle->y2);
  v_cross_y = v_delta1 * (triangle->x0 - triangle->x2) - v_delta0 * (triangle->x1 - triangle->x2);
  v_product_x = (unsigned long long)(unsigned int)v_cross_x * (unsigned long long)(unsigned int)inverse_area;
  gradients->dv_over_z_dx =
      (v_cross_x * (inverse_area >> 31) + ((v_cross_x >> 31) * inverse_area + (int)(v_product_x >> 32))) << 2 |
      (unsigned int)v_product_x >> 30;
  v_product_y = (unsigned long long)(unsigned int)v_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  gradients->dv_over_z_dy =
      (v_cross_y * (negated_inverse >> 31) + ((v_cross_y >> 31) * negated_inverse + (int)(v_product_y >> 32))) << 2 |
      (unsigned int)v_product_y >> 30;
}

void TriangleGradients_SetupShaded(TriangleGradients *gradients, ScreenTriangle *triangle, RenderContext *unused_state,
                                   int unused_cross) {
  int area;
  int inverse_area;
  int negated_inverse;
  int z0;
  int dx0;
  int dx1;
  int y2;
  int dy0;
  int y1;
  int dy1;
  int z1;
  int z2;
  int dz1;
  int dz0;
  int z_cross_x;
  int z_cross_y;
  unsigned int scaled_cross_x;
  unsigned int scaled_cross_y;
  long long product_x;
  int z_gradient_x;
  long long product_y;
  int z_gradient_y;
  int red0;
  int green0;
  int blue0;
  int red1;
  int green1;
  int blue1;
  int red2;
  int red_delta1;
  int green2;
  int red_delta0;
  int blue2;
  int green_delta1;
  int green_delta0;
  int blue_delta1;
  int blue_delta0;

  area = (triangle->x1 - triangle->x2) * (triangle->y0 - triangle->y2) -
         (triangle->x0 - triangle->x2) * (triangle->y1 - triangle->y2);
  gradients->area = area;
  if (area == 0) {
    return;
  }
  inverse_area = 0x40000000 / area;
  negated_inverse = -inverse_area;
  z0 = triangle->z0;
  dx0 = triangle->x0 - triangle->x2;
  dx1 = triangle->x1 - triangle->x2;
  y2 = triangle->y2;
  dy0 = triangle->y0 - y2;
  y1 = triangle->y1;
  gradients->z0 = z0;
  dy1 = y1 - y2;
  z1 = triangle->z1;
  gradients->z1 = z1;
  z2 = triangle->z2;
  gradients->z2 = z2;
  dz1 = z1 - z2;
  dz0 = z0 - z2;
  z_cross_x = dz1 * (triangle->y0 - triangle->y2) - dz0 * (triangle->y1 - triangle->y2);
  z_cross_y = dz1 * (triangle->x0 - triangle->x2) - dz0 * (triangle->x1 - triangle->x2);
  scaled_cross_x = z_cross_x * 0x10000;
  scaled_cross_y = z_cross_y * 0x10000;
  product_x = (unsigned long long)scaled_cross_x * (unsigned long long)(unsigned int)inverse_area;
  z_gradient_x = (scaled_cross_x * (inverse_area >> 31) +
                  (((z_cross_x >> 31) << 16 | (unsigned int)z_cross_x >> 16) * inverse_area + (int)(product_x >> 32)))
                     << 2 |
                 (unsigned int)product_x >> 30;
  gradients->dz_dx = z_gradient_x;
  product_y = (unsigned long long)scaled_cross_y * (unsigned long long)(unsigned int)negated_inverse;
  z_gradient_y =
      (scaled_cross_y * (negated_inverse >> 31) +
       (((z_cross_y >> 31) << 16 | (unsigned int)z_cross_y >> 16) * negated_inverse + (int)(product_y >> 32)))
          << 2 |
      (unsigned int)product_y >> 30;
  gradients->dz_dy = z_gradient_y;
  gradients->perspective_dz_dy = z_gradient_y;
  gradients->perspective_dz_dx = z_gradient_x;
  red0 = triangle->red0;
  gradients->red0 = (signed char)red0;
  green0 = triangle->green0;
  gradients->green0 = (signed char)green0;
  blue0 = triangle->blue0;
  gradients->blue0 = (signed char)blue0;
  red1 = triangle->red1;
  gradients->red1 = (signed char)red1;
  green1 = triangle->green1;
  gradients->green1 = (signed char)green1;
  blue1 = triangle->blue1;
  gradients->blue1 = (signed char)blue1;
  red2 = triangle->red2 & 255;
  *(signed char *)&gradients->red2 = AT(signed char, triangle, 132);
  red_delta1 = (red1 & 255) - red2;
  green2 = triangle->green2 & 255;
  *(signed char *)&gradients->green2 = AT(signed char, triangle, 136);
  red_delta0 = (red0 & 255) - red2;
  blue2 = triangle->blue2 & 255;
  *(signed char *)&gradients->blue2 = AT(signed char, triangle, 140);
  gradients->dred_dx = (long long)(red_delta1 * dy0 - red_delta0 * dy1) * (long long)inverse_area >> 14;
  gradients->dred_dy = (long long)(red_delta1 * dx0 - red_delta0 * dx1) * (long long)negated_inverse >> 14;
  green_delta1 = (green1 & 255) - green2;
  green_delta0 = (green0 & 255) - green2;
  gradients->dgreen_dx = (long long)(green_delta1 * dy0 - green_delta0 * dy1) * (long long)inverse_area >> 14;
  gradients->dgreen_dy = (long long)(green_delta1 * dx0 - green_delta0 * dx1) * (long long)negated_inverse >> 14;
  blue_delta1 = (blue1 & 255) - blue2;
  blue_delta0 = (blue0 & 255) - blue2;
  gradients->dblue_dx = (long long)(blue_delta1 * dy0 - blue_delta0 * dy1) * (long long)inverse_area >> 14;
  gradients->dblue_dy = (long long)(blue_delta1 * dx0 - blue_delta0 * dx1) * (long long)negated_inverse >> 14;
}

void Raster_DrawBlendedSpans(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Texture13 *texture,
                             unsigned short *colour_buffer, int unused_value, unsigned short *depth_buffer,
                             SoftwareRenderer *renderer) {
  int pitch;
  short *texels;
  unsigned char *alphas;
  int left_step;
  int left_x;
  int row_offset;
  int span;
  int right_step;
  int depth_step_x;
  int u_step_x;
  int v_step_x;
  int u_step_y;
  int v_step_y;
  int depth_step_y;
  int u;
  int v;
  int row_depth;
  int v_shift;
  int rows;
  int u_shift;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_span;
  int count;
  int pixel_v;
  int pixel_u;
  int texel;
  int depth;
  unsigned int inverse_alpha;
  unsigned short colour;
  int red;
  int inverse_scale;
  int green;
  int blue;

  pitch = (int)renderer->width;
  texels = texture->texels;
  alphas = texture->alphas;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  depth_step_x = gradients->depth_step;
  u_step_x = gradients->u_step;
  v_step_x = gradients->v_step;
  u_step_y = left_edge->left_u_step;
  v_step_y = left_edge->left_v_step;
  depth_step_y = left_edge->left_depth_step;
  u = left_edge->left_u;
  v = left_edge->left_v;
  row_depth = left_edge->left_depth;
  v_shift = texture->v_shift;
  rows = left_edge->unknown_c - 1;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &colour_buffer[offset];
    depth_pixel = &depth_buffer[offset];
    next_span = span + (right_step - left_step);
    count = ((span + 65535) >> 16) - 1;
    pixel_v = v;
    pixel_u = u;
    depth = row_depth;
    for (; count != -1; count--) {
      texel = (v_mask & (pixel_v >> v_shift)) + ((pixel_u >> 16 >> u_shift) & u_mask);
      if (*depth_pixel > depth) {
        inverse_alpha = 255 - alphas[texel];
        colour = texels[texel];
        red = (unsigned int)colour >> 11;
        inverse_scale = inverse_alpha >> 3;
        green = (unsigned int)(colour * 0x200000) >> 26;
        blue = colour & 31;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * inverse_scale + (red * 32 - red) >> 5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) + (green * 64 - green) >> 6 << 5) |
            (short)((unsigned int)((*pixel & 31) * inverse_scale + (blue * 32 - blue)) >> 5);
        *(short *)&*depth_pixel = depth;
      }
      pixel = &pixel[1];
      pixel_u += u_step_x;
      depth_pixel = &depth_pixel[1];
      pixel_v += v_step_x;
      depth += depth_step_x;
    }
    left_x += left_step;
    row_offset += pitch;
    u += u_step_y;
    v += v_step_y;
    row_depth += depth_step_y;
    rows--;
    span = next_span;
  } while (rows != -1);
}

void Raster_DrawFlatSpans(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, short *colour_buffer,
                          int unused_value, unsigned short *depth_buffer, SoftwareRenderer *renderer) {
  int pitch;
  int left_step;
  int left_x;
  int row_offset;
  int right_step;
  int span;
  int depth_step_x;
  int depth_step_y;
  int red;
  int green;
  int blue;
  int row_depth;
  int rows;
  int offset;
  short *pixel;
  unsigned short *depth_pixel;
  int count;
  int depth;

  pitch = (int)renderer->width;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  right_step = right_edge->right_x_step;
  span = right_edge->unknown_0 - left_x;
  depth_step_x = gradients->depth_step;
  depth_step_y = left_edge->left_depth_step;
  red = left_edge->left_red;
  green = left_edge->left_green;
  blue = left_edge->left_blue;
  row_depth = left_edge->left_depth;
  rows = left_edge->unknown_c - 1;
  if (rows == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &colour_buffer[offset];
    depth_pixel = &depth_buffer[offset];
    count = ((span + 65535) >> 16) - 1;
    span += right_step - left_step;
    depth = row_depth;
    for (; count != -1; count--) {
      if (*depth_pixel > depth) {
        *pixel = (short)((unsigned int)((red + 32767) << 8) >> 27 << 11) |
                 (short)((unsigned int)((green + 32767) << 8) >> 26 << 5) |
                 (short)((unsigned int)((blue + 32767) << 8) >> 27);
        *(short *)&*depth_pixel = depth;
      }
      depth_pixel = &depth_pixel[1];
      depth += depth_step_x;
      pixel = &pixel[1];
    }
    rows--;
    left_x += left_step;
    row_offset += pitch;
    row_depth += depth_step_y;
  } while (rows != -1);
}

void Raster_DrawPerspectiveAlphaSpans(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge,
                                      Texture16 *texture, unsigned short *colour_buffer, int unused_value,
                                      int unused_extra, SoftwareRenderer *renderer) {
  int pitch;
  short *texels;
  signed char *alphas;
  int left_step;
  int left_x;
  int row_offset;
  int span;
  int right_step;
  int u_step_x;
  int v_step_x;
  int w_step_x;
  int u_step_y;
  int v_step_y;
  int w_step_y;
  int row_u;
  int rows;
  int row_v;
  int row_w;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  unsigned short *pixel;
  int next_span;
  int count;
  int u;
  int w;
  int v;
  int texel;
  unsigned char alpha;
  unsigned int inverse_alpha;
  unsigned short colour;
  int alpha_scale;
  int inverse_scale;

  pitch = (int)renderer->width;
  texels = texture->texels;
  alphas = texture->alphas;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  u_step_x = gradients->u_over_w_step;
  v_step_x = gradients->v_over_w_step;
  w_step_x = gradients->inv_w_step;
  u_step_y = left_edge->u_row_step;
  v_step_y = left_edge->v_row_step;
  w_step_y = left_edge->left_inv_w_step;
  row_u = left_edge->left_u_over_w;
  rows = left_edge->unknown_c - 1;
  row_v = left_edge->left_v_over_w;
  row_w = left_edge->left_inv_w;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows == -1) {
    return;
  }
  do {
    pixel = &colour_buffer[row_offset + (left_x >> 16)];
    next_span = span + (right_step - left_step);
    count = ((span + 65535) >> 16) - 1;
    u = row_u;
    w = row_w;
    v = row_v;
    for (; count != -1; count--) {
      texel = ((v / w * 0x10000 >> v_shift) & v_mask) + ((short)(u / w) >> u_shift & u_mask);
      alpha = alphas[texel];
      inverse_alpha = 255 - alpha;
      if (alpha != 0) {
        colour = texels[texel];
        alpha_scale = (unsigned int)alpha >> 3;
        inverse_scale = inverse_alpha >> 3;
        *(short *)&*pixel =
            (short)(((unsigned int)*pixel >> 11) * inverse_scale + alpha_scale * ((unsigned int)colour >> 11) >>
                    5 << 11) |
            (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                        ((unsigned int)alpha >> 2) * ((unsigned int)(colour * 0x200000) >> 26) >>
                    6 << 5) |
            (short)((unsigned int)((*pixel & 31) * inverse_scale + alpha_scale * (colour & 31)) >> 5);
      }
      pixel = &pixel[1];
      u += u_step_x;
      v += v_step_x;
      w += w_step_x;
    }
    left_x += left_step;
    row_offset += pitch;
    row_u += u_step_y;
    row_v += v_step_y;
    row_w += w_step_y;
    rows--;
    span = next_span;
  } while (rows != -1);
}

// Fills a triangle with a correctly foreshortened texture, skipping the see-through colour.
void Raster_DrawPerspectiveKeyedSpans(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Pistol *texture,
                                      ColourBuffer *colour_buffer, Renderer11 *renderer, DepthBuffer *depth_buffer,
                                      Entity *target) {
  int pitch;
  short *texels;
  int left_step;
  int span;
  int right_step;
  int depth_step_x;
  int u_step_x;
  int v_step_x;
  int u_step_y;
  int v_step_y;
  int depth_step_y;
  int *depth_start;
  EdgeValues *edge_values;
  int u_shift;
  int v_shift;
  int u_mask;
  int v_mask;
  unsigned short key_colour;
  int left_x;
  int row_offset;
  int row_u;
  int row_v;
  int row_depth;
  int rows;
  int offset;
  int next_span;
  int count;
  int depth_address;
  int colour_address;
  int u;
  int remaining;
  int v;
  int depth;
  unsigned int depth_value;
  int reciprocal;
  unsigned short texel;

  pitch = target->state_id;
  texels = (short *)texture->texels;
  left_step = left_edge->left_x_step;
  span = right_edge->unknown_0 - left_edge->left_x;
  right_step = right_edge->right_x_step;
  depth_step_x = gradients->depth_step;
  u_step_x = gradients->u_over_w_step;
  v_step_x = gradients->v_over_w_step;
  u_step_y = left_edge->u_row_step;
  v_step_y = left_edge->v_row_step;
  depth_step_y = left_edge->left_depth_step;
  depth_start = &left_edge->left_depth;
  edge_values = (EdgeValues *)&depth_start[4];
  u_shift = texture->v_shift;
  v_shift = texture->u_shift;
  u_mask = texture->v_mask;
  v_mask = texture->u_mask;
  key_colour = renderer->key_colour;
  left_x = left_edge->left_x - left_step;
  row_offset = left_edge->unknown_8 * pitch - pitch;
  row_u = edge_values->unknown_0 - u_step_y;
  row_v = edge_values->unknown_8 - v_step_y;
  row_depth = *depth_start - depth_step_y;
  rows = left_edge->unknown_c - 1;
  if (rows == -1) {
    return;
  }
  do {
    left_x += left_step;
    row_offset += pitch;
    row_u += u_step_y;
    row_v += v_step_y;
    row_depth += depth_step_y;
    offset = row_offset + (left_x >> 16);
    next_span = span + (right_step - left_step);
    count = (span + 65535) >> 16;
    if (count != 0) {
      depth_address = (int)depth_buffer + offset * 2 - 2;
      colour_address = (int)colour_buffer + offset * 2 - 2;
      u = row_u - u_step_x;
      remaining = count - 1;
      v = row_v - v_step_x;
      depth = row_depth - depth_step_x;
      do {
        depth_value = (unsigned int)((depth >> 16) * 0x10000) >> 16;
        u += u_step_x;
        colour_address += 2;
        v += v_step_x;
        depth += depth_step_x;
        depth_address += 2;
        if (*(unsigned short *)depth_address < depth_value) {
          reciprocal = *(int *)(reciprocal_table + depth_value * 4);
          texel = texels[((int)((long long)v * (long long)reciprocal >> 15) >> u_shift & u_mask) +
                         ((int)((long long)u * (long long)reciprocal >> 15) >> 16 >> v_shift & v_mask)];
          if (texel != key_colour) {
            *(unsigned short *)colour_address = texel;
            *(short *)depth_address = depth_value;
          }
        }
        remaining--;
      } while (remaining != -1);
    }
    rows--;
    span = next_span;
  } while (rows != -1);
}

// Fills a triangle with a see-through texture tinted by a colour, hiding what is behind other things.
void Raster_DrawTintedSpans(Gradients *gradients, LeftEdge *left_edge, RightEdge *right_edge, Texture8 *texture,
                            unsigned short *colour_buffer, int unused_value, unsigned short *depth_buffer,
                            SoftwareRenderer *renderer) {
  int pitch;
  short *texels;
  signed char *alphas;
  int left_step;
  int left_x;
  int row_offset;
  int span;
  int right_step;
  int depth_step_x;
  int u_step_x;
  int v_step_x;
  int u_step_y;
  int v_step_y;
  int depth_step_y;
  int u;
  int v;
  int tint_red;
  int tint_green;
  int tint_blue;
  int row_depth;
  int v_shift;
  int u_shift;
  int rows;
  int v_mask;
  int u_mask;
  int offset;
  unsigned short *pixel;
  unsigned short *depth_pixel;
  int next_span;
  int count;
  int pixel_v;
  int pixel_u;
  int texel;
  int depth;
  unsigned short colour;
  unsigned char alpha;
  unsigned int inverse_alpha;
  int alpha_scale;
  int inverse_scale;

  pitch = (int)renderer->width;
  texels = texture->texels;
  alphas = texture->alphas;
  left_step = left_edge->left_x_step;
  left_x = left_edge->left_x;
  row_offset = left_edge->unknown_8 * pitch;
  span = right_edge->unknown_0 - left_x;
  right_step = right_edge->right_x_step;
  depth_step_x = gradients->depth_step;
  u_step_x = gradients->u_step;
  v_step_x = gradients->v_step;
  u_step_y = left_edge->left_u_step;
  v_step_y = left_edge->left_v_step;
  depth_step_y = left_edge->left_depth_step;
  u = left_edge->left_u;
  v = left_edge->left_v;
  tint_red = left_edge->left_red;
  tint_green = left_edge->left_green;
  tint_blue = left_edge->left_blue;
  row_depth = left_edge->left_depth;
  v_shift = texture->v_shift;
  u_shift = texture->u_shift;
  rows = left_edge->unknown_c - 1;
  v_mask = texture->v_mask;
  u_mask = texture->u_mask;
  if (rows == -1) {
    return;
  }
  do {
    offset = row_offset + (left_x >> 16);
    pixel = &colour_buffer[offset];
    depth_pixel = &depth_buffer[offset];
    next_span = span + (right_step - left_step);
    count = ((span + 65535) >> 16) - 1;
    pixel_v = v;
    pixel_u = u;
    depth = row_depth;
    for (; count != -1; count--) {
      texel = (v_mask & (pixel_v >> v_shift)) + ((pixel_u >> 16 >> u_shift) & u_mask);
      if (*depth_pixel > depth) {
        colour = texels[texel];
        alpha = alphas[texel];
        inverse_alpha = 255 - alpha;
        if (alpha != 0) {
          alpha_scale = (unsigned int)alpha >> 3;
          inverse_scale = inverse_alpha >> 3;
          *(short *)&*pixel =
              (short)(((unsigned int)*pixel >> 11) * inverse_scale +
                          alpha_scale *
                              (((unsigned int)((tint_red + 32767) << 8) >> 27) * ((unsigned int)colour >> 11) >> 5) >>
                      5 << 11) |
              (short)(((unsigned int)(*pixel * 0x200000) >> 26) * (inverse_alpha >> 2) +
                          ((unsigned int)alpha >> 2) * (((unsigned int)((tint_green + 32767) << 8) >> 26) *
                                                            ((unsigned int)(colour * 0x200000) >> 26) >>
                                                        6) >>
                      6 << 5) |
              (short)((*pixel & 31) * inverse_scale +
                          alpha_scale * (((unsigned int)((tint_blue + 32767) << 8) >> 27) * (colour & 31) >> 5) >>
                      5);
        }
        *(short *)&*depth_pixel = depth;
      }
      pixel = &pixel[1];
      pixel_u += u_step_x;
      depth_pixel = &depth_pixel[1];
      pixel_v += v_step_x;
      depth += depth_step_x;
    }
    left_x += left_step;
    row_offset += pitch;
    u += u_step_y;
    v += v_step_y;
    row_depth += depth_step_y;
    rows--;
    span = next_span;
  } while (rows != -1);
}

// Sets up one side of a triangle: where it starts and how values change per row.
void TriangleEdge_Initialise(Edge *edge, Triangle2 *triangle, EdgePoint *points, int top_index, int bottom_index) {
  EdgePoint *top_point;
  int top_y;
  EdgePoint *bottom_point;
  int height;
  int bottom_y;
  int start_y;
  int top_x;
  int bottom_x;
  int x_step;
  TopVertex *top_vertex;
  int small_step;
  Triangle2 *vertex_colours;
  int step_sign;
  unsigned int step_low;
  int scale_sign;
  unsigned int scale_low;
  long long product;

  top_point = (EdgePoint *)((int)points + top_index * 48);
  top_y = top_point->top_y;
  bottom_point = (EdgePoint *)((int)points + bottom_index * 48);
  edge->top_y = top_y;
  height = bottom_point->top_y - top_y;
  edge->height = height;
  if (height == 0) {
    return;
  }
  bottom_y = bottom_point->top_y;
  start_y = top_point->top_y;
  top_x = *(int *)((int)points + top_index * 48);
  bottom_x = *(int *)((int)points + bottom_index * 48);
  edge->left_x = top_x * 0x10000;
  x_step = (bottom_x - top_x) * 0x10000 / (bottom_y - start_y);
  edge->x_step = x_step;
  top_vertex = (TopVertex *)((int)triangle + top_index * 4);
  edge->unknown_50 = top_vertex->unknown_78 * 0x10000;
  small_step = x_step >> 6;
  edge->unknown_54 = (int)&triangle->unknown_9c[small_step * (triangle->unknown_98 >> 6) >> 10];
  edge->unknown_58 = top_vertex->unknown_84 * 0x10000;
  edge->unknown_5c = (int)&triangle->unknown_a4[small_step * (triangle->unknown_a0 >> 6) >> 10];
  edge->unknown_48 = top_vertex->unknown_6c * 0x10000;
  edge->unknown_4c = (int)&triangle->unknown_94[small_step * (triangle->unknown_90 >> 6) >> 10];
  vertex_colours = (Triangle2 *)((int)triangle + top_index);
  edge->unknown_20 = vertex_colours->unknown_1c * 0x10000;
  edge->unknown_24 = (int)&triangle->unknown_48[small_step * (triangle->unknown_44 >> 6) >> 10];
  edge->unknown_28 = vertex_colours->unknown_1f * 0x10000;
  edge->unknown_2c = (int)&triangle->unknown_50[small_step * (triangle->unknown_4c >> 6) >> 10];
  edge->unknown_30 = vertex_colours->unknown_22 * 0x10000;
  edge->unknown_34 = (int)&triangle->unknown_58[small_step * (triangle->unknown_54 >> 6) >> 10];
  edge->unknown_38 = vertex_colours->unknown_25 * 0x10000;
  edge->unknown_3c = (int)&triangle->unknown_60[small_step * (triangle->unknown_5c >> 6) >> 10];
  step_sign = x_step >> 31;
  edge->unknown_40 = top_vertex->unknown_28;
  step_low = (unsigned int)x_step >> 1 | (step_sign << 31);
  scale_sign = triangle->unknown_64 >> 31;
  scale_low = (*(unsigned int *)&triangle->unknown_64 >> 1) | (scale_sign << 31);
  product = (unsigned long long)scale_low * (unsigned long long)step_low;
  edge->unknown_44 = ((scale_low * (step_sign >> 1) + ((scale_sign >> 1) * step_low + (int)(product >> 32))) << 18 |
                      (unsigned int)product >> 14) +
                     triangle->unknown_68;
}

void TriangleEdge_SetupShaded(Edge *edge, Gradients *gradients, EdgePoint *points, int from_index, int to_index) {
  EdgePoint *from;
  int top_y;
  EdgePoint *to;
  int height;
  int end_y;
  int start_y;
  int start_x;
  int end_x;
  int x_step;
  Gradients *channels;
  int step_small;

  from = (EdgePoint *)((int)points + from_index * 48);
  top_y = from->top_y;
  to = (EdgePoint *)((int)points + to_index * 48);
  edge->top_y = top_y;
  height = to->top_y - top_y;
  edge->height = height;
  if (height == 0) {
    return;
  }
  end_y = to->top_y;
  start_y = from->top_y;
  start_x = *(int *)((int)points + from_index * 48);
  end_x = *(int *)((int)points + to_index * 48);
  edge->left_x = start_x * 0x10000;
  x_step = (end_x - start_x) * 0x10000 / (end_y - start_y);
  channels = (Gradients *)((int)gradients + from_index);
  edge->x_step = x_step;
  step_small = x_step >> 6;
  edge->unknown_20 = channels->first_red * 0x10000;
  edge->unknown_24 = gradients->unknown_48 + (step_small * (gradients->red_step >> 6) >> 10) * 64;
  edge->unknown_28 = channels->first_green * 0x10000;
  edge->unknown_2c = gradients->unknown_50 + (step_small * (gradients->green_step >> 6) >> 10) * 64;
  edge->unknown_30 = channels->first_blue_word * 0x10000;
  edge->unknown_34 = gradients->unknown_58 + (step_small * (gradients->blue_step >> 6) >> 10) * 64;
  edge->unknown_38 = channels->unknown_25 * 0x10000;
  edge->unknown_3c = (int)&gradients->unknown_60[step_small * (gradients->alpha_step >> 6) >> 10];
}

void TriangleEdge_SetupShadedTextured(Edge *edge, Gradients *gradients, EdgePoint *points, int from_index,
                                      int to_index) {
  EdgePoint *from;
  int top_y;
  EdgePoint *to;
  int height;
  int end_y;
  int start_y;
  int start_x;
  int end_x;
  int x_step;
  Attributes *attributes;
  int step_small;
  Gradients *channels;
  int sign;
  unsigned int half_step;
  int depth_sign;
  unsigned int half_depth;
  long long product;

  from = (EdgePoint *)((int)points + from_index * 48);
  top_y = from->top_y;
  to = (EdgePoint *)((int)points + to_index * 48);
  edge->top_y = top_y;
  height = to->top_y - top_y;
  edge->height = height;
  if (height == 0) {
    return;
  }
  end_y = to->top_y;
  start_y = from->top_y;
  start_x = *(int *)((int)points + from_index * 48);
  end_x = *(int *)((int)points + to_index * 48);
  edge->left_x = start_x * 0x10000;
  x_step = (end_x - start_x) * 0x10000 / (end_y - start_y);
  edge->x_step = x_step;
  attributes = (Attributes *)((int)gradients + from_index * 4);
  edge->row_u = attributes->unknown_4 * 0x10000;
  step_small = x_step >> 6;
  edge->row_du = (int)&gradients->unknown_38[step_small * (gradients->u_step >> 6) >> 10];
  edge->row_v = attributes->unknown_10 * 0x10000;
  edge->row_dv = (int)&gradients->unknown_40[step_small * (gradients->v_step >> 6) >> 10];
  channels = (Gradients *)((int)gradients + from_index);
  edge->unknown_20 = channels->first_red * 0x10000;
  edge->unknown_24 = gradients->unknown_48 + (step_small * (gradients->red_step >> 6) >> 10) * 64;
  edge->unknown_28 = channels->first_green * 0x10000;
  edge->unknown_2c = gradients->unknown_50 + (step_small * (gradients->green_step >> 6) >> 10) * 64;
  edge->unknown_30 = channels->first_blue_word * 0x10000;
  edge->unknown_34 = gradients->unknown_58 + (step_small * (gradients->blue_step >> 6) >> 10) * 64;
  edge->unknown_40 = attributes->unknown_28 * 0x10000;
  sign = x_step >> 31;
  half_step = (unsigned int)x_step >> 1 | (sign << 31);
  depth_sign = gradients->depth_step >> 31;
  half_depth = (*(unsigned int *)&gradients->depth_step >> 1) | (depth_sign << 31);
  product = (unsigned long long)half_depth * (unsigned long long)half_step;
  edge->unknown_44 = ((half_depth * (sign >> 1) + ((depth_sign >> 1) * half_step + (int)(product >> 32))) << 18 |
                      (unsigned int)product >> 14) +
                     gradients->unknown_68;
}

void TriangleEdge_SetupTextured(Edge *edge, Gradients *gradients, EdgePoint *points, int from_index, int to_index) {
  EdgePoint *from;
  int top_y;
  EdgePoint *to;
  int height;
  int end_y;
  int start_y;
  int start_x;
  int end_x;
  int x_step;
  Attributes *attributes;
  int step_small;
  int sign;
  unsigned int half_step;
  int depth_sign;
  unsigned int half_depth;
  long long product;

  from = (EdgePoint *)((int)points + from_index * 48);
  top_y = from->top_y;
  to = (EdgePoint *)((int)points + to_index * 48);
  edge->top_y = top_y;
  height = to->top_y - top_y;
  edge->height = height;
  if (height == 0) {
    return;
  }
  end_y = to->top_y;
  start_y = from->top_y;
  start_x = *(int *)((int)points + from_index * 48);
  end_x = *(int *)((int)points + to_index * 48);
  edge->left_x = start_x * 0x10000;
  x_step = (end_x - start_x) * 0x10000 / (end_y - start_y);
  attributes = (Attributes *)((int)gradients + from_index * 4);
  edge->x_step = x_step;
  edge->row_u = attributes->unknown_4 * 0x10000;
  step_small = x_step >> 6;
  edge->row_du = (int)&gradients->unknown_38[step_small * (gradients->u_step >> 6) >> 10];
  edge->row_v = attributes->unknown_10 * 0x10000;
  edge->row_dv = (int)&gradients->unknown_40[step_small * (gradients->v_step >> 6) >> 10];
  edge->unknown_40 = attributes->unknown_28 * 0x10000;
  sign = x_step >> 31;
  half_step = (unsigned int)x_step >> 1 | (sign << 31);
  depth_sign = gradients->depth_step >> 31;
  half_depth = (*(unsigned int *)&gradients->depth_step >> 1) | (depth_sign << 31);
  product = (unsigned long long)half_depth * (unsigned long long)half_step;
  edge->unknown_44 = ((half_depth * (sign >> 1) + ((depth_sign >> 1) * half_step + (int)(product >> 32))) << 18 |
                      (unsigned int)product >> 14) +
                     gradients->unknown_68;
}

void Renderer_SetEdgeFlag(RenderContext *renderer, int flag, int enable) {
  int old_flags;
  int flags_to_clear;
  RenderContext *selected;

  if (enable != 0) {
    old_flags = renderer->edge_set;
    renderer->edge_set = old_flags | flag;
  } else {
    flags_to_clear = renderer->edge_set;
    renderer->edge_set = flags_to_clear & ~flag;
  }
  selected = (RenderContext *)((int)renderer + renderer->edge_set * 4);
  renderer->step_routine = (Function)selected->unknown_5ab0;
  renderer->edge_routine = (Function)selected->unknown_58ac;
}

RenderContext *Renderer_SetSpanFlag(RenderContext *renderer, int flag, int enable) {
  int old_flags;
  int flags_to_clear;
  RenderContext *selected;

  if (enable != 0) {
    old_flags = renderer->span_set;
    renderer->span_set = old_flags | flag;
  } else {
    flags_to_clear = renderer->span_set;
    renderer->span_set = flags_to_clear & ~flag;
  }
  selected = (RenderContext *)*(int *)((int)renderer + renderer->span_set * 4 + 22184);
  renderer->span_routine = (Function)selected;
  return selected;
}

void AffineEdge_Setup(Edge *edge, Gradients *gradients, EdgePoint *points, int top_index, int bottom_index) {
  EdgePoint *top;
  int top_y;
  EdgePoint *bottom;
  int rows;
  int bottom_y;
  int start_y;
  int top_x;
  int bottom_x;
  int step_x;
  TopValues *top_values;
  int step_sixty_fourth;
  Gradients *top_bytes;

  top = (EdgePoint *)((int)points + top_index * 48);
  top_y = top->top_y;
  bottom = (EdgePoint *)((int)points + bottom_index * 48);
  edge->top_y = top_y;
  rows = bottom->top_y - top_y;
  edge->height = rows;
  if (rows == 0) {
    return;
  }
  bottom_y = bottom->top_y;
  start_y = top->top_y;
  top_x = *(int *)((int)points + top_index * 48);
  bottom_x = *(int *)((int)points + bottom_index * 48);
  edge->left_x = top_x * 0x10000;
  step_x = (bottom_x - top_x) * 0x10000 / (bottom_y - start_y);
  top_values = (TopValues *)((int)gradients + top_index * 4);
  edge->x_step = step_x;
  step_sixty_fourth = step_x >> 6;
  edge->row_u = top_values->unknown_4 * 0x10000;
  edge->row_du = (int)&gradients->unknown_38[step_sixty_fourth * (gradients->u_step >> 6) >> 10];
  edge->row_v = top_values->unknown_10 * 0x10000;
  edge->row_dv = (int)&gradients->unknown_40[step_sixty_fourth * (gradients->v_step >> 6) >> 10];
  top_bytes = (Gradients *)((int)gradients + top_index);
  edge->unknown_20 = top_bytes->first_red * 0x10000;
  edge->unknown_24 = gradients->unknown_48 + (step_sixty_fourth * (gradients->red_step >> 6) >> 10) * 64;
  edge->unknown_28 = top_bytes->first_green * 0x10000;
  edge->unknown_2c = gradients->unknown_50 + (step_sixty_fourth * (gradients->green_step >> 6) >> 10) * 64;
  edge->unknown_30 = top_bytes->first_blue_word * 0x10000;
  edge->unknown_34 = gradients->unknown_58 + (step_sixty_fourth * (gradients->blue_step >> 6) >> 10) * 64;
  edge->unknown_38 = top_bytes->unknown_25 * 0x10000;
  edge->unknown_3c = (int)&gradients->unknown_60[step_sixty_fourth * (gradients->alpha_step >> 6) >> 10];
}

void AppendClippedEdge(ClippedVertex *out_vertices, ClippedCorner *edge, int clip_result, int *count) {
  int used;
  int end_vertex;
  int destination;

  if (clip_result == 1) {
    return;
  }
  used = *count;
  end_vertex = (int)&edge[1];
  if (used == 0) {
    *count = 1;
    destination = (int)out_vertices;
    memcpy((void *)destination, edge, 32);
    used = *count;
  } else if (clip_result != 0) {
    if ((clip_result & 2) != 0) {
      *count = used + 1;
      destination = (int)&out_vertices[used];
      memcpy((void *)destination, edge, 32);
      used = *count;
    } else if ((clip_result & 4) == 0) {
      return;
    }
  }
  *count = used + 1;
  memcpy(&out_vertices[used], (const void *)end_vertex, 32);
}

int ClipEdgeNear(RenderContext *renderer, ClipEdge *edge, ClippedCorner *out, int near_depth) {
  int outside;
  int t;
  int y0;
  int y1;
  int red1;
  int u0;
  int u1;
  int green1;
  int v0;
  int v1;
  int red0;
  int green0;
  Tail *tail;
  int blue0;
  int blue1;
  int slot;
  ClippedCorner *corner;
  CornerTail *corner_tail;

  outside = 0;
  if (edge->unknown_8 < near_depth) {
    outside = 2;
    slot = 0;
  } else {
    memcpy(out, edge, 32);
    slot = 1;
  }
  if (edge->unknown_28 < near_depth) {
    outside |= 4;
  } else {
    memcpy(&out[1], &edge->unknown_20, 32);
    slot = 0;
  }
  if (outside == 0) {
    return 0;
  }
  if (outside == 6) {
    return 1;
  }
  t = (near_depth - edge->unknown_8) * 0x10000 / (edge->unknown_28 - edge->unknown_8);
  y0 = edge->y;
  y1 = edge->y_2;
  red1 = edge->red_2;
  u0 = edge->u;
  u1 = edge->u_2;
  green1 = edge->green_2;
  v0 = edge->v;
  v1 = edge->v_2;
  red0 = edge->red;
  green0 = edge->green;
  tail = (Tail *)((int)edge + 28);
  blue0 = tail->blue;
  blue1 = tail->blue_2;
  out[slot].unknown_0 = (int)((long long)(edge->unknown_20 - edge->unknown_0) * (long long)t >> 16) + edge->unknown_0;
  corner = &out[slot];
  corner->unknown_4 = (int)((long long)(y1 - y0) * (long long)t >> 16) + y0;
  corner->near_depth = near_depth;
  corner->corner_tail = (int)((long long)(u1 - u0) * (long long)t >> 16) + u0;
  corner_tail = (CornerTail *)&corner->corner_tail;
  corner_tail->unknown_4 = (int)((long long)(v1 - v0) * (long long)t >> 16) + v0;
  corner_tail->unknown_8 = red0 + ((red1 - red0) * t >> 16);
  corner_tail->unknown_c = green0 + ((green1 - green0) * t >> 16);
  corner_tail->unknown_10 = blue0 + ((blue1 - blue0) * t >> 16);
  return outside;
}

// Cuts a shape so nothing falls outside one edge of the screen.
int ClipPolygonToEdge(int edge, int vertex_count, int *out_count, int vertices, Triangle *output, Bounds *bounds) {
  EdgeState edge_state;
  int vertex_extra;
  Vec3 previous;
  int edge_storage[8];
  int vertex[4];
  int crossing[12];
  TestArguments test_arguments;
  EdgeArguments edge_arguments;
  int was_clipped;
  int first_slot;
  int i;
  int first_inside;
  int closing_slot;
  int is_inside;
  int kept_slot;
  int entering_slot;
  int destination;
  int leaving_slot;
  int after_slot;
  ImageSource *source;

  *out_count = 0;
  was_clipped = 0;
  memcpy(&previous, (const void *)vertices, 48);
  edge_state.edge_state = &edge_state;
  test_arguments.bounds = bounds;
  edge_arguments.edge = edge;
  memcpy(&edge_arguments, &edge_state, 32);
  if (IsInsideClipEdge(previous.x, previous.y, previous.z, vertex_extra, edge_arguments.triangle, edge_arguments.bounds,
                       edge_arguments.unknown_8, edge_arguments.unknown_c, edge_arguments.unknown_10,
                       edge_arguments.unknown_14, edge_arguments.unknown_18, edge_arguments.unknown_1c,
                       edge_arguments.edge, test_arguments.bounds) != 0) {
    first_slot = *out_count;
    *out_count = first_slot + 1;
    memcpy((void *)((int)output + first_slot * 48), &previous, 48);
  }
  edge_state.edge_storage = (int)edge_storage;
  for (i = 1; i < vertex_count; i++) {
    memcpy(vertex, (const void *)(vertices + i * 48), 48);
    test_arguments.bounds = bounds;
    edge_arguments.edge = edge;
    memcpy(&edge_arguments, (const void *)edge_state.edge_storage, 32);
    is_inside = IsInsideClipEdge(*vertex, vertex[1], vertex[2], vertex[3], edge_arguments.triangle,
                                 edge_arguments.bounds, edge_arguments.unknown_8, edge_arguments.unknown_c,
                                 edge_arguments.unknown_10, edge_arguments.unknown_14, edge_arguments.unknown_18,
                                 edge_arguments.unknown_1c, edge_arguments.edge, test_arguments.bounds);
    test_arguments.bounds = bounds;
    edge_arguments.edge = edge;
    memcpy(&edge_arguments, (const void *)AT(int, &edge_state, 36), 32);
    if (IsInsideClipEdge(previous.x, previous.y, previous.z, vertex_extra, edge_arguments.triangle,
                         edge_arguments.bounds, edge_arguments.unknown_8, edge_arguments.unknown_c,
                         edge_arguments.unknown_10, edge_arguments.unknown_14, edge_arguments.unknown_18,
                         edge_arguments.unknown_1c, edge_arguments.edge, test_arguments.bounds) != 0) {
      if (is_inside != 0) {
        kept_slot = *out_count;
        *out_count = kept_slot + 1;
        memcpy((void *)((int)output + kept_slot * 48), vertex, 48);
        was_clipped = 1;
      } else {
        test_arguments.bounds_2 = bounds;
        test_arguments.edge = edge;
        memcpy(&test_arguments, vertex, 48);
        memcpy(&edge_arguments, &vertex_extra, 36);
        IntersectClipEdge(
            (int)crossing, previous.x, previous.y, previous.z, edge_arguments.triangle, edge_arguments.bounds,
            edge_arguments.unknown_8, edge_arguments.unknown_c, edge_arguments.unknown_10, edge_arguments.unknown_14,
            edge_arguments.unknown_18, edge_arguments.unknown_1c, edge_arguments.edge, (int)test_arguments.bounds,
            test_arguments.unknown_4, test_arguments.unknown_8, test_arguments.unknown_c, test_arguments.unknown_10,
            test_arguments.unknown_14, test_arguments.unknown_18, test_arguments.unknown_1c, test_arguments.unknown_20,
            test_arguments.unknown_24, test_arguments.unknown_28, test_arguments.unknown_2c, test_arguments.edge,
            test_arguments.bounds_2);
        entering_slot = *out_count;
        *out_count = entering_slot + 1;
        destination = (int)output + entering_slot * 48;
        source = (ImageSource *)crossing;
        was_clipped = 1;
        memcpy((void *)destination, source, 48);
      }
    } else if (is_inside != 0) {
      test_arguments.bounds_2 = bounds;
      test_arguments.edge = edge;
      memcpy(&test_arguments, vertex, 48);
      memcpy(&edge_arguments, &vertex_extra, 36);
      leaving_slot = *out_count;
      *out_count = leaving_slot + 1;
      IntersectClipEdge(
          (int)output + leaving_slot * 48, previous.x, previous.y, previous.z, edge_arguments.triangle,
          edge_arguments.bounds, edge_arguments.unknown_8, edge_arguments.unknown_c, edge_arguments.unknown_10,
          edge_arguments.unknown_14, edge_arguments.unknown_18, edge_arguments.unknown_1c, edge_arguments.edge,
          (int)test_arguments.bounds, test_arguments.unknown_4, test_arguments.unknown_8, test_arguments.unknown_c,
          test_arguments.unknown_10, test_arguments.unknown_14, test_arguments.unknown_18, test_arguments.unknown_1c,
          test_arguments.unknown_20, test_arguments.unknown_24, test_arguments.unknown_28, test_arguments.unknown_2c,
          test_arguments.edge, test_arguments.bounds_2);
      after_slot = *out_count;
      *out_count = after_slot + 1;
      destination = (int)output + after_slot * 48;
      source = (ImageSource *)vertex;
      was_clipped = 1;
      memcpy((void *)destination, source, 48);
    }
    memcpy(&previous, vertex, 48);
  }
  memcpy(vertex, (const void *)vertices, 48);
  test_arguments.bounds = bounds;
  edge_arguments.edge = edge;
  memcpy(&edge_arguments, (const void *)edge_state.edge_storage, 32);
  first_inside = IsInsideClipEdge(*vertex, vertex[1], vertex[2], vertex[3], edge_arguments.triangle,
                                  edge_arguments.bounds, edge_arguments.unknown_8, edge_arguments.unknown_c,
                                  edge_arguments.unknown_10, edge_arguments.unknown_14, edge_arguments.unknown_18,
                                  edge_arguments.unknown_1c, edge_arguments.edge, test_arguments.bounds);
  test_arguments.bounds = bounds;
  edge_arguments.edge = edge;
  memcpy(&edge_arguments, (const void *)AT(int, &edge_state, 36), 32);
  if ((first_inside ^ IsInsideClipEdge(previous.x, previous.y, previous.z, vertex_extra, edge_arguments.triangle,
                                       edge_arguments.bounds, edge_arguments.unknown_8, edge_arguments.unknown_c,
                                       edge_arguments.unknown_10, edge_arguments.unknown_14, edge_arguments.unknown_18,
                                       edge_arguments.unknown_1c, edge_arguments.edge, test_arguments.bounds)) != 0) {
    test_arguments.bounds_2 = bounds;
    test_arguments.edge = edge;
    memcpy(&test_arguments, vertex, 48);
    memcpy(&edge_arguments, &vertex_extra, 36);
    closing_slot = *out_count;
    *out_count = closing_slot + 1;
    IntersectClipEdge(
        (int)output + closing_slot * 48, previous.x, previous.y, previous.z, edge_arguments.triangle,
        edge_arguments.bounds, edge_arguments.unknown_8, edge_arguments.unknown_c, edge_arguments.unknown_10,
        edge_arguments.unknown_14, edge_arguments.unknown_18, edge_arguments.unknown_1c, edge_arguments.edge,
        (int)test_arguments.bounds, test_arguments.unknown_4, test_arguments.unknown_8, test_arguments.unknown_c,
        test_arguments.unknown_10, test_arguments.unknown_14, test_arguments.unknown_18, test_arguments.unknown_1c,
        test_arguments.unknown_20, test_arguments.unknown_24, test_arguments.unknown_28, test_arguments.unknown_2c,
        test_arguments.edge, test_arguments.bounds_2);
  }
  return was_clipped;
}

int ClipTriangle(Bounds *bounds, Triangle *triangle, Triangle *output, int *out_count) {
  int scratch_polygon[84];
  int count;
  Test test;
  int corner_count;
  int empty_count;
  int result;

  test.unknown_20 = 4;
  test.bounds_2 = bounds;
  corner_count = 3;
  memcpy(&test, &triangle->corner_b.y, 32);
  if (IsInsideClipEdge(triangle->unknown_0, triangle->first_y, triangle->first_word, triangle->corner_b.x,
                       test.triangle, test.bounds, test.unknown_8, test.unknown_c, test.unknown_10, test.unknown_14,
                       test.unknown_18, test.unknown_1c, test.unknown_20, test.bounds_2) != 0) {
    test.unknown_20 = 4;
    test.bounds_2 = bounds;
    memcpy(&test, &triangle->second_word_3, 32);
    if (IsInsideClipEdge(triangle->unknown_30, triangle->second_y, triangle->second_word, triangle->second_word_2,
                         test.triangle, test.bounds, test.unknown_8, test.unknown_c, test.unknown_10, test.unknown_14,
                         test.unknown_18, test.unknown_1c, test.unknown_20, test.bounds_2) != 0) {
      test.unknown_20 = 4;
      test.bounds_2 = bounds;
      memcpy(&test, &triangle->third_word_3, 32);
      if (IsInsideClipEdge(triangle->unknown_60, triangle->third_y, triangle->third_word, triangle->third_word_2,
                           test.triangle, test.bounds, test.unknown_8, test.unknown_c, test.unknown_10, test.unknown_14,
                           test.unknown_18, test.unknown_1c, test.unknown_20, test.bounds_2) != 0) {
        return 0;
      }
    }
  }
  test.triangle = (Triangle *)scratch_polygon;
  test.bounds = bounds;
  empty_count = 0;
  if (ClipPolygonToEdge(0, corner_count, &count, (int)triangle, test.triangle, test.bounds) != 0) {
    test.bounds = bounds;
    test.triangle = output;
    if (ClipPolygonToEdge(1, count, &count, (int)scratch_polygon, test.triangle, test.bounds) != 0) {
      test.triangle = (Triangle *)scratch_polygon;
      test.bounds = bounds;
      if (ClipPolygonToEdge(2, count, &count, (int)output, test.triangle, test.bounds) != 0) {
        test.bounds = bounds;
        test.triangle = output;
        result = ClipPolygonToEdge(3, count, &count, (int)scratch_polygon, test.triangle, test.bounds);
        if (result != 0) {
          *out_count = count;
          return result;
        }
      }
    }
  }
  *out_count = empty_count;
  return 1;
}

int ClipTriangleAffine(Polygon *polygon, ClipVertex *corners, int unused, int unused2) {
  ClipVertex *new_vertex;
  int corner;
  ClipVertex *current;
  NextClipVertex *next;
  int left_count;
  int t;
  int inverse_t;
  ClipVertex *top_vertex;
  int top_limit;
  int *top_flags;
  ClipVertex *bottom_vertex;
  int bottom_limit;
  int *bottom_flags;
  ClipVertex *flagged_vertex;
  int flagged_y;
  int new_flags;
  int i;
  ClipVertex *current_right;
  ClipEdgeVertex *next_right;
  int right_count;
  int t_right;
  int inverse_t_right;
  ClipVertex *top_vertex_right;
  int top_limit_right;
  int *top_flags_right;
  ClipVertex *bottom_vertex_right;
  int bottom_limit_right;
  int *bottom_flags_right;
  ClipVertex *flagged_vertex_right;
  int flagged_y_right;
  int new_flags_right;
  int j;
  ClipVertex *current_top;
  NextClipVertex *next_top;
  int top_count;
  int t_top;
  int inverse_t_top;
  ClipVertex *left_vertex_top;
  int left_limit_top;
  int *left_flags_top;
  ClipVertex *right_vertex_top;
  int right_limit_top;
  int *right_flags_top;
  ClipVertex *flagged_vertex_top;
  int flagged_x_top;
  int new_flags_top;
  int k;
  ClipVertex *current_bottom;
  ClipEdgeVertex *next_bottom;
  int bottom_count;
  int t_bottom;
  int inverse_t_bottom;
  int next_count;

  *(int *)clip_polygon = (int)corners;
  *(int *)clip_polygon_next = (int)corners + 28;
  clip_polygon_third = (int)corners + 56;
  clip_polygon_first = (int)corners;
  new_vertex = (ClipVertex *)((int)corners + 84);
  corner = 0;
  left_count = 0;
  do {
    current = (ClipVertex *)*(int *)((int)clip_polygon + corner * 4);
    next = (NextClipVertex *)*(int *)((int)clip_polygon_next + corner * 4);
    if ((current->clip_flags & 4) == 0) {
      *(int *)((int)clip_output + left_count * 4) = (int)current;
      left_count++;
      if ((next->clip_flags & 4) != 0) {
      next_step:;
        t = (clip_left - current->x) * 0x10000 / (next->x - current->x);
        *(int *)((int)clip_output + left_count * 4) = (int)new_vertex;
        inverse_t = 0x10000 - t;
        new_vertex->y = (next->y * t + current->y * inverse_t) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        *(int *)*(int *)((int)clip_output + left_count * 4) = clip_left;
        AT(int, *(int *)((int)clip_output + left_count * 4), 8) = (next->z * t + current->z * inverse_t) >> 16;
        AT(int, *(int *)((int)clip_output + left_count * 4), 12) = (current->u * inverse_t >> 16) + (next->u * t >> 16);
        AT(int, *(int *)((int)clip_output + left_count * 4), 16) = (current->v * inverse_t >> 16) + (next->v * t >> 16);
        AT(int, *(int *)((int)clip_output + left_count * 4), 20) = 0;
        top_vertex = (ClipVertex *)*(int *)((int)clip_output + left_count * 4);
        top_limit = clip_top;
        if (top_vertex->y < top_limit) {
          top_flags = &top_vertex->clip_flags;
          *top_flags |= 1;
        }
        bottom_vertex = (ClipVertex *)*(int *)((int)clip_output + left_count * 4);
        bottom_limit = clip_bottom;
        if (bottom_vertex->y > bottom_limit) {
          bottom_flags = &bottom_vertex->clip_flags;
          *bottom_flags |= 2;
        }
        flagged_vertex = (ClipVertex *)*(int *)((int)clip_output + left_count * 4);
        flagged_y = flagged_vertex->y;
        left_count++;
        new_flags = 0;
        if (flagged_y < top_limit) {
          new_flags = 1;
        }
        if (flagged_y > bottom_limit) {
          new_flags |= 2;
        }
        flagged_vertex->clip_flags = new_flags;
      }
    } else if ((next->clip_flags & 4) == 0) {
      goto next_step;
    }
    corner++;
  } while (corner < 3);
  *(int *)((int)clip_output + left_count * 4) = *(int *)clip_output;
  right_count = 0;
  for (i = 0; i < left_count; i++) {
    current_right = (ClipVertex *)*(int *)((int)clip_output + i * 4);
    next_right = (ClipEdgeVertex *)*(int *)((int)clip_output_next + i * 4);
    if ((current_right->clip_flags & 8) == 0) {
      *(int *)((int)clip_polygon + right_count * 4) = (int)current_right;
      right_count++;
      if ((next_right->clip_flags & 8) != 0) {
      next_step_2:;
        t_right = (clip_right - current_right->x) * 0x10000 / (next_right->x - current_right->x);
        *(int *)((int)clip_polygon + right_count * 4) = (int)new_vertex;
        inverse_t_right = 0x10000 - t_right;
        new_vertex->y = (next_right->y * t_right + current_right->y * inverse_t_right) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        *(int *)*(int *)((int)clip_polygon + right_count * 4) = clip_right;
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 8) =
            (next_right->z * t_right + current_right->z * inverse_t_right) >> 16;
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 12) =
            (current_right->u * inverse_t_right >> 16) + (next_right->u * t_right >> 16);
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 16) =
            (current_right->v * inverse_t_right >> 16) + (next_right->v * t_right >> 16);
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 20) = 0;
        top_vertex_right = (ClipVertex *)*(int *)((int)clip_polygon + right_count * 4);
        top_limit_right = clip_top;
        if (top_vertex_right->y < top_limit_right) {
          top_flags_right = &top_vertex_right->clip_flags;
          *top_flags_right |= 1;
        }
        bottom_vertex_right = (ClipVertex *)*(int *)((int)clip_polygon + right_count * 4);
        bottom_limit_right = clip_bottom;
        if (bottom_vertex_right->y > bottom_limit_right) {
          bottom_flags_right = &bottom_vertex_right->clip_flags;
          *bottom_flags_right |= 2;
        }
        flagged_vertex_right = (ClipVertex *)*(int *)((int)clip_polygon + right_count * 4);
        flagged_y_right = flagged_vertex_right->y;
        right_count++;
        new_flags_right = 0;
        if (flagged_y_right < top_limit_right) {
          new_flags_right = 1;
        }
        if (flagged_y_right > bottom_limit_right) {
          new_flags_right |= 2;
        }
        flagged_vertex_right->clip_flags = new_flags_right;
      }
    } else if ((next_right->clip_flags & 8) == 0) {
      goto next_step_2;
    }
  }
  *(int *)((int)clip_polygon + right_count * 4) = *(int *)clip_polygon;
  top_count = 0;
  for (j = 0; j < right_count; j++) {
    current_top = (ClipVertex *)*(int *)((int)clip_polygon + j * 4);
    next_top = (NextClipVertex *)*(int *)((int)clip_polygon_next + j * 4);
    if ((current_top->clip_flags & 1) == 0) {
      *(int *)((int)clip_output + top_count * 4) = (int)current_top;
      top_count++;
      if ((next_top->clip_flags & 1) != 0) {
      next_step_3:;
        t_top = (clip_top - current_top->y) * 0x10000 / (next_top->y - current_top->y);
        *(int *)((int)clip_output + top_count * 4) = (int)new_vertex;
        inverse_t_top = 0x10000 - t_top;
        new_vertex->x = (next_top->x * t_top + current_top->x * inverse_t_top) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        AT(int, *(int *)((int)clip_output + top_count * 4), 4) = clip_top;
        AT(int, *(int *)((int)clip_output + top_count * 4), 8) =
            (next_top->z * t_top + current_top->z * inverse_t_top) >> 16;
        AT(int, *(int *)((int)clip_output + top_count * 4), 12) =
            (current_top->u * inverse_t_top >> 16) + (next_top->u * t_top >> 16);
        AT(int, *(int *)((int)clip_output + top_count * 4), 16) =
            (current_top->v * inverse_t_top >> 16) + (next_top->v * t_top >> 16);
        AT(int, *(int *)((int)clip_output + top_count * 4), 20) = 0;
        left_vertex_top = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        left_limit_top = clip_left;
        if (left_vertex_top->x < left_limit_top) {
          left_flags_top = &left_vertex_top->clip_flags;
          *left_flags_top |= 4;
        }
        right_vertex_top = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        right_limit_top = clip_right;
        if (right_vertex_top->x > right_limit_top) {
          right_flags_top = &right_vertex_top->clip_flags;
          *right_flags_top |= 8;
        }
        flagged_vertex_top = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        flagged_x_top = flagged_vertex_top->x;
        top_count++;
        new_flags_top = 0;
        if (flagged_x_top < left_limit_top) {
          new_flags_top = 4;
        }
        if (flagged_x_top > right_limit_top) {
          new_flags_top |= 8;
        }
        flagged_vertex_top->clip_flags = new_flags_top;
      }
    } else if ((next_top->clip_flags & 1) == 0) {
      goto next_step_3;
    }
  }
  *(int *)((int)clip_output + top_count * 4) = *(int *)clip_output;
  bottom_count = 0;
  for (k = 0; k < top_count; k++) {
    current_bottom = (ClipVertex *)*(int *)((int)clip_output + k * 4);
    next_bottom = (ClipEdgeVertex *)*(int *)((int)clip_output_next + k * 4);
    if ((current_bottom->clip_flags & 2) == 0) {
      *(int *)((int)clip_polygon + bottom_count * 4) = (int)current_bottom;
      bottom_count++;
      if ((next_bottom->clip_flags & 2) != 0) {
      next_step_4:;
        t_bottom = (clip_bottom - current_bottom->y) * 0x10000 / (next_bottom->y - current_bottom->y);
        *(int *)((int)clip_polygon + bottom_count * 4) = (int)new_vertex;
        inverse_t_bottom = 0x10000 - t_bottom;
        new_vertex->x = (next_bottom->x * t_bottom + current_bottom->x * inverse_t_bottom) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 4) = clip_bottom;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 8) =
            (next_bottom->z * t_bottom + current_bottom->z * inverse_t_bottom) >> 16;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 12) =
            (current_bottom->u * inverse_t_bottom >> 16) + (next_bottom->u * t_bottom >> 16);
        next_count = bottom_count + 1;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 16) =
            (current_bottom->v * inverse_t_bottom >> 16) + (next_bottom->v * t_bottom >> 16);
        bottom_count = next_count;
      }
    } else if ((next_bottom->clip_flags & 2) == 0) {
      goto next_step_4;
    }
  }
  polygon->vertices = (ClipPoint *)clip_polygon;
  return bottom_count;
}

int ClipTriangleNear(RenderContext *renderer, int corners, ClippedVertex *out, CameraNode *unused) {
  int count;
  int end[8];
  int start[8];
  int edge[16];
  int near_depth;

  count = 0;
  near_depth = renderer->near_limit;
  memcpy(start, (const void *)corners, 32);
  memcpy(end, (const void *)(corners + 32), 32);
  AppendClippedEdge(out, (ClippedCorner *)edge,
                    ClipEdgeNear(renderer, (ClipEdge *)start, (ClippedCorner *)edge, near_depth), &count);
  memcpy(start, (const void *)(corners + 32), 32);
  memcpy(end, (const void *)(corners + 64), 32);
  AppendClippedEdge(out, (ClippedCorner *)edge,
                    ClipEdgeNear(renderer, (ClipEdge *)start, (ClippedCorner *)edge, near_depth), &count);
  memcpy(start, (const void *)(corners + 64), 32);
  memcpy(end, (const void *)corners, 32);
  AppendClippedEdge(out, (ClippedCorner *)edge,
                    ClipEdgeNear(renderer, (ClipEdge *)start, (ClippedCorner *)edge, near_depth), &count);
  return count;
}

int ClipTrianglePerspective(Polygon *polygon, ClipVertex *corners, int unused, int unused2) {
  NewVertex *new_vertex;
  int corner;
  NewVertex *current;
  NextTop *next;
  int left_count;
  int t;
  int inverse_t;
  long long u_z_current;
  long long v_z_current;
  long long u_z_next;
  long long v_z_next;
  long long u_low_current;
  long long u_low_next;
  long long v_low_current;
  long long v_low_next;
  NewVertex *top_vertex;
  int *top_flags;
  NewVertex *bottom_vertex;
  int *bottom_flags;
  int i;
  NewVertex *current_right;
  NextRight *next_right;
  int right_count;
  int t_right;
  int inverse_t_right;
  long long u_z_current_right;
  long long v_z_current_right;
  long long u_z_next_right;
  long long v_z_next_right;
  long long u_low_current_right;
  long long u_low_next_right;
  long long v_low_current_right;
  long long v_low_next_right;
  NewVertex *top_vertex_right;
  int *top_flags_right;
  NewVertex *bottom_vertex_right;
  int *bottom_flags_right;
  int j;
  NewVertex *current_top;
  NextTop *next_top;
  int top_count;
  int t_top;
  int inverse_t_top;
  long long u_z_current_top;
  long long v_z_current_top;
  long long u_z_next_top;
  long long v_z_next_top;
  long long u_low_current_top;
  long long u_low_next_top;
  long long v_low_current_top;
  long long v_low_next_top;
  NewVertex *left_vertex_top;
  int *left_flags_top;
  NewVertex *right_vertex_top;
  int *right_flags_top;
  int k;
  NewVertex *current_bottom;
  NextRight *next_bottom;
  int bottom_count;
  int t_bottom;
  int inverse_t_bottom;
  long long u_z_current_bottom;
  long long v_z_current_bottom;
  long long u_z_next_bottom;
  long long v_z_next_bottom;
  long long u_low_current_bottom;
  long long u_low_next_bottom;
  long long v_low_current_bottom;
  long long v_low_next_bottom;
  int next_count;
  long long new_z_bottom;
  long long new_z_top;
  long long new_z_right;
  long long new_z;
  ((Block14 *)clip_polygon)->new_vertex = (NewVertex *)corners;
  ((Block15 *)clip_polygon_next)->next_top = (NextTop *)((int)(NewVertex *)corners + 28);
  clip_polygon_third = (int)(NewVertex *)corners + 56;
  clip_polygon_first = (int)(NewVertex *)corners;
  new_vertex = (NewVertex *)((int)(NewVertex *)corners + 84);
  corner = 0;
  left_count = 0;
  do {
    current = ((Block14 *)((int)clip_polygon + corner * 4))->new_vertex;
    next = ((Block15 *)((int)clip_polygon_next + corner * 4))->next_top;
    if ((current->unknown_14 & 4) == 0) {
      ((Block16 *)((int)clip_output + left_count * 4))->new_vertex = current;
      left_count = left_count + 1;
      if ((next->unknown_14 & 4) != 0) {
      next_step:;
        ;
        t = (clip_left - current->methods) * 0x10000 / (next->methods - current->methods);
        inverse_t = 0x10000 - t;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex = new_vertex;
        new_vertex->unknown_4 = (next->unknown_4 * t + current->unknown_4 * inverse_t) >> 16;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex->methods = clip_left;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex->new_z =
            (next->unknown_8 * t + current->new_z * inverse_t) >> 16;
        new_vertex = (NewVertex *)((int)new_vertex + 28);
        new_z = (long long)next->unknown_8 * (long long)t + (long long)current->new_z * (long long)inverse_t >> 16;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex->new_z = new_z;
        u_z_current = (long long)current->unknown_c * (long long)current->new_z;
        v_z_current = (long long)current->unknown_10 * (long long)current->new_z;
        u_z_next = (long long)next->unknown_c * (long long)next->unknown_8;
        v_z_next = (long long)next->unknown_10 * (long long)next->unknown_8;
        u_low_current = (unsigned long long)(unsigned int)u_z_current * (unsigned long long)(unsigned int)inverse_t;
        u_low_next = (unsigned long long)(unsigned int)u_z_next * (unsigned long long)(unsigned int)t;
        v_low_current = (unsigned long long)(unsigned int)v_z_current * (unsigned long long)(unsigned int)inverse_t;
        v_low_next = (unsigned long long)(unsigned int)v_z_next * (unsigned long long)(unsigned int)t;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex->unknown_c =
            ((long long)((int)u_z_next * (t >> 31) + ((int)(u_z_next >> 32) * t + (int)(u_low_next >> 32)) +
                         ((int)u_z_current * (inverse_t >> 31) +
                          ((int)(u_z_current >> 32) * inverse_t + (int)(u_low_current >> 32))) +
                         ((unsigned int)((int)u_low_next + (int)u_low_current) < (unsigned int)u_low_next))
                 << 32 |
             (unsigned int)((int)u_low_next + (int)u_low_current)) /
                (long long)(int)new_z >>
            16;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex->unknown_10 =
            ((long long)((int)v_z_next * (t >> 31) + ((int)(v_z_next >> 32) * t + (int)(v_low_next >> 32)) +
                         ((int)v_z_current * (inverse_t >> 31) +
                          ((int)(v_z_current >> 32) * inverse_t + (int)(v_low_current >> 32))) +
                         ((unsigned int)((int)v_low_next + (int)v_low_current) < (unsigned int)v_low_next))
                 << 32 |
             (unsigned int)((int)v_low_next + (int)v_low_current)) /
                (long long)(int)new_z >>
            16;
        ((Block16 *)((int)clip_output + left_count * 4))->new_vertex->unknown_14 = 0;
        top_vertex = ((Block16 *)((int)clip_output + left_count * 4))->new_vertex;
        if (top_vertex->unknown_4 < clip_top) {
          top_flags = (int *)((int)top_vertex + 20);
          *top_flags = *top_flags | 1;
        }
        bottom_vertex = ((Block16 *)((int)clip_output + left_count * 4))->new_vertex;
        if (bottom_vertex->unknown_4 > clip_bottom) {
          bottom_flags = (int *)((int)bottom_vertex + 20);
          *bottom_flags = *bottom_flags | 2;
        }
        left_count = left_count + 1;
      }
    } else if ((next->unknown_14 & 4) == 0) {
      goto next_step;
    }
    corner = corner + 1;
  } while (corner < 3);
  ((Block16 *)((int)clip_output + left_count * 4))->new_vertex = ((Block16 *)clip_output)->new_vertex;
  right_count = 0;
  i = 0;
  for (; i < left_count; i = i + 1) {
    current_right = ((Block16 *)((int)clip_output + i * 4))->new_vertex;
    next_right = ((Block17 *)((int)clip_output_next + i * 4))->next_right;
    if ((current_right->unknown_14 & 8) == 0) {
      ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex = current_right;
      right_count = right_count + 1;
      if ((next_right->unknown_14 & 8) != 0) {
      next_step_2:;
        ;
        t_right = (clip_right - current_right->methods) * 0x10000 / (next_right->methods - current_right->methods);
        inverse_t_right = 0x10000 - t_right;
        ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex = new_vertex;
        new_vertex->unknown_4 = (next_right->unknown_4 * t_right + current_right->unknown_4 * inverse_t_right) >> 16;
        ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex->methods = clip_right;
        new_vertex = (NewVertex *)((int)new_vertex + 28);
        new_z_right = (long long)next_right->unknown_8 * (long long)t_right +
                          (long long)current_right->new_z * (long long)inverse_t_right >>
                      16;
        ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex->new_z = new_z_right;
        u_z_current_right = (long long)current_right->unknown_c * (long long)current_right->new_z;
        v_z_current_right = (long long)current_right->unknown_10 * (long long)current_right->new_z;
        u_z_next_right = (long long)next_right->unknown_c * (long long)next_right->unknown_8;
        v_z_next_right = (long long)next_right->unknown_10 * (long long)next_right->unknown_8;
        u_low_current_right =
            (unsigned long long)(unsigned int)u_z_current_right * (unsigned long long)(unsigned int)inverse_t_right;
        u_low_next_right = (unsigned long long)(unsigned int)u_z_next_right * (unsigned long long)(unsigned int)t_right;
        v_low_current_right =
            (unsigned long long)(unsigned int)v_z_current_right * (unsigned long long)(unsigned int)inverse_t_right;
        v_low_next_right = (unsigned long long)(unsigned int)v_z_next_right * (unsigned long long)(unsigned int)t_right;
        ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex->unknown_c =
            ((long long)((int)u_z_next_right * (t_right >> 31) +
                         ((int)(u_z_next_right >> 32) * t_right + (int)(u_low_next_right >> 32)) +
                         ((int)u_z_current_right * (inverse_t_right >> 31) +
                          ((int)(u_z_current_right >> 32) * inverse_t_right + (int)(u_low_current_right >> 32))) +
                         ((unsigned int)((int)u_low_next_right + (int)u_low_current_right) <
                          (unsigned int)u_low_next_right))
                 << 32 |
             (unsigned int)((int)u_low_next_right + (int)u_low_current_right)) /
                (long long)(int)new_z_right >>
            16;
        ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex->unknown_10 =
            ((long long)((int)v_z_next_right * (t_right >> 31) +
                         ((int)(v_z_next_right >> 32) * t_right + (int)(v_low_next_right >> 32)) +
                         ((int)v_z_current_right * (inverse_t_right >> 31) +
                          ((int)(v_z_current_right >> 32) * inverse_t_right + (int)(v_low_current_right >> 32))) +
                         ((unsigned int)((int)v_low_next_right + (int)v_low_current_right) <
                          (unsigned int)v_low_next_right))
                 << 32 |
             (unsigned int)((int)v_low_next_right + (int)v_low_current_right)) /
                (long long)(int)new_z_right >>
            16;
        ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex->unknown_14 = 0;
        top_vertex_right = ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex;
        if (top_vertex_right->unknown_4 < clip_top) {
          top_flags_right = (int *)((int)top_vertex_right + 20);
          *top_flags_right = *top_flags_right | 1;
        }
        bottom_vertex_right = ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex;
        if (bottom_vertex_right->unknown_4 > clip_bottom) {
          bottom_flags_right = (int *)((int)bottom_vertex_right + 20);
          *bottom_flags_right = *bottom_flags_right | 2;
        }
        right_count = right_count + 1;
      }
    } else if ((next_right->unknown_14 & 8) == 0) {
      goto next_step_2;
    }
  }
  ((Block14 *)((int)clip_polygon + right_count * 4))->new_vertex = ((Block14 *)clip_polygon)->new_vertex;
  top_count = 0;
  j = 0;
  for (; j < right_count; j = j + 1) {
    current_top = ((Block14 *)((int)clip_polygon + j * 4))->new_vertex;
    next_top = ((Block15 *)((int)clip_polygon_next + j * 4))->next_top;
    if ((current_top->unknown_14 & 1) == 0) {
      ((Block16 *)((int)clip_output + top_count * 4))->new_vertex = current_top;
      top_count = top_count + 1;
      if ((next_top->unknown_14 & 1) != 0) {
      next_step_3:;
        ;
        t_top = (clip_top - current_top->unknown_4) * 0x10000 / (next_top->unknown_4 - current_top->unknown_4);
        inverse_t_top = 0x10000 - t_top;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex = new_vertex;
        new_vertex->methods = (next_top->methods * t_top + current_top->methods * inverse_t_top) >> 16;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex->unknown_4 = clip_top;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex->new_z =
            (next_top->unknown_8 * t_top + current_top->new_z * inverse_t_top) >> 16;
        new_vertex = (NewVertex *)((int)new_vertex + 28);
        new_z_top = (long long)next_top->unknown_8 * (long long)t_top +
                        (long long)current_top->new_z * (long long)inverse_t_top >>
                    16;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex->new_z = new_z_top;
        u_z_current_top = (long long)current_top->unknown_c * (long long)current_top->new_z;
        v_z_current_top = (long long)current_top->unknown_10 * (long long)current_top->new_z;
        u_z_next_top = (long long)next_top->unknown_c * (long long)next_top->unknown_8;
        v_z_next_top = (long long)next_top->unknown_10 * (long long)next_top->unknown_8;
        u_low_current_top =
            (unsigned long long)(unsigned int)u_z_current_top * (unsigned long long)(unsigned int)inverse_t_top;
        u_low_next_top = (unsigned long long)(unsigned int)u_z_next_top * (unsigned long long)(unsigned int)t_top;
        v_low_current_top =
            (unsigned long long)(unsigned int)v_z_current_top * (unsigned long long)(unsigned int)inverse_t_top;
        v_low_next_top = (unsigned long long)(unsigned int)v_z_next_top * (unsigned long long)(unsigned int)t_top;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex->unknown_c =
            ((long long)((int)u_z_next_top * (t_top >> 31) +
                         ((int)(u_z_next_top >> 32) * t_top + (int)(u_low_next_top >> 32)) +
                         ((int)u_z_current_top * (inverse_t_top >> 31) +
                          ((int)(u_z_current_top >> 32) * inverse_t_top + (int)(u_low_current_top >> 32))) +
                         ((unsigned int)((int)u_low_next_top + (int)u_low_current_top) < (unsigned int)u_low_next_top))
                 << 32 |
             (unsigned int)((int)u_low_next_top + (int)u_low_current_top)) /
                (long long)(int)new_z_top >>
            16;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex->unknown_10 =
            ((long long)((int)v_z_next_top * (t_top >> 31) +
                         ((int)(v_z_next_top >> 32) * t_top + (int)(v_low_next_top >> 32)) +
                         ((int)v_z_current_top * (inverse_t_top >> 31) +
                          ((int)(v_z_current_top >> 32) * inverse_t_top + (int)(v_low_current_top >> 32))) +
                         ((unsigned int)((int)v_low_next_top + (int)v_low_current_top) < (unsigned int)v_low_next_top))
                 << 32 |
             (unsigned int)((int)v_low_next_top + (int)v_low_current_top)) /
                (long long)(int)new_z_top >>
            16;
        ((Block16 *)((int)clip_output + top_count * 4))->new_vertex->unknown_14 = 0;
        left_vertex_top = ((Block16 *)((int)clip_output + top_count * 4))->new_vertex;
        if (left_vertex_top->methods < clip_left) {
          left_flags_top = (int *)((int)left_vertex_top + 20);
          *left_flags_top = *left_flags_top | 4;
        }
        right_vertex_top = ((Block16 *)((int)clip_output + top_count * 4))->new_vertex;
        if (right_vertex_top->methods > clip_right) {
          right_flags_top = (int *)((int)right_vertex_top + 20);
          *right_flags_top = *right_flags_top | 8;
        }
        top_count = top_count + 1;
      }
    } else if ((next_top->unknown_14 & 1) == 0) {
      goto next_step_3;
    }
  }
  ((Block16 *)((int)clip_output + top_count * 4))->new_vertex = ((Block16 *)clip_output)->new_vertex;
  bottom_count = 0;
  k = 0;
  for (; k < top_count; k = k + 1) {
    current_bottom = ((Block16 *)((int)clip_output + k * 4))->new_vertex;
    next_bottom = ((Block17 *)((int)clip_output_next + k * 4))->next_right;
    if ((current_bottom->unknown_14 & 2) == 0) {
      ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex = current_bottom;
      bottom_count = bottom_count + 1;
      if ((next_bottom->unknown_14 & 2) != 0) {
      next_step_4:;
        ;
        t_bottom =
            (clip_bottom - current_bottom->unknown_4) * 0x10000 / (next_bottom->unknown_4 - current_bottom->unknown_4);
        inverse_t_bottom = 0x10000 - t_bottom;
        ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex = new_vertex;
        new_vertex->methods = (next_bottom->methods * t_bottom + current_bottom->methods * inverse_t_bottom) >> 16;
        ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex->unknown_4 = clip_bottom;
        ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex->new_z =
            (next_bottom->unknown_8 * t_bottom + current_bottom->new_z * inverse_t_bottom) >> 16;
        new_vertex = (NewVertex *)((int)new_vertex + 28);
        new_z_bottom = (long long)next_bottom->unknown_8 * (long long)t_bottom +
                           (long long)current_bottom->new_z * (long long)inverse_t_bottom >>
                       16;
        ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex->new_z = new_z_bottom;
        u_z_current_bottom = (long long)current_bottom->unknown_c * (long long)current_bottom->new_z;
        v_z_current_bottom = (long long)current_bottom->unknown_10 * (long long)current_bottom->new_z;
        u_z_next_bottom = (long long)next_bottom->unknown_c * (long long)next_bottom->unknown_8;
        v_z_next_bottom = (long long)next_bottom->unknown_10 * (long long)next_bottom->unknown_8;
        u_low_current_bottom =
            (unsigned long long)(unsigned int)u_z_current_bottom * (unsigned long long)(unsigned int)inverse_t_bottom;
        u_low_next_bottom =
            (unsigned long long)(unsigned int)u_z_next_bottom * (unsigned long long)(unsigned int)t_bottom;
        v_low_current_bottom =
            (unsigned long long)(unsigned int)v_z_current_bottom * (unsigned long long)(unsigned int)inverse_t_bottom;
        v_low_next_bottom =
            (unsigned long long)(unsigned int)v_z_next_bottom * (unsigned long long)(unsigned int)t_bottom;
        ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex->unknown_c =
            ((long long)((int)u_z_next_bottom * (t_bottom >> 31) +
                         ((int)(u_z_next_bottom >> 32) * t_bottom + (int)(u_low_next_bottom >> 32)) +
                         ((int)u_z_current_bottom * (inverse_t_bottom >> 31) +
                          ((int)(u_z_current_bottom >> 32) * inverse_t_bottom + (int)(u_low_current_bottom >> 32))) +
                         ((unsigned int)((int)u_low_next_bottom + (int)u_low_current_bottom) <
                          (unsigned int)u_low_next_bottom))
                 << 32 |
             (unsigned int)((int)u_low_next_bottom + (int)u_low_current_bottom)) /
                (long long)(int)new_z_bottom >>
            16;
        next_count = bottom_count + 1;
        ((Block14 *)((int)clip_polygon + bottom_count * 4))->new_vertex->unknown_10 =
            ((long long)((int)v_z_next_bottom * (t_bottom >> 31) +
                         ((int)(v_z_next_bottom >> 32) * t_bottom + (int)(v_low_next_bottom >> 32)) +
                         ((int)v_z_current_bottom * (inverse_t_bottom >> 31) +
                          ((int)(v_z_current_bottom >> 32) * inverse_t_bottom + (int)(v_low_current_bottom >> 32))) +
                         ((unsigned int)((int)v_low_next_bottom + (int)v_low_current_bottom) <
                          (unsigned int)v_low_next_bottom))
                 << 32 |
             (unsigned int)((int)v_low_next_bottom + (int)v_low_current_bottom)) /
                (long long)(int)new_z_bottom >>
            16;
        bottom_count = next_count;
      }
    } else if ((next_bottom->unknown_14 & 2) == 0) {
      goto next_step_4;
    }
  }
  ((Block7 *)polygon)->methods = (Block14 *)clip_polygon;
  return bottom_count;
}

// Cuts a textured, shaded triangle down to the part that is inside the screen.
int ClipTrianglePerspectiveShaded(Polygon2 *polygon, ClipVertex *corners, int unused, int unused2) {
  ClipVertex *new_vertex;
  int corner;
  ClipVertex *current;
  NextClipVertex *next;
  int left_count;
  int t;
  int inverse_t;
  int new_z;
  long long u_z_current;
  long long v_z_current;
  long long u_z_next;
  long long v_z_next;
  long long u_low_current;
  long long u_low_next;
  long long v_low_current;
  long long v_low_next;
  ClipVertex *top_vertex;
  int *top_flags;
  ClipVertex *bottom_vertex;
  int *bottom_flags;
  int i;
  ClipVertex *current_right;
  ClipEdgeVertex *next_right;
  int right_count;
  int t_right;
  int inverse_t_right;
  int new_z_right;
  long long u_z_current_right;
  long long v_z_current_right;
  long long u_z_next_right;
  long long v_z_next_right;
  long long u_low_current_right;
  long long u_low_next_right;
  long long v_low_current_right;
  long long v_low_next_right;
  ClipVertex *top_vertex_right;
  int *top_flags_right;
  ClipVertex *bottom_vertex_right;
  int *bottom_flags_right;
  int j;
  ClipVertex *current_top;
  NextClipVertex *next_top;
  int top_count;
  int t_top;
  int inverse_t_top;
  int new_z_top;
  long long u_z_current_top;
  long long v_z_current_top;
  long long u_z_next_top;
  long long v_z_next_top;
  long long u_low_current_top;
  long long u_low_next_top;
  long long v_low_current_top;
  long long v_low_next_top;
  ClipVertex *left_vertex_top;
  int *left_flags_top;
  ClipVertex *right_vertex_top;
  int *right_flags_top;
  int k;
  ClipVertex *current_bottom;
  ClipEdgeVertex *next_bottom;
  int bottom_count;
  int t_bottom;
  int inverse_t_bottom;
  long long u_z_current_bottom;
  long long v_z_current_bottom;
  long long u_z_next_bottom;
  long long v_z_next_bottom;
  long long u_low_current_bottom;
  long long u_low_next_bottom;
  long long v_low_current_bottom;
  long long v_low_next_bottom;
  ClipVertex *new_vertex_bottom;
  int new_z_bottom;
  int next_count;

  *(int *)clip_polygon = (int)corners;
  *(int *)clip_polygon_next = (int)corners + 28;
  clip_polygon_third = (int)corners + 56;
  clip_polygon_first = (int)corners;
  new_vertex = (ClipVertex *)((int)corners + 84);
  corner = 0;
  left_count = 0;
  do {
    current = (ClipVertex *)*(int *)((int)clip_polygon + corner * 4);
    next = (NextClipVertex *)*(int *)((int)clip_polygon_next + corner * 4);
    if ((current->clip_flags & 4) == 0) {
      *(int *)((int)clip_output + left_count * 4) = (int)current;
      left_count++;
      if ((next->clip_flags & 4) != 0) {
      next_step:;
        t = (clip_left - current->x) * 0x10000 / (next->x - current->x);
        inverse_t = 0x10000 - t;
        *(int *)((int)clip_output + left_count * 4) = (int)new_vertex;
        new_vertex->y = (next->y * t + current->y * inverse_t) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        *(int *)*(int *)((int)clip_output + left_count * 4) = clip_left;
        new_z = (next->z * t + current->z * inverse_t) >> 16;
        AT(int, *(int *)((int)clip_output + left_count * 4), 8) = new_z;
        u_z_current = (long long)current->u * (long long)current->z;
        v_z_current = (long long)current->v * (long long)current->z;
        u_z_next = (long long)next->u * (long long)next->z;
        v_z_next = (long long)next->v * (long long)next->z;
        u_low_current = (unsigned long long)(unsigned int)u_z_current * (unsigned long long)(unsigned int)inverse_t;
        u_low_next = (unsigned long long)(unsigned int)u_z_next * (unsigned long long)(unsigned int)t;
        v_low_current = (unsigned long long)(unsigned int)v_z_current * (unsigned long long)(unsigned int)inverse_t;
        v_low_next = (unsigned long long)(unsigned int)v_z_next * (unsigned long long)(unsigned int)t;
        AT(int, *(int *)((int)clip_output + left_count * 4), 12) =
            ((long long)((int)u_z_next * (t >> 31) + ((int)(u_z_next >> 32) * t + (int)(u_low_next >> 32)) +
                         ((int)u_z_current * (inverse_t >> 31) +
                          ((int)(u_z_current >> 32) * inverse_t + (int)(u_low_current >> 32))) +
                         ((unsigned int)((int)u_low_next + (int)u_low_current) < (unsigned int)u_low_next))
                 << 32 |
             (unsigned int)((int)u_low_next + (int)u_low_current)) /
                (long long)new_z >>
            16;
        AT(int, *(int *)((int)clip_output + left_count * 4), 16) =
            ((long long)((int)v_z_next * (t >> 31) + ((int)(v_z_next >> 32) * t + (int)(v_low_next >> 32)) +
                         ((int)v_z_current * (inverse_t >> 31) +
                          ((int)(v_z_current >> 32) * inverse_t + (int)(v_low_current >> 32))) +
                         ((unsigned int)((int)v_low_next + (int)v_low_current) < (unsigned int)v_low_next))
                 << 32 |
             (unsigned int)((int)v_low_next + (int)v_low_current)) /
                (long long)new_z >>
            16;
        AT(unsigned char, *(int *)((int)clip_output + left_count * 4), 24) =
            (signed char)((next->red * t + current->red * inverse_t) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + left_count * 4), 25) =
            (signed char)((next->green * t + current->green * inverse_t) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + left_count * 4), 26) =
            (signed char)((next->blue * t + current->blue * inverse_t) >> 16);
        AT(int, *(int *)((int)clip_output + left_count * 4), 20) = 0;
        top_vertex = (ClipVertex *)*(int *)((int)clip_output + left_count * 4);
        if (top_vertex->y < clip_top) {
          top_flags = &top_vertex->clip_flags;
          *top_flags |= 1;
        }
        bottom_vertex = (ClipVertex *)*(int *)((int)clip_output + left_count * 4);
        if (bottom_vertex->y > clip_bottom) {
          bottom_flags = &bottom_vertex->clip_flags;
          *bottom_flags |= 2;
        }
        left_count++;
      }
    } else if ((next->clip_flags & 4) == 0) {
      goto next_step;
    }
    corner++;
  } while (corner < 3);
  *(int *)((int)clip_output + left_count * 4) = *(int *)clip_output;
  right_count = 0;
  for (i = 0; i < left_count; i++) {
    current_right = (ClipVertex *)*(int *)((int)clip_output + i * 4);
    next_right = (ClipEdgeVertex *)*(int *)((int)clip_output_next + i * 4);
    if ((current_right->clip_flags & 8) == 0) {
      *(int *)((int)clip_polygon + right_count * 4) = (int)current_right;
      right_count++;
      if ((next_right->clip_flags & 8) != 0) {
      next_step_2:;
        t_right = (clip_right - current_right->x) * 0x10000 / (next_right->x - current_right->x);
        inverse_t_right = 0x10000 - t_right;
        *(int *)((int)clip_polygon + right_count * 4) = (int)new_vertex;
        new_vertex->y = (next_right->y * t_right + current_right->y * inverse_t_right) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        *(int *)*(int *)((int)clip_polygon + right_count * 4) = clip_right;
        new_z_right = (next_right->z * t_right + current_right->z * inverse_t_right) >> 16;
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 8) = new_z_right;
        u_z_current_right = (long long)current_right->u * (long long)current_right->z;
        v_z_current_right = (long long)current_right->v * (long long)current_right->z;
        u_z_next_right = (long long)next_right->u * (long long)next_right->z;
        v_z_next_right = (long long)next_right->v * (long long)next_right->z;
        u_low_current_right =
            (unsigned long long)(unsigned int)u_z_current_right * (unsigned long long)(unsigned int)inverse_t_right;
        u_low_next_right = (unsigned long long)(unsigned int)u_z_next_right * (unsigned long long)(unsigned int)t_right;
        v_low_current_right =
            (unsigned long long)(unsigned int)v_z_current_right * (unsigned long long)(unsigned int)inverse_t_right;
        v_low_next_right = (unsigned long long)(unsigned int)v_z_next_right * (unsigned long long)(unsigned int)t_right;
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 12) =
            ((long long)((int)u_z_next_right * (t_right >> 31) +
                         ((int)(u_z_next_right >> 32) * t_right + (int)(u_low_next_right >> 32)) +
                         ((int)u_z_current_right * (inverse_t_right >> 31) +
                          ((int)(u_z_current_right >> 32) * inverse_t_right + (int)(u_low_current_right >> 32))) +
                         ((unsigned int)((int)u_low_next_right + (int)u_low_current_right) <
                          (unsigned int)u_low_next_right))
                 << 32 |
             (unsigned int)((int)u_low_next_right + (int)u_low_current_right)) /
                (long long)new_z_right >>
            16;
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 16) =
            ((long long)((int)v_z_next_right * (t_right >> 31) +
                         ((int)(v_z_next_right >> 32) * t_right + (int)(v_low_next_right >> 32)) +
                         ((int)v_z_current_right * (inverse_t_right >> 31) +
                          ((int)(v_z_current_right >> 32) * inverse_t_right + (int)(v_low_current_right >> 32))) +
                         ((unsigned int)((int)v_low_next_right + (int)v_low_current_right) <
                          (unsigned int)v_low_next_right))
                 << 32 |
             (unsigned int)((int)v_low_next_right + (int)v_low_current_right)) /
                (long long)new_z_right >>
            16;
        AT(unsigned char, *(int *)((int)clip_polygon + right_count * 4), 24) =
            (signed char)((next_right->red * t_right + current_right->red * inverse_t_right) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + right_count * 4), 25) =
            (signed char)((next_right->green * t_right + current_right->green * inverse_t_right) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + right_count * 4), 26) =
            (signed char)((next_right->blue * t_right + current_right->blue * inverse_t_right) >> 16);
        AT(int, *(int *)((int)clip_polygon + right_count * 4), 20) = 0;
        top_vertex_right = (ClipVertex *)*(int *)((int)clip_polygon + right_count * 4);
        if (top_vertex_right->y < clip_top) {
          top_flags_right = &top_vertex_right->clip_flags;
          *top_flags_right |= 1;
        }
        bottom_vertex_right = (ClipVertex *)*(int *)((int)clip_polygon + right_count * 4);
        if (bottom_vertex_right->y > clip_bottom) {
          bottom_flags_right = &bottom_vertex_right->clip_flags;
          *bottom_flags_right |= 2;
        }
        right_count++;
      }
    } else if ((next_right->clip_flags & 8) == 0) {
      goto next_step_2;
    }
  }
  *(int *)((int)clip_polygon + right_count * 4) = *(int *)clip_polygon;
  top_count = 0;
  for (j = 0; j < right_count; j++) {
    current_top = (ClipVertex *)*(int *)((int)clip_polygon + j * 4);
    next_top = (NextClipVertex *)*(int *)((int)clip_polygon_next + j * 4);
    if ((current_top->clip_flags & 1) == 0) {
      *(int *)((int)clip_output + top_count * 4) = (int)current_top;
      top_count++;
      if ((next_top->clip_flags & 1) != 0) {
      next_step_3:;
        t_top = (clip_top - current_top->y) * 0x10000 / (next_top->y - current_top->y);
        inverse_t_top = 0x10000 - t_top;
        *(int *)((int)clip_output + top_count * 4) = (int)new_vertex;
        new_vertex->x = (next_top->x * t_top + current_top->x * inverse_t_top) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        AT(int, *(int *)((int)clip_output + top_count * 4), 4) = clip_top;
        new_z_top = (next_top->z * t_top + current_top->z * inverse_t_top) >> 16;
        AT(int, *(int *)((int)clip_output + top_count * 4), 8) = new_z_top;
        u_z_current_top = (long long)current_top->u * (long long)current_top->z;
        v_z_current_top = (long long)current_top->v * (long long)current_top->z;
        u_z_next_top = (long long)next_top->u * (long long)next_top->z;
        v_z_next_top = (long long)next_top->v * (long long)next_top->z;
        u_low_current_top =
            (unsigned long long)(unsigned int)u_z_current_top * (unsigned long long)(unsigned int)inverse_t_top;
        u_low_next_top = (unsigned long long)(unsigned int)u_z_next_top * (unsigned long long)(unsigned int)t_top;
        v_low_current_top =
            (unsigned long long)(unsigned int)v_z_current_top * (unsigned long long)(unsigned int)inverse_t_top;
        v_low_next_top = (unsigned long long)(unsigned int)v_z_next_top * (unsigned long long)(unsigned int)t_top;
        AT(int, *(int *)((int)clip_output + top_count * 4), 12) =
            ((long long)((int)u_z_next_top * (t_top >> 31) +
                         ((int)(u_z_next_top >> 32) * t_top + (int)(u_low_next_top >> 32)) +
                         ((int)u_z_current_top * (inverse_t_top >> 31) +
                          ((int)(u_z_current_top >> 32) * inverse_t_top + (int)(u_low_current_top >> 32))) +
                         ((unsigned int)((int)u_low_next_top + (int)u_low_current_top) < (unsigned int)u_low_next_top))
                 << 32 |
             (unsigned int)((int)u_low_next_top + (int)u_low_current_top)) /
                (long long)new_z_top >>
            16;
        AT(int, *(int *)((int)clip_output + top_count * 4), 16) =
            ((long long)((int)v_z_next_top * (t_top >> 31) +
                         ((int)(v_z_next_top >> 32) * t_top + (int)(v_low_next_top >> 32)) +
                         ((int)v_z_current_top * (inverse_t_top >> 31) +
                          ((int)(v_z_current_top >> 32) * inverse_t_top + (int)(v_low_current_top >> 32))) +
                         ((unsigned int)((int)v_low_next_top + (int)v_low_current_top) < (unsigned int)v_low_next_top))
                 << 32 |
             (unsigned int)((int)v_low_next_top + (int)v_low_current_top)) /
                (long long)new_z_top >>
            16;
        AT(unsigned char, *(int *)((int)clip_output + top_count * 4), 24) =
            (signed char)((next_top->red * t_top + current_top->red * inverse_t_top) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + top_count * 4), 25) =
            (signed char)((next_top->green * t_top + current_top->green * inverse_t_top) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + top_count * 4), 26) =
            (signed char)((next_top->blue * t_top + current_top->blue * inverse_t_top) >> 16);
        AT(int, *(int *)((int)clip_output + top_count * 4), 20) = 0;
        left_vertex_top = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        if (left_vertex_top->x < clip_left) {
          left_flags_top = &left_vertex_top->clip_flags;
          *left_flags_top |= 4;
        }
        right_vertex_top = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        if (right_vertex_top->x > clip_right) {
          right_flags_top = &right_vertex_top->clip_flags;
          *right_flags_top |= 8;
        }
        top_count++;
      }
    } else if ((next_top->clip_flags & 1) == 0) {
      goto next_step_3;
    }
  }
  *(int *)((int)clip_output + top_count * 4) = *(int *)clip_output;
  bottom_count = 0;
  for (k = 0; k < top_count; k++) {
    current_bottom = (ClipVertex *)*(int *)((int)clip_output + k * 4);
    next_bottom = (ClipEdgeVertex *)*(int *)((int)clip_output_next + k * 4);
    if ((current_bottom->clip_flags & 2) == 0) {
      *(int *)((int)clip_polygon + bottom_count * 4) = (int)current_bottom;
      bottom_count++;
      if ((next_bottom->clip_flags & 2) != 0) {
      next_step_4:;
        t_bottom = (clip_bottom - current_bottom->y) * 0x10000 / (next_bottom->y - current_bottom->y);
        inverse_t_bottom = 0x10000 - t_bottom;
        *(int *)((int)clip_polygon + bottom_count * 4) = (int)new_vertex;
        new_vertex->x = (next_bottom->x * t_bottom + current_bottom->x * inverse_t_bottom) >> 16;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 4) = clip_bottom;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 8) =
            (next_bottom->z * t_bottom + current_bottom->z * inverse_t_bottom) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        AT(unsigned char, *(int *)((int)clip_polygon + bottom_count * 4), 24) =
            (signed char)((next_bottom->red * t_bottom + current_bottom->red * inverse_t_bottom) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + bottom_count * 4), 25) =
            (signed char)((next_bottom->green * t_bottom + current_bottom->green * inverse_t_bottom) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + bottom_count * 4), 26) =
            (signed char)((next_bottom->blue * t_bottom + current_bottom->blue * inverse_t_bottom) >> 16);
        u_z_current_bottom = (long long)current_bottom->u * (long long)current_bottom->z;
        v_z_current_bottom = (long long)current_bottom->v * (long long)current_bottom->z;
        u_z_next_bottom = (long long)next_bottom->u * (long long)next_bottom->z;
        v_z_next_bottom = (long long)next_bottom->v * (long long)next_bottom->z;
        u_low_current_bottom =
            (unsigned long long)(unsigned int)u_z_current_bottom * (unsigned long long)(unsigned int)inverse_t_bottom;
        u_low_next_bottom =
            (unsigned long long)(unsigned int)u_z_next_bottom * (unsigned long long)(unsigned int)t_bottom;
        v_low_current_bottom =
            (unsigned long long)(unsigned int)v_z_current_bottom * (unsigned long long)(unsigned int)inverse_t_bottom;
        v_low_next_bottom =
            (unsigned long long)(unsigned int)v_z_next_bottom * (unsigned long long)(unsigned int)t_bottom;
        new_vertex_bottom = (ClipVertex *)*(int *)((int)clip_polygon + bottom_count * 4);
        new_z_bottom = new_vertex_bottom->z;
        new_vertex_bottom->u =
            ((long long)((int)u_z_next_bottom * (t_bottom >> 31) +
                         ((int)(u_z_next_bottom >> 32) * t_bottom + (int)(u_low_next_bottom >> 32)) +
                         ((int)u_z_current_bottom * (inverse_t_bottom >> 31) +
                          ((int)(u_z_current_bottom >> 32) * inverse_t_bottom + (int)(u_low_current_bottom >> 32))) +
                         ((unsigned int)((int)u_low_next_bottom + (int)u_low_current_bottom) <
                          (unsigned int)u_low_next_bottom))
                 << 32 |
             (unsigned int)((int)u_low_next_bottom + (int)u_low_current_bottom)) /
                (long long)new_z_bottom >>
            16;
        next_count = bottom_count + 1;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 16) =
            ((long long)((int)v_z_next_bottom * (t_bottom >> 31) +
                         ((int)(v_z_next_bottom >> 32) * t_bottom + (int)(v_low_next_bottom >> 32)) +
                         ((int)v_z_current_bottom * (inverse_t_bottom >> 31) +
                          ((int)(v_z_current_bottom >> 32) * inverse_t_bottom + (int)(v_low_current_bottom >> 32))) +
                         ((unsigned int)((int)v_low_next_bottom + (int)v_low_current_bottom) <
                          (unsigned int)v_low_next_bottom))
                 << 32 |
             (unsigned int)((int)v_low_next_bottom + (int)v_low_current_bottom)) /
                (long long)new_z_bottom >>
            16;
        bottom_count = next_count;
      }
    } else if ((next_bottom->clip_flags & 2) == 0) {
      goto next_step_4;
    }
  }
  polygon->vertices = (ClipPoint *)clip_polygon;
  return bottom_count;
}

// Trims a triangle so that nothing is drawn outside the screen.
int ClipTriangleToScreen(ShadedClipWork *polygon, ClipVertex *vertices, int unused) {
  ClipVertex *new_vertex;
  int index;
  ClipVertex *vertex;
  NextClipVertex *next_vertex;
  int count;
  int fraction;
  int remainder;
  ClipVertex *left_new;
  int *below_flags;
  ClipVertex *left_new_again;
  int *above_flags;
  int i;
  ClipVertex *right_vertex;
  ClipEdgeVertex *right_next;
  int left_count;
  int right_fraction;
  int right_remainder;
  ClipVertex *right_new;
  int *right_below_flags;
  ClipVertex *right_new_again;
  int *right_above_flags;
  int j;
  ClipVertex *top_vertex;
  NextClipVertex *top_next;
  int top_count;
  int top_fraction;
  int top_remainder;
  ClipVertex *top_new;
  int *left_of_flags;
  ClipVertex *top_new_again;
  int *right_of_flags;
  int k;
  ClipVertex *bottom_vertex;
  ClipEdgeVertex *bottom_next;
  int bottom_count;
  int bottom_fraction;
  int bottom_remainder;
  int next_count;

  *(int *)clip_polygon = (int)vertices;
  *(int *)clip_polygon_next = (int)vertices + 28;
  clip_polygon_third = (int)vertices + 56;
  clip_polygon_first = (int)vertices;
  new_vertex = (ClipVertex *)((int)vertices + 84);
  index = 0;
  count = 0;
  do {
    vertex = (ClipVertex *)*(int *)((int)clip_polygon + index * 4);
    next_vertex = (NextClipVertex *)*(int *)((int)clip_polygon_next + index * 4);
    if ((vertex->clip_flags & 4) == 0) {
      *(int *)((int)clip_output + count * 4) = (int)vertex;
      count++;
      if ((next_vertex->clip_flags & 4) != 0) {
      cut_left:;
        fraction = (clip_left - vertex->x) * 0x10000 / (next_vertex->x - vertex->x);
        remainder = 0x10000 - fraction;
        *(int *)((int)clip_output + count * 4) = (int)new_vertex;
        new_vertex->y = (next_vertex->y * fraction + vertex->y * remainder) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        *(int *)*(int *)((int)clip_output + count * 4) = clip_left;
        AT(int, *(int *)((int)clip_output + count * 4), 8) =
            (long long)next_vertex->z * (long long)fraction + (long long)vertex->z * (long long)remainder >> 16;
        AT(unsigned char, *(int *)((int)clip_output + count * 4), 24) =
            (signed char)((next_vertex->red * fraction + vertex->red * remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + count * 4), 25) =
            (signed char)((next_vertex->green * fraction + vertex->green * remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + count * 4), 26) =
            (signed char)((next_vertex->blue * fraction + vertex->blue * remainder) >> 16);
        AT(int, *(int *)((int)clip_output + count * 4), 20) = 0;
        left_new = (ClipVertex *)*(int *)((int)clip_output + count * 4);
        if (left_new->y < clip_top) {
          below_flags = &left_new->clip_flags;
          *below_flags |= 1;
        }
        left_new_again = (ClipVertex *)*(int *)((int)clip_output + count * 4);
        if (left_new_again->y > clip_bottom) {
          above_flags = &left_new_again->clip_flags;
          *above_flags |= 2;
        }
        count++;
      }
    } else if ((next_vertex->clip_flags & 4) == 0) {
      goto cut_left;
    }
    index++;
  } while (index < 3);
  *(int *)((int)clip_output + count * 4) = *(int *)clip_output;
  left_count = 0;
  for (i = 0; i < count; i++) {
    right_vertex = (ClipVertex *)*(int *)((int)clip_output + i * 4);
    right_next = (ClipEdgeVertex *)*(int *)((int)clip_output_next + i * 4);
    if ((right_vertex->clip_flags & 8) == 0) {
      *(int *)((int)clip_polygon + left_count * 4) = (int)right_vertex;
      left_count++;
      if ((right_next->clip_flags & 8) != 0) {
      cut_right:;
        right_fraction = (clip_right - right_vertex->x) * 0x10000 / (right_next->x - right_vertex->x);
        right_remainder = 0x10000 - right_fraction;
        *(int *)((int)clip_polygon + left_count * 4) = (int)new_vertex;
        new_vertex->y = (right_next->y * right_fraction + right_vertex->y * right_remainder) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        *(int *)*(int *)((int)clip_polygon + left_count * 4) = clip_right;
        AT(int, *(int *)((int)clip_polygon + left_count * 4), 8) =
            (long long)right_next->z * (long long)right_fraction +
                (long long)right_vertex->z * (long long)right_remainder >>
            16;
        AT(unsigned char, *(int *)((int)clip_polygon + left_count * 4), 24) =
            (signed char)((right_next->red * right_fraction + right_vertex->red * right_remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + left_count * 4), 25) =
            (signed char)((right_next->green * right_fraction + right_vertex->green * right_remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + left_count * 4), 26) =
            (signed char)((right_next->blue * right_fraction + right_vertex->blue * right_remainder) >> 16);
        AT(int, *(int *)((int)clip_polygon + left_count * 4), 20) = 0;
        right_new = (ClipVertex *)*(int *)((int)clip_polygon + left_count * 4);
        if (right_new->y < clip_top) {
          right_below_flags = &right_new->clip_flags;
          *right_below_flags |= 1;
        }
        right_new_again = (ClipVertex *)*(int *)((int)clip_polygon + left_count * 4);
        if (right_new_again->y > clip_bottom) {
          right_above_flags = &right_new_again->clip_flags;
          *right_above_flags |= 2;
        }
        left_count++;
      }
    } else if ((right_next->clip_flags & 8) == 0) {
      goto cut_right;
    }
  }
  *(int *)((int)clip_polygon + left_count * 4) = *(int *)clip_polygon;
  top_count = 0;
  for (j = 0; j < left_count; j++) {
    top_vertex = (ClipVertex *)*(int *)((int)clip_polygon + j * 4);
    top_next = (NextClipVertex *)*(int *)((int)clip_polygon_next + j * 4);
    if ((top_vertex->clip_flags & 1) == 0) {
      *(int *)((int)clip_output + top_count * 4) = (int)top_vertex;
      top_count++;
      if ((top_next->clip_flags & 1) != 0) {
      cut_top:;
        top_fraction = (clip_top - top_vertex->y) * 0x10000 / (top_next->y - top_vertex->y);
        top_remainder = 0x10000 - top_fraction;
        *(int *)((int)clip_output + top_count * 4) = (int)new_vertex;
        new_vertex->x = (top_next->x * top_fraction + top_vertex->x * top_remainder) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        AT(int, *(int *)((int)clip_output + top_count * 4), 4) = clip_top;
        AT(int, *(int *)((int)clip_output + top_count * 4), 8) =
            (top_next->z * top_fraction + top_vertex->z * top_remainder) >> 16;
        AT(int, *(int *)((int)clip_output + top_count * 4), 8) =
            (long long)top_next->z * (long long)top_fraction + (long long)top_vertex->z * (long long)top_remainder >>
            16;
        AT(unsigned char, *(int *)((int)clip_output + top_count * 4), 24) =
            (signed char)((top_next->red * top_fraction + top_vertex->red * top_remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + top_count * 4), 25) =
            (signed char)((top_next->green * top_fraction + top_vertex->green * top_remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_output + top_count * 4), 26) =
            (signed char)((top_next->blue * top_fraction + top_vertex->blue * top_remainder) >> 16);
        AT(int, *(int *)((int)clip_output + top_count * 4), 20) = 0;
        top_new = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        if (top_new->x < clip_left) {
          left_of_flags = &top_new->clip_flags;
          *left_of_flags |= 4;
        }
        top_new_again = (ClipVertex *)*(int *)((int)clip_output + top_count * 4);
        if (top_new_again->x > clip_right) {
          right_of_flags = &top_new_again->clip_flags;
          *right_of_flags |= 8;
        }
        top_count++;
      }
    } else if ((top_next->clip_flags & 1) == 0) {
      goto cut_top;
    }
  }
  *(int *)((int)clip_output + top_count * 4) = *(int *)clip_output;
  bottom_count = 0;
  for (k = 0; k < top_count; k++) {
    bottom_vertex = (ClipVertex *)*(int *)((int)clip_output + k * 4);
    bottom_next = (ClipEdgeVertex *)*(int *)((int)clip_output_next + k * 4);
    if ((bottom_vertex->clip_flags & 2) == 0) {
      *(int *)((int)clip_polygon + bottom_count * 4) = (int)bottom_vertex;
      bottom_count++;
      if ((bottom_next->clip_flags & 2) != 0) {
      cut_bottom:;
        bottom_fraction = (clip_bottom - bottom_vertex->y) * 0x10000 / (bottom_next->y - bottom_vertex->y);
        bottom_remainder = 0x10000 - bottom_fraction;
        *(int *)((int)clip_polygon + bottom_count * 4) = (int)new_vertex;
        new_vertex->x = (bottom_next->x * bottom_fraction + bottom_vertex->x * bottom_remainder) >> 16;
        new_vertex = (ClipVertex *)((int)new_vertex + 28);
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 4) = clip_bottom;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 8) =
            (bottom_next->z * bottom_fraction + bottom_vertex->z * bottom_remainder) >> 16;
        AT(int, *(int *)((int)clip_polygon + bottom_count * 4), 8) =
            (long long)bottom_next->z * (long long)bottom_fraction +
                (long long)bottom_vertex->z * (long long)bottom_remainder >>
            16;
        AT(unsigned char, *(int *)((int)clip_polygon + bottom_count * 4), 24) =
            (signed char)((bottom_next->red * bottom_fraction + bottom_vertex->red * bottom_remainder) >> 16);
        AT(unsigned char, *(int *)((int)clip_polygon + bottom_count * 4), 25) =
            (signed char)((bottom_next->green * bottom_fraction + bottom_vertex->green * bottom_remainder) >> 16);
        next_count = bottom_count + 1;
        AT(unsigned char, *(int *)((int)clip_polygon + bottom_count * 4), 26) =
            (signed char)((bottom_next->blue * bottom_fraction + bottom_vertex->blue * bottom_remainder) >> 16);
        bottom_count = next_count;
      }
    } else if ((bottom_next->clip_flags & 2) == 0) {
      goto cut_bottom;
    }
  }
  polygon->vertices = (ClipPoint *)clip_polygon;
  return bottom_count;
}

// Sorts the corners, picks the drawing routine for this triangle and fills it in two halves.
void DrawTriangle(ScreenTriangle *triangle, int raster, SoftwareRenderer *renderer, CameraNode *texture_data,
                  CameraNode *palette_data, DrawSettings *settings) {
  TriangleGradients gradients;
  TriangleEdge long_edge;
  TriangleEdge upper_edge;
  TriangleEdge lower_edge;
  int y0;
  int x2;
  int y2;
  int dy0;
  int dx1;
  int dx0;
  int y1;
  int dy1;
  int area;
  int dz1;
  int dz0;
  int inverse_area;
  int left_dx0;
  int z_part;
  RenderContext *flat_drawer;
  RenderContext *plain_drawer;
  int z_slope_y;
  int z_slope_x;
  int perspective_enabled;
  int bottom_y;
  int long_dy;
  int long_dx;
  long long first_product;
  int long_dx_copy;
  long long second_product;
  unsigned int area_low;
  int area_high;
  int signed_area_high;
  unsigned char sign_borrow;
  unsigned char limit_borrow;
  RenderContext *perspective_drawer;
  RenderContext *split_drawer;
  RenderContext *affine_drawer;
  int bottom_corner;
  int top_corner;
  int middle_corner;
  int upper_height;
  TriangleEdge *left_edge;
  RenderContext *draw_span;
  TriangleEdge *right_edge;
  int long_is_right;
  int lower_height;
  TriangleEdge *left_edge_lower;
  TriangleEdge *right_edge_lower;

  y0 = triangle->y0;
  gradients.y0 = y0;
  gradients.y1 = triangle->y1;
  x2 = triangle->x2;
  y2 = triangle->y2;
  dy0 = y0 - y2;
  dx1 = triangle->x1 - x2;
  gradients.x1_from_x2 = dx1;
  dx0 = triangle->x0 - x2;
  y1 = gradients.y1;
  gradients.x0_from_x2 = dx0;
  dy1 = y1 - y2;
  area = dx1 * dy0 - dx0 * dy1;
  if (area == 0) {
    return;
  }
  dz1 = triangle->z1 - triangle->z2;
  dz0 = triangle->z0 - triangle->z2;
  gradients.z_cross = dz1 * dy0 - dz0 * dy1;
  inverse_area = 0x40000000 / area;
  left_dx0 = gradients.x0_from_x2;
  gradients.z_step = (long long)gradients.z_cross * (long long)inverse_area >> 14;
  z_part = dz0 * gradients.x1_from_x2;
  if (AT(int, raster, 22168) != 0) {
    TriangleGradients_SetupAffine(&gradients, triangle, (RenderContext *)raster, inverse_area);
    if (settings->blend_mode != 3) {
      flat_drawer = (RenderContext *)Triangle_FillKeyed;
    } else {
      flat_drawer = (RenderContext *)SoftwareRenderer_DrawSpansPalettedKeyed;
    }
    AT(int, raster, 22180) = (int)flat_drawer;
    AT(int, raster, 23212) = (int)EdgeStepper_AdvanceDepth;
    AT(int, raster, 22696) = (int)PivotAnimation_SetupSegment;
  } else if (AT(int, raster, 4) != 0) {
    TriangleGradients_SetupAffine(&gradients, triangle, (RenderContext *)raster, inverse_area);
    if (settings->blend_mode == 3) {
      plain_drawer = (RenderContext *)TriangleDrawer_FillHalfTransparentDepth;
    } else {
      plain_drawer = NULL;
    }
    AT(int, raster, 22180) = (int)plain_drawer;
    AT(int, raster, 23212) = (int)EdgeStepper_AdvanceDepthAlpha;
    AT(int, raster, 22696) = (int)TriangleEdge_SetupTextured;
  } else if (AT(int, raster, 48) != 0 && AT(int, raster, 44) == 0) {
    TriangleGradients_SetupShaded(&gradients, triangle, (RenderContext *)raster, z_part);
    AT(int, raster, 22180) = (int)DrawSpans_ShadedDepth;
    AT(int, raster, 23212) = (int)EdgeStepper_AdvanceColourAndUv;
    AT(int, raster, 22696) = (int)ShadedEdge_Setup;
  } else {
    long_edge.draw_mode = 0;
    z_slope_y = (int)((long long)(dz1 * left_dx0 - z_part) * (long long)-inverse_area >> 14) >> 16;
    z_slope_x = gradients.z_step >> 16;
    if (z_slope_x < 0) {
      z_slope_x = -z_slope_x;
    }
    perspective_enabled = AT(int, raster, 56);
    if (z_slope_y < 0) {
      z_slope_y = -z_slope_y;
    }
    if (perspective_enabled != 0 && (z_slope_x >= 5 || z_slope_y >= 5)) {
      long_edge.draw_mode = 2;
    }
    bottom_y = triangle->y2;
    long_dy = triangle->y0 - bottom_y;
    long_dx = triangle->x0 - triangle->x2;
    long_edge.long_dx = triangle->x1 - triangle->x2;
    long_edge.long_dy = triangle->y1 - bottom_y;
    first_product = (unsigned long long)(unsigned int)long_dx * (unsigned long long)*(unsigned int *)&long_edge.long_dy;
    long_dx_copy = long_edge.long_dx;
    long_edge.area_high =
        long_dx * (long_edge.long_dy >> 31) + ((long_dx >> 31) * long_edge.long_dy + (int)(first_product >> 32));
    second_product = (unsigned long long)(unsigned int)long_dy * (unsigned long long)(unsigned int)long_dx_copy;
    long_edge.area_low = first_product;
    area_low = long_edge.area_low;
    area_high = long_edge.area_high;
    long_edge.area_low = area_low - (int)second_product;
    signed_area_high =
        area_high - ((long_dx_copy >> 31) * long_dy + ((long_dy >> 31) * long_dx_copy + (int)(second_product >> 32)) +
                     (area_low < (unsigned int)second_product));
    sign_borrow = *(unsigned int *)&long_edge.area_low < *(const unsigned int *)&sign_limit_low;
    if (signed_area_high - (*(const int *)&sign_limit_high + sign_borrow) < 0 !=
        (signed_area_high < *(const int *)&sign_limit_high != signed_area_high - *(const int *)&sign_limit_high < 0 !=
         (signed_area_high - *(const int *)&sign_limit_high < sign_borrow !=
          signed_area_high - *(const int *)&sign_limit_high - sign_borrow < 0))) {
      signed_area_high = -(signed_area_high + (0 < *(unsigned int *)&long_edge.area_low));
      long_edge.area_low = -long_edge.area_low;
    }
    limit_borrow = *(unsigned int *)&long_edge.area_low < *(const unsigned int *)&affine_area_limit_low;
    if (signed_area_high - (*(const int *)&affine_area_limit_high + limit_borrow) < 0 !=
            (signed_area_high < *(const int *)&affine_area_limit_high !=
             signed_area_high - *(const int *)&affine_area_limit_high < 0 !=
             (signed_area_high - *(const int *)&affine_area_limit_high < limit_borrow !=
              signed_area_high - *(const int *)&affine_area_limit_high - limit_borrow < 0)) ||
        long_edge.draw_mode == 0) {
      TriangleGradients_SetupAffine(&gradients, triangle, (RenderContext *)raster, inverse_area);
      if (settings->blend_mode != 3) {
        affine_drawer = (RenderContext *)FillTriangle_TexturedInverseDepth;
      } else {
        affine_drawer = (RenderContext *)Span_DrawPalettedDepthKeyed;
      }
      AT(int, raster, 22180) = (int)affine_drawer;
      AT(int, raster, 23212) = (int)EdgeStepper_AdvanceDepthAlpha;
      AT(int, raster, 22696) = (int)TriangleEdge_SetupTextured;
    } else if (long_edge.draw_mode == 1) {
      TriangleGradients_SetupPerspective(&gradients, triangle, (RenderContext *)raster,
                                         *(const int *)&affine_area_limit_high);
      if (settings->blend_mode == 3) {
        perspective_drawer = (RenderContext *)SoftwareRenderer_DrawSpansKeyed;
      } else {
        perspective_drawer = NULL;
      }
      AT(int, raster, 22180) = (int)perspective_drawer;
      AT(int, raster, 22696) = (int)TexturedEdge_Setup;
      AT(int, raster, 23212) = (int)EdgeStepper_AdvancePerspective;
    } else if (long_edge.draw_mode == 2) {
      TriangleGradients_SetupPerspectiveWithArea(&gradients, triangle, (RenderContext *)raster, inverse_area);
      if (settings->blend_mode != 3) {
        split_drawer = (RenderContext *)Raster_DrawPerspectiveKeyedSpans;
      } else {
        split_drawer = (RenderContext *)Triangle_FillKeyedDepth;
      }
      AT(int, raster, 22180) = (int)split_drawer;
      AT(int, raster, 22696) = (int)TexturedEdge_Setup;
      AT(int, raster, 23212) = (int)EdgeStepper_AdvancePerspective;
    }
  }
  if (gradients.y0 < gradients.y1) {
    if (y2 < gradients.y0) {
      bottom_corner = 1;
      top_corner = 2;
      middle_corner = 0;
    } else {
      if (gradients.y1 >= y2) {
        area = -area;
        bottom_corner = 1;
        middle_corner = 2;
      } else {
        bottom_corner = 2;
        middle_corner = 1;
      }
      top_corner = 0;
    }
  } else if (y2 < gradients.y1) {
    area = -area;
    bottom_corner = 0;
    top_corner = 2;
    middle_corner = 1;
  } else if (gradients.y0 >= y2) {
    bottom_corner = 0;
    top_corner = 1;
    middle_corner = 2;
  } else {
    area = -area;
    bottom_corner = 2;
    top_corner = 1;
    middle_corner = 0;
  }
  ((Function)AT(int, raster, 22696))(&long_edge, &gradients, triangle, top_corner, bottom_corner);
  ((Function)AT(int, raster, 22696))(&upper_edge, &gradients, triangle, top_corner, middle_corner);
  ((Function)AT(int, raster, 22696))(&lower_edge, &gradients, triangle, middle_corner, bottom_corner);
  if (AT(int, raster, 22172) == 0) {
    return;
  }
  if (area < 0) {
    left_edge = &long_edge;
    right_edge = &upper_edge;
    long_is_right = 0;
  } else {
    left_edge = &upper_edge;
    right_edge = &long_edge;
    long_is_right = 1;
  }
  upper_height = upper_edge.height;
  left_edge->height = upper_height;
  if (upper_height != 0) {
    draw_span = (RenderContext *)AT(int, raster, 22180);
    if (draw_span != NULL) {
      ((Function)draw_span)(&gradients, left_edge, right_edge, settings, texture_data, raster, palette_data, renderer);
    }
  }
  long_edge.x = long_edge.x_step * upper_height + long_edge.x;
  long_edge.y += upper_height;
  ((Function)AT(int, raster, 23212))(&long_edge, upper_height);
  lower_height = lower_edge.height;
  if (long_is_right == 0) {
    left_edge_lower = &long_edge;
    right_edge_lower = &lower_edge;
  } else {
    left_edge_lower = &lower_edge;
    right_edge_lower = &long_edge;
  }
  left_edge_lower->height = lower_height;
  if (lower_height == 0) {
    return;
  }
  ((Function)AT(int, raster, 22180))(&gradients, left_edge_lower, right_edge_lower, settings, texture_data, raster,
                                     palette_data, renderer);
}

void IntersectClipEdge(int result, int from_x, int from_y, int from_z, Triangle *from_w, Bounds *from_color, int from_u,
                       int from_v, int from_extra_1, int from_extra_2, int from_extra_3, int from_extra_4,
                       int from_extra_5, int to_x, int to_y, int to_z, int to_w, int to_color, int to_u, int to_v,
                       int to_extra_1, int to_extra_2, int to_extra_3, int to_extra_4, int to_extra_5, int edge,
                       Bounds *bounds) {
  Crossing crossing;
  Limit limit;
  int limit_source;
  int delta_y;
  int delta_x;
  int limit_y;
  int distance;
  int span;
  int fraction;
  int crossing_x;

  if (edge != 0) {
    limit_source = (int)&bounds->limit_source;
    if (edge == 1 || edge == 2) {
    copy_limit:;
      memcpy(&limit, (const void *)limit_source, 48);
    } else if (edge == 3) {
      limit_source = (int)bounds;
      goto copy_limit;
    }
  } else {
    limit_source = (int)bounds;
    goto copy_limit;
  }
  delta_y = to_y - from_y;
  delta_x = to_x - from_x;
  if (!(edge == 1 || edge == 0)) {
    limit_y = limit.limit_y;
    distance = (limit_y - from_y) * 0x10000;
    span = delta_y;
  } else {
    distance = (limit.unknown_0 - from_x) * 0x10000;
    span = delta_x;
  }
  fraction = distance / span;
  crossing.crossing_x = from_x + ((delta_x * fraction + 32768) >> 16);
  crossing.unknown_4 = from_y + ((delta_y * fraction + 32768) >> 16);
  crossing.unknown_8 = from_z + ((to_z - from_z) * fraction + 32768 >> 16);
  crossing_x = crossing.crossing_x;
  if (crossing.unknown_4 < 0) {
    crossing.unknown_4 = 0;
  }
  if (crossing_x < 0) {
    crossing.crossing_x = 0;
  }
  crossing.unknown_14 = from_u + ((to_u - from_u) * fraction >> 16);
  crossing.unknown_18 = from_v + ((to_v - from_v) * fraction >> 16);
  memcpy((void *)result, &crossing, 48);
}

int IsInsideClipEdge(int vertex_x, int vertex_y, int vertex_z, int vertex_w, Triangle *vertex_color, Bounds *vertex_u,
                     int vertex_v, int vertex_extra_1, int vertex_extra_2, int vertex_extra_3, int vertex_extra_4,
                     int vertex_extra_5, unsigned int edge, Bounds *bounds) {
  int bottom;

  switch (edge) {
  default:
    break;
  case 0:
    if (vertex_x < bounds->unknown_0) {
      break;
    }
    return 1;
  case 1:
    if (vertex_x > bounds->limit_source) {
      break;
    }
    return 1;
  case 2:
    if (vertex_y > bounds->bottom) {
      break;
    }
    return 1;
  case 3:
    if (vertex_y < bounds->unknown_4) {
      break;
    }
    return 1;
  case 4:
    if (vertex_x < bounds->unknown_0 || vertex_x > bounds->limit_source) {
      break;
    }
    bottom = bounds->bottom;
    if (vertex_y > bottom || vertex_y < bounds->unknown_4) {
      break;
    }
    return 1;
  }
  return 0;
}

void ShadedEdge_Setup(ShadedEdge *edge, Gradients *gradients, EdgePoint *points, int top_index, int bottom_index) {
  EdgePoint *top;
  int top_y;
  EdgePoint *bottom;
  int rows;
  int bottom_y;
  int start_y;
  int top_x;
  int bottom_x;
  int step_x;
  Gradients *top_bytes;
  int step_sign;
  unsigned int step_red_low;
  int red_sign;
  unsigned int red_low;
  long long red_product;
  unsigned int step_green_low;
  int green_sign;
  unsigned int green_low;
  long long green_product;
  unsigned int step_blue_low;
  int blue_sign;
  unsigned int blue_low;
  long long blue_product;
  unsigned int step_alpha_low;
  int alpha_sign;
  unsigned int alpha_low;
  long long alpha_product;
  unsigned int step_depth_low;
  int depth_sign;
  unsigned int depth_low;
  long long depth_product;

  top = (EdgePoint *)((int)points + top_index * 48);
  top_y = top->top_y;
  bottom = (EdgePoint *)((int)points + bottom_index * 48);
  edge->top_y = top_y;
  rows = bottom->top_y - top_y;
  edge->rows = rows;
  if (rows == 0) {
    return;
  }
  bottom_y = bottom->top_y;
  start_y = top->top_y;
  top_x = *(int *)((int)points + top_index * 48);
  bottom_x = *(int *)((int)points + bottom_index * 48);
  edge->unknown_0 = top_x * 0x10000;
  step_x = (bottom_x - top_x) * 0x10000 / (bottom_y - start_y);
  top_bytes = (Gradients *)((int)gradients + top_index);
  edge->step_x = step_x;
  edge->unknown_20 = top_bytes->first_red * 0x10000;
  step_sign = step_x >> 31;
  step_red_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  red_sign = gradients->red_step >> 31;
  red_low = (*(unsigned int *)&gradients->red_step >> 1) | (red_sign << 31);
  red_product = (unsigned long long)red_low * (unsigned long long)step_red_low;
  edge->unknown_24 = ((red_low * (step_sign >> 1) + ((red_sign >> 1) * step_red_low + (int)(red_product >> 32))) << 18 |
                      (unsigned int)red_product >> 14) +
                     gradients->unknown_48;
  edge->unknown_28 = top_bytes->first_green * 0x10000;
  step_green_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  green_sign = gradients->green_step >> 31;
  green_low = (*(unsigned int *)&gradients->green_step >> 1) | (green_sign << 31);
  green_product = (unsigned long long)green_low * (unsigned long long)step_green_low;
  edge->unknown_2c =
      ((green_low * (step_sign >> 1) + ((green_sign >> 1) * step_green_low + (int)(green_product >> 32))) << 18 |
       (unsigned int)green_product >> 14) +
      gradients->unknown_50;
  edge->unknown_30 = top_bytes->first_blue_word * 0x10000;
  step_blue_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  blue_sign = gradients->blue_step >> 31;
  blue_low = (*(unsigned int *)&gradients->blue_step >> 1) | (blue_sign << 31);
  blue_product = (unsigned long long)blue_low * (unsigned long long)step_blue_low;
  edge->unknown_34 =
      ((blue_low * (step_sign >> 1) + ((blue_sign >> 1) * step_blue_low + (int)(blue_product >> 32))) << 18 |
       (unsigned int)blue_product >> 14) +
      gradients->unknown_58;
  edge->unknown_38 = top_bytes->unknown_25 * 0x10000;
  step_alpha_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  alpha_sign = gradients->alpha_step >> 31;
  alpha_low = (*(unsigned int *)&gradients->alpha_step >> 1) | (alpha_sign << 31);
  alpha_product = (unsigned long long)alpha_low * (unsigned long long)step_alpha_low;
  edge->unknown_3c =
      ((alpha_low * (step_sign >> 1) + ((alpha_sign >> 1) * step_alpha_low + (int)(alpha_product >> 32))) << 18 |
       (unsigned int)alpha_product >> 14) +
      (int)gradients->unknown_60;
  edge->unknown_40 = *(int *)((int)gradients + top_index * 4 + 40);
  step_depth_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  depth_sign = gradients->depth_step >> 31;
  depth_low = (*(unsigned int *)&gradients->depth_step >> 1) | (depth_sign << 31);
  depth_product = (unsigned long long)depth_low * (unsigned long long)step_depth_low;
  edge->unknown_44 =
      ((depth_low * (step_sign >> 1) + ((depth_sign >> 1) * step_depth_low + (int)(depth_product >> 32))) << 18 |
       (unsigned int)depth_product >> 14) +
      gradients->unknown_68;
}

void TexturedEdge_Setup(TexturedEdge *edge, Gradients *gradients, EdgePoint *points, int top_index, int bottom_index) {
  EdgePoint *top;
  int top_y;
  EdgePoint *bottom;
  int rows;
  int bottom_y;
  int start_y;
  int top_x;
  int bottom_x;
  int step_x;
  TopValues *top_values;
  int step_sign;
  unsigned int step_w_low;
  int w_sign;
  unsigned int w_low;
  long long w_product;
  unsigned int step_v_low;
  int v_sign;
  unsigned int v_low;
  long long v_product;
  unsigned int step_u_low;
  int u_sign;
  unsigned int u_low;
  long long u_product;
  unsigned int step_shade_low;
  int shade_sign;
  unsigned int shade_low;
  long long shade_product;
  Gradients *top_bytes;
  unsigned int step_red_low;
  int red_sign;
  unsigned int red_low;
  long long red_product;
  unsigned int step_green_low;
  int green_sign;
  unsigned int green_low;
  long long green_product;
  unsigned int step_blue_low;
  int blue_sign;
  unsigned int blue_low;
  long long blue_product;

  top = (EdgePoint *)((int)points + top_index * 48);
  top_y = top->top_y;
  bottom = (EdgePoint *)((int)points + bottom_index * 48);
  edge->top_y = top_y;
  rows = bottom->top_y - top_y;
  edge->rows = rows;
  if (rows == 0) {
    return;
  }
  bottom_y = bottom->top_y;
  start_y = top->top_y;
  top_x = *(int *)((int)points + top_index * 48);
  bottom_x = *(int *)((int)points + bottom_index * 48);
  edge->unknown_0 = top_x * 0x10000;
  step_x = (bottom_x - top_x) * 0x10000 / (bottom_y - start_y);
  top_values = (TopValues *)((int)gradients + top_index * 4);
  edge->step_x = step_x;
  edge->unknown_50 = top_values->unknown_78;
  step_sign = step_x >> 31;
  step_w_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  w_sign = gradients->u_over_w_step >> 31;
  w_low = (*(unsigned int *)&gradients->u_over_w_step >> 1) | (w_sign << 31);
  w_product = (unsigned long long)w_low * (unsigned long long)step_w_low;
  edge->unknown_54 = ((w_low * (step_sign >> 1) + ((w_sign >> 1) * step_w_low + (int)(w_product >> 32))) << 18 |
                      (unsigned int)w_product >> 14) +
                     gradients->unknown_9c;
  edge->unknown_58 = top_values->unknown_84;
  step_v_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  v_sign = gradients->v_over_w_step >> 31;
  v_low = (*(unsigned int *)&gradients->v_over_w_step >> 1) | (v_sign << 31);
  v_product = (unsigned long long)v_low * (unsigned long long)step_v_low;
  edge->unknown_5c = ((v_low * (step_sign >> 1) + ((v_sign >> 1) * step_v_low + (int)(v_product >> 32))) << 18 |
                      (unsigned int)v_product >> 14) +
                     gradients->unknown_a4;
  edge->unknown_48 = top_values->unknown_6c * 0x10000;
  step_u_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  u_sign = gradients->inv_w_step >> 31;
  u_low = (*(unsigned int *)&gradients->inv_w_step >> 1) | (u_sign << 31);
  u_product = (unsigned long long)u_low * (unsigned long long)step_u_low;
  edge->unknown_4c = ((u_low * (step_sign >> 1) + ((u_sign >> 1) * step_u_low + (int)(u_product >> 32))) << 18 |
                      (unsigned int)u_product >> 14) +
                     gradients->unknown_94;
  edge->unknown_40 = top_values->unknown_28 * 0x10000;
  step_shade_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  shade_sign = gradients->depth_step >> 31;
  shade_low = (*(unsigned int *)&gradients->depth_step >> 1) | (shade_sign << 31);
  shade_product = (unsigned long long)shade_low * (unsigned long long)step_shade_low;
  edge->unknown_44 =
      ((shade_low * (step_sign >> 1) + ((shade_sign >> 1) * step_shade_low + (int)(shade_product >> 32))) << 18 |
       (unsigned int)shade_product >> 14) +
      gradients->unknown_68;
  top_bytes = (Gradients *)((int)gradients + top_index);
  edge->unknown_20 = top_bytes->first_red * 0x10000;
  step_red_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  red_sign = gradients->red_step >> 31;
  red_low = (*(unsigned int *)&gradients->red_step >> 1) | (red_sign << 31);
  red_product = (unsigned long long)red_low * (unsigned long long)step_red_low;
  edge->unknown_24 = ((red_low * (step_sign >> 1) + ((red_sign >> 1) * step_red_low + (int)(red_product >> 32))) << 18 |
                      (unsigned int)red_product >> 14) +
                     gradients->unknown_48;
  edge->unknown_28 = top_bytes->first_green * 0x10000;
  step_green_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  green_sign = gradients->green_step >> 31;
  green_low = (*(unsigned int *)&gradients->green_step >> 1) | (green_sign << 31);
  green_product = (unsigned long long)green_low * (unsigned long long)step_green_low;
  edge->unknown_2c =
      ((green_low * (step_sign >> 1) + ((green_sign >> 1) * step_green_low + (int)(green_product >> 32))) << 18 |
       (unsigned int)green_product >> 14) +
      gradients->unknown_50;
  edge->unknown_30 = top_bytes->first_blue_word * 0x10000;
  step_blue_low = (unsigned int)step_x >> 1 | (step_sign << 31);
  blue_sign = gradients->blue_step >> 31;
  blue_low = (*(unsigned int *)&gradients->blue_step >> 1) | (blue_sign << 31);
  blue_product = (unsigned long long)blue_low * (unsigned long long)step_blue_low;
  edge->unknown_34 =
      ((blue_low * (step_sign >> 1) + ((blue_sign >> 1) * step_blue_low + (int)(blue_product >> 32))) << 18 |
       (unsigned int)blue_product >> 14) +
      gradients->unknown_58;
}

TriangleBuffer *TriangleBuffer_Create(TriangleBuffer *buffer) {
  int *vertex_step;

  if (buffer == NULL) {
    buffer = (TriangleBuffer *)operator_new(15776);
    if (buffer == NULL) {
      return buffer;
    }
  }
  Matrix_Create((Matrix *)((int)buffer + 100));
  buffer->max_vertices = 1950;
  buffer->vertices = (int)operator_new_array(0x16da0);
  buffer->vertex_count = 0;
  buffer->index_count = 0;
  buffer->unknown_20 = 0;
  vertex_step = (int *)((int)buffer + 28);
  *vertex_step = 6;
  buffer->clip_flags = (int)operator_new_array(*(unsigned int *)&buffer->max_vertices / 3 * 4);
  buffer->unknown_28 = 1950;
  return buffer;
}
