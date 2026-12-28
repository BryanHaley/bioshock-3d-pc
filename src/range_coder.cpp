// The arithmetic coder under the text compression.

#include "bioshock.h"

int BoundingBox::GetCumulativeFrequency(unsigned int total_frequency) {
  unsigned int step;
  unsigned int target;

  RangeDecoder_Normalize((RangeDecoderState *)this);
  step = *(unsigned int *)&range / total_frequency;
  range_step = step;
  target = *(unsigned int *)this / step;
  if (target >= total_frequency) {
    return total_frequency - 1;
  }
  return target;
}

void RangeDecoder_Normalize(RangeDecoderState *decoder) {
  unsigned int byte;

  while (*(unsigned int *)&decoder->range <= 0x800000) {
    decoder->low = (decoder->held_byte * 128 & 255) | (decoder->low << 8);
    byte = decoder->input->Read();
    decoder->held_byte = (signed char)byte;
    decoder->low |= byte >> 1;
    decoder->range *= 256;
  }
}

void RangeDecoder_Start(RangeDecoder *decoder, ByteStream *stream) {
  unsigned int first_byte;

  decoder->input = stream;
  stream->Read();
  first_byte = decoder->input->Read();
  decoder->held_byte = (signed char)first_byte;
  decoder->low = first_byte >> 1;
  decoder->range = 128;
}

void BoundingBox::Update(unsigned int total_frequency, int cumulative_frequency, int frequency) {
  int step;
  int low_offset;
  int new_range;

  step = range_step;
  low_offset = step * cumulative_frequency;
  low = (Model *)((int)low - low_offset);
  if ((unsigned int)(cumulative_frequency + frequency) >= total_frequency) {
    new_range = range - low_offset;
  } else {
    new_range = step * frequency;
  }
  range = new_range;
}

void BoundingBox::Encode(unsigned int total_frequency, int cumulative_frequency, int frequency) {
  int step;
  int low_offset;
  int new_range;

  RangeEncoder_Normalize((RangeEncoderState *)this);
  step = *(unsigned int *)&range / total_frequency;
  low_offset = step * cumulative_frequency;
  if ((unsigned int)(cumulative_frequency + frequency) < total_frequency) {
    new_range = step * frequency;
  } else {
    new_range = range - low_offset;
  }
  range = new_range;
  low = (Model *)((int)low + low_offset);
}

void RangeEncoder_Normalize(RangeEncoderState *encoder) {
  int pending;

  while (*(unsigned int *)&encoder->range <= 0x800000) {
    if (*(unsigned int *)encoder < 0x40000000 || (unsigned int)(encoder->low - 0x40000000) < 0x3f800000) {
      ByteOutput_Put(encoder->output, encoder->held_byte);
      while (encoder->pending != 0) {
        ByteOutput_Put(encoder->output, 255);
        encoder->pending--;
      }
      encoder->held_byte = (signed char)(*(unsigned int *)encoder >> 23);
    } else if ((encoder->low & 0x80000000) == 0) {
      pending = encoder->pending;
      encoder->pending = pending + 1;
    } else {
      ByteOutput_Put(encoder->output, encoder->held_byte + 1);
      while (encoder->pending != 0) {
        ByteOutput_Put(encoder->output, 0);
        encoder->pending--;
      }
      encoder->held_byte = (signed char)(*(unsigned int *)encoder >> 23);
    }
    encoder->range *= 256;
    encoder->low = encoder->low * 256 & 0x7fffffff;
  }
}

void BoundingBox::Start(int byte_count) {
  link.y = byte_count;
  low = NULL;
  range = 0x80000000;
  *(unsigned char *)&link = 177;
  range_step = 0;
}
