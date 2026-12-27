// Reads text files word by word.

#include "bioshock.h"

void TextFile_Create(TextFile *file) {
  if (file == NULL) {
    file = (TextFile *)operator_new(272);
  }
  if (file != NULL) {
    file->unknown_0 = -1;
    file->length = NULL;
    file->data = NULL;
    file->unknown_14 = 0;
    file->read_position = 0;
    file->is_data_borrowed = 0;
    file->is_data_owned = 0;
    file->name[0] = 0;
  }
}

char *TextFile_LoadResource(TextFile *text_file, AnyData *resource_id) {
  ResourceManager *resources;
  char *data;

  resources = GetApp()->game->resources;
  text_file->length = ResourceManager_GetLengthById(resources, resource_id);
  data = ResourceManager_LoadById(resources, resource_id, NULL);
  text_file->data = data;
  if (data != NULL) {
    return (char *)1;
  }
  return data;
}

void TextFile_NextLine(TextFile *file) {
  file->line_length = 0;
  do {
    TextFile_ReadString(file, file->line, 30);
  } while (file->line_length == 0);
}

char *TextFile_Open(TextFile *file, char *name) {
  int path;
  ResourceManager *resources;
  int finished_path;

  TextFile_ReleaseData(file, name);
  resources = GetApp()->engine->resources;
  file->data = ResourceManager_Load(resources, (NameBuffer *)name, NULL);
  String_CreateFromTextRef((String *)&path, (ImageSource *)&name, NULL);
  file->length = ResourceManager_GetLengthByName(resources, (String *)&path);
  finished_path = path;
  FREE(finished_path);
  STRCPY(file->name, name);
  if (file->data != NULL) {
    return (char *)1;
  }
  return file->data;
}

int TextFile_OpenFromDisk(TextFile *file, char *name) {
  int path;
  FileInfo info;
  int *files;
  Handle *handle;
  int finished_path;
  int size;
  char *data;
  int *read_files;
  int *close_files;

  files = GetApp()->game->engine->files;
  String_CreateFromTextRef((String *)&path, (ImageSource *)&name, NULL);
  handle = (Handle *)VCALL(files, FILE_OPEN)(files, &path, 1);
  finished_path = path;
  FREE(finished_path);
  if (handle != NULL) {
    file->is_data_owned = 1;
    handle->unknown_0->callback(handle, &info);
    size = info.size;
    file->length = (AnyData *)size;
    data = (char *)operator_new_array(size);
    file->data = data;
    read_files = files;
    VCALL(read_files, 28)(read_files, handle, data, file->length);
    close_files = files;
    VCALL(close_files, 8)(close_files, handle);
    return 1;
  }
  return 0;
}

char *TextFile_OpenFromResources(TextFile *file, char *name, ResourceManager *resources) {
  int path;
  int finished_path;

  TextFile_ReleaseData(file, name);
  file->data = ResourceManager_Load(resources, (NameBuffer *)name, NULL);
  String_CreateFromTextRef((String *)&path, (ImageSource *)&name, NULL);
  file->length = ResourceManager_GetLengthByName(resources, (String *)&path);
  finished_path = path;
  FREE(finished_path);
  if (file->data != NULL) {
    return (char *)1;
  }
  return file->data;
}

int TextFile_OpenMemory(TextFile *file, char *data, int length) {
  file->length = (AnyData *)length;
  file->is_data_borrowed = 1;
  file->data = data;
  return 1;
}

