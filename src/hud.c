// Health, ammo, money, the crosshair and prompts drawn over the game.

#include "bioshock.h"

Hud *Hud_Create(Hud *hud) {
  int path;
  int source[2];
  char *file_name;
  int corner_2[2];
  Vec3 corner_3;
  Vec3 corner_4;
  Engine *engine;
  Quad *radio_sprite;
  int finished_radio_name;
  Quad *portrait;
  int finished_portrait_name;
  Quad *bar_sprite;
  int finished_bar_name;
  Quad *hint_box;
  int finished_hint_name;
  Quad *radio_top_sprite;
  int finished_top_name;
  Quad *radio_bottom_sprite;
  int finished_bottom_name;
  App *app;
  App *app2;

  if (hud == NULL) {
    hud = (Hud *)operator_new(0x1131c);
    if (hud == NULL) {
      hud = NULL;
      return hud;
    }
  }
  engine = GetApp()->engine;
  *(short *)&hud->radio_x = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
  *(short *)&hud->radio_y = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
  radio_sprite = (Quad *)Sprite_Create(NULL, engine);
  hud->radio_sprite = radio_sprite;
  String_CreateLimited3((String *)&path, "radio_msg_map_menu.png", NULL);
  VCALL(radio_sprite, QUAD_LOAD_TEXTURE)(radio_sprite, &path, 1);
  finished_radio_name = path;
  FREE(finished_radio_name);
  Sprite_SetSize(hud->radio_sprite, 0, 0, 0x1c0000, 0x3a0000);
  Sprite_SetTextureRect(hud->radio_sprite, 0, 0x480000, 0x1c0000, 0x820000);
  Sprite_SetPosition(hud->radio_sprite, (hud->radio_x - 56) << 16, (hud->radio_y - 116) << 16);
  hud->radio_sprite->is_blended = 1;
  hud->radio_sprite->blend_mode = 1;
  portrait = (Quad *)Sprite_Create(NULL, engine);
  hud->portrait_sprite = portrait;
  String_CreateLimited3((String *)&path, "radio_msg_map_menu.png", NULL);
  VCALL(portrait, QUAD_LOAD_TEXTURE)(portrait, &path, 1);
  finished_portrait_name = path;
  FREE(finished_portrait_name);
  Sprite_SetSize(hud->portrait_sprite, 0, 0, 0x1a0000, 0x240000);
  Sprite_SetTextureRect(hud->portrait_sprite, 0x320000, 0, 0x5c0000, 0x340000);
  hud->portrait_sprite->is_blended = 1;
  hud->portrait_sprite->blend_mode = 1;
  bar_sprite = (Quad *)Sprite_Create(NULL, engine);
  hud->bar_sprite = bar_sprite;
  String_CreateLimited3((String *)&path, "radio_msg_map_menu.png", NULL);
  VCALL(bar_sprite, QUAD_LOAD_TEXTURE)(bar_sprite, &path, 1);
  finished_bar_name = path;
  FREE(finished_bar_name);
  Sprite_SetSize(hud->bar_sprite, 0, 0, 0x200000, 0x130000);
  Sprite_SetTextureRect(hud->bar_sprite, 0, 0xd70000, 0x200000, 0xe50000);
  Sprite_SetPosition(hud->bar_sprite, 0, (hud->radio_y - 116) << 16);
  hud->bar_sprite->is_blended = 1;
  hud->bar_sprite->blend_mode = 1;
  hint_box = (Quad *)Sprite_Create(NULL, engine);
  hud->hint_box = hint_box;
  path = 0;
  *source = (int)"dollers_adams_gb.png";
  source[1] = 0;
  file_name = "dollers_adams_gb.png";
  String_AssignLimited((String *)&path, (ImageSource *)&file_name, 0);
  if (source[1] != 0) {
    operator_delete_array(*source);
  }
  VCALL(hint_box, QUAD_LOAD_TEXTURE)(hint_box, &path, 1);
  finished_hint_name = path;
  FREE(finished_hint_name);
  Sprite_SetSize(hud->hint_box, 0, 0, 0xc80000, 0x2d0000);
  Sprite_SetTextureRect(hud->hint_box, 0, 0x2d0000, 0xc80000, 0x5a0000);
  hud->hint_box->is_blended = 1;
  hud->hint_box->blend_mode = 1;
  radio_top_sprite = (Quad *)Sprite_Create(NULL, engine);
  hud->mouth_sprite = radio_top_sprite;
  String_CreateLimited3((String *)&path, "radio_msg_map_menu.png", NULL);
  VCALL(radio_top_sprite, QUAD_LOAD_TEXTURE)(radio_top_sprite, &path, 1);
  finished_top_name = path;
  FREE(finished_top_name);
  Sprite_SetSize(hud->mouth_sprite, 0, 0, 0x130000, 0xc0000);
  Sprite_SetTextureRect(hud->mouth_sprite, 0x10000, 0xb40000, 0x130000, 0xc00000);
  hud->mouth_sprite->is_blended = 1;
  hud->mouth_sprite->blend_mode = 1;
  radio_bottom_sprite = (Quad *)Sprite_Create(NULL, engine);
  hud->second_mouth_sprite = radio_bottom_sprite;
  String_CreateLimited3((String *)&path, "radio_msg_map_menu.png", NULL);
  VCALL(radio_bottom_sprite, QUAD_LOAD_TEXTURE)(radio_bottom_sprite, &path, 1);
  finished_bottom_name = path;
  FREE(finished_bottom_name);
  Sprite_SetSize(hud->second_mouth_sprite, 0, 0, 0x1c0000, 0x3a0000);
  Sprite_SetTextureRect(hud->second_mouth_sprite, 0x10000, 0x480000, 0x1c0000, 0x820000);
  hud->second_mouth_sprite->is_blended = 1;
  hud->second_mouth_sprite->blend_mode = 1;
  hud->dialogue_panel = Quad_Create(NULL, GetApp()->game->engine);
  Hud_LoadRadioMessages(hud);
  hud->unknown_111ce = 2;
  hud->shown_line = 0;
  Hud_StartTyping(hud, 0, 2);
  hud->portrait_slide = 0;
  hud->portrait_rise = 0;
  file_name = NULL;
  corner_4.x = 0x10000;
  corner_3.x = 0x10000;
  corner_2[1] = 0x10000;
  *source = 0;
  source[1] = 0;
  *corner_2 = 0;
  corner_3.y = 0;
  corner_3.z = 0;
  corner_4.y = 0x10000;
  corner_4.z = 0;
  app = GetApp();
  Quad_SetTranslation(hud->dialogue_panel, 0x50000,
                      (VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer) - 48) << 16,
                      0);
  Quad_SetColour(hud->dialogue_panel, 0, 0, 0, 0x10000);
  Quad_SetCorners(hud->dialogue_panel, (Vec3 *)source, (Vec3 *)corner_2, &corner_3, &corner_4);
  app2 = GetApp();
  Quad_SetScale(hud->dialogue_panel,
                (VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) - 40) << 16,
                0x200000, 0x10000);
  hud->dialogue_panel->blend_mode = 1;
  hud->dialogue_panel->is_blended = 1;
  Quad_SetAlpha(hud->dialogue_panel, 32768);
  hud->frames_per_page = 72;
  hud->queued_diary_count = 0;
  hud->has_waiting_diary = 0;
  hud->is_wrapping_hint = 0;
  hud->is_wrapping_dialogue = 0;
  hud->diary_prompt_timer = 0;
  hud->diary_key_hold = 0;
  return hud;
}

// Slides the speaker portrait in beside the radio text.
int Hud_AnimateRadioBox(Hud *hud) {
  int slide;
  int not_open;
  char *y;
  CameraNode *x;
  int rise;
  int radio_x;
  int new_rise;
  short target_rise;
  int portrait_x;
  short closing_rise;
  int growth;

  slide = hud->portrait_slide;
  not_open = 0;
  if (slide <= 0) {
    hud->portrait_slide = slide + 1;
    Sprite_SetPosition(hud->radio_sprite, (hud->radio_x - 2) * 0x10000 - (int)hud->radio_sprite->width,
                       (hud->radio_y - 12) * 0x10000 - hud->radio_sprite->height);
    y = (char *)((hud->radio_y + 9) * 0x10000 - hud->radio_sprite->height);
    x = (CameraNode *)((hud->radio_x - 2) * 0x10000 - (int)hud->radio_sprite->width);
    Sprite_SetPosition(hud->portrait_sprite, (int)x, (int)y);
    hud->is_radio_open = not_open;
  } else if (slide < 60) {
    hud->portrait_slide = slide + 25;
    if (hud->portrait_growth < 25) {
      hud->portrait_growth += 3;
      rise = hud->portrait_rise;
      hud->portrait_rise = rise + 6;
    }
    Sprite_SetSize(hud->portrait_sprite, 0, 0,
                   (int)hud->portrait_sprite->width + *(unsigned short *)&hud->portrait_growth * 65536,
                   hud->portrait_sprite->height + *(unsigned short *)&hud->portrait_growth * 0x10000);
    y = (char *)((hud->radio_y + 21 - hud->portrait_rise - 12) * 0x10000 - hud->radio_sprite->height);
    radio_x = hud->radio_x;
    slide = *(unsigned short *)&hud->portrait_slide;
  place_portrait:;
    portrait_x = radio_x - slide - 2;
  move_portrait:;
    x = (CameraNode *)(portrait_x * 0x10000);
    Sprite_SetPosition(hud->portrait_sprite, (int)x, (int)y);
    hud->is_radio_open = not_open;
  } else {
    if (slide > 60 && hud->portrait_rise < 60) {
      new_rise = hud->portrait_rise + 14;
      hud->portrait_rise = new_rise;
    set_rise:;
      hud->portrait_target_rise = new_rise;
      y = (char *)((hud->radio_y + 21 - new_rise - 12) * 0x10000 - hud->radio_sprite->height);
      radio_x = hud->radio_x;
      goto place_portrait;
    }
    if (slide > 60) {
      target_rise = hud->portrait_target_rise;
      if (target_rise > 28) {
        new_rise = target_rise - 14;
        goto set_rise;
      }
    }
    if (hud->portrait_offset < 42) {
      closing_rise = hud->portrait_target_rise;
      if (closing_rise <= 30) {
        hud->portrait_offset += 15;
        hud->portrait_target_rise = closing_rise - 3;
        growth = *(unsigned short *)&hud->portrait_growth - 2;
        hud->portrait_growth = growth;
        Sprite_SetSize(hud->portrait_sprite, 0, 0, (int)hud->portrait_sprite->width - growth * 0x10000 - 0x10000,
                       hud->portrait_sprite->height - growth * 0x10000);
        y = (char *)((hud->radio_y - *(unsigned short *)&hud->portrait_target_rise + 15) * 0x10000 -
                     hud->radio_sprite->height);
        portrait_x =
            hud->radio_x - *(unsigned short *)&hud->portrait_slide + *(unsigned short *)&hud->portrait_offset + 3;
        goto move_portrait;
      }
    }
    hud->is_radio_open = 1;
  }
  return 0;
}

// Draws the radio, diary and hint boxes with their text.
int Hud_DrawMessages(Hud *hud) {
  int name_string;
  int name_value;
  int hint_x_pair;
  Position hint_corner;
  App *app;
  App *app2;
  int i;
  int finished_name;
  Font *font;
  App *app3;
  int j;
  int finished_diary_name;
  Font *diary_font;
  int k;
  int line_y;
  int line_x;
  int prompt_time;
  int prompt_height;
  int loot_window_busy;
  int window_busy;
  int other_window_busy;

  if (hud->is_radio_shown != 0) {
    app = GetApp();
    Quad_SetTranslation(
        hud->dialogue_panel, 0x50000,
        (VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer) - 48) << 16, 0);
    app2 = GetApp();
    Quad_SetScale(hud->dialogue_panel,
                  (VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) - 40) << 16,
                  0x230000, 0x10000);
    VCALL(hud->dialogue_panel, QUAD_RENDER)(hud->dialogue_panel);
    if (hud->is_radio_open != 0) {
      Hud_DrawTypedText(hud, 10, *(short *)&hud->radio_y - 42, 16, NULL);
    }
    name_value = (int)hud + 401 * hud->dialogue_id * 2 + 34734;
    String_CreateFromTextRef((String *)&name_string, (ImageSource *)&name_value, NULL);
    name_value = (int)String_Length((String4 *)&name_string);
    hud->speaker_name_width = 0;
    for (i = 0; i < name_value; i++) {
      font = GetApp()->game->medium_font;
      hud->speaker_name_width =
          TextDrawer_GetCharWidth(GetApp()->game->text, font,
                                  *(unsigned char *)((int)hud + 401 * hud->dialogue_id * 2 + i + 34734)) +
          *(unsigned short *)&hud->speaker_name_width;
    }
    TextDrawer_DrawText(GetApp()->game->text, (char *)((int)hud + 401 * hud->dialogue_id * 2 + 34734),
                        *(short *)&hud->radio_x - hud->speaker_name_width - 4, *(short *)&hud->radio_y - 12, 10, 0);
    Sprite_Render(hud->radio_sprite, 0);
    Sprite_Render(hud->portrait_sprite, 0);
    finished_name = name_string;
    FREE(finished_name);
  }
  if (hud->is_diary_shown != 0) {
    hud->unknown_111ce = 2;
    app3 = GetApp();
    Quad_SetTranslation(
        hud->dialogue_panel, 0x50000,
        (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 46) << 16, 0);
    VCALL(hud->dialogue_panel, QUAD_RENDER)(hud->dialogue_panel);
    Hud_DrawTypedText(hud, 10, *(short *)&hud->radio_y - 42, 16, NULL);
    name_value = (int)hud + 401 * hud->dialogue_id * 2 + 34734;
    String_CreateFromTextRef((String *)&name_string, (ImageSource *)&name_value, NULL);
    name_value = (int)String_Length((String4 *)&name_string);
    hud->speaker_name_width = 0;
    for (j = 0; j < name_value; j++) {
      diary_font = GetApp()->game->medium_font;
      hud->speaker_name_width =
          TextDrawer_GetCharWidth(GetApp()->game->text, diary_font,
                                  *(unsigned char *)((int)hud + 401 * hud->dialogue_id * 2 + j + 34734)) +
          *(unsigned short *)&hud->speaker_name_width;
    }
    TextDrawer_DrawText(GetApp()->game->text, (char *)((int)hud + 401 * hud->dialogue_id * 2 + 34734),
                        *(short *)&hud->radio_x - hud->speaker_name_width - 2, *(short *)&hud->radio_y - 12, 10, 0);
    Sprite_Render(hud->radio_sprite, 0);
    Sprite_Render(hud->mouth_sprite, 0);
    Sprite_Render(hud->second_mouth_sprite, 0);
    Sprite_Render(hud->portrait_sprite, 0);
    finished_diary_name = name_string;
    FREE(finished_diary_name);
  }
  if (hud->is_hint_shown != 0) {
    hud->unknown_111ce = 4;
    Sprite_Render(hud->hint_box, 0);
    for (k = 0; hud->shown_line + hud->hint_line_count > k; k = (signed char)(k + 1)) {
      Sprite_GetPosition(&hint_corner, (AdamSprite *)hud->hint_box);
      line_y = (hint_corner.y >> 16) + 11 * k + 14;
      Sprite_GetPosition((Position *)&hint_x_pair, (AdamSprite *)hud->hint_box);
      line_x = hint_x_pair;
      TextDrawer_DrawText(GetApp()->game->text, (char *)((int)hud + 125 * k * 4 + 14001), (line_x >> 16) + 24, line_y,
                          16, 0);
    }
  }
  if (hud->has_waiting_diary == 0) {
    return 1;
  }
  prompt_time = hud->diary_prompt_timer + 1;
  hud->diary_prompt_timer = prompt_time;
  if (prompt_time >= 50) {
    return 1;
  }
  prompt_height = 90;
  if (hud->queued_diary_count > 1) {
    if (GetApp()->game->level->tutorial->show_timer != 0) {
      return 0;
    }
    loot_window_busy = GetApp()->game->level->tutorial->queue_timer;
    if (loot_window_busy != 0) {
      return 0;
    }
  }
  if (GetApp()->game->level->tutorial->show_timer != 0) {
    window_busy = GetApp()->game->level->tutorial->queue_timer;
    if (window_busy != 0) {
      return 0;
    }
    prompt_height = 150;
  }
  other_window_busy = GetApp()->game->level->tutorial->queue_timer;
  if (other_window_busy != 0) {
    if (GetApp()->game->level->tutorial->show_timer != 0) {
      return 0;
    }
    prompt_height = 150;
  }
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  TextDrawer_WrapText(GetApp()->game->text, "Keep the (0) key pressed to play the text diary", 200);
  TextDrawer_DrawAllLines(GetApp()->game->text, 20, *(short *)&hud->radio_y - prompt_height, 16, 1);
  return 1;
}

