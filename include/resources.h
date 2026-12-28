#ifndef RESOURCES_H
#define RESOURCES_H

#include "common.h"
#include "strings.h"

class FileManager {
public:
  virtual ~FileManager();
  virtual int Open(int *path, int mode);
  virtual File *Close(File *file);
  virtual void Remove(int *path);
  virtual int Write(int argument1, int argument2, int argument3);
#ifdef PC
  virtual int WriteByte(int file, int data, int size);
#else
  virtual int WriteByte();
#endif
  virtual int Read(int argument1, int argument2, int argument3);
  virtual int ReadByte(int argument1, int argument2, int argument3);
  virtual int Seek(int argument1, int argument2, int argument3);
  virtual int Rewind(int argument1);
  virtual void ReadWord(FileManager *files, int file);
  virtual int ReadLine(int argument1);
  virtual int GetSize(int argument1);
  virtual int GetFreeSpace();

  void DestroyInstance();

  FileManager *file_manager;
};

struct Files {
  int *file_system;
};

struct Resources {
  int reserved_0;
  int list[46];
};

struct Slot8 {
  Block123 *unknown_0;
};

class ResourceEntry {
public:
  int reserved_0[7];
  int name;
  int data;
  int reserved_24;
};

class ResourceManager {
public:
  ResourceManager(GameEngine *engine);

  void Release();
  void Destroy(int free_self);
  int AddArchive(String *name);
  void CloseArchive(BoundingBox *name);
  int FindIdByName(NameBuffer *name);
  AnyData *GetLengthById(AnyData *id);
  AnyData *GetLengthByName(String *name);
  int IsArchiveOpen(BoundingBox *name);
  char *Load(NameBuffer *name, SizeOut *size_out);
  char *LoadById(AnyData *id, SizeOut *size_out);
  int OpenIndex(String *name);
  int ReadArchive(String *name, ResourceArchive *archive);
  void Unload(char *name);
  void UnloadById(AnyData *id);

  FileManager *files;
  Log *log;
  GameEngine *engine;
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
  int reserved_38[24];
};

struct Record {
  int unknown_0;
  int coder[160802];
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

struct Block123 {
  MethodOffsets2 *method_table;
  int reserved_4[2];
  int unknown_c;
};

struct FileSystem {
  MethodOffsets *methods;
};

class ResourceArchive {
public:
  int file;
  int entries;
  int entry_count;
  int reserved_c;
  int name;
};

struct Slot6 {
  Result *result;
};

class TwoOneBlock {
public:
  TwoOneBlock();

  int x;
  int y;
  int z;
};

class UnitFlags {
public:
  UnitFlags();

  int unknown_0;
  int reserved_4[3];
};

#ifndef PC
extern const char text_divide_by_zero[];
extern const char resource_folder[];
#endif

void FileManager_IgnorePath(int, int *);
int ResourceList_RemoveById(Resources *, int);
int FileSystem_ReadWholeFile(Files *, int);
Model *ModelCache_Get(Cache *, int, int);
void ReadBytes(int, FileSignature *, int, BufferedImage *);
void ReadCursor_ReadString(int, char *, int, BufferedImage *);
void ReadInt16(int, NodeId *, BufferedImage *);
void ReadInt32(int, OutValue *, BufferedImage *);
void ReadUint16(int, OutValue *, Position4 *);
void ReadUint32(int, Vec3 *, Position3 *);
void ResourceArchive_Create(ResourceArchive *);
void ResourceEntry_Create(ResourceEntry *);
void SevenValues_Create(SevenValues *);

#endif
