// Rectangles on the screen.

#include "bioshock.h"

void Box_FromCorners(Box *box, int left, int top, int right, int bottom) {
  int width;
  int height;

  box->center_x = (left + right) >> 1;
  width = right - left;
  if (width < 0) {
    width = -width;
  }
  height = bottom - top;
  box->center_y = (top + bottom) >> 1;
  box->half_width = width >> 1;
  if (height < 0) {
    height = -height;
  }
  box->half_height = height >> 1;
}

void Box_Intersect(Box *result, int first_x, int first_y, int first_half_width, int first_half_height, int second_x,
                   int second_y, int second_half_width, int second_half_height) {
  int distance_x;
  int distance_y;
  int reach_x;
  int left;
  int right;
  int overlap_left;
  int other_right;
  int top;
  int other_top;
  int other_bottom;
  int bottom;
  int width;
  int height;
  int unset;

  distance_x = first_x - second_x;
  if (distance_x < 0) {
    distance_x = -distance_x;
  }
  distance_y = first_y - second_y;
  reach_x = first_half_width + second_half_width;
  if (distance_y < 0) {
    distance_y = -distance_y;
  }
  if (!(reach_x > distance_x && first_half_height + second_half_height > distance_y)) {
    result->half_height = -1;
    result->half_width = -1;
    result->center_y = unset;
    result->center_x = unset;
  } else {
    left = first_x - first_half_width;
    right = first_x + first_half_width;
    overlap_left = second_x - second_half_width;
    if (left > overlap_left) {
      overlap_left = left;
    }
    other_right = second_x + second_half_width;
    if (right >= other_right) {
      right = other_right;
    }
    top = first_y - first_half_height;
    other_top = second_y - second_half_height;
    if (top <= other_top) {
      top = other_top;
    }
    other_bottom = second_y + second_half_height;
    bottom = first_y + first_half_height;
    if (bottom >= other_bottom) {
      bottom = other_bottom;
    }
    width = overlap_left - right;
    if (width < 0) {
      width = -width;
    }
    height = top - bottom;
    if (height < 0) {
      height = -height;
    }
    result->center_x = overlap_left + (width >> 1);
    result->center_y = top + (height >> 1);
    result->half_width = width >> 1;
    result->half_height = height >> 1;
  }
}

void Rect_CreateCopy(Rect2 *rect, ImageSource *source) {
  if (rect == NULL) {
    rect = (Rect2 *)operator_new(16);
  }
  if (rect != NULL) {
    rect->unknown_0 = source->chars;
    rect->unknown_4 = source->source_depth;
    rect->unknown_8 = source->source_palette;
    rect->unknown_c = source->unknown_c;
  }
}

void Rect_Copy(Destination *destination, Colour *source) {
  destination->min_z = (char *)source->red;
  destination->unknown_4 = source->green;
  destination->unknown_8 = source->blue;
  destination->unknown_c = source->alpha;
}
