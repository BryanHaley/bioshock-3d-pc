// Tips and tutorial messages.

#include "bioshock.h"

HelpText *HelpText_Create(HelpText *help) {
  int file[68];
  char text[1000];

  if (help == NULL) {
    help = (HelpText *)operator_new(2356);
    if (help == NULL) {
      help = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    help->methods = (int)HelpText_methods;
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextFile_Create((TextFile *)file);
    if (TextFile_Open((TextFile *)file, "controls.txt") != NULL) {
      STRCPY(text, file[2]);
      *(signed char *)((int)text + STRLEN(text) - 8) = 0;
      TextDrawer_WrapText(GetApp()->game->text, text, 200);
    }
    TextFile_Destroy((TextFile *)file, 0);
  }
  return help;
}

HelpText2 *HelpText_Create2(HelpText2 *help) {
  if (help == NULL) {
    help = (HelpText2 *)operator_new(25116);
    if (help == NULL) {
      return help;
    }
  }
  help->message_count = 0;
  help->unknown_61e0 = 0;
  help->total_count = 0;
  help->unknown_61ec = 0;
  help->unknown_61e4 = 0;
  return help;
}

void HelpText_LoadMessages(HelpText2 *help, unsigned int level_number) {
  int level_file[68];
  int general_file[68];
  char file_name[152];
  char text[500];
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
  if (TextFile_Open((TextFile *)general_file, file_name) != NULL) {
    general_count = (short)(int)TextFile_ReadInt((TextFile *)general_file);
    help->first_level_message = general_count + 1;
    for (i = 0; i < general_count; i = (i + 1) & 255) {
      TextFile_ReadInt((TextFile *)general_file);
      TextFile_ReadLine((TextFile *)general_file, text, 500);
      *(unsigned char *)((int)help + help->message_count * 501 + 500) =
          (signed char)HelpText_WrapText(help, text, AT(short, help, 25052), 180);
      help->message_count++;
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
  if (TextFile_Open((TextFile *)level_file, file_name) != NULL) {
    level_count = (int)TextFile_ReadInt((TextFile *)level_file);
    for (j = help->message_count & 255; general_count + (short)level_count > j; j = (j + 1) & 255) {
      TextFile_ReadInt((TextFile *)level_file);
      TextFile_ReadLine((TextFile *)level_file, text, 500);
      app = GetApp();
      narrow = app->game->level_number == 1;
      if (app->game->level_number == 1) {
        entry = AT(short, help, 25052);
        narrow = help->message_count == general_count + 1;
        if (help->message_count == general_count + 1) {
          goto next_step;
        }
      }
      entry = AT(short, help, 25052);
      max_width = 180;
    next_step:;
      if (narrow) {
        max_width = 160;
      }
      *(unsigned char *)((int)help + help->message_count * 501 + 500) =
          (signed char)HelpText_WrapText(help, text, entry, max_width);
      help->message_count++;
    }
    help->total_count = help->message_count;
  }
  TextFile_Destroy((TextFile *)general_file, 0);
  TextFile_Destroy((TextFile *)level_file, 0);
}

int HelpText_ReadWord(HelpText2 *help, char *text, char *word, Lengths *lengths, unsigned short *position) {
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
  *(short *)&*position = index;
  word[length] = 0;
  return length;
}

void HelpText_Show(Help *help) {
  Help *self;

  self = help;
  VCALL(self, 20)(self, help->unknown_10, 0, 0, 0);
}

void HelpText_ShowHint(HelpText4 *help_text, int hint_id) {
  Hint *hint;
  unsigned int i;
  App *app;
  int screen_height;

  if (help_text->unknown_61e0 > 0) {
    hint = (Hint *)(hint_id * 501 + (int)help_text);
    for (i = 0; hint->unknown_1f4 > i; i = (i + 1) & 255) {
      app = GetApp();
      screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
      HintText_Show(GetApp()->game->level->hints, (char *)((int)hint + 25 * i * 4), 20,
                    (short)(11 * i + screen_height - 40), 2, 10, 1);
    }
  }
}

void HelpText_ShowTip(HelpText3 *help_text, int tip_id) {
  Tip *tip;
  int i;
  App *app;
  ScreenHeight *screen_height;

  tip = (Tip *)(tip_id * 501 + (int)help_text);
  for (i = 0; AT(unsigned char, tip, -1) > i; i = (short)(i + 1)) {
    app = GetApp();
    screen_height = (ScreenHeight *)VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    HintText_Show(GetApp()->game->level->hints, (char *)((int)tip + 25 * i * 4), 20,
                  (short)((int)screen_height + i * 11 - 70), 2, 16, 1);
  }
}

// Splits a help message into lines that fit on screen.
int HelpText_WrapText(HelpText2 *help, char *text, int entry, unsigned int max_width) {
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
  *(short *)&lengths = ((short (*)())GET_HELPER()->strlen)(text);
  *line = 0;
  entry_lines = (EntryLines *)(entry * 501 + (int)help);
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
    lengths.unknown_4 = HelpText_ReadWord(help, text, word, &lengths, (unsigned short *)&position);
    for (; char_index < *(unsigned int *)&lengths.unknown_4 && word[char_index] != 0;
         char_index = (char_index + 1) & 255) {
      font = GetApp()->game->small_font;
      word_width = TextDrawer_GetCharWidth(GetApp()->game->text, font, word[char_index]) + word_width;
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
        helpers = GET_HELPER();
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

void TutorialBox_Clear(TutorialBox *box) {
  box->show_timer = 0;
  box->page_index = 0;
  box->queue_timer = 0;
  box->queued_count = 0;
}

void TutorialBox_DrawOverlay(TutorialBox *box) {
  unsigned int i;
  App *app;
  int screen_height;
  short queued_count;
  unsigned int j;
  App *app2;
  QueueScreenHeight *queue_screen_height;
  unsigned short height_offset;

  if (AT(int, box, 25056) > 0) {
    height_offset = 110;
    if (AT(short, box, 25068) > 0) {
      height_offset = 200;
      if (AT(int, AT(int, AT(int, AT(int, ((Function)AT(int, GET_HELPER(), 192))(), 32), 492), 20), 64) != 0) {
        height_offset = 255;
      }
    }
    for (i = 0; *(unsigned char *)((int)box + AT(int, box, 25060) * 501 + 500) > i; i = (i + 1) & 255) {
      app = (App *)((Function)AT(int, GET_HELPER(), 192))();
      screen_height = VCALL(AT(int, AT(int, app, 32), 464), 44)(AT(int, AT(int, app, 32), 464));
      HintText_Show((HintText *)AT(int, AT(int, AT(int, ((Function)AT(int, GET_HELPER(), 192))(), 32), 492), 88),
                    (char *)(AT(int, box, 25060) * 501 + (int)box + 25 * i * 4), 20,
                    (short)(11 * i + (screen_height - height_offset)), 2, 16, 1);
    }
  }
  if (AT(short, box, 25068) > 0) {
    queued_count = AT(short, box, 25082);
    if (queued_count > 0) {
      for (j = 0;
           *(unsigned char *)((int)box + *(short *)((int)box + AT(short, box, 25080) * 2 + 25070) * 501 + 500) > j;
           j = (j + 1) & 255) {
        app2 = (App *)((Function)AT(int, GET_HELPER(), 192))();
        queue_screen_height =
            (QueueScreenHeight *)VCALL(AT(int, AT(int, app2, 32), 464), 44)(AT(int, AT(int, app2, 32), 464));
        HintText_Show(
            (HintText *)AT(int, AT(int, AT(int, ((Function)AT(int, GET_HELPER(), 192))(), 32), 492), 88),
            (char *)(25 * j * 4 + (*(short *)((int)box + AT(short, box, 25080) * 2 + 25070) * 501 + (int)box)), 20,
            (short)(j * 11 + (int)queue_screen_height - 100), 2, 16, 1);
      }
    }
  }
}

void TutorialBox_DrawPage(TutorialBox *box, char *title, char *text, int layout) {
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

  helpers = GET_HELPER();
  if (layout == 2) {
    app = helpers->GetAppInstance();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    app2 = GetApp();
    screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
    HintText_Show(GetApp()->game->level->hints, title, (short)((screen_width >> 1) - 70),
                  (short)((screen_height >> 1) + 12), 2, 13, 0);
    app3 = GetApp();
    y = (short)((VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer) >> 1) + 26);
    app4 = GetApp();
    x = (short)((VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) >> 1) - 70);
    drawer = GetApp()->game->level->hints;
  draw_second_line:;
    font = 16;
    style = 0;
    HintText_Show(drawer, text, x, y, 2, font, style);
  } else if (layout == 9) {
    app5 = helpers->GetAppInstance();
    y = (short)(VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer) >> 1);
    app6 = GetApp();
    x = (short)((VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer) >> 1) + 20);
    style = 0;
    font = 13;
    drawer = GetApp()->game->level->hints;
  draw_title:;
    text = title;
    HintText_Show(drawer, text, x, y, 2, font, style);
  } else if (layout == 3) {
    app7 = helpers->GetAppInstance();
    half_height = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
    app8 = GetApp();
    half_width = VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer);
    HintText_Show(GetApp()->game->level->hints, title, (short)((half_width >> 1) + 20), (short)(half_height >> 1), 2,
                  13, 0);
    if (GetApp()->game->level->unknown_2bc != 0) {
      app9 = GetApp();
      y = (short)((VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) >> 1) + 15);
      app10 = GetApp();
      x = (short)((VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer) >> 1) + 30);
      drawer = GetApp()->game->level->hints;
      goto draw_second_line;
    }
  } else if (layout == 5) {
    for (i = 0; *(unsigned char *)((int)box + box->text_page * 501 - 1) > i; i = (i + 1) & 255) {
      app11 = GetApp();
      list_height = VCALL(app11->game->renderer, RENDERER_GET_HEIGHT)(app11->game->renderer);
      app12 = GetApp();
      list_width = VCALL(app12->game->renderer, RENDERER_GET_WIDTH)(app12->game->renderer);
      HintText_Show(GetApp()->game->level->hints, (char *)(box->text_page * 501 + (int)box + 25 * i * 4 - 501),
                    (short)((list_width >> 1) + 10), (short)(i * 16 - i + (list_height >> 1)), 2, 16, 1);
    }
  } else if (layout == 6) {
    for (j = 0; *(unsigned char *)((int)box + box->text_page * 501 + 500) > j; j = (j + 1) & 255) {
      app13 = GetApp();
      second_height = VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer);
      app14 = GetApp();
      second_width = VCALL(app14->game->renderer, RENDERER_GET_WIDTH)(app14->game->renderer);
      HintText_Show(GetApp()->game->level->hints, (char *)(box->text_page * 501 + (int)box + 25 * j * 4),
                    (short)((second_width >> 1) + 10), (short)(j * 16 - j + (second_height >> 1)), 2, 16, 1);
    }
  } else if (layout == 7) {
    for (k = 0; *(unsigned char *)((int)box + box->text_page * 501 + 1001) > k; k = (k + 1) & 255) {
      app15 = GetApp();
      third_height = VCALL(app15->game->renderer, RENDERER_GET_HEIGHT)(app15->game->renderer);
      app16 = GetApp();
      third_width = VCALL(app16->game->renderer, RENDERER_GET_WIDTH)(app16->game->renderer);
      HintText_Show(GetApp()->game->level->hints, (char *)((int)box + box->text_page * 501 + 25 * k * 4 + 501),
                    (short)((third_width >> 1) + 10), (short)(k * 16 - k + (third_height >> 1)), 2, 16, 1);
    }
  } else {
    if (layout == 1 && box->show_timer <= 0) {
      app17 = helpers->GetAppInstance();
      y = (short)(VCALL(app17->game->renderer, RENDERER_GET_HEIGHT)(app17->game->renderer) - 40);
      style = 1;
      font = 18;
      drawer = GetApp()->game->level->hints;
      x = 20;
      goto draw_title;
    }
    if (layout != 8) {
      return;
    }
    for (m = 0; *(unsigned char *)((int)box + box->text_page * 501 - 1) > m; m = (m + 1) & 255) {
      app18 = GetApp();
      last_height = VCALL(app18->game->renderer, RENDERER_GET_HEIGHT)(app18->game->renderer);
      app19 = GetApp();
      last_width = VCALL(app19->game->renderer, RENDERER_GET_WIDTH)(app19->game->renderer);
      HintText_Show(GetApp()->game->level->hints, (char *)(box->text_page * 501 + (int)box + 25 * m * 4 - 501),
                    (short)((last_width >> 1) + 10), (short)(m * 16 - m + (last_height >> 1)), 2, 16, 1);
    }
  }
}

