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

class TextFile {
public:
  void Reset();
  int ReadString(char *output, unsigned int max_length);
  char *LoadResource(AnyData *resource_id);
  void NextLine();
  char *Open(char *name);
  int OpenFromDisk(char *name);
  char *OpenFromResources(char *name, ResourceManager *resources);
  int OpenMemory(char *data, int length);
  AnyData *ParseInt(unsigned char *text, int length, int unused);
  int ReadChar();
  AnyData *ReadInt();
  int ReadLine(char *output, int max_length);
  int ReadToken(unsigned char *output, unsigned int max_length, int delimiter);
  void ReleaseData(char *name);
  void Rewind();
  void Destroy(int should_free);

  int reserved_0;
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
};

#ifndef PC
extern const int ten_low_word;
extern const int ten_high_word;
#endif

void TextFile_Create(TextFile *);

#endif
