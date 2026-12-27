#ifndef LISTS_H
#define LISTS_H

#include "common.h"

struct Vec3List {
  int reserved_0;
  Vec3 *items;
  int count;
  int capacity;
  int growth;
};

struct TextureCache {
  int reserved_0;
  Item4 **item;
  int index;
  int new_capacity;
  int unknown_10;
};

struct List2 {
  int methods;
  int items;
  int count;
  int capacity;
  int growth;
};

struct PointerList {
  int methods;
  int items;
  int count;
  int capacity;
  int growth;
};

struct List {
  int methods;
  PointerList items;
  int reserved_18[39];
  int unknown_b4;
};

struct Array {
  int data;
  int count;
  int index;
  int new_capacity;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int reserved_24[4];
  int size;
  int type;
  int stride;
  int reserved_40;
  int size_2;
  int type_2;
  int stride_2;
};

struct List20 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct List21 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct Holder {
  int methods;
  int items;
  int reserved_8[11];
  int unknown_34;
  int reserved_38[7];
  int unknown_54;
  int items_2;
  int unknown_5c;
  int unknown_60;
  int unknown_64;
  int reserved_68[35];
  Attachment *attachment;
};

struct List3 {
  int methods;
  int data;
};

struct BoneList {
  int methods;
  int items;
};

struct Array2 {
  int methods;
  int result;
};

struct List5 {
  int methods;
  int items;
};

struct EventArray {
  int methods;
  int items;
  int count;
  int capacity;
  int grow_by;
};

struct List7 {
  int methods;
  int items;
};

struct List8 {
  int methods;
  int items;
};

struct List9 {
  int methods;
  int items;
};

struct List11 {
  int methods;
  int result;
};

struct List12 {
  int methods;
  int data;
};

struct EventList {
  int methods;
  int items;
};

struct Array4 {
  int methods;
  int result;
};

struct List13 {
  int methods;
  int items;
};

struct List14 {
  int methods;
  int items;
};

struct List15 {
  int methods;
  int items;
};

struct List16 {
  int methods;
  int items;
};