int Hud_DrawTypedText(Hud *hud, int x, int y, int style, char *alignment) {
  TypedLine typed_line;
  int remaining;
  int overshoot;
  int dot_count;
  int line_index;
  int line_address;
  TypedLine *source;
  int cut_row;
  int one_dot_row;
  int line_y;
  App *app;
  int two_dot_row;
  int three_dot_row;
  TextDrawer *drawer;
  int full_row;

  remaining = hud->typed_count + 2;
  hud->typed_count = remaining;
  typed_line.remaining = remaining;
  overshoot = remaining - hud->character_count;
  if (overshoot < 0) {
    dot_count = 0;
  } else {
    dot_count = overshoot / 6;
  }
  memcpy(&typed_line, empty_typed_line, 152);
  line_index = hud->first_typed_line;
  typed_line.unknown_a0 = (Block126 *)((int)hud + 32768);
  for (; hud->end_typed_line > line_index; line_index++) {
    line_address = (int)hud + 175 * line_index * 4;
    if (line_address != -1) {
      source = (TypedLine *)(line_address + 1);
      remaining -= STRLEN(source);
      if (remaining == 0 || remaining < 0) {
        STRCPY(&typed_line, source);
        *(unsigned char *)((int)&typed_line + typed_line.remaining) = 0;
        cut_row = line_index - ((int)(line_index + ((unsigned int)line_index >> 31)) >> 1) * 2;
        TextDrawer_DrawText(GetApp()->game->text, (char *)&typed_line, x, cut_row * 16 - cut_row + y, style,
                            (int)alignment);
        return 0;
      }
      typed_line.remaining = remaining;
      if (dot_count == 0 || line_index - hud->first_typed_line != 1 ||
          hud->end_typed_line >= typed_line.unknown_a0->unknown_4f0) {
        full_row = line_index - ((int)(line_index + ((unsigned int)line_index >> 31)) >> 1) * 2;
        typed_line.line_y = full_row * 16 - full_row + y;
        drawer = GetApp()->game->text;
        line_y = typed_line.line_y;
        TextDrawer_DrawText(drawer, (char *)source, x, line_y, style, (int)alignment);
      } else if (dot_count == 1) {
        STRCPY(&typed_line, source);
        STRCAT(&typed_line, one_dot);
        one_dot_row = line_index - ((int)(line_index + ((unsigned int)line_index >> 31)) >> 1) * 2;
        line_y = one_dot_row * 16 - one_dot_row + y;
        app = GetApp();
      draw_typed_line:;
        drawer = app->game->text;
        source = &typed_line;
        TextDrawer_DrawText(drawer, (char *)source, x, line_y, style, (int)alignment);
      } else {
        if (dot_count == 2) {
          STRCPY(&typed_line, source);
          STRCAT(&typed_line, "..");
          two_dot_row = line_index - ((int)(line_index + ((unsigned int)line_index >> 31)) >> 1) * 2;
          line_y = two_dot_row * 16 - two_dot_row + y;
          app = GetApp();
          goto draw_typed_line;
        }
        if (dot_count >= 3) {
          STRCPY(&typed_line, source);
          STRCAT(&typed_line, "...");
          three_dot_row = line_index - ((int)(line_index + ((unsigned int)line_index >> 31)) >> 1) * 2;
          line_y = three_dot_row * 16 - three_dot_row + y;
          app = GetApp();
          goto draw_typed_line;
        }
      }
    }
  }
  return 1;
}

void Hud_LoadRadioMessages(Hud *hud) {
  char text[500];
  int file[68];
  App *app;
  AnyData *message_count;
  int i;
  Entry3 *entry;

  TextFile_Create((TextFile *)file);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 0:
  case 1:
    STRCPY(text, "radiomessageslevel1.txt");
    break;
  case 2:
  case 3:
    STRCPY(text, "radiomessageslevel2.txt");
    break;
  case 4:
  case 5:
    STRCPY(text, "radiomessageslevel3.txt");
    break;
  case 6:
    STRCPY(text, "radiomessageslevel4.txt");
    break;
  }
  if (TextFile_Open((TextFile *)file, text) != NULL) {
    message_count = TextFile_ReadInt((TextFile *)file);
    for (i = 1; i <= (short)(int)message_count; i++) {
      TextFile_ReadString((TextFile *)file, text, 20);
      entry = (Entry3 *)((int)hud + 401 * i * 2);
      TextFile_ReadLine((TextFile *)file, entry->speaker_name, 50);
      TextFile_ReadLine((TextFile *)file, text, 500);
      TextFile_ReadLine((TextFile *)file, entry->message_text, 1000);
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
}

int Hud_PopQueuedDiary(Hud *hud) {
  int index;

  if (*(unsigned short *)&hud->queued_diary_count == 0) {
    return -1;
  }
  index = *(unsigned short *)&hud->queued_diary_count - 1;
  hud->queued_diary_count = index;
  return *(short *)((int)hud + (short)index * 2 + 0x112b6);
}

void Hud_QueueDiary(Hud *hud, int diary) {
  if (*(unsigned short *)&hud->queued_diary_count == 5) {
    return;
  }
  *(short *)((int)hud + hud->queued_diary_count * 2 + 0x112b6) = diary;
  hud->diary_prompt_timer = 0;
  hud->queued_diary_count = *(unsigned short *)&hud->queued_diary_count + 1;
}

int Hud_ReadNextWord(Hud *hud, char *text, char *word, TextWrapState *wrap, unsigned short *position) {
  unsigned int index;
  unsigned char character;
  int length;

  index = *position;
  length = 0;
  while (wrap->text_length > index) {
    character = *(signed char *)&text[index];
    switch (character) {
    case 92:
      if (wrap->text_length - 1 != index && text[index + 1] == 110) {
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

// Draws any open popup and the marks showing which side damage came from.
int Hud_Render(BrewHelpers *hud) {
  Sides sides;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int y;
  Popup *popup;
  PopupMethods *popup_methods;
  int draw_offset;
  Popup *popup2;
  unsigned char is_visible;
  Popup2Methods *popup2_methods;
  int draw_offset2;
  Popup *popup3;
  Popup3Methods *popup3_methods;
  int draw_offset3;
  int time_left;
  int angle;
  int side_count;
  int i;
  App *app5;
  unsigned char side;
  App *app6;
  int spread;
  int height;
  int x;
  char *height_fixed;
  char *y_fixed;
  App *app7;
  int remaining;
  int remaining2;
  int width;
  signed char first_side;
  unsigned short edge_y;
  short edge_x;
  unsigned short step;

  app = GetApp();
  if (app->game->level->state == 3) {
    return app->game->level->state;
  }
  app2 = GetApp();
  if (app2->game->level->state == 4) {
    return app2->game->level->state;
  }
  app3 = GetApp();
  if (app3->game->level->state == 18) {
    return app3->game->level->state;
  }
  app4 = GetApp();
  VCALL(app4->game->renderer, RENDERER_BEGIN_2D)(app4->game->renderer);
  y = 0;
  switch ((unsigned int)AT(unsigned char, hud, 560)) {
  case 2:
    popup = (Popup *)*(int *)((int)hud + AT(int, hud, 544) * 4 + 524);
    if (popup->unknown_56 != 0 && AT(int, hud, 544) != 0) {
      popup_methods = (PopupMethods *)popup->popup2_methods;
      draw_offset = popup_methods->draw_offset;
      ((Function)(draw_offset + (int)popup_methods))(popup);
    }
    height = 0;
    break;
  case 1:
    popup2 = (Popup *)*(int *)((int)hud + AT(int, hud, 540) * 4 + 504);
    if (popup2 != NULL) {
      is_visible = popup2->is_visible;
      if (is_visible != 0) {
        popup2_methods = popup2->popup2_methods;
        draw_offset2 = popup2_methods->draw_offset;
        ((Function)(draw_offset2 + (int)popup2_methods))(popup2);
      }
    }
    height = 0;
    break;
  case 0:
    height = 0x60100000;
    if (*(unsigned int *)&GetApp()->game->water_sectors.count < 1) {
      break;
    }
    if (STRCMP((*GetApp()->game->water_sectors.items)->name, "01_welcome_to_rapture_a_sector04") != 0) {
      break;
    }
    popup3 = (Popup *)AT(int, hud, 504);
    popup3_methods = (Popup3Methods *)popup3->popup2_methods;
    draw_offset3 = popup3_methods->draw_offset;
    ((Function)(draw_offset3 + (int)popup3_methods))(popup3);
    break;
  default:
    height = 0;
    break;
  }
  time_left = AT(unsigned short, hud, 678) - 1;
  AT(short, hud, 678) = time_left;
  if ((short)time_left < 0) {
    AT(short, hud, 678) = 0;
  }
  if (AT(unsigned char, AT(int, hud, 696), 280) == 1 || AT(short, hud, 678) > 0) {
    angle = AT(int, hud, 600) >> 16;
    *(int *)&sides = *(const int *)&text_splicer_hit_option_3;
    if ((unsigned int)(angle + 15) <= 30) {
      sides.unknown_0 = 2;
      sides.unknown_1 = 0;
      side_count = 1;
    } else if ((unsigned int)(angle + 30) <= 15) {
      sides.unknown_0 = 2;
      sides.unknown_1 = 4;
      side_count = 2;
    } else {
      first_side = 4;
      if ((unsigned int)(angle + 120) > 90) {
        first_side = 1;
        if ((unsigned int)(angle + 200) > 80) {
          if ((unsigned int)(angle - 15) <= 15) {
            sides.unknown_0 = 2;
            sides.unknown_1 = 3;
            side_count = 2;
          } else if ((unsigned int)(angle - 30) <= 90) {
            sides.unknown_0 = 3;
            sides.unknown_1 = 0;
            side_count = 1;
          } else {
            side_count = 2;
            if ((unsigned int)(angle - 120) <= 80) {
              goto one_side;
            }
          }
          goto draw_sides;
        }
      }
    one_side:;
      *(signed char *)&sides = first_side;
      sides.unknown_1 = 0;
      side_count = 1;
    }
  draw_sides:;
    width = 0;
    x = 0;
    CheckDivisor(9);
    for (i = 0; i < side_count; i++) {
      side = *(signed char *)((int)&sides + i);
      if (side == 1) {
        app6 = GetApp();
        edge_y = (short)(VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer) - 40);
        spread = (5 - AT(short, hud, 678)) * 5;
      draw_bar:;
        y = (short)(edge_y - (spread >> 1));
        height = (short)(spread + 11);
        width = 224;
        x = 20;
        SpriteSheet_SelectRect((SpriteSheet *)AT(int, hud, 572), (Quad *)*(int *)AT(int, hud, 572), 204, 52, 220, 124);
        height_fixed = (char *)(height * 0x10000);
        sides.height_fixed = height_fixed;
        y_fixed = (char *)(y * 0x10000);
        Sprite_SetSize((Quad *)*(int *)AT(int, hud, 572), 0x140000, (int)y_fixed, 0xe00000, (int)height_fixed);
        Quad_UpdateTextureCoords((Quad *)*(int *)AT(int, hud, 572));
        Sprite_Render((Quad *)*(int *)AT(int, hud, 572), 0);
        SpriteSheet_SelectRect((SpriteSheet *)AT(int, hud, 572), (Quad *)*(int *)AT(int, hud, 572), 204, 52, 220, 124);
        Sprite_SetSize((Quad *)*(int *)AT(int, hud, 572), 0x4b0000, (int)y_fixed, 0xe00000, (int)sides.height_fixed);
        Quad_UpdateTextureCoords((Quad *)*(int *)AT(int, hud, 572));
        Sprite_Render((Quad *)*(int *)AT(int, hud, 572), 0);
        SpriteSheet_SelectRect((SpriteSheet *)AT(int, hud, 572), (Quad *)*(int *)AT(int, hud, 572), 204, 52, 220, 124);
        Sprite_SetSize((Quad *)*(int *)AT(int, hud, 572), -2293760, (int)y_fixed, 0xe00000, (int)sides.height_fixed);
        Quad_UpdateTextureCoords((Quad *)*(int *)AT(int, hud, 572));
      } else {
        if (side == 2) {
          spread = (5 - AT(short, hud, 678)) * 5;
          edge_y = 36;
          goto draw_bar;
        }
        if (side == 4) {
          app7 = GetApp();
          remaining = 10 - AT(short, hud, 678);
          step = (short)remaining;
          edge_x = (short)(VCALL(app7->game->renderer, RENDERER_GET_WIDTH)(app7->game->renderer) - 25 -
                           (10 * remaining >> 1));
          width = (short)(step * 10 + 11);
          x = edge_x;
          height = 224;
          y = 36;
        } else if (side == 3) {
          remaining2 = 10 - AT(short, hud, 678);
          step = (short)remaining2;
          edge_x = (short)(25 - (10 * remaining2 >> 1));
          width = (short)(step * 10 + 11);
          x = edge_x;
          height = 224;
          y = 36;
        }
        SpriteSheet_SelectRect((SpriteSheet *)AT(int, hud, 572), (Quad *)*(int *)AT(int, hud, 572), 204, 52, 220, 124);
        Sprite_SetSize((Quad *)*(int *)AT(int, hud, 572), x * 0x10000, y * 0x10000, width * 0x10000, height * 0x10000);
      }
      Sprite_Render((Quad *)*(int *)AT(int, hud, 572), 0);
    }
  }
  app5 = GetApp();
  return VCALL(app5->game->renderer, RENDERER_END_2D)(app5->game->renderer);
}

void Hud_RenderCrosshair(Hud *hud, int unused_value, int green) {
  Entity *target;
  unsigned char target_kind;
  Quad *colour_sprite;
  int red;
  int blue;
  Quad *sprite;
  App *app;
  int screen_height;
  App *app2;
  DrawnHud *drawn_hud;
  Sprites *sprites;

  if (hud->drawn_hud->unknown_3d8 != 0) {
    target = hud->drawn_hud->unknown_3f0;
    if (target != NULL) {
      target_kind = *(signed char *)&target->type;
      colour_sprite = hud->drawn_hud->sprites->quad;
      if (target_kind <= 22) {
        green = 0;
        red = 0x10000;
        blue = 0;
      } else {
        red = 0;
        green = 0x10000;
        blue = 0x10000;
      }
      Quad_SetColour(colour_sprite, red, green, blue, 0x10000);
    }
  }
  sprite = hud->drawn_hud->sprites->quad;
  Sprite_SetSize(sprite, 0, 0, 0x140000, 0x140000);
  Sprite_SetTextureRect(sprite, 0xe40000, 0x7f0000, 0xf80000, 0x930000);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize(hud->drawn_hud->sprites->quad,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 10 << 16,
                 (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    drawn_hud = hud->drawn_hud;
    sprites = drawn_hud->sprites;
    Sprite_Render(sprites->quad, 0);
  }
  Quad_SetColour(hud->drawn_hud->sprites->quad, 0x10000, 0x10000, 0x10000, 0x10000);
}

int Hud_SetPageDuration(Hud *hud) {
  if (hud->line_count - hud->shown_line == 1 && hud->character_count <= 40) {
    hud->frames_per_page = 36;
    return (int)hud + 0x11200;
  }
  hud->frames_per_page = 72;
  return (int)hud + 0x11200;
}

// Loads the audio diary and shows the chosen entry with its speaker.
void Hud_ShowDiary(Hud *hud) {
  char text[500];
  int file[68];
  int body;
  App *app;
  App *app2;
  AnyData *diary_count;
  int i;
  Entry3 *entry;
  Quad *portrait;
  int left;
  int top;
  int right;
  int bottom;
  int finished_body;

  TextFile_Create((TextFile *)file);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 0:
  case 1:
    STRCPY(text, "audiodiary_level1.txt");
    break;
  case 2:
  case 3:
    STRCPY(text, "audiodiary_level2.txt");
    break;
  case 4:
  case 5:
    STRCPY(text, "audiodiary_level3.txt");
    break;
  case 6:
    STRCPY(text, "audiodiary_level4.txt");
    break;
  }
  if (TextFile_Open((TextFile *)file, text) != NULL) {
    app2 = GetApp();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 74);
    diary_count = TextFile_ReadInt((TextFile *)file);
    for (i = 1; i <= (short)(int)diary_count; i++) {
      TextFile_ReadString((TextFile *)file, text, 20);
      entry = (Entry3 *)((int)hud + 401 * i * 2);
      TextFile_ReadLine((TextFile *)file, entry->speaker_name, 50);
      TextFile_ReadLine((TextFile *)file, text, 500);
      TextFile_ReadLine((TextFile *)file, entry->message_text, 1000);
    }
  }
  Sprite_SetSize(hud->portrait_sprite, 0, 0, 0x1a0000, 0x240000);
  Sprite_SetSize(hud->radio_sprite, 0, 0, 0x1c0000, 0x3a0000);
  Sprite_SetTextureRect(hud->radio_sprite, 0, 0x480000, 0x1c0000, 0x820000);
  if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Andrew Ryan") == 0) {
    portrait = hud->portrait_sprite;
    top = 0;
    bottom = 0x340000;
  crop_first_column:;
    left = 0x330000;
    right = 0x5c0000;
    Sprite_SetTextureRect(portrait, left, top, right, bottom);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Peach Wilkins") == 0) {
    portrait = hud->portrait_sprite;
    top = 0;
    bottom = 0x340000;
  crop_second_column:;
    left = 0x5c0000;
    right = 0x850000;
    Sprite_SetTextureRect(portrait, left, top, right, bottom);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Bridgette Tenenbaum") == 0 ||
             STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Tenenbaum") == 0) {
    portrait = hud->portrait_sprite;
    top = 0;
    bottom = 0x340000;
  crop_third_column:;
    left = 0x850000;
    right = 0xae0000;
    Sprite_SetTextureRect(portrait, left, top, right, bottom);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Dr. Steinman") == 0 ||
             STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Steinman") == 0) {
    portrait = hud->portrait_sprite;
    top = 0;
    bottom = 0x340000;
  crop_fourth_column:;
    left = 0xae0000;
    right = 0xd80000;
    Sprite_SetTextureRect(portrait, left, top, right, bottom);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Frank Fontaine") == 0) {
    portrait = hud->portrait_sprite;
    top = 0;
    bottom = 0x340000;
  crop_fifth_column:;
    left = 0xd70000;
    right = 0x1000000;
    Sprite_SetTextureRect(portrait, left, top, right, bottom);
  } else {
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Atlas") == 0) {
      portrait = hud->portrait_sprite;
      top = 0x340000;
      bottom = 0x680000;
      goto crop_first_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Steve Barker") == 0) {
      portrait = hud->portrait_sprite;
      top = 0x340000;
      bottom = 0x680000;
      goto crop_second_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Diane McClintock") == 0) {
      portrait = hud->portrait_sprite;
      top = 0x340000;
      bottom = 0x680000;
      goto crop_third_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Sullivan") == 0) {
      portrait = hud->portrait_sprite;
      top = 0x340000;
      bottom = 0x680000;
      goto crop_fourth_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Dr. Suchong") == 0 ||
        STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Suchong") == 0) {
      portrait = hud->portrait_sprite;
      top = 0x340000;
      bottom = 0x680000;
      goto crop_fifth_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Bill McDonagh") == 0) {
      portrait = hud->portrait_sprite;
      top = 0x680000;
      bottom = 0x9c0000;
      goto crop_first_column;
    }
  }
  Sprite_SetPosition(hud->portrait_sprite, (int)hud->portrait_sprite->width + hud->radio_x * 65536,
                     hud->radio_y * 0x10000 - hud->portrait_sprite->height);
  Sprite_SetPosition(hud->radio_sprite, (hud->radio_x - 56) << 16, (hud->radio_y - 116) << 16);
  Sprite_SetPosition(hud->mouth_sprite, (hud->radio_x + 9) * 0x10000 - (int)hud->portrait_sprite->width,
                     (hud->radio_y + 11) * 0x10000 - hud->portrait_sprite->height);
  Sprite_SetPosition(hud->second_mouth_sprite, (hud->radio_x + 9) * 0x10000 - (int)hud->portrait_sprite->width,
                     (hud->radio_y - 11) << 16);
  hud->is_diary_shown = 1;
  body = 0;
  String_AssignText((String *)&body, (char *)((int)hud + 401 * hud->dialogue_id * 2 + 34034));
  hud->message_length = String_Length((String4 *)&body);
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  hud->is_wrapping_dialogue = 1;
  hud->line_count = (signed char)Hud_WrapText(hud, (char *)((int)hud + 401 * hud->dialogue_id * 2 + 34034));
  hud->is_wrapping_dialogue = 0;
  hud->page_timer = 0;
  hud->shown_line = 0;
  Hud_StartTyping(hud, 0, 2);
  hud->portrait_rise = 0;
  hud->portrait_target_rise = 0;
  hud->portrait_slide = 0;
  hud->portrait_offset = 0;
  hud->portrait_growth = 0;
  hud->bar_x = 0;
  hud->unknown_112d0 = 0;
  hud->frames_per_page = 72;
  finished_body = body;
  FREE(finished_body);
  TextFile_Destroy((TextFile *)file, 0);
}

// Puts the current goal on screen and copies it into the pause menu.
void Hud_ShowHint(Hud *hud) {
  char text[500];
  int file[68];
  int body;
  App *app;
  AnyData *goal_count;
  int i;
  int final_goal_text;
  short message_id;
  int source_text;
  int clear_index;
  App *(*get_app)();
  BrewHelpers *helpers;
  short later_message_id;
  int finished_body;

  TextFile_Create((TextFile *)file);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 0:
  case 1:
    STRCPY(text, "goals.txt");
    break;
  case 2:
  case 3:
    STRCPY(text, "goals.txt");
    break;
  case 4:
  case 5:
    STRCPY(text, "goals.txt");
    break;
  case 6:
  case 7:
    STRCPY(text, "goals.txt");
    break;
  }
  if (TextFile_Open((TextFile *)file, text) != NULL) {
    goal_count = TextFile_ReadInt((TextFile *)file);
    for (i = 1; i <= (short)(int)goal_count; i++) {
      TextFile_ReadLine((TextFile *)file, text, 20);
      TextFile_ReadLine((TextFile *)file, (char *)((int)hud + 75 * i * 4 + 58094), 1000);
    }
  }
  body = 0;
  final_goal_text = (int)hud + 0x1099a;
  if (GetApp()->game->level_number != 7) {
    message_id = hud->message_id;
    source_text = (int)hud + 75 * message_id * 4 + 58094;
  } else {
    source_text = final_goal_text;
  }
  String_AssignText((String *)&body, (char *)source_text);
  if ((unsigned int)STRLEN(GetApp()->game->level->pause_menu->unknown_171e6) > 1) {
    clear_index = 0;
    do {
      GetApp()->game->level->pause_menu->unknown_171e6[clear_index] = 0;
      clear_index = (short)(clear_index + 1);
    } while (clear_index < 150);
  }
  if (*(unsigned short *)&hud->message_id == 17) {
    STRCPY(GetApp()->game->level->pause_menu->unknown_171e6, "Photographs collected: 1/3");
  } else if (*(unsigned short *)&hud->message_id == 18) {
    STRCPY(GetApp()->game->level->pause_menu->unknown_171e6, "Photographs collected: 2/3");
  } else {
    get_app = GET_HELPER()->GetAppInstance;
    if (*(unsigned short *)&hud->message_id == 19) {
      STRCPY(get_app()->game->level->pause_menu->unknown_171e6, "Photographs collected: 3/3");
    } else {
      helpers = GET_HELPER();
      if (get_app()->game->level_number == 7) {
        STRCPY(helpers->GetAppInstance()->game->level->pause_menu->unknown_171e6, final_goal_text);
      } else {
        STRCPY(helpers->GetAppInstance()->game->level->pause_menu->unknown_171e6,
               (int)hud + 75 * hud->message_id * 4 + 58094);
      }
    }
  }
  hud->message_length = String_Length((String4 *)&body);
  hud->is_hint_shown = 1;
  hud->is_wrapping_hint = 1;
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  if (GetApp()->game->level_number != 7) {
    later_message_id = hud->message_id;
    final_goal_text = (int)hud + 75 * later_message_id * 4 + 58094;
  }
  hud->hint_line_count = (signed char)Hud_WrapText(hud, (char *)final_goal_text);
  hud->is_wrapping_hint = 0;
  hud->hint_y = -(hud->hint_box->height >> 16);
  hud->hint_timer = 500;
  hud->is_hint_sliding_in = 1;
  hud->is_hint_sliding_out = 0;
  finished_body = body;
  FREE(finished_body);
  TextFile_Destroy((TextFile *)file, 0);
  PauseMenu_LoadGoalText(GetApp()->game->level->pause_menu, *(unsigned short *)&hud->message_id & 255);
}

