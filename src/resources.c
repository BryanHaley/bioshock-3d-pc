// Finds files inside the game's archives and reads numbers from them.

#include "bioshock.h"

ResourceManager *ResourceManager_Create(ResourceManager *resources, Engine *engine) {
  Engine *owner;
  String *path;
  int length;
  int old_text;

  if (resources == NULL) {
    resources = (ResourceManager *)operator_new(152);
    if (resources == NULL) {
      resources = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    resources->engine = engine;
    resources->folder.data = NULL;
    owner = resources->engine;
    path = &resources->folder;
    resources->files = owner->files;
    resources->log = owner->log;
    length = (int)String_TextLength(path, (char *)resource_folder);
    if (path->data == NULL || (unsigned int)String_Capacity(path) < (unsigned int)length) {
      old_text = (int)path->data;
      FREE(old_text);
      if (String_Allocate(path, length) == NULL) {
        goto path_copied;
      }
    }
    *(int *)path->data = length;
    String_CopyChars(path, (char *)resource_folder);
  path_copied:;
    if (!1) {
      operator_delete_array((int)resource_folder);
    }
    resources->archive_count = 0;
    resources->archives = NULL;
  }
  return resources;
}

int ResourceManager_AddArchive(ResourceManager *resources, String *name) {
  int path;
  ResourceArchive *archives;
  int index;
  int slot;
  int count;
  int finished_path;

  String_CopyConstruct((String *)&path, name);
  archives = resources->archives;
  slot = 255;
  if (archives != NULL) {
    index = 0;
    do {
      if (archives[index].file == 0) {
        slot = index & 255;
        if (ResourceManager_ReadArchive(resources, (String *)&path, &archives[index]) != 0) {
          count = resources->archive_count;
          resources->archive_count = count + 1;
        }
        break;
      }
      index++;
      slot = 255;
    } while (index < 16);
  }
  finished_path = path;
  FREE(finished_path);
  return slot;
}

void ResourceManager_CloseArchive(ResourceManager *resources, BoundingBox *name) {
  int path;
  int index;
  NameBuffer *text;
  TrackEntries *entries;
  int finished_path;

  String_CopyConstruct((String *)&path, (String *)name);
  if (resources->archives != NULL) {
    index = 0;
    do {
      if (resources->archives[index].file != 0) {
        text = (NameBuffer *)String_CStr((String *)&path);
        if (STRCMP(String_CStr(&resources->archives[index].name), text) == 0) {
          VCALL(resources->files, FILE_CLOSE)(resources->files, resources->archives[index].file);
          resources->archives[index].file = 0;
          entries = resources->archives[index].entries;
          if (entries == NULL) {
            break;
          }
          Array_Delete((int)entries, 40, (int)SlotArrays_Destroy, 0);
          resources->archives[index].entries = NULL;
          resources->archive_count--;
          break;
        }
      }
      index++;
    } while (index < 16);
  }
  finished_path = path;
  FREE(finished_path);
}

int ResourceManager_FindIdByName(ResourceManager *resources, NameBuffer *name) {
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int index;

  for (i = 0; resources->archive_count > i; i++) {
    archive = &resources->archives[i];
    entries = archive->entries;
    entry_count = archive->entry_count;
    index = 0;
    while (index < entry_count) {
      if (STRCMP(name, *(int *)((int)entries + index * 40 + 28)) != 0) {
        index++;
        continue;
      }
      return *(int *)((int)entries + index * 40);
    }
  }
  return -1;
}

AnyData *ResourceManager_GetLengthById(ResourceManager *resources, AnyData *id) {
  int archive_count;
  int i;
  TrackEntries **archive_entries;
  TrackEntries *entries;
  int entry_count;
  int index;

  archive_count = resources->archive_count;
  for (i = 0; archive_count > i; i++) {
    archive_entries = &resources->archives[i].entries;
    entries = *archive_entries;
    entry_count = (int)archive_entries[1];
    index = 0;
    while (index < entry_count) {
      if (*(int *)((int)entries + index * 40) != (int)id) {
        index++;
        continue;
      }
      return (AnyData *)*(int *)((int)entries + index * 40 + 20);
    }
  }
  return NULL;
}

AnyData *ResourceManager_GetLengthByName(ResourceManager *resources, String *name) {
  int path;
  int i;
  int missing_path;
  AnyData *length;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int j;
  char **entry_name;
  NameBuffer *path_length;
  int found_path;

  String_CopyConstruct((String *)&path, name);
  for (i = 0; resources->archive_count > i; i++) {
    archive = &resources->archives[i];
    entries = archive->entries;
    entry_count = archive->entry_count;
    for (j = 0; j < entry_count; j++) {
      entry_name = (char **)((int)entries + j * 40 + 28);
      if (String_CStr((String *)&path) != 0) {
        path_length = (NameBuffer *)String_GetLength((String *)&path);
        if (path_length == String_TextLength((String *)&path, *entry_name) && STRCMP(path + 8, *entry_name) == 0) {
          length = (AnyData *)*(int *)((int)entries + j * 40 + 20);
          found_path = path;
          FREE(found_path);
          return length;
        }
      }
    }
  }
  missing_path = path;
  length = NULL;
  FREE(missing_path);
  return length;
}

int ResourceManager_IsArchiveOpen(ResourceManager *resources, BoundingBox *name) {
  int path;
  int index;
  String *archive_name;
  NameBuffer *length;
  int finished_path;
  int is_found;
  Function free_text;

  String_CopyConstruct((String *)&path, (String *)name);
  is_found = 0;
  if (resources->archives != NULL) {
    index = 0;
    do {
      if (resources->archives[index].file != 0) {
        archive_name = &resources->archives[index].name;
        if (String_CStr(archive_name) != 0) {
          length = (NameBuffer *)String_GetLength(archive_name);
          if ((int)length == String_GetTextLength(archive_name, (String *)&path) &&
              STRCMP(&archive_name->data[8], path + 8) == 0) {
            is_found = 1;
            break;
          }
        }
      }
      index++;
      is_found = 0;
    } while (index < 16);
  }
  finished_path = path;
  free_text = GET_HELPER()->free;
  if (is_found != 0) {
    is_found = 1;
  }
  free_text(finished_path);
  return is_found;
}

char *ResourceManager_Load(ResourceManager *resources, NameBuffer *name, SizeOut *size_out) {
  int header[1];
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int file;
  int index;
  AnyData *offset;
  ResourceEntry *entry;
  AnyData *packed_size;
  AnyData *size;
  NameBuffer *packed;
  char *unpacked;
  char *data;
  AnyData *loaded_size;

  for (i = 0; resources->archive_count > i; i++) {
    archive = &resources->archives[i];
    entries = archive->entries;
    entry_count = archive->entry_count;
    file = resources->archives[i].file;
    index = 0;
    for (;;) {
      offset = NULL;
      if (index >= entry_count) {
        break;
      }
      if (STRCMP(name, *(int *)((int)entries + index * 40 + 28)) != 0) {
        index++;
        continue;
      }
      offset = (AnyData *)*(int *)((int)entries + index * 40 + 12);
      break;
    }
    if (index != entry_count) {
      entry = (ResourceEntry *)((int)entries + index * 40);
      if (entry->is_loaded == 0) {
        VCALL(resources->files, FILE_SEEK)(resources->files, file, 0, offset);
        VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, header, 2);
        ReadLittleEndian16((Bytes *)header);
        VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, header, 4);
        entry->packed_size = ReadLittleEndian32((Bytes *)header);
        VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, header, 2);
        entry->rotation_keys = ReadLittleEndian16((Bytes *)header);
        packed_size = entry->packed_size;
        size = entry->size;
        if (AT(unsigned char, entry, 24) != 0) {
          packed = (NameBuffer *)operator_new_array((int)packed_size);
          VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, packed, entry->packed_size);
          unpacked = (char *)operator_new_array((int)entry->size);
          entry->data = unpacked;
          Decompress((int)packed, unpacked, packed_size, (int)size);
          operator_delete_array((int)packed);
        mark_loaded:;
          entry->is_loaded = 1;
          if (size_out != NULL) {
            loaded_size = entry->size;
            size_out->size = loaded_size;
          }
        } else {
          data = (char *)operator_new_array((int)packed_size);
          entry->data = data;
          VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, data, entry->packed_size);
          goto mark_loaded;
        }
      }
      return entry->data;
    }
  }
  resources->has_missing_file = 1;
  STRCPY(resources->missing_file_name, name);
  return NULL;
}

