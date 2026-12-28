// Tips and tutorial messages.

#include "bioshock.h"

ControlsScreen::ControlsScreen() {
  int file[68];
  char text[1000];

  GetApp()->game->text->ResetScroll();
  TextFile_Create((TextFile *)file);
  if (((TextFile *)file)->Open("controls.txt") != NULL) {
    STRCPY(text, file[2]);
    *(signed char *)((int)text + STRLEN(text) - 8) = 0;
    GetApp()->game->text->WrapText(text, 200);
  }
  ((TextFile *)file)->Destroy(0);
}

HelpText::HelpText() {
  message_count = 0;
  show_timer = 0;
  total_count = 0;
  queue_timer = 0;
  page_index = 0;
}

void HelpText::LoadMessages(unsigned int level_number) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char text[500];
    char file_name[152];
    int general_file[68];
    int level_file[68];
  } together;
  auto &text = together.text;
  auto &file_name = together.file_name;
  auto &general_file = together.general_file;
  auto &level_file = together.level_file;
#else
  int level_file[68];
  int general_file[68];
  char file_name[152];
  char text[500];
#endif
  int general_count;
  int i;
  int level_count;
  int j;
  App *app;
  signed char narrow;
  int max_width;
  short entry;

  general_count = 0;
  TextFile_Create((TextFile *)level_file);
  TextFile_Create((TextFile *)general_file);
  STRCPY(file_name, "General_text.txt");
  if (((TextFile *)general_file)->Open(file_name) != NULL) {
    general_count = (short)(int)((TextFile *)general_file)->ReadInt();
    text_page = general_count + 1;
    for (i = 0; i < general_count; i = (i + 1) & 255) {
      ((TextFile *)general_file)->ReadInt();
      ((TextFile *)general_file)->ReadLine(text, 500);
      *(unsigned char *)((int)this + message_count * 501 + 500) =
          (signed char)WrapText(text, AT(short, this, 25052), 180);
      message_count++;
    }
  }
  switch (level_number) {
  default:
    break;
  case 0:
    STRCPY(file_name, "GMessagesLevel1a.txt");
    break;
  case 1:
    STRCPY(file_name, "GMessagesLevel1b.txt");
    break;
  case 2:
    STRCPY(file_name, "GMessagesLevel2a.txt");
    break;
  case 3:
    STRCPY(file_name, "GMessagesLevel2b.txt");
    break;
  case 4:
    STRCPY(file_name, "GMessagesLevel3a.txt");
    break;
  case 5:
    STRCPY(file_name, "GMessagesLevel3b.txt");
    break;
  case 6:
    STRCPY(file_name, "GMessagesLevel2a.txt");
    break;
  }
  if (((TextFile *)level_file)->Open(file_name) != NULL) {
    level_count = (int)((TextFile *)level_file)->ReadInt();
    for (j = message_count & 255; general_count + (short)level_count > j; j = (j + 1) & 255) {
      ((TextFile *)level_file)->ReadInt();
      ((TextFile *)level_file)->ReadLine(text, 500);
      app = GetApp();
      narrow = app->game->level_number == 1;
      if (app->game->level_number == 1) {
        entry = AT(short, this, 25052);
        narrow = message_count == general_count + 1;
        if (message_count == general_count + 1) {
          goto next_step;
        }
      }
      entry = AT(short, this, 25052);
      max_width = 180;
    next_step:;
      if (narrow) {
        max_width = 160;
      }
      *(unsigned char *)((int)this + message_count * 501 + 500) = (signed char)WrapText(text, entry, max_width);
      message_count++;
    }
    total_count = message_count;
  }
  ((TextFile *)general_file)->Destroy(0);
  ((TextFile *)level_file)->Destroy(0);
}