// Shows a radio message with the right speaker picture and remembers it for the menu.
void Hud_ShowRadioMessage(Hud *hud, int message) {
  int name_string;
  int name_address;
  int height;
  App *app;
  Quad *portrait;
  int left;
  int top;
  int right;
  int letter_index;
  int log_index;
  int is_logged;
  App *app2;
  PauseMenu *menu;
  int next;
  int finished_body;
  int finished_name;
  Font *font;

  if (hud->is_diary_shown != 0) {
    hud->is_diary_shown = 0;
  }
  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 74);
  Hud_LoadRadioMessages(hud);
  height = 0x240000;
  Sprite_SetSize(hud->portrait_sprite, 0, 0, 0x1a0000, height);
  if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Andrew Ryan") == 0) {
    height = 0x340000;
    portrait = hud->portrait_sprite;
    top = 0;
  crop_first_column:;
    left = 0x330000;
    right = 0x5c0000;
    Sprite_SetTextureRect(portrait, left, top, right, height);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Peach Wilkins") == 0) {
    height = 0x340000;
    portrait = hud->portrait_sprite;
    top = 0;
  crop_second_column:;
    left = 0x5c0000;
    right = 0x850000;
    Sprite_SetTextureRect(portrait, left, top, right, height);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Bridgette Tenenbaum") == 0 ||
             STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Tenenbaum") == 0) {
    height = 0x340000;
    portrait = hud->portrait_sprite;
    top = 0;
  crop_third_column:;
    left = 0x850000;
    right = 0xae0000;
    Sprite_SetTextureRect(portrait, left, top, right, height);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Dr. Steinman") == 0) {
    height = 0x340000;
    portrait = hud->portrait_sprite;
    top = 0;
  crop_fourth_column:;
    left = 0xae0000;
    right = 0xd80000;
    Sprite_SetTextureRect(portrait, left, top, right, height);
  } else if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Frank Fontaine") == 0) {
    height = 0x340000;
    portrait = hud->portrait_sprite;
    top = 0;
  crop_fifth_column:;
    left = 0xd70000;
    right = 0x1000000;
    Sprite_SetTextureRect(portrait, left, top, right, height);
  } else {
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Atlas") == 0) {
      height = 0x680000;
      portrait = hud->portrait_sprite;
      top = 0x340000;
      goto crop_first_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Steve Barker") == 0) {
      height = 0x680000;
      portrait = hud->portrait_sprite;
      top = 0x340000;
      goto crop_second_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Diane McClintock") == 0) {
      height = 0x680000;
      portrait = hud->portrait_sprite;
      top = 0x340000;
      goto crop_third_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Sullivan") == 0) {
      height = 0x680000;
      portrait = hud->portrait_sprite;
      top = 0x340000;
      goto crop_fourth_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Dr. Suchong") == 0) {
      height = 0x680000;
      portrait = hud->portrait_sprite;
      top = 0x340000;
      goto crop_fifth_column;
    }
    if (STRCMP((int)hud + 401 * hud->dialogue_id * 2 + 34734, "Bill McDonagh") == 0) {
      height = 0x9c0000;
      portrait = hud->portrait_sprite;
      top = 0x680000;
      goto crop_first_column;
    }
  }
  height = 0x3a0000;
  Sprite_SetSize(hud->radio_sprite, 0, 0, 0x1c0000, height);
  height = 0x820000;
  Sprite_SetTextureRect(hud->radio_sprite, 0, 0x480000, 0x1c0000, height);
  Sprite_SetPosition(hud->radio_sprite, (hud->radio_x - 58) << 16, (hud->radio_y - 116) << 16);
  name_address = (int)hud + 401 * hud->dialogue_id * 2 + 34734;
  String_CreateFromTextRef((String *)&name_string, (ImageSource *)&name_address, NULL);
  letter_index = 0;
  name_address = (int)String_Length((String4 *)&name_string);
  hud->speaker_name_width = 0;
  for (; letter_index < name_address; letter_index++) {
    font = GetApp()->game->medium_font;
    hud->speaker_name_width =
        TextDrawer_GetCharWidth(GetApp()->game->text, font,
                                *(unsigned char *)((int)hud + 401 * hud->dialogue_id * 2 + letter_index + 34734)) +
        *(unsigned short *)&hud->speaker_name_width;
  }
  hud->is_radio_shown = 1;
  height = 0;
  String_AssignText((String *)&height, (char *)((int)hud + 401 * hud->dialogue_id * 2 + 34034));
  hud->message_length = String_Length((String4 *)&height);
  if (GetApp()->game->level->player->is_controls_locked == 0) {
    log_index = 0;
    is_logged = 0;
    while (GetApp()->game->radio_message_count >= log_index) {
      next = (short)(log_index + 1);
      if (*(unsigned short *)((int)GetApp()->game->level->pause_menu + log_index * 2 + 33756) !=
          *(unsigned short *)&hud->dialogue_id) {
        log_index = next;
        continue;
      }
      log_index = next;
      is_logged = 1;
    }
    if (is_logged == 0) {
      app2 = GetApp();
      app2->game->radio_message_count = *(unsigned short *)&app2->game->radio_message_count + 1;
      menu = GetApp()->game->level->pause_menu;
      *(short *)((int)menu + GetApp()->game->radio_message_count * 2 + 33756) = hud->dialogue_id;
    }
  }
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  hud->is_wrapping_dialogue = 1;
  hud->line_count = (signed char)Hud_WrapText(hud, (char *)((int)hud + 401 * hud->dialogue_id * 2 + 34034));
  hud->is_wrapping_dialogue = 0;
  hud->page_timer = 0;
  hud->shown_line = 0;
  Hud_StartTyping(hud, 0, 2);
  hud->portrait_rise = 0;
  hud->portrait_target_rise = 0;
  hud->portrait_slide = 0;
  hud->portrait_offset = 0;
  hud->portrait_growth = 0;
  hud->bar_x = 0;
  hud->unknown_112d0 = 0;
  hud->page_timer = 0;
  hud->shown_line = 0;
  Hud_StartTyping(hud, 0, 2);
  hud->frames_per_page = 72;
  finished_body = height;
  FREE(finished_body);
  finished_name = name_string;
  FREE(finished_name);
}

void Hud_StartTyping(Hud *hud, int first_line, int end_line) {
  int line;

  hud->typed_count = 0;
  hud->first_typed_line = first_line;
  hud->end_typed_line = end_line;
  hud->character_count = 0;
  for (; hud->end_typed_line > first_line; first_line++) {
    line = (int)hud + 175 * first_line * 4;
    if (line != -1) {
      hud->character_count = STRLEN(line + 1) + hud->character_count;
    }
  }
}

int Hud_Update(Hud *hud) {
  unsigned char index;
  unsigned short next_dialogue;
  App *app;
  int diary_waiting;
  App *app2;
  unsigned short hold_count;
  int diary;

  if (hud->pending_dialogue_count != 0) {
    if (hud->is_radio_shown == 0) {
      index = *(signed char *)&hud->pending_dialogue_index;
      next_dialogue = *(short *)((int)hud + index * 8 + 0x111ec);
      *(unsigned short *)&hud->dialogue_id = next_dialogue;
      hud->pending_dialogue_index = (signed char)(index + 1);
      Hud_ShowRadioMessage(hud, next_dialogue);
    } else {
      goto update_boxes;
    }
  }
update_boxes:;
  if (hud->is_radio_shown != 0) {
    Hud_UpdateRadio(hud);
  }
  if (hud->is_hint_shown != 0) {
    Hud_UpdateHint(hud);
  }
  if (hud->is_diary_shown != 0) {
    Hud_UpdateDiary(hud);
  }
  if (hud->is_radio_shown == 0) {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_0) != 0) {
      diary_waiting = hud->has_waiting_diary;
      if (diary_waiting != 0 && hud->is_diary_shown == 0) {
        app2 = GetApp();
        if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_0) != 0) {
          hold_count = hud->diary_key_hold;
          hud->diary_key_hold = hold_count + 1;
        }
        if (hud->diary_key_hold > 2) {
          diary = Hud_PopQueuedDiary(hud);
          hud->dialogue_id = diary;
          hud->diary_key_hold = 0;
          if (diary < 0) {
            hud->has_waiting_diary = 0;
            hud->diary_prompt_timer = 0;
          } else {
            Hud_ShowDiary(hud);
          }
        }
      } else {
        hud->diary_key_hold = 0;
      }
    } else {
      hud->diary_key_hold = 0;
    }
  } else {
    hud->diary_key_hold = 0;
  }
  return 1;
}