char *ResourceManager_LoadById(ResourceManager *resources, AnyData *id, SizeOut *size_out) {
  int header[1];
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int file;
  int index;
  AnyData *offset;
  ResourceEntry *entry;
  AnyData *packed_size;
  AnyData *size;
  NameBuffer *packed;
  char *unpacked;
  char *data;
  char *result;

  for (i = 0; resources->archive_count > i; i++) {
    archive = &resources->archives[i];
    entries = archive->entries;
    entry_count = archive->entry_count;
    file = resources->archives[i].file;
    index = 0;
    for (;;) {
      offset = NULL;
      if (index >= entry_count) {
        break;
      }
      if (*(int *)((int)entries + index * 40) != (int)id) {
        index++;
        continue;
      }
      offset = (AnyData *)*(int *)((int)entries + index * 40 + 12);
      break;
    }
    if (index != entry_count) {
      entry = (ResourceEntry *)((int)entries + index * 40);
      if (entry->is_loaded == 0) {
        VCALL(resources->files, FILE_SEEK)(resources->files, file, 0, offset);
        VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, header, 2);
        ReadLittleEndian16((Bytes *)header);
        VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, header, 4);
        entry->packed_size = ReadLittleEndian32((Bytes *)header);
        VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, header, 2);
        entry->rotation_keys = ReadLittleEndian16((Bytes *)header);
        packed_size = entry->packed_size;
        size = entry->size;
        if (AT(unsigned char, entry, 24) != 0) {
          packed = (NameBuffer *)operator_new_array((int)packed_size);
          VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, packed, entry->packed_size);
          unpacked = (char *)operator_new_array((int)entry->size);
          entry->data = unpacked;
          Decompress((int)packed, unpacked, packed_size, (int)size);
          operator_delete_array((int)packed);
        mark_loaded:;
          if (size_out != NULL) {
            size_out->size = entry->size;
          }
          entry->is_loaded = 1;
        } else {
          data = (char *)operator_new_array((int)packed_size);
          entry->data = data;
          VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, data, entry->packed_size);
          goto mark_loaded;
        }
      }
      result = entry->data;
      return result;
    }
  }
  resources->has_missing_file = 1;
  result = NULL;
  return result;
}

