#ifndef RESOURCES_H
#define RESOURCES_H

#include "common.h"
#include "collision.h"
#include "lists.h"

struct FileManager {
  int methods;
  FileManager *file_manager;
};

struct Files {
  int *file_system;
};

struct Resources {
  int reserved_0;
  List list;
};

struct Slot8 {
  Block123 *unknown_0;
};

struct ResourceEntry {
  int triangle_count;
  AnyData *size;
  int name_length;
  AnyData *offset;
  RotationKeys5 *rotation_keys;
  AnyData *packed_size;
  IsCompressed *is_compressed;
  char *name;
  char *data;
  int is_loaded;
};

struct ResourceManager {
  int *files;
  Log *log;
  Engine *engine;
  String folder;
  int has_index;
  int archive_capacity;
  int archive_count;
  int reserved_1c[3];
  ResourceArchive *archives;
  int reserved_2c;
  int has_missing_file;
  char missing_file_name[1];
  char reserved_35[3];
};

struct Archive {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int reserved_c;
  int unknown_10;
};

struct Record {
  int unknown_0;
  BoundingBox coder;
};

struct Result {
  int index;
  int position;
  String result_tail;
  int reserved_c;
  signed char unknown_10;
  char reserved_11[3];
  short unknown_14;
  char reserved_16[2];
};

struct Cache {
  int reserved_0;
};

struct Fallback {
  int reserved_0;
};

struct Block123 {
  MethodOffsets2 *method_table;
  int reserved_4[2];
  int unknown_c;
};

struct FileSystem {
  MethodOffsets *methods;
};

struct ResourceArchive {
  int file;
  TrackEntries *entries;
  int entry_count;
  int reserved_c;
  String name;
};

struct Slot6 {
  Result *result;
};

extern const char text_divide_by_zero[];
extern const char resource_folder[];

ResourceManager *ResourceManager_Create(ResourceManager *, Engine *);
int ResourceManager_AddArchive(ResourceManager *, String *);
void ResourceManager_CloseArchive(ResourceManager *, BoundingBox *);
int ResourceManager_FindIdByName(ResourceManager *, NameBuffer *);
AnyData *ResourceManager_GetLengthById(ResourceManager *, AnyData *);
AnyData *ResourceManager_GetLengthByName(ResourceManager *, String *);
int ResourceManager_IsArchiveOpen(ResourceManager *, BoundingBox *);
char *ResourceManager_Load(ResourceManager *, NameBuffer *, SizeOut *);
char *ResourceManager_LoadById(ResourceManager *, AnyData *, SizeOut *);
int ResourceManager_OpenIndex(ResourceManager *, String *);
int ResourceManager_ReadArchive(ResourceManager *, String *, ResourceArchive *);
void ResourceManager_Unload(ResourceManager *, char *);
void ResourceManager_UnloadById(ResourceManager *, AnyData *);
File *FileManager_CloseFile(FileManager *, File *);
void FileManager_IgnorePath(int, int *);
int FileManager_OpenFile(FileManager *, int *, int);
void FileManager_RemoveFile(FileManager *, int *);
int FileManager_Destroy(FileManager *, int);
Result *ResourceList_Find(List *, String *, int, int);
int ResourceList_RemoveById(Resources *, int);
int FileSystem_ReadWholeFile(Files *, int);
Fallback *ModelCache_Get(Cache *, int, int);
void ReadBytes(int, FileSignature *, int, PngImage *);
void ReadCursor_ReadString(int, char *, int, PngImage *);
void ReadInt16(int, NodeId *, PngImage *);
void ReadInt32(int, OutValue *, PngImage *);
void ReadUint16(int, OutValue *, Position4 *);
void ReadUint32(int, Label *, Position3 *);
void ResourceArchive_Create(Archive *);
void ResourceEntry_Create(Entry *);
void SevenValues_Create(Record *);
void TwoOneBlock_Create(Vec3 *);
void UnitFlags_Create(Record *);

#endif