int Hud_UpdateDiary(Hud *hud) {
  char target_name[100];
  short slide;
  int zero;
  unsigned short growth;
  int step;
  Quad *sprite;
  char *y;
  CameraNode *x;
  int portrait_x;
  short remaining_growth;
  int new_growth;
  unsigned short frame;
  Quad *mouth;
  CameraNode *mouth_x;
  int mouth_y;
  int left;
  int right;
  int timer;
  unsigned char current_line;
  int next_line;
  Trigger *trigger;
  Entity *target;
  unsigned char queue_index;

  slide = hud->portrait_slide;
  zero = 0;
  if (slide <= 0) {
    hud->portrait_slide = slide + 1;
    step = 0;
    do {
      growth = hud->portrait_growth;
      hud->portrait_growth = growth + 2;
      Sprite_SetSize(hud->portrait_sprite, 0, 0, (int)hud->portrait_sprite->width + (growth + 2) * 65536,
                     hud->portrait_sprite->height + (growth + 2) * 0x10000);
      step++;
    } while (step < 5);
    Sprite_SetPosition(hud->portrait_sprite, (int)hud->portrait_sprite->width + hud->radio_x * 65536,
                       (hud->radio_y - 12) * 0x10000 - hud->portrait_sprite->height);
    Sprite_SetSize(hud->radio_sprite, 0, 0, 0x1f0000, 0x2b0000);
    Sprite_SetTextureRect(hud->radio_sprite, 0, 0x820000, 0x1f0000, 0xad0000);
    sprite = hud->radio_sprite;
    y = (char *)((hud->radio_y - 12) * 0x10000 - sprite->height);
    x = (CameraNode *)(hud->radio_x * 0x10000 - (int)sprite->width);
    Sprite_SetPosition(sprite, (int)x, (int)y);
  } else if (slide < 60) {
    hud->portrait_slide = slide + 25;
    hud->portrait_offset = slide + 25;
    sprite = hud->portrait_sprite;
    y = (char *)((hud->radio_y - 12) * 0x10000 - sprite->height);
    portrait_x = hud->radio_x - (short)(slide + 25);
  move_portrait:;
    x = (CameraNode *)(portrait_x * 0x10000);
    Sprite_SetPosition(sprite, (int)x, (int)y);
  } else if (slide > 60) {
    remaining_growth = hud->portrait_growth;
    if (remaining_growth > 0) {
      new_growth = remaining_growth - 2;
      hud->portrait_growth = new_growth;
      hud->portrait_offset = *(unsigned short *)&hud->portrait_offset - 2;
      if ((short)new_growth <= 0) {
        hud->portrait_growth = 0;
      }
      Sprite_SetSize(hud->portrait_sprite, 0, 0,
                     (int)hud->portrait_sprite->width - *(unsigned short *)&hud->portrait_growth * 0x10000,
                     hud->portrait_sprite->height - *(unsigned short *)&hud->portrait_growth * 0x10000);
      sprite = hud->portrait_sprite;
      y = (char *)((hud->radio_y - 12) * 0x10000 - sprite->height);
      portrait_x = hud->radio_x - *(unsigned short *)&hud->portrait_offset;
      goto move_portrait;
    }
  }
  frame = hud->talk_frame;
  hud->talk_frame = frame + 1;
  if ((short)(frame + 1) > 2) {
    hud->talk_frame = 0;
  }
  switch ((unsigned int)hud->talk_frame) {
  case 2:
    Sprite_SetSize(hud->mouth_sprite, 0, 0, 0x130000, 0xc0000);
    Sprite_SetTextureRect(hud->mouth_sprite, 0x150000, 0xb40000, 0x280000, 0xc00000);
    Sprite_SetPosition(hud->mouth_sprite, (hud->radio_x + 9) * 0x10000 - (int)hud->portrait_sprite->width,
                       (hud->radio_y - 1) * 0x10000 - hud->portrait_sprite->height);
    Sprite_SetSize(hud->second_mouth_sprite, 0, 0, 0x130000, 0xc0000);
    mouth = hud->second_mouth_sprite;
    left = 0x150000;
    right = 0x280000;
  place_second_mouth:;
    Sprite_SetTextureRect(mouth, left, 0xc80000, right, 0xd40000);
    mouth_x = (CameraNode *)((hud->radio_x + 9) * 0x10000 - (int)hud->portrait_sprite->width);
    mouth_y = hud->radio_y - 23;
    Sprite_SetPosition(hud->second_mouth_sprite, (int)mouth_x, mouth_y * 0x10000);
    break;
  case 0:
    Sprite_SetSize(hud->mouth_sprite, 0, 0, 0x130000, 0xc0000);
    Sprite_SetTextureRect(hud->mouth_sprite, 0x10000, 0xb40000, 0x130000, 0xc00000);
    Sprite_SetPosition(hud->mouth_sprite, (hud->radio_x + 9) * 0x10000 - (int)hud->portrait_sprite->width,
                       (hud->radio_y - 1) * 0x10000 - hud->portrait_sprite->height);
    Sprite_SetSize(hud->second_mouth_sprite, 0, 0, 0x130000, 0xc0000);
    mouth = hud->second_mouth_sprite;
    left = 0x10000;
    right = 0x130000;
    goto place_second_mouth;
  case 1:
    Sprite_SetSize(hud->mouth_sprite, 0, 0, 0x60000, 0xa0000);
    Sprite_SetTextureRect(hud->mouth_sprite, 0x2c0000, 0xb60000, 0x320000, 0xc00000);
    Sprite_SetPosition(
        hud->mouth_sprite,
        (hud->radio_x - 1) * 0x10000 -
            ((int)((int)hud->portrait_sprite->width + (*(unsigned int *)&hud->portrait_sprite->width >> 31)) >> 1),
        (hud->radio_y - 1) * 0x10000 - hud->portrait_sprite->height);
    Sprite_SetSize(hud->second_mouth_sprite, 0, 0, 0x60000, 0xc0000);
    Sprite_SetTextureRect(hud->second_mouth_sprite, 0x2c0000, 0xc60000, 0x320000, 0xd40000);
    mouth_x =
        (CameraNode *)((hud->radio_x - 1) * 0x10000 - ((int)((int)hud->portrait_sprite->width +
                                                             (*(unsigned int *)&hud->portrait_sprite->width >> 31)) >>
                                                       1));
    mouth_y = hud->radio_y - 25;
    Sprite_SetPosition(hud->second_mouth_sprite, (int)mouth_x, mouth_y * 0x10000);
    break;
  }
  timer = hud->page_timer + 1;
  hud->page_timer = timer;
  current_line = *(signed char *)&hud->shown_line;
  if (current_line < hud->line_count - 2) {
    hud->bar_x = *(short *)&hud->radio_x;
    if (timer % hud->frames_per_page == 0) {
      next_line = (current_line + 2) & 255;
      hud->shown_line = (signed char)(current_line + 2);
      Hud_StartTyping(hud, next_line, next_line + 2);
      return Hud_SetPageDuration(hud);
    }
    return timer / hud->frames_per_page;
  }
  if (timer % hud->frames_per_page != 0) {
    return timer / hud->frames_per_page;
  }
  hud->is_diary_shown = zero;
  if (hud->pending_dialogue_index != 0) {
    trigger = (Trigger *)*(int *)((int)hud + hud->pending_dialogue_index * 8 + 0x111e8);
    if (trigger != NULL) {
      Trigger_GetTargetName(trigger, target_name);
      if (STRCMP(trigger->target_name, "none") != 0) {
        target = Game_FindEntityByName(GetApp()->game, trigger->target_name);
        if (target != NULL) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 38, NULL);
        }
      }
    }
  }
  queue_index = *(signed char *)&hud->pending_dialogue_index;
  if (queue_index == hud->pending_dialogue_count) {
    hud->pending_dialogue_count = 0;
    hud->pending_dialogue_index = 0;
  }
  return queue_index;
}

Vec3 *Hud_UpdateHint(Hud *hud) {
  char target_name[100];
  int timer;
  Trigger *trigger;
  Entity *target;
  int height;

  timer = hud->hint_timer - 10;
  hud->hint_timer = timer;
  if (timer <= 0) {
    hud->is_hint_sliding_out = 1;
    hud->is_hint_sliding_in = 0;
  }
  if (hud->hint_y < 0 && hud->is_hint_sliding_in != 0) {
    hud->hint_y += 20;
  }
  if (hud->hint_y > -48 && hud->is_hint_sliding_out != 0) {
    hud->hint_y -= 20;
  } else if (hud->is_hint_sliding_out != 0) {
    trigger = hud->hint_trigger;
    if (trigger != NULL) {
      Trigger_GetTargetName(trigger, target_name);
      if (STRCMP(trigger->target_name, "none") != 0) {
        target = Game_FindEntityByName(GetApp()->game, trigger->target_name);
        if (target != NULL) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 38, NULL);
        }
      }
      if (trigger->unknown_1130 == 0) {
        trigger->unknown_74 = 0;
      }
    }
    hud->is_hint_shown = 0;
  }
  if (hud->hint_line_count == 4) {
    height = 0x4b0000;
  } else if (hud->hint_line_count == 3) {
    height = 0x3e0000;
  } else {
    height = 0x310000;
  }
  Sprite_SetSize(hud->hint_box, 0, 0, 0xa00000, height);
  Sprite_SetTextureRect(hud->hint_box, 0, 0x2d0000, 0xc80000, 0x5a0000);
  return Sprite_SetPosition(hud->hint_box, hud->radio_x * 0x10000 - ((int)hud->hint_box->width >> 16) * 0x10000,
                            *(unsigned short *)&hud->hint_y * 0x10000);
}

int Hud_UpdateRadio(Hud *hud) {
  char target_name[100];
  int timer;
  unsigned char current_line;
  short page_duration;
  int next_line;
  PlayerTarget *player_target;
  PlayerTarget *player_source;
  PlayerTarget *second_player_target;
  PlayerTarget *second_player_source;
  Trigger *trigger;
  Entity *target;

  timer = hud->page_timer + 1;
  hud->page_timer = timer;
  current_line = *(signed char *)&hud->shown_line;
  page_duration = hud->frames_per_page;
  if (current_line < hud->line_count - 2) {
    hud->bar_x = *(short *)&hud->radio_x;
    if (timer % page_duration == 0) {
      next_line = (current_line + 2) & 255;
      hud->shown_line = (signed char)(current_line + 2);
      Hud_StartTyping(hud, next_line, next_line + 2);
      Hud_SetPageDuration(hud);
    }
  } else if (timer % page_duration == 0) {
    if (*(unsigned short *)&hud->dialogue_id == 25 && GetApp()->game->level_number == 3) {
      player_target = (PlayerTarget *)GetApp()->game->level->player;
      player_source = (PlayerTarget *)GetApp()->game->level->player;
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)player_source, (Entity *)player_target, 0, 44, NULL);
      second_player_target = (PlayerTarget *)GetApp()->game->level->player;
      second_player_source = (PlayerTarget *)GetApp()->game->level->player;
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)second_player_source, (Entity *)second_player_target, 0, 41,
                      NULL);
    }
    hud->is_radio_shown = 0;
    if (hud->pending_dialogue_index != 0) {
      trigger = (Trigger *)*(int *)((int)hud + hud->pending_dialogue_index * 8 + 0x111e8);
      if (trigger != NULL) {
        Trigger_GetTargetName(trigger, target_name);
        if (STRCMP(trigger->target_name, "none") != 0) {
          target = Game_FindEntityByName(GetApp()->game, trigger->target_name);
          if (target != NULL) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)trigger, target, 0, 38, NULL);
          }
        }
        if (trigger->unknown_1130 == 0) {
          trigger->unknown_74 = 0;
        }
      }
    }
    if (GetApp()->game->level_number == 3 && hud->pending_dialogue_count > 8) {
      hud->pending_dialogue_count = 8;
    }
    if (hud->pending_dialogue_index == hud->pending_dialogue_count) {
      hud->pending_dialogue_count = 0;
      hud->pending_dialogue_index = 0;
    }
    Sprite_SetPosition(hud->radio_sprite, hud->radio_x * 0x10000 - (int)hud->radio_sprite->width,
                       (hud->radio_y + *(unsigned short *)&hud->portrait_offset) * 0x10000 - hud->radio_sprite->height);
    Sprite_SetPosition(hud->portrait_sprite, hud->radio_x * 0x10000 - (int)hud->radio_sprite->width,
                       (hud->radio_y + *(unsigned short *)&hud->portrait_offset + 21) * 0x10000 -
                           hud->radio_sprite->height);
  }
  Sprite_SetPosition(hud->bar_sprite, (hud->radio_x - *(unsigned short *)&hud->bar_x) * 0x10000,
                     (hud->radio_y - 16) << 16);
  return Hud_AnimateRadioBox(hud);
}