// Opens the index of packed game files, or a single pack if there is no index.
int ResourceManager_OpenIndex(ResourceManager *resources, String *name) {
  int path;
  int magic[1];
  int index_file[68];
  char line[300];
  char *pack_path;
  char *text;
  int file;
  unsigned char second_letter;
  unsigned char third_letter;
  unsigned char fourth_letter;
  AnyData *size;
  char *data;
  int pack_count;
  int i;
  int result;
  int finished_path;
  AnyData *expected_size;
  int *files;
  int pack_file;
  char *finished_pack_path;
  int was_opened;
  char *finished_text;
  int opened_count;
  int single_path;

  String_CopyConstruct((String *)&path, name);
  file = VCALL(resources->files, FILE_OPEN)(resources->files, &path, 1);
  VCALL_VOID(resources->files, FILE_READ_BYTE)(resources->files, file, magic, 4);
  if (*(unsigned char *)magic == 73) {
    second_letter = AT(signed char, magic, 1);
    if (second_letter == 78) {
      third_letter = AT(signed char, magic, 2);
      if (third_letter == 68) {
        fourth_letter = AT(signed char, magic, 3);
        if (fourth_letter == 88) {
          if (resources->archives == NULL) {
            text = NULL;
            resources->archives = (ResourceArchive *)Array_New(16, 20, 1, (int)ResourceArchive_Create, (int)text);
          }
          VCALL_VOID(resources->files, FILE_SEEK)(resources->files, file, 0, 0);
          size = (AnyData *)VCALL(resources->files, FILE_GET_SIZE)(resources->files, file);
          data = (char *)operator_new_array((int)size);
          VCALL_VOID(resources->files, FILE_READ_BYTE)(resources->files, file, data, size);
          VCALL_VOID(resources->files, FILE_CLOSE)(resources->files, file);
          TextFile_Create((TextFile *)index_file);
          TextFile_OpenMemory((TextFile *)index_file, data, (int)size);
          TextFile_ReadLine((TextFile *)index_file, data, (int)size);
          pack_count = (int)TextFile_ReadInt((TextFile *)index_file);
          resources->archive_capacity = pack_count;
          resources->has_index = 1;
          if (resources->archives == NULL) {
            text = NULL;
            resources->archives =
                (ResourceArchive *)Array_New(pack_count, 20, 1, (int)ResourceArchive_Create, (int)text);
          }
          resources->archive_count = 0;
          for (i = 0; resources->archive_capacity > i; i++) {
            TextFile_ReadLine((TextFile *)index_file, line, 300);
            expected_size = TextFile_ReadInt((TextFile *)index_file);
            files = resources->files;
            text = line;
            String_CreateFromTextRef((String *)&pack_path, (ImageSource *)&text, NULL);
            pack_file = VCALL(files, FILE_OPEN)(files, &pack_path, 1);
            finished_pack_path = pack_path;
            ((void (*)())GET_HELPER()->free)(finished_pack_path);
            if (pack_file != 0 &&
                VCALL(resources->files, FILE_GET_SIZE)(resources->files, pack_file) == (int)expected_size) {
              pack_path = line;
              String_CreateFromTextRef((String *)&text, (ImageSource *)&pack_path, NULL);
              was_opened = ResourceManager_ReadArchive(resources, (String *)&text,
                                                       &resources->archives[resources->archive_count]);
              finished_text = text;
              ((void (*)())GET_HELPER()->free)(finished_text);
              if (was_opened != 0) {
                opened_count = resources->archive_count;
                resources->archive_count = opened_count + 1;
              }
            }
            VCALL_VOID(resources->files, FILE_CLOSE)(resources->files, pack_file);
          }
          if (data != NULL) {
            operator_delete_array((int)data);
          }
          result = 1;
          TextFile_Destroy((TextFile *)index_file, 0);
          finished_path = path;
          ((void (*)())GET_HELPER()->free)(finished_path);
        } else {
          goto single_pack;
        }
      } else {
        goto single_pack;
      }
    } else {
      goto single_pack;
    }
  } else {
  single_pack:;
    VCALL_VOID(resources->files, FILE_CLOSE)(resources->files, file);
    resources->has_index = 0;
    resources->archive_capacity = 1;
    if (resources->archives == NULL) {
      text = NULL;
      resources->archives = (ResourceArchive *)Array_New(1, 20, 1, (int)ResourceArchive_Create, (int)text);
    }
    resources->archive_count = 1;
    result = ResourceManager_ReadArchive(resources, (String *)&path, resources->archives);
    single_path = path;
    ((void (*)())GET_HELPER()->free)(single_path);
  }
  return result;
}

