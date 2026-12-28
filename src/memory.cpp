// Memory allocation.

#include "bioshock.h"

MemoryTracker::MemoryTracker(int owner) {
  int i;
  Entries2 *entries;

  growth = 100;
  entry_count = 0;
  this->owner = (Owner8 *)owner;
  this->entries = (Entries2 *)MALLOC(27200);
  for (i = 0; (unsigned int)growth > (unsigned int)i; i = (unsigned int)i + 1) {
    entries = this->entries;
    entries[(unsigned int)i].is_freed = 1;
  }
  capacity = growth;
}

void MemoryTracker::AddAllocation(int size, int address, char *path, int line) {
  unsigned int i;
  Entries2 *entries;
  unsigned int entry_count;
  unsigned int j;

  if (*(unsigned int *)&this->entry_count >= *(unsigned int *)&capacity) {
    this->entries = (Entries2 *)REALLOC(this->entries, 272 * (capacity + growth));
    for (i = capacity; (unsigned int)(capacity + growth) > i; i++) {
      entries = this->entries;
      entries[i].is_freed = 1;
    }
    capacity += growth;
  }
  entry_count = this->entry_count;
  for (j = 0; entry_count > j && this->entries[j].is_freed != 1; j++) {
  }
  if (entry_count == j) {
    this->entry_count = entry_count + 1;
  }
  SetAllocation(size, address, path, line, j);
}

MemoryTracker *MemoryTracker_FindAllocations(MemoryTracker *tracker, int address, int *matches, int *match_count) {
  int capacity;
  unsigned int index;
  int is_found;
  MemoryTracker *result;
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
        result = (MemoryTracker *)1;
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
  return (MemoryTracker *)1;
}

// Marks memory as freed and reports it if it was freed before.
void MemoryTracker::RecordFree(int address, int file_name, int line) {
  int matches[256];
  int match_count;
  char message[200];
  int reported_count;
  int i;
  unsigned int j;
  Entries2 *entry;
  int last_index;

  match_count = 256;
  if (MemoryTracker_FindAllocations(this, address, matches, &match_count) == NULL) {
    SPRINTF(message, "\nDouble Free %x :: %s - %d ", address, file_name, line);
    owner->log->Print(message, 0);
    reported_count = match_count;
    for (i = 0; i < reported_count; i++) {
    }
  }
  for (j = 0; *(unsigned int *)&entry_count > j; j++) {
    entry = &entries[j];
    if (entry->address == address) {
      entry->is_freed = 1;
      last_index = entry_count - 1;
      if (last_index == j) {
        entry_count = last_index;
      }
    }
  }
}

void MemoryTracker::SetAllocation(int size, int address, char *path, int line, int index) {
  char file_name[256];

  entries[index].size = size;
  entries[index].address = address;
  entries[index].line = line;
  entries[index].is_freed = 0;
  STRCPY(file_name, path);
  Path_StripDirectory(file_name);
  STRCPY(entries[index].file_name, file_name);
}

#ifndef PC
void operator delete(void *block) {
  FREE(block);
  return;
}

void operator delete[](void *memory) {
  operator delete(memory);
  return;
}

void *operator new(unsigned int size) {
  if (size == 0) {
    size = 1;
  }
  return MALLOC(size);
}

void *operator new[](unsigned int size) { return operator new(size); }
#endif

int MemoryTracker::ReportLeaks() {
  char text[100];
  int result;
  unsigned int i;
  Block *block;

  result = 0;
  for (i = 0; *(unsigned int *)&entry_count > i; i++) {
    if (((Block *)entries)[i].unknown_10c == 0) {
      block = &((Block *)entries)[i];
      SPRINTF(text, "%x %d , %s \n", block->block_type, block->is_final_block, block->distance_tree);
      ((Block103 *)owner)->log->Print(text, 0);
      DBGPRINTF(text);
    }
  }
  return result;
}

