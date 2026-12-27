// Memory allocation.

#include "bioshock.h"

Tracker *MemoryTracker_Create(Tracker *tracker, int owner) {
  int i;
  Entries2 *entries;

  if (tracker == NULL) {
    tracker = (Tracker *)operator_new(20);
    if (tracker == NULL) {
      tracker = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    tracker->growth = 100;
    tracker->entry_count = 0;
    tracker->owner = (Owner8 *)owner;
    tracker->entries = MALLOC(27200);
    for (i = 0; (unsigned int)tracker->growth > (unsigned int)i; i = (unsigned int)i + 1) {
      entries = tracker->entries;
      entries[(unsigned int)i].is_freed = 1;
    }
    tracker->capacity = tracker->growth;
  }
  return tracker;
}

void MemoryTracker_AddAllocation(Tracker *tracker, int size, int address, char *path, int line) {
  unsigned int i;
  Entries2 *entries;
  unsigned int entry_count;
  unsigned int j;

  if (*(unsigned int *)&tracker->entry_count >= *(unsigned int *)&tracker->capacity) {
    tracker->entries = REALLOC(tracker->entries, 272 * (tracker->capacity + tracker->growth));
    for (i = tracker->capacity; (unsigned int)(tracker->capacity + tracker->growth) > i; i++) {
      entries = tracker->entries;
      entries[i].is_freed = 1;
    }
    tracker->capacity += tracker->growth;
  }
  entry_count = tracker->entry_count;
  for (j = 0; entry_count > j && tracker->entries[j].is_freed != 1; j++) {
  }
  if (entry_count == j) {
    tracker->entry_count = entry_count + 1;
  }
  MemoryTracker_SetAllocation(tracker, size, address, path, line, j);
}

Tracker *MemoryTracker_FindAllocations(Tracker *tracker, int address, int *matches, int *match_count) {
  int capacity;
  unsigned int index;
  int is_found;
  Tracker *result;
  Entries2 *entry;
  int is_freed;
  int found_count;

  capacity = *match_count;
  *match_count = 0;
  if (capacity != 0) {
    capacity = 1;
  }
  index = 0;
  is_found = 0;
  result = NULL;
  for (; *(unsigned int *)&tracker->entry_count > index; index++) {
    entry = &tracker->entries[index];
    if (entry->address == address) {
      is_freed = entry->is_freed;
      is_found = 1;
      if (is_freed == 0) {
        found_count = *match_count;
        result = (Tracker *)1;
        if (found_count < capacity) {
          *match_count = found_count + 1;
          matches[found_count] = index;
        }
      }
    }
  }
  if (is_found != 0) {
    tracker = result;
    return tracker;
  }
  return (Tracker *)1;
}

// Marks memory as freed and reports it if it was freed before.
void MemoryTracker_RecordFree(Tracker *tracker, int address, int file_name, int line) {
  int matches[256];
  int match_count;
  char message[200];
  int reported_count;
  int i;
  unsigned int j;
  Entries2 *entry;
  int last_index;

  match_count = 256;
  if (MemoryTracker_FindAllocations(tracker, address, matches, &match_count) == NULL) {
    SPRINTF(message, "\nDouble Free %x :: %s - %d ", address, file_name, line);
    Log_Print(tracker->owner->log, message, 0);
    reported_count = match_count;
    for (i = 0; i < reported_count; i++) {
    }
  }
  for (j = 0; *(unsigned int *)&tracker->entry_count > j; j++) {
    entry = &tracker->entries[j];
    if (entry->address == address) {
      entry->is_freed = 1;
      last_index = tracker->entry_count - 1;
      if (last_index == j) {
        tracker->entry_count = last_index;
      }
    }
  }
}

void MemoryTracker_SetAllocation(Tracker *tracker, int size, int address, char *path, int line, int index) {
  char file_name[256];

  tracker->entries[index].size = size;
  tracker->entries[index].address = address;
  tracker->entries[index].line = line;
  tracker->entries[index].is_freed = 0;
  STRCPY(file_name, path);
  Path_StripDirectory(file_name);
  STRCPY(tracker->entries[index].file_name, file_name);
}

int operator_delete(int block) { return FREE(block); }

int operator_delete_array(int memory) { return operator_delete(memory); }

BoundingBox *operator_new(int size) {
  if (size == 0) {
    size = 1;
  }
  return MALLOC(size);
}

BoundingBox *operator_new_array(int size) { return operator_new(size); }

int Memory_ReportLeaks(MemoryTracker *tracker) {
  char text[100];
  int result;
  unsigned int i;
  Block *block;

  result = 0;
  for (i = 0; tracker->unknown_8 > i; i++) {
    if (tracker->unknown_4[i].unknown_10c == 0) {
      block = &tracker->unknown_4[i];
      SPRINTF(text, "%x %d , %s \n", block->block_type, block->is_final_block, block->distance_tree);
      Log_Print(tracker->unknown_0->log, text, 0);
      DBGPRINTF(text);
    }
  }
  return result;
}

int Memory_TallyByKind(Tracker *tracker, Vec3 *totals) {
  unsigned int i;
  Block *block;

  totals->y = 0;
  totals->z = 0;
  totals->x = 0;
  for (i = 0; *(unsigned int *)&tracker->entry_count > i; i++) {
    block = (Block *)&tracker->entries[i];
    if (block->unknown_10c == 0) {
      if (STRCMP(block->distance_tree, "igmodel.cpp") == 0 ||
          STRCMP(tracker->entries[i].file_name, "igmesh.cpp") == 0) {
        totals->z = tracker->entries[i].size + totals->z;
      } else if (STRCMP(tracker->entries[i].file_name, "igtexture.cpp") == 0 ||
                 STRCMP(tracker->entries[i].file_name, "tga.cpp") == 0 ||
                 STRCMP(tracker->entries[i].file_name, "png.cpp") == 0) {
        totals->x = tracker->entries[i].size + totals->x;
      } else if (STRCMP(tracker->entries[i].file_name, "igvertexanimationcontroller.cpp") == 0 ||
                 STRCMP(tracker->entries[i].file_name, "igboneanimationcontroller.cpp") == 0) {
        totals->y = tracker->entries[i].size + totals->y;
      }
    }
  }
  return 1;
}

void SlotTable_Release(SlotTable *table) {
  int i;
  int item;
  Owner *owner;
  MethodOffsets *methods;
  int release_offset;

  if (table->entries != NULL) {
    for (i = 0; table->unknown_18 > i; i++) {
      item = *(int *)((int)table->entries + i * 20);
      if (item != 0) {
        owner = table->owner;
        methods = owner->methods;
        release_offset = (int)methods->release_offset;
        ((Function)(release_offset + (int)methods))(owner, item);
      }
    }
    Array_Delete((int)table->entries, 20, (int)SlotGroup_Destroy, 0);
    table->entries = NULL;
  }
}

int SlotTable_Destroy(SlotTable *table, int free_self) {
  int result;

  SlotTable_Release(table);
  result = String_Destroy(&table->unknown_c, 0);
  if (free_self != 0) {
    return operator_delete((int)table);
  }
  return result;
}

BoundingBox *SmallRecord_Create(BoundingBox *record) {
  int *link;

  if (record == NULL) {
    record = operator_new(28);
    if (record == NULL) {
      return record;
    }
  }
  link = (int *)&record->link;
  *link = 0;
  return record;
}

BoundingBox *SmallRecord_Construct(BoundingBox *record) {
  int *link;

  if (record == NULL) {
    record = operator_new(28);
    if (record == NULL) {
      return record;
    }
  }
  link = (int *)&record->link;
  *link = 0;
  return record;
}

int ArrayHolder_Destroy(Holder *holder, int free_memory) {
  int items;
  int result;

  items = holder->items;
  result = FREE(items);
  if (free_memory != 0) {
    return operator_delete((int)holder);
  }
  return result;
}

int Buffer_Destroy(Buffer *buffer, int free_memory) {
  BrewHelpers *helpers;

  if (buffer->length_2 != 0) {
    helpers = GET_HELPER();
    helpers->free(buffer->length_2);
  }
  buffer->length_2 = 0;
  if (free_memory != 0) {
    return operator_delete((int)buffer);
  }
  return 0;
}

int Bytes_Delete(int memory, int free_memory) {
  if (free_memory == 0) {
    return memory;
  }
  return operator_delete(memory);
}

Object *Flag_Create(Object *object) {
  if (object == NULL) {
    object = (Object *)operator_new(12);
    if (object == NULL) {
      return object;
    }
  }
  object->methods = (int)Object_methods;
  object->unknown_4 = 1;
  return object;
}

int HeapArray_Destroy(Array *array, int free_memory) {
  int data;

  data = array->count;
  if (data != 0) {
    data = operator_delete_array(data);
  }
  if (free_memory != 0) {
    return operator_delete((int)array);
  }
  return data;
}

void IntCell_Create(int *cell) {
  if (cell == NULL) {
    cell = (int *)operator_new(4);
  }
  if (cell != NULL) {
    *cell = 0;
  }
}

BoundingBox *Pointer_Create(BoundingBox *pointer, int *unused) {
  if (pointer == NULL) {
    pointer = operator_new(4);
    if (pointer == NULL) {
      return pointer;
    }
  }
  pointer->low = 0;
  return pointer;
}

BoundingBox *RecordTable_Create(BoundingBox *table) {
  if (table == NULL) {
    table = operator_new(648);
    if (table == NULL) {
      table = NULL;
      return table;
    }
  }
  Array_Construct((int)&table->offset_4, (int)table + 620, 28, (int)TableRecord_Create);
  return table;
}

int SlotArrays_Destroy(Arrays *arrays, int free_self) {
  int result;

  if (arrays->unknown_1c != 0) {
    operator_delete_array(arrays->unknown_1c);
  }
  result = arrays->result;
  if (result != 0) {
    result = operator_delete_array(result);
  }
  if (free_self != 0) {
    return operator_delete((int)arrays);
  }
  return result;
}

int SlotGroup_Destroy(Group *group, int free_self) {
  int result;

  if (group->entries != NULL) {
    Array_Delete((int)group->entries, 40, (int)SlotArrays_Destroy, 0);
  }
  result = String_Destroy(&group->unknown_10, 0);
  if (free_self != 0) {
    return operator_delete((int)group);
  }
  return result;
}

BoundingBox *SmallEntry_Create(BoundingBox *entry) {
  int *link;

  if (entry == NULL) {
    entry = operator_new(28);
    if (entry == NULL) {
      return entry;
    }
  }
  link = &entry->range;
  *link = 0;
  return entry;
}

BoundingBox *SmallObject_Destroy(BoundingBox *object, int should_free) {
  if (should_free == 0) {
    return object;
  }
  return (BoundingBox *)operator_delete((int)object);
}