// Reads the list of files packed inside one data file.
int ResourceManager_ReadArchive(ResourceManager *resources, String *name, ResourceArchive *archive) {
  int path;
  int number[1];
  int full_path;
  int empty;
  String *folder;
  NameBuffer *folder_length;
  int finished_empty;
  int finished_full_path;
  int file;
  int finished_missing_path;
  int failed;
  int count;
  TrackEntries *entries;
  int i;
  int finished_path;
  int ok;
  ResourceEntry *entry;
  int name_length;
  char *name_buffer;

  String_CopyConstruct((String *)&path, name);
  folder = &resources->folder;
  empty = 0;
  folder_length = (NameBuffer *)String_GetTextLength((String *)&empty, folder);
  String_CreateConcat((String *)&full_path, folder, (int)folder_length, (String *)&path,
                      (NameBuffer *)String_GetTextLength((String *)&empty, (String *)&path));
  finished_empty = empty;
  FREE(finished_empty);
  String_Assign((BoundingBox *)&path, &full_path);
  finished_full_path = full_path;
  FREE(finished_full_path);
  file = VCALL(resources->files, FILE_OPEN)(resources->files, &path, 1);
  String_Assign((BoundingBox *)&archive->name, &path);
  if (file == 0) {
    finished_missing_path = path;
    failed = 0;
    FREE(finished_missing_path);
    return failed;
  }
  archive->file = file;
  VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 4);
  ReadLittleEndian32((Bytes *)number);
  VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 4);
  count = (int)ReadLittleEndian32((Bytes *)number);
  archive->entry_count = count;
  entries = (TrackEntries *)Array_New(count, 40, 1, (int)ResourceEntry_Create, 0);
  archive->entries = entries;
  for (i = 0; (unsigned int)archive->entry_count > (unsigned int)i; i = (unsigned int)i + 1) {
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 4);
    *(int *)((int)entries + (unsigned int)i * 40) = (int)ReadLittleEndian32((Bytes *)number);
    entry = (ResourceEntry *)((int)entries + (unsigned int)i * 40);
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, &entry->is_compressed, 1);
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 1);
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 4);
    entry->size = ReadLittleEndian32((Bytes *)number);
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 4);
    name_length = (int)ReadLittleEndian32((Bytes *)number);
    entry->name_length = name_length;
    name_buffer = (char *)operator_new_array(name_length + 1);
    entry->name = (char *)operator_new_array(entry->name_length + 1);
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, name_buffer, entry->name_length);
    name_buffer[entry->name_length] = 0;
    STRCPY(entry->name, name_buffer);
    operator_delete_array((int)name_buffer);
    VCALL(resources->files, FILE_READ_BYTE)(resources->files, file, number, 4);
    entry->offset = ReadLittleEndian32((Bytes *)number);
    entry->data = NULL;
    entry->is_loaded = 0;
  }
  finished_path = path;
  ok = 1;
  FREE(finished_path);
  return ok;
}