int MemoryTracker::TallyByKind(Vec3 *totals) {
  unsigned int i;
  Block *block;

  totals->y = 0;
  totals->z = 0;
  totals->x = 0;
  for (i = 0; *(unsigned int *)&entry_count > i; i++) {
    block = (Block *)&entries[i];
    if (block->unknown_10c == 0) {
      if (STRCMP(block->distance_tree, "igmodel.cpp") == 0 || STRCMP(entries[i].file_name, "igmesh.cpp") == 0) {
        totals->z = entries[i].size + totals->z;
      } else if (STRCMP(entries[i].file_name, "igtexture.cpp") == 0 || STRCMP(entries[i].file_name, "tga.cpp") == 0 ||
                 STRCMP(entries[i].file_name, "png.cpp") == 0) {
        totals->x = entries[i].size + totals->x;
      } else if (STRCMP(entries[i].file_name, "igvertexanimationcontroller.cpp") == 0 ||
                 STRCMP(entries[i].file_name, "igboneanimationcontroller.cpp") == 0) {
        totals->y = entries[i].size + totals->y;
      }
    }
  }
  return 1;
}

void ResourceManager::Release() {
  int i;
  int item;
  FileManager *owner;

  if (archives != NULL) {
    for (i = 0; archive_count > i; i++) {
      item = *(int *)((int)archives + i * 20);
      if (item != 0) {
        owner = files;
        owner->Close((File *)item);
      }
    }
    Array_Delete((int)archives, 20, (int)SlotGroup_Destroy, 0);
    archives = NULL;
  }
}

void ResourceManager::Destroy(int free_self) {
  int result;

  Release();
  String_Destroy(&folder, 0);
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

SmallRecord *SmallRecord_Create(SmallRecord *record) {
  int *link;

  if (record == NULL) {
    record = (SmallRecord *)operator new(28);
    if (record == NULL) {
      return record;
    }
  }
  link = (int *)&record->link;
  *link = 0;
  return record;
}

SmallRecord *SmallRecord_Construct(SmallRecord *record) {
  int *link;

  if (record == NULL) {
    record = (SmallRecord *)operator new(28);
    if (record == NULL) {
      return record;
    }
  }
  link = (int *)&record->link;
  *link = 0;
  return record;
}

void ListHolder::Destroy(int free_memory) {
  int items;
  int result;

  items = this->items;
  result = FREE(items);
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Buffer::Destroy(int free_memory) {
  BrewHelpers *helpers;

  if (length_2 != 0) {
    helpers = (BrewHelpers *)GET_HELPER();
    helpers->free(length_2);
  }
  length_2 = 0;
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

int Bytes_Delete(int memory, int free_memory) {
  if (free_memory == 0) {
    return memory;
  }
  operator delete((void *)memory);
}

SoundPromptScreen::SoundPromptScreen() { unknown_4 = 1; }

HeapArray::~HeapArray() {
  int data;

  data = (int)palette;
  if (data != 0) {
    operator delete[]((void *)data);
  }
}

IntCell::IntCell() { *(int *)this = 0; }

Pointer *Pointer_Create(Pointer *pointer, int *unused) {
  if (pointer == NULL) {
    pointer = (Pointer *)operator new(4);
    if (pointer == NULL) {
      return pointer;
    }
  }
  pointer->low = 0;
  return pointer;
}

RecordTable::RecordTable() { Array_Construct((int)&offset_4, (int)this + 620, 28, (int)TableRecord_Create); }

void SlotArrays_Destroy(Arrays *arrays, int free_self) {
  int result;

  if (arrays->unknown_1c != 0) {
    operator delete[]((void *)arrays->unknown_1c);
  }
  result = arrays->result;
  if (result != 0) {
    operator delete[]((void *)result);
  }
  if (free_self != 0) {
    operator delete((void *)(int)arrays);
    return;
  }
  return;
}

void SlotGroup_Destroy(Group *group, int free_self) {
  int result;

  if (group->entries != NULL) {
    Array_Delete((int)group->entries, 40, (int)SlotArrays_Destroy, 0);
  }
  String_Destroy(&group->unknown_10, 0);
  if (free_self != 0) {
    operator delete((void *)(int)group);
    return;
  }
  return;
}

SmallEntry::SmallEntry() {
  int *link;

  link = &range;
  *link = 0;
}

void TriggerSounds::Destroy(int should_free) {
  if (should_free == 0) {
    return;
  }
  operator delete((void *)(int)this);
  return;
}