int HelpText::ReadWord(char *text, char *word, Lengths *lengths, unsigned short *position) {
  unsigned int index;
  unsigned char character;
  int length;

  index = *position;
  length = 0;
  while (lengths->unknown_0 > index) {
    character = *(signed char *)&text[index];
    switch (character) {
    case 92:
      if (lengths->unknown_0 - 1 != index && text[index + 1] == 110) {
        break;
      }
    default:
      word[length] = character;
      index = (index + 1) & -65537;
      length = (length + 1) & 255;
      continue;
    case 32:
      break;
    }
    break;
  }
  *(short *)position = index;
  word[length] = 0;
  return length;
}

void BoneAnimation::Show() {
  BoneAnimation *self;

  self = this;
  self->Method5(clip_index, 0, 0, 0);
}

void HelpText::ShowHint(int hint_id) {
  Hint *hint;
  unsigned int i;
  App *app;
  int screen_height;

  if (show_timer > 0) {
    hint = (Hint *)(hint_id * 501 + (int)this);
    for (i = 0; hint->unknown_1f4 > i; i = (i + 1) & 255) {
      app = GetApp();
      screen_height = app->game->renderer->GetHeight();
      GetApp()->game->level->hints->Show((Prop *)(char *)((int)hint + 25 * i * 4), 20,
                                         (short)(11 * i + screen_height - 40), 2, 10, 1);
    }
  }
}

void HelpText::ShowTip(int tip_id) {
  Tip *tip;
  int i;
  App *app;
  ScreenHeight *screen_height;

  tip = (Tip *)(tip_id * 501 + (int)this);
  for (i = 0; AT(unsigned char, tip, -1) > i; i = (short)(i + 1)) {
    app = GetApp();
    screen_height = (ScreenHeight *)app->game->renderer->GetHeight();
    GetApp()->game->level->hints->Show((Prop *)(char *)((int)tip + 25 * i * 4), 20,
                                       (short)((int)screen_height + i * 11 - 70), 2, 16, 1);
  }
}