// Breaks a long message into lines that fit its box on screen.
int Hud_WrapText(Hud *hud, char *text) {
  unsigned short i;
  TextWrapState wrap;
  char space[4];
  char line[1600];
  char word[252];
  int line_width;
  int word_count;
  int line_count;
  int is_forced_break;
  unsigned short message;
  unsigned short later_message;
  int is_diary;
  int is_hint;
  int line_index;
  int clear_stride;
  ClearedLine *cleared_line;
  unsigned int character_index;
  Font *font;
  int word_width;
  int break_is_hint;
  int break_stride;
  ClearedLine *break_line;
  int new_width;
  unsigned int max_width;
  BrewHelpers *helpers;
  Function append;
  HintLine *hint_line;
  char *main_line;
  HintLine *full_hint_line;
  char *full_main_line;
  HintLine *forced_hint_line;
  char *forced_main_line;
  HintLine *last_hint_line;
  char *last_main_line;

  space[1] = 0;
  *space = 32;
  line_width = 0;
  word_count = 0;
  line_count = 0;
  MEMSET(line, 0, 1600);
  MEMSET(word, 0, 250);
  *(short *)&wrap = ((short (*)())GET_HELPER()->strlen)(text);
  *line = 0;
  is_forced_break = 0;
  max_width = 200;
  if (hud->is_wrapping_hint != 0) {
    if (GetApp()->game->level_number == 2) {
      message = hud->message_id;
      if (message == 14) {
        max_width = 100;
        goto width_chosen;
      }
    }
    max_width = 110;
    if (hud->is_wrapping_hint != 0) {
      if (GetApp()->game->level_number == 4) {
        later_message = hud->message_id;
        if (later_message == 22) {
          max_width = 100;
        }
      }
    }
  }
width_chosen:;
  if (hud->is_wrapping_dialogue != 0) {
    is_diary = hud->is_diary_shown;
    if (is_diary != 0) {
      max_width = 170;
    }
  }
  line_index = 0;
  do {
    is_hint = hud->is_wrapping_hint;
    if (is_hint != 0) {
      clear_stride = 125 * line_index;
    } else {
      clear_stride = 175 * line_index;
    }
    cleared_line = (ClearedLine *)((int)hud + clear_stride * 4);
    if (is_hint == 0) {
      cleared_line->text = 0;
    } else {
      cleared_line->hint_text = 0;
    }
    line_index = (signed char)(line_index + 1);
  } while (line_index < 20);
  for (i = 0; i <= wrap.text_length; i++) {
    word_width = 0;
    character_index = 0;
    wrap.word_length = Hud_ReadNextWord(hud, text, word, &wrap, &i);
    for (; character_index < *(unsigned int *)&wrap.word_length && word[character_index] != 0;
         character_index = (character_index + 1) & 255) {
      font = GetApp()->game->medium_font;
      word_width = TextDrawer_GetCharWidth(GetApp()->game->text, font, word[character_index]) + word_width;
    }
    word_count = (word_count + 1) & -65537;
    if (text[i] == 92) {
      if (word_count != 0) {
        word_count = 0;
        is_forced_break = 1;
      } else {
        break_is_hint = hud->is_wrapping_hint;
        if (break_is_hint != 0) {
          break_stride = 125;
        } else {
          break_stride = 175;
        }
        break_line = (ClearedLine *)((int)hud + line_count * break_stride * 4);
        if (break_is_hint == 0) {
          break_line->text = 0;
        } else {
          break_line->hint_text = 0;
        }
        line_count = (line_count + 1) & -65537;
      }
      i++;
    }
    new_width = line_width + word_width;
    if ((unsigned int)(new_width + (word_count * 8 - word_count)) <= max_width) {
      STRCAT(line, word);
      if (is_forced_break == 0) {
        helpers = GET_HELPER();
        append = helpers->strcat;
        append(line, space);
      }
      line_width = (unsigned int)((new_width + 1) << 16) >> 16;
      if (is_forced_break == 1) {
        if (hud->is_wrapping_hint != 0) {
          hint_line = (HintLine *)((int)hud + 125 * line_count * 4);
          hint_line->hint_text[0] = 0;
          STRCPY(hint_line->hint_text, line);
        } else {
          main_line = (char *)((int)hud + 175 * line_count * 4 + 1);
          *main_line = 0;
          STRCPY(main_line, line);
        }
        *line = 0;
        line_count = (line_count + 1) & -65537;
        word_count = 0;
        line_width = 0;
        is_forced_break = 0;
      }
    } else {
      if (hud->is_wrapping_hint != 0) {
        full_hint_line = (HintLine *)((int)hud + 125 * line_count * 4);
        full_hint_line->hint_text[0] = 0;
        STRCPY(full_hint_line->hint_text, line);
      } else {
        full_main_line = (char *)((int)hud + 175 * line_count * 4 + 1);
        *full_main_line = 0;
        STRCPY(full_main_line, line);
      }
      *line = 0;
      STRCPY(line, word);
      STRCAT(line, space);
      line_width = (unsigned int)((word_width + 1) << 16) >> 16;
      if (is_forced_break == 1) {
        line_count = (line_count + 1) & -65537;
        if (hud->is_wrapping_hint != 0) {
          forced_hint_line = (HintLine *)((int)hud + 125 * line_count * 4);
          forced_hint_line->hint_text[0] = 0;
          STRCPY(forced_hint_line->hint_text, line);
        } else {
          forced_main_line = (char *)((int)hud + 175 * line_count * 4 + 1);
          *forced_main_line = 0;
          STRCPY(forced_main_line, line);
        }
        *line = 0;
        is_forced_break = 0;
      }
      line_count = (line_count + 1) & -65537;
      word_count = 1;
    }
    if (i == wrap.text_length && STRCMP(line, empty_line) != 0) {
      if (hud->is_wrapping_hint != 0) {
        last_hint_line = (HintLine *)((int)hud + 125 * line_count * 4);
        last_hint_line->hint_text[0] = 0;
        STRCPY(last_hint_line->hint_text, line);
      } else {
        last_main_line = (char *)((int)hud + 175 * line_count * 4 + 1);
        *last_main_line = 0;
        STRCPY(last_main_line, line);
      }
      line_count = (line_count + 1) & -65537;
    }
  }
  return line_count & 255;
}

Quad *Hud_Destroy(Hud *hud, int should_free) {
  Quad *result;
  Quad *old_panel;

  hud->radio_sprite->texture = NULL;
  if (hud->radio_sprite != NULL) {
    VCALL(hud->radio_sprite, QUAD_DESTROY)(hud->radio_sprite, 1);
    hud->radio_sprite = NULL;
  }
  if (hud->portrait_sprite != NULL) {
    VCALL(hud->portrait_sprite, QUAD_DESTROY)(hud->portrait_sprite, 1);
    hud->portrait_sprite = NULL;
  }
  if (hud->bar_sprite != NULL) {
    VCALL(hud->bar_sprite, QUAD_DESTROY)(hud->bar_sprite, 1);
    hud->bar_sprite = NULL;
  }
  if (hud->hint_box != NULL) {
    VCALL(hud->hint_box, QUAD_DESTROY)(hud->hint_box, 1);
    hud->hint_box = NULL;
  }
  if (hud->mouth_sprite != NULL) {
    VCALL(hud->mouth_sprite, QUAD_DESTROY)(hud->mouth_sprite, 1);
    hud->mouth_sprite = NULL;
  }
  if (hud->second_mouth_sprite != NULL) {
    VCALL(hud->second_mouth_sprite, QUAD_DESTROY)(hud->second_mouth_sprite, 1);
    hud->second_mouth_sprite = NULL;
  }
  result = hud->dialogue_panel;
  if (result != NULL) {
    old_panel = result;
    result = (Quad *)VCALL(old_panel, QUAD_DESTROY)(old_panel, 1);
    hud->dialogue_panel = NULL;
  }
  if (should_free != 0) {
    return (Quad *)operator_delete((int)hud);
  }
  return result;
}