int TutorialBox_GetPageNumber(TutorialBox *box) { return box->page_index + 1; }

int TutorialBox_QueueTip(TutorialBox *box, int message) {
  short count;
  int tip;
  int index;

  if (message == 25) {
    GetApp()->game->level->unknown_158 = 1;
  }
  count = box->queued_count;
  tip = message - 1;
  index = 0;
  while (count > index) {
    if (*(short *)((int)box + index * 2 + 25070) != tip) {
      index = (short)(index + 1);
      continue;
    }
    return index;
  }
  *(short *)((int)box + count * 2 + 25070) = tip;
  box->queued_count = *(unsigned short *)&box->queued_count + 1;
  if (*(unsigned short *)&box->queued_count == 1) {
    box->queue_timer = 60;
    return 60;
  }
  return *(unsigned short *)&box->queued_count;
}

int TutorialBox_Show(TutorialBox *box, int duration, int message) {
  box->show_timer = duration;
  box->page_index = message - 1;
  return (int)box + 24576;
}

int TutorialBox_Update(TutorialBox *box) {
  short queue_timer;
  short count;
  unsigned short index;

  if (box->show_timer > 0) {
    box->show_timer--;
  }
  queue_timer = box->queue_timer;
  if (queue_timer > 0) {
    count = box->queued_count;
    if (count > 0) {
      box->queue_timer = queue_timer - 1;
      return (int)box + 24832;
    }
    return (int)box + 24832;
  }
  index = box->queue_index;
  box->queue_index = index + 1;
  box->queue_timer = 60;
  if ((short)(index + 1) >= box->queued_count) {
    box->queue_timer = 0;
    box->queued_count = 0;
    box->queue_index = 0;
  }
  return (int)box + 24832;
}

