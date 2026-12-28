#ifndef LISTS_H
#define LISTS_H

#include "common.h"
#include "strings.h"

class List4 {
public:
  void Destroy(int free_memory);
};

class Vec3List {
public:
  int unknown_0;
  int items;
};

class PointerList {
public:
  void Append(Animator *item);
  void RemoveAt(int index);
  void DestroyItems(int should_free);

  int unknown_0;
  int items;
  int count;
  int capacity;
  int growth;
  int reserved_14[2];
};

class Array {
public:
  void DestroyAlternate(int free_memory);
};

class BoneList {
public:
  void Append(Bone *bone);
  int CopyFrom(BoneListSource *source);
  void Destroy(int should_free);

  int reserved_0;
  int children;
  int count;
  int capacity;
  int grow_by;
};

class List7 {
public:
  void Destroy4(int free_memory);
};

class List11 {
public:
  void Destroy(int free_memory);

  int unknown_0;
  int result;
};

class EventList {
public:
  void Destroy(int should_free);

  int reserved_0;
  int *entity;
  int count;
  int capacity;
  int grow_by;
};

class Array4 {
public:
  void Destroy2(int free_self);

  int unknown_0;
  int result;
};

class List13 {
public:
  void Destroy2(int free_memory);

  int unknown_0;
  int items;
};

class List14 {
public:
  void Destroy3(int should_free);

  int unknown_0;
  int items;
};

class OwnedList {
public:
  OwnedList();
  virtual ~OwnedList();

  void DestroyWithItems(int should_free);

  Items **items;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int reserved_14[10];
};

class TriggerActionList {
public:
  void Destroy(int should_free);

  int unknown_0;
  int items;
};

class Array5 {
public:
  void Destroy(int free_self);

  int unknown_0;
  int result;
};

class ByteArray {
public:
  ByteArray();
  ByteArray(int size);
  ~ByteArray();

  void Compress(DataBuffer *data, Vec3 *settings);
  void Append(int value);
  void AppendInt32(unsigned int value);
  void Clear();
  int EnsureCapacity(DataBuffer *capacity);
  void InsertRange(ByteArray *array, int index, int position, signed char *end_position, int first, int last);
  int IsEmpty();
  int MakeRoom(int extra);
  int Reserve(int capacity, signed char *fill);
  int Resize(int size, signed char *fill);
  int SetSize(int size);
  int CharArrayReserve(int capacity, signed char *fill);

  DataBuffer *data;
  int count;
  int capacity;
  int growth;
};

class StringArray {
public:
  void Add(LevelMesh *item);
  void Destroy(int free_self);

  int reserved_0;
  int level_mesh;
  unsigned int opaque_mesh_count;
  int capacity;
  int unknown_10;
};

class ItemArray {
public:
  void Destroy(int free_self);
  void Append(Item4 *item, int unused, int unused_too);

  int reserved_0;
  int item;
  int index;
  int new_capacity;
  int unknown_10;
};

struct Items3 {
  Block46 *unknown_0;
};

class IntArray {
public:
  void Append(int value);
  void Assign(IntArray *source);
  int MakeRoom(int extra);
  int Reserve(int capacity, int *fill);
  void Destroy(int free_memory);

  int *data;
  int count;
  int capacity;
  int growth;
};

class IndexArray {
public:
  void AddMatch(int length, int distance);
  void EncodeMatches(DataBuffer *data, unsigned int data_size, unsigned int window_size);
  void EncodeMatchesSlow(Data *data, unsigned int data_size, unsigned int window_size);
  void Append(int value);
  IndexArray *Assign(IndexArray *source);
  int MakeRoom(int extra);
  int Reserve(int capacity, int *fill);
  void Destroy(int free_memory);

  int *data;
  int count;
  int capacity;
  int growth;
};

class PtrList {
public:
  void Destroy3(int free_memory);
  void Append(Texture *item);

  PendingSectorList entities_2;
};