// Builds the box that pops up for a new plasmid, tonic or upgrade: pictures, title, colour and text.
RewardDialog *RewardDialog_Create(RewardDialog *dialog, int category, int item_type) {
  int sprite_name;
  int map_name[2];
  char *map_chars;
  int top_left[2];
  Vec3 color_a;
  Vec3 color_b;
  int frame_name;
  int name_text[3];
  int file[64];
  App *app;
  Quad *button_sprite;
  int old_text;
  Quad *background_sprite;
  int old_text2;
  App *app2;
  int screen_height;
  int background_height;
  App *app3;
  Quad *slot_sprite;
  int old_text3;
  Quad *locked_sprite;
  int old_text4;
  Quad *popup_sprite;
  int old_text5;
  App *app4;
  App *app5;
  Quad *shade_sprite;
  App *app6;
  int shade_height;
  App *app7;
  App *app8;
  int scaled_icon_x;
  Quad *left_panel;
  int old_text6;
  App *app9;
  int scaled_panel_width;
  Quad *eve_panel;
  int old_text7;
  Quad *engineering_panel;
  int old_text8;
  Quad *combat_panel;
  int old_text9;
  int engineering_or_combat;
  Quad *physical_panel;
  int old_text10;
  Quad *plasmid_panel;
  int old_text11;
  Quad *health_panel;
  int old_text12;
  char *description;
  int item_count;
  int index;
  int item_offset;
  AnyData *price;

  if (dialog == NULL) {
    dialog = (RewardDialog *)operator_new(124);
    if (dialog == NULL) {
      dialog = NULL;
      return dialog;
    }
  }
  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  dialog->player = (BrewHelpers *)GetApp()->game->level->player;
  dialog->left_panel = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  dialog->right_panel = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  dialog->slot_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  dialog->locked_slot_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  button_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  dialog->button_sprite = button_sprite;
  String_CreateFromTextC((String *)&sprite_name, "dollers_adams_gb.png", NULL);
  VCALL(button_sprite, QUAD_LOAD_TEXTURE)(button_sprite, &sprite_name, 1);
  old_text = sprite_name;
  FREE(old_text);
  Sprite_SetSize(dialog->button_sprite, 0, 0, 0xe0000, 0xd0000);
  dialog->button_sprite->is_blended = 1;
  background_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  dialog->background = background_sprite;
  String_CreateFromTextC((String *)&sprite_name, "vc_lil_sis_pipes.png", NULL);
  VCALL(background_sprite, QUAD_LOAD_TEXTURE)(background_sprite, &sprite_name, 1);
  old_text2 = sprite_name;
  FREE(old_text2);
  Sprite_SetSize(dialog->background, 0, 0, 0xf90000, 0xad0000);
  Sprite_SetTextureRect(dialog->background, 0, 0, 0xf90000, 0xad0000);
  app2 = GetApp();
  screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  background_height = dialog->background->height;
  app3 = GetApp();
  Sprite_SetPosition(
      dialog->background,
      (VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer) - ((int)dialog->background->width >> 16)) *
              0x10000 >>
          1,
      (screen_height - (background_height >> 16)) * 0x10000 >> 1);
  dialog->background->is_blended = 1;
  dialog->background->blend_mode = 1;
  slot_sprite = dialog->slot_sprite;
  String_CreateLimited2((String *)&sprite_name, "gene_bank.png", NULL);
  VCALL(slot_sprite, QUAD_LOAD_TEXTURE)(slot_sprite, &sprite_name, 1);
  old_text3 = sprite_name;
  FREE(old_text3);
  dialog->slot_sprite->is_blended = 1;
  locked_sprite = dialog->locked_slot_sprite;
  String_CreateFromTextC((String *)&sprite_name, "dollers_adams_gb.png", NULL);
  VCALL(locked_sprite, QUAD_LOAD_TEXTURE)(locked_sprite, &sprite_name, 1);
  old_text4 = sprite_name;
  FREE(old_text4);
  dialog->locked_slot_sprite->is_blended = 1;
  popup_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  dialog->popup_background = popup_sprite;
  sprite_name = 0;
  *map_name = (int)"pop_up_map.png";
  map_name[1] = 0;
  map_chars = "pop_up_map.png";
  String_AssignLimited((String *)&sprite_name, (ImageSource *)&map_chars, 0);
  if (map_name[1] != 0) {
    operator_delete_array(*map_name);
  }
  VCALL(popup_sprite, QUAD_LOAD_TEXTURE)(popup_sprite, &sprite_name, 1);
  old_text5 = sprite_name;
  FREE(old_text5);
  app4 = GetApp();
  Sprite_SetSize(dialog->popup_background, 0, 0,
                 VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) * 0x10000, 0xac0000);
  Sprite_SetTextureRect(dialog->popup_background, 0, 0, 0xfd0000, 0xac0000);
  dialog->popup_background->is_blended = 1;
  dialog->item_icon = Quad_Create(NULL, GetApp()->game->engine);
  map_chars = NULL;
  color_b.x = 0x10000;
  color_a.x = 0x10000;
  top_left[1] = 0x10000;
  *map_name = 0;
  map_name[1] = 0;
  *top_left = 0;
  color_a.y = 0;
  color_a.z = 0;
  color_b.y = 0x10000;
  color_b.z = 0;
  app5 = GetApp();
  Quad_SetTranslation(
      dialog->item_icon, 0x50000,
      (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) - 36) << 16, 0);
  shade_sprite = Quad_Create(NULL, GetApp()->game->engine);
  dialog->quad = shade_sprite;
  Quad_SetCorners(shade_sprite, (Vec3 *)map_name, (Vec3 *)top_left, &color_a, &color_b);
  app6 = GetApp();
  shade_height = VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer);
  app7 = GetApp();
  Quad_SetScale(dialog->quad, VCALL(app7->game->renderer, RENDERER_GET_WIDTH)(app7->game->renderer) * 0x10000,
                shade_height * 0x10000, 0x10000);
  Quad_SetColour(dialog->quad, 0, 1, 0, 0x10000);
  dialog->quad->blend_mode = 1;
  dialog->quad->is_blended = 1;
  Quad_SetAlpha(dialog->quad, 0x10000);
  Quad_SetCorners(dialog->item_icon, (Vec3 *)map_name, (Vec3 *)top_left, &color_a, &color_b);
  app8 = GetApp();
  scaled_icon_x = 192 * VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
  Quad_SetScale(dialog->item_icon, ((int)(scaled_icon_x + ((unsigned int)(scaled_icon_x >> 31) >> 24)) >> 8) * 0x10000,
                0x580000, 0x10000);
  dialog->item_icon->blend_mode = 1;
  dialog->item_icon->is_blended = 1;
  Quad_SetAlpha(dialog->item_icon, 32768);
  left_panel = dialog->left_panel;
  frame_name = 0;
  name_text[1] = (int)"slot_selection.png";
  name_text[2] = 0;
  *name_text = (int)"slot_selection.png";
  String_AssignLimited((String *)&frame_name, (ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator_delete_array(name_text[1]);
  }
  VCALL(left_panel, QUAD_LOAD_TEXTURE)(left_panel, &frame_name, 1);
  old_text6 = frame_name;
  FREE(old_text6);
  app9 = GetApp();
  scaled_panel_width = 239 * VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
  Sprite_SetSize(dialog->left_panel, 0, 0,
                 ((int)(scaled_panel_width + ((unsigned int)(scaled_panel_width >> 31) >> 24)) >> 8) * 0x10000,
                 0x3f0000);
  switch (category) {
  default:
    break;
  case -1:
    Sprite_SetTextureRect(dialog->left_panel, 0, 0x400000, 0xef0000, 0x7f0000);
    health_panel = dialog->right_panel;
    String_CreateLimited2((String *)&frame_name, "gene_bank.png", NULL);
    VCALL(health_panel, QUAD_LOAD_TEXTURE)(health_panel, &frame_name, 1);
    old_text12 = frame_name;
    FREE(old_text12);
    Sprite_SetSize(dialog->right_panel, 0, 0, 0x340000, 0x260000);
    Sprite_SetTextureRect(dialog->right_panel, 0xc40000, 0xc60000, 0xf80000, 0xeb0000);
    Quad_SetColour(dialog->item_icon, 55312, 12058, 12058, 0x10000);
    SPRINTF(dialog, "HEALTH UPGRADED!");
    break;
  case 4:
    Sprite_SetTextureRect(dialog->left_panel, 0, 0, 0xef0000, 0x3f0000);
    eve_panel = dialog->right_panel;
    String_CreateLimited2((String *)&frame_name, "gene_bank.png", NULL);
    VCALL(eve_panel, QUAD_LOAD_TEXTURE)(eve_panel, &frame_name, 1);
    old_text7 = frame_name;
    FREE(old_text7);
    Sprite_SetSize(dialog->right_panel, 0, 0, 0x340000, 0x260000);
    Sprite_SetTextureRect(dialog->right_panel, 0xc40000, 0x980000, 0xf80000, 0xbe0000);
    Quad_SetColour(dialog->item_icon, 17039, 22806, 44564, 65535);
    SPRINTF(dialog, "EVE UPGRADED!");
    break;
  case 0:
    Sprite_SetTextureRect(dialog->left_panel, 0, 0x410000, 0xef0000, 0x800000);
    plasmid_panel = dialog->right_panel;
    String_CreateLimited2((String *)&frame_name, "gene_bank.png", NULL);
    VCALL(plasmid_panel, QUAD_LOAD_TEXTURE)(plasmid_panel, &frame_name, 1);
    old_text11 = frame_name;
    FREE(old_text11);
    Sprite_SetSize(dialog->right_panel, 0, 0, 0x340000, 0x260000);
    Sprite_SetTextureRect(dialog->right_panel, 0xc40000, 0xc60000, 0xf80000, 0xeb0000);
    Quad_SetColour(dialog->item_icon, 55312, 12058, 12058, 0x10000);
    SPRINTF(dialog, "NEW PLASMID");
    break;
  case 1:
    Sprite_SetTextureRect(dialog->left_panel, 0, 0, 0xef0000, 0x3f0000);
    physical_panel = dialog->right_panel;
    String_CreateLimited2((String *)&frame_name, "gene_bank.png", NULL);
    VCALL(physical_panel, QUAD_LOAD_TEXTURE)(physical_panel, &frame_name, 1);
    old_text10 = frame_name;
    FREE(old_text10);
    Sprite_SetSize(dialog->right_panel, 0, 0, 0x340000, 0x260000);
    Sprite_SetTextureRect(dialog->right_panel, 0xc40000, 0x980000, 0xf80000, 0xbe0000);
    Quad_SetColour(dialog->item_icon, 17039, 22806, 44564, 65535);
    SPRINTF(dialog, "NEW PHYSICAL TONIC");
    if (GetApp()->game->level->shop->unknown_d6a4 != 0 || item_type == 13) {
      break;
    }
    GetApp()->game->level->shop->unknown_d6a4 = 1;
    dialog->tonic_category = 1;
    break;
  case 2:
    Sprite_SetTextureRect(dialog->left_panel, 0, 0x7f0000, 0xef0000, 0xbe0000);
    combat_panel = dialog->right_panel;
    String_CreateFromText2((String *)&frame_name, "hack_vm_hp_loot.png", NULL);
    VCALL(combat_panel, QUAD_LOAD_TEXTURE)(combat_panel, &frame_name, 1);
    old_text9 = frame_name;
    FREE(old_text9);
    Sprite_SetSize(dialog->right_panel, 0, 0, 0x340000, 0x270000);
    Sprite_SetTextureRect(dialog->right_panel, 0xcc0000, 0xd90000, 0x1000000, 0x1000000);
    Quad_SetColour(dialog->item_icon, 19660, 34865, 9699, 0x10000);
    SPRINTF(dialog, "NEW COMBAT TONIC");
    if (GetApp()->game->level->shop->unknown_d6a8 != 0 || item_type == 15) {
      break;
    }
    GetApp()->game->level->shop->unknown_d6a8 = 1;
    engineering_or_combat = 2;
    dialog->tonic_category = engineering_or_combat;
    break;
  case 3:
    Sprite_SetTextureRect(dialog->left_panel, 0, 0xbe0000, 0xef0000, 0xfd0000);
    engineering_panel = dialog->right_panel;
    String_CreateFromText2((String *)&frame_name, "hack_vm_hp_loot.png", NULL);
    VCALL(engineering_panel, QUAD_LOAD_TEXTURE)(engineering_panel, &frame_name, 1);
    old_text8 = frame_name;
    FREE(old_text8);
    Sprite_SetSize(dialog->right_panel, 0, 0, 0x340000, 0x270000);
    Sprite_SetTextureRect(dialog->right_panel, 0xc70000, 0xb00000, 0xfb0000, 0xd70000);
    Quad_SetColour(dialog->item_icon, 56098, 28573, 6291, 0x10000);
    SPRINTF(dialog, "NEW ENGINEERING TONIC");
    if (GetApp()->game->level->shop->unknown_d6ac != 0 || item_type == 14) {
      break;
    }
    GetApp()->game->level->shop->unknown_d6ac = 1;
    engineering_or_combat = 3;
    dialog->tonic_category = engineering_or_combat;
    break;
  }
  dialog->left_panel->is_blended = 1;
  dialog->right_panel->is_blended = 1;
  dialog->category = (signed char)category;
  dialog->selected_slot = 0;
  dialog->item_type = item_type;
  dialog->is_showing_new_item = 1;
  Shop_LoadGeneItems(GetApp()->game->level->shop);
  description = (char *)((int)GetApp()->game->level->shop + 187 * dialog->item_type * 8 + 10064);
  TextDrawer_WrapText(GetApp()->game->text, description, 150);
  TextFile_Create((TextFile *)file);
  if (TextFile_Open((TextFile *)file, "gg_purchased.txt") != NULL) {
    item_count = (int)TextFile_ReadInt((TextFile *)file);
    index = 0;
    while (index < (short)item_count) {
      item_offset = 187 * index;
      TextFile_ReadLine((TextFile *)file, (char *)((int)GetApp()->game->level->shop + item_offset * 8 + 11356), 20);
      TextFile_ReadLine((TextFile *)file, (char *)((int)GetApp()->game->level->shop + item_offset * 8 + 11309), 40);
      TextFile_ReadLine((TextFile *)file, (char *)((int)GetApp()->game->level->shop + item_offset * 8 + 10809), 500);
      price = TextFile_ReadInt((TextFile *)file);
      index++;
      *(short *)((int)GetApp()->game->level->shop + item_offset * 8 + 11350) = (int)price;
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
  return dialog;
}

// Draws the box for swapping tonics: the slot row, which one is picked and the icon in it.
int RewardDialog_Draw(RewardDialog *dialog, int unused_value) {
  App *app;
  TonicRow *slot_row;
  App *app2;
  int screen_height;
  App *app3;
  App *app4;
  int scaled_left_y;
  App *app5;
  int scaled_left_x;
  App *app6;
  int scaled_right_y;
  App *app7;
  int scaled_right_x;
  App *app8;
  int scaled_top_x;
  App *app9;
  int scaled_far_x;
  App *app10;
  int scaled_lower_y;
  App *app11;
  int scaled_lower_x;
  int i;
  Quad *cursor;
  CameraNode *cursor_x;
  int cursor_y;
  short new_item_type;
  App *app12;
  App *app13;
  App *app14;
  App *app15;
  App *app16;
  App *app17;
  App *app18;
  App *app19;
  App *app20;
  App *app21;
  App *app22;
  App *app23;
  App *app24;
  App *app25;
  App *app26;
  App *app27;
  App *app28;
  App *app29;
  App *app30;
  App *app31;
  App *app32;
  Quad *equipped_item;
  LevelView *level;
  int icon;
  Quad *icon_sprite;

  if (dialog->is_showing_new_item != 0) {
    RewardDialog_DrawNewItem(dialog);
  } else if (dialog->is_showing_first_tonic != 0) {
    RewardDialog_DrawFirstTonic(dialog);
  } else if (dialog->is_showing_telekinesis_help != 0) {
    RewardDialog_DrawTelekinesisHelp(dialog);
  } else {
    if (AT(short, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 2) != dialog->max_slot_count ||
        GetApp()->game->level->shop->unknown_d6b0 != 0) {
      if (*(unsigned short *)&dialog->selected_slot != 0) {
        Sprite_SetTextureRect(dialog->button_sprite, 0x10000, 0xf30000, 0xf0000, 0x1000000);
        app = GetApp();
        Sprite_SetPosition(dialog->button_sprite, 0xf0000,
                           (VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) >> 1) + 80 << 16);
        Sprite_Render(dialog->button_sprite, 0);
      }
      slot_row = (TonicRow *)*(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4);
      if (*(unsigned short *)&slot_row->slot_count == 2) {
        if (*(unsigned short *)&dialog->selected_slot != 1) {
          Sprite_SetTextureRect(dialog->button_sprite, 0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
          app2 = GetApp();
          screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
          Sprite_SetPosition(dialog->button_sprite, 0xd70000, (screen_height >> 1) + 80 << 16);
          Sprite_Render(dialog->button_sprite, 0);
        }
      draw_panels:;
        app4 = GetApp();
        scaled_left_y = 50 * VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
        app5 = GetApp();
        scaled_left_x = 10 * VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
        Sprite_SetPosition(dialog->left_panel,
                           ((int)(scaled_left_x + ((unsigned int)(scaled_left_x >> 31) >> 24)) >> 8) * 0x10000,
                           ((int)(scaled_left_y + ((unsigned int)(scaled_left_y >> 31) >> 24)) >> 8) * 0x10000);
        Sprite_Render(dialog->left_panel, 0);
        app6 = GetApp();
        scaled_right_y = 104 * VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
        app7 = GetApp();
        scaled_right_x = 21 * VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
        Sprite_SetPosition(dialog->right_panel,
                           ((int)(scaled_right_x + ((unsigned int)(scaled_right_x >> 31) >> 24)) >> 8) * 0x10000,
                           ((int)(scaled_right_y + ((unsigned int)(scaled_right_y >> 31) >> 24)) >> 8) * 0x10000);
        Sprite_Render(dialog->right_panel, 0);
        Sprite_SetSize(dialog->slot_sprite, 0, 0, 0x50000, 0x3c0000);
        Sprite_SetTextureRect(dialog->slot_sprite, 0xf70000, 0x880000, 0xfc0000, 0xc40000);
        app8 = GetApp();
        scaled_top_x = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer) * 17;
        Sprite_SetPosition(dialog->slot_sprite,
                           ((int)(scaled_top_x + ((unsigned int)(scaled_top_x >> 31) >> 24)) >> 8) * 0x10000, 0);
        Sprite_Render(dialog->slot_sprite, 0);
        app9 = GetApp();
        scaled_far_x = 227 * VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
        Sprite_SetPosition(dialog->slot_sprite,
                           ((int)(scaled_far_x + ((unsigned int)(scaled_far_x >> 31) >> 24)) >> 8) * 0x10000, 0);
        Sprite_Render(dialog->slot_sprite, 0);
        Sprite_SetSize(dialog->slot_sprite, 0, 0, 0xa00000, 0x760000);
        Sprite_SetTextureRect(dialog->slot_sprite, 0x10000, 0x5f0000, 0xa10000, 0xd50000);
        app10 = GetApp();
        scaled_lower_y = 138 * VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
        app11 = GetApp();
        scaled_lower_x = 50 * VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer);
        Sprite_SetPosition(dialog->slot_sprite,
                           ((int)(scaled_lower_x + ((unsigned int)(scaled_lower_x >> 31) >> 24)) >> 8) * 0x10000,
                           ((int)(scaled_lower_y + ((unsigned int)(scaled_lower_y >> 31) >> 24)) >> 8) * 0x10000);
        Sprite_Render(dialog->slot_sprite, 0);
        for (i = AT(short, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 2); i < 3;
             i = (short)(i + 1)) {
          Sprite_SetSize(dialog->locked_slot_sprite, 0, 0, 0x210000, 0x210000);
          Sprite_SetTextureRect(dialog->locked_slot_sprite, 0xde0000, 0x10000, 0xfe0000, 0x210000);
          ((void (*)())Sprite_SetPosition)(
              dialog->locked_slot_sprite,
              (int)RewardDialog_GetSlotX(dialog, i, (int)RewardDialog_GetSlotY(dialog, i) + 1 << 16) + 40 << 16);
          Sprite_Render(dialog->locked_slot_sprite, 0);
        }
        switch ((unsigned int)dialog->selected_slot) {
        case 2:
          Sprite_SetSize(dialog->slot_sprite, 0, 0, 0x1f0000, 0x1f0000);
          Sprite_SetTextureRect(dialog->slot_sprite, 0xa30000, 0xa10000, 0xc20000, 0xc00000);
          cursor = dialog->slot_sprite;
          cursor_x = (CameraNode *)0x7a0000;
          cursor_y = 0xe90000;
          Sprite_SetPosition(cursor, (int)cursor_x, cursor_y);
          Sprite_Render(dialog->slot_sprite, 0);
          break;
        case 0:
          Sprite_SetSize(dialog->slot_sprite, 0, 0, 0x1f0000, 0x1f0000);
          Sprite_SetTextureRect(dialog->slot_sprite, 0xb20000, 0x750000, 0xd10000, 0x940000);
          cursor = dialog->slot_sprite;
          cursor_x = (CameraNode *)0x5c0000;
          cursor_y = 0xe90000;
          Sprite_SetPosition(cursor, (int)cursor_x, cursor_y);
          Sprite_Render(dialog->slot_sprite, 0);
          break;
        case 1:
          Sprite_SetSize(dialog->slot_sprite, 0, 0, 0xb0000, 0x280000);
          Sprite_SetTextureRect(dialog->slot_sprite, 0xa60000, 0x760000, 0xb10000, 0x9e0000);
          cursor = dialog->slot_sprite;
          cursor_x = (CameraNode *)0x770000;
          cursor_y = 0xdf0000;
          Sprite_SetPosition(cursor, (int)cursor_x, cursor_y);
          Sprite_Render(dialog->slot_sprite, 0);
          break;
        }
        new_item_type = dialog->item_type;
        Sprite_SetSize(dialog->slot_sprite, 0, 0, 0x260000, 0x270000);
        Sprite_SetTextureRect(dialog->slot_sprite, 0xa80000, 0x4c0000, 0xce0000, 0x730000);
        ((void (*)())Sprite_SetPosition)(
            dialog->slot_sprite,
            (int)RewardDialog_GetSlotX(dialog, dialog->selected_slot,
                                       (int)RewardDialog_GetSlotY(dialog, dialog->selected_slot) * 0x10000) +
                    40
                << 16);
        Sprite_Render(dialog->slot_sprite, 0);
        switch (*(unsigned short *)&dialog->item_type) {
        case 13:
        case 14:
        case 15:
        case 16:
          equipped_item =
              (Quad *)(short)SlotScreen_GetFirstSlotItem(GetApp()->game->level->slot_screen, dialog->category);
          if ((unsigned int)equipped_item == -1) {
            break;
          }
          switch ((unsigned int)equipped_item) {
          default:
            icon_sprite = NULL;
            break;
          case 0:
            app32 = GetApp();
          icon_first:;
            level = app32->game->level;
            icon = 4;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 1:
            app31 = GetApp();
          icon_second:;
            level = app31->game->level;
            icon = 35;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 2:
            app30 = GetApp();
          icon_third:;
            level = app30->game->level;
            icon = 36;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 3:
            app29 = GetApp();
          icon_fourth:;
            level = app29->game->level;
            icon = 30;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 4:
            app28 = GetApp();
          icon_fifth:;
            level = app28->game->level;
            icon = 41;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 5:
            app27 = GetApp();
          icon_sixth:;
            level = app27->game->level;
            icon = 34;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 6:
            app26 = GetApp();
          icon_seventh:;
            level = app26->game->level;
            icon = 31;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 7:
            app25 = GetApp();
          icon_eighth:;
            level = app25->game->level;
            icon = 37;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 8:
            app24 = GetApp();
          icon_ninth:;
            level = app24->game->level;
            icon = 38;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 9:
            app23 = GetApp();
          icon_tenth:;
            level = app23->game->level;
            icon = 39;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 10:
            app22 = GetApp();
          icon_11:;
            level = app22->game->level;
            icon = 40;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 11:
            app21 = GetApp();
          icon_12:;
            level = app21->game->level;
            icon = 32;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 12:
            app20 = GetApp();
          icon_13:;
            level = app20->game->level;
            icon = 33;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 13:
            app19 = GetApp();
          icon_14:;
            level = app19->game->level;
            icon = 42;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 14:
            app18 = GetApp();
          icon_15:;
            level = app18->game->level;
            icon = 43;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 15:
            app17 = GetApp();
          icon_16:;
            level = app17->game->level;
            icon = 22;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 16:
            app16 = GetApp();
          icon_17:;
            level = app16->game->level;
            icon = 44;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 17:
            app13 = GetApp();
          icon_18:;
            level = app13->game->level;
            icon = 26;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 18:
            app15 = GetApp();
          icon_19:;
            level = app15->game->level;
            icon = 27;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 19:
            app14 = GetApp();
          icon_20:;
            level = app14->game->level;
            icon = 28;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          case 20:
            app13 = GetApp();
            goto icon_18;
          case 21:
            app13 = GetApp();
            goto icon_18;
          case 22:
            app12 = GetApp();
          icon_currency:;
            level = app12->game->level;
            icon = 49;
            icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon, 35);
            break;
          }
        draw_icon:;
          Sprite_SetPosition(icon_sprite, 0x130000, 0x480000);
          equipped_item = Sprite_Render(icon_sprite, 0);
          break;
        default:
          switch (new_item_type) {
          default:
            icon_sprite = NULL;
            break;
          case 0:
            app32 = GetApp();
            goto icon_first;
          case 1:
            app31 = GetApp();
            goto icon_second;
          case 2:
            app30 = GetApp();
            goto icon_third;
          case 3:
            app29 = GetApp();
            goto icon_fourth;
          case 4:
            app28 = GetApp();
            goto icon_fifth;
          case 5:
            app27 = GetApp();
            goto icon_sixth;
          case 6:
            app26 = GetApp();
            goto icon_seventh;
          case 7:
            app25 = GetApp();
            goto icon_eighth;
          case 8:
            app24 = GetApp();
            goto icon_ninth;
          case 9:
            app23 = GetApp();
            goto icon_tenth;
          case 10:
            app22 = GetApp();
            goto icon_11;
          case 11:
            app21 = GetApp();
            goto icon_12;
          case 12:
            app20 = GetApp();
            goto icon_13;
          case 13:
            app19 = GetApp();
            goto icon_14;
          case 14:
            app18 = GetApp();
            goto icon_15;
          case 15:
            app17 = GetApp();
            goto icon_16;
          case 16:
            app16 = GetApp();
            goto icon_17;
          case 17:
            app13 = GetApp();
            goto icon_18;
          case 18:
            app15 = GetApp();
            goto icon_19;
          case 19:
            app14 = GetApp();
            goto icon_20;
          case 20:
            app13 = GetApp();
            goto icon_18;
          case 21:
            app13 = GetApp();
            goto icon_18;
          case 22:
            app12 = GetApp();
            goto icon_currency;
          }
          goto draw_icon;
        }
        return RewardDialog_DrawSlotContents(dialog);
      }
      if (*(unsigned short *)&slot_row->slot_count == 3 && *(unsigned short *)&dialog->selected_slot != 2) {
        Sprite_SetTextureRect(dialog->button_sprite, 0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
        app3 = GetApp();
        screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
        Sprite_SetPosition(dialog->button_sprite, 0xd70000, (screen_height >> 1) + 80 << 16);
        Sprite_Render(dialog->button_sprite, 0);
      }
      goto draw_panels;
    }
    RewardDialog_DrawSlotsFull(dialog);
  }
  return 0;
}

