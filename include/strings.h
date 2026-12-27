#ifndef STRINGS_H
#define STRINGS_H

#include "common.h"

struct StringManager {
  int methods;
  Engine *engine;
  int unknown_8;
  String **result;
  int count;
  int unknown_14;
  int unknown_18;
};

struct String2 {
  int methods;
  int data;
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

extern const int table_37;
extern const int table_38;
extern const int table_39;
extern const int table_40;
extern const char text_er_heap_used_d[];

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
NameBuffer *String_Allocate(String *, int);
String *String_Append(String *, String *);
BoundingBox *String_Assign(BoundingBox *, int *);
NameBuffer *String_AssignLimited(String *, ImageSource *, int);
String3 *String_AssignText(String *, char *);
int String_CStr(String *);
int String_Capacity(String *);
int String_CopyBytes(char *, char *, NameBuffer *);
int String_CopyChars(String *, char *);
String *String_CopyConstruct(String *, String *);
int String_Equals(String *, String *);
int String_Find(String *, char *, int);
int String_GetLength(String *);
int String_GetText(String *);
int String_GetTextLength(String *, String *);
MessageLength *String_Length(String4 *);
int String_ParseHex(unsigned char *, int);
int String_Reserve(String *, int);
void String_Substring(String *, String *, int, int);
NameBuffer *String_TextLength(String *, char *);
int String_Destroy(String *, int);
int String_DestroyAndFree(int *, int);
int ByteString_Destroy(String2 *, int);
void Object_SetName(int, String *);
int ParseHex(unsigned char *, int);
char *ParseNextField(char *, char *, int *, int *);
int ParseNextInt(char *, int *);
int SetNameIfLongEnough(Machine2 *, char *);
String3 *StringBuffer_Assign(String3 *, int *);
String **StringManager_Destroy(StringManager *, int);
int TextBuffer_Destroy(Buffer *, int);
Entry *TextEntry_Create(Entry *);
int TextFile_ReadString(TextFile *, char *, unsigned int);

#endif