void ResourceManager_Unload(ResourceManager *resources, char *name) {
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int index;
  int found_index;
  char *data;
  ResourceEntry *entry;

  for (i = 0; resources->archive_count > i; i++) {
    archive = &resources->archives[i];
    entries = archive->entries;
    entry_count = archive->entry_count;
    if (entries != NULL) {
      index = 0;
      for (;;) {
        found_index = 0;
        if (index >= entry_count) {
          break;
        }
        if (STRCMP(name, *(int *)((int)entries + index * 40 + 28)) != 0) {
          index++;
          continue;
        }
        found_index = index;
        break;
      }
      if (index != entry_count) {
        data = (char *)*(int *)((int)entries + found_index * 40 + 32);
        if (data != NULL) {
          entry = (ResourceEntry *)((int)entries + found_index * 40);
          operator_delete((int)entry->data);
          entry->data = NULL;
          entry->is_loaded = 0;
          return;
        }
      }
    }
  }
}

void ResourceManager_UnloadById(ResourceManager *resources, AnyData *id) {
  int archive_count;
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int index;
  int found_index;
  char *data;
  ResourceEntry *entry;

  archive_count = resources->archive_count;
  for (i = 0; archive_count > i; i++) {
    archive = &resources->archives[i];
    entries = archive->entries;
    entry_count = archive->entry_count;
    if (entries != NULL) {
      index = 0;
      for (;;) {
        found_index = 0;
        if (index >= entry_count) {
          break;
        }
        if (*(int *)((int)entries + index * 40) != (int)id) {
          index++;
          continue;
        }
        found_index = index;
        break;
      }
      if (index != entry_count) {
        data = (char *)*(int *)((int)entries + found_index * 40 + 32);
        if (data != NULL) {
          entry = (ResourceEntry *)((int)entries + found_index * 40);
          operator_delete((int)entry->data);
          entry->data = NULL;
          entry->is_loaded = 0;
          return;
        }
      }
    }
  }
}

File *FileManager_CloseFile(FileManager *files, File *file) {
  MethodOffsets *methods;

  if (file != NULL) {
    methods = (MethodOffsets *)file->methods;
    return (File *)methods->effect_offset(file);
  }
  return file;
}

void FileManager_IgnorePath(int unused, int *path) {
  int name;
  int text;

  name = 0;
  String_CreateFromPrefix((PrefixString *)&name, path, 0);
  text = name;
  FREE(text);
}

