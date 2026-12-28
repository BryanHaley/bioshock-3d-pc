// Reads text files word by word.

#include "bioshock.h"

void TextFile_Create(TextFile *file) {
  if (file == NULL) {
    file = (TextFile *)operator new(272);
  }
  if (file != NULL) {
    AT(int, file, 0) = -1;
    file->length = NULL;
    file->data = NULL;
    file->unknown_14 = 0;
    file->read_position = 0;
    file->is_data_borrowed = 0;
    file->is_data_owned = 0;
    ((char *)((int)file + 55))[0] = 0;
  }
}

char *TextFile::LoadResource(AnyData *resource_id) {
  ResourceManager *resources;
  char *data;

  resources = GetApp()->game->resources;
  length = resources->GetLengthById(resource_id);
  data = resources->LoadById(resource_id, NULL);
  this->data = data;
  if (data != NULL) {
    return (char *)1;
  }
  return data;
}

void TextFile::NextLine() {
  line_length = 0;
  do {
    ReadString(((char *)((int)this + 24)), 30);
  } while (line_length == 0);
}

char *TextFile::Open(char *name) {
  int path;
  ResourceManager *resources;
  int finished_path;

  ReleaseData(name);
  resources = GetApp()->engine->resources;
  data = resources->Load((NameBuffer *)name, NULL);
  String_CreateFromTextRef((String *)&path, (ImageSource *)&name, NULL);
  length = resources->GetLengthByName((String *)&path);
  finished_path = path;
  FREE(finished_path);
  STRCPY(((char *)((int)this + 55)), name);
  if (data != NULL) {
    return (char *)1;
  }
  return data;
}

int TextFile::OpenFromDisk(char *name) {
  int path;
  FileInfo info;
  FileManager *files;
  Handle *handle;
  int finished_path;
  int size;
  char *data;
  FileManager *read_files;
  FileManager *close_files;

  files = GetApp()->game->engine->files;
  String_CreateFromTextRef((String *)&path, (ImageSource *)&name, NULL);
  handle = (Handle *)files->Open(&path, 1);
  finished_path = path;
  FREE(finished_path);
  if (handle != NULL) {
    is_data_owned = 1;
    handle->unknown_0->callback(handle, &info);
    size = info.size;
    length = (AnyData *)size;
    data = (char *)operator new[](size);
    this->data = data;
    read_files = files;
    read_files->ReadByte((int)handle, (int)data, (int)length);
    close_files = files;
    close_files->Close((File *)handle);
    return 1;
  }
  return 0;
}

char *TextFile::OpenFromResources(char *name, ResourceManager *resources) {
  int path;
  int finished_path;

  ReleaseData(name);
  data = resources->Load((NameBuffer *)name, NULL);
  String_CreateFromTextRef((String *)&path, (ImageSource *)&name, NULL);
  length = resources->GetLengthByName((String *)&path);
  finished_path = path;
  FREE(finished_path);
  if (data != NULL) {
    return (char *)1;
  }
  return data;
}

int TextFile::OpenMemory(char *data, int length) {
  this->length = (AnyData *)length;
  is_data_borrowed = 1;
  this->data = data;
  return 1;
}

