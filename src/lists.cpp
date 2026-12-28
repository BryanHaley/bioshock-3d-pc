// Growable arrays of many kinds.

#include "bioshock.h"

ByteArray::ByteArray() {
  ByteArray_Init(this);
  capacity = 0;
  count = 0;
  growth = 10;
  data = NULL;
}

ByteArray::ByteArray(int size) {
  unsigned char fill;

  ByteArray_Init(this);
  capacity = 0;
  growth = 10;
  count = 0;
  data = NULL;
  fill = 0;
  if (Reserve(size, (signed char *)&fill) == 0) {
    capacity = 0;
    count = 0;
    goto finished;
  }
  count = size;
finished:;
}

void ByteArray::Append(int value) {
  int index;

  if (MakeRoom(1) != 0) {
    index = count;
    count = index + 1;
    *(unsigned char *)((int)data + index) = (signed char)value;
  }
}

void ByteArray::AppendInt32(unsigned int value) {
  Append(value >> 24);
  Append(value * 256 >> 24);
  Append(value * 0x10000 >> 24);
  Append(value & 255);
}

void ByteArray::Clear() {
  if (*(int *)(DataBuffer *)this != 0) {
    FREE(*(int *)(DataBuffer *)this);
    *(int *)(DataBuffer *)this = 0;
  }
  count = 0;
  capacity = 0;
}

int ByteArray::EnsureCapacity(DataBuffer *capacity) {
  unsigned char fill;
  int result;

  if (this->capacity >= (int)capacity) {
    result = 1;
  } else {
    fill = 0;
    result = CharArrayReserve((int)capacity, (signed char *)&fill);
  }
  return result;
}

void ByteArray_GetEnd(ByteArray *position, Array *array, signed char *fallback) {
  int count;
  int data;
  DataBuffer *index;
  signed char *end;

  count = AT(int, array, 4);
  if (count != 0) {
    data = AT(int, array, 0);
    position->count = data + count - 1;
    position->capacity = (int)end;
    index = (DataBuffer *)(count - 1);
  } else {
    position->count = 0;
    position->capacity = (int)fallback;
    index = NULL;
  }
  position->data = index;
}