AnyData *TextFile_ParseInt(TextFile *file, unsigned char *text, int length, int unused) {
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
                        ((double (*)())GET_HELPER()->f_op)(*(const int *)&ten_low_word, *(const int *)&ten_high_word,
                                                           (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
  }
  return (AnyData *)(value * sign);
}

int TextFile_ReadChar(TextFile *file) {
  signed char character;

  if ((unsigned int)file->read_position < (unsigned int)file->length) {
    character = *(signed char *)&file->data[file->read_position];
    file->read_position++;
    return character;
  }
  return -1;
}

AnyData *TextFile_ReadInt(TextFile *file) {
  int unused;

  return TextFile_ParseInt(file, (unsigned char *)file->number_text, TextFile_ReadString(file, file->number_text, 100),
                           unused);
}

int TextFile_ReadLine(TextFile *file, char *output, int max_length) {
  int first;
  int length;
  int next;
  signed char character;

  file->line_length = 0;
  first = TextFile_ReadChar(file);
  character = (signed char)first;
  if ((first & 255) != 13) {
    file->line_length = 0;
    length = 0;
    do {
      *(signed char *)&output[length] = character;
      next = TextFile_ReadChar(file);
      character = (signed char)next;
      length++;
    } while ((next & 255) != 13);
    TextFile_ReadChar(file);
    file->line_length = 1;
  } else {
    length = 0;
    file->line_length = 1;
    TextFile_ReadChar(file);
  }
  output[length] = 0;
  return (unsigned int)(length * 0x10000) >> 16;
}

int TextFile_ReadToken(TextFile *file, unsigned char *output, unsigned int max_length, int delimiter) {
  int character;
  unsigned short length;
  int position;

  *(short *)&file->current_character = 0;
  file->token_length = 0;
  do {
    character = TextFile_ReadChar(file);
    *(short *)&file->current_character = character;
    if (character != delimiter) {
      switch (*(short *)&file->current_character) {
      case 10:
        goto end_of_token;
      case 13:
      skip_line_feed:;
        if ((TextFile_ReadChar(file) & 255) != 10) {
          position = file->read_position;
          file->read_position = position - 1;
        }
      end_of_line:;
        file->line_length = 1;
        file->current_character = 65535;
        break;
      default:
        if (character < 0) {
          break;
        }
        output[*(unsigned short *)&file->token_length] = (signed char)character;
        length = file->token_length;
        file->token_length = length + 1;
        if ((unsigned int)((length + 1) & -65537) < max_length) {
          continue;
        }
        file->current_character = 65535;
        break;
      }
      break;
    }
  end_of_token:;
    if (file->current_character == 13) {
      goto skip_line_feed;
    }
    if (file->current_character != 10) {
      file->line_length = 0;
      file->current_character = 65535;
      break;
    }
    goto end_of_line;
  } while (*(short *)&file->current_character >= 0);
  output[*(unsigned short *)&file->token_length] = 0;
  return *(unsigned short *)&file->token_length;
}

void TextFile_ReadWord(String *word, int *files, int file) {
  Buffer2 buffer;
  unsigned char *word_pointer;
  unsigned char *last_pointer;
  int index;
  int letter;
  int length;
  ImageSource *source;
  int *reader;
  int *newline_reader;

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
      String_CreateFromTextRef(word, source, NULL);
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
      String_CreateFromTextRef(word, source, NULL);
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
    String_CreateFromTextRef(word, source, NULL);
    return;
  }
  *(unsigned char *)((int)&buffer + length) = 0;
  last_pointer = (unsigned char *)&buffer;
  source = (ImageSource *)&last_pointer;
  String_CreateFromTextRef(word, source, NULL);
}

int TextFile_ReleaseData(TextFile *file, char *name) {
  int result;

  if (file->is_data_borrowed == 0 && file->data != NULL) {
    ResourceManager_Unload(GetApp()->game->engine->resources, name);
    file->data = NULL;
  }
  if (file->is_data_owned != 0) {
    result = operator_delete_array((int)file->data);
    file->data = NULL;
    return result;
  }
  return file->is_data_owned;
}

void TextFile_Rewind(TextFile *file) {
  int character;

  for (;;) {
    character = TextFile_ReadChar(file);
    if (character == 13) {
      continue;
    }
    if (character == -1) {
      break;
    }
  }
  file->read_position = 0;
}

AnyData *TextFile_Destroy(TextFile *file, int should_free) {
  AnyData *result;

  if (file->is_data_owned != 0) {
    operator_delete_array((int)file->data);
    file->data = NULL;
  }
  result = (AnyData *)file->name[0];
  if (result != NULL) {
    result = (AnyData *)TextFile_ReleaseData(file, file->name);
  }
  if (should_free != 0) {
    return (AnyData *)operator_delete((int)file);
  }
  return result;
}
