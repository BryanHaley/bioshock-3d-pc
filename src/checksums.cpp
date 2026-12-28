// The CRC-32 and Adler-32 sums that PNG and zlib files carry.

#include "bioshock.h"

int Adler32_Compute(int checksum, DataBuffer *data, int size) { return Adler32_Update(checksum, 1, data, size); }

int Adler32_Update(int checksum, unsigned int value, DataBuffer *data, unsigned int size) {
  unsigned int low_sum;
  unsigned int high_sum;
  int chunk;
  unsigned char byte;

  low_sum = value * 0x10000 >> 16;
  high_sum = value >> 16;
  while (size != 0) {
    if (size > 5550) {
      chunk = 5550;
    } else {
      chunk = size;
    }
    size -= chunk;
    for (; chunk != 0; chunk--) {
      byte = data->byte;
      low_sum = byte + low_sum;
      high_sum += low_sum;
      data = (DataBuffer *)&data->gray;
    }
    low_sum %= 65521;
    high_sum %= 65521;
  }
  return low_sum | (high_sum << 16);
}

void Crc32_BuildTable(int unused) {
  unsigned int byte_value;
  unsigned int remainder;
  unsigned int bit;

  byte_value = 0;
  do {
    remainder = byte_value;
    bit = 0;
    do {
      if ((remainder & 1) != 0) {
        remainder = (remainder >> 1) ^ -306674912;
      } else {
        remainder >>= 1;
      }
      bit++;
    } while (bit < 8);
    *(int *)((int)crc_table + byte_value * 4) = remainder;
    byte_value++;
  } while (byte_value < 256);
  crc_table_built = 1;
}

int Crc32_Update(int checksum, DataBuffer *data, unsigned int crc, unsigned int size) {
  unsigned int i;
  unsigned char byte;

  if (crc_table_built == 0) {
    Crc32_BuildTable(crc_table_built);
  }
  for (i = 0; i < size; i++) {
    byte = *(signed char *)((int)data + i);
    crc = *(int *)((int)crc_table + ((byte ^ crc) & 255) * 4) ^ (crc >> 8);
  }
  return crc;
}