class UintArray {
public:
  int AssignCodes();
  int BuildFixedDistance();
  int BuildFixedLiteral();
  void BuildFromCounts(UintArray *counts, unsigned int max_length);
  int BuildFromLengths(UintArray *lengths, int max_length);
  int BuildLookup(DataBuffer *unused);
  void Destroy2(int free_memory);
  void Append(int value);
  void Clear();
  int MakeRoom(int extra);
  int Reserve(int capacity, int *fill);
  int Resize(int size, int *fill);
  int ResizeFilled(int size, int fill);
  int SetSize(int size);
  void Destroy(int free_memory);

  int *data;
  int count;
  int capacity;
  int growth;
};

class IndexArrayList {
public:
  void Append(int *item_data, int item_count, int item_capacity, int item_growth);
  void Clear();
  int CombSort(IndexArray *lists, int count);
  int MakeRoom(int extra);
  int Reserve(int capacity, IndexArray *fill);
  int Resize(int size, IndexArray *fill, int unused);
  void Destroy(int free_memory);

  IndexArray *data;
  int count;
  int capacity;
  int growth;
};

class NamedValue {
public:
  NamedValue(ImageSource *source);

  NamedValue *Assign(ImageSource *source);

  int key;
  String name;
  int value;
  int reserved_c[4];
};

struct Items4 {
  int reserved_0;
};

struct EntryAgain {
  Items *items;
};

struct FloatArray {
  int *data;
  int count;
  int capacity;
  int growth;
  int unknown_10;
};

struct IntArrayList {
  IntArray *data;
  int count;
  int capacity;
  int growth;
  int unknown_10;
  int *chain_data;
};

class TrackList {
public:
  void Append(AnimationTrack *track);
  void Destroy(int free_memory);

  int reserved_0;
  int items;
  int count;
  int capacity;
  int grow_by;
};

struct Block23 {
  int reserved_0[2];
  String unknown_8;
  int reserved_c;
  unsigned char unknown_10;
  char reserved_11[3];
};

struct Block46 {
  int reserved_0[77];
  int unknown_134;
};

struct ComparedEntry {
  Block23 *unknown_0;
};

class List10 {
public:
  void Destroy(int free_memory);

  int frame;
  int duration;
};

class BoneKeyList {
public:
  void Append(BoneKey *item);

  int unknown_0;
  int reserved_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

class ByteChannel_array {
public:
  void Destroy5(int should_free);

  int unknown_0;
  int items;
};

class ColourArray {
public:
  void Destroy(int free_self);

  int unknown_0;
  int textures;
  unsigned int unknown_8;
  int unknown_c;
  int unknown_10;
  StringArray unknown_14;
};

class EntityList {
public:
  void Add(Entity *entity);

  int reserved_0;
  Entity **entity;
  int count;
  int grown;
  int unknown_10;
  int reserved_14[4];
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
};

class IntList {
public:
  int CreateFromData(AnyData *resource, Data *data);
  int Load(AnyData *resource);
  void DrawEntityNames();
  void Append2(AnyData *value);
  void Fill(unsigned int count, Value *value);
  void Insert(AnyData *value, int position);
  void Reserve(unsigned int count);
  void Destroy(int free_memory);
  int IndexOf(Entity *item);
  int ShiftRemove(int index);
  int SumUnmarkedValues();
  Result *Find(String *name, int type, int variant);
  Block207 *TextureListFind(int id, int width, int format);
  void Add(int first, IntList *second);

  int reserved_0[2];
  int nav_node_count;
  int nav_node_capacity;
  int nav_node_growth;
};

class KeyList {
public:
  void Destroy(int should_free);

  int unknown_0;
  int data;
};

class LabelList {
public:
  void Destroy4(int should_free);

  int reserved_0;
  int items;
  int count;
  int capacity;
  int grow_by;
};

class LinkList {
public:
  void Fill(unsigned int count, int *value);
  void Reserve(unsigned int count);

  int reserved_0;
  int *items;
  int count;
  int capacity;
  int grow_by;
};

class ListHead {
public:
  ListHead();

  int reserved_0[4];
};

class ListHolder {
public:
  ListHolder();
  virtual ~ListHolder();

  void Destroy(int free_memory);
  int DrawSingleModel();

