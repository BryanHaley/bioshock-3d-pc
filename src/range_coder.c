// The arithmetic coder under the text compression.

#include "bioshock.h"

int RangeDecoder_GetCumulativeFrequency(BoundingBox *coder, unsigned int total_frequency) {
  unsigned int step;
  unsigned int target;

  RangeDecoder_Normalize((RangeDecoderState *)coder);
  step = *(unsigned int *)&coder->range / total_frequency;
  coder->range_step = step;
  target = *(unsigned int *)&*coder / step;
  if (target >= total_frequency) {
    return total_frequency - 1;
  }
  return target;
}

void RangeDecoder_Normalize(RangeDecoderState *decoder) {
  unsigned int byte;

  while (*(unsigned int *)&decoder->range <= 0x800000) {
    decoder->low = (decoder->held_byte * 128 & 255) | (decoder->low << 8);
    byte = ByteStream_Read(decoder->input);
    decoder->held_byte = (signed char)byte;
    decoder->low |= byte >> 1;
    decoder->range *= 256;
  }
}

void RangeDecoder_Start(RangeDecoder *decoder, ByteStream *stream) {
  unsigned int first_byte;

  decoder->input = stream;
  ByteStream_Read(stream);
  first_byte = ByteStream_Read(decoder->input);
  decoder->held_byte = (signed char)first_byte;
  decoder->low = first_byte >> 1;
  decoder->range = 128;
}

void RangeDecoder_Update(BoundingBox *coder, unsigned int total_frequency, int cumulative_frequency, int frequency) {
  int step;
  int low_offset;
  int new_range;

  step = coder->range_step;
  low_offset = step * cumulative_frequency;
  coder->low -= low_offset;
  if ((unsigned int)(cumulative_frequency + frequency) >= total_frequency) {
    new_range = coder->range - low_offset;
  } else {
    new_range = step * frequency;
  }
  coder->range = new_range;
}

void RangeEncoder_Encode(BoundingBox *coder, unsigned int total_frequency, int cumulative_frequency, int frequency) {
  int step;
  int low_offset;
  int new_range;

  RangeEncoder_Normalize((RangeEncoderState *)coder);
  step = *(unsigned int *)&coder->range / total_frequency;
  low_offset = step * cumulative_frequency;
  if ((unsigned int)(cumulative_frequency + frequency) < total_frequency) {
    new_range = step * frequency;
  } else {
    new_range = coder->range - low_offset;
  }
  coder->range = new_range;
  coder->low += low_offset;
}

void RangeEncoder_Normalize(RangeEncoderState *encoder) {
  int pending;

  while (*(unsigned int *)&encoder->range <= 0x800000) {
    if (*(unsigned int *)&*encoder < 0x40000000 || (unsigned int)(encoder->low - 0x40000000) < 0x3f800000) {
      ByteOutput_Put(encoder->output, encoder->held_byte);
      while (encoder->pending != 0) {
        ByteOutput_Put(encoder->output, 255);
        encoder->pending--;
      }
      encoder->held_byte = (signed char)(*(unsigned int *)&*encoder >> 23);
    } else if ((encoder->low & 0x80000000) == 0) {
      pending = encoder->pending;
      encoder->pending = pending + 1;
    } else {
      ByteOutput_Put(encoder->output, encoder->held_byte + 1);
      while (encoder->pending != 0) {
        ByteOutput_Put(encoder->output, 0);
        encoder->pending--;
      }
      encoder->held_byte = (signed char)(*(unsigned int *)&*encoder >> 23);
    }
    encoder->range *= 256;
    encoder->low = encoder->low * 256 & 0x7fffffff;
  }
}

void RangeEncoder_Start(BoundingBox *coder, int byte_count) {
  coder->link.y = byte_count;
  coder->low = 0;
  coder->range = 0x80000000;
  *(unsigned char *)&coder->link = 177;
  coder->range_step = 0;
}