int RewardDialog_DrawFirstTonic(RewardDialog *dialog) {
  App *app;
  int title_height;
  App *app2;
  int line_height;
  App *app3;
  int second_line_y;
  TextDrawer *text_drawer;
  App *app4;
  int combat_title_height;
  App *app5;
  int combat_line_height;
  App *app6;
  App *app7;
  int physical_title_height;
  App *app8;
  int physical_line_height;
  App *app9;
  char *line_text;
  App *app10;
  int intro_height;
  App *app11;
  int equipped_y;
  App *app12;
  int types_y;
  App *app13;
  int prompt_height;

  Sprite_Render(dialog->background, 0);
  switch (dialog->tonic_category) {
  case 3:
    app = GetApp();
    title_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "ENGINEERING TONIC!", 10, (title_height >> 1) - 20, 10, 1);
    app2 = GetApp();
    line_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Engineering Tonics improve your", 10, line_height >> 1, 10, 1);
    app3 = GetApp();
    second_line_y = (VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer) >> 1) + 12;
    text_drawer = GetApp()->game->text;
    line_text = "ability to interact with machines.";
    TextDrawer_DrawText(text_drawer, line_text, 10, second_line_y, 10, 1);
    break;
  case 1:
    app7 = GetApp();
    physical_title_height = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "PHYSICAL TONIC!", 10, (physical_title_height >> 1) - 20, 10, 1);
    app8 = GetApp();
    physical_line_height = VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Physical tonics make you stronger", 10, physical_line_height >> 1, 10,
                        1);
    app9 = GetApp();
    second_line_y = (VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) >> 1) + 12;
    text_drawer = GetApp()->game->text;
    line_text = "or more powerful.";
    TextDrawer_DrawText(text_drawer, line_text, 10, second_line_y, 10, 1);
    break;
  case 2:
    app4 = GetApp();
    combat_title_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "COMBAT TONIC!", 10, (combat_title_height >> 1) - 20, 10, 1);
    app5 = GetApp();
    combat_line_height = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Combat Tonics improve your ability", 10, combat_line_height >> 1, 10, 1);
    app6 = GetApp();
    second_line_y = (VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer) >> 1) + 12;
    text_drawer = GetApp()->game->text;
    line_text = "to deal and resist damage.";
    TextDrawer_DrawText(text_drawer, line_text, 10, second_line_y, 10, 1);
    break;
  }
  app10 = GetApp();
  intro_height = VCALL(app10->game->renderer, RENDERER_GET_HEIGHT)(app10->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "You have picked up your first", 10, (intro_height >> 1) - 40, 10, 1);
  app11 = GetApp();
  equipped_y = (VCALL(app11->game->renderer, RENDERER_GET_HEIGHT)(app11->game->renderer) >> 1) + 30;
  TextDrawer_DrawText(GetApp()->game->text, "They are equipped separately from", 10, equipped_y, 10, 1);
  app12 = GetApp();
  types_y = (VCALL(app12->game->renderer, RENDERER_GET_HEIGHT)(app12->game->renderer) >> 1) + 42;
  TextDrawer_DrawText(GetApp()->game->text, "Plasmids and other types of Tonics.", 10, types_y, 10, 1);
  app13 = GetApp();
  prompt_height = VCALL(app13->game->renderer, RENDERER_GET_HEIGHT)(app13->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, prompt_height - 20, 10, 1);
  return 1;
}

int RewardDialog_DrawNewItem(RewardDialog *dialog) {
  App *app;
  App *app2;
  short item_type;
  App *app3;
  int screen_height;
  App *app4;
  int scaled_title_x;
  App *app5;
  int title_y;
  App *app6;
  int scaled_item_x;
  int text_x;
  char *item_name;
  TextDrawer *text_drawer;
  App *app7;
  App *app8;
  int scaled_unlock_x;
  char *description;
  App *app9;
  int line;
  int line_y;
  App *app10;
  int scaled_line_x;
  char *line_text;
  App *app11;
  int prompt_height;
  App *app12;
  int prompt_x;

  app = GetApp();
  Sprite_SetPosition(dialog->popup_background, 0,
                     ((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) - 157) >> 1) * 0x10000);
  Sprite_Render(dialog->popup_background, 0);
  app2 = GetApp();
  Quad_SetTranslation(dialog->item_icon, 0x1f0000,
                      ((VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) - 157) >> 1) + 76 << 16,
                      0);
  VCALL(dialog->item_icon, QUAD_RENDER)(dialog->item_icon);
  item_type = dialog->item_type;
  app3 = GetApp();
  screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  app4 = GetApp();
  scaled_title_x = 39 * VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, (char *)dialog,
                      (int)(scaled_title_x + ((unsigned int)(scaled_title_x >> 31) >> 24)) >> 8,
                      ((screen_height - 157) >> 1) + 34, 16, 1);
  switch (*(unsigned short *)&dialog->item_type) {
  case 13:
  case 14:
  case 15:
  case 16:
    app7 = GetApp();
    title_y = ((VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer) - 157) >> 1) + 49;
    app8 = GetApp();
    scaled_unlock_x = 39 * VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
    text_x = (int)(scaled_unlock_x + ((unsigned int)(scaled_unlock_x >> 31) >> 24)) >> 8;
    text_drawer = GetApp()->game->text;
    item_name = "SLOT UNLOCKED!";
    TextDrawer_DrawText(text_drawer, item_name, text_x, title_y, 16, 1);
    break;
  default:
    if (item_type == 0 || item_type == 1) {
      break;
    }
    app5 = GetApp();
    title_y = ((VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer) - 157) >> 1) + 49;
    app6 = GetApp();
    scaled_item_x = 39 * VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
    text_x = (int)(scaled_item_x + ((unsigned int)(scaled_item_x >> 31) >> 24)) >> 8;
    item_name = (char *)((int)GetApp()->game->level->shop + 187 * dialog->item_type * 8 + 10564);
    text_drawer = GetApp()->game->text;
    TextDrawer_DrawText(text_drawer, item_name, text_x, title_y, 16, 1);
    break;
  }
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  description = (char *)((int)GetApp()->game->level->shop + 187 * dialog->item_type * 8 + 10809);
  TextDrawer_WrapText(GetApp()->game->text, description, 165);
  line = 0;
  do {
    TextDrawer_SetColour(GetApp()->game->text, 0, 0, 0, 1);
    app9 = GetApp();
    line_y = ((VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) - 157) >> 1) + 11 * line + 77;
    app10 = GetApp();
    scaled_line_x = 39 * VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer);
    line_text = (char *)((int)GetApp()->game->text + 55 * line * 2 + 20);
    TextDrawer_DrawText(GetApp()->game->text, line_text,
                        (int)(scaled_line_x + ((unsigned int)(scaled_line_x >> 31) >> 24)) >> 8, line_y, 10, 1);
    TextDrawer_ClearGreyedOut(GetApp()->game->text);
    line = (short)(line + 1);
  } while (line < 8);
  app11 = GetApp();
  prompt_height = VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer);
  app12 = GetApp();
  prompt_x = (VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 1;
}

int RewardDialog_DrawSlotsFull(RewardDialog *dialog) {
  App *app;
  int line_1_height;
  App *app2;
  int line_2_height;
  App *app3;
  int line_3_height;
  App *app4;
  int line_4_height;
  App *app5;
  int line_5_y;
  App *app6;
  int line_6_y;
  App *app7;
  int line_7_y;
  App *app8;
  int line_8_y;
  App *app9;
  int line_9_y;
  App *app10;
  int prompt_height;

  Sprite_Render(dialog->background, 0);
  app = GetApp();
  line_1_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "You have run out of SLOTS and", 10, (line_1_height >> 1) - 50, 10, 1);
  app2 = GetApp();
  line_2_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "will have to replace a ", 10, (line_2_height >> 1) - 38, 10, 1);
  app3 = GetApp();
  line_3_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "PLASMID/TONIC", 10, (line_3_height >> 1) - 26, 10, 1);
  app4 = GetApp();
  line_4_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "or store it in GENE BANK.", 10, (line_4_height >> 1) - 14, 10, 1);
  app5 = GetApp();
  line_5_y = (VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer) >> 1) + 2;
  TextDrawer_DrawText(GetApp()->game->text, "You can buy more slots at a", 10, line_5_y, 10, 1);
  app6 = GetApp();
  line_6_y = (VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer) >> 1) + 14;
  TextDrawer_DrawText(GetApp()->game->text, "GATHERER's GARDEN.", 10, line_6_y, 10, 1);
  app7 = GetApp();
  line_7_y = (VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer) >> 1) + 30;
  TextDrawer_DrawText(GetApp()->game->text, "Replaced or stored plasmids/tonics", 10, line_7_y, 10, 1);
  app8 = GetApp();
  line_8_y = (VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer) >> 1) + 42;
  TextDrawer_DrawText(GetApp()->game->text, "can be re-equipped at a", 10, line_8_y, 10, 1);
  app9 = GetApp();
  line_9_y = (VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer) >> 1) + 54;
  TextDrawer_DrawText(GetApp()->game->text, "GENE BANK.", 10, line_9_y, 10, 1);
  app10 = GetApp();
  prompt_height = VCALL(app10->game->renderer, RENDERER_GET_HEIGHT)(app10->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, prompt_height - 20, 10, 1);
  return 1;
}

int RewardDialog_DrawTelekinesisHelp(RewardDialog *dialog) {
  App *app;
  int grab_height;
  App *app2;
  int throw_y;
  App *app3;
  int prompt_height;

  Sprite_Render(dialog->background, 0);
  app = GetApp();
  grab_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press (5) to GRAB objects.", 10, (grab_height >> 1) - 20, 10, 1);
  app2 = GetApp();
  throw_y = (VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) >> 1) + 10;
  TextDrawer_DrawText(GetApp()->game->text, "Press (5) again to THROW objects.", 10, throw_y, 10, 1);
  app3 = GetApp();
  prompt_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, prompt_height - 20, 10, 1);
  return 1;
}

int RewardDialog_EquipTonic(int dialog, unsigned int tonic) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  unsigned short *count_3;
  unsigned short *count_2;
  unsigned short *count;
  TonicRow *row;
  App *app;
  App *app2;

  helpers = GET_HELPER();
  switch (tonic) {
  default:
    return 0;
  case 17:
    helpers2 = helpers->GetAppInstance()->game->level->player->electrobolt;
    AT(unsigned char, helpers2, 86) = 1;
    break;
  case 18:
    helpers2 = helpers->GetAppInstance()->game->level->player->incinerate;
    AT(unsigned char, helpers2, 86) = 1;
    break;
  case 19:
    helpers2 = helpers->GetAppInstance()->game->level->player->telekinesis;
    AT(unsigned char, helpers2, 86) = 1;
    break;
  case 2:
    helpers->GetAppInstance()->game->level->player->has_eve_link = 1;
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->level->player->wrench, WEAPON_USE_AMMO)(app2->game->level->player->wrench, 3);
    break;
  case 4:
    helpers->GetAppInstance()->game->level->player->has_focused_hacker = 1;
    break;
  case 22:
    helpers->GetAppInstance()->game->level->player->has_alarm_expert = 1;
    break;
  case 5:
    helpers->GetAppInstance()->game->level->player->has_shock_tonic = 1;
    break;
  case 6:
    helpers->GetAppInstance()->game->level->player->has_armored_shell = 1;
    break;
  case 7:
    helpers->GetAppInstance()->game->level->player->has_medical_expert = 1;
    break;
  case 8:
    helpers->GetAppInstance()->game->level->player->has_extra_nutrition = 1;
    break;
  case 9:
    helpers->GetAppInstance()->game->level->player->has_hackers_delight = 1;
    break;
  case 10:
    helpers->GetAppInstance()->game->level->player->has_speedy_hacker = 1;
    break;
  case 11:
    app = helpers->GetAppInstance();
    VCALL(app->game->level->player->wrench, WEAPON_USE_AMMO)(app->game->level->player->wrench, 11);
    break;
  case 12:
    helpers->GetAppInstance()->game->level->player->has_machine_buster = 1;
    break;
  case 13:
    count = (unsigned short *)(*(int *)(AT(int, AT(int, dialog, 52), 440) + AT(unsigned char, dialog, 120) * 4) + 2);
    *(short *)&*count = *count + 1;
    row = (TonicRow *)*(int *)(AT(int, AT(int, dialog, 52), 440) + AT(unsigned char, dialog, 120) * 4);
    *(unsigned short *)((int)row->slots + row->slot_count * 2 - 2) = 65535;
    break;
  case 14:
    count_2 = (unsigned short *)(*(int *)(AT(int, AT(int, dialog, 52), 440) + AT(unsigned char, dialog, 120) * 4) + 2);
    *(short *)&*count_2 = *count_2 + 1;
    AT(unsigned short, AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + AT(unsigned char, dialog, 120) * 4), 8),
       4) = 65535;
    break;
  case 15:
  case 16:
    count_3 = (unsigned short *)(*(int *)(AT(int, AT(int, dialog, 52), 440) + AT(unsigned char, dialog, 120) * 4) + 2);
    *(short *)&*count_3 = *count_3 + 1;
  case 0:
  case 1:
  case 21:
    break;
  case 20:
    return 0;
  }
  return 1;
}

RewardDialog *RewardDialog_GetSlotX(RewardDialog *dialog, int index, int unused_value) {
  if (index == 0) {
    return (RewardDialog *)27;
  }
  if (index == 1) {
    return (RewardDialog *)69;
  }
  if (index == 2) {
    return (RewardDialog *)111;
  }
  return dialog;
}

RewardDialog *RewardDialog_GetSlotY(RewardDialog *dialog, int index) {
  if (index == 0) {
    return (RewardDialog *)201;
  }
  if (index == 1) {
    return (RewardDialog *)186;
  }
  if (index == 2) {
    return (RewardDialog *)202;
  }
  return dialog;
}

int RewardDialog_UnequipTonic(RewardDialog *dialog, unsigned int tonic) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app;
  App *app2;

  helpers = GET_HELPER();
  switch (tonic) {
  default:
    return 0;
  case 17:
    helpers2 = helpers->GetAppInstance()->game->level->player->electrobolt;
    AT(unsigned char, helpers2, 86) = 0;
    break;
  case 18:
    helpers2 = helpers->GetAppInstance()->game->level->player->incinerate;
    AT(unsigned char, helpers2, 86) = 0;
    break;
  case 19:
    helpers2 = helpers->GetAppInstance()->game->level->player->telekinesis;
    AT(unsigned char, helpers2, 86) = 0;
    break;
  case 2:
    helpers->GetAppInstance()->game->level->player->has_eve_link = 0;
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->level->player->wrench, WEAPON_IS_READY)(app2->game->level->player->wrench, 3);
    break;
  case 4:
    helpers->GetAppInstance()->game->level->player->has_focused_hacker = 0;
    break;
  case 22:
    helpers->GetAppInstance()->game->level->player->has_alarm_expert = 0;
    break;
  case 5:
    helpers->GetAppInstance()->game->level->player->has_shock_tonic = 0;
    break;
  case 6:
    helpers->GetAppInstance()->game->level->player->has_armored_shell = 0;
    break;
  case 7:
    helpers->GetAppInstance()->game->level->player->has_medical_expert = 0;
    break;
  case 8:
    helpers->GetAppInstance()->game->level->player->has_extra_nutrition = 0;
    break;
  case 9:
    helpers->GetAppInstance()->game->level->player->has_hackers_delight = 0;
    break;
  case 10:
    helpers->GetAppInstance()->game->level->player->has_speedy_hacker = 0;
    break;
  case 11:
    app = helpers->GetAppInstance();
    VCALL(app->game->level->player->wrench, WEAPON_IS_READY)(app->game->level->player->wrench, 11);
    break;
  case 12:
    helpers->GetAppInstance()->game->level->player->has_machine_buster = 0;
  case 0:
  case 1:
  case 13:
  case 14:
  case 15:
  case 16:
  case 21:
    break;
  case 20:
    return 0;
  }
  return 1;
}