struct OwnedList {
  int methods;
  Items **items;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct List17 {
  int methods;
  int data;
};

struct TriggerActionList {
  int methods;
  int items;
};

struct PointerArray {
  int methods;
  int items;
  int count;
  int capacity;
  int grow_by;
};

struct Array5 {
  int methods;
  int result;
};

struct ByteArray {
  DataBuffer *data;
  int count;
  int capacity;
  int growth;
  DataBuffer *out;
  int reserved_14[12];
};

struct StringArray {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct ItemArray {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct List19 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct RotationKeys2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct Items3 {
  Block46 *unknown_0;
};

struct PointerList2 {
  int reserved_0;
  int *items;
  int count;
  int capacity;
  int grow_by;
};

struct IntArray {
  int *data;
  int count;
  int capacity;
  int growth;
};

struct BoneList2 {
  int reserved_0;
  Bone **bones;
  int count;
  int capacity;
  int grow_by;
};

struct IndexArray {
  int *data;
  int count;
  int capacity;
  int growth;
};

struct PtrList {
  int unknown_0;
  int items;
  int count;
  int capacity;
  int growth;
};

struct Owner {
  MethodOffsets *methods;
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

struct UintArray {
  int *data;
  int count;
  int capacity;
  int growth;
  int *codes;
  int reserved_14[3];
  int *lengths;
  int unknown_24;
  int reserved_28[2];
  int max_bit_length;
  int code_count;
};

struct List18 {
  int reserved_0;
  int unknown_4;
  char reserved_8[2];
  short unknown_a;
  short unknown_c;
  char reserved_e[2];
  int unknown_10;
  int reserved_14[4];
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
};

struct IndexArrayList {
  IndexArray *data;
  int count;
  int capacity;
  int growth;
};

struct NamedValue {
  int key;
  String name;
  int value;
};

struct Items4 {
  int reserved_0;
};

struct SmallFont {
  int reserved_0;
  int unknown_4;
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

struct List22 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct TrackList {
  int reserved_0;
  AnimationTrack **items;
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

struct Vents {
  int reserved_0;
  Entity **entity;
  int count;
  int grown;
  int unknown_10;
};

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

ByteArray *ByteArray_Create(ByteArray *);
ByteArray *ByteArray_CreateSized(ByteArray *, int);
void ByteArray_Append(ByteArray *, int);
void ByteArray_AppendInt32(ByteArray *, unsigned int);
void ByteArray_Clear(DataBuffer *, DataBuffer *);
int ByteArray_EnsureCapacity(ByteArray *, DataBuffer *);
void ByteArray_GetEnd(ByteArrayPosition *, Array *, signed char *);
void ByteArray_Init(ByteArray *);
void ByteArray_InsertRange(Result *, ByteArray *, int, int, signed char *, int, int);
int ByteArray_IsEmpty(DataBuffer *);
int ByteArray_MakeRoom(ByteArray *, int);
void ByteArray_PassContents(int, DataBuffer *);
int ByteArray_Reserve(ByteArray *, int, signed char *);
int ByteArray_Resize(ByteArray *, int, signed char *);
int ByteArray_SetSize(ByteArray *, int);
DataBuffer *ByteArray_Destroy(ByteArray *, int);
PointerList *PointerList_Create(PointerList *);
List2 *PointerList_Create2(List2 *);
List22 *PointerList_Create3(List22 *);
void PointerList_Add(MeshList *, LevelMesh *);
void PointerList_Append(PointerList *, VertexAnimator *);
void PointerList_Fill(PointerList2 *, unsigned int, int *);
int PointerList_Remove(List2 *, Quad *);
void PointerList_RemoveAt(List *, int);
void PointerList_Reserve(PointerList2 *, unsigned int);
int PointerList_Destroy(PointerList *, int);
int PointerList_Destroy2(List2 *, int);
int PointerList_Destroy3(List5 *, int);
int PointerList_Destroy4(List7 *, int);
int PointerList_Destroy5(List8 *, int);
int PointerList_DestroyItems(PointerList *, int);
List *IntList_Create(List *);
void IntList_Add(ActionHandlers *, int);
void IntList_Append(List2 *, int);
void IntList_Append2(List *, AnyData *);
void IntList_Fill(List *, unsigned int, Value *);
void IntList_Insert(List *, AnyData *, int);
void IntList_Reserve(List *, unsigned int);
Items4 *IntList_Destroy(List *, int);
int IntList_Destroy2(List13 *, int);
int IntList_Destroy3(List14 *, int);
int IntList_Destroy4(List15 *, int);
int IntList_DestroyAlternate(Array *, int);
UintArray *UintArray_Create(UintArray *);
UintArray *UintArray_CreateFilled(UintArray *, int, int);
UintArray *UintArray_CreateSized(UintArray *, int);
void UintArray_Append(UintArray *, int);
void UintArray_Clear(UintArray *);
void UintArray_Init(UintArray *);
int UintArray_MakeRoom(UintArray *, int);
int UintArray_Reserve(UintArray *, int, int *);
int UintArray_Resize(UintArray *, int, int *);
int UintArray_ResizeFilled(UintArray *, int, int);
int UintArray_SetSize(UintArray *, int);
int *UintArray_Destroy(UintArray *, int);
void IndexArrayList_Append(IndexArrayList *, int *, int, int, int);
void IndexArrayList_Clear(IndexArrayList *);
int IndexArrayList_CombSort(UintArray *, IndexArray *, int);
void IndexArrayList_Init(IndexArrayList *);
int IndexArrayList_MakeRoom(IndexArrayList *, int);
int IndexArrayList_Reserve(IndexArrayList *, int, IndexArray *);
int IndexArrayList_Resize(IndexArrayList *, int, IndexArray *, int);
IndexArray *IndexArrayList_Destroy(IndexArrayList *, int);
IntArray *IntArray_CreateFilled(IntArray *, int, int);
void IntArray_Append(IntArray *, int);
void IntArray_Assign(IntArray *, IntArray *);
void IntArray_Init(IntArray *);
int IntArray_MakeRoom(IntArray *, int);
int IntArray_Reserve(IntArray *, int, int *);
int *IntArray_Destroy(IntArray *, int);
void IndexArray_Create(IndexArray *);
void IndexArray_Append(IndexArray *, int);
IndexArray *IndexArray_Assign(IndexArray *, IndexArray *);
int IndexArray_MakeRoom(IndexArray *, int);
int IndexArray_Reserve(IndexArray *, int, int *);
int *IndexArray_Destroy(IndexArray *, int);
List18 *EntityList_Create(List18 *);
void EntityList_Add(Vents *, Entity *);
void EntityList_Append(PendingSectorList *, Entity *);
int EntityList_IndexOf(List *, EntityBase *);
void EntityList_Reserve(PendingSectorList *, unsigned int);
PointerArray *BoneList_Create(PointerArray *);
void BoneList_Append(BoneList2 *, Bone *);
int BoneList_CopyFrom(BoneList2 *, BoneListSource *);
int BoneList_Destroy(BoneList *, int);
void Vec3List_Append(Vec3List *, Vec3 *);
int Vec3List_At(PathPoints *, int);
void Vec3List_RemoveAt(Vec3List2 *, int);
int Vec3List_ShiftRemove(List *, int);
RotationKeys2 *BoneKeyList_Create(RotationKeys2 *);
void BoneKeyList_Append(List *, BoneKey *);
int BoneKeyList_Destroy(List10 *, int);
Array *List_Create(Array *);
void List_InitHead(int *);
int List_SumUnmarkedValues(List *);
NamedValue *NamedValue_Create(NamedValue *, String *, int, int);
Destination *NamedValue_Assign(Destination *, ImageSource *);
Record *NamedValue_CopyConstruct(Record *, ImageSource *);
OwnedList *OwnedList_Create(OwnedList *);
Items **OwnedList_Destroy(OwnedList *, int);
Items **OwnedList_DestroyWithItems(OwnedList *, int);
List20 *PtrList_Create(List20 *);
void PtrList_Append(Textures *, int *);
int PtrList_Destroy(List4 *, int);
Array *ColourArray_Create(Array *);
int ColourArray_Destroy(Array2 *, int);
EventArray *EventList_Create(EventArray *);
int EventList_Destroy(EventList *, int);
ItemArray *ItemArray_Create(ItemArray *);
int ItemArray_Destroy(Array3 *, int);
Holder *ListHolder_Create(Holder *);
int ListHolder_Destroy(Holder *, int);
List21 *ModelList_Create(List21 *);
int ModelList_Destroy(List6 *, int);
int PointerArray_Destroy(List11 *, int);
int PointerArray_Destroy2(Array4 *, int);
StringArray *StringArray_Create(StringArray *);
int StringArray_Destroy(OpaqueMeshes *, int);
TrackArray *TrackList_Create(TrackArray *);
void TrackList_Append(TrackList *, AnimationTrack *);
int Array_Destroy(SmallFont *, int);
int CharArray_Reserve(ByteArray *, int, signed char *);
void Entities_SortByDistance(int, Items3 **, int);
int FloatArray_Reserve(FloatArray *, int, int *);
int IdList_Remove(Array *, Quad *);
int IntArrayList_Reserve(IntArrayList *, int, IntArray *);
int KeyList_Destroy(List3 *, int);
LabelArray *LabelList_Create(LabelArray *);
Owner *ListOwner_Create(Owner *);
int NameTable_FindValue(Table *, String *);
int ObjectList_Destroy(List16 *, int);
void PairList_Append(StateMachine *, int, StateMachine *);
List19 *PointList_Create(List19 *);
void PriorityQueue_Swap(PriorityQueue *, int, int, AnyData *);
void SectorList_Append(Sectors *, Sector *);
void ShortArray_Append(Array *, int);
int StringList_Destroy(Array5 *, int);
void TextureCache_Append(TextureCache *, Item4 *, int, int);
int TriggerActionList_Destroy(TriggerActionList *, int);
int TriggerTargetList_Destroy(List12 *, int);
int ValueList_Destroy(List9 *, int);
int VentList_Destroy(List17 *, int);

#endif
