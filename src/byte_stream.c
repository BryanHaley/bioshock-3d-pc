// Reads and writes data one byte or one bit at a time.

#include "bioshock.h"

int BitStream_ReadBit(unsigned int *bit_position, DataBuffer *data) {
  unsigned int position;
  unsigned char value;

  position = *(int *)&*bit_position;
  value = *(signed char *)((int)data + (position >> 3));
  *(int *)&*bit_position = position + 1;
  return (unsigned int)value >> (position & 7) & 1;
}

int BitStream_ReadBitHighFirst(int *bit_position, DataBuffer *data) {
  unsigned int position;
  unsigned char value;

  position = *bit_position;
  value = *(signed char *)((int)data + (position >> 3));
  *bit_position = position + 1;
  return (unsigned int)value >> ((7 - position) & 7) & 1;
}

DataBuffer *BitStream_ReadBits(unsigned int *bit_position, DataBuffer *data, unsigned int bit_count) {
  unsigned int bit;
  DataBuffer *value;

  bit = 0;
  value = NULL;
  for (; bit < bit_count; bit++) {
    value = (DataBuffer *)((int)value + (BitStream_ReadBit(bit_position, data) << bit));
  }
  return value;
}

int BitStream_ReadBitsHighFirst(int *bit_position, DataBuffer *data, unsigned int bit_count) {
  unsigned int bit;
  int value;

  bit = bit_count - 1;
  value = 0;
  for (; bit < bit_count; bit--) {
    value += BitStream_ReadBitHighFirst(bit_position, data) << bit;
  }
  return value;
}

void BitStream_SetBitHighFirst(Position9 *position, DataBuffer *data, int bit) {
  DataBuffer *byte;

  byte = (DataBuffer *)((int)data + (*(unsigned int *)&*position >> 3));
  *(unsigned char *)&*byte = byte->byte | (signed char)(bit << ((7 - position->unknown_0) & 7));
  position->unknown_0++;
}

void BitStream_WriteBit(int *bit_position, ByteArray *stream, int bit) {
  int last_byte;

  if ((*bit_position & 7) == 0) {
    ByteArray_Append(stream, 0);
  }
  last_byte = (int)stream->data + stream->count - 1;
  *(signed char *)last_byte |= (signed char)(bit << (*bit_position & 7));
  (*bit_position)++;
}

void BitStream_WriteBits(int *bit_position, ByteArray *stream, unsigned int value, unsigned int bit_count) {
  unsigned int i;

  for (i = 0; i < bit_count; i++) {
    BitStream_WriteBit(bit_position, stream, (value >> i) & 1);
  }
}

void BitStream_WriteBitsReversed(int *bit_position, ByteArray *stream, unsigned int value, unsigned int bit_count) {
  unsigned int i;

  for (i = 0; i < bit_count; i++) {
    BitStream_WriteBit(bit_position, stream, (value >> (bit_count - 1 - i)) & 1);
  }
}

ByteStream *ByteStream_Create(ByteStream *stream) {
  if (stream == NULL) {
    stream = (ByteStream *)operator_new(20);
    if (stream == NULL) {
      return stream;
    }
  }
  stream->data = 0;
  stream->output = NULL;
  stream->position = 0;
  stream->output_length = 0;
  return stream;
}

int ByteStream_Read(ByteStream *stream) {
  unsigned char byte;

  if ((int)stream->size != stream->position) {
    byte = *(signed char *)(stream->data + stream->position);
    stream->position++;
    return byte;
  }
  return 255;
}

void ByteOutput_Put(ByteOutput *output, int byte) {
  int length;

  length = output->length;
  output->length = length + 1;
  output->data[length] = (signed char)byte;
}

int Inflate_ReadBit(Inflater *inflater, Compressed *data, int *position, int *bit_mask) {
  int bit;
  unsigned int next_mask;
  int old_position;

  bit = *(unsigned char *)((int)data + *position) & *bit_mask;
  next_mask = *bit_mask * 2;
  *bit_mask = next_mask;
  if (next_mask >= 256) {
    *bit_mask = 1;
    old_position = *position;
    *position = old_position + 1;
  }
  if (bit != 0) {
    return 1;
  }
  return 0;
}

int ReadBigEndian32(Bytes2 *bytes) {
  return bytes->unknown_3 + bytes->unknown_2 * 256 + bytes->unknown_1 * 0x10000 + bytes->unknown_0 * 0x1000000;
}

RotationKeys5 *ReadLittleEndian16(Bytes *bytes) {
  return (RotationKeys5 *)(bytes->unknown_0 | (short)(bytes->unknown_1 << 8));
}

AnyData *ReadLittleEndian32(Bytes *bytes) {
  return (AnyData *)(bytes->unknown_0 |
                     ((bytes->unknown_3 << 24) | (bytes->unknown_2 << 16) | (bytes->unknown_1 << 8)));
}
