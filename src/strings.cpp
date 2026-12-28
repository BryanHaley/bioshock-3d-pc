// Text strings.

#include "bioshock.h"

String *String_Create(String *string, char *chars, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)chars;
  *source = (int)chars;
  string->AssignLimited((ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_Create2(String *string, char *text, NameBuffer *heap) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  string->AssignLimited((ImageSource *)view, (int)heap);
  if (view[2] != 0) {
    operator delete[]((void *)view[1]);
  }
  return string;
}

String *String_CreateBounded(String *string, char *chars, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)chars;
  *source = (int)chars;
  string->AssignLimited((ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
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
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  second_text = (NameBuffer *)second->CStr();
  first_text = (NameBuffer *)first->CStr();
  total_length = (NameBuffer *)((int)second_length + first_length);
  if (string->data == NULL) {
    if (string->Reserve((int)total_length) != 0) {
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
        operator delete[]((void *)(int)first_text);
      }
      if (!0) {
        return string;
      }
    free_second:;
      operator delete[]((void *)(int)second_text);
      return string;
    }
  cleanup:;
    if (!1) {
      operator delete[]((void *)(int)first_text);
      goto free_second;
    }
    return string;
  }
  capacity = *(int *)string->data;
  extra = (int)total_length - capacity;
  if (extra != 0 && extra >= 0) {
    capacity = extra;
  }
  if (string->Reserve(capacity) == 0) {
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
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  buffer[2] = 0;
  buffer[1] = (int)text;
  *buffer = (int)text;
  string->AssignLimited((ImageSource *)buffer, (int)allocator);
  if (buffer[2] != 0) {
    operator delete[]((void *)buffer[1]);
  }
  return string;
}

String *String_CreateFromChars(String *string, char *text, NameBuffer *extra) {
  int text_parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  text_parts[2] = 0;
  text_parts[1] = (int)text;
  *text_parts = (int)text;
  string->AssignLimited((ImageSource *)text_parts, (int)extra);
  if (text_parts[2] != 0) {
    operator delete[]((void *)text_parts[1]);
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
  buffer = (Buffer *)MALLOC((unsigned int)length + 12);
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
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  string->AssignLimited((ImageSource *)view, (int)allocator);
  if (view[2] != 0) {
    operator delete[]((void *)view[1]);
  }
  return string;
}

String *String_CreateFromText2(String *string, char *text, NameBuffer *mode) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)mode);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateFromText3(String *string, char *text, NameBuffer *extra, int flags) {
  int text_parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  text_parts[2] = 0;
  text_parts[1] = (int)text;
  *text_parts = (int)text;
  string->AssignLimited((ImageSource *)text_parts, (int)extra);
  if (text_parts[2] != 0) {
    operator delete[]((void *)text_parts[1]);
  }
  return string;
}

String *String_CreateFromTextA(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateFromTextAlternate(String *string, char *text, NameBuffer *allocator, int unused) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  string->AssignLimited((ImageSource *)view, (int)allocator);
  if (view[2] != 0) {
    operator delete[]((void *)view[1]);
  }
  return string;
}

String *String_CreateFromTextB(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateFromTextC(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateFromTextCopy(String *string, char *text, NameBuffer *allocator) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  string->AssignLimited((ImageSource *)view, (int)allocator);
  if (view[2] != 0) {
    operator delete[]((void *)view[1]);
  }
  return string;
}

String *String_CreateFromTextD(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateFromTextE(String *string, char *text, NameBuffer *max_length, int unused) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateFromTextF(String *string, char *text, NameBuffer *max_length) {
  int parts[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  parts[2] = 0;
  parts[1] = (int)text;
  *parts = (int)text;
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateFromTextRef(String *string, ImageSource *text, NameBuffer *max_length) {
  int parts[3];
  char *chars;

  if (string == NULL) {
    string = (String *)operator new(4);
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
  string->AssignLimited((ImageSource *)parts, (int)max_length);
  if (parts[2] != 0) {
    operator delete[]((void *)parts[1]);
  }
  return string;
}

String *String_CreateLimited(String *string, char *text, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateLimited2(String *string, char *chars, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)chars;
  *source = (int)chars;
  string->AssignLimited((ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateLimited2_2(String *string, char *text, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateLimited3(String *string, char *text, NameBuffer *max_length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)max_length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateLimited4(String *string, char *text, NameBuffer *limit) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)limit);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateWithFlags(String *string, char *text, NameBuffer *heap, int flags) {
  int view[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  view[2] = 0;
  view[1] = (int)text;
  *view = (int)text;
  string->AssignLimited((ImageSource *)view, (int)heap);
  if (view[2] != 0) {
    operator delete[]((void *)view[1]);
  }
  return string;
}

String *String_CreateWithLength(String *string, char *text, NameBuffer *length) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)length);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateWithMode(String *string, char *text, NameBuffer *options, int mode) {
  int source[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  source[2] = 0;
  source[1] = (int)text;
  *source = (int)text;
  string->AssignLimited((ImageSource *)source, (int)options);
  if (source[2] != 0) {
    operator delete[]((void *)source[1]);
  }
  return string;
}

String *String_CreateWithText(String *string, char *text, NameBuffer *allocator) {
  int buffer[3];

  if (string == NULL) {
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  buffer[2] = 0;
  buffer[1] = (int)text;
  *buffer = (int)text;
  string->AssignLimited((ImageSource *)buffer, (int)allocator);
  if (buffer[2] != 0) {
    operator delete[]((void *)buffer[1]);
  }
  return string;
}

NameBuffer *String::Allocate(int length) {
  int block;

  block = (int)MALLOC(length + 12);
  data = (char *)block;
  if (block != 0) {
    AT(int, block, 4) = length;
    return (NameBuffer *)1;
  }
  return NULL;
}

String *String::Append(String *other) {
  NameBuffer *other_text;
  int other_length;
  int old_data;
  int data;
  int new_length;

  other_text = (NameBuffer *)other->CStr();
  other_length = (int)TextLength((char *)other_text);
  old_data = (int)this->data;
  if (old_data == 0) {
    if (Allocate(other_length) != NULL) {
      data = (int)this->data;
      *(int *)data = 0;
      new_length = other_length;
    } else {
      new_length = 0;
    }
  } else {
    new_length = *(int *)old_data + other_length;
    if ((unsigned int)AT(int, old_data, 4) < (unsigned int)new_length) {
      if (Allocate(new_length) == NULL) {
        FREE(old_data);
        new_length = 0;
      } else {
        *(int *)this->data = (unsigned int)new_length - other_length;
        CopyChars((char *)(old_data + 8));
        FREE(old_data);
        if ((int)this->data == -8) {
          new_length = 0;
        }
      }
    }
  }
  if ((unsigned int)new_length == 0) {
    if (!1) {
    free_text:;
      operator delete[]((void *)(int)other_text);
    }
  } else {
    if (this->data != NULL && (int)this->data != -8 && other_text != NULL) {
      MEMMOVE(&this->data[*(int *)this->data + 8], other_text, other_length);
      *(unsigned char *)((int)this->data + (*(int *)this->data + other_length) + 8) = 0;
    }
    *(int *)this->data = new_length;
    if (0) {
      goto free_text;
    }
  }
  return this;
}

BoundingBox *BoundingBox::StringAssign(int *source) {
  int length;
  int buffer;

  if ((int)this != (int)source) {
    length = *source;
    if ((unsigned int)length != 0) {
      length = *(int *)length;
    }
    buffer = (int)low;
    if (buffer == 0 || (unsigned int)AT(int, buffer, 4) < (unsigned int)length) {
      FREE(buffer);
      if (((String *)this)->Allocate(length) == NULL) {
        return this;
      }
    }
    *(int *)low = length;
    ((String *)this)->CopyChars((char *)(*source + 8));
  }
  return this;
}

NameBuffer *String::AssignLimited(ImageSource *source, int max_length) {
  int length;
  NameBuffer *is_allocated;
  char *chars;

  length = (int)TextLength((char *)source->chars);
  if ((unsigned int)max_length != 0 && (unsigned int)max_length <= (unsigned int)length) {
    length = max_length;
  }
  is_allocated = Allocate(length);
  if (is_allocated != NULL) {
    *(int *)data = length;
    chars = (char *)source->chars;
    return (NameBuffer *)CopyChars(chars);
  }
  return is_allocated;
}

String3 *String::AssignText(char *text) {
  char *source;
  String3 *result;

  source = text;
  result = StringBuffer_Assign((String3 *)this, (int *)&source);
  if (!1) {
    operator delete[]((void *)(int)text);
  }
  return result;
}

int String::CStr() {
  if (data != NULL) {
    return (int)&data[8];
  }
  return (int)data;
}

int String::Capacity() {
  if (data != NULL) {
    return AT(int, data, 4);
  }
  return (int)data;
}

int String_CopyBytes(char *target, char *source, NameBuffer *size) { return MEMMOVE(target, source, size); }

int String::CopyChars(char *chars) {
  int data;

  data = (int)this->data;
  switch (data) {
  default:
    if (chars != NULL) {
      String_CopyBytes((char *)(data + 8), chars, (NameBuffer *)*(int *)data);
      this->data[*(int *)this->data + 8] = 0;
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
    string = (String *)operator new(4);
    if (string == NULL) {
      string = NULL;
      return string;
    }
  }
  string->data = NULL;
  length = string->GetTextLength(source);
  if (string->Allocate(length) != NULL) {
    *(int *)string->data = length;
    buffer = (int)source->data;
    string->CopyChars((char *)(buffer + 8));
  }
  return string;
}

int String::Equals(String *other) {
  NameBuffer *length;

  if (CStr() != 0) {
    length = (NameBuffer *)GetLength();
    if ((int)length == GetTextLength(other) && STRCMP(&data[8], &other->data[8]) == 0) {
      return 1;
    }
  }
  return 0;
}

int String::Find(char *text, int start) {
  int length;
  int match;
  int data;
  int index;

  length = GetLength();
  if ((unsigned int)length < (unsigned int)((int)TextLength(text) + start)) {
    index = -1;
    if (!1) {
    free_text:;
      operator delete[]((void *)(int)text);
    }
  } else {
    match = STRSTR(&this->data[start + 8], text);
    if (match != 0) {
      data = (int)this->data;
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

int String::GetLength() {
  if (data != NULL) {
    return *(int *)data;
  }
  return (int)data;
}

int String::GetText() {
  if (data != NULL) {
    return (int)&data[8];
  }
  return (int)data;
}

int String::GetTextLength(String *string) {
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
                        ((double (*)(...))GET_HELPER()->f_op)(*&table_39, *&table_40,
                                                              (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
    if ((unsigned int)(text[index] - 97) <= 5) {
      value = (int)((double)(text[index] - 87) *
                        ((double (*)(...))GET_HELPER()->f_op)(*&table_39, *&table_40,
                                                              (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
    if ((unsigned int)(text[index] - 65) <= 5) {
      value = (int)((double)(text[index] - 55) *
                        ((double (*)(...))GET_HELPER()->f_op)(*&table_39, *&table_40,
                                                              (double)(unsigned int)(length - index - 1), 9) +
                    (double)value);
    }
  }
  return value * sign;
}

int String::Reserve(int length) {
  int buffer;
  int new_buffer;
  int needed;

  buffer = (int)data;
  if (buffer == 0) {
    if (Allocate(length) != NULL) {
      new_buffer = (int)data;
      *(int *)new_buffer = 0;
      return length;
    }
  } else {
    needed = *(int *)buffer + length;
    if ((unsigned int)AT(int, buffer, 4) >= (unsigned int)needed) {
      return (unsigned int)needed;
    }
    if (Allocate(needed) == NULL) {
      FREE(buffer);
    } else {
      *(int *)data = (unsigned int)needed - length;
      CopyChars((char *)(buffer + 8));
      FREE(buffer);
      if ((int)data != -8) {
        return (unsigned int)needed;
      }
    }
  }
  return 0;
}

void String::Substring(String *source, int start, int end) {
  NameBuffer *source_text;
  int count;
  int length;

  if ((unsigned int)start >= (unsigned int)end || (unsigned int)source->GetLength() < (unsigned int)end) {
    data = NULL;
  } else {
    source_text = (NameBuffer *)&source->data[(unsigned int)start];
    data = NULL;
    count = (unsigned int)end - (unsigned int)start;
    length = (int)TextLength(source_text->unknown_8);
    if ((unsigned int)count != 0 && (unsigned int)count <= (unsigned int)length) {
      length = count;
    }
    if (Allocate(length) != NULL) {
      *(int *)data = length;
      CopyChars(source_text->unknown_8);
    }
    if (!1) {
      operator delete[]((void *)(int)source_text->unknown_8);
    }
  }
}

NameBuffer *String::TextLength(char *text) {
  BrewHelpers *helpers;

  if (text != NULL) {
    helpers = (BrewHelpers *)GET_HELPER();
    return (NameBuffer *)helpers->strlen(text);
  }
  return NULL;
}

void String_Destroy(String *string, int free_self) {
  int text;
  int result;

  text = (int)string->data;
  result = FREE(text);
  if (free_self != 0) {
    operator delete((void *)(int)string);
    return;
  }
  return;
}

void String_DestroyAndFree(int *string, int free_memory) {
  int chars;
  int result;

  ((String *)string)->AssignText((char *)text_er_heap_used_d);
  chars = *string;
  result = FREE(chars);
  if (free_memory != 0) {
    operator delete((void *)(int)string);
    return;
  }
  return;
}

void VectorChannel_array::Destroy(int free_memory) {
  int data;

  unknown_0 = (int)VectorChannel_array_methods;
  data = this->data;
  if (data != 0) {
    FREE(data);
    this->data = 0;
    data = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Object_SetName(int object, String *name) {
  int copy;
  int copy_text;

  String_CopyConstruct((String *)&copy, name);
  ((BoundingBox *)(object + 128))->StringAssign(&copy);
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
                                 ((double (*)(...))GET_HELPER()->f_op)(*&table_37, *&table_38,
                                                                       (double)(unsigned int)(length - index - 1), 9) +
                             (double)value);
    }
    if ((unsigned int)(text[index] - 97) <= 5) {
      value = (unsigned int)((double)(text[index] - 87) *
                                 ((double (*)(...))GET_HELPER()->f_op)(*&table_37, *&table_38,
                                                                       (double)(unsigned int)(length - index - 1), 9) +
                             (double)value);
    }
    if ((unsigned int)(text[index] - 65) <= 5) {
      value = (unsigned int)((double)(text[index] - 55) *
                                 ((double (*)(...))GET_HELPER()->f_op)(*&table_37, *&table_38,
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

int Entity::SetNameIfLongEnough(char *name) {
  unsigned int length;
  BrewHelpers *helpers;
  Function copy_text;

  length = STRLEN(name) & 255;
  if (length > 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    copy_text = helpers->strcpy;
    return copy_text(((char *)((int)this + 420)), name);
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
    new_buffer = (Buffer *)MALLOC((unsigned int)length + 12);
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

void StringManager::Destroy(int free_self) {
  int count;
  int i;
  String **result;
  String *string;

  unknown_0 = (int)StringManager_methods;
  count = this->count;
  for (i = 0; i < count; i++) {
    string = this->result[i];
    if (string != NULL) {
      String_Destroy(string, 1);
    }
  }
  this->count = 0;
  unknown_8 = (int)Array5_methods;
  result = this->result;
  if (result != NULL) {
    result = (String **)FREE(result);
    this->result = NULL;
  }
  if (free_self != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Buffer::TextBufferDestroy(int free_memory) {
  int data;

  length = (int)Buffer_methods;
  data = length_2;
  if (data != 0) {
    FREE(data);
    length_2 = 0;
    data = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

TextEntry *TextEntry_Create(TextEntry *entry) {
  if (entry == NULL) {
    entry = (TextEntry *)(Entry *)operator new(36);
    if (entry == NULL) {
      entry = NULL;
      return entry;
    }
  }
  entry->unknown_4 = 0;
  entry->unknown_8 = 255;
  ((String *)&entry->unknown_4)->AssignText((char *)default_text);
  entry->fallback = NULL;
  entry->unknown_18 = 0;
  entry->unknown_1c = 0;
  entry->unknown_20 = 0;
  return entry;
}

int TextFile::ReadString(char *output, unsigned int max_length) {
  int character;
  unsigned short separator;
  unsigned short length;
  int position;

  *(short *)&current_character = 0;
  token_length = 0;
  do {
    character = ReadChar();
    *(short *)&current_character = character;
    separator = *(short *)&current_character;
    switch (separator) {
    case 9:
    case 10:
    case 32:
    case 44:
    case 46:
      if (current_character != 13) {
        if (separator != 10) {
          line_length = 0;
          current_character = 65535;
          break;
        }
      end_of_line:;
        line_length = 1;
        current_character = 65535;
        break;
      }
    case 13:
      if ((ReadChar() & 255) != 10) {
        position = read_position;
        read_position = position - 1;
      }
      goto end_of_line;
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
  } while (*(short *)&current_character >= 0);
  output[*(unsigned short *)&token_length] = 0;
  return *(unsigned short *)&token_length;
}
