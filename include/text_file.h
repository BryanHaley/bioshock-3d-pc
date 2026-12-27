#ifndef TEXT_FILE_H
#define TEXT_FILE_H

#include "common.h"

struct FileInfo {
  int reserved_0[2];
  int size;
  int reserved_c[15];
};

struct Handle {
  Block101 *unknown_0;
};

struct Buffer2 {
  int reserved_0[64];
};

struct Block101 {
  int reserved_0[6];
  Function callback;
};

struct TextFile {
  int unknown_0;
  AnyData *length;
  char *data;
  int read_position;
  unsigned char line_length;
  char reserved_11[3];
  int unknown_14;
  char line[30];
  unsigned char is_data_borrowed;
  char name[101];
  unsigned short current_character;
  char number_text[100];
  short token_length;
  int reserved_104[2];
  int is_data_owned;
  ColumnTiles *column_tiles;
  ColumnTiles *column_tiles_2;
  int reserved_118[6];
};

extern const int ten_low_word;
extern const int ten_high_word;

void TextFile_Create(TextFile *);
char *TextFile_LoadResource(TextFile *, AnyData *);
void TextFile_NextLine(TextFile *);
char *TextFile_Open(TextFile *, char *);
int TextFile_OpenFromDisk(TextFile *, char *);
char *TextFile_OpenFromResources(TextFile *, char *, ResourceManager *);
int TextFile_OpenMemory(TextFile *, char *, int);
AnyData *TextFile_ParseInt(TextFile *, unsigned char *, int, int);
int TextFile_ReadChar(TextFile *);
AnyData *TextFile_ReadInt(TextFile *);
int TextFile_ReadLine(TextFile *, char *, int);
int TextFile_ReadToken(TextFile *, unsigned char *, unsigned int, int);
void TextFile_ReadWord(String *, int *, int);
int TextFile_ReleaseData(TextFile *, char *);
void TextFile_Rewind(TextFile *);
AnyData *TextFile_Destroy(TextFile *, int);

#endif