AnyData *TextFile::ParseInt(unsigned char *text, int length, int unused) {
  int index;
  int sign;
  int value;

  index = length - 1;
  if (*text == 45) {
    sign = -1;
  } else {
    sign = 1;
  }
  value = 0;
  for (; index >= 0; index--) {
    if ((unsigned int)(text[index] - 48) < 11) {
      value = (int)((double)(text[index] - 48) *
                        ((double (*)(...))GET_HELPER()->f_op)(*&ten_low_word, *&ten_high_word,
                                                              (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
  }
  return (AnyData *)(value * sign);
}

int TextFile::ReadChar() {
  signed char character;

  if ((unsigned int)read_position < (unsigned int)length) {
    character = *(signed char *)&data[read_position];
    read_position++;
    return character;
  }
  return -1;
}

AnyData *TextFile::ReadInt() {
  int unused;

  return ParseInt((unsigned char *)((char *)((int)this + 158)), ReadString(((char *)((int)this + 158)), 100), unused);
}

int TextFile::ReadLine(char *output, int max_length) {
  int first;
  int length;
  int next;
  signed char character;

  line_length = 0;
  first = ReadChar();
  character = (signed char)first;
  if ((first & 255) != 13) {
    line_length = 0;
    length = 0;
    do {
      *(signed char *)&output[length] = character;
      next = ReadChar();
      character = (signed char)next;
      length++;
    } while ((next & 255) != 13);
    ReadChar();
    line_length = 1;
  } else {
    length = 0;
    line_length = 1;
    ReadChar();
  }
  output[length] = 0;
  return (unsigned int)(length * 0x10000) >> 16;
}

int TextFile::ReadToken(unsigned char *output, unsigned int max_length, int delimiter) {
  int character;
  unsigned short length;
  int position;

  *(short *)&current_character = 0;
  token_length = 0;
  do {
    character = ReadChar();
    *(short *)&current_character = character;
    if (character != delimiter) {
      switch (*(short *)&current_character) {
      case 10:
        goto end_of_token;
      case 13:
      skip_line_feed:;
        if ((ReadChar() & 255) != 10) {
          position = read_position;
          read_position = position - 1;
        }
      end_of_line:;
        line_length = 1;
        current_character = 65535;
        break;
      default:
        if (character < 0) {
          break;
        }
        output[*(unsigned short *)&token_length] = (signed char)character;
        length = token_length;
        token_length = length + 1;
        if ((unsigned int)((length + 1) & -65537) < max_length) {
          continue;
        }
        current_character = 65535;
        break;
      }
      break;
    }
  end_of_token:;
    if (current_character == 13) {
      goto skip_line_feed;
    }
    if (current_character != 10) {
      line_length = 0;
      current_character = 65535;
      break;
    }
    goto end_of_line;
  } while (*(short *)&current_character >= 0);
  output[*(unsigned short *)&token_length] = 0;
  return *(unsigned short *)&token_length;
}

void FileManager::ReadWord(FileManager *files, int file) {
  Buffer2 buffer;
  unsigned char *word_pointer;
  unsigned char *last_pointer;
  int index;
  int letter;
  int length;
  ImageSource *source;
  FileManager *reader;
  FileManager *newline_reader;

  index = 0;
  do {
    *(unsigned char *)((int)&buffer + index) = 0;
    index++;
    length = 0;
  } while (index < 256);
  for (;;) {
    reader = files;
    letter = VCALL(reader, 44)(reader, file);
    if (letter == 0) {
      break;
    }
    if (letter == 32) {
      if (length == 0) {
        continue;
      }
      *(unsigned char *)((int)&buffer + length) = 0;
      word_pointer = (unsigned char *)&buffer;
      source = (ImageSource *)&word_pointer;
      String_CreateFromTextRef((String *)this, source, NULL);
      return;
    }
    if (letter == 13) {
      newline_reader = files;
      if (VCALL(newline_reader, 44)(newline_reader, file) != 10 || length == 0) {
        continue;
      }
      *(unsigned char *)((int)&buffer + length) = 0;
      word_pointer = (unsigned char *)&buffer;
      source = (ImageSource *)&word_pointer;
      String_CreateFromTextRef((String *)this, source, NULL);
      return;
    }
    if (letter != 9) {
      *(unsigned char *)((int)&buffer + length) = (signed char)letter;
      length++;
      continue;
    }
    if (length == 0) {
      continue;
    }
    *(unsigned char *)((int)&buffer + length) = 0;
    word_pointer = (unsigned char *)&buffer;
    source = (ImageSource *)&word_pointer;
    String_CreateFromTextRef((String *)this, source, NULL);
    return;
  }
  *(unsigned char *)((int)&buffer + length) = 0;
  last_pointer = (unsigned char *)&buffer;
  source = (ImageSource *)&last_pointer;
  String_CreateFromTextRef((String *)this, source, NULL);
}

void TextFile::ReleaseData(char *name) {
  int result;

  if (is_data_borrowed == 0 && data != NULL) {
    GetApp()->game->engine->resources->Unload(name);
    data = NULL;
  }
  if (is_data_owned != 0) {
    operator delete[]((void *)(int)data);
    data = NULL;
    return;
  }
  return;
}

void TextFile::Rewind() {
  int character;

  for (;;) {
    character = ReadChar();
    if (character == 13) {
      continue;
    }
    if (character == -1) {
      break;
    }
  }
  read_position = 0;
}

void TextFile::Destroy(int should_free) {
  AnyData *result;

  if (is_data_owned != 0) {
    operator delete[]((void *)(int)data);
    data = NULL;
  }
  result = (AnyData *)((char *)((int)this + 55))[0];
  if (result != NULL) {
    ReleaseData(((char *)((int)this + 55)));
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}