TutorialBox *TutorialBox_Destroy(TutorialBox *box, int should_free) {
  if (should_free == 0) {
    return box;
  }
  return (TutorialBox *)operator_delete((int)box);
}

HintText *HintText_Create(HintText *hint_text) {
  int i;
  Line *line;

  if (hint_text == NULL) {
    hint_text = (HintText *)operator_new(4748);
    if (hint_text == NULL) {
      return hint_text;
    }
  }
  hint_text->unknown_1288 = 0;
  for (i = 0; hint_text->unknown_0 > i; i++) {
    line = (Line *)((int)hint_text + 79 * i * 4);
    line->time_left = 0;
    line->y = 50;
    line->x = 50;
    line->font = 10;
    line->flags = 0;
  }
  return hint_text;
}

int HintText_Draw(HintText *hint_text) {
  char text[100];
  unsigned int index;
  Line *line;

  index = 0;
  do {
    line = (Line *)((int)hint_text + 79 * index * 4);
    if (line->time_left > 0) {
      SPRINTF(text, "%s", line->text);
      TextDrawer_DrawText(GetApp()->game->text, text, line->x, line->y, line->font, line->flags);
    }
    index = (index + 1) & 255;
  } while (index < 15);
  return 1;
}

int HintText_Show(HintText *hint_text, char *text, int x, int y, int duration, int font, int flags) {
  int index;
  Line *line;
  short line_y;
  int time_left;

  index = 0;
  do {
    line = (Line *)((int)hint_text + 79 * index * 4);
    if (STRCMP(line->text, text) != 0) {
      line_y = line->y;
      if (line_y != y) {
        time_left = line->time_left;
        if (time_left <= 0) {
          STRCPY((int)hint_text + 79 * index * 4 + 4, text);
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
    STRCPY((int)hint_text + 79 * index * 4 + 4, text);
    goto fill_line;
  next_line:;
    index++;
  } while (index < 15);
  return time_left;
}

int HintText_Update(HintText *hint_text) {
  int index;
  Line *line;
  int time_left;

  index = 0;
  do {
    line = (Line *)((int)hint_text + 79 * index * 4);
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

HintText *HintText_Destroy(HintText *hint_text, int free_memory) {
  if (free_memory == 0) {
    return hint_text;
  }
  return (HintText *)operator_delete((int)hint_text);
}

void PickupMessages_Add(PickupMessages *messages, char *text, int count) {
  int index;
  PickupMessage *entry;

  index = 0;
  do {
    if (*(int *)((int)messages + index * 508 + 512) <= 0) {
      entry = (PickupMessage *)((int)messages + index * 508);
      STRCPY(entry->text, text);
      entry->count = count;
      entry->timer = 20;
      return;
    }
    index++;
  } while (index < 5);
}

int PickupMessages_Draw(PickupMessages *messages) {
  char line[100];
  unsigned int index;
  PickupMessage *entry;
  short row;

  index = 0;
  row = 0;
  do {
    entry = (PickupMessage *)((int)messages + index * 508);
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
        HintText_Show(GetApp()->game->level->hints, line, (short)(messages->x - 35), (short)(11 * row + messages->y),
                      20, 2, 0);
      }
    }
    index = (index + 1) & 255;
  } while (index < 5);
  return 1;
}

int PickupMessages_Update(PickupMessages *messages) {
  int index;
  PickupMessage *entry;
  int timer;

  index = 0;
  do {
    entry = (PickupMessage *)((int)messages + index * 508);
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

PickupMessages *PickupMessages_Destroy(PickupMessages *messages, int free_memory) {
  if (free_memory == 0) {
    return messages;
  }
  return (PickupMessages *)operator_delete((int)messages);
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

Countdown *Countdown_ResetAndDestroy(Countdown *countdown, int free_memory) {
  int *mode;

  countdown->unknown_4c = 0;
  countdown->unknown_38 = 60;
  countdown->unknown_3c = 0;
  mode = (int *)((int)countdown + 72);
  *mode = 2;
  if (free_memory == 0) {
    return countdown;
  }
  return (Countdown *)operator_delete((int)countdown);
}

Table *EntryTable_Create(Table *table) {
  int i;
  int *count_field;

  if (table == NULL) {
    table = (Table *)operator_new(2552);
    if (table == NULL) {
      return table;
    }
  }
  table->unknown_2 = 50;
  table->unknown_0 = 50;
  count_field = (int *)((int)table + 2548);
  *count_field = 0;
  for (i = 0; table->unknown_4 > i; i++) {
    *(int *)((int)table + i * 508 + 512) = 0;
  }
  return table;
}

char *GetDiaryTitle(char *default_title, unsigned int entry, unsigned int level_number) {
  switch (level_number) {
  default:
    return default_title;
  case 0:
  case 1:
    if (entry == 1) {
      return "NEW YEAR'S EVE ALONE";
    }
    if (entry == 2) {
      return "HOLE IN THE BATHROOM WALL";
    }
    return default_title;
  case 2:
  case 3:
    switch (entry) {
    default:
      return default_title;
    case 0:
      return default_title;
    case 1:
      return "ADAM'S CHANGES";
    case 2:
      return "LIMITS OF IMAGINATION";
    case 3:
      return "VANDALISM";
    case 4:
      return "USELESS EXPERIMENTS";
    case 5:
      return "TESTING TELEKINESIS";
    case 6:
      return "SYMMETRY";
    case 7:
      return "GATHERER'S VULNERABILITY";
    }
  case 4:
  case 5:
    switch (entry) {
    default:
      return default_title;
    case 0:
      return default_title;
    case 1:
      return "BATHYSPHERE KEYS";
    case 2:
      return "FONTAINE MUST GO";
    case 3:
      return "FINDING THE SEA SLUG";
    case 4:
      return "WATCH FONTAINE";
    case 5:
      return "ADAM DISCOVERY";
    case 6:
      return "DEATH PENALTY IN RAPTURE";
    case 7:
      return "RAPTURE CHANGING";
    }
  case 6:
    if (entry == 1) {
      return "MEETING WITH FONTAINE";
    }
    if (entry == 2) {
      return "KRAUT SCIENTIST";
    }
    if (entry == 3) {
      return "OFFERED A DEAL";
    }
    return default_title;
  }
}

int HelpScreen_Update(void) {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    TextDrawer_ScrollDown(GetApp()->game->text);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    TextDrawer_ScrollUp(GetApp()->game->text);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) == 0) {
      return 1;
    }
  }
  ScreenManager_ChangeScreen(GetApp()->game->screens, 11);
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  return 1;
}