// Splits a help message into lines that fit on screen.
int HelpText::WrapText(char *text, int entry, unsigned int max_width) {
  short position;
  Lengths lengths;
  char space[4];
  char line[1600];
  char word[252];
  LineWidth4 *line_width;
  int word_count;
  int line_count;
  EntryLines *entry_lines;
  int clear_index;
  unsigned int char_index;
  Font *font;
  int word_width;
  unsigned short break_position;
  int new_width;
  int force_break;
  BrewHelpers *helpers;
  Function concat;
  int break_offset;
  int wrap_offset;
  int extra_offset;
  int last_offset;

  space[1] = 0;
  *space = 32;
  line_width = NULL;
  word_count = 0;
  line_count = 0;
  MEMSET(line, 0, 1600);
  MEMSET(word, 0, 250);
  *(short *)&lengths = ((short (*)(...))GET_HELPER()->strlen)(text);
  *line = 0;
  entry_lines = (EntryLines *)(entry * 501 + (int)this);
  clear_index = 0;
  do {
    *(unsigned char *)((int)entry_lines + 25 * clear_index * 4) = 0;
    clear_index = (signed char)(clear_index + 1);
  } while (clear_index < 5);
  position = 0;
  force_break = 0;
  for (; (unsigned short)position <= lengths.unknown_0; position = (unsigned short)position + 1) {
    word_width = 0;
    char_index = 0;
    lengths.unknown_4 = ReadWord(text, word, &lengths, (unsigned short *)&position);
    for (; char_index < *(unsigned int *)&lengths.unknown_4 && word[char_index] != 0;
         char_index = (char_index + 1) & 255) {
      font = GetApp()->game->small_font;
      word_width = GetApp()->game->text->GetCharWidth(font, word[char_index]) + word_width;
    }
    word_count = (word_count + 1) & -65537;
    if (text[(unsigned short)position] == 92) {
      break_position = position;
      if (word_count == 0) {
        *(unsigned char *)((int)entry_lines + 25 * line_count * 4) = 0;
        line_count = (line_count + 1) & -65537;
      } else {
        word_count = 0;
        force_break = 1;
      }
      position = break_position + 1;
    }
    new_width = (int)line_width + word_width;
    if ((unsigned int)(new_width + word_count * 5) <= max_width) {
      STRCAT(line, word);
      if (force_break == 0) {
        helpers = (BrewHelpers *)GET_HELPER();
        concat = helpers->strcat;
        concat(line, space);
      }
      line_width = (LineWidth4 *)((unsigned int)((new_width + 1) << 16) >> 16);
      if (force_break == 1) {
        break_offset = 25 * line_count;
        *(unsigned char *)((int)entry_lines + break_offset * 4) = 0;
        STRCPY((int)entry_lines + break_offset * 4, line);
        line_count = (line_count + 1) & -65537;
        *line = 0;
        word_count = 0;
        line_width = NULL;
        force_break = 0;
      }
    } else {
      wrap_offset = 25 * line_count;
      *(unsigned char *)((int)entry_lines + wrap_offset * 4) = 0;
      STRCPY((int)entry_lines + wrap_offset * 4, line);
      *line = 0;
      STRCPY(line, word);
      STRCAT(line, space);
      line_width = (LineWidth4 *)((unsigned int)((word_width + 1) << 16) >> 16);
      if (force_break == 1) {
        line_count = (line_count + 1) & -65537;
        extra_offset = 25 * line_count;
        *(unsigned char *)((int)entry_lines + extra_offset * 4) = 0;
        STRCPY((int)entry_lines + extra_offset * 4, line);
        *line = 0;
        force_break = 0;
      }
      line_count = (line_count + 1) & -65537;
      word_count = 1;
    }
    if ((unsigned short)position == lengths.unknown_0) {
      last_offset = 25 * line_count;
      *(unsigned char *)((int)entry_lines + last_offset * 4) = 0;
      STRCPY((int)entry_lines + last_offset * 4, line);
      line_count = (line_count + 1) & -65537;
    }
  }
  return line_count & 255;
}

void HelpText::Clear() {
  show_timer = 0;
  page_index = 0;
  queue_timer = 0;
  queued_count = 0;
}

void HelpText::DrawOverlay() {
  unsigned int i;
  App *app;
  int screen_height;
  short queued_count;
  unsigned int j;
  App *app2;
  QueueScreenHeight *queue_screen_height;
  unsigned short height_offset;

  if (show_timer > 0) {
    height_offset = 110;
    if (queue_timer > 0) {
      height_offset = 200;
      if (AT(int, AT(int, AT(int, AT(int, ((Function)AT(int, GET_HELPER(), 192))(), 32), 492), 20), 64) != 0) {
        height_offset = 255;
      }
    }
    for (i = 0; *(unsigned char *)((int)this + page_index * 501 + 500) > i; i = (i + 1) & 255) {
      app = (App *)((Function)AT(int, GET_HELPER(), 192))();
      screen_height = app->game->renderer->GetHeight();
      ((HintText *)AT(int, AT(int, AT(int, ((Function)AT(int, GET_HELPER(), 192))(), 32), 492), 88))
          ->Show((Prop *)(char *)(page_index * 501 + (int)this + 25 * i * 4), 20,
                 (short)(11 * i + (screen_height - height_offset)), 2, 16, 1);
    }
  }
  if (queue_timer > 0) {
    queued_count = this->queued_count;
    if (queued_count > 0) {
      for (j = 0; *(unsigned char *)((int)this + *(short *)((int)this + queue_index * 2 + 25070) * 501 + 500) > j;
           j = (j + 1) & 255) {
        app2 = (App *)((Function)AT(int, GET_HELPER(), 192))();
        queue_screen_height = (QueueScreenHeight *)app2->game->renderer->GetHeight();
        ((HintText *)AT(int, AT(int, AT(int, ((Function)AT(int, GET_HELPER(), 192))(), 32), 492), 88))
            ->Show((Prop *)(char *)(25 * j * 4 + (*(short *)((int)this + queue_index * 2 + 25070) * 501 + (int)this)),
                   20, (short)(j * 11 + (int)queue_screen_height - 100), 2, 16, 1);
      }
    }
  }
}

