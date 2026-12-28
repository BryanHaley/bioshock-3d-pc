#ifndef COMPRESSION_H
#define COMPRESSION_H

#include "common.h"

class PpmModel {
public:
  PpmModel(BoundingBox *coder);

  void Clear();
  void CountOrder0();
  void CountOrder1();
  void CountOrder2();
  void DecodeOrder0();
  void DecodeOrder3();
  int EncodeOrder0();
  int EncodeOrder3(char *unused);
  void EncodeRange();
  void EscapeOrder0(char *unused);
  void EscapeOrder1(char *unused);
  void EscapeOrder2(int unused, char *unused2);
  void EscapeOrder3(TripleContext *unused, char *unused2);
  int FindOrder3();
  void FreePools();
  void HalveOrder2Counts(int unused, int unused2);
  void InitPools();
  ContextCell *NewContextCell(int unused, int unused2);
  SymbolCell *NewSymbolCell();
  void SetTotalOrder1(int unused, int unused2, PpmModel *other);
  void SetTotalOrder2(char *unused, int unused2, PpmModel *other);
  void UseFlatOdds();

  int total;
  int cumulative;
  int frequency;
  int order;
  int symbol;
  int previous;
  int previous2;
  int previous3;
  unsigned char halved;
  char reserved_21[3];
  int reserved_24[63];
  int escape_base;
  int escape_total;
  int reserved_128[213504];
  Block81 *found_pair;
  int reserved_d092c[65536];
  Block80 *triple_context;
  Block78 *found_triple;
  SymbolCell *symbol_next;
  int symbol_end;
  ContextCell *context_next;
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
  int key_copy;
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

void PpmModel_CountOrder2Packing(PpmModel *, int, int);
void PpmModel_CountOrder3(PpmModel *, int, int);
void PpmModel_CountOrder3Packing(PpmModel *, int, int);
void PpmModel_DecodeOrder1(PpmModel *, int, int, PpmModel *);
void PpmModel_DecodeOrder2(PpmModel *, int, int, PpmModel *);
int PpmModel_EncodeOrder1(PpmModel *, int, int);
int PpmModel_EncodeOrder2(PpmModel *, int, int);
int Compress(int, int, unsigned int);
int Decompress(int, char *, AnyData *, int);
void RangeEncoder_Finish(RangeEncoder *);

#endif