  int items;
  int reserved_8[11];
  int unknown_34;
  int reserved_38[7];
  int unknown_54;
  int items_2;
  int unknown_5c;
  int unknown_60;
  int unknown_64;
  int reserved_68[3];
};

class ListOwner {
public:
  int reserved_0;
  int unknown_4;
  char reserved_8[2];
  short unknown_a;
  short unknown_c;
  char reserved_e[2];
  int unknown_10;
  int unknown_14;
  int reserved_18[4];
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
};

class ModelList {
public:
  Sectors sectors;
};

class PackedChannel_array {
public:
  void Destroy(int free_memory);

  int unknown_0;
  int items;
};

class PointList {
public:
  void Append(Vec3 *point);
  void RemoveAt(int index);

  int reserved_0;
  Vec3 *waypoints;
  int path_length;
  int capacity;
  int growth;
};

class ProductList {
public:
  ProductList();

  int Remove(Quad *item);
  void Destroy2(int free_memory);
  void Append(int value);

  int reserved_0;
  int items;
  int count;
  int capacity;
  int growth;
};

class StockList {
public:
  int Remove(Quad *id);
  void Append(int value);

  int data;
  int count;
  int index;
  int new_capacity;
  int unknown_10;
};

class TriggerTargetList {
public:
  void Destroy(int should_free);

  int unknown_0;
  int data;
};

class VentList {
public:
  void Destroy(int should_free);

  int unknown_0;
  int data;
};

#ifndef PC
extern const char List2_methods[];
extern const char Array_methods[];
extern const char Holder_methods[];
extern const char StringArray_methods[];
extern const char Vec3List_methods[];
extern const char List4_methods[];
extern const char ItemArray_methods[];
extern const char List7_methods[];
extern const char ByteChannel_array_methods[];
extern const char PackedChannel_array_methods[];
extern const char List10_methods[];
extern const char EventList_methods[];
extern const char LabelList_methods[];
extern const char TrackList_methods[];
extern const char OwnedList_methods[];
#endif

void ByteArray_GetEnd(ByteArray *, Array *, signed char *);
void ByteArray_Init(ByteArray *);
void ByteArray_PassContents(int, DataBuffer *);
PointerList *PointerList_Create(PointerList *);
LinkList *PointerList_Create3(LinkList *);
void PointerList_Destroy(Vec3List *, int);
IntList *IntList_Create(IntList *);
void IntList_Add(ActionHandlers *, int);
UintArray *UintArray_Create(UintArray *);
UintArray *UintArray_CreateFilled(UintArray *, int, int);
UintArray *UintArray_CreateSized(UintArray *, int);
void UintArray_Init(UintArray *);
void IndexArrayList_Init(IndexArrayList *);
IntArray *IntArray_CreateFilled(IntArray *, int, int);
void IntArray_Init(IntArray *);
void IndexArray_Create(IndexArray *);
EntityList *EntityList_Create(EntityList *);
void EntityList_Append(PendingSectorList *, Entity *);
void EntityList_Reserve(PendingSectorList *, unsigned int);
BoneList *BoneList_Create(BoneList *);
int Vec3List_At(PathPoints *, int);
BoneKeyList *BoneKeyList_Create(BoneKeyList *);
StockList *List_Create(StockList *);
NamedValue *NamedValue_Create(NamedValue *, String *, int, int);
PtrList *PtrList_Create(PtrList *);
ColourArray *ColourArray_Create(ColourArray *);
EventList *EventList_Create(EventList *);
ItemArray *ItemArray_Create(ItemArray *);
ModelList *ModelList_Create(ModelList *);
void ModelList_Destroy(List6 *, int);
StringArray *StringArray_Create(StringArray *);
TrackList *TrackList_Create(TrackList *);
void Entities_SortByDistance(int, Items3 **, int);
int FloatArray_Reserve(FloatArray *, int, int *);
int IntArrayList_Reserve(IntArrayList *, int, IntArray *);
LabelList *LabelList_Create(LabelList *);
ListOwner *ListOwner_Create(ListOwner *);
PointList *PointList_Create(PointList *);
void PriorityQueue_Swap(PriorityQueue *, int, int, AnyData *);
void SectorList_Append(Sectors *, Sector *);

#endif