void HelpText::DrawPage(Prop *title, Prop *text, int layout) {
  BrewHelpers *helpers;
  App *app;
  int screen_height;
  App *app2;
  int screen_width;
  App *app3;
  int y;
  App *app4;
  int x;
  HintText *drawer;
  App *app5;
  App *app6;
  App *app7;
  int half_height;
  App *app8;
  int half_width;
  App *app9;
  App *app10;
  unsigned int i;
  App *app11;
  int list_height;
  App *app12;
  int list_width;
  unsigned int j;
  App *app13;
  int second_height;
  App *app14;
  int second_width;
  unsigned int k;
  App *app15;
  int third_height;
  App *app16;
  int third_width;
  App *app17;
  int font;
  int style;
  unsigned int m;
  App *app18;
  int last_height;
  App *app19;
  int last_width;

  helpers = (BrewHelpers *)GET_HELPER();
  if (layout == 2) {
    app = helpers->GetAppInstance();
    screen_height = app->game->renderer->GetHeight();
    app2 = GetApp();
    screen_width = app2->game->renderer->GetWidth();
    GetApp()->game->level->hints->Show(title, (short)((screen_width >> 1) - 70), (short)((screen_height >> 1) + 12), 2,
                                       13, 0);
    app3 = GetApp();
    y = (short)((app3->game->renderer->GetHeight() >> 1) + 26);
    app4 = GetApp();
    x = (short)((app4->game->renderer->GetWidth() >> 1) - 70);
    drawer = GetApp()->game->level->hints;
  draw_second_line:;
    font = 16;
    style = 0;
    drawer->Show(text, x, y, 2, font, style);
  } else if (layout == 9) {
    app5 = helpers->GetAppInstance();
    y = (short)(app5->game->renderer->GetHeight() >> 1);
    app6 = GetApp();
    x = (short)((app6->game->renderer->GetWidth() >> 1) + 20);
    style = 0;
    font = 13;
    drawer = GetApp()->game->level->hints;
  draw_title:;
    text = title;
    drawer->Show(text, x, y, 2, font, style);
  } else if (layout == 3) {
    app7 = helpers->GetAppInstance();
    half_height = app7->game->renderer->GetHeight();
    app8 = GetApp();
    half_width = app8->game->renderer->GetWidth();
    GetApp()->game->level->hints->Show(title, (short)((half_width >> 1) + 20), (short)(half_height >> 1), 2, 13, 0);
    if (GetApp()->game->level->unknown_2bc != 0) {
      app9 = GetApp();
      y = (short)((app9->game->renderer->GetHeight() >> 1) + 15);
      app10 = GetApp();
      x = (short)((app10->game->renderer->GetWidth() >> 1) + 30);
      drawer = GetApp()->game->level->hints;
      goto draw_second_line;
    }
  } else if (layout == 5) {
    for (i = 0; *(unsigned char *)((int)this + text_page * 501 - 1) > i; i = (i + 1) & 255) {
      app11 = GetApp();
      list_height = app11->game->renderer->GetHeight();
      app12 = GetApp();
      list_width = app12->game->renderer->GetWidth();
      GetApp()->game->level->hints->Show((Prop *)(char *)(text_page * 501 + (int)this + 25 * i * 4 - 501),
                                         (short)((list_width >> 1) + 10), (short)(i * 16 - i + (list_height >> 1)), 2,
                                         16, 1);
    }
  } else if (layout == 6) {
    for (j = 0; *(unsigned char *)((int)this + text_page * 501 + 500) > j; j = (j + 1) & 255) {
      app13 = GetApp();
      second_height = app13->game->renderer->GetHeight();
      app14 = GetApp();
      second_width = app14->game->renderer->GetWidth();
      GetApp()->game->level->hints->Show((Prop *)(char *)(text_page * 501 + (int)this + 25 * j * 4),
                                         (short)((second_width >> 1) + 10), (short)(j * 16 - j + (second_height >> 1)),
                                         2, 16, 1);
    }
  } else if (layout == 7) {
    for (k = 0; *(unsigned char *)((int)this + text_page * 501 + 1001) > k; k = (k + 1) & 255) {
      app15 = GetApp();
      third_height = app15->game->renderer->GetHeight();
      app16 = GetApp();
      third_width = app16->game->renderer->GetWidth();
      GetApp()->game->level->hints->Show((Prop *)(char *)((int)this + text_page * 501 + 25 * k * 4 + 501),
                                         (short)((third_width >> 1) + 10), (short)(k * 16 - k + (third_height >> 1)), 2,
                                         16, 1);
    }
  } else {
    if (layout == 1 && show_timer <= 0) {
      app17 = helpers->GetAppInstance();
      y = (short)(app17->game->renderer->GetHeight() - 40);
      style = 1;
      font = 18;
      drawer = GetApp()->game->level->hints;
      x = 20;
      goto draw_title;
    }
    if (layout != 8) {
      return;
    }
    for (m = 0; *(unsigned char *)((int)this + text_page * 501 - 1) > m; m = (m + 1) & 255) {
      app18 = GetApp();
      last_height = app18->game->renderer->GetHeight();
      app19 = GetApp();
      last_width = app19->game->renderer->GetWidth();
      GetApp()->game->level->hints->Show((Prop *)(char *)(text_page * 501 + (int)this + 25 * m * 4 - 501),
                                         (short)((last_width >> 1) + 10), (short)(m * 16 - m + (last_height >> 1)), 2,
                                         16, 1);
    }
  }
}

