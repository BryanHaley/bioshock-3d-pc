#ifndef BYTE_STREAM_H
#define BYTE_STREAM_H

#include "common.h"

struct ByteOutput {
  int reserved_0;
  unsigned char *data;
  int reserved_8;
  int length;
};

class ByteStream {
public:
  ByteStream();

  int Read();

  int data;
  char *output;
  int position;
  int output_length;
  AnyData *size;
};

struct RotationKeys5 {
  int reserved_0;
};

int BitStream_ReadBit(unsigned int *, DataBuffer *);
int BitStream_ReadBitHighFirst(int *, DataBuffer *);
DataBuffer *BitStream_ReadBits(unsigned int *, DataBuffer *, unsigned int);
int BitStream_ReadBitsHighFirst(int *, DataBuffer *, unsigned int);
void BitStream_SetBitHighFirst(Position9 *, DataBuffer *, int);
void BitStream_WriteBit(int *, ByteArray *, int);
void BitStream_WriteBits(int *, ByteArray *, unsigned int, unsigned int);
void BitStream_WriteBitsReversed(int *, ByteArray *, unsigned int, unsigned int);
void ByteOutput_Put(ByteOutput *, int);
int Inflate_ReadBit(Inflater *, Compressed *, int *, int *);
int ReadBigEndian32(Bytes2 *);

#endif
