#ifndef STRINGS_H
#define STRINGS_H

#include "common.h"

class String {
public:
  NameBuffer *Allocate(int length);
  String *Append(String *other);
  NameBuffer *AssignLimited(ImageSource *source, int max_length);
  String3 *AssignText(char *text);
  int CStr();
  int Capacity();
  int CopyChars(char *chars);
  int Equals(String *other);
  int Find(char *text, int start);
  int GetLength();
  int GetText();
  int GetTextLength(String *string);
  int Reserve(int length);
  void Substring(String *source, int start, int end);
  NameBuffer *TextLength(char *text);

  char *data;
};

class StringManager {
public:
  void Destroy(int free_self);

  int unknown_0;
  GameEngine *engine;
  int unknown_8;
  String **result;
  int count;
  int unknown_14;
  int unknown_18;
};

struct NameBuffer {
  int reserved_0[2];
  char unknown_8[16];
  int reserved_18[2509];
};

struct MessageLength {
  MessageLength *length;
};

struct ImageSource {
  int chars;
  int source_depth;
  int source_palette;
  int unknown_c;
  int unknown_10;
  int reserved_14;
  int unknown_18;
  int key_red;
  int key_green;
  int key_blue;
  int reserved_28[2];
  int unknown_30;
  int middle_word;
  int middle_word_2;
  int middle_word_3;
  int unknown_40;
  int middle_word_4;
  int middle_word_5;
  int middle_word_6;
  int unknown_50;
  int middle_word_7;
  int middle_word_8;
  int middle_word_9;
  int unknown_60;
  int last_word;
  int last_word_2;
  int last_word_3;
  int last_word_4;
  int unknown_74;
  int last_word_5;
  int last_word_6;
  int last_word_7;
  int last_word_8;
  int unknown_88;
  int last_word_9;
};

struct PrefixString {
  Buffer *buffer;
};

struct String3 {
  Buffer *buffer;
};

class VectorChannel_array {
public:
  void Destroy(int free_memory);

  int unknown_0;
  int data;
};

#ifndef PC
extern const int table_37;
extern const int table_38;
extern const int table_39;
extern const int table_40;
extern const char text_er_heap_used_d[];
#endif

String *String_Create(String *, char *, NameBuffer *);
String *String_Create2(String *, char *, NameBuffer *);
String *String_CreateBounded(String *, char *, NameBuffer *);
String *String_CreateConcat(String *, String *, int, String *, NameBuffer *);
String *String_CreateCopy(String *, char *, NameBuffer *, int);
String *String_CreateFromChars(String *, char *, NameBuffer *);
Buffer *String_CreateFromPrefix(PrefixString *, int *, int);
String *String_CreateFromText(String *, char *, NameBuffer *);
String *String_CreateFromText2(String *, char *, NameBuffer *);
String *String_CreateFromText3(String *, char *, NameBuffer *, int);
String *String_CreateFromTextA(String *, char *, NameBuffer *);
String *String_CreateFromTextAlternate(String *, char *, NameBuffer *, int);
String *String_CreateFromTextB(String *, char *, NameBuffer *);
String *String_CreateFromTextC(String *, char *, NameBuffer *);
String *String_CreateFromTextCopy(String *, char *, NameBuffer *);
String *String_CreateFromTextD(String *, char *, NameBuffer *);
String *String_CreateFromTextE(String *, char *, NameBuffer *, int);
String *String_CreateFromTextF(String *, char *, NameBuffer *);
String *String_CreateFromTextRef(String *, ImageSource *, NameBuffer *);
String *String_CreateLimited(String *, char *, NameBuffer *);
String *String_CreateLimited2(String *, char *, NameBuffer *);
String *String_CreateLimited2_2(String *, char *, NameBuffer *);
String *String_CreateLimited3(String *, char *, NameBuffer *);
String *String_CreateLimited4(String *, char *, NameBuffer *);
String *String_CreateWithFlags(String *, char *, NameBuffer *, int);
String *String_CreateWithLength(String *, char *, NameBuffer *);
String *String_CreateWithMode(String *, char *, NameBuffer *, int);
String *String_CreateWithText(String *, char *, NameBuffer *);
int String_CopyBytes(char *, char *, NameBuffer *);
String *String_CopyConstruct(String *, String *);
MessageLength *String_Length(String4 *);
int String_ParseHex(unsigned char *, int);
void String_Destroy(String *, int);
void String_DestroyAndFree(int *, int);
void Object_SetName(int, String *);
int ParseHex(unsigned char *, int);
char *ParseNextField(char *, char *, int *, int *);
int ParseNextInt(char *, int *);
String3 *StringBuffer_Assign(String3 *, int *);
TextEntry *TextEntry_Create(TextEntry *);

#endif
