// Text strings.

#include "bioshock.h"

String *String_Create(String *string, char *chars, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)chars;
  *source = (int)chars;
  String_AssignLimited(string, (ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_Create2(String *string, char *text, NameBuffer *heap) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  String_AssignLimited(string, (ImageSource *)view, (int)heap);
  if (view[2] != 0) {
    operator_delete_array(view[1]);
  }
  return string;
}

String *String_CreateBounded(String *string, char *chars, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)chars;
  *source = (int)chars;
  String_AssignLimited(string, (ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateConcat(String *string, String *first, int first_length, String *second,
                            NameBuffer *second_length) {
  NameBuffer *second_text;
  NameBuffer *first_text;
  NameBuffer *total_length;
  int buffer;
  int used;
  int capacity;
  int extra;
  int is_reserved;
  int size;

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  second_text = (NameBuffer *)String_CStr(second);
  first_text = (NameBuffer *)String_CStr(first);
  total_length = (NameBuffer *)((int)second_length + first_length);
  if (string->data == NULL) {
    if (String_Reserve(string, (int)total_length) != 0) {
      buffer = (int)string->data;
      used = *(int *)buffer;
      *(unsigned char *)(buffer + used + 8) = 0;
    copy_both:;
      String_CopyBytes(&string->data[8], (char *)first_text, (NameBuffer *)first_length);
      String_CopyBytes(&string->data[first_length + 8], (char *)second_text, second_length);
      size = AT(int, string->data, 4);
      *(int *)string->data = size;
      string->data[size + 8] = 0;
      if (!1) {
        operator_delete_array((int)first_text);
      }
      if (!0) {
        return string;
      }
    free_second:;
      operator_delete_array((int)second_text);
      return string;
    }
  cleanup:;
    if (!1) {
      operator_delete_array((int)first_text);
      goto free_second;
    }
    return string;
  }
  capacity = *(int *)string->data;
  extra = (int)total_length - capacity;
  if (extra != 0 && extra >= 0) {
    capacity = extra;
  }
  if (String_Reserve(string, capacity) == 0) {
    is_reserved = 0;
  } else {
    is_reserved = 1;
  }
  if (is_reserved == 0) {
    goto cleanup;
  }
  goto copy_both;
}

String *String_CreateCopy(String *string, char *text, NameBuffer *allocator, int unused) {
  int buffer[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  buffer[2] = 0;
  buffer[1] = (int)text;
  *buffer = (int)text;
  String_AssignLimited(string, (ImageSource *)buffer, (int)allocator);
  if (buffer[2] != 0) {
    operator_delete_array(buffer[1]);
  }
  return string;
}

String *String_CreateFromChars(String *string, char *text, NameBuffer *extra) {
  int text_parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  text_parts[2] = 0;
  text_parts[1] = (int)text;
  *text_parts = (int)text;
  String_AssignLimited(string, (ImageSource *)text_parts, (int)extra);
  if (text_parts[2] != 0) {
    operator_delete_array(text_parts[1]);
  }
  return string;
}

Buffer *String_CreateFromPrefix(PrefixString *string, int *source, int length) {
  int source_length;
  Buffer *buffer;
  int source_data;
  Buffer *copy;

  source_length = *source;
  if ((unsigned int)source_length != 0) {
    source_length = *(int *)source_length;
  }
  if ((unsigned int)length == 0 || (unsigned int)length > (unsigned int)source_length) {
    length = source_length;
  }
  buffer = MALLOC((unsigned int)length + 12);
  string->buffer = buffer;
  if (buffer != NULL) {
    buffer->length_2 = length;
    string->buffer->length = length;
    source_data = *source;
    copy = string->buffer;
    switch ((int)copy) {
    default:
      if (source_data != -8) {
        MEMMOVE(&copy->unknown_8, source_data + 8, (unsigned int)length);
        *(unsigned char *)((int)string->buffer + string->buffer->length + 8) = 0;
        return NULL;
      }
      return copy;
    case 0:
      return copy;
    case -8:
      return copy;
    }
  }
  return NULL;
}

String *String_CreateFromText(String *string, char *text, NameBuffer *allocator) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  String_AssignLimited(string, (ImageSource *)view, (int)allocator);
  if (view[2] != 0) {
    operator_delete_array(view[1]);
  }
  return string;
}

String *String_CreateFromText2(String *string, char *text, NameBuffer *mode) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)mode);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateFromText3(String *string, char *text, NameBuffer *extra, int flags) {
  int text_parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  text_parts[2] = 0;
  text_parts[1] = (int)text;
  *text_parts = (int)text;
  String_AssignLimited(string, (ImageSource *)text_parts, (int)extra);
  if (text_parts[2] != 0) {
    operator_delete_array(text_parts[1]);
  }
  return string;
}

String *String_CreateFromTextA(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateFromTextAlternate(String *string, char *text, NameBuffer *allocator, int unused) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  String_AssignLimited(string, (ImageSource *)view, (int)allocator);
  if (view[2] != 0) {
    operator_delete_array(view[1]);
  }
  return string;
}

String *String_CreateFromTextB(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateFromTextC(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateFromTextCopy(String *string, char *text, NameBuffer *allocator) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  String_AssignLimited(string, (ImageSource *)view, (int)allocator);
  if (view[2] != 0) {
    operator_delete_array(view[1]);
  }
  return string;
}

String *String_CreateFromTextD(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateFromTextE(String *string, char *text, NameBuffer *max_length, int unused) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateFromTextF(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateFromTextRef(String *string, ImageSource *text, NameBuffer *max_length) {
  int parts[3];
  char *chars;

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  chars = (char *)text->chars;
  parts[2] = 0;
  parts[1] = (int)chars;
  *parts = (int)chars;
  String_AssignLimited(string, (ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator_delete_array(parts[1]);
  }
  return string;
}

String *String_CreateLimited(String *string, char *text, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateLimited2(String *string, char *chars, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)chars;
  *source = (int)chars;
  String_AssignLimited(string, (ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateLimited2_2(String *string, char *text, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateLimited3(String *string, char *text, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateLimited4(String *string, char *text, NameBuffer *limit) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)limit);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateWithFlags(String *string, char *text, NameBuffer *heap, int flags) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  String_AssignLimited(string, (ImageSource *)view, (int)heap);
  if (view[2] != 0) {
    operator_delete_array(view[1]);
  }
  return string;
}

String *String_CreateWithLength(String *string, char *text, NameBuffer *length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)length);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateWithMode(String *string, char *text, NameBuffer *options, int mode) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  String_AssignLimited(string, (ImageSource *)source, (int)options);
  if (source[2] != 0) {
    operator_delete_array(source[1]);
  }
  return string;
}

String *String_CreateWithText(String *string, char *text, NameBuffer *allocator) {
  int buffer[3];

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  buffer[2] = 0;
  buffer[1] = (int)text;
  *buffer = (int)text;
  String_AssignLimited(string, (ImageSource *)buffer, (int)allocator);
  if (buffer[2] != 0) {
    operator_delete_array(buffer[1]);
  }
  return string;
}

NameBuffer *String_Allocate(String *string, int length) {
  int block;

  block = (int)MALLOC(length + 12);
  string->data = (char *)block;
  if (block != 0) {
    AT(int, block, 4) = length;
    return (NameBuffer *)1;
  }
  return NULL;
}

String *String_Append(String *string, String *other) {
  NameBuffer *other_text;
  int other_length;
  int old_data;
  int data;
  int new_length;

  other_text = (NameBuffer *)String_CStr(other);
  other_length = (int)String_TextLength(string, (char *)other_text);
  old_data = (int)string->data;
  if (old_data == 0) {
    if (String_Allocate(string, other_length) != NULL) {
      data = (int)string->data;
      *(int *)data = 0;
      new_length = other_length;
    } else {
      new_length = 0;
    }
  } else {
    new_length = *(int *)old_data + other_length;
    if ((unsigned int)AT(int, old_data, 4) < (unsigned int)new_length) {
      if (String_Allocate(string, new_length) == NULL) {
        FREE(old_data);
        new_length = 0;
      } else {
        *(int *)string->data = (unsigned int)new_length - other_length;
        String_CopyChars(string, (char *)(old_data + 8));
        FREE(old_data);
        if ((int)string->data == -8) {
          new_length = 0;
        }
      }
    }
  }
  if ((unsigned int)new_length == 0) {
    if (!1) {
    free_text:;
      operator_delete_array((int)other_text);
    }
  } else {
    if (string->data != NULL && (int)string->data != -8 && other_text != NULL) {
      MEMMOVE(&string->data[*(int *)string->data + 8], other_text, other_length);
      *(unsigned char *)((int)string->data + (*(int *)string->data + other_length) + 8) = 0;
    }
    *(int *)string->data = new_length;
    if (0) {
      goto free_text;
    }
  }
  return string;
}

BoundingBox *String_Assign(BoundingBox *string, int *source) {
  int length;
  int buffer;

  if ((int)string != (int)source) {
    length = *source;
    if ((unsigned int)length != 0) {
      length = *(int *)length;
    }
    buffer = string->low;
    if (buffer == 0 || (unsigned int)AT(int, buffer, 4) < (unsigned int)length) {
      FREE(buffer);
      if (String_Allocate((String *)string, length) == NULL) {
        return string;
      }
    }
    *(int *)string->low = length;
    String_CopyChars((String *)string, (char *)(*source + 8));
  }
  return string;
}

NameBuffer *String_AssignLimited(String *string, ImageSource *source, int max_length) {
  int length;
  NameBuffer *is_allocated;
  char *chars;

  length = (int)String_TextLength(string, (char *)source->chars);
  if ((unsigned int)max_length != 0 && (unsigned int)max_length <= (unsigned int)length) {
    length = max_length;
  }
  is_allocated = String_Allocate(string, length);
  if (is_allocated != NULL) {
    *(int *)string->data = length;
    chars = (char *)source->chars;
    return (NameBuffer *)String_CopyChars(string, chars);
  }
  return is_allocated;
}

String3 *String_AssignText(String *string, char *text) {
  char *source;
  String3 *result;

  source = text;
  result = StringBuffer_Assign((String3 *)string, (int *)&source);
  if (!1) {
    operator_delete_array((int)text);
  }
  return result;
}

int String_CStr(String *string) {
  if (string->data != NULL) {
    return (int)&string->data[8];
  }
  return (int)string->data;
}

int String_Capacity(String *string) {
  if (string->data != NULL) {
    return AT(int, string->data, 4);
  }
  return (int)string->data;
}

int String_CopyBytes(char *target, char *source, NameBuffer *size) { return MEMMOVE(target, source, size); }

int String_CopyChars(String *string, char *chars) {
  int data;

  data = (int)string->data;
  switch (data) {
  default:
    if (chars != NULL) {
      String_CopyBytes((char *)(data + 8), chars, (NameBuffer *)*(int *)data);
      string->data[*(int *)string->data + 8] = 0;
      return 0;
    }
    return data;
  case 0:
    return data;
  case -8:
    return data;
  }
}

String *String_CopyConstruct(String *string, String *source) {
  int length;
  int buffer;

  if (string == NULL) {
    string = (String *)operator_new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  length = String_GetTextLength(string, source);
  if (String_Allocate(string, length) != NULL) {
    *(int *)string->data = length;
    buffer = (int)source->data;
    String_CopyChars(string, (char *)(buffer + 8));
  }
  return string;
}

int String_Equals(String *string, String *other) {
  NameBuffer *length;

  if (String_CStr(string) != 0) {
    length = (NameBuffer *)String_GetLength(string);
    if ((int)length == String_GetTextLength(string, other) && STRCMP(&string->data[8], &other->data[8]) == 0) {
      return 1;
    }
  }
  return 0;
}

int String_Find(String *string, char *text, int start) {
  int length;
  int match;
  int data;
  int index;

  length = String_GetLength(string);
  if ((unsigned int)length < (unsigned int)((int)String_TextLength(string, text) + start)) {
    index = -1;
    if (!1) {
    free_text:;
      operator_delete_array((int)text);
    }
  } else {
    match = STRSTR(&string->data[start + 8], text);
    if (match != 0) {
      data = (int)string->data;
      index = match - (data + 8);
    } else {
      index = -1;
    }
    if (0) {
      goto free_text;
    }
  }
  return index;
}

int String_GetLength(String *string) {
  if (string->data != NULL) {
    return *(int *)string->data;
  }
  return (int)string->data;
}

int String_GetText(String *string) {
  if (string->data != NULL) {
    return (int)&string->data[8];
  }
  return (int)string->data;
}

int String_GetTextLength(String *unused, String *string) {
  if (string->data != NULL) {
    return *(int *)string->data;
  }
  return (int)string->data;
}

MessageLength *String_Length(String4 *string) {
  if (string->message_length != NULL) {
    return string->message_length->length;
  }
  return string->message_length;
}

int String_ParseHex(unsigned char *text, int length) {
  int index;
  int sign;
  int value;

  if (*text == 45) {
    sign = -1;
  } else {
    sign = 1;
  }
  index = length - 1;
  value = 0;
  for (; index >= 0; index--) {
    if ((unsigned int)(text[index] - 48) < 11) {
      value = (int)((double)(text[index] - 48) *
                        ((double (*)())GET_HELPER()->f_op)(*(const int *)&table_39, *(const int *)&table_40,
                                                           (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
    if ((unsigned int)(text[index] - 97) <= 5) {
      value = (int)((double)(text[index] - 87) *
                        ((double (*)())GET_HELPER()->f_op)(*(const int *)&table_39, *(const int *)&table_40,
                                                           (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
    if ((unsigned int)(text[index] - 65) <= 5) {
      value = (int)((double)(text[index] - 55) *
                        ((double (*)())GET_HELPER()->f_op)(*(const int *)&table_39, *(const int *)&table_40,
                                                           (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
  }
  return value * sign;
}

int String_Reserve(String *string, int length) {
  int buffer;
  int new_buffer;
  int needed;

  buffer = (int)string->data;
  if (buffer == 0) {
    if (String_Allocate(string, length) != NULL) {
      new_buffer = (int)string->data;
      *(int *)new_buffer = 0;
      return length;
    }
  } else {
    needed = *(int *)buffer + length;
    if ((unsigned int)AT(int, buffer, 4) >= (unsigned int)needed) {
      return (unsigned int)needed;
    }
    if (String_Allocate(string, needed) == NULL) {
      FREE(buffer);
    } else {
      *(int *)string->data = (unsigned int)needed - length;
      String_CopyChars(string, (char *)(buffer + 8));
      FREE(buffer);
      if ((int)string->data != -8) {
        return (unsigned int)needed;
      }
    }
  }
  return 0;
}

void String_Substring(String *result, String *source, int start, int end) {
  NameBuffer *source_text;
  int count;
  int length;

  if ((unsigned int)start >= (unsigned int)end || (unsigned int)String_GetLength(source) < (unsigned int)end) {
    result->data = NULL;
  } else {
    source_text = (NameBuffer *)&source->data[(unsigned int)start];
    result->data = NULL;
    count = (unsigned int)end - (unsigned int)start;
    length = (int)String_TextLength(result, source_text->unknown_8);
    if ((unsigned int)count != 0 && (unsigned int)count <= (unsigned int)length) {
      length = count;
    }
    if (String_Allocate(result, length) != NULL) {
      *(int *)result->data = length;
      String_CopyChars(result, source_text->unknown_8);
    }
    if (!1) {
      operator_delete_array((int)source_text->unknown_8);
    }
  }
}

NameBuffer *String_TextLength(String *string, char *text) {
  BrewHelpers *helpers;

  if (text != NULL) {
    helpers = GET_HELPER();
    return (NameBuffer *)helpers->strlen(text);
  }
  return NULL;
}

int String_Destroy(String *string, int free_self) {
  int text;
  int result;

  text = (int)string->data;
  result = FREE(text);
  if (free_self != 0) {
    return operator_delete((int)string);
  }
  return result;
}

int String_DestroyAndFree(int *string, int free_memory) {
  int chars;
  int result;

  String_AssignText((String *)string, (char *)text_er_heap_used_d);
  chars = *string;
  result = FREE(chars);
  if (free_memory != 0) {
    return operator_delete((int)string);
  }
  return result;
}

int ByteString_Destroy(String2 *string, int free_memory) {
  int data;

  string->methods = (int)VectorChannel_array_methods;
  data = string->data;
  if (data != 0) {
    FREE(data);
    string->data = 0;
    data = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)string);
  }
  return data;
}

void Object_SetName(int object, String *name) {
  int copy;
  int copy_text;

  String_CopyConstruct((String *)&copy, name);
  String_Assign((BoundingBox *)(object + 128), &copy);
  copy_text = copy;
  FREE(copy_text);
}

int ParseHex(unsigned char *text, int length) {
  int index;
  unsigned int value;

  index = length - 1;
  value = 0;
  for (; index >= 0; index--) {
    if ((unsigned int)(text[index] - 48) < 11) {
      value = (unsigned int)((double)(text[index] - 48) *
                                 ((double (*)())GET_HELPER()->f_op)(*(const int *)&table_37, *(const int *)&table_38,
                                                                    (double)(unsigned int)(length - index - 1), 9) +
                             (double)value);
    }
    if ((unsigned int)(text[index] - 97) <= 5) {
      value = (unsigned int)((double)(text[index] - 87) *
                                 ((double (*)())GET_HELPER()->f_op)(*(const int *)&table_37, *(const int *)&table_38,
                                                                    (double)(unsigned int)(length - index - 1), 9) +
                             (double)value);
    }
    if ((unsigned int)(text[index] - 65) <= 5) {
      value = (unsigned int)((double)(text[index] - 55) *
                                 ((double (*)())GET_HELPER()->f_op)(*(const int *)&table_37, *(const int *)&table_38,
                                                                    (double)(unsigned int)(length - index - 1), 9) +
                             (double)value);
    }
  }
  return value;
}

char *ParseNextField(char *text, char *field, int *position, int *unused) {
  unsigned char letter;
  int length;

  length = 0;
  while ((letter = *(signed char *)&text[*position]) != 44 && letter != 10) {
    field[length] = letter;
    length++;
    (*position)++;
  }
  (*position)++;
  *(signed char *)((int)field + length - 1) = 0;
  return field;
}

int ParseNextInt(char *text, int *position) {
  char number_text[12];
  unsigned char letter;
  int length;

  length = 0;
  while ((letter = *(signed char *)&text[*position]) != 44 && letter != 10) {
    number_text[length] = letter;
    length++;
    (*position)++;
  }
  (*position)++;
  number_text[length] = 0;
  return ATOI(number_text);
}

int SetNameIfLongEnough(Machine2 *object, char *name) {
  unsigned int length;
  BrewHelpers *helpers;
  Function copy_text;

  length = STRLEN(name) & 255;
  if (length > 1) {
    helpers = GET_HELPER();
    copy_text = helpers->strcpy;
    return copy_text(object->unknown_1a4, name);
  }
  return length;
}

String3 *StringBuffer_Assign(String3 *string, int *text_pointer) {
  int length;
  Buffer *buffer;
  Buffer *new_buffer;
  int text;

  length = *text_pointer;
  if ((unsigned int)length != 0) {
    length = STRLEN((unsigned int)length);
  }
  buffer = string->buffer;
  if (buffer == NULL || (unsigned int)buffer->length_2 < (unsigned int)length) {
    FREE(buffer);
    new_buffer = MALLOC((unsigned int)length + 12);
    string->buffer = new_buffer;
    if (new_buffer != NULL) {
      new_buffer->length_2 = length;
    } else {
      return string;
    }
  }
  string->buffer->length = length;
  text = *text_pointer;
  if (string->buffer != NULL && (int)string->buffer != -8 && text != 0) {
    MEMMOVE(&string->buffer->unknown_8, text, (unsigned int)length);
    *(unsigned char *)((int)string->buffer + string->buffer->length + 8) = 0;
  }
  return string;
}

String **StringManager_Destroy(StringManager *manager, int free_self) {
  int count;
  int i;
  String **result;
  String *string;

  manager->methods = (int)StringManager_methods;
  count = manager->count;
  for (i = 0; i < count; i++) {
    string = manager->result[i];
    if (string != NULL) {
      String_Destroy(string, 1);
    }
  }
  manager->count = 0;
  manager->unknown_8 = (int)Array5_methods;
  result = manager->result;
  if (result != NULL) {
    result = (String **)FREE(result);
    manager->result = NULL;
  }
  if (free_self != 0) {
    return (String **)operator_delete((int)manager);
  }
  return result;
}

int TextBuffer_Destroy(Buffer *buffer, int free_memory) {
  int data;

  buffer->length = (int)Buffer_methods;
  data = buffer->length_2;
  if (data != 0) {
    FREE(data);
    buffer->length_2 = 0;
    data = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)buffer);
  }
  return data;
}

Entry *TextEntry_Create(Entry *entry) {
  if (entry == NULL) {
    entry = (Entry *)operator_new(36);
    if (entry == NULL) {
      entry = NULL;
      return entry;
    }
  }
  entry->unknown_4 = 0;
  entry->unknown_8 = 255;
  String_AssignText((String *)&entry->unknown_4, (char *)default_text);
  entry->fallback = NULL;
  entry->unknown_18 = 0;
  entry->unknown_1c = 0;
  entry->unknown_20 = 0;
  return entry;
}

int TextFile_ReadString(TextFile *file, char *output, unsigned int max_length) {
  int character;
  unsigned short separator;
  unsigned short length;
  int position;

  *(short *)&file->current_character = 0;
  file->token_length = 0;
  do {
    character = TextFile_ReadChar(file);
    *(short *)&file->current_character = character;
    separator = *(short *)&file->current_character;
    switch (separator) {
    case 9:
    case 10:
    case 32:
    case 44:
    case 46:
      if (file->current_character != 13) {
        if (separator != 10) {
          file->line_length = 0;
          file->current_character = 65535;
          break;
        }
      end_of_line:;
        file->line_length = 1;
        file->current_character = 65535;
        break;
      }
    case 13:
      if ((TextFile_ReadChar(file) & 255) != 10) {
        position = file->read_position;
        file->read_position = position - 1;
      }
      goto end_of_line;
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
  } while (*(short *)&file->current_character >= 0);
  output[*(unsigned short *)&file->token_length] = 0;
  return *(unsigned short *)&file->token_length;
}
