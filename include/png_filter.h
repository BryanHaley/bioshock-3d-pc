#ifndef PNG_FILTER_H
#define PNG_FILTER_H

#include "common.h"

struct OtherRow {
  unsigned char *unknown_0;
  PngImage *current_row;
};

int PngFilter_PaethPredict(int, int, int);

#endif
