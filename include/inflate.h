#ifndef INFLATE_H
#define INFLATE_H

#include "common.h"
#include "lists.h"

struct CountSlot {
  int old_count;
};

struct DeflateSettings {
  int window_size;
  int use_matching;
};

struct Inflator {
  int error;
  UintArray literal_tree;
  UintArray distance_tree;
  UintArray code_length_tree;
};

struct OutPosition {
  DataBuffer *out;
};

struct Inflater {
  int *unknown_0;
};

struct Compressed {
  signed char method_byte;
  signed char flag_byte;
};

extern const char table_48[];
extern const char length_base_by_symbol[];
extern const char length_extra_bits_by_symbol[];
extern int max_match_length;
extern int hash_value_count;
extern int hash_byte_count;
extern int hash_shift;
extern char length_base_table[];
extern char length_extra_bits_table[];
extern char distance_base_table[];
extern char distance_extra_bits_table[];
extern char code_length_order[];
extern char adler_checksum_object[];

void Deflate_AddMatch(IndexArray *, int, int);
void Deflate_CompressDynamic(DeflateSettings *, ByteArray *, DataBuffer *, DeflateSettings *);
void Deflate_CompressFixed(DeflateSettings *, ByteArray *, DataBuffer *, DeflateSettings *);
void Deflate_EncodeMatches(IndexArray *, DataBuffer *, unsigned int, unsigned int);
void Deflate_EncodeMatchesSlow(IndexArray *, Data *, unsigned int, unsigned int);
int Deflate_FindCodeIndex(int *, int, unsigned int);
DataBuffer *Deflate_HashTriple(DataBuffer *, unsigned int, unsigned int);
void Deflate_Store(DeflateSettings *, ByteArray *, DataBuffer *, DeflateSettings *);
void Deflate_WriteSymbols(DeflateSettings *, int *, ByteArray *, IndexArray *, UintArray *, UintArray *);
int HuffmanTree_AssignCodes(UintArray *);
Node *HuffmanTree_Build(Inflater *, unsigned int, int *, int *);
int HuffmanTree_BuildFixedDistance(UintArray *);
int HuffmanTree_BuildFixedLiteral(UintArray *);
void HuffmanTree_BuildFromCounts(UintArray *, UintArray *, unsigned int);
int HuffmanTree_BuildFromLengths(UintArray *, UintArray *, int);
int HuffmanTree_BuildLookup(UintArray *, DataBuffer *);
void HuffmanTree_Destroy(Inflater *, Node *);
int *HuffmanTree_Destroy2(UintArray *, int);
int Inflate_BuildCodes(Inflater *, int *, int *, unsigned int, int *);
void Inflate_BuildFixedCodes(Inflater *, int *, int *);
int Inflate_Decompress(Inflater *, unsigned int, Compressed *);
int Inflate_ReadBits(Inflater *, Compressed *, int *, int *, unsigned int);
int Inflate_ReadDistance(Inflater *, unsigned int, Compressed *, int *, int *);
int Inflate_ReadDynamicTrees(Inflater *, Block *, int *, int *, int **, int **, int *, int *, int *, int *,
                             Compressed *, int *, int *);
int Inflate_ReadLength(Inflater *, unsigned int, Compressed *, int *, int *);
void Inflator_CopyStoredBlock(Inflator *, DataBuffer *, Data *, int *, OutPosition *, unsigned int);
int Inflator_DecodeSymbol(Inflator *, DataBuffer *, unsigned int *, int *, unsigned int);
int Inflator_HasError(Inflator *);
void Inflator_Inflate(Inflator *, DataBuffer *, ByteArray *, int);
int Inflator_InflateBlock(Inflator *, DataBuffer *, DataBuffer *, unsigned int *, int *, unsigned int, int);
void Inflator_ReadDynamicTrees(Inflator *, UintArray *, UintArray *, DataBuffer *, unsigned int *, unsigned int);
void Zlib_Compress(ByteArray *, DataBuffer *, Vec3 *);
int Zlib_Decompress(DataBuffer *, ByteArray *, int *);
int Zlib_ReadStoredChecksum(Bytes *, DataBuffer *);
Node *HuffmanNode_Create(Node *);
int *HuffmanTreeSet_Destroy(int, int);

#endif
