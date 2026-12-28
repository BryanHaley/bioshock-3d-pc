// Finds files inside the game's archives and reads numbers from them.

#include "bioshock.h"

ResourceManager::ResourceManager(GameEngine *engine) {
  GameEngine *owner;
  String *path;
  int length;
  int old_text;

  this->engine = engine;
  (*(String *)&folder.data).data = NULL;
  owner = this->engine;
  path = &folder;
  files = owner->files;
  log = owner->log;
  length = (int)path->TextLength((char *)resource_folder);
  if (path->data == NULL || (unsigned int)path->Capacity() < (unsigned int)length) {
    old_text = (int)path->data;
    FREE(old_text);
    if (path->Allocate(length) == NULL) {
      goto path_copied;
    }
  }
  *(int *)path->data = length;
  path->CopyChars((char *)resource_folder);
path_copied:;
  if (!1) {
    operator delete[]((void *)(int)resource_folder);
  }
  archive_count = 0;
  archives = NULL;
}

int ResourceManager::AddArchive(String *name) {
  int path;
  ResourceArchive *archives;
  int index;
  int slot;
  int count;
  int finished_path;

  String_CopyConstruct((String *)&path, name);
  archives = this->archives;
  slot = 255;
  if (archives != NULL) {
    index = 0;
    do {
      if (archives[index].file == 0) {
        slot = index & 255;
        if (ReadArchive((String *)&path, &archives[index]) != 0) {
          count = archive_count;
          archive_count = count + 1;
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

void ResourceManager::CloseArchive(BoundingBox *name) {
  int path;
  int index;
  NameBuffer *text;
  TrackEntries *entries;
  int finished_path;

  String_CopyConstruct((String *)&path, (String *)name);
  if (archives != NULL) {
    index = 0;
    do {
      if (archives[index].file != 0) {
        text = (NameBuffer *)((String *)&path)->CStr();
        if (STRCMP(((String *)&archives[index].name)->CStr(), text) == 0) {
          files->Close((File *)archives[index].file);
          archives[index].file = 0;
          entries = (TrackEntries *)archives[index].entries;
          if (entries == NULL) {
            break;
          }
          Array_Delete((int)entries, 40, (int)SlotArrays_Destroy, 0);
          archives[index].entries = 0;
          archive_count--;
          break;
        }
      }
      index++;
    } while (index < 16);
  }
  finished_path = path;
  FREE(finished_path);
}

int ResourceManager::FindIdByName(NameBuffer *name) {
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int index;

  for (i = 0; archive_count > i; i++) {
    archive = &archives[i];
    entries = (TrackEntries *)archive->entries;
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

AnyData *ResourceManager::GetLengthById(AnyData *id) {
  int archive_count;
  int i;
  TrackEntries **archive_entries;
  TrackEntries *entries;
  int entry_count;
  int index;

  archive_count = this->archive_count;
  for (i = 0; archive_count > i; i++) {
    archive_entries = (TrackEntries **)&archives[i].entries;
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

AnyData *ResourceManager::GetLengthByName(String *name) {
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
  for (i = 0; archive_count > i; i++) {
    archive = &archives[i];
    entries = (TrackEntries *)archive->entries;
    entry_count = archive->entry_count;
    for (j = 0; j < entry_count; j++) {
      entry_name = (char **)((int)entries + j * 40 + 28);
      if (((String *)&path)->CStr() != 0) {
        path_length = (NameBuffer *)((String *)&path)->GetLength();
        if (path_length == ((String *)&path)->TextLength(*entry_name) && STRCMP(path + 8, *entry_name) == 0) {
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

int ResourceManager::IsArchiveOpen(BoundingBox *name) {
  int path;
  int index;
  String *archive_name;
  NameBuffer *length;
  int finished_path;
  int is_found;
  Function free_text;

  String_CopyConstruct((String *)&path, (String *)name);
  is_found = 0;
  if (archives != NULL) {
    index = 0;
    do {
      if (archives[index].file != 0) {
        archive_name = (String *)&archives[index].name;
        if (archive_name->CStr() != 0) {
          length = (NameBuffer *)archive_name->GetLength();
          if ((int)length == archive_name->GetTextLength((String *)&path) &&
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
  free_text = (Function)GET_HELPER()->free;
  if (is_found != 0) {
    is_found = 1;
  }
  free_text(finished_path);
  return is_found;
}

char *ResourceManager::Load(NameBuffer *name, SizeOut *size_out) {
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

  for (i = 0; archive_count > i; i++) {
    archive = &archives[i];
    entries = (TrackEntries *)archive->entries;
    entry_count = archive->entry_count;
    file = archives[i].file;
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
      if (AT(int, entry, 36) == 0) {
        files->Seek(file, 0, (int)offset);
        files->ReadByte(file, (int)header, 2);
        ((PngImage *)header)->ReadLittleEndian16();
        files->ReadByte(file, (int)header, 4);
        AT(AnyData *, entry, 20) = ((PngImage *)header)->ReadLittleEndian32();
        files->ReadByte(file, (int)header, 2);
        AT(RotationKeys5 *, entry, 16) = ((PngImage *)header)->ReadLittleEndian16();
        packed_size = AT(AnyData *, entry, 20);
        size = AT(AnyData *, entry, 4);
        if (AT(unsigned char, entry, 24) != 0) {
          packed = (NameBuffer *)operator new[]((int)packed_size);
          files->ReadByte(file, (int)packed, (int)AT(AnyData *, entry, 20));
          unpacked = (char *)operator new[]((int)AT(AnyData *, entry, 4));
          entry->data = (int)unpacked;
          Decompress((int)packed, unpacked, packed_size, (int)size);
          operator delete[]((void *)(int)packed);
        mark_loaded:;
          AT(int, entry, 36) = 1;
          if (size_out != NULL) {
            loaded_size = AT(AnyData *, entry, 4);
            size_out->size = loaded_size;
          }
        } else {
          data = (char *)operator new[]((int)packed_size);
          entry->data = (int)data;
          files->ReadByte(file, (int)data, (int)AT(AnyData *, entry, 20));
          goto mark_loaded;
        }
      }
      return (char *)entry->data;
    }
  }
  has_missing_file = 1;
  STRCPY(((char *)((int)this + 52)), name);
  return NULL;
}

char *ResourceManager::LoadById(AnyData *id, SizeOut *size_out) {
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

  for (i = 0; archive_count > i; i++) {
    archive = &archives[i];
    entries = (TrackEntries *)archive->entries;
    entry_count = archive->entry_count;
    file = archives[i].file;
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
      if (AT(int, entry, 36) == 0) {
        files->Seek(file, 0, (int)offset);
        files->ReadByte(file, (int)header, 2);
        ((PngImage *)header)->ReadLittleEndian16();
        files->ReadByte(file, (int)header, 4);
        AT(AnyData *, entry, 20) = ((PngImage *)header)->ReadLittleEndian32();
        files->ReadByte(file, (int)header, 2);
        AT(RotationKeys5 *, entry, 16) = ((PngImage *)header)->ReadLittleEndian16();
        packed_size = AT(AnyData *, entry, 20);
        size = AT(AnyData *, entry, 4);
        if (AT(unsigned char, entry, 24) != 0) {
          packed = (NameBuffer *)operator new[]((int)packed_size);
          files->ReadByte(file, (int)packed, (int)AT(AnyData *, entry, 20));
          unpacked = (char *)operator new[]((int)AT(AnyData *, entry, 4));
          entry->data = (int)unpacked;
          Decompress((int)packed, unpacked, packed_size, (int)size);
          operator delete[]((void *)(int)packed);
        mark_loaded:;
          if (size_out != NULL) {
            size_out->size = AT(AnyData *, entry, 4);
          }
          AT(int, entry, 36) = 1;
        } else {
          data = (char *)operator new[]((int)packed_size);
          entry->data = (int)data;
          files->ReadByte(file, (int)data, (int)AT(AnyData *, entry, 20));
          goto mark_loaded;
        }
      }
      result = (char *)entry->data;
      return result;
    }
  }
  has_missing_file = 1;
  result = NULL;
  return result;
}

// Opens the index of packed game files, or a single pack if there is no index.
int ResourceManager::OpenIndex(String *name) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char *text;
    char *pack_path;
    char line[300];
    int index_file[68];
    int magic[1];
    int path;
  } together;
  auto &text = together.text;
  auto &pack_path = together.pack_path;
  auto &line = together.line;
  auto &index_file = together.index_file;
  auto &magic = together.magic;
  auto &path = together.path;
#else
  int path;
  int magic[1];
  int index_file[68];
  char line[300];
  char *pack_path;
  char *text;
#endif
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
  FileManager *files;
  int pack_file;
  char *finished_pack_path;
  int was_opened;
  char *finished_text;
  int opened_count;
  int single_path;

  String_CopyConstruct((String *)&path, name);
  file = VCALL(this->files, FILE_OPEN)(this->files, &path, 1);
  VCALL(this->files, FILE_READ_BYTE)(this->files, file, magic, 4);
  if (*(unsigned char *)magic == 73) {
    second_letter = AT(signed char, magic, 1);
    if (second_letter == 78) {
      third_letter = AT(signed char, magic, 2);
      if (third_letter == 68) {
        fourth_letter = AT(signed char, magic, 3);
        if (fourth_letter == 88) {
          if (archives == NULL) {
            text = NULL;
            archives = (ResourceArchive *)Array_New(16, 20, 1, (int)ResourceArchive_Create, (int)text);
          }
          VCALL(this->files, FILE_SEEK)(this->files, file, 0, 0);
          size = (AnyData *)VCALL(this->files, FILE_GET_SIZE)(this->files, file);
          data = (char *)operator new[]((int)size);
          VCALL(this->files, FILE_READ_BYTE)(this->files, file, data, size);
          VCALL(this->files, FILE_CLOSE)(this->files, file);
          TextFile_Create((TextFile *)index_file);
          ((TextFile *)index_file)->OpenMemory(data, (int)size);
          ((TextFile *)index_file)->ReadLine(data, (int)size);
          pack_count = (int)((TextFile *)index_file)->ReadInt();
          archive_capacity = pack_count;
          has_index = 1;
          if (archives == NULL) {
            text = NULL;
            archives = (ResourceArchive *)Array_New(pack_count, 20, 1, (int)ResourceArchive_Create, (int)text);
          }
          archive_count = 0;
          for (i = 0; archive_capacity > i; i++) {
            ((TextFile *)index_file)->ReadLine(line, 300);
            expected_size = ((TextFile *)index_file)->ReadInt();
            files = this->files;
            text = line;
            String_CreateFromTextRef((String *)&pack_path, (ImageSource *)&text, NULL);
            pack_file = VCALL(files, FILE_OPEN)(files, &pack_path, 1);
            finished_pack_path = pack_path;
            ((VoidFunction)GET_HELPER()->free)(finished_pack_path);
            if (pack_file != 0 && VCALL(this->files, FILE_GET_SIZE)(this->files, pack_file) == (int)expected_size) {
              pack_path = line;
              String_CreateFromTextRef((String *)&text, (ImageSource *)&pack_path, NULL);
              was_opened = ReadArchive((String *)&text, &archives[archive_count]);
              finished_text = text;
              ((VoidFunction)GET_HELPER()->free)(finished_text);
              if (was_opened != 0) {
                opened_count = archive_count;
                archive_count = opened_count + 1;
              }
            }
            VCALL(this->files, FILE_CLOSE)(this->files, pack_file);
          }
          if (data != NULL) {
            operator delete[]((void *)(int)data);
          }
          result = 1;
          ((TextFile *)index_file)->Destroy(0);
          finished_path = path;
          ((VoidFunction)GET_HELPER()->free)(finished_path);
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
    VCALL(this->files, FILE_CLOSE)(this->files, file);
    has_index = 0;
    archive_capacity = 1;
    if (archives == NULL) {
      text = NULL;
      archives = (ResourceArchive *)Array_New(1, 20, 1, (int)ResourceArchive_Create, (int)text);
    }
    archive_count = 1;
    result = ReadArchive((String *)&path, archives);
    single_path = path;
    ((VoidFunction)GET_HELPER()->free)(single_path);
  }
  return result;
}

// Reads the list of files packed inside one data file.
int ResourceManager::ReadArchive(String *name, ResourceArchive *archive) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int empty;
    int full_path;
    int number[1];
    int path;
  } together;
  auto &empty = together.empty;
  auto &full_path = together.full_path;
  auto &number = together.number;
  auto &path = together.path;
#else
  int path;
  int number[1];
  int full_path;
  int empty;
#endif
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
  folder = &this->folder;
  empty = 0;
  folder_length = (NameBuffer *)((String *)&empty)->GetTextLength(folder);
  String_CreateConcat((String *)&full_path, folder, (int)folder_length, (String *)&path,
                      (NameBuffer *)((String *)&empty)->GetTextLength((String *)&path));
  finished_empty = empty;
  FREE(finished_empty);
  ((BoundingBox *)&path)->StringAssign(&full_path);
  finished_full_path = full_path;
  FREE(finished_full_path);
  file = files->Open(&path, 1);
  ((BoundingBox *)&archive->name)->StringAssign(&path);
  if (file == 0) {
    finished_missing_path = path;
    failed = 0;
    FREE(finished_missing_path);
    return failed;
  }
  archive->file = file;
  files->ReadByte(file, (int)number, 4);
  ((PngImage *)number)->ReadLittleEndian32();
  files->ReadByte(file, (int)number, 4);
  count = (int)((PngImage *)number)->ReadLittleEndian32();
  archive->entry_count = count;
  entries = (TrackEntries *)Array_New(count, 40, 1, (int)ResourceEntry_Create, 0);
  archive->entries = (int)entries;
  for (i = 0; (unsigned int)archive->entry_count > (unsigned int)i; i = (unsigned int)i + 1) {
    files->ReadByte(file, (int)number, 4);
    *(int *)((int)entries + (unsigned int)i * 40) = (int)((PngImage *)number)->ReadLittleEndian32();
    entry = (ResourceEntry *)((int)entries + (unsigned int)i * 40);
    files->ReadByte(file, (int)(IsCompressed **)((int)entry + 24), 1);
    files->ReadByte(file, (int)number, 1);
    files->ReadByte(file, (int)number, 4);
    AT(AnyData *, entry, 4) = ((PngImage *)number)->ReadLittleEndian32();
    files->ReadByte(file, (int)number, 4);
    name_length = (int)((PngImage *)number)->ReadLittleEndian32();
    AT(int, entry, 8) = name_length;
    name_buffer = (char *)operator new[](name_length + 1);
    entry->name = (int)(char *)operator new[](AT(int, entry, 8) + 1);
    files->ReadByte(file, (int)name_buffer, AT(int, entry, 8));
    name_buffer[AT(int, entry, 8)] = 0;
    STRCPY(entry->name, name_buffer);
    operator delete[]((void *)(int)name_buffer);
    files->ReadByte(file, (int)number, 4);
    AT(AnyData *, entry, 12) = ((PngImage *)number)->ReadLittleEndian32();
    entry->data = 0;
    AT(int, entry, 36) = 0;
  }
  finished_path = path;
  ok = 1;
  FREE(finished_path);
  return ok;
}

void ResourceManager::Unload(char *name) {
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int index;
  int found_index;
  char *data;
  ResourceEntry *entry;

  for (i = 0; archive_count > i; i++) {
    archive = &archives[i];
    entries = (TrackEntries *)archive->entries;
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
          operator delete((void *)(int)entry->data);
          entry->data = 0;
          AT(int, entry, 36) = 0;
          return;
        }
      }
    }
  }
}

void ResourceManager::UnloadById(AnyData *id) {
  int archive_count;
  int i;
  ResourceArchive *archive;
  TrackEntries *entries;
  int entry_count;
  int index;
  int found_index;
  char *data;
  ResourceEntry *entry;

  archive_count = this->archive_count;
  for (i = 0; archive_count > i; i++) {
    archive = &archives[i];
    entries = (TrackEntries *)archive->entries;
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
          operator delete((void *)(int)entry->data);
          entry->data = 0;
          AT(int, entry, 36) = 0;
          return;
        }
      }
    }
  }
}

File *FileManager::Close(File *file) {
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

int FileManager::Open(int *path, int mode) {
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
  if (((String *)&name)->Allocate(length) != NULL) {
    *name = length;
    path_data = *path;
    ((String *)&name)->CopyChars((char *)(path_data + 8));
  }
  if (((Function)AT(int, AT(int, file_manager, 0), 28))(file_manager, ((String *)&name)->CStr()) == 0) {
    file = ((Function)AT(int, AT(int, file_manager, 0), 8))(file_manager, ((String *)&name)->CStr(), mode);
    tested_chars = name;
    FREE(tested_chars);
  } else {
    file = ((Function)AT(int, AT(int, file_manager, 0), 8))(file_manager, ((String *)&name)->CStr(), mode);
    missing_chars = name;
    FREE(missing_chars);
  }
  return file;
}

void FileManager::Remove(int *path) {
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
  ((Function)AT(int, AT(int, file_manager, 0), 16))(file_manager, text);
  old_text = name;
  FREE(old_text);
}

FileManager::~FileManager() {
  MethodOffsets *methods;

  if (file_manager != NULL) {
    methods = (MethodOffsets *)AT(int, file_manager, 0);
    methods->effect_offset(file_manager);
  }
  AT(int, this, 0) = (int)text_divide_by_zero;
}

Result *IntList::Find(String *name, int type, int variant) {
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
  count = AT(PointerList, this, 4).count;
  for (i = 0; i < count; i++) {
    slot = (Slot6 *)(AT(PointerList, this, 4).items + i * 4);
    String_CopyConstruct((String *)&entry_name, &slot->result->result_tail);
    name_slot = (Slot6 *)(AT(PointerList, this, 4).items + i * 4);
    if (name_slot->result->result_tail.Equals((String *)&wanted_name) != 0) {
      match_slot = (Slot6 *)(AT(PointerList, this, 4).items + i * 4);
      if (match_slot->result->unknown_14 == type) {
        entry_variant = match_slot->result->unknown_10;
        if (entry_variant == variant) {
          found_slot = (Slot6 *)(AT(PointerList, this, 4).items + i * 4);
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

  count = AT(PointerList, &(*(IntList *)resources->list), 4).items;
  for (i = 0; i < count; i++) {
    slot = (Slot8 *)(AT(PointerList, &(*(IntList *)resources->list), 4).unknown_0 + i * 4);
    if (slot->unknown_0->unknown_c == id) {
      found_slot = (Slot8 *)(AT(PointerList, &(*(IntList *)resources->list), 4).unknown_0 + i * 4);
      if (found_slot->unknown_0 != NULL) {
        method_table = found_slot->unknown_0->method_table;
        method_offset = method_table->method_offset_2;
        METHOD(METHOD_ADDRESS(method_offset, method_table))(found_slot->unknown_0, 1);
      }
      empty_slot = (Slot8 *)(AT(PointerList, &(*(IntList *)resources->list), 4).unknown_0 + i * 4);
      empty_slot->unknown_0 = NULL;
      ((PointerList *)(IntList *)resources->list)->RemoveAt(i);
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
    buffer = (int)operator new[](0);
    VCALL(files->file_system, FILE_READ_BYTE)(files->file_system, result, buffer, 0);
    VCALL(files->file_system, FILE_CLOSE)(files->file_system, result);
    result = buffer;
  }
  return result;
}

Model *ModelCache_Get(Cache *cache, int kind, int index) {
  int model_names[50];
  Model *fallback;
  Entry *entry;
  Model *model;
  Model *new_model;

  fallback = (Model *)memcpy(model_names, "none", 200);
  if (kind == 0) {
    entry = (Entry *)((int)cache + index * 4);
    model = entry->fallback;
    if (model == NULL) {
      new_model = new Model(GetApp()->game->engine);
      entry->fallback = new_model;
      Model_Load((ModelView *)new_model, (char *)((int)model_names + index * 25));
      return entry->fallback;
    }
    return model;
  }
  return fallback;
}

void ReadBytes(int data, FileSignature *destination, int size, BufferedImage *position) {
  MEMMOVE(destination, (int)AT(PngImage *, position, 0) + data, size);
  AT(PngImage *, position, 0) = (PngImage *)((int)AT(PngImage *, position, 0) + size);
}

void ReadCursor_ReadString(int data, char *out, int length, BufferedImage *cursor) {
  MEMMOVE(out, (int)AT(PngImage *, cursor, 0) + data, length);
  out[length] = 0;
  AT(PngImage *, cursor, 0) = (PngImage *)((int)AT(PngImage *, cursor, 0) + length);
}

void ReadInt16(int data, NodeId *value, BufferedImage *position) {
  PngImage *bytes;

  bytes = (PngImage *)((int)AT(PngImage *, position, 0) + data);
  value->node_id = AT(unsigned char, bytes, 0) | (short)(AT(unsigned char, bytes, 1) << 8);
  AT(PngImage *, position, 0) = (PngImage *)(unsigned char *)((int)AT(PngImage *, position, 0) + 2);
}

void ReadInt32(int data, OutValue *value, BufferedImage *position) {
  value->shifted_top = (int)((PngImage *)((int)AT(PngImage *, position, 0) + data))->ReadLittleEndian32();
  AT(PngImage *, position, 0) = (PngImage *)((int)AT(PngImage *, position, 0) + 4);
}

void ReadUint16(int data, OutValue *value, Position4 *position) {
  PngImage *bytes;

  bytes = (PngImage *)((int)position->bytes + data);
  *(short *)value = AT(unsigned char, bytes, 0) | (short)(AT(unsigned char, bytes, 1) << 8);
  position->bytes = (PngImage *)(unsigned char *)((int)position->bytes + 2);
}

void ReadUint32(int data, Vec3 *value, Position3 *position) {
  *(int *)value = (int)((PngImage *)((int)position->bytes + data))->ReadLittleEndian32();
  position->bytes = (PngImage *)((int)position->bytes + 4);
}

void ResourceArchive_Create(ResourceArchive *archive) {
  if (archive == NULL) {
    archive = (ResourceArchive *)operator new(20);
  }
  if (archive != NULL) {
    archive->name = 0;
    archive->file = 0;
    archive->entries = 0;
    archive->entry_count = 0;
  }
}

void ResourceEntry_Create(ResourceEntry *entry) {
  if (entry == NULL) {
    entry = (ResourceEntry *)(Entry *)operator new(40);
  }
  if (entry != NULL) {
    entry->name = 0;
    entry->data = 0;
  }
}

void SevenValues_Create(SevenValues *record) {
  if (record == NULL) {
    record = (SevenValues *)(Record *)operator new(32);
  }
  if (record != NULL) {
    AT(BoundingBox, record, 4).offset.x = 0;
    AT(BoundingBox, record, 4).link.z = 0;
    AT(BoundingBox, record, 4).link.y = 0;
    AT(BoundingBox, record, 4).link.x = 0;
    AT(BoundingBox, record, 4).range = 0;
    AT(BoundingBox, record, 4).low = NULL;
    record->unknown_0 = 0;
  }
}

TwoOneBlock::TwoOneBlock() {
  z = 2048;
  x = 2;
  y = 1;
}

UnitFlags::UnitFlags() {
  unknown_0 = 1;
  AT(BoundingBox, this, 4).low = (Model *)1;
  AT(BoundingBox, this, 4).range = 0;
  AT(BoundingBox, this, 4).range_step = 0;
}