int FileManager_OpenFile(FileManager *files, int *path, int mode) {
  int *name;
  int length;
  int path_data;
  int file;
  int *tested_chars;
  int *missing_chars;

  name = NULL;
  length = *path;
  if (length != 0) {
    length = *(int *)length;
  }
  if (String_Allocate((String *)&name, length) != NULL) {
    *name = length;
    path_data = *path;
    String_CopyChars((String *)&name, (char *)(path_data + 8));
  }
  if (((Function)AT(int, files->file_manager->methods, 28))(files->file_manager, String_CStr((String *)&name)) == 0) {
    file =
        ((Function)AT(int, files->file_manager->methods, 8))(files->file_manager, String_CStr((String *)&name), mode);
    tested_chars = name;
    FREE(tested_chars);
  } else {
    file =
        ((Function)AT(int, files->file_manager->methods, 8))(files->file_manager, String_CStr((String *)&name), mode);
    missing_chars = name;
    FREE(missing_chars);
  }
  return file;
}

void FileManager_RemoveFile(FileManager *files, int *path) {
  int name;
  int text;
  int old_text;

  name = 0;
  String_CreateFromPrefix((PrefixString *)&name, path, 0);
  if (name != 0) {
    text = name + 8;
  } else {
    text = 0;
  }
  ((Function)AT(int, files->file_manager->methods, 16))(files->file_manager, text);
  old_text = name;
  FREE(old_text);
}

int FileManager_Destroy(FileManager *files, int free_memory) {
  MethodOffsets *methods;

  files->methods = (int)FileManager_methods;
  if (files->file_manager != NULL) {
    methods = (MethodOffsets *)files->file_manager->methods;
    methods->effect_offset(files->file_manager);
  }
  files->methods = (int)text_divide_by_zero;
  if (free_memory != 0) {
    return operator_delete((int)files);
  }
  return (int)text_divide_by_zero;
}

Result *ResourceList_Find(List *list, String *name, int type, int variant) {
  int wanted_name;
  int entry_name;
  int count;
  int i;
  int name_data;
  Result *result;
  Slot6 *slot;
  Slot6 *name_slot;
  Slot6 *match_slot;
  unsigned char entry_variant;
  Slot6 *found_slot;
  int found_entry_name;
  int found_wanted_name;
  int old_entry_name;

  String_CopyConstruct((String *)&wanted_name, name);
  count = list->items.count;
  for (i = 0; i < count; i++) {
    slot = (Slot6 *)(list->items.items + i * 4);
    String_CopyConstruct((String *)&entry_name, &slot->result->result_tail);
    name_slot = (Slot6 *)(list->items.items + i * 4);
    if (String_Equals(&name_slot->result->result_tail, (String *)&wanted_name) != 0) {
      match_slot = (Slot6 *)(list->items.items + i * 4);
      if (match_slot->result->unknown_14 == type) {
        entry_variant = match_slot->result->unknown_10;
        if (entry_variant == variant) {
          found_slot = (Slot6 *)(list->items.items + i * 4);
          result = found_slot->result;
          found_entry_name = entry_name;
          FREE(found_entry_name);
          found_wanted_name = wanted_name;
          FREE(found_wanted_name);
          return result;
        }
      }
    }
    old_entry_name = entry_name;
    FREE(old_entry_name);
  }
  name_data = wanted_name;
  result = NULL;
  FREE(name_data);
  return result;
}

int ResourceList_RemoveById(Resources *resources, int id) {
  int count;
  int i;
  Slot8 *slot;
  Slot8 *found_slot;
  MethodOffsets2 *method_table;
  int method_offset;
  Slot8 *empty_slot;

  count = resources->list.items.items;
  for (i = 0; i < count; i++) {
    slot = (Slot8 *)(resources->list.items.methods + i * 4);
    if (slot->unknown_0->unknown_c == id) {
      found_slot = (Slot8 *)(resources->list.items.methods + i * 4);
      if (found_slot->unknown_0 != NULL) {
        method_table = found_slot->unknown_0->method_table;
        method_offset = method_table->method_offset_2;
        ((Function)(method_offset + (int)method_table))(found_slot->unknown_0, 1);
      }
      empty_slot = (Slot8 *)(resources->list.items.methods + i * 4);
      empty_slot->unknown_0 = NULL;
      PointerList_RemoveAt(&resources->list, i);
      return 1;
    }
  }
  return 0;
}

