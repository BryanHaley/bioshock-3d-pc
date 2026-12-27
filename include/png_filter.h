#ifndef PNG_FILTER_H
#define PNG_FILTER_H

#include "common.h"

struct OtherRow {
  unsigned char *unknown_0;
  CurrentRow *current_row;
};

void PngDecoder_SwapRowBuffers(PngDecoder *, Unused *);
int PngFilter_PaethPredict(int, int, int);
void PngImage_UnfilterScanline(CurrentRow *, unsigned char *, int, int, int, int);

#endif
