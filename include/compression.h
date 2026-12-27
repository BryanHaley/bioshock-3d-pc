#ifndef COMPRESSION_H
#define COMPRESSION_H

#include "common.h"

struct PpmModel {
  int total;
  int cumulative;
  int frequency;
  int order;
  int symbol;
  int previous;
  int previous2;
  int previous3;
  unsigned char halved;
  char reserved_21[255];
  int escape_base;
  int escape_total;
  int reserved_128[213504];
  SymbolNode *found_pair;
  int reserved_d092c[65536];
  TripleContext *triple_context;
  TripleSymbol *found_triple;
  int symbol_next;
  int symbol_end;
  int context_next;
  int context_end;
  int symbol_block;
  int reserved_110948[99];
  int symbol_block_count;
  int context_block;
  int reserved_110adc[99];
  int context_block_count;
  unsigned char is_full;
  char reserved_110c6d[3];
  int pair_key;
  int hash;
  char *triple_key;
  BoundingBox *coder;
};

struct PpmContext {
  int reserved_0[16458];
  int escape_count;
  int reserved_1012c[255];
  int symbol_total;
  int reserved_1052c[262406];
  int symbol_block;
  int reserved_110948[100];
  int context_block;
};

struct PairTable {
  int reserved_0[16970];
  SymbolCell *symbol_cell;
  int total;
  int unknown_10930;
};

struct Row {
  int reserved_0[74];
  unsigned char unknown_128;
};

struct PairContext {
  int reserved_0[16970];
  SymbolNode *symbols;
  int total;
  int escape;
};

struct SymbolNode {
  unsigned char symbol;
  unsigned char count;
  char reserved_2[2];
  SymbolNode *next;
};

struct TripleContext {
  TripleContext *next;
  int key;
  TripleSymbol *symbols;
  int total;
  int escape;
};

struct TripleSymbol {
  unsigned char symbol;
  unsigned char count;
  char reserved_2[2];
  TripleSymbol *next;
};

struct Block78 {
  char reserved_0[1];
  unsigned char unknown_1;
  char reserved_2[2];
  SymbolCell *symbol_cell;
};

struct Block80 {
  ContextCell *context_cell;
  int unknown_4;
  SymbolCell *symbol_cell;
};

struct Block81 {
  char reserved_0[1];
  unsigned char unknown_1;
  char reserved_2[2];
  SymbolCell *symbol_cell;
};

struct PpmStore {
  int reserved_0[3];
  int unknown_c;
  signed char unknown_10;
  char reserved_11[854295];
  Block81 *unknown_d0928;
  int reserved_d092c[65536];
  Block80 *unknown_11092c;
  Block78 *unknown_110930;
  SymbolCell *symbol_next;
  int symbol_end;
  ContextCell *context_next;
  int context_end;
  int reserved_110944[100];
  int symbol_block_count;
  int reserved_110ad8[100];
  int context_block_count;
  unsigned char is_full;
  char reserved_110c6d[3];
  int pair_key;
  int unknown_110c74;
  int key_copy;
};

struct SymbolCell {
  signed char symbol;
  unsigned char count;
  char reserved_2[2];
  SymbolCell *next;
};

struct ContextCell {
  int unknown_0;
  int key_copy;
  SymbolCell *symbol_cell;
  int unknown_c;
  int unknown_10;
};

PpmModel *PpmModel_Create(PpmModel *, BoundingBox *);
void PpmModel_Clear(PpmModel *);
void PpmModel_CountOrder0(PpmModel *);
void PpmModel_CountOrder1(PpmModel *);
void PpmModel_CountOrder2(PpmStore *);
void PpmModel_CountOrder2Packing(PpmStore *, int, int);
void PpmModel_CountOrder3(PpmStore *, int, int);
void PpmModel_CountOrder3Packing(PpmStore *, int, int);
void PpmModel_DecodeOrder0(PpmModel *);
void PpmModel_DecodeOrder1(PpmModel *, int, int, PpmModel *);
void PpmModel_DecodeOrder2(PpmModel *, int, int, PpmModel *);
void PpmModel_DecodeOrder3(PpmModel *);
int PpmModel_EncodeOrder0(PpmModel *);
int PpmModel_EncodeOrder1(PpmModel *, int, int);
int PpmModel_EncodeOrder2(PpmModel *, int, int);
int PpmModel_EncodeOrder3(PpmModel *, char *);
void PpmModel_EncodeRange(PpmModel *);
void PpmModel_EscapeOrder0(PpmModel *, char *);
void PpmModel_EscapeOrder1(PpmModel *, char *);
void PpmModel_EscapeOrder2(PpmModel *, int, char *);
void PpmModel_EscapeOrder3(PpmModel *, TripleContext *, char *);
int PpmModel_FindOrder3(PpmModel *);
void PpmModel_FreePools(PpmModel *);
void PpmModel_HalveOrder2Counts(PpmStore *, int, int);
void PpmModel_InitPools(PpmModel *);
ContextCell *PpmModel_NewContextCell(PpmStore *, int, int);
SymbolCell *PpmModel_NewSymbolCell(PpmStore *);
void PpmModel_SetTotalOrder1(PpmModel *, int, int, PpmModel *);
void PpmModel_SetTotalOrder2(PpmModel *, char *, int, PpmModel *);
void PpmModel_UseFlatOdds(PpmModel *);
int Compress(int, int, unsigned int);
int Decompress(int, char *, AnyData *, int);
void RangeEncoder_Finish(RangeEncoder *);

#endif