int HelpText::GetPageNumber() { return page_index + 1; }

int HelpText::QueueTip(int message) {
  short count;
  int tip;
  int index;

  if (message == 25) {
    GetApp()->game->level->unknown_158 = 1;
  }
  count = queued_count;
  tip = message - 1;
  index = 0;
  while (count > index) {
    if (*(short *)((int)this + index * 2 + 25070) != tip) {
      index = (short)(index + 1);
      continue;
    }
    return index;
  }
  *(short *)((int)this + count * 2 + 25070) = tip;
  queued_count = *(unsigned short *)&queued_count + 1;
  if (*(unsigned short *)&queued_count == 1) {
    queue_timer = 60;
    return 60;
  }
  return *(unsigned short *)&queued_count;
}

int HelpText::Show(int duration, int message) {
  show_timer = duration;
  page_index = message - 1;
  return (int)this + 24576;
}

int HelpText::Update() {
  short queue_timer;
  short count;
  unsigned short index;

  if (show_timer > 0) {
    show_timer--;
  }
  queue_timer = this->queue_timer;
  if (queue_timer > 0) {
    count = queued_count;
    if (count > 0) {
      this->queue_timer = queue_timer - 1;
      return (int)this + 24832;
    }
    return (int)this + 24832;
  }
  index = queue_index;
  queue_index = index + 1;
  this->queue_timer = 60;
  if ((short)(index + 1) >= queued_count) {
    this->queue_timer = 0;
    queued_count = 0;
    queue_index = 0;
  }
  return (int)this + 24832;
}

void HelpText::Destroy(int should_free) {
  if (should_free == 0) {
    return;
  }
  operator delete((void *)(int)this);
  return;
}

HintText::HintText() {
  int i;
  Line *line;

  unknown_1288 = 0;
  for (i = 0; unknown_0 > i; i++) {
    line = (Line *)((int)this + 79 * i * 4);
    line->time_left = 0;
    line->y = 50;
    line->x = 50;
    line->font = 10;
    line->flags = 0;
  }
}

