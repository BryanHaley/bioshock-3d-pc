// Growable arrays of many kinds.

#include "bioshock.h"

ByteArray *ByteArray_Create(ByteArray *array) {
  if (array == NULL) {
    array = (ByteArray *)operator_new(16);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  ByteArray_Init(array);
  array->capacity = 0;
  array->count = 0;
  array->growth = 10;
  array->data = NULL;
  return array;
}

ByteArray *ByteArray_CreateSized(ByteArray *array, int size) {
  unsigned char fill;

  if (array == NULL) {
    array = (ByteArray *)operator_new(16);
    if (array == NULL) {
      return array;
    }
  }
  ByteArray_Init(array);
  array->capacity = 0;
  array->growth = 10;
  array->count = 0;
  array->data = NULL;
  fill = 0;
  if (ByteArray_Reserve(array, size, (signed char *)&fill) == 0) {
    array->capacity = 0;
    array->count = 0;
    return array;
  }
  array->count = size;
  return array;
}

void ByteArray_Append(ByteArray *array, int value) {
  int index;

  if (ByteArray_MakeRoom(array, 1) != 0) {
    index = array->count;
    array->count = index + 1;
    *(unsigned char *)((int)array->data + index) = (signed char)value;
  }
}

void ByteArray_AppendInt32(ByteArray *array, unsigned int value) {
  ByteArray_Append(array, value >> 24);
  ByteArray_Append(array, value * 256 >> 24);
  ByteArray_Append(array, value * 0x10000 >> 24);
  ByteArray_Append(array, value & 255);
}

void ByteArray_Clear(DataBuffer *array, DataBuffer *unused) {
  if (*(int *)&*array != 0) {
    FREE(*(int *)&*array);
    *(int *)&*array = 0;
  }
  array->size = 0;
  array->unknown_8 = 0;
}

int ByteArray_EnsureCapacity(ByteArray *array, DataBuffer *capacity) {
  unsigned char fill;
  int result;

  if (array->capacity >= (int)capacity) {
    result = 1;
  } else {
    fill = 0;
    result = CharArray_Reserve(array, (int)capacity, (signed char *)&fill);
  }
  return result;
}

void ByteArray_GetEnd(ByteArrayPosition *position, Array *array, signed char *fallback) {
  int count;
  int data;
  DataBuffer *index;
  signed char *end;

  count = array->count;
  if (count != 0) {
    data = array->data;
    position->unknown_4 = data + count - 1;
    position->end = end;
    index = (DataBuffer *)(count - 1);
  } else {
    position->unknown_4 = 0;
    position->end = fallback;
    index = NULL;
  }
  position->out = index;
}

void ByteArray_Init(ByteArray *array) {
  if (array == NULL) {
    array = (ByteArray *)operator_new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

void ByteArray_InsertRange(Result *result, ByteArray *array, int index, int position, signed char *end_position,
                           int first, int last) {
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
      if (ByteArray_MakeRoom(array, added) != 0) {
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
  result->index = index;
  result->position = position;
  result->result_tail.data = (char *)end_position;
}

int ByteArray_IsEmpty(DataBuffer *array) {
  if (1 < *(unsigned int *)&array->size) {
    return 0;
  }
  return 1 - array->size;
}

int ByteArray_MakeRoom(ByteArray *array, int extra) {
  unsigned char fill;
  int needed;
  int grown;
  int result;

  needed = array->count + extra;
  if (array->capacity < needed) {
    grown = array->capacity + array->growth;
    if (grown < needed) {
      grown = array->growth + needed;
    }
    fill = 0;
    if (ByteArray_Reserve(array, grown, (signed char *)&fill) == 0) {
      result = ByteArray_Reserve(array, needed, (signed char *)&fill);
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
  is_empty = ByteArray_IsEmpty(array);
  if (is_empty == 0) {
    data = *(int *)&*array;
  } else {
    data = 0;
  }
  PngDecoder_ReadSignature(target, data, size);
}

int ByteArray_Reserve(ByteArray *array, int capacity, signed char *fill) {
  DataBuffer *new_data;
  int i;
  DataBuffer *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (array->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = MALLOC(capacity);
      if (new_data != NULL) {
        for (i = 0; array->count > i; i++) {
          old_data = array->data;
          *(signed char *)((int)new_data + i) = *(signed char *)((int)old_data + i);
        }
        used = array->count;
        for (j = 0; capacity - array->count > j; j++) {
          *(signed char *)(used + (int)new_data + j) = *fill;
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

int ByteArray_Resize(ByteArray *array, int size, signed char *fill) {
  DataBuffer *new_data;
  int kept;
  int i;
  DataBuffer *old_data;
  int j;

  if (array->capacity <= size) {
    return ByteArray_Reserve(array, size, fill);
  }
  new_data = MALLOC(size);
  if ((int)new_data != 0x3346a8 && new_data == NULL) {
    return 0;
  }
  kept = array->count;
  if (kept >= size) {
    kept = size;
  }
  for (i = 0; i < kept; i++) {
    old_data = array->data;
    *(signed char *)((int)new_data + i) = *(signed char *)((int)old_data + i);
  }
  for (j = array->count; j < size; j++) {
    *(signed char *)((int)new_data + j) = *fill;
  }
  if (array->data != NULL) {
    FREE(array->data);
    array->data = NULL;
  }
  array->data = new_data;
  array->count = kept;
  array->capacity = size;
  return 1;
}

int ByteArray_SetSize(ByteArray *array, int size) {
  unsigned char fill;
  int result;

  fill = 0;
  if (array->capacity < size) {
    result = ByteArray_Reserve(array, size, (signed char *)&fill);
  } else {
    result = ByteArray_Resize(array, size, (signed char *)&fill);
  }
  if (result == 1) {
    array->count = size;
    array->count = size;
    return 1;
  }
  return 0;
}

DataBuffer *ByteArray_Destroy(ByteArray *array, int free_memory) {
  DataBuffer *data;

  data = array->data;
  if (data != NULL) {
    FREE(data);
    array->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    return (DataBuffer *)operator_delete((int)array);
  }
  return data;
}

PointerList *PointerList_Create(PointerList *list) {
  if (list == NULL) {
    list = (PointerList *)operator_new(28);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)Vec3List_methods;
  list->growth = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

List2 *PointerList_Create2(List2 *list) {
  if (list == NULL) {
    list = (List2 *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)List2_methods;
  list->growth = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

List22 *PointerList_Create3(List22 *list) {
  if (list == NULL) {
    list = (List22 *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)List7_methods;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  list->unknown_4 = (int)MALLOC(0);
  list->unknown_8 = 0;
  return list;
}

void PointerList_Add(MeshList *list, LevelMesh *item) {
  unsigned int needed;
  unsigned int capacity;
  int count;

  needed = list->count + 1;
  if (*(unsigned int *)&list->capacity < needed) {
    capacity = list->capacity + list->unknown_10;
    list->capacity = capacity;
    if (capacity < needed) {
      list->capacity = needed;
    }
    list->level_mesh = REALLOC(list->level_mesh, list->capacity * 4);
  }
  count = list->count;
  list->count = count + 1;
  list->level_mesh[count] = item;
}

void PointerList_Append(PointerList *list, VertexAnimator *item) {
  unsigned int needed_count;
  unsigned int new_capacity;
  int index;

  needed_count = list->count + 1;
  if (*(unsigned int *)&list->capacity < needed_count) {
    new_capacity = list->capacity + list->growth;
    list->capacity = new_capacity;
    if (new_capacity < needed_count) {
      list->capacity = needed_count;
    }
    list->items = (int)REALLOC(list->items, list->capacity * 4);
  }
  index = list->count;
  list->count = index + 1;
  *(int *)(list->items + index * 4) = (int)item;
}

void PointerList_Fill(PointerList2 *list, unsigned int count, int *value) {
  unsigned int index;
  int item;
  int size;

  list->count = 0;
  PointerList_Reserve(list, count);
  index = 0;
  while (index < count) {
    item = *value;
    PointerList_Reserve(list, list->count + 1);
    size = list->count;
    index++;
    list->count = size + 1;
    list->items[size] = item;
  }
  list->count = 0;
}

int PointerList_Remove(List2 *list, Quad *item) {
  unsigned int count;
  unsigned int index;
  unsigned int i;
  int *items;
  int moved;

  count = list->count;
  index = 0;
  while (count > index) {
    if (*(int *)(list->items + index * 4) != (int)item) {
      index++;
      continue;
    }
  check_found:;
    if (index == -1) {
      return 0;
    }
    for (i = index + 1; *(unsigned int *)&list->count > i; i++) {
      items = (int *)list->items;
      moved = items[i];
      *(int *)((int)&items[i] - 4) = moved;
    }
    list->count--;
    return 1;
  }
  index = -1;
  goto check_found;
}

void PointerList_RemoveAt(List *list, int index) {
  unsigned int position;

  position = index;
  for (;;) {
    position++;
    if (*(unsigned int *)&list->items.items <= position) {
      break;
    }
    *(int *)(list->items.methods + position * 4 - 4) = *(int *)(list->items.methods + position * 4);
  }
  list->items.items--;
}

void PointerList_Reserve(PointerList2 *list, unsigned int count) {
  unsigned int capacity;

  if (*(unsigned int *)&list->capacity < count) {
    capacity = list->capacity + list->grow_by;
    list->capacity = capacity;
    if (capacity < count) {
      list->capacity = count;
    }
    list->items = REALLOC(list->items, list->capacity * 4);
  }
}

int PointerList_Destroy(PointerList *list, int should_free) {
  int items;

  list->methods = (int)Vec3List_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int PointerList_Destroy2(List2 *list, int free_memory) {
  int items;

  list->methods = (int)List2_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int PointerList_Destroy3(List5 *list, int free_memory) {
  int items;

  list->methods = (int)PtrList_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int PointerList_Destroy4(List7 *list, int free_memory) {
  int items;

  list->methods = (int)List7_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int PointerList_Destroy5(List8 *list, int should_free) {
  int items;

  list->methods = (int)ByteChannel_array_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int PointerList_DestroyItems(PointerList *list, int should_free) {
  int items;

  list->methods = (int)Vec3List_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

List *IntList_Create(List *list) {
  if (list == NULL) {
    list = (List *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)IntList_methods;
  list->items.capacity = 16;
  list->items.count = 0;
  list->items.methods = (int)MALLOC(0);
  list->items.items = 0;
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
    list->value = REALLOC(list->value, list->new_capacity * 4);
  }
  index = list->index;
  list->index = index + 1;
  list->value[index] = value;
}

void IntList_Append(List2 *list, int value) {
  unsigned int needed_count;
  unsigned int new_capacity;
  int index;

  needed_count = list->count + 1;
  if (*(unsigned int *)&list->capacity < needed_count) {
    new_capacity = list->capacity + list->growth;
    list->capacity = new_capacity;
    if (new_capacity < needed_count) {
      list->capacity = needed_count;
    }
    list->items = (int)REALLOC(list->items, list->capacity * 4);
  }
  index = list->count;
  list->count = index + 1;
  *(int *)(list->items + index * 4) = value;
}

void IntList_Append2(List *list, AnyData *value) {
  int index;

  IntList_Reserve(list, list->items.items + 1);
  index = list->items.items;
  list->items.items = index + 1;
  *(int *)(list->items.methods + index * 4) = (int)value;
}

void IntList_Fill(List *list, unsigned int count, Value *value) {
  unsigned int i;

  list->items.items = 0;
  IntList_Reserve(list, count);
  for (i = 0; i < count; i++) {
    IntList_Append2(list, value->angle_x);
  }
  list->items.items = 0;
}

void IntList_Insert(List *list, AnyData *value, int position) {
  int index;
  Items4 *items;
  AnyData *item;

  if (list->items.items == position) {
    IntList_Append2(list, value);
    return;
  }
  IntList_Reserve(list, list->items.items + 1);
  for (index = list->items.items; index >= position; index--) {
    items = (Items4 *)list->items.methods;
    item = (AnyData *)*(int *)((int)items + index * 4);
    *(int *)((int)items + index * 4 + 4) = (int)item;
  }
  *(int *)(list->items.methods + position * 4) = (int)value;
  list->items.items++;
}

void IntList_Reserve(List *list, unsigned int count) {
  unsigned int capacity;

  if (*(unsigned int *)&list->items.count < count) {
    capacity = list->items.count + list->items.capacity;
    list->items.count = capacity;
    if (capacity < count) {
      list->items.count = count;
    }
    list->items.methods = (int)REALLOC(list->items.methods, list->items.count * 4);
  }
}

Items4 *IntList_Destroy(List *list, int free_memory) {
  Items4 *items;

  list->methods = (int)IntList_methods;
  items = (Items4 *)list->items.methods;
  if (items != NULL) {
    FREE(items);
    list->items.methods = 0;
    items = NULL;
  }
  if (free_memory != 0) {
    return (Items4 *)operator_delete((int)list);
  }
  return items;
}

int IntList_Destroy2(List13 *list, int free_memory) {
  int items;

  list->methods = (int)List13_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int IntList_Destroy3(List14 *list, int should_free) {
  int items;

  list->methods = (int)List14_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int IntList_Destroy4(List15 *list, int should_free) {
  int items;

  list->methods = (int)LabelList_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int IntList_DestroyAlternate(Array *list, int free_memory) {
  int result;

  list->data = (int)Array_methods;
  result = list->count;
  if (result != 0) {
    FREE(result);
    list->count = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return result;
}

UintArray *UintArray_Create(UintArray *array) {
  if (array == NULL) {
    array = (UintArray *)operator_new(16);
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
    array = (UintArray *)operator_new(16);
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
  if (UintArray_Reserve(array, size, &fill) == 0) {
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
    array = (UintArray *)operator_new(16);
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
  if (UintArray_Reserve(array, size, &fill) == 0) {
    array->capacity = 0;
    array->count = 0;
    return array;
  }
  array->count = size;
  return array;
}

void UintArray_Append(UintArray *array, int value) {
  int index;

  if (UintArray_MakeRoom(array, 1) != 0) {
    index = array->count;
    array->count = index + 1;
    array->data[index] = value;
  }
}

void UintArray_Clear(UintArray *array) {
  if (array->data != NULL) {
    FREE(array->data);
    array->data = NULL;
  }
  array->count = 0;
  array->capacity = 0;
}

void UintArray_Init(UintArray *array) {
  if (array == NULL) {
    array = (UintArray *)operator_new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

int UintArray_MakeRoom(UintArray *array, int extra) {
  int fill;
  int needed;
  int grown;
  int result;

  needed = array->count + extra;
  if (array->capacity < needed) {
    grown = array->capacity + array->growth;
    if (grown < needed) {
      grown = array->growth + needed;
    }
    fill = 0;
    if (UintArray_Reserve(array, grown, &fill) == 0) {
      result = UintArray_Reserve(array, needed, &fill);
      return result;
    }
  }
  return 1;
}

int UintArray_Reserve(UintArray *array, int capacity, int *fill) {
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
      new_data = MALLOC(capacity * 4);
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

int UintArray_Resize(UintArray *array, int size, int *fill) {
  int *new_data;
  int kept;
  int i;
  int *old_data;
  int j;

  if (array->capacity <= size) {
    return UintArray_Reserve(array, size, fill);
  }
  new_data = MALLOC(size * 4);
  if ((int)new_data != 0x3346a8 && new_data == NULL) {
    return 0;
  }
  kept = array->count;
  if (kept >= size) {
    kept = size;
  }
  for (i = 0; i < kept; i++) {
    old_data = array->data;
    new_data[i] = old_data[i];
  }
  for (j = array->count; j < size; j++) {
    new_data[j] = *fill;
  }
  if (array->data != NULL) {
    FREE(array->data);
    array->data = NULL;
  }
  array->data = new_data;
  array->count = kept;
  array->capacity = size;
  return 1;
}

int UintArray_ResizeFilled(UintArray *array, int size, int fill) {
  int result;

  if (array->capacity < size) {
    result = UintArray_Reserve(array, size, &fill);
  } else {
    result = UintArray_Resize(array, size, &fill);
  }
  if (result == 1) {
    array->count = size;
  }
  return result;
}

int UintArray_SetSize(UintArray *array, int size) {
  int result;

  result = UintArray_ResizeFilled(array, size, 0);
  if (result == 1) {
    array->count = size;
    return 1;
  }
  return 0;
}

int *UintArray_Destroy(UintArray *array, int free_memory) {
  int *data;

  data = array->data;
  if (data != NULL) {
    FREE(data);
    array->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    return (int *)operator_delete((int)array);
  }
  return data;
}

void IndexArrayList_Append(IndexArrayList *list, int *item_data, int item_count, int item_capacity, int item_growth) {
  int index;

  if (IndexArrayList_MakeRoom(list, 1) != 0) {
    index = list->count;
    list->count = index + 1;
    IndexArray_Assign(&list->data[index], (IndexArray *)&item_data);
  }
  IndexArray_Destroy((IndexArray *)&item_data, 0);
}

void IndexArrayList_Clear(IndexArrayList *list) {
  if (list->data != NULL) {
    FREE(list->data);
    list->data = NULL;
  }
  list->count = 0;
  list->capacity = 0;
}

int IndexArrayList_CombSort(UintArray *tree, IndexArray *lists, int count) {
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
    list = (IndexArrayList *)operator_new(16);
  }
  if (list != NULL) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
    list->growth = 10;
  }
}

int IndexArrayList_MakeRoom(IndexArrayList *list, int extra) {
  IndexArray empty;
  int needed;
  int grown;
  int result;

  needed = list->count + extra;
  if (list->capacity >= needed) {
    return 1;
  }
  grown = list->capacity + list->growth;
  if (grown < needed) {
    grown = list->growth + needed;
  }
  IndexArray_Create(&empty);
  if (IndexArrayList_Reserve(list, grown, &empty) != 0) {
    result = 1;
  } else {
    result = IndexArrayList_Reserve(list, needed, &empty);
  }
  IndexArray_Destroy(&empty, 0);
  return result;
}

int IndexArrayList_Reserve(IndexArrayList *list, int capacity, IndexArray *fill) {
  IndexArray *new_data;
  int i;
  int used;
  int j;

  if (capacity >= 0) {
    if (list->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = MALLOC(capacity * 16);
      if (new_data != NULL) {
        for (i = 0; list->count > i; i++) {
          IndexArray_Assign(&new_data[i], &list->data[i]);
        }
        used = list->count;
        for (j = 0; capacity - list->count > j; j++) {
          IndexArray_Assign((IndexArray *)((int)new_data + used * 16 + j * 16), fill);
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

int IndexArrayList_Resize(IndexArrayList *list, int size, IndexArray *fill, int unused) {
  IndexArray *new_data;
  int kept;
  int i;
  int j;

  if (list->capacity <= size) {
    return IndexArrayList_Reserve(list, size, fill);
  }
  new_data = MALLOC(size * 16);
  if ((int)new_data != 0x3346a8 && new_data == NULL) {
    return 0;
  }
  kept = list->count;
  if (kept >= size) {
    kept = size;
  }
  for (i = 0; i < kept; i++) {
    IndexArray_Assign(&new_data[i], &list->data[i]);
  }
  for (j = list->count; j < size; j++) {
    IndexArray_Assign(&new_data[j], fill);
  }
  if (list->data != NULL) {
    FREE(list->data);
    list->data = NULL;
  }
  list->data = new_data;
  list->count = kept;
  list->capacity = size;
  return 1;
}

IndexArray *IndexArrayList_Destroy(IndexArrayList *list, int free_memory) {
  IndexArray *data;

  data = list->data;
  if (data != NULL) {
    FREE(data);
    list->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    return (IndexArray *)operator_delete((int)list);
  }
  return data;
}

IntArray *IntArray_CreateFilled(IntArray *array, int size, int fill) {
  if (array == NULL) {
    array = (IntArray *)operator_new(16);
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
  if (IntArray_Reserve(array, size, &fill) == 0) {
    array->capacity = 0;
    array->count = 0;
    return array;
  }
  array->count = size;
  return array;
}

void IntArray_Append(IntArray *array, int value) {
  int index;

  if (IntArray_MakeRoom(array, 1) != 0) {
    index = array->count;
    array->count = index + 1;
    array->data[index] = value;
  }
}

void IntArray_Assign(IntArray *array, IntArray *source) {
  int *source_data;
  int i;
  int value;

  if (array->data != NULL) {
    FREE(array->data);
    array->data = NULL;
  }
  array->count = 0;
  array->capacity = 0;
  if (IntArray_MakeRoom(array, source->count) != 0) {
    array->count = source->count;
    source_data = source->data;
    for (i = 0; array->count > i; i++) {
      value = source_data[i];
      array->data[i] = value;
    }
  }
}

void IntArray_Init(IntArray *array) {
  if (array == NULL) {
    array = (IntArray *)operator_new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

int IntArray_MakeRoom(IntArray *array, int extra) {
  int fill;
  int needed;
  int grown;
  int result;

  needed = array->count + extra;
  if (array->capacity < needed) {
    grown = array->capacity + array->growth;
    if (grown < needed) {
      grown = array->growth + needed;
    }
    fill = 0;
    if (IntArray_Reserve(array, grown, &fill) == 0) {
      result = IntArray_Reserve(array, needed, &fill);
      return result;
    }
  }
  return 1;
}

int IntArray_Reserve(IntArray *array, int capacity, int *fill) {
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
      new_data = MALLOC(capacity * 4);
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

int *IntArray_Destroy(IntArray *array, int free_memory) {
  int *data;

  data = array->data;
  if (data != NULL) {
    FREE(data);
    array->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    return (int *)operator_delete((int)array);
  }
  return data;
}

void IndexArray_Create(IndexArray *array) {
  if (array == NULL) {
    array = (IndexArray *)operator_new(16);
  }
  if (array != NULL) {
    array->data = NULL;
    array->count = 0;
    array->capacity = 0;
    array->growth = 10;
  }
}

void IndexArray_Append(IndexArray *array, int value) {
  int index;

  if (IndexArray_MakeRoom(array, 1) != 0) {
    index = array->count;
    array->count = index + 1;
    array->data[index] = value;
  }
}

IndexArray *IndexArray_Assign(IndexArray *array, IndexArray *source) {
  int *source_data;
  int i;
  int value;

  if (array->data != NULL) {
    FREE(array->data);
    array->data = NULL;
  }
  array->count = 0;
  array->capacity = 0;
  if (IndexArray_MakeRoom(array, source->count) != 0) {
    array->count = source->count;
    source_data = source->data;
    for (i = 0; array->count > i; i++) {
      value = source_data[i];
      array->data[i] = value;
    }
  }
  return array;
}

int IndexArray_MakeRoom(IndexArray *array, int extra) {
  int fill;
  int needed;
  int grown;
  int result;

  needed = array->count + extra;
  if (array->capacity < needed) {
    grown = array->capacity + array->growth;
    if (grown < needed) {
      grown = array->growth + needed;
    }
    fill = 0;
    if (IndexArray_Reserve(array, grown, &fill) == 0) {
      result = IndexArray_Reserve(array, needed, &fill);
      return result;
    }
  }
  return 1;
}

int IndexArray_Reserve(IndexArray *array, int capacity, int *fill) {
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
      new_data = MALLOC(capacity * 4);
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

int *IndexArray_Destroy(IndexArray *array, int free_memory) {
  int *data;

  data = array->data;
  if (data != NULL) {
    FREE(data);
    array->data = NULL;
    data = NULL;
  }
  if (free_memory != 0) {
    return (int *)operator_delete((int)array);
  }
  return data;
}

List18 *EntityList_Create(List18 *list) {
  if (list == NULL) {
    list = (List18 *)operator_new(56);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_4 = 0;
  list->unknown_24 = (int)PackedChannel_array_methods;
  list->unknown_34 = 16;
  list->unknown_30 = 0;
  list->unknown_28 = (int)MALLOC(0);
  list->unknown_2c = 0;
  list->unknown_c = 0;
  list->unknown_10 = 0;
  list->unknown_a = 0;
  return list;
}

void EntityList_Add(Vents *list, Entity *entity) {
  unsigned int needed;
  unsigned int grown;
  int count;

  needed = list->count + 1;
  if (*(unsigned int *)&list->grown < needed) {
    grown = list->grown + list->unknown_10;
    list->grown = grown;
    if (grown < needed) {
      list->grown = needed;
    }
    list->entity = REALLOC(list->entity, list->grown * 4);
  }
  count = list->count;
  list->count = count + 1;
  list->entity[count] = entity;
}

void EntityList_Append(PendingSectorList *list, Entity *entity) {
  int index;

  EntityList_Reserve(list, list->count + 1);
  index = list->count;
  list->count = index + 1;
  list->items[index] = entity;
}

int EntityList_IndexOf(List *list, EntityBase *item) {
  unsigned int count;
  unsigned int index;

  count = list->items.items;
  index = 0;
  while (count > index) {
    if (*(int *)(list->items.methods + index * 4) != (int)item) {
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
    list->items = REALLOC(list->items, list->capacity * 4);
  }
}

PointerArray *BoneList_Create(PointerArray *list) {
  if (list == NULL) {
    list = (PointerArray *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)BoneList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

void BoneList_Append(BoneList2 *list, Bone *bone) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = list->count + 1;
  if (*(unsigned int *)&list->capacity < new_count) {
    new_capacity = list->capacity + list->grow_by;
    list->capacity = new_capacity;
    if (new_capacity < new_count) {
      list->capacity = new_count;
    }
    list->bones = REALLOC(list->bones, list->capacity * 4);
  }
  index = list->count;
  list->count = index + 1;
  list->bones[index] = bone;
}

int BoneList_CopyFrom(BoneList2 *list, BoneListSource *source) {
  unsigned int i;

  list->count = 0;
  for (i = 0; source->count > i; i++) {
    BoneList_Append(list, source->bones[i]);
  }
  return (int)list;
}

int BoneList_Destroy(BoneList *list, int should_free) {
  int items;

  list->methods = (int)BoneList_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

void Vec3List_Append(Vec3List *list, Vec3 *point) {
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
  needed = list->count + 1;
  if (*(unsigned int *)&list->capacity < needed) {
    new_capacity = list->capacity + list->growth;
    list->capacity = new_capacity;
    if (new_capacity < needed) {
      list->capacity = needed;
    }
    list->items = REALLOC(list->items, 12 * list->capacity);
  }
  index = list->count;
  list->count = index + 1;
  item = &list->items[index];
  item->x = x;
  item->y = y;
  item->z = z;
}

int Vec3List_At(PathPoints *list, int index) { return (int)&list->unknown_4[index]; }

void Vec3List_RemoveAt(Vec3List2 *list, int index) {
  unsigned int i;
  int item;

  for (i = index + 1; *(unsigned int *)&list->count > i; i++) {
    item = (int)&list->items[i];
    Vec3_Copy((Vec3 *)(item - 12), (Vec3 *)item);
  }
  list->count--;
}

int Vec3List_ShiftRemove(List *list, int index) {
  unsigned int i;
  int source;

  for (i = index + 1; *(unsigned int *)&list->items.capacity > i; i++) {
    source = list->items.count + i * 12;
    Vec3_Copy((Vec3 *)(source - 12), (Vec3 *)source);
  }
  list->items.capacity--;
  return 0;
}

RotationKeys2 *BoneKeyList_Create(RotationKeys2 *list) {
  if (list == NULL) {
    list = (RotationKeys2 *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)List10_methods;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  list->unknown_4 = (int)MALLOC(0);
  list->unknown_8 = 0;
  return list;
}

void BoneKeyList_Append(List *list, BoneKey *item) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = list->items.items + 1;
  if (*(unsigned int *)&list->items.count < needed) {
    new_capacity = list->items.count + list->items.capacity;
    list->items.count = new_capacity;
    if (new_capacity < needed) {
      list->items.count = needed;
    }
    list->items.methods = (int)REALLOC(list->items.methods, list->items.count * 4);
  }
  index = list->items.items;
  list->items.items = index + 1;
  *(int *)(list->items.methods + index * 4) = (int)item;
}

int BoneKeyList_Destroy(List10 *list, int free_memory) {
  int result;

  list->frame = (int)List10_methods;
  result = list->duration;
  if (result != 0) {
    FREE(result);
    list->duration = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return result;
}

Array *List_Create(Array *list) {
  if (list == NULL) {
    list = (Array *)operator_new(20);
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

void List_InitHead(int *head) {
  if (head == NULL) {
    head = (int *)operator_new(16);
  }
  if (head != NULL) {
    *head = (int)&head[1];
  }
}

int List_SumUnmarkedValues(List *list) {
  unsigned int count;
  unsigned int index;
  int total;
  int next;

  count = list->items.items;
  index = 0;
  total = 0;
  while (count > index) {
    next = index + 1;
    if (*(int *)(list->items.methods + index * 272 + 268) != 0) {
      index = next;
      continue;
    }
    total = *(int *)(list->items.methods + index * 272) + total;
    index = next;
  }
  return total;
}

NamedValue *NamedValue_Create(NamedValue *record, String *name, int key, int value) {
  int name_copy;
  int name_data;

  String_CopyConstruct((String *)&name_copy, name);
  if (record == NULL) {
    record = (NamedValue *)operator_new(28);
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

Destination *NamedValue_Assign(Destination *destination, ImageSource *source) {
  String_Assign((BoundingBox *)&destination->unknown_4, &source->source_depth);
  destination->min_z = (char *)source->chars;
  destination->unknown_8 = source->source_palette;
  return destination;
}

Record *NamedValue_CopyConstruct(Record *record, ImageSource *source) {
  int *name_data;

  if (record == NULL) {
    record = (Record *)operator_new(28);
    if (record == NULL) {
      record = NULL;
      return record;
    }
  }
  name_data = (int *)&record->coder;
  *name_data = 0;
  String_Assign(&record->coder, &source->source_depth);
  record->unknown_0 = source->chars;
  record->coder.range = source->source_palette;
  return record;
}

OwnedList *OwnedList_Create(OwnedList *list) {
  if (list == NULL) {
    list = (OwnedList *)operator_new(60);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)OwnedList_methods;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  list->items = MALLOC(0);
  list->unknown_8 = 0;
  return list;
}

Items **OwnedList_Destroy(OwnedList *list, int should_free) {
  Items **items;

  list->methods = (int)OwnedList_methods;
  items = list->items;
  if (items != NULL) {
    FREE(items);
    list->items = NULL;
    items = NULL;
  }
  if (should_free != 0) {
    return (Items **)operator_delete((int)list);
  }
  return items;
}

Items **OwnedList_DestroyWithItems(OwnedList *list, int should_free) {
  unsigned int i;
  Items **items;
  EntryAgain *entry;
  EntryAgain *entry_again;
  EntryAgain *item_entry;
  EntryAgain *deleted_entry;

  for (i = 0; *(unsigned int *)&list->unknown_8 > i; i++) {
    entry = (EntryAgain *)&list->items[i];
    if (entry->items->unknown_34 != NULL) {
      VCALL(entry->items->unknown_34, OBJECT_DESTROY)(entry->items->unknown_34, 1);
      entry_again = (EntryAgain *)&list->items[i];
      entry_again->items->unknown_34 = NULL;
    }
    item_entry = (EntryAgain *)&list->items[i];
    if (item_entry->items != NULL) {
      operator_delete((int)item_entry->items);
      deleted_entry = (EntryAgain *)&list->items[i];
      deleted_entry->items = NULL;
    }
  }
  list->methods = (int)OwnedList_methods;
  list->unknown_8 = 0;
  items = list->items;
  if (items != NULL) {
    items = (Items **)FREE(items);
    list->items = NULL;
  }
  if (should_free != 0) {
    return (Items **)operator_delete((int)list);
  }
  return items;
}

List20 *PtrList_Create(List20 *list) {
  if (list == NULL) {
    list = (List20 *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)List4_methods;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  list->unknown_4 = (int)MALLOC(0);
  list->unknown_8 = 0;
  return list;
}

void PtrList_Append(Textures *list, int *item) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = list->list.items.methods + 1;
  if (*(unsigned int *)&list->list.items.items < needed) {
    new_capacity = list->list.items.items + list->list.items.count;
    list->list.items.items = new_capacity;
    if (new_capacity < needed) {
      list->list.items.items = needed;
    }
    list->list.methods = (int)REALLOC(list->list.methods, list->list.items.items * 4);
  }
  index = list->list.items.methods;
  list->list.items.methods = index + 1;
  *(int *)(list->list.methods + index * 4) = (int)item;
}

int PtrList_Destroy(List4 *list, int free_memory) {
  int result;

  list->methods = (int)List4_methods;
  result = list->result;
  if (result != 0) {
    FREE(result);
    list->result = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return result;
}

Array *ColourArray_Create(Array *array) {
  if (array == NULL) {
    array = (Array *)operator_new(40);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  array->unknown_10 = (int)List4_methods;
  array->unknown_20 = 16;
  array->unknown_1c = 0;
  array->unknown_14 = (int)MALLOC(0);
  array->unknown_18 = 0;
  return array;
}

int ColourArray_Destroy(Array2 *array, int free_self) {
  int result;

  array->methods = (int)ColourArray_methods;
  result = array->result;
  if (result != 0) {
    FREE(result);
    array->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    return operator_delete((int)array);
  }
  return result;
}

EventArray *EventList_Create(EventArray *list) {
  if (list == NULL) {
    list = (EventArray *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)EventList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

int EventList_Destroy(EventList *list, int should_free) {
  int items;

  list->methods = (int)EventList_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

ItemArray *ItemArray_Create(ItemArray *array) {
  if (array == NULL) {
    array = (ItemArray *)operator_new(20);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  array->unknown_0 = (int)ItemArray_methods;
  array->unknown_10 = 16;
  array->unknown_c = 0;
  array->unknown_4 = (int)MALLOC(0);
  array->unknown_8 = 0;
  return array;
}

int ItemArray_Destroy(Array3 *array, int free_self) {
  int result;

  array->methods = (int)ItemArray_methods;
  result = array->result;
  if (result != 0) {
    FREE(result);
    array->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    return operator_delete((int)array);
  }
  return result;
}

Holder *ListHolder_Create(Holder *holder) {
  if (holder == NULL) {
    holder = (Holder *)operator_new(116);
    if (holder == NULL) {
      holder = NULL;
      return holder;
    }
  }
  holder->methods = (int)Holder_methods;
  holder->unknown_54 = (int)Vec3List_methods;
  holder->unknown_64 = 16;
  holder->unknown_60 = 0;
  holder->items_2 = (int)MALLOC(0);
  holder->unknown_5c = 0;
  holder->unknown_34 = 1;
  return holder;
}

int ListHolder_Destroy(Holder *holder, int free_memory) {
  int items;

  holder->methods = (int)Holder_methods;
  holder->unknown_5c = 0;
  holder->unknown_54 = (int)Vec3List_methods;
  items = holder->items_2;
  if (items != 0) {
    items = FREE(items);
    holder->items_2 = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)holder);
  }
  return items;
}

List21 *ModelList_Create(List21 *list) {
  if (list == NULL) {
    list = (List21 *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)IntList_methods2;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  list->unknown_4 = (int)MALLOC(0);
  list->unknown_8 = 0;
  return list;
}

int ModelList_Destroy(List6 *list, int free_memory) {
  int result;

  list->methods = (int)IntList_methods2;
  result = list->result;
  if (result != 0) {
    FREE(result);
    list->result = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return result;
}

int PointerArray_Destroy(List11 *list, int free_memory) {
  int result;

  list->methods = (int)List11_methods;
  result = list->result;
  if (result != 0) {
    FREE(result);
    list->result = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return result;
}

int PointerArray_Destroy2(Array4 *array, int free_self) {
  int result;

  array->methods = (int)Array4_methods;
  result = array->result;
  if (result != 0) {
    FREE(result);
    array->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    return operator_delete((int)array);
  }
  return result;
}

StringArray *StringArray_Create(StringArray *array) {
  if (array == NULL) {
    array = (StringArray *)operator_new(20);
    if (array == NULL) {
      array = NULL;
      return array;
    }
  }
  array->unknown_0 = (int)StringArray_methods;
  array->unknown_10 = 16;
  array->unknown_c = 0;
  array->unknown_4 = (int)MALLOC(0);
  array->unknown_8 = 0;
  return array;
}

int StringArray_Destroy(OpaqueMeshes *array, int free_self) {
  int result;

  array->methods = (int)StringArray_methods;
  result = array->result;
  if (result != 0) {
    FREE(result);
    array->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    return operator_delete((int)array);
  }
  return result;
}

TrackArray *TrackList_Create(TrackArray *list) {
  if (list == NULL) {
    list = (TrackArray *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)TrackList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

void TrackList_Append(TrackList *list, AnimationTrack *track) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = list->count + 1;
  if (*(unsigned int *)&list->capacity < new_count) {
    new_capacity = list->capacity + list->grow_by;
    list->capacity = new_capacity;
    if (new_capacity < new_count) {
      list->capacity = new_count;
    }
    list->items = REALLOC(list->items, list->capacity * 4);
  }
  index = list->count;
  list->count = index + 1;
  list->items[index] = track;
}

int Array_Destroy(SmallFont *array, int should_free) {
  if (array->unknown_4 != 0) {
    operator_delete_array(array->unknown_4);
  }
  array->unknown_4 = 0;
  if (should_free != 0) {
    return operator_delete((int)array);
  }
  return 0;
}

int CharArray_Reserve(ByteArray *array, int capacity, signed char *fill) {
  DataBuffer *new_data;
  int i;
  DataBuffer *old_data;
  int used;
  int j;

  if (capacity >= 0) {
    if (array->capacity >= capacity) {
      return 1;
    }
    if ((unsigned int)capacity <= 0x7fffffff) {
      new_data = MALLOC(capacity);
      if (new_data != NULL) {
        for (i = 0; array->count > i; i++) {
          old_data = array->data;
          *(signed char *)((int)new_data + i) = *(signed char *)((int)old_data + i);
        }
        used = array->count;
        for (j = 0; capacity - array->count > j; j++) {
          *(signed char *)(used + (int)new_data + j) = *fill;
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
      new_data = MALLOC(capacity * 4);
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

int IdList_Remove(Array *list, Quad *id) {
  unsigned int count;
  unsigned int index;
  unsigned int next;
  Slot2 *slot;
  short value;

  count = list->index;
  index = 0;
  while (count > index) {
    if (*(short *)(list->count + index * 2) != (int)id) {
      index++;
      continue;
    }
  found:;
    if (index == -1) {
      return 0;
    }
    next = index + 1;
    while (*(unsigned int *)&list->index > next) {
      slot = (Slot2 *)(list->count + next * 2);
      value = slot->value;
      next++;
      AT(short, slot, -2) = value;
    }
    list->index--;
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
      new_data = MALLOC(capacity * 16);
      if (new_data != NULL) {
        for (i = 0; list->count > i; i++) {
          IntArray_Assign(&new_data[i], &list->data[i]);
        }
        used = list->count;
        for (j = 0; capacity - list->count > j; j++) {
          IntArray_Assign((IntArray *)((int)new_data + used * 16 + j * 16), fill);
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

int KeyList_Destroy(List3 *list, int should_free) {
  int data;

  list->methods = (int)KeyList_methods;
  data = list->data;
  if (data != 0) {
    FREE(data);
    list->data = 0;
    data = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return data;
}

LabelArray *LabelList_Create(LabelArray *list) {
  if (list == NULL) {
    list = (LabelArray *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->methods = (int)LabelList_methods;
  list->grow_by = 16;
  list->capacity = 0;
  list->items = (int)MALLOC(0);
  list->count = 0;
  return list;
}

Owner *ListOwner_Create(Owner *owner) {
  if (owner == NULL) {
    owner = (Owner *)operator_new(60);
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

int NameTable_FindValue(Table *table, String *name) {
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
  count = table->count;
  for (i = 0; i < count; i++) {
    entry = (ComparedEntry *)&table->unknown_8[i];
    String_CopyConstruct((String *)&entry_name, &entry->unknown_0->unknown_8);
    compared_entry = (ComparedEntry *)&table->unknown_8[i];
    if (String_Equals(&compared_entry->unknown_0->unknown_8, (String *)&wanted) != 0) {
      found_entry = (ComparedEntry *)&table->unknown_8[i];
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

int ObjectList_Destroy(List16 *list, int free_memory) {
  int items;

  list->methods = (int)TrackList_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return items;
}

void PairList_Append(StateMachine *list, int key, StateMachine *value) {
  *(int *)((int)list + list->unknown_b4 * 8 + 20) = key;
  *(int *)((int)list + list->unknown_b4 * 8 + 24) = (int)value;
  list->unknown_b4++;
}

List19 *PointList_Create(List19 *list) {
  if (list == NULL) {
    list = (List19 *)operator_new(20);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->unknown_0 = (int)Vec3List_methods;
  list->unknown_10 = 16;
  list->unknown_c = 0;
  list->unknown_4 = (int)MALLOC(0);
  list->unknown_8 = 0;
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
    list->items = REALLOC(list->items, list->capacity * 4);
  }
  index = list->count;
  list->count = index + 1;
  list->items[index] = sector;
}

void ShortArray_Append(Array *array, int value) {
  unsigned int new_count;
  unsigned int new_capacity;
  int index;

  new_count = array->index + 1;
  if (*(unsigned int *)&array->new_capacity < new_count) {
    new_capacity = array->new_capacity + array->unknown_10;
    array->new_capacity = new_capacity;
    if (new_capacity < new_count) {
      array->new_capacity = new_count;
    }
    array->count = (int)REALLOC(array->count, array->new_capacity * 2);
  }
  index = array->index;
  array->index = index + 1;
  *(short *)(array->count + index * 2) = value;
}

int StringList_Destroy(Array5 *array, int free_self) {
  int result;

  array->methods = (int)Array5_methods;
  result = array->result;
  if (result != 0) {
    FREE(result);
    array->result = 0;
    result = 0;
  }
  if (free_self != 0) {
    return operator_delete((int)array);
  }
  return result;
}

void TextureCache_Append(TextureCache *list, Item4 *item, int unused, int unused_too) {
  unsigned int needed_count;
  unsigned int new_capacity;
  int index;

  needed_count = list->index + 1;
  if (*(unsigned int *)&list->new_capacity < needed_count) {
    new_capacity = list->new_capacity + list->unknown_10;
    list->new_capacity = new_capacity;
    if (new_capacity < needed_count) {
      list->new_capacity = needed_count;
    }
    list->item = REALLOC(list->item, list->new_capacity * 4);
  }
  index = list->index;
  list->index = index + 1;
  list->item[index] = item;
}

int TriggerActionList_Destroy(TriggerActionList *list, int should_free) {
  int items;

  list->methods = (int)TriggerActionList_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int TriggerTargetList_Destroy(List12 *list, int should_free) {
  int data;

  list->methods = (int)TriggerTargetList_methods;
  data = list->data;
  if (data != 0) {
    FREE(data);
    list->data = 0;
    data = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return data;
}

int ValueList_Destroy(List9 *list, int free_memory) {
  int items;

  list->methods = (int)PackedChannel_array_methods;
  items = list->items;
  if (items != 0) {
    FREE(items);
    list->items = 0;
    items = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)list);
  }
  return items;
}

int VentList_Destroy(List17 *list, int should_free) {
  int data;

  list->methods = (int)VentList_methods;
  data = list->data;
  if (data != 0) {
    FREE(data);
    list->data = 0;
    data = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)list);
  }
  return data;
}