int FileSystem_ReadWholeFile(Files *files, int file_name) {
  int name;
  int name_pointer;
  int *file_system;
  int offset;
  int result;
  int name_chars;
  int buffer;

  file_system = files->file_system;
  name_pointer = file_name;
  offset = 0;
  String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
  result = VCALL(file_system, FILE_OPEN)(file_system, &name, 1);
  name_chars = name;
  FREE(name_chars);
  if (result != 0) {
    VCALL(files->file_system, FILE_SEEK)(files->file_system, result, 0, offset);
    buffer = (int)operator_new_array(0);
    VCALL(files->file_system, FILE_READ_BYTE)(files->file_system, result, buffer, 0);
    VCALL(files->file_system, FILE_CLOSE)(files->file_system, result);
    result = buffer;
  }
  return result;
}

Fallback *ModelCache_Get(Cache *cache, int kind, int index) {
  int model_names[50];
  Fallback *fallback;
  Entry *entry;
  Fallback *model;
  Fallback *new_model;

  fallback = memcpy(model_names, "none", 200);
  if (kind == 0) {
    entry = (Entry *)((int)cache + index * 4);
    model = entry->fallback;
    if (model == NULL) {
      new_model = (Fallback *)Model_Create(NULL, GetApp()->game->engine);
      entry->fallback = new_model;
      Model_Load((ModelView *)new_model, (char *)((int)model_names + index * 25));
      return entry->fallback;
    }
    return model;
  }
  return fallback;
}

void ReadBytes(int data, FileSignature *destination, int size, PngImage *position) {
  MEMMOVE(destination, (int)position->bytes + data, size);
  position->bytes = (Bytes *)((int)position->bytes + size);
}

void ReadCursor_ReadString(int data, char *out, int length, PngImage *cursor) {
  MEMMOVE(out, (int)cursor->bytes + data, length);
  out[length] = 0;
  cursor->bytes = (Bytes *)((int)cursor->bytes + length);
}

void ReadInt16(int data, NodeId *value, PngImage *position) {
  Bytes *bytes;

  bytes = (Bytes *)((int)position->bytes + data);
  value->node_id = bytes->unknown_0 | (short)(bytes->unknown_1 << 8);
  position->bytes = (Bytes *)&position->bytes->unknown_2;
}

void ReadInt32(int data, OutValue *value, PngImage *position) {
  value->shifted_top = (int)ReadLittleEndian32((Bytes *)((int)position->bytes + data));
  position->bytes = (Bytes *)((int)position->bytes + 4);
}

void ReadUint16(int data, OutValue *value, Position4 *position) {
  Bytes *bytes;

  bytes = (Bytes *)((int)position->bytes + data);
  *(short *)&*value = bytes->unknown_0 | (short)(bytes->unknown_1 << 8);
  position->bytes = (Bytes *)&position->bytes->unknown_2;
}

void ReadUint32(int data, Label *value, Position3 *position) {
  *(int *)&*value = (int)ReadLittleEndian32((Bytes *)((int)position->bytes + data));
  position->bytes = (Bytes *)((int)position->bytes + 4);
}

void ResourceArchive_Create(Archive *archive) {
  if (archive == NULL) {
    archive = (Archive *)operator_new(20);
  }
  if (archive != NULL) {
    archive->unknown_10 = 0;
    archive->unknown_0 = 0;
    archive->unknown_4 = 0;
    archive->unknown_8 = 0;
  }
}

void ResourceEntry_Create(Entry *entry) {
  if (entry == NULL) {
    entry = (Entry *)operator_new(40);
  }
  if (entry != NULL) {
    entry->unknown_1c = 0;
    entry->unknown_20 = 0;
  }
}

void SevenValues_Create(Record *record) {
  if (record == NULL) {
    record = (Record *)operator_new(32);
  }
  if (record != NULL) {
    record->coder.offset.x = 0;
    record->coder.link.z = 0;
    record->coder.link.y = 0;
    record->coder.link.x = 0;
    record->coder.range = 0;
    record->coder.low = 0;
    record->unknown_0 = 0;
  }
}

void TwoOneBlock_Create(Vec3 *record) {
  if (record == NULL) {
    record = (Vec3 *)operator_new(12);
  }
  if (record != NULL) {
    record->z = 2048;
    record->x = 2;
    record->y = 1;
  }
}

void UnitFlags_Create(Record *record) {
  if (record == NULL) {
    record = (Record *)operator_new(16);
  }
  if (record != NULL) {
    record->unknown_0 = 1;
    record->coder.low = 1;
    record->coder.range = 0;
    record->coder.range_step = 0;
  }
}