int HintText::Draw() {
  char text[100];
  unsigned int index;
  Line *line;

  index = 0;
  do {
    line = (Line *)((int)this + 79 * index * 4);
    if (line->time_left > 0) {
      SPRINTF(text, "%s", line->text);
      GetApp()->game->text->DrawText(text, line->x, line->y, line->font, line->flags);
    }
    index = (index + 1) & 255;
  } while (index < 15);
  return 1;
}

int HintText::Show(Prop *text, int x, int y, int duration, int font, int flags) {
  int index;
  Line *line;
  short line_y;
  int time_left;

  index = 0;
  do {
    line = (Line *)((int)this + 79 * index * 4);
    if (STRCMP(line->text, text) != 0) {
      line_y = line->y;
      if (line_y != y) {
        time_left = line->time_left;
        if (time_left <= 0) {
          STRCPY((int)this + 79 * index * 4 + 4, text);
        fill_line:;
          line->time_left = duration;
          line->x = x;
          line->y = y;
          line->font = (signed char)font;
          line->flags = flags;
          return (int)&line->text[252];
        }
        goto next_line;
      }
    }
    STRCPY((int)this + 79 * index * 4 + 4, text);
    goto fill_line;
  next_line:;
    index++;
  } while (index < 15);
  return time_left;
}

int HintText::Update() {
  int index;
  Line *line;
  int time_left;

  index = 0;
  do {
    line = (Line *)((int)this + 79 * index * 4);
    time_left = line->time_left;
    index++;
    if (time_left > 0) {
      line->time_left = time_left - 1;
    } else {
      line->time_left = 0;
    }
  } while (index < 15);
  return 1;
}

HintText::~HintText() {}

void EntryTable::Add(char *text, int count) {
  int index;
  PickupMessage *entry;

  index = 0;
  do {
    if (*(int *)((int)this + index * 508 + 512) <= 0) {
      entry = (PickupMessage *)((int)this + index * 508);
      STRCPY(entry->text, text);
      entry->count = count;
      entry->timer = 20;
      return;
    }
    index++;
  } while (index < 5);
}

int EntryTable::Draw() {
  char line[100];
  unsigned int index;
  PickupMessage *entry;
  short row;

  index = 0;
  row = 0;
  do {
    entry = (PickupMessage *)((int)this + index * 508);
    if (entry->timer > 0) {
      if (STRCMP(entry->text, "Emergency Access Key") == 0) {
        row = 2;
      }
      row = (short)((unsigned short)row + 1);
      if (STRCMP(entry->text, empty_text) != 0) {
        if (STRCMP(entry->text, "Audio Diary") == 0) {
          SPRINTF(line, "Picked up a Diary (1)");
        } else {
          SPRINTF(line, "Collected %s (%d) ", entry->text, entry->count);
        }
        GetApp()->game->level->hints->Show((Prop *)line, (short)(x - 35), (short)(11 * row + y), 20, 2, 0);
      }
    }
    index = (index + 1) & 255;
  } while (index < 5);
  return 1;
}

int EntryTable::Update() {
  int index;
  PickupMessage *entry;
  int timer;

  index = 0;
  do {
    entry = (PickupMessage *)((int)this + index * 508);
    timer = entry->timer;
    index++;
    if (timer > 0) {
      entry->timer = timer - 1;
    } else {
      entry->timer = 0;
    }
  } while (index < 5);
  return 1;
}

void EntryTable::Destroy(int free_memory) {
  if (free_memory == 0) {
    return;
  }
  operator delete((void *)(int)this);
  return;
}

int MessageQueue_Deliver(Queue *queue, int *target, Message *message) {
  return VCALL(target, ENTITY_HANDLE_MESSAGE)(target, message);
}