void ByteArray_Init(ByteArray *array) {
  if (array == NULL) {
    array = (ByteArray *)operator new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

void ByteArray::InsertRange(ByteArray *array, int index, int position, signed char *end_position, int first, int last) {
  int count;
  int added;
  int write_index;
  signed char value;
  DataBuffer *data;

  if ((unsigned int)position == 0) {
    array->count = 0;
  insert:;
    added = (unsigned int)last - (unsigned int)first;
    if (index >= 0) {
      write_index = index;
      if (index > 0) {
        write_index++;
      }
      if (array->MakeRoom(added) != 0) {
        for (; (unsigned int)first < (unsigned int)last; first = (unsigned int)first + 1) {
          value = *(signed char *)first;
          data = array->data;
          *(signed char *)((int)data + write_index) = value;
          write_index++;
        }
        array->count += added;
      }
    }
  } else if ((unsigned int)position >= (unsigned int)array->data) {
    count = array->count;
    if ((unsigned int)((int)array->data + count - 1) >= (unsigned int)position) {
      goto insert;
    }
  }
  this->data = (DataBuffer *)index;
  this->count = position;
  (*(String *)&capacity).data = (char *)end_position;
}

int ByteArray::IsEmpty() {
  if (1 < *(unsigned int *)&count) {
    return 0;
  }
  return 1 - count;
}

int ByteArray::MakeRoom(int extra) {
  unsigned char fill;
  int needed;
  int grown;
  int result;

  needed = count + extra;
  if (capacity < needed) {
    grown = capacity + growth;
    if (grown < needed) {
      grown = growth + needed;
    }
    fill = 0;
    if (Reserve(grown, (signed char *)&fill) == 0) {
      result = Reserve(needed, (signed char *)&fill);
      return result;
    }
  }
  return 1;
}

void ByteArray_PassContents(int target, DataBuffer *array) {
  int size;
  int is_empty;
  int data;

  size = array->size;
  is_empty = ((ByteArray *)array)->IsEmpty();
  if (is_empty == 0) {
    data = *(int *)array;
  } else {
    data = 0;
  }
  PngDecoder_ReadSignature(target, data, size);
}

int ByteArray::Reserve(int capacity, signed char *fill) {
  DataBuffer *new_data;
  int i;
  DataBuffer *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (this->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (DataBuffer *)MALLOC(capacity);
      if (new_data != NULL) {
        for (i = 0; count > i; i++) {
          old_data = data;
          *(signed char *)((int)new_data + i) = *(signed char *)((int)old_data + i);
        }
        used = count;
        for (j = 0; capacity - count > j; j++) {
          *(signed char *)(used + (int)new_data + j) = *fill;
        }
        if (data != NULL) {
          FREE(data);
          data = NULL;
        }
        this->capacity = capacity;
        data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

int ByteArray::Resize(int size, signed char *fill) {
  DataBuffer *new_data;
  int kept;
  int i;
  DataBuffer *old_data;
  int j;

  if (capacity <= size) {
    return Reserve(size, fill);
  }
  new_data = (DataBuffer *)MALLOC(size);
  if ((int)new_data != 0x3346a8 && new_data == NULL) {
    return 0;
  }
  kept = count;
  if (kept >= size) {
    kept = size;
  }
  for (i = 0; i < kept; i++) {
    old_data = data;
    *(signed char *)((int)new_data + i) = *(signed char *)((int)old_data + i);
  }
  for (j = count; j < size; j++) {
    *(signed char *)((int)new_data + j) = *fill;
  }
  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  data = new_data;
  count = kept;
  capacity = size;
  return 1;
}

int ByteArray::SetSize(int size) {
  unsigned char fill;
  int result;

  fill = 0;
  if (capacity < size) {
    result = Reserve(size, (signed char *)&fill);
  } else {
    result = Resize(size, (signed char *)&fill);
  }
  if (result == 1) {
    count = size;
    count = size;
    return 1;
  }
  return 0;
}

ByteArray::~ByteArray() {
  DataBuffer *data;

  data = this->data;
  if (data != NULL) {
    FREE(data);
    this->data = NULL;
    data = NULL;
  }
}

PointerList *PointerList_Create(PointerList *list) {
  if (list == NULL) {
    list = (PointerList *)operator new(28);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)Vec3List_methods;
  list->growth = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

ProductList::ProductList() {
  AT(int, this, 0) = (int)List2_methods;
  growth = 16;
  capacity = 0;
  items = (int)MALLOC(0);
  count = 0;
}

LinkList *PointerList_Create3(LinkList *list) {
  if (list == NULL) {
    list = (LinkList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)List7_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int *)(int)MALLOC(0);
  list->count = 0;
  return list;
}

void StringArray::Add(LevelMesh *item) {
  unsigned int needed;
  unsigned int capacity;
  int count;

  needed = *(int *)&opaque_mesh_count + 1;
  if (*(unsigned int *)&this->capacity < needed) {
    capacity = this->capacity + unknown_10;
    this->capacity = capacity;
    if (capacity < needed) {
      this->capacity = needed;
    }
    level_mesh = (int)REALLOC(level_mesh, this->capacity * 4);
  }
  count = *(int *)&opaque_mesh_count;
  *(int *)&opaque_mesh_count = count + 1;
  ((LevelMesh **)level_mesh)[count] = item;
}

void PointerList::Append(Animator *item) {
  unsigned int needed_count;
  unsigned int new_capacity;
  int index;

  needed_count = count + 1;
  if (*(unsigned int *)&capacity < needed_count) {
    new_capacity = capacity + growth;
    capacity = new_capacity;
    if (new_capacity < needed_count) {
      capacity = needed_count;
    }
    items = (int)REALLOC(items, capacity * 4);
  }
  index = count;
  count = index + 1;
  *(int *)(items + index * 4) = (int)item;
}

void LinkList::Fill(unsigned int count, int *value) {
  unsigned int index;
  int item;
  int size;

  this->count = 0;
  Reserve(count);
  index = 0;
  while (index < count) {
    item = *value;
    Reserve(this->count + 1);
    size = this->count;
    index++;
    this->count = size + 1;
    items[size] = item;
  }
  this->count = 0;
}

int ProductList::Remove(Quad *item) {
  unsigned int count;
  unsigned int index;
  unsigned int i;
  int *items;
  int moved;

  count = this->count;
  index = 0;
  while (count > index) {
    if (*(int *)(this->items + index * 4) != (int)item) {
      index++;
      continue;
    }
  check_found:;
    if (index == -1) {
      return 0;
    }
    for (i = index + 1; *(unsigned int *)&this->count > i; i++) {
      items = (int *)this->items;
      moved = items[i];
      *(int *)((int)&items[i] - 4) = moved;
    }
    this->count--;
    return 1;
  }
  index = -1;
  goto check_found;
}

void PointerList::RemoveAt(int index) {
  unsigned int position;

  position = index;
  for (;;) {
    position++;
    if (*(unsigned int *)&(*(PointerList *)&items).items <= position) {
      break;
    }
    *(int *)((*(PointerList *)&items).unknown_0 + position * 4 - 4) =
        *(int *)((*(PointerList *)&items).unknown_0 + position * 4);
  }
  (*(PointerList *)&items).items = (*(PointerList *)&items).items - 1;
}

void LinkList::Reserve(unsigned int count) {
  unsigned int capacity;

  if (*(unsigned int *)&this->capacity < count) {
    capacity = this->capacity + grow_by;
    this->capacity = capacity;
    if (capacity < count) {
      this->capacity = count;
    }
    items = (int *)REALLOC(items, this->capacity * 4);
  }
}

void PointerList_Destroy(Vec3List *list, int should_free) {
  int items;

  list->unknown_0 = (int)Vec3List_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)list);
    return;
  }
  return;
}

void ProductList::Destroy2(int free_memory) {
  int items;

  AT(int, this, 0) = (int)List2_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void PtrList::Destroy3(int free_memory) {
  int items;

  entities_2.reserved_0 = (int)PtrList_methods;
  items = (int)entities_2.items;
  if (items != 0) {
    FREE(items);
    entities_2.items = NULL;
    items = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void List7::Destroy4(int free_memory) {
  int items;

  AT(int, this, 0) = (int)List7_methods;
  items = AT(int, this, 4);
  if (items != 0) {
    FREE(items);
    AT(int, this, 4) = 0;
    items = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void ByteChannel_array::Destroy5(int should_free) {
  int items;

  unknown_0 = (int)ByteChannel_array_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void PointerList::DestroyItems(int should_free) {
  int items;

  unknown_0 = (int)Vec3List_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

IntList *IntList_Create(IntList *list) {
  if (list == NULL) {
    list = (IntList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)IntList_methods;
  AT(PointerList, list, 4).capacity = 16;
  AT(PointerList, list, 4).count = 0;
  AT(PointerList, list, 4).unknown_0 = (int)MALLOC(0);
  AT(PointerList, list, 4).items = 0;
  return list;
}

void IntList_Add(ActionHandlers *list, int value) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = list->index + 1;
  if (*(unsigned int *)&list->new_capacity < needed) {
    new_capacity = list->new_capacity + list->unknown_10;
    list->new_capacity = new_capacity;
    if (new_capacity < needed) {
      list->new_capacity = needed;
    }
    list->value = (int *)REALLOC(list->value, list->new_capacity * 4);
  }
  index = list->index;
  list->index = index + 1;
  list->value[index] = value;
}

void ProductList::Append(int value) {
  unsigned int needed_count;
  unsigned int new_capacity;
  int index;

  needed_count = count + 1;
  if (*(unsigned int *)&capacity < needed_count) {
    new_capacity = capacity + growth;
    capacity = new_capacity;
    if (new_capacity < needed_count) {
      capacity = needed_count;
    }
    items = (int)REALLOC(items, capacity * 4);
  }
  index = count;
  count = index + 1;
  *(int *)(items + index * 4) = value;
}

void IntList::Append2(AnyData *value) {
  int index;

  Reserve(AT(PointerList, this, 4).items + 1);
  index = AT(PointerList, this, 4).items;
  AT(PointerList, this, 4).items = index + 1;
  *(int *)(AT(PointerList, this, 4).unknown_0 + index * 4) = (int)value;
}

void IntList::Fill(unsigned int count, Value *value) {
  unsigned int i;

  AT(PointerList, this, 4).items = 0;
  Reserve(count);
  for (i = 0; i < count; i++) {
    Append2(value->angle_x);
  }
  AT(PointerList, this, 4).items = 0;
}

void IntList::Insert(AnyData *value, int position) {
  int index;
  Items4 *items;
  AnyData *item;

  if (AT(PointerList, this, 4).items == position) {
    Append2(value);
    return;
  }
  Reserve(AT(PointerList, this, 4).items + 1);
  for (index = AT(PointerList, this, 4).items; index >= position; index--) {
    items = (Items4 *)AT(PointerList, this, 4).unknown_0;
    item = (AnyData *)*(int *)((int)items + index * 4);
    *(int *)((int)items + index * 4 + 4) = (int)item;
  }
  *(int *)(AT(PointerList, this, 4).unknown_0 + position * 4) = (int)value;
  AT(PointerList, this, 4).items++;
}

void IntList::Reserve(unsigned int count) {
  unsigned int capacity;

  if (*(unsigned int *)&AT(PointerList, this, 4).count < count) {
    capacity = AT(PointerList, this, 4).count + AT(PointerList, this, 4).capacity;
    AT(PointerList, this, 4).count = capacity;
    if (capacity < count) {
      AT(PointerList, this, 4).count = count;
    }
    AT(PointerList, this, 4).unknown_0 =
        (int)REALLOC(AT(PointerList, this, 4).unknown_0, AT(PointerList, this, 4).count * 4);
  }
}

void IntList::Destroy(int free_memory) {
  Items4 *items;

  AT(int, this, 0) = (int)IntList_methods;
  items = (Items4 *)AT(PointerList, this, 4).unknown_0;
  if (items != NULL) {
    FREE(items);
    AT(PointerList, this, 4).unknown_0 = 0;
    items = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void List13::Destroy2(int free_memory) {
  int items;

  unknown_0 = (int)List13_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void List14::Destroy3(int should_free) {
  int items;

  unknown_0 = (int)List14_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void LabelList::Destroy4(int should_free) {
  int items;

  AT(int, this, 0) = (int)LabelList_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Array::DestroyAlternate(int free_memory) {
  int result;

  AT(int, this, 0) = (int)Array_methods;
  result = AT(int, this, 4);
  if (result != 0) {
    FREE(result);
    AT(int, this, 4) = 0;
    result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

UintArray *UintArray_Create(UintArray *array) {
  if (array == NULL) {
    array = (UintArray *)operator new(16);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  UintArray_Init(array);
  array->capacity = 0;
  array->count = 0;
  array->growth = 10;
  array->data = NULL;
  return array;
}

UintArray *UintArray_CreateFilled(UintArray *array, int size, int fill) {
  if (array == NULL) {
    array = (UintArray *)operator new(16);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  UintArray_Init(array);
  array->capacity = 0;
  array->growth = 10;
  array->count = 0;
  array->data = NULL;
  if (array->Reserve(size, &fill) == 0) {
    array->capacity = 0;
    array->count = 0;
    return array;
  }
  array->count = size;
  return array;
}

UintArray *UintArray_CreateSized(UintArray *array, int size) {
  int fill;

  if (array == NULL) {
    array = (UintArray *)operator new(16);
    if (array == NULL) {
      return array;
    }
  }
  UintArray_Init(array);
  array->capacity = 0;
  array->growth = 10;
  array->count = 0;
  array->data = NULL;
  fill = 0;
  if (array->Reserve(size, &fill) == 0) {
    array->capacity = 0;
    array->count = 0;
    return array;
  }
  array->count = size;
  return array;
}

void UintArray::Append(int value) {
  int index;

  if (MakeRoom(1) != 0) {
    index = count;
    count = index + 1;
    data[index] = value;
  }
}

void UintArray::Clear() {
  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  count = 0;
  capacity = 0;
}

void UintArray_Init(UintArray *array) {
  if (array == NULL) {
    array = (UintArray *)operator new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

int UintArray::MakeRoom(int extra) {
  int fill;
  int needed;
  int grown;
  int result;

  needed = count + extra;
  if (capacity < needed) {
    grown = capacity + growth;
    if (grown < needed) {
      grown = growth + needed;
    }
    fill = 0;
    if (Reserve(grown, &fill) == 0) {
      result = Reserve(needed, &fill);
      return result;
    }
  }
  return 1;
}

int UintArray::Reserve(int capacity, int *fill) {
  int *new_data;
  int i;
  int *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (this->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (int *)MALLOC(capacity * 4);
      if (new_data != NULL) {
        for (i = 0; count > i; i++) {
          old_data = data;
          new_data[i] = old_data[i];
        }
        used = count;
        for (j = 0; capacity - count > j; j++) {
          *(int *)((int)new_data + used * 4 + j * 4) = *fill;
        }
        if (data != NULL) {
          FREE(data);
          data = NULL;
        }
        this->capacity = capacity;
        data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

int UintArray::Resize(int size, int *fill) {
  int *new_data;
  int kept;
  int i;
  int *old_data;
  int j;

  if (capacity <= size) {
    return Reserve(size, fill);
  }
  new_data = (int *)MALLOC(size * 4);
  if ((int)new_data != 0x3346a8 && new_data == NULL) {
    return 0;
  }
  kept = count;
  if (kept >= size) {
    kept = size;
  }
  for (i = 0; i < kept; i++) {
    old_data = data;
    new_data[i] = old_data[i];
  }
  for (j = count; j < size; j++) {
    new_data[j] = *fill;
  }
  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  data = new_data;
  count = kept;
  capacity = size;
  return 1;
}

int UintArray::ResizeFilled(int size, int fill) {
  int result;

  if (capacity < size) {
    result = Reserve(size, &fill);
  } else {
    result = Resize(size, &fill);
  }
  if (result == 1) {
    count = size;
  }
  return result;
}

int UintArray::SetSize(int size) {
  int result;

  result = ResizeFilled(size, 0);
  if (result == 1) {
    count = size;
    return 1;
  }
  return 0;
}

void UintArray::Destroy(int free_memory) {
  int *data;

  data = this->data;
  if (data != NULL) {
    FREE(data);
    this->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void IndexArrayList::Append(int *item_data, int item_count, int item_capacity, int item_growth) {
  int index;

  if (MakeRoom(1) != 0) {
    index = count;
    count = index + 1;
    data[index].Assign((IndexArray *)&item_data);
  }
  ((IndexArray *)&item_data)->Destroy(0);
}

void IndexArrayList::Clear() {
  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  count = 0;
  capacity = 0;
}

int IndexArrayList::CombSort(IndexArray *lists, int count) {
  unsigned int gap;
  unsigned int i;

  gap = count;
  while (gap > 1 || 0) {
    gap = 10 * gap / 13;
    if (gap == 9 || gap == 10) {
      gap = 11;
    } else if (gap < 1) {
      gap = 1;
    }
    for (i = 0; count - gap > i; i++) {
    }
  }
  return gap;
}

void IndexArrayList_Init(IndexArrayList *list) {
  if (list == NULL) {
    list = (IndexArrayList *)operator new(16);
  }
  if (list != NULL) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
    list->growth = 10;
  }
}

int IndexArrayList::MakeRoom(int extra) {
  IndexArray empty;
  int needed;
  int grown;
  int result;

  needed = count + extra;
  if (capacity >= needed) {
    return 1;
  }
  grown = capacity + growth;
  if (grown < needed) {
    grown = growth + needed;
  }
  IndexArray_Create(&empty);
  if (Reserve(grown, &empty) != 0) {
    result = 1;
  } else {
    result = Reserve(needed, &empty);
  }
  empty.Destroy(0);
  return result;
}

int IndexArrayList::Reserve(int capacity, IndexArray *fill) {
  IndexArray *new_data;
  int i;
  int used;
  int j;

  if (capacity >= 0) {
    if (this->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (IndexArray *)MALLOC(capacity * 16);
      if (new_data != NULL) {
        for (i = 0; count > i; i++) {
          new_data[i].Assign(&data[i]);
        }
        used = count;
        for (j = 0; capacity - count > j; j++) {
          ((IndexArray *)((int)new_data + used * 16 + j * 16))->Assign(fill);
        }
        if (data != NULL) {
          FREE(data);
          data = NULL;
        }
        this->capacity = capacity;
        data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

int IndexArrayList::Resize(int size, IndexArray *fill, int unused) {
  IndexArray *new_data;
  int kept;
  int i;
  int j;

  if (capacity <= size) {
    return Reserve(size, fill);
  }
  new_data = (IndexArray *)MALLOC(size * 16);
  if ((int)new_data != 0x3346a8 && new_data == NULL) {
    return 0;
  }
  kept = count;
  if (kept >= size) {
    kept = size;
  }
  for (i = 0; i < kept; i++) {
    new_data[i].Assign(&data[i]);
  }
  for (j = count; j < size; j++) {
    new_data[j].Assign(fill);
  }
  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  data = new_data;
  count = kept;
  capacity = size;
  return 1;
}

void IndexArrayList::Destroy(int free_memory) {
  IndexArray *data;

  data = this->data;
  if (data != NULL) {
    FREE(data);
    this->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

IntArray *IntArray_CreateFilled(IntArray *array, int size, int fill) {
  if (array == NULL) {
    array = (IntArray *)operator new(16);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  IntArray_Init(array);
  array->capacity = 0;
  array->growth = 10;
  array->count = 0;
  array->data = NULL;
  if (array->Reserve(size, &fill) == 0) {
    array->capacity = 0;
    array->count = 0;
    return array;
  }
  array->count = size;
  return array;
}

void IntArray::Append(int value) {
  int index;

  if (MakeRoom(1) != 0) {
    index = count;
    count = index + 1;
    data[index] = value;
  }
}

void IntArray::Assign(IntArray *source) {
  int *source_data;
  int i;
  int value;

  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  count = 0;
  capacity = 0;
  if (MakeRoom(source->count) != 0) {
    count = source->count;
    source_data = source->data;
    for (i = 0; count > i; i++) {
      value = source_data[i];
      data[i] = value;
    }
  }
}

void IntArray_Init(IntArray *array) {
  if (array == NULL) {
    array = (IntArray *)operator new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

int IntArray::MakeRoom(int extra) {
  int fill;
  int needed;
  int grown;
  int result;

  needed = count + extra;
  if (capacity < needed) {
    grown = capacity + growth;
    if (grown < needed) {
      grown = growth + needed;
    }
    fill = 0;
    if (Reserve(grown, &fill) == 0) {
      result = Reserve(needed, &fill);
      return result;
    }
  }
  return 1;
}

int IntArray::Reserve(int capacity, int *fill) {
  int *new_data;
  int i;
  int *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (this->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (int *)MALLOC(capacity * 4);
      if (new_data != NULL) {
        for (i = 0; count > i; i++) {
          old_data = data;
          new_data[i] = old_data[i];
        }
        used = count;
        for (j = 0; capacity - count > j; j++) {
          *(int *)((int)new_data + used * 4 + j * 4) = *fill;
        }
        if (data != NULL) {
          FREE(data);
          data = NULL;
        }
        this->capacity = capacity;
        data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

void IntArray::Destroy(int free_memory) {
  int *data;

  data = this->data;
  if (data != NULL) {
    FREE(data);
    this->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void IndexArray_Create(IndexArray *array) {
  if (array == NULL) {
    array = (IndexArray *)operator new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

void IndexArray::Append(int value) {
  int index;

  if (MakeRoom(1) != 0) {
    index = count;
    count = index + 1;
    data[index] = value;
  }
}

IndexArray *IndexArray::Assign(IndexArray *source) {
  int *source_data;
  int i;
  int value;

  if (data != NULL) {
    FREE(data);
    data = NULL;
  }
  count = 0;
  capacity = 0;
  if (MakeRoom(source->count) != 0) {
    count = source->count;
    source_data = source->data;
    for (i = 0; count > i; i++) {
      value = source_data[i];
      data[i] = value;
    }
  }
  return this;
}

int IndexArray::MakeRoom(int extra) {
  int fill;
  int needed;
  int grown;
  int result;

  needed = count + extra;
  if (capacity < needed) {
    grown = capacity + growth;
    if (grown < needed) {
      grown = growth + needed;
    }
    fill = 0;
    if (Reserve(grown, &fill) == 0) {
      result = Reserve(needed, &fill);
      return result;
    }
  }
  return 1;
}

int IndexArray::Reserve(int capacity, int *fill) {
  int *new_data;
  int i;
  int *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (this->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (int *)MALLOC(capacity * 4);
      if (new_data != NULL) {
        for (i = 0; count > i; i++) {
          old_data = data;
          new_data[i] = old_data[i];
        }
        used = count;
        for (j = 0; capacity - count > j; j++) {
          *(int *)((int)new_data + used * 4 + j * 4) = *fill;
        }
        if (data != NULL) {
          FREE(data);
          data = NULL;
        }
        this->capacity = capacity;
        data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

void IndexArray::Destroy(int free_memory) {
  int *data;

  data = this->data;
  if (data != NULL) {
    FREE(data);
    this->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

EntityList *EntityList_Create(EntityList *list) {
  if (list == NULL) {
    list = (EntityList *)operator new(56);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->entity = NULL;
  list->unknown_24 = (int)PackedChannel_array_methods;
  list->unknown_34 = 16;
  list->unknown_30 = 0;
  list->unknown_28 = (int)MALLOC(0);
  list->unknown_2c = 0;
  *(short *)&list->grown = 0;
  list->unknown_10 = 0;
  AT(short, list, 10) = 0;
  return list;
}

void EntityList::Add(Entity *entity) {
  unsigned int needed;
  unsigned int grown;
  int count;

  needed = this->count + 1;
  if (*(unsigned int *)&this->grown < needed) {
    grown = this->grown + unknown_10;
    this->grown = grown;
    if (grown < needed) {
      this->grown = needed;
    }
    this->entity = (Entity **)REALLOC(this->entity, this->grown * 4);
  }
  count = this->count;
  this->count = count + 1;
  this->entity[count] = entity;
}

void EntityList_Append(PendingSectorList *list, Entity *entity) {
  int index;

  EntityList_Reserve(list, list->count + 1);
  index = list->count;
  list->count = index + 1;
  list->items[index] = entity;
}

int IntList::IndexOf(Entity *item) {
  unsigned int count;
  unsigned int index;

  count = AT(PointerList, this, 4).items;
  index = 0;
  while (count > index) {
    if (*(int *)(AT(PointerList, this, 4).unknown_0 + index * 4) != (int)item) {
      index++;
      continue;
    }
    return index;
  }
  return -1;
}

void EntityList_Reserve(PendingSectorList *list, unsigned int needed) {
  unsigned int new_capacity;

  if (*(unsigned int *)&list->capacity < needed) {
    new_capacity = list->capacity + list->growth;
    list->capacity = new_capacity;
    if (new_capacity < needed) {
      list->capacity = needed;
    }
    list->items = (Entity **)REALLOC(list->items, list->capacity * 4);
  }
}

BoneList *BoneList_Create(BoneList *list) {
  if (list == NULL) {
    list = (BoneList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)BoneList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->children = (int)MALLOC(0);
  list->count = 0;
  return list;
}

void BoneList::Append(Bone *bone) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = count + 1;
  if (*(unsigned int *)&capacity < new_count) {
    new_capacity = capacity + grow_by;
    capacity = new_capacity;
    if (new_capacity < new_count) {
      capacity = new_count;
    }
    children = (int)REALLOC(children, capacity * 4);
  }
  index = count;
  count = index + 1;
  ((Bone **)children)[index] = bone;
}

int BoneList::CopyFrom(BoneListSource *source) {
  unsigned int i;

  count = 0;
  for (i = 0; source->count > i; i++) {
    Append(source->bones[i]);
  }
  return (int)this;
}

void BoneList::Destroy(int should_free) {
  int items;

  AT(int, this, 0) = (int)BoneList_methods;
  items = children;
  if (items != 0) {
    FREE(items);
    children = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void PointList::Append(Vec3 *point) {
  int x;
  int y;
  int z;
  unsigned int needed;
  unsigned int new_capacity;
  int index;
  Vec3 *item;

  x = point->x;
  y = point->y;
  z = point->z;
  needed = path_length + 1;
  if (*(unsigned int *)&capacity < needed) {
    new_capacity = capacity + growth;
    capacity = new_capacity;
    if (new_capacity < needed) {
      capacity = needed;
    }
    waypoints = (Vec3 *)REALLOC(waypoints, 12 * capacity);
  }
  index = path_length;
  path_length = index + 1;
  item = &waypoints[index];
  item->x = x;
  item->y = y;
  item->z = z;
}

int Vec3List_At(PathPoints *list, int index) { return (int)&list->unknown_4[index]; }

void PointList::RemoveAt(int index) {
  unsigned int i;
  int item;

  for (i = index + 1; *(unsigned int *)&path_length > i; i++) {
    item = (int)&((Items5 *)waypoints)[i];
    ((Vec3 *)(item - 12))->Copy2((Vec3 *)item);
  }
  path_length--;
}

int IntList::ShiftRemove(int index) {
  unsigned int i;
  int source;

  for (i = index + 1; *(unsigned int *)&AT(PointerList, this, 4).capacity > i; i++) {
    source = AT(PointerList, this, 4).count + i * 12;
    ((Vec3 *)(source - 12))->Copy2((Vec3 *)source);
  }
  AT(PointerList, this, 4).capacity--;
  return 0;
}

BoneKeyList *BoneKeyList_Create(BoneKeyList *list) {
  if (list == NULL) {
    list = (BoneKeyList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)List10_methods;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  AT(int, list, 4) = (int)MALLOC(0);
  list->unknown_8 = 0;
  return list;
}

void BoneKeyList::Append(BoneKey *item) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = AT(PointerList, this, 4).items + 1;
  if (*(unsigned int *)&AT(PointerList, this, 4).count < needed) {
    new_capacity = AT(PointerList, this, 4).count + AT(PointerList, this, 4).capacity;
    AT(PointerList, this, 4).count = new_capacity;
    if (new_capacity < needed) {
      AT(PointerList, this, 4).count = needed;
    }
    AT(PointerList, this, 4).unknown_0 =
        (int)REALLOC(AT(PointerList, this, 4).unknown_0, AT(PointerList, this, 4).count * 4);
  }
  index = AT(PointerList, this, 4).items;
  AT(PointerList, this, 4).items = index + 1;
  *(int *)(AT(PointerList, this, 4).unknown_0 + index * 4) = (int)item;
}

void List10::Destroy(int free_memory) {
  int result;

  frame = (int)List10_methods;
  result = duration;
  if (result != 0) {
    FREE(result);
    duration = 0;
    result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

StockList *List_Create(StockList *list) {
  if (list == NULL) {
    list = (StockList *)(Array *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->data = (int)Array_methods;
  list->unknown_10 = 16;
  list->new_capacity = 0;
  list->count = (int)MALLOC(0);
  list->index = 0;
  return list;
}

ListHead::ListHead() { *(int *)this = (int)&((int *)this)[1]; }

int IntList::SumUnmarkedValues() {
  unsigned int count;
  unsigned int index;
  int total;
  int next;

  count = AT(PointerList, this, 4).items;
  index = 0;
  total = 0;
  while (count > index) {
    next = index + 1;
    if (*(int *)(AT(PointerList, this, 4).unknown_0 + index * 272 + 268) != 0) {
      index = next;
      continue;
    }
    total = *(int *)(AT(PointerList, this, 4).unknown_0 + index * 272) + total;
    index = next;
  }
  return total;
}

NamedValue *NamedValue_Create(NamedValue *record, String *name, int key, int value) {
  int name_copy;
  int name_data;

  String_CopyConstruct((String *)&name_copy, name);
  if (record == NULL) {
    record = (NamedValue *)operator new(28);
  }
  if (record != NULL) {
    record->key = key;
    String_CopyConstruct(&record->name, (String *)&name_copy);
    record->value = value;
    name_data = name_copy;
    FREE(name_data);
  }
  return record;
}

NamedValue *NamedValue::Assign(ImageSource *source) {
  ((BoundingBox *)&name)->StringAssign(&source->source_depth);
  key = (int)(char *)source->chars;
  value = source->source_palette;
  return this;
}

NamedValue::NamedValue(ImageSource *source) {
  String *name_data;

  name_data = (String *)(int *)&name;
  *(int *)name_data = 0;
  ((BoundingBox *)&name)->StringAssign(&source->source_depth);
  key = source->chars;
  (*(BoundingBox *)&name.data).range = source->source_palette;
}

OwnedList::OwnedList() {
  unknown_10 = 16;
  unknown_c = 0;
  items = (Items **)MALLOC(0);
  unknown_8 = 0;
}

OwnedList::~OwnedList() {
  Items **items;

  items = this->items;
  if (items != NULL) {
    FREE(items);
    this->items = NULL;
    items = NULL;
  }
}

void OwnedList::DestroyWithItems(int should_free) {
  unsigned int i;
  Items **items;
  EntryAgain *entry;
  EntryAgain *entry_again;
  EntryAgain *item_entry;
  EntryAgain *deleted_entry;

  for (i = 0; *(unsigned int *)&unknown_8 > i; i++) {
    entry = (EntryAgain *)&this->items[i];
    if (entry->items->unknown_34 != NULL) {
      VCALL(entry->items->unknown_34, OBJECT_DESTROY)(entry->items->unknown_34, 1);
      entry_again = (EntryAgain *)&this->items[i];
      entry_again->items->unknown_34 = NULL;
    }
    item_entry = (EntryAgain *)&this->items[i];
    if (item_entry->items != NULL) {
      operator delete((void *)(int)item_entry->items);
      deleted_entry = (EntryAgain *)&this->items[i];
      deleted_entry->items = NULL;
    }
  }
  AT(int, this, 0) = (int)OwnedList_methods;
  unknown_8 = 0;
  items = this->items;
  if (items != NULL) {
    items = (Items **)FREE(items);
    this->items = NULL;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

PtrList *PtrList_Create(PtrList *list) {
  if (list == NULL) {
    list = (PtrList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->entities_2.reserved_0 = (int)List4_methods;
  list->entities_2.growth = 16;
  list->entities_2.capacity = 0;
  list->entities_2.items = (Entity **)(int)MALLOC(0);
  list->entities_2.count = 0;
  return list;
}

void PtrList::Append(Texture *item) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = AT(PointerList, &(*(IntList *)&entities_2.items), 4).unknown_0 + 1;
  if (*(unsigned int *)&AT(PointerList, &(*(IntList *)&entities_2.items), 4).items < needed) {
    new_capacity = AT(PointerList, &(*(IntList *)&entities_2.items), 4).items +
                   AT(PointerList, &(*(IntList *)&entities_2.items), 4).count;
    AT(PointerList, &(*(IntList *)&entities_2.items), 4).items = new_capacity;
    if (new_capacity < needed) {
      AT(PointerList, &(*(IntList *)&entities_2.items), 4).items = needed;
    }
    AT(int, &(*(IntList *)&entities_2.items), 0) = (int)REALLOC(
        AT(int, &(*(IntList *)&entities_2.items), 0), AT(PointerList, &(*(IntList *)&entities_2.items), 4).items * 4);
  }
  index = AT(PointerList, &(*(IntList *)&entities_2.items), 4).unknown_0;
  AT(PointerList, &(*(IntList *)&entities_2.items), 4).unknown_0 = index + 1;
  *(int *)(AT(int, &(*(IntList *)&entities_2.items), 0) + index * 4) = (int)item;
}

void List4::Destroy(int free_memory) {
  int result;

  AT(int, this, 0) = (int)List4_methods;
  result = AT(int, this, 4);
  if (result != 0) {
    FREE(result);
    AT(int, this, 4) = 0;
    result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

ColourArray *ColourArray_Create(ColourArray *array) {
  if (array == NULL) {
    array = (ColourArray *)(Array *)operator new(40);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  array->unknown_10 = (int)List4_methods;
  array->unknown_14.capacity = 16;
  *(int *)&array->unknown_14.opaque_mesh_count = 0;
  AT(int, array, 20) = (int)MALLOC(0);
  array->unknown_14.level_mesh = 0;
  return array;
}

void ColourArray::Destroy(int free_self) {
  int result;

  unknown_0 = (int)ColourArray_methods;
  result = textures;
  if (result != 0) {
    FREE(result);
    textures = 0;
    result = 0;
  }
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

EventList *EventList_Create(EventList *list) {
  if (list == NULL) {
    list = (EventList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)EventList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->entity = (int *)(int)MALLOC(0);
  list->count = 0;
  return list;
}

void EventList::Destroy(int should_free) {
  int items;

  AT(int, this, 0) = (int)EventList_methods;
  items = (int)entity;
  if (items != 0) {
    FREE(items);
    entity = NULL;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

ItemArray *ItemArray_Create(ItemArray *array) {
  if (array == NULL) {
    array = (ItemArray *)operator new(20);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  AT(int, array, 0) = (int)ItemArray_methods;
  array->unknown_10 = 16;
  array->new_capacity = 0;
  array->item = (int)MALLOC(0);
  array->index = 0;
  return array;
}

void ItemArray::Destroy(int free_self) {
  int result;

  AT(int, this, 0) = (int)ItemArray_methods;
  result = item;
  if (result != 0) {
    FREE(result);
    item = 0;
    result = 0;
  }
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

ListHolder::ListHolder() {
  unknown_54 = (int)Vec3List_methods;
  unknown_64 = 16;
  unknown_60 = 0;
  items_2 = (int)MALLOC(0);
  unknown_5c = 0;
  unknown_34 = 1;
}

ListHolder::~ListHolder() {
  int items;

  unknown_5c = 0;
  unknown_54 = (int)Vec3List_methods;
  items = items_2;
  if (items != 0) {
    items = FREE(items);
    items_2 = 0;
  }
}

ModelList *ModelList_Create(ModelList *list) {
  if (list == NULL) {
    list = (ModelList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->sectors.reserved_0 = (int)IntList_methods2;
  list->sectors.growth = 16;
  list->sectors.capacity = 0;
  list->sectors.items = (Sector **)(int)MALLOC(0);
  list->sectors.count = 0;
  return list;
}

void ModelList_Destroy(List6 *list, int free_memory) {
  int result;

  list->methods = (int)IntList_methods2;
  result = list->result;
  if (result != 0) {
    FREE(result);
    list->result = 0;
    result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)list);
    return;
  }
  return;
}

void List11::Destroy(int free_memory) {
  int result;

  unknown_0 = (int)List11_methods;
  result = this->result;
  if (result != 0) {
    FREE(result);
    this->result = 0;
    result = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Array4::Destroy2(int free_self) {
  int result;

  unknown_0 = (int)Array4_methods;
  result = this->result;
  if (result != 0) {
    FREE(result);
    this->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

StringArray *StringArray_Create(StringArray *array) {
  if (array == NULL) {
    array = (StringArray *)operator new(20);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  AT(int, array, 0) = (int)StringArray_methods;
  array->unknown_10 = 16;
  array->capacity = 0;
  array->level_mesh = (int)MALLOC(0);
  *(int *)&array->opaque_mesh_count = 0;
  return array;
}

void StringArray::Destroy(int free_self) {
  int result;

  AT(int, this, 0) = (int)StringArray_methods;
  result = level_mesh;
  if (result != 0) {
    FREE(result);
    level_mesh = 0;
    result = 0;
  }
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

TrackList *TrackList_Create(TrackList *list) {
  if (list == NULL) {
    list = (TrackList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)TrackList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

void TrackList::Append(AnimationTrack *track) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = count + 1;
  if (*(unsigned int *)&capacity < new_count) {
    new_capacity = capacity + grow_by;
    capacity = new_capacity;
    if (new_capacity < new_count) {
      capacity = new_count;
    }
    items = (int)REALLOC(items, capacity * 4);
  }
  index = count;
  count = index + 1;
  ((AnimationTrack **)items)[index] = track;
}

void Font::Destroy(int should_free) {
  if (glyph_trims != NULL) {
    operator delete[](glyph_trims);
  }
  glyph_trims = NULL;
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

int ByteArray::CharArrayReserve(int capacity, signed char *fill) {
  DataBuffer *new_data;
  int i;
  DataBuffer *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (this->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (DataBuffer *)MALLOC(capacity);
      if (new_data != NULL) {
        for (i = 0; count > i; i++) {
          old_data = data;
          *(signed char *)((int)new_data + i) = *(signed char *)((int)old_data + i);
        }
        used = count;
        for (j = 0; capacity - count > j; j++) {
          *(signed char *)(used + (int)new_data + j) = *fill;
        }
        if (data != NULL) {
          FREE(data);
          data = NULL;
        }
        this->capacity = capacity;
        data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

void Entities_SortByDistance(int unused_value, Items3 **items, int count) {
  int index;
  int next;
  int i;
  Items3 *first;
  Items3 *second;

  index = 0;
  while (index < count) {
    next = index + 1;
    for (i = next; i < count; i++) {
      first = items[index];
      second = items[i];
      if (first->unknown_0->unknown_134 < second->unknown_0->unknown_134) {
        items[i] = first;
        items[index] = second;
      }
    }
    index = next;
  }
}

int FloatArray_Reserve(FloatArray *array, int capacity, int *fill) {
  int *new_data;
  int i;
  int *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (array->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (int *)MALLOC(capacity * 4);
      if (new_data != NULL) {
        for (i = 0; array->count > i; i++) {
          old_data = array->data;
          new_data[i] = old_data[i];
        }
        used = array->count;
        for (j = 0; capacity - array->count > j; j++) {
          *(int *)((int)new_data + used * 4 + j * 4) = *fill;
        }
        if (array->data != NULL) {
          FREE(array->data);
          array->data = NULL;
        }
        array->capacity = capacity;
        array->data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

int StockList::Remove(Quad *id) {
  unsigned int count;
  unsigned int index;
  unsigned int next;
  Slot2 *slot;
  short value;

  count = this->index;
  index = 0;
  while (count > index) {
    if (*(short *)(this->count + index * 2) != (int)id) {
      index++;
      continue;
    }
  found:;
    if (index == -1) {
      return 0;
    }
    next = index + 1;
    while (*(unsigned int *)&this->index > next) {
      slot = (Slot2 *)(this->count + next * 2);
      value = slot->value;
      next++;
      AT(short, slot, -2) = value;
    }
    this->index--;
    return 1;
  }
  index = -1;
  goto found;
}

int IntArrayList_Reserve(IntArrayList *list, int capacity, IntArray *fill) {
  IntArray *new_data;
  int i;
  int used;
  int j;

  if (capacity >= 0) {
    if (list->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = (IntArray *)MALLOC(capacity * 16);
      if (new_data != NULL) {
        for (i = 0; list->count > i; i++) {
          new_data[i].Assign(&list->data[i]);
        }
        used = list->count;
        for (j = 0; capacity - list->count > j; j++) {
          ((IntArray *)((int)new_data + used * 16 + j * 16))->Assign(fill);
        }
        if (list->data != NULL) {
          FREE(list->data);
          list->data = NULL;
        }
        list->capacity = capacity;
        list->data = new_data;
        return 1;
      }
    }
  }
  return 0;
}

void KeyList::Destroy(int should_free) {
  int data;

  unknown_0 = (int)KeyList_methods;
  data = this->data;
  if (data != 0) {
    FREE(data);
    this->data = 0;
    data = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

LabelList *LabelList_Create(LabelList *list) {
  if (list == NULL) {
    list = (LabelList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)LabelList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

ListOwner *ListOwner_Create(ListOwner *owner) {
  if (owner == NULL) {
    owner = (ListOwner *)operator new(60);
    if (owner == NULL) {
      owner = NULL;
      return owner;
    }
  }
  owner->unknown_4 = 0;
  owner->unknown_28 = (int)ByteChannel_array_methods;
  owner->unknown_38 = 16;
  owner->unknown_34 = 0;
  owner->unknown_2c = (int)MALLOC(0);
  owner->unknown_30 = 0;
  owner->unknown_10 = 0;
  owner->unknown_c = 0;
  owner->unknown_14 = 0;
  owner->unknown_a = 0;
  return owner;
}

int EntryTable::FindValue(String *name) {
  int wanted;
  int entry_name;
  int count;
  int i;
  int wanted_text;
  int value;
  ComparedEntry *entry;
  ComparedEntry *compared_entry;
  ComparedEntry *found_entry;
  int found_name_text;
  int found_wanted_text;
  int entry_name_text;

  String_CopyConstruct((String *)&wanted, name);
  count = this->count;
  for (i = 0; i < count; i++) {
    entry = (ComparedEntry *)&unknown_8[i];
    String_CopyConstruct((String *)&entry_name, &entry->unknown_0->unknown_8);
    compared_entry = (ComparedEntry *)&unknown_8[i];
    if (compared_entry->unknown_0->unknown_8.Equals((String *)&wanted) != 0) {
      found_entry = (ComparedEntry *)&unknown_8[i];
      value = found_entry->unknown_0->unknown_10;
      found_name_text = entry_name;
      FREE(found_name_text);
      found_wanted_text = wanted;
      FREE(found_wanted_text);
      return value;
    }
    entry_name_text = entry_name;
    FREE(entry_name_text);
  }
  wanted_text = wanted;
  value = 0;
  FREE(wanted_text);
  return value;
}

void TrackList::Destroy(int free_memory) {
  int items;

  AT(int, this, 0) = (int)TrackList_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void PlayerStateMachine::Append(int key, PlayerStateMachine *value) {
  *(int *)((int)this + unknown_b4 * 8 + 20) = key;
  *(int *)((int)this + unknown_b4 * 8 + 24) = (int)value;
  unknown_b4++;
}

PointList *PointList_Create(PointList *list) {
  if (list == NULL) {
    list = (PointList *)operator new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  AT(int, list, 0) = (int)Vec3List_methods;
  list->growth = 16;
  list->capacity = 0;
  list->waypoints = (Vec3 *)(int)MALLOC(0);
  list->path_length = 0;
  return list;
}

void PriorityQueue_Swap(PriorityQueue *queue, int first, int second, AnyData *unused) {
  int *first_slot;
  int *second_slot;
  int value;
  int *second_slot_again;
  int *first_slot_again;
  int *first_position;
  int *second_slot_last;
  int *second_position;

  first_slot = &queue->items[first];
  second_slot = &queue->items[second];
  value = *first_slot;
  *first_slot = *second_slot;
  second_slot_again = &queue->items[second];
  *second_slot_again = value;
  first_slot_again = &queue->items[first];
  first_position = &queue->positions[*first_slot_again];
  *first_position = first;
  second_slot_last = &queue->items[second];
  second_position = &queue->positions[*second_slot_last];
  *second_position = second;
}

void SectorList_Append(Sectors *list, Sector *sector) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = list->count + 1;
  if (*(unsigned int *)&list->capacity < new_count) {
    new_capacity = list->capacity + list->growth;
    list->capacity = new_capacity;
    if (new_capacity < new_count) {
      list->capacity = new_count;
    }
    list->items = (Sector **)REALLOC(list->items, list->capacity * 4);
  }
  index = list->count;
  list->count = index + 1;
  list->items[index] = sector;
}

void StockList::Append(int value) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = this->index + 1;
  if (*(unsigned int *)&this->new_capacity < new_count) {
    new_capacity = this->new_capacity + unknown_10;
    this->new_capacity = new_capacity;
    if (new_capacity < new_count) {
      this->new_capacity = new_count;
    }
    count = (int)REALLOC(count, this->new_capacity * 2);
  }
  index = this->index;
  this->index = index + 1;
  *(short *)(count + index * 2) = value;
}

void Array5::Destroy(int free_self) {
  int result;

  unknown_0 = (int)Array5_methods;
  result = this->result;
  if (result != 0) {
    FREE(result);
    this->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void ItemArray::Append(Item4 *item, int unused, int unused_too) {
  unsigned int needed_count;
  unsigned int new_capacity;
  int index;

  needed_count = this->index + 1;
  if (*(unsigned int *)&this->new_capacity < needed_count) {
    new_capacity = this->new_capacity + unknown_10;
    this->new_capacity = new_capacity;
    if (new_capacity < needed_count) {
      this->new_capacity = needed_count;
    }
    this->item = (int)REALLOC(this->item, this->new_capacity * 4);
  }
  index = this->index;
  this->index = index + 1;
  ((Item4 **)this->item)[index] = item;
}

void TriggerActionList::Destroy(int should_free) {
  int items;

  unknown_0 = (int)TriggerActionList_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void TriggerTargetList::Destroy(int should_free) {
  int data;

  unknown_0 = (int)TriggerTargetList_methods;
  data = this->data;
  if (data != 0) {
    FREE(data);
    this->data = 0;
    data = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void PackedChannel_array::Destroy(int free_memory) {
  int items;

  unknown_0 = (int)PackedChannel_array_methods;
  items = this->items;
  if (items != 0) {
    FREE(items);
    this->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void VentList::Destroy(int should_free) {
  int data;

  unknown_0 = (int)VentList_methods;
  data = this->data;
  if (data != 0) {
    FREE(data);
    this->data = 0;
    data = 0;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}
