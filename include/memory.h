#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"
#include "menu_screens.h"

class Buffer {
public:
  void Destroy(int free_memory);
  void TextBufferDestroy(int free_memory);

  int length;
  int length_2;
  unsigned char unknown_8;
  char reserved_9[3];
};

class MemoryTracker {
public:
  MemoryTracker(int owner);

  void AddAllocation(int size, int address, char *path, int line);
  void RecordFree(int address, int file_name, int line);
  void SetAllocation(int size, int address, char *path, int line, int index);
  int ReportLeaks();
  int TallyByKind(Vec3 *totals);

  Owner8 *owner;
  Entries2 *entries;
  int entry_count;
  int capacity;
  int growth;
};

struct Arrays {
  int reserved_0[7];
  int unknown_1c;
  int result;
};

struct Entries2 {
  int size;
  int address;
  int line;
  char file_name[144];
  int reserved_9c[28];
  int is_freed;
};

struct Owner8 {
  int reserved_0[3];
  Log *log;
};

struct Block103 {
  int reserved_0[3];
  Log *log;
};

struct Block {
  int literal_count;
  int block_type;
  int is_final_block;
  char distance_tree[256];
  int unknown_10c;
};

class HeapArray {
public:
  ~HeapArray();

  int Load(unsigned int length, PngBytes *data);

  int reserved_0;
  Palette *palette;
};

class IntCell {
public:
  IntCell();

  int reserved_0;
};

class RecordTable {
public:
  RecordTable();

  int Add(int kind, Vec3 *position, int particle_count, Entity *owner);
  void FreeSlot(int slot_index);
  void SetQuadTextureRect(TexturedQuad *quad, int left, int top, int right, int bottom);
  void SortByDistance();
  void UpdateAndRender();
  void Destroy(int free_memory);
  void Load();

  short free_slot;
  short saved_frame;
  short saved_frame_2;
  char reserved_6[2];
  int reserved_8[9];
  TexturedQuad *particle_quad;
  PlayerView19 *player;
  Sprites2 *sprites;
  unsigned char active_count;
  char reserved_39[3];
  Vec3 offset_4;
  int reserved_48[137];
  EffectModel **splicer_shocks;
  EffectModel **turret_shocks;
  EffectModel **bot_shocks;
  EffectModel **camera_shocks;
  EffectModel **big_daddy_shocks;
  EffectModel **water_sparks;
  WaterBolts **water_bolts;
};

class SmallEntry {
public:
  SmallEntry();

  int reserved_0;
  int range;
  int reserved_8[5];
};

class SoundPromptScreen : public Screen {
public:
  SoundPromptScreen();
  virtual ~SoundPromptScreen() {}
  virtual int Update(int argument1);
  virtual int Render();

  int unknown_4;
  int unknown_8;
};

class TriggerSounds {
public:
  void Destroy(int should_free);

  int reserved_0[375];
};

#ifndef PC
extern const char Object_methods[];
extern const char table[];
#endif

MemoryTracker *MemoryTracker_FindAllocations(MemoryTracker *, int, int *, int *);
SmallRecord *SmallRecord_Create(SmallRecord *);
SmallRecord *SmallRecord_Construct(SmallRecord *);
int Bytes_Delete(int, int);
Pointer *Pointer_Create(Pointer *, int *);
void SlotArrays_Destroy(Arrays *, int);
void SlotGroup_Destroy(Group *, int);

#endif