void MessageQueue_Update(Queue *queue) {
  int now;
  unsigned int i;
  Entry *entry;
  unsigned int j;
  Entries3 *entries;
  Message *moved;

  now = AEE_GETUPTIMEMS();
  for (i = 0; queue->unknown_8 > i; i = (i + 1) & 255) {
    entry = (Entry *)((int)queue->entries + i * 4);
    if (entry->message->unknown_c <= now) {
      MessageQueue_Deliver(queue, (int *)entry->message->unknown_4, entry->message);
      for (j = i + 1; queue->unknown_8 > j; j = j + 1) {
        entries = queue->entries;
        moved = (Message *)*(int *)((int)entries + j * 4);
        *(int *)((int)entries + j * 4 - 4) = (int)moved;
      }
      *(int *)&queue->unknown_8 = *(int *)&queue->unknown_8 - 1;
    }
  }
}

void Countdown_ResetAndDestroy(HackingTile *countdown, int free_memory) {
  int *mode;

  countdown->is_blink_on = 0;
  countdown->unknown_38 = 60;
  countdown->unknown_3c = 0;
  mode = (int *)((int)countdown + 72);
  *mode = 2;
  if (free_memory == 0) {
    return;
  }
  operator delete((void *)(int)countdown);
  return;
}

EntryTable::EntryTable() {
  int i;
  int *count_field;

  *(short *)&y = 50;
  *(short *)&x = 50;
  count_field = (int *)((int)this + 2548);
  *count_field = 0;
  for (i = 0; unknown_4 > i; i++) {
    *(int *)((int)this + i * 508 + 512) = 0;
  }
}

Prop *Prop::GetDiaryTitle(unsigned int entry, unsigned int level_number) {
  switch (level_number) {
  default:
    return this;
  case 0:
  case 1:
    if (entry == 1) {
      return (Prop *)"NEW YEAR'S EVE ALONE";
    }
    if (entry == 2) {
      return (Prop *)"HOLE IN THE BATHROOM WALL";
    }
    return this;
  case 2:
  case 3:
    switch (entry) {
    default:
      return this;
    case 0:
      return this;
    case 1:
      return (Prop *)"ADAM'S CHANGES";
    case 2:
      return (Prop *)"LIMITS OF IMAGINATION";
    case 3:
      return (Prop *)"VANDALISM";
    case 4:
      return (Prop *)"USELESS EXPERIMENTS";
    case 5:
      return (Prop *)"TESTING TELEKINESIS";
    case 6:
      return (Prop *)"SYMMETRY";
    case 7:
      return (Prop *)"GATHERER'S VULNERABILITY";
    }
  case 4:
  case 5:
    switch (entry) {
    default:
      return this;
    case 0:
      return this;
    case 1:
      return (Prop *)"BATHYSPHERE KEYS";
    case 2:
      return (Prop *)"FONTAINE MUST GO";
    case 3:
      return (Prop *)"FINDING THE SEA SLUG";
    case 4:
      return (Prop *)"WATCH FONTAINE";
    case 5:
      return (Prop *)"ADAM DISCOVERY";
    case 6:
      return (Prop *)"DEATH PENALTY IN RAPTURE";
    case 7:
      return (Prop *)"RAPTURE CHANGING";
    }
  case 6:
    if (entry == 1) {
      return (Prop *)"MEETING WITH FONTAINE";
    }
    if (entry == 2) {
      return (Prop *)"KRAUT SCIENTIST";
    }
    if (entry == 3) {
      return (Prop *)"OFFERED A DEAL";
    }
    return this;
  }
}

int ControlsScreen::Update(int) {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    GetApp()->game->text->ScrollDown();
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    GetApp()->game->text->ScrollUp();
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) == 0) {
      return 1;
    }
  }
  GetApp()->game->screens->ChangeScreen(11);
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  GetApp()->game->QueueKeyRelease(KEY_SELECT);
  return 1;
}
