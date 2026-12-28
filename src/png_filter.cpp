// Undoes the filters that PNG files use to pack rows of pixels better.

#include "bioshock.h"

void OwnedImage::SwapRowBuffers(Unused *unused) {
  PngImage *old_row;
  OtherRow *other_row;

  if (row_buffers != 0) {
    old_row = current_row;
    other_row = (OtherRow *)&current_row;
    other_row->unknown_0 = previous_row;
    other_row->current_row = old_row;
  }
}

int PngFilter_PaethPredict(int left, int up, int up_left) {
  int estimate;
  int left_error;
  int up_error;
  int up_left_error;

  estimate = left + up - up_left;
  if (estimate > left) {
    left_error = estimate - left;
  } else {
    left_error = left - estimate;
  }
  if (estimate <= up) {
    up_error = up - estimate;
  } else {
    up_error = estimate - up;
  }
  if (estimate > up_left) {
    up_left_error = estimate - up_left;
  } else {
    up_left_error = up_left - estimate;
  }
  if (left_error <= up_error && left_error <= up_left_error) {
    return left;
  }
  if (up_error > up_left_error) {
    return up_left;
  }
  return up;
}

void PngImage::UnfilterScanline(unsigned char *previous_row, int column, int row_index, int pixel_bytes,
                                int filter_type) {
  int offset;
  int position;
  int byte_index;
  int above;
  int left_position;
  int left;
  int up;
  int upper_left;
  signed char is_left_nearest;
  int predictor;
  int left_distance;
  int up_distance;
  int corner_distance;
  int paeth_index;
  unsigned char left_value;
  unsigned char up_value;
  int copy_index;
  unsigned char corner_value;

  offset = column * pixel_bytes;
  if (filter_type != 1) {
    if (filter_type != 2) {
      if (filter_type == 3) {
        position = 0;
        while (position < pixel_bytes) {
          position++;
          if (column > 0) {
            byte_index = *(unsigned char *)((int)this + (offset - pixel_bytes));
          } else {
            byte_index = 0;
          }
          if (row_index <= 0) {
            above = 0;
          } else {
            above = previous_row[offset];
          }
          *(unsigned char *)((int)this + offset) =
              (signed char)(((unsigned int)(above + byte_index) >> 1) + *(unsigned char *)((int)this + offset));
          offset++;
        }
      } else {
        if (filter_type != 4) {
          return;
        }
        left_position = 0;
        upper_left = 0;
        while (left_position < pixel_bytes) {
          if (column > 0) {
            left = *(unsigned char *)((int)this + (offset - pixel_bytes));
          } else {
            left = 0;
          }
          if (row_index > 0) {
            up = previous_row[offset];
          } else {
            up = 0;
          }
          is_left_nearest = column > 0;
          if (column > 0) {
            is_left_nearest = row_index > 0;
            if (row_index > 0) {
              upper_left = previous_row[offset - pixel_bytes];
              is_left_nearest = row_index > 0;
            }
          }
          if (!is_left_nearest) {
            upper_left = 0;
          }
          predictor = left + up - upper_left;
          if (predictor > left) {
            left_distance = predictor - left;
          } else {
            left_distance = left - predictor;
          }
          if (predictor > up) {
            up_distance = predictor - up;
          } else {
            up_distance = up - predictor;
          }
          if (predictor > upper_left) {
            corner_distance = predictor - upper_left;
          } else {
            corner_distance = upper_left - predictor;
          }
          if (left_distance <= up_distance && left_distance <= corner_distance) {
            corner_value = (signed char)left;
          } else if (up_distance <= corner_distance) {
            corner_value = (signed char)up;
          } else {
            corner_value = (signed char)upper_left;
          }
          upper_left = *(unsigned char *)((int)this + offset);
          left_position++;
          *(unsigned char *)((int)this + offset) = (signed char)(corner_value + upper_left);
          offset++;
        }
      }
    } else if (row_index > 0) {
      paeth_index = 0;
      while (paeth_index < pixel_bytes) {
        left_value = *(signed char *)((int)this + offset);
        up_value = *(signed char *)&previous_row[offset];
        paeth_index++;
        *(unsigned char *)((int)this + offset) = (signed char)(left_value + up_value);
        offset++;
      }
    }
  } else if (column > 0) {
    copy_index = 0;
    while (copy_index < pixel_bytes) {
      copy_index++;
      *(unsigned char *)((int)this + offset) = (signed char)(*(unsigned char *)((int)this + offset) +
                                                             *(unsigned char *)((int)this + (offset - pixel_bytes)));
      offset++;
    }
  }
}
