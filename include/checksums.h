#ifndef CHECKSUMS_H
#define CHECKSUMS_H

#include "common.h"

extern int crc_table_built;
extern char crc_table[];

int Adler32_Compute(int, DataBuffer *, int);
int Adler32_Update(int, unsigned int, DataBuffer *, unsigned int);
void Crc32_BuildTable(int);
int Crc32_Update(int, DataBuffer *, unsigned int, unsigned int);

#endif
