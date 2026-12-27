#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

struct Buffer {
  int length;
  int length_2;
  unsigned char unknown_8;
  char reserved_9[3];
};

struct MemoryTracker {
  Block103 *unknown_0;
  Block *unknown_4;
  unsigned int unknown_8;
};

struct Tracker {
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

struct Bytes {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  unsigned char unknown_3;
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

struct SlotTable {
  Owner *owner;
  int reserved_4[2];
  String unknown_c;
  int reserved_10[2];
  int unknown_18;
  int reserved_1c[3];
  TrackEntries *entries;
};

extern const char Object_methods[];
extern const char table[];

Tracker *MemoryTracker_Create(Tracker *, int);
void MemoryTracker_AddAllocation(Tracker *, int, int, char *, int);
Tracker *MemoryTracker_FindAllocations(Tracker *, int, int *, int *);
void MemoryTracker_RecordFree(Tracker *, int, int, int);
void MemoryTracker_SetAllocation(Tracker *, int, int, char *, int, int);
int operator_delete(int);
int operator_delete_array(int);
BoundingBox *operator_new(int);
BoundingBox *operator_new_array(int);
int Memory_ReportLeaks(MemoryTracker *);
int Memory_TallyByKind(Tracker *, Vec3 *);
void SlotTable_Release(SlotTable *);
int SlotTable_Destroy(SlotTable *, int);
BoundingBox *SmallRecord_Create(BoundingBox *);
BoundingBox *SmallRecord_Construct(BoundingBox *);
int ArrayHolder_Destroy(Holder *, int);
int Buffer_Destroy(Buffer *, int);
int Bytes_Delete(int, int);
Object *Flag_Create(Object *);
int HeapArray_Destroy(Array *, int);
void IntCell_Create(int *);
BoundingBox *Pointer_Create(BoundingBox *, int *);
BoundingBox *RecordTable_Create(BoundingBox *);
int SlotArrays_Destroy(Arrays *, int);
int SlotGroup_Destroy(Group *, int);
BoundingBox *SmallEntry_Create(BoundingBox *);
BoundingBox *SmallObject_Destroy(BoundingBox *, int);

#endif