// Lets the player pick which tonic slot the new tonic goes into, or send it to the gene bank.
int RewardDialog_Update(RewardDialog *dialog, int unused_value) {
  App *app;
  App *app2;
  App *app3;
  int key;
  App *app4;
  Slots2 *slot;
  unsigned short *count;
  int equipped_item;
  unsigned short *slot_count;
  unsigned short *screen_count;
  unsigned short item_type;
  App *(*get_app)();
  int old_item;
  BrewHelpers *helpers;
  int plasmid_slot;
  BrewHelpers *helpers2;
  int new_plasmid_slot;
  unsigned char *pickup_counter;
  BrewHelpers *helpers3;
  App *app5;
  unsigned char *skip_counter;
  BrewHelpers *helpers4;

  if (dialog->is_showing_new_item != 0) {
    RewardDialog_UpdateNewItem(dialog);
  } else if (dialog->is_showing_first_tonic != 0) {
    RewardDialog_UpdateFirstTonic(dialog);
  } else if (dialog->is_showing_telekinesis_help != 0) {
    RewardDialog_UpdateTelekinesisHelp(dialog);
  } else if (AT(short, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 2) ==
                 dialog->max_slot_count &&
             GetApp()->game->level->shop->unknown_d6b0 == 0) {
    RewardDialog_UpdateSlotsFull(dialog);
  } else {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_RIGHT) != 0) {
      if (dialog->selected_slot < 2 && AT(short, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4),
                                          2) > dialog->selected_slot + 1) {
        dialog->selected_slot++;
      }
      key = KEY_RIGHT;
      app2 = GetApp();
      Game_QueueKeyRelease(app2->game, key);
    } else {
      app3 = GetApp();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_LEFT) != 0) {
        if (dialog->selected_slot > 0) {
          dialog->selected_slot--;
        }
        key = KEY_LEFT;
        app2 = GetApp();
        Game_QueueKeyRelease(app2->game, key);
      } else {
        app4 = GetApp();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_LEFT) != 0) {
          GetApp()->game->level->event_sender = NULL;
          slot = (Slots2 *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                            dialog->selected_slot * 2);
          if (*(unsigned short *)&*slot - 65280 == 255) {
            switch (*(unsigned short *)&dialog->item_type) {
            case 13:
            case 14:
            case 15:
            case 16:
              equipped_item = SlotScreen_GetFirstSlotItem(GetApp()->game->level->slot_screen, dialog->category);
              if (equipped_item == -1) {
                break;
              }
              *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                         dialog->selected_slot * 2) = equipped_item;
              slot_count = (unsigned short *)(*(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4) + 4);
              *(short *)&*slot_count = *slot_count + 1;
              RewardDialog_EquipTonic((int)dialog, (short)equipped_item);
              screen_count =
                  (unsigned short *)(*(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + dialog->category * 4) +
                                     4);
              *(short *)&*screen_count = *screen_count - 1;
              *(unsigned short *)AT(
                  int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + dialog->category * 4), 8) = 65535;
              SlotScreen_CloseGap(GetApp()->game->level->slot_screen, dialog->category);
              break;
            default:
              slot->unknown_0 = dialog->item_type;
              count = (unsigned short *)(*(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4) + 4);
              *(short *)&*count = *count + 1;
              RewardDialog_EquipTonic((int)dialog, dialog->item_type);
              break;
            }
            if (*(unsigned short *)&dialog->item_type == 18) {
            select_incinerate:;
              helpers2 = dialog->player;
              new_plasmid_slot = 1;
              Player_SelectPlasmid((Arms *)helpers2, 1, new_plasmid_slot);
            } else if (*(unsigned short *)&dialog->item_type == 19) {
            select_telekinesis:;
              helpers2 = dialog->player;
              new_plasmid_slot = 2;
              Player_SelectPlasmid((Arms *)helpers2, 1, new_plasmid_slot);
            }
          } else {
            item_type = dialog->item_type;
            get_app = GET_HELPER()->GetAppInstance;
            if (item_type == 13 || (item_type == 14 || (item_type == 15 || item_type == 16))) {
              old_item = SlotScreen_GetFirstSlotItem(get_app()->game->level->slot_screen, dialog->category);
              if (old_item != -1) {
                *(short *)AT(int, *(int *)(AT(int, GetApp()->game->level->slot_screen, 44) + dialog->category * 4), 8) =
                    *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                               dialog->selected_slot * 2);
                RewardDialog_UnequipTonic(
                    dialog, *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                                       dialog->selected_slot * 2));
                *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                           dialog->selected_slot * 2) = old_item;
                RewardDialog_EquipTonic((int)dialog, (short)old_item);
                helpers = dialog->player;
                if (AT(unsigned char, helpers, 560) == 2) {
                  if (old_item == 18) {
                    plasmid_slot = 1;
                    Player_SelectPlasmid((Arms *)helpers, 1, plasmid_slot);
                  } else if (old_item == 19) {
                    plasmid_slot = 2;
                    Player_SelectPlasmid((Arms *)helpers, 1, plasmid_slot);
                  }
                }
              }
            } else {
              SlotScreen_AddItem(
                  get_app()->game->level->slot_screen, dialog->category,
                  *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                             dialog->selected_slot * 2));
              RewardDialog_UnequipTonic(
                  dialog, *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                                     dialog->selected_slot * 2));
              *(short *)(AT(int, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 8) +
                         dialog->selected_slot * 2) = dialog->item_type;
              RewardDialog_EquipTonic((int)dialog, dialog->item_type);
            }
            switch (*(unsigned short *)&dialog->item_type) {
            case 18:
              goto select_incinerate;
            case 19:
              goto select_telekinesis;
            }
          }
          if (GetApp()->game->level->previous_state != 7) {
            switch (dialog->item_type) {
            default:
              pickup_counter = &GetApp()->game->level->tonics_collected;
              *(signed char *)&*pickup_counter = *pickup_counter + 1;
            case 17:
            case 18:
            case 19:
            case 20:
              break;
            }
          }
          helpers3 = GET_HELPER();
          if (GetApp()->game->level->previous_state == 7) {
            Level_ReturnToPreviousState(helpers3->GetAppInstance()->game->level);
          } else {
            Level_ChangeState(helpers3->GetAppInstance()->game->level, 35, 10);
          }
        }
      }
    }
    if (AT(short, *(int *)(AT(int, AT(int, dialog, 52), 440) + dialog->category * 4), 2) == dialog->max_slot_count) {
      app5 = GetApp();
      if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_RIGHT) != 0) {
        GetApp()->game->level->event_sender = NULL;
        if (GetApp()->game->level->previous_state != 7) {
          switch (dialog->item_type) {
          default:
            skip_counter = &GetApp()->game->level->tonics_collected;
            *(signed char *)&*skip_counter = *skip_counter + 1;
          case 17:
          case 18:
          case 19:
          case 20:
            break;
          }
        }
        SlotScreen_AddItem(GetApp()->game->level->slot_screen, dialog->category, dialog->item_type);
        helpers4 = GET_HELPER();
        if (GetApp()->game->level->previous_state == 7) {
          Level_ReturnToPreviousState(helpers4->GetAppInstance()->game->level);
        } else {
          Level_ChangeState(helpers4->GetAppInstance()->game->level, 35, 10);
        }
        Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
      }
    }
  }
  return 0;
}

int RewardDialog_UpdateFirstTonic(RewardDialog *dialog) {
  App *app;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
    dialog->is_showing_first_tonic = 0;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  return 1;
}

int RewardDialog_UpdateNewItem(RewardDialog *dialog) {
  unsigned short item_type;
  unsigned char category;
  int player;
  TonicRow *row;
  int slot;
  TonicRow *free_row;
  int free_slot;
  int next;
  int filled;
  App *app;
  unsigned short chosen_type;

  dialog->selected_slot = 0;
  if (dialog->is_showing_new_item != 0) {
    dialog->max_slot_count = 0;
    item_type = dialog->item_type;
    if (item_type != 0 && item_type != 1) {
      category = *(signed char *)&dialog->category;
      player = (int)dialog->player;
      slot = 0;
      while ((row = (TonicRow *)*(int *)(AT(int, player, 440) + category * 4))->slot_count > slot) {
        next = (short)(slot + 1);
        if (*(unsigned short *)((int)row->slots + slot * 2) - 65280 == 255) {
          slot = next;
          continue;
        }
        filled = dialog->max_slot_count;
        dialog->max_slot_count = filled + 1;
        slot = next;
      }
      if (item_type != 0 && item_type != 1) {
        free_slot = 0;
        while ((free_row = (TonicRow *)*(int *)(AT(int, player, 440) + category * 4))->slot_count > free_slot) {
          if (*(unsigned short *)((int)free_row->slots + free_slot * 2) - 65280 != 255) {
            dialog->selected_slot = 0;
            free_slot = (short)(free_slot + 1);
            continue;
          }
          dialog->selected_slot = free_slot;
          break;
        }
      }
    }
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
      dialog->is_showing_new_item = 0;
      chosen_type = dialog->item_type;
      if (chosen_type == 13 || chosen_type == 14 || chosen_type == 15 || chosen_type == 16) {
        RewardDialog_EquipTonic((int)dialog, dialog->item_type);
      } else if (chosen_type == 0 || chosen_type == 1) {
        Level_ReturnToPreviousState(GetApp()->game->level);
      } else if (dialog->tonic_category == 1 || dialog->tonic_category == 2 || dialog->tonic_category == 3) {
        dialog->is_showing_first_tonic = 1;
      }
      if (*(unsigned short *)&dialog->item_type == 19) {
        dialog->is_showing_telekinesis_help = 1;
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
  }
  return 1;
}

int RewardDialog_UpdateSlotsFull(RewardDialog *dialog) {
  App *app;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
    GetApp()->game->level->shop->unknown_d6b0 = 1;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  return 1;
}

int RewardDialog_UpdateTelekinesisHelp(RewardDialog *dialog) {
  App *app;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
    dialog->is_showing_telekinesis_help = 0;
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  return 1;
}

Quad *RewardDialog_Destroy(RewardDialog *dialog, int should_free) {
  Quad *background;
  Quad *sprite;

  if (dialog->left_panel != NULL) {
    VCALL(dialog->left_panel, QUAD_DESTROY)(dialog->left_panel, 1);
    dialog->left_panel = NULL;
  }
  if (dialog->right_panel != NULL) {
    VCALL(dialog->right_panel, QUAD_DESTROY)(dialog->right_panel, 1);
    dialog->right_panel = NULL;
  }
  if (dialog->slot_sprite != NULL) {
    VCALL(dialog->slot_sprite, QUAD_DESTROY)(dialog->slot_sprite, 1);
    dialog->slot_sprite = NULL;
  }
  if (dialog->locked_slot_sprite != NULL) {
    VCALL(dialog->locked_slot_sprite, QUAD_DESTROY)(dialog->locked_slot_sprite, 1);
    dialog->locked_slot_sprite = NULL;
  }
  if (dialog->popup_background != NULL) {
    VCALL(dialog->popup_background, QUAD_DESTROY)(dialog->popup_background, 1);
    dialog->popup_background = NULL;
  }
  if (dialog->item_icon != NULL) {
    VCALL(dialog->item_icon, QUAD_DESTROY)(dialog->item_icon, 1);
    dialog->item_icon = NULL;
  }
  if (dialog->quad != NULL) {
    VCALL(dialog->quad, QUAD_DESTROY)(dialog->quad, 1);
    dialog->quad = NULL;
  }
  if (dialog->button_sprite != NULL) {
    VCALL(dialog->button_sprite, QUAD_DESTROY)(dialog->button_sprite, 1);
    dialog->button_sprite = NULL;
  }
  background = dialog->background;
  if (background != NULL) {
    sprite = background;
    background = (Quad *)VCALL(sprite, QUAD_DESTROY)(sprite, 1);
    dialog->background = NULL;
  }
  if (should_free != 0) {
    return (Quad *)operator_delete((int)dialog);
  }
  return background;
}

Marker *GoalMarker_Create(Marker *marker, char *name) {
  int index;
  int *field;

  if (marker == NULL) {
    marker = (Marker *)operator_new(552);
    if (marker == NULL) {
      marker = NULL;
    } else {
      goto set_up;
    }
  } else {
  set_up:;
    Array_Construct((int)&marker->coder, (int)marker + 552, 28, (int)PointerList_Create);
    GoalMarker_SetName(marker, name);
    GoalMarker_LoadArrow(marker);
    marker->unknown_82 = 65535;
    field = (int *)((int)marker + 52);
    *field = 1;
    marker->unknown_38 = 65535;
    marker->x = 0;
    marker->y = 0;
    marker->z = 0;
    marker->unknown_80 = 65535;
    index = 0;
    do {
      *(unsigned short *)((int)marker + index * 28 + 158) = 65535;
      index++;
    } while (index < 5);
    marker->unknown_70 = 1;
    marker->unknown_74 = 0;
    marker->unknown_78 = 0;
  }
  return marker;
}

int GoalMarker_LoadArrow(Marker *marker) {
  int *model;

  model = (int *)Model_Create(NULL, GetApp()->game->engine);
  marker->model = model;
  Model_Load((ModelView *)model, "arrow.m3d");
  VCALL(marker->model, MODEL_SET_SCALE)(marker->model, 0, 0, 0);
  return VCALL(marker->model, MODEL_SET_ROTATION)(marker->model, 0, 0, 0);
}

int GoalMarker_SetName(Marker *marker, char *name) {
  STRLEN(name);
  return STRCPY(marker->unknown_3a, name);
}

Target10 *Widget_Assign(Target10 *target, Source4 *source) {
  target->unknown_114 = source->unknown_114;
  target->unknown_120 = source->unknown_120;
  target->unknown_128 = source->unknown_128;
  target->unknown_12c = source->unknown_12c;
  target->unknown_130 = source->unknown_130;
  BoundingBox_Assign((BoundingBox *)((int)target + 140), (BoundingBox *)((int)source + 140));
  BoundingSphere_Copy(&target->sphere, &source->empty_list);
  target->unknown_151 = source->unknown_151;
  String_Assign((BoundingBox *)((int)target + 128), (int *)((int)source + 128));
  return target;
}

void Widget_DrawCircle(Widget *widget) {
  int *renderer;
  int y;
  Widget *self;
  Widget *self_again;

  renderer = widget->unknown_18->unknown_20;
  self = widget;
  y = VCALL(self, 44)(self);
  self_again = widget;
  VCALL(renderer, RENDERER_SHUTDOWN)(renderer, VCALL(self_again, 40)(self_again) * 0x10000, y * 0x10000, 0x2d0000,
                                     0x10000, 0x640000);
}

int LabelRows_PickRow(LabelRows *rows, int row, int label) {
  int i;
  unsigned char placed;
  unsigned int j;
  int distance;
  LabelRows *slot;
  short shift;
  short new_shift;

  if (row <= 270) {
    for (i = 0; rows->label_count > i; i = (i + 1) & 255) {
      if (STRCMP((int)rows + 67 * label * 4 + 16620, (int)rows + 67 * i * 4 + 16620) == 0 &&
          *(short *)((int)rows + 67 * *(short *)((int)rows + i * 2 + 30124) * 4 + 16872) == row) {
        return -1;
      }
    }
    placed = *(signed char *)&rows->placed_count;
    for (j = 0; placed > j; j = (j + 1) & 255) {
      distance = *(short *)((int)rows + j * 2 + 30024) - row;
      if (distance < 0) {
        distance = -distance;
      }
      if (distance < 15) {
        slot = (LabelRows *)((int)rows + j * 2);
        shift = slot->placed_rows;
        if (shift - row < 0) {
          new_shift = (short)(shift + 15);
          slot->placed_rows = new_shift;
          *(short *)((int)rows + rows->placed_count * 2 + 30124) = label;
          *(short *)((int)rows + rows->placed_count * 2 + 30024) = slot->placed_rows;
          rows->placed_count = (signed char)(rows->placed_count + 1);
          return slot->placed_rows;
        }
        if (shift == row) {
          return row;
        }
        new_shift = (short)(shift - 15);
        slot->placed_rows = new_shift;
        *(short *)((int)rows + rows->placed_count * 2 + 30124) = label;
        *(short *)((int)rows + rows->placed_count * 2 + 30024) = slot->placed_rows;
        rows->placed_count = (signed char)(rows->placed_count + 1);
        return slot->placed_rows;
      }
    }
    *(short *)((int)rows + placed * 2 + 30124) = label;
    *(short *)((int)rows + rows->placed_count * 2 + 30024) = row;
    rows->placed_count = (signed char)(rows->placed_count + 1);
  }
  return row;
}
