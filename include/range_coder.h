#ifndef RANGE_CODER_H
#define RANGE_CODER_H

#include "common.h"

struct RangeEncoder {
  unsigned int low;
  int reserved_4;
  int pending;
  unsigned char held_byte;
  char reserved_d[3];
  ByteOutput *output;
};

struct RangeEncoderState {
  int low;
  int range;
  int pending;
  unsigned char held_byte;
  char reserved_d[3];
  ByteOutput *output;
};

struct RangeDecoder {
  int low;
  int range;
  int reserved_8;
  unsigned char held_byte;
  char reserved_d[3];
  ByteStream *input;
};

struct RangeDecoderState {
  int low;
  int range;
  int reserved_8;
  unsigned char held_byte;
  char reserved_d[3];
  ByteStream *input;
};

void RangeDecoder_Normalize(RangeDecoderState *);
void RangeDecoder_Start(RangeDecoder *, ByteStream *);
void RangeEncoder_Normalize(RangeEncoderState *);

#endif
