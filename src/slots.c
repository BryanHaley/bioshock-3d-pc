// The screens for choosing plasmids and tonics.

#include "bioshock.h"

int SlotScreen_AddItem(SlotScreen *slot_screen, int track_index, int item) {
  unsigned short *count_field;
  ItemList *list;

  count_field = (unsigned short *)(*(int *)(AT(int, slot_screen, 44) + track_index * 4) + 4);
  *(short *)&*count_field = *count_field + 1;
  list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + track_index * 4);
  *(short *)((int)list->items + list->count * 2) = item;
  return 1;
}

int SlotScreen_ApplyItemEffect(SlotScreen *slot_screen, unsigned int item) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app;
  App *app2;

  helpers = GET_HELPER();
  switch (item) {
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

// Shuffles the remaining items down after one is taken out.
void SlotScreen_CloseGap(SlotScreen *slot_screen, int track_index) {
  ItemList *list;
  Items *items;
  int index;
  Items *entry;

  list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + track_index * 4);
  items = list->items;
  index = 0;
  do {
    if (*(unsigned short *)((int)items + index * 2) - 65280 == 255 && list->count >= index) {
      while (index < 5) {
        entry = (Items *)(AT(int, *(int *)(AT(int, slot_screen, 44) + track_index * 4), 8) + index * 2);
        index = (short)(index + 1);
        entry->item = entry->next_item;
      }
      return;
    }
    index = (short)(index + 1);
  } while (index < 6);
}

int SlotScreen_GetFirstSlotItem(SlotScreen *slot_screen, int track_index) {
  ItemList *list;

  list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + track_index * 4);
  if (*(unsigned short *)&*list->items - 65280 != 255) {
    return list->items->item;
  }
  return -1;
}

Quad *SlotScreen_GetItemIcon(SlotScreen *slot_screen, unsigned int item) {
  BrewHelpers *helpers;
  LevelView *level;
  App *app;
  int image_id;

  helpers = GET_HELPER();
  switch (item) {
  default:
    return NULL;
  case 0:
    image_id = 4;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 1:
    image_id = 35;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 2:
    image_id = 36;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 3:
    image_id = 30;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 4:
    image_id = 41;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 5:
    image_id = 34;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 6:
    image_id = 31;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 7:
    image_id = 37;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 8:
    image_id = 38;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 9:
    image_id = 39;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 10:
    image_id = 40;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 11:
    image_id = 32;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 12:
    image_id = 33;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 13:
    image_id = 42;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 14:
    image_id = 43;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 15:
    image_id = 22;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 16:
    image_id = 44;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 17:
    app = helpers->GetAppInstance();
    level = app->game->level;
    image_id = 26;
    break;
  case 18:
    image_id = 27;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 19:
    image_id = 28;
    level = helpers->GetAppInstance()->game->level;
    break;
  case 20:
    app = helpers->GetAppInstance();
    level = app->game->level;
    image_id = 26;
    break;
  case 21:
    app = helpers->GetAppInstance();
    level = app->game->level;
    image_id = 26;
    break;
  case 22:
    level = helpers->GetAppInstance()->game->level;
    image_id = 49;
    break;
  }
  return Level_GetIconSprite((LevelIcons *)level, image_id, 35);
}

char *SlotScreen_GetItemName(SlotScreen *slot_screen, Quad *item) {
  switch ((int)item) {
  default:
    break;
  case -1:
    return "Empty Slot";
  case 17:
    return "Electro Bolt";
  case 18:
    return "Incinerate!";
  case 19:
    return "Telekinesis";
  case 2:
    return "Eve Link";
  case 21:
    return "Blood Lust";
  case 3:
    return "Wrench Jockey";
  case 4:
    return "Focused Hacker";
  case 22:
    return "Alarm Expert";
  case 5:
    return "Static Damage";
  case 6:
    return "Armored Shell";
  case 7:
    return "Medical Expert";
  case 8:
    return "Extra Nutrition";
  case 9:
    return "Hacker's Delight";
  case 10:
    return "Speedy Hacker";
  case 11:
    return "Wrench Lurker";
  case 12:
    return "Machine Buster";
  case 0:
  case 1:
  case 13:
  case 14:
  case 15:
  case 16:
  case 20:
    break;
  }
  return (char *)empty_item_name;
}

char *SlotScreen_GetItemTrack(char *slot_screen, unsigned int item) {
  switch (item) {
  default:
    return slot_screen;
  case 0:
    return (char *)-1;
  case 1:
    return (char *)4;
  case 2:
    break;
  case 3:
    return (char *)2;
  case 4:
    return (char *)3;
  case 5:
    return (char *)2;
  case 6:
    return (char *)2;
  case 7:
    break;
  case 8:
    break;
  case 9:
    break;
  case 10:
    return (char *)3;
  case 11:
    return (char *)2;
  case 12:
    return (char *)2;
  case 13:
    break;
  case 14:
    return (char *)3;
  case 15:
    return (char *)2;
  case 16:
    return NULL;
  case 17:
    return slot_screen;
  case 18:
    return slot_screen;
  case 19:
    return slot_screen;
  case 20:
    return slot_screen;
  case 21:
    break;
  case 22:
    return (char *)3;
  }
  return (char *)1;
}

// Switches off the bonus of a tonic or power that was taken out of a slot.
int SlotScreen_RemoveItemEffect(SlotScreen *slot_screen, unsigned int item, int slot, ItemList *list) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app;
  App *app2;

  helpers = GET_HELPER();
  switch (item) {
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

// Draws the screen where the player arranges plasmids and tonics.
int SlotScreen_Render(SlotScreen *slot_screen, int unused_value) {
  char description[300];
  unsigned char *frame_counter;
  int is_replacing;
  signed char is_browsing;
  int page;
  int shift;
  char *header_y;
  int piece;
  int text_index;
  SlotScreen *text_block;
  unsigned int index;
  signed char letter;
  int length;
  BrewHelpers *helpers;
  int i;
  char *line;
  int track_row;
  int highlight_offset;
  int track_index;
  SlotTrack *track;
  int j;
  int empty_track;
  int k;
  App *app;
  int up_screen_height;
  App *app2;
  App *app3;
  int down_screen_height;
  App *app4;
  App *app5;
  int hint_y;
  App *app6;
  int back_y;
  App *app7;
  int screen_width;
  short item;
  Quad *icon;

  frame_counter = &GetApp()->game->level->frame;
  *frame_counter = (signed char)(*frame_counter + 1);
  VCALL(AT(int, slot_screen, 64), 8)(AT(int, slot_screen, 64));
  is_replacing = AT(int, slot_screen, 20);
  is_browsing = is_replacing == 0;
  page = is_replacing;
  if (is_replacing == 0) {
    page = AT(int, slot_screen, 16);
    is_browsing = page == 0;
  }
  shift = 0;
  if (!is_browsing) {
    shift = 40;
  }
  Sprite_SetSize((Quad *)AT(int, slot_screen, 8), 0, 0, 0x1c0000, 0x420000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 8), 0x940000, 0xb50000, 0xad0000, 0x1000000);
  header_y = (char *)((shift + 64) << 16);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 8), 0x1b0000, (int)header_y);
  Sprite_Render((Quad *)AT(int, slot_screen, 8), 0);
  piece = 0;
  do {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 8), 0, 0, 0x230000, 0x420000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 8), 0xb20000, 0xb50000, 0xcb0000, 0x1000000);
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 8), (35 * piece + 55) << 16, (int)header_y);
    Sprite_Render((Quad *)AT(int, slot_screen, 8), 0);
    piece = (short)(piece + 1);
  } while (piece < 4);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 8), 0, 0, 0x1c0000, 0x420000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 8), 0xcc0000, 0xb50000, 0xe50000, 0x1000000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 8), 0xb90000, (int)header_y);
  Sprite_Render((Quad *)AT(int, slot_screen, 8), 0);
  text_index = AT(int, slot_screen, 20);
  if (text_index == 0) {
    if (AT(short, slot_screen, 26) == 0) {
      text_index = 13;
    } else if (AT(short, slot_screen, 26) == 1) {
      text_index = 14;
    } else if (AT(short, slot_screen, 26) == 2) {
      text_index = 16;
    } else if (AT(short, slot_screen, 26) == 3) {
      text_index = 15;
    }
    text_block = (SlotScreen *)((int)slot_screen + 135 * text_index * 4);
    index = 0;
    length = 0;
    for (; (unsigned int)STRLEN(text_block->description) > index; index++) {
      letter = *(signed char *)&text_block->description[index];
      *(signed char *)&description[length] = letter;
      length = (short)(length + 1);
    }
    for (; length < 300; length = (short)(length + 1)) {
      description[length] = 0;
    }
    helpers = TextDrawer_WrapText(GetApp()->game->text, description, 180);
    for (i = 0; i < (int)helpers; i = (short)(i + 1)) {
      line = (char *)((int)GetApp()->game->text + 55 * i * 2 + 20);
      TextDrawer_DrawText(GetApp()->game->text, line, 37, shift + i * 12 + 73, 10, 0);
    }
  }
  if (AT(int, slot_screen, 16) == 1) {
    SlotScreen_RenderSlotPicker(slot_screen);
    return 1;
  }
  track_row = 0;
  do {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0xaa0000, 0x260000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x560000, 0x620000, 0x1000000, 0x880000);
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x240000, (19 * track_row * 2 + 128) << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
    track_row = (short)(track_row + 1);
  } while (track_row < 4);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x290000, 0x190000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0, 0x5d0000, 0x290000, 0x760000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x290000, 0x880000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x290000, 0x190000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0, 0x760000, 0x290000, 0x8f0000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x290000, 0xae0000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x290000, 0x190000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0, 0x8f0000, 0x290000, 0xa80000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x290000, 0xd30000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x290000, 0x190000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0, 0xa80000, 0x290000, 0xc10000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x290000, 0xfa0000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0xa10000, 0x240000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x580000, 0x890000, 0xf90000, 0xad0000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x270000,
                     (37 * AT(unsigned short, slot_screen, 26) + AT(unsigned short, slot_screen, 26) + 130) << 16);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x290000, 0x190000);
  highlight_offset = 25 * AT(unsigned short, slot_screen, 26);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x2a0000, (highlight_offset + 93) << 16, 0x530000,
                        (highlight_offset + 118) << 16);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), 0x290000,
                     (39 * AT(unsigned short, slot_screen, 26) + 136 - AT(unsigned short, slot_screen, 26)) * 0x10000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  track_index = 0;
  do {
    for (j = 0;
         (track = (SlotTrack *)*(int *)(AT(int, AT(int, slot_screen, 12), 440) + track_index * 4))->slot_count > j;
         j = (short)(j + 1)) {
      item = track->items[j];
      if (item != -1) {
        icon = SlotScreen_GetItemIcon(slot_screen, item);
        Sprite_SetPosition(icon, (39 * j + 89) << 16, (34 * track_index + track_index * 4 + 130) << 16);
        Sprite_Render(icon, 0);
      }
    }
    track_index = (short)(track_index + 1);
  } while (track_index < 4);
  empty_track = 0;
  do {
    for (k = AT(short, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + empty_track * 4), 2); k < 3;
         k = (short)(k + 1)) {
      Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x210000, 0x210000);
      Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0xde0000, 0x220000, 0xff0000, 0x430000);
      Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), (39 * k + 89) << 16,
                         (34 * empty_track + empty_track * 4 + 130) << 16);
      Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
    }
    empty_track = (short)(empty_track + 1);
  } while (empty_track < 4);
  if (AT(short, slot_screen, 26) > 0) {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0xd0000, 0xd0000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0x1e0000, 0xff0000);
    app = GetApp();
    up_screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    app2 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4),
                       (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) - 30) << 16,
                       (up_screen_height >> 1) - 10 << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
    if (AT(short, slot_screen, 26) >= 3) {
      goto draw_help;
    }
  }
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0xd0000, 0xd0000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x200000, 0xf20000, 0x2d0000, 0xff0000);
  app3 = GetApp();
  down_screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  app4 = GetApp();
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4),
                     (VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) - 30) << 16,
                     (down_screen_height >> 1) + 110 << 16);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
draw_help:;
  TextDrawer_WrapText(GetApp()->game->text,
                      "  Use the Up and Down arrow keys to choose a track and press LSK to confirm.", 230);
  TextDrawer_DrawAllLines(GetApp()->game->text, 15, 35, 10, 0);
  app5 = GetApp();
  hint_y = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Select Track (LSK)", 5, hint_y - 15, 10, 0);
  app6 = GetApp();
  back_y = VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer);
  app7 = GetApp();
  screen_width = VCALL(app7->game->renderer, RENDERER_GET_WIDTH)(app7->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Back (RSK)", screen_width - 65, back_y - 15, 10, 0);
  return 0;
}

void SlotScreen_RenderReplaceList(SlotScreen *slot_screen, int unused_bottom, int unused_x, int unused_y) {
  int column;
  int entry;
  int row_offset;
  ItemList *list;
  short entry_item;
  char *item_name;
  App *app;
  int cursor_column;
  ItemList *cursor_list;
  Items *cursor_entry;
  ItemList **pending_list;
  short cursor_item;
  int has_moved;
  Quad *icon;
  char *cursor_name;
  ItemList *text_list;
  Items *text_entry;
  ItemList **text_pending_list;
  short text_item;
  BrewHelpers *helpers;
  int i;
  App *app2;
  int up_screen_height;
  App *app3;
  App *app4;
  int down_screen_height;
  App *app5;
  BrewHelpers *helpers2;
  App *app6;
  App *app7;
  int hint_y;
  App *app8;
  int back_y;
  App *app9;
  int screen_width;
  char *line;

  column = 0;
  entry = 0;
  do {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x560000, 0xd0000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x580000, 0xb60000, 0xa40000, 0xc20000);
    row_offset = 13 * (entry - column * 3);
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), (11 * column * 8 + 34) << 16, (row_offset + 118) << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
    list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4);
    if (list->count >= entry) {
      entry_item = *(short *)((int)list->items + entry * 2);
      if (entry_item != -1) {
        item_name = SlotScreen_GetItemName(slot_screen, (Quad *)entry_item);
        app = GetApp();
        TextDrawer_DrawText(app->game->text, item_name, 77 * column + 52, row_offset + 119, 10, 0);
      }
    } else if (list->count + 1 == entry && *(short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) != -1) {
      item_name = SlotScreen_GetItemName(slot_screen, (Quad *)*(short *)AT(int, *(int *)AT(int, slot_screen, 52), 8));
      app = GetApp();
      TextDrawer_DrawText(app->game->text, item_name, 77 * column + 52, row_offset + 119, 10, 0);
    }
    if ((entry & 1) == 0 && entry != 0) {
      column = (short)(column + 1);
    }
    if (column > 1) {
      column = 1;
    }
    entry = (short)(entry + 1);
  } while (entry < 6);
  cursor_column = 0;
  if (AT(short, slot_screen, 28) % 3 == 0) {
    if (AT(unsigned short, slot_screen, 28) != 0) {
      cursor_column = 1;
    }
  }
  if (cursor_column > 1) {
    cursor_column = 1;
  }
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x560000, 0xc0000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x3f0000, 0xf40000, 0x8b0000, 0x1000000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), (11 * cursor_column * 8 + 34) << 16,
                     (13 * (AT(unsigned short, slot_screen, 28) - cursor_column * 3) + 118) << 16);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  cursor_list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4);
  if (cursor_list->count >= AT(short, slot_screen, 28)) {
    cursor_entry = (Items *)((int)cursor_list->items + AT(short, slot_screen, 28) * 2);
  } else {
    pending_list = (ItemList **)AT(int, slot_screen, 52);
    cursor_entry = (*pending_list)->items;
  }
  cursor_item = cursor_entry->item;
  if (cursor_item != -1) {
    has_moved = AT(int, slot_screen, 40);
    if (has_moved != 0) {
      icon = SlotScreen_GetItemIcon(slot_screen, cursor_item);
      Sprite_SetPosition(icon, (19 * AT(unsigned short, slot_screen, 60) * 2 + 65) << 16, 0x400000);
      Sprite_Render(icon, 0);
      cursor_name = SlotScreen_GetItemName(slot_screen, (Quad *)cursor_item);
      TextDrawer_DrawText(GetApp()->game->text, cursor_name, 66, 45, 10, 0);
    }
  }
  text_list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4);
  if (text_list->count >= AT(short, slot_screen, 28)) {
    text_entry = (Items *)((int)text_list->items + AT(short, slot_screen, 28) * 2);
  } else {
    text_pending_list = (ItemList **)AT(int, slot_screen, 52);
    text_entry = (*text_pending_list)->items;
  }
  text_item = text_entry->item;
  helpers = TextDrawer_WrapText(GetApp()->game->text, (char *)((int)slot_screen + 135 * text_item * 4 + 68), 157);
  for (i = 0; i < (int)helpers; i = (short)(i + 1)) {
    TextDrawer_ClearGreyedOut(GetApp()->game->text);
    line = (char *)((int)GetApp()->game->text + 55 * i * 2 + 20);
    TextDrawer_DrawText(GetApp()->game->text, line, 49, 11 * i + 190, 10, 0);
  }
  if (AT(short, slot_screen, 28) > 0) {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0xd0000, 0xd0000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0x1e0000, 0xff0000);
    app2 = GetApp();
    up_screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
    app3 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4),
                       (VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer) - 25) << 16,
                       (up_screen_height - 183) << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  }
  if (AT(short, *(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4), 4) + 1 >
      AT(short, slot_screen, 28)) {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0xd0000, 0xd0000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x200000, 0xf20000, 0x2d0000, 0xff0000);
    app4 = GetApp();
    down_screen_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
    app5 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4),
                       (VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer) - 25) << 16,
                       (down_screen_height - 152) << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  }
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x240000, 0x240000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0xdb0000, 0xda0000, 0xff0000, 0xfe0000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), (19 * AT(unsigned short, slot_screen, 60) * 2 + 65) << 16,
                     0x400000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  helpers2 = GET_HELPER();
  if (AT(unsigned short, slot_screen, 26) == 0) {
    app6 = helpers2->GetAppInstance();
  } else {
    app6 = helpers2->GetAppInstance();
  }
  TextDrawer_WrapText(app6->game->text, "    Use the Up / Down arrow keys to choose a plasmid & press LSK to replace.",
                      230);
  TextDrawer_DrawAllLines(GetApp()->game->text, 10, 10, 10, 0);
  app7 = GetApp();
  hint_y = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Replace (LSK)", 5, hint_y - 15, 10, 0);
  app8 = GetApp();
  back_y = VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer);
  app9 = GetApp();
  screen_width = VCALL(app9->game->renderer, RENDERER_GET_WIDTH)(app9->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Back (RSK)", screen_width - 65, back_y - 15, 10, 0);
}

void SlotScreen_RenderSlotPicker(SlotScreen *slot_screen) {
  int row;
  SlotTrack *track;
  int slot;
  short item;
  Pending *pending;
  short pending_item;
  Quad *icon;
  int bottom;
  BrewHelpers *helpers;
  int i;
  unsigned short selected_track;
  App *(*get_app)();
  TextDrawer *text_drawer;
  int get_app_address;
  char *warning;
  BrewHelpers *helpers2;
  int j;
  char *warning_line;
  App *app;
  int screen_height;
  App *app2;
  App *app3;
  int next_screen_height;
  App *app4;
  char *item_name;
  App *app5;
  int hint_y;
  App *app6;
  int back_y;
  App *app7;
  int screen_width;
  char *line;
  int unused_x;
  int unused_y;

  Sprite_SetSize((Quad *)*(int *)&*slot_screen, 0, 0, 0xb70000, 0x1e0000);
  Sprite_SetTextureRect((Quad *)*(int *)&*slot_screen, 0x10000, 0, 0xa60000, 0x1e0000);
  Sprite_SetPosition((Quad *)*(int *)&*slot_screen, 0x1c0000, 0xaa0000);
  Sprite_Render((Quad *)*(int *)&*slot_screen, 0);
  row = 0;
  do {
    Sprite_SetSize((Quad *)*(int *)&*slot_screen, 0, 0, 0xb70000, 0x190000);
    Sprite_SetTextureRect((Quad *)*(int *)&*slot_screen, 0x10000, 0x1f0000, 0xa60000, 0x3d0000);
    Sprite_SetPosition((Quad *)*(int *)&*slot_screen, 0x1c0000, (25 * row + 200) << 16);
    Sprite_Render((Quad *)*(int *)&*slot_screen, 0);
    row = (short)(row + 1);
  } while (row < 2);
  Sprite_SetSize((Quad *)*(int *)&*slot_screen, 0, 0, 0xb70000, 0x1e0000);
  Sprite_SetTextureRect((Quad *)*(int *)&*slot_screen, 0x10000, 0x3e0000, 0xa60000, 0x5c0000);
  Sprite_SetPosition((Quad *)*(int *)&*slot_screen, 0x1c0000, 0xf50000);
  Sprite_Render((Quad *)*(int *)&*slot_screen, 0);
  Sprite_SetSize((Quad *)*(int *)&*slot_screen, 0, 0, 0x700000, 0xe0000);
  Sprite_SetTextureRect((Quad *)*(int *)&*slot_screen, 0x7b0000, 0xf10000, 0xeb0000, 0xff0000);
  Sprite_SetPosition((Quad *)*(int *)&*slot_screen, 0x3c0000, 0x2b0000);
  Sprite_Render((Quad *)*(int *)&*slot_screen, 0);
  Sprite_SetSize((Quad *)*(int *)&*slot_screen, 0, 0, 0x7a0000, 0x290000);
  bottom = 0x1010000;
  Sprite_SetTextureRect((Quad *)*(int *)&*slot_screen, 0x10000, 0xd80000, 0x7b0000, 0x1010000);
  Sprite_SetPosition((Quad *)*(int *)&*slot_screen, 0x3c0000, 0x3e0000);
  Sprite_Render((Quad *)*(int *)&*slot_screen, 0);
  slot = 0;
  do {
    track = (SlotTrack *)*(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4);
    item = track->items[slot];
    if (item != -1) {
      pending = (Pending *)*(int *)AT(int, slot_screen, 52);
      pending_item = pending->items->item;
      if (pending_item != item) {
        icon = SlotScreen_GetItemIcon(slot_screen, item);
        Sprite_SetPosition(icon, (19 * slot * 2 + 65) << 16, 0x3f0000);
        Sprite_Render(icon, 0);
      } else {
        goto next_step;
      }
    } else {
    next_step:;
      if (track->slot_count <= slot) {
        Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x230000, 0x230000);
        bottom = 0x210000;
        Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0xde0000, 0x10000, 0xfe0000, 0x210000);
        Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), (19 * slot * 2 + 65) << 16, 0x3f0000);
        icon = (Quad *)AT(int, slot_screen, 4);
        Sprite_Render(icon, 0);
      }
    }
    slot = (short)(slot + 1);
  } while (slot < 3);
  if (AT(int, slot_screen, 20) != 0) {
    SlotScreen_RenderReplaceList(slot_screen, bottom, unused_x, unused_y);
    return;
  }
  helpers = NULL;
  if (*(unsigned short *)(AT(int, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4),
                             8) +
                          AT(short, slot_screen, 60) * 2) -
          65280 !=
      255) {
    helpers = TextDrawer_WrapText(
        GetApp()->game->text,
        (char *)((int)slot_screen +
                 135 *
                     *(short *)(AT(int,
                                   *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4),
                                   8) +
                                AT(short, slot_screen, 60) * 2) *
                     4 +
                 68),
        157);
  }
  for (i = 0; i < (int)helpers; i = (short)(i + 1)) {
    TextDrawer_ClearGreyedOut(GetApp()->game->text);
    line = (char *)((int)GetApp()->game->text + 55 * i * 2 + 20);
    TextDrawer_DrawText(GetApp()->game->text, line, 49, 11 * i + 190, 10, 0);
  }
  if (AT(int, slot_screen, 32) != 0) {
    selected_track = AT(short, slot_screen, 26);
    if (AT(unsigned char, slot_screen, 36) == 2) {
      get_app = GET_HELPER()->GetAppInstance;
      if (selected_track == 0) {
        text_drawer = get_app()->game->text;
        warning = "No plasmids to use in empty slot.";
      } else {
        text_drawer = get_app()->game->text;
        warning = "No tonics to use in empty slot.";
      }
    } else {
      get_app_address = (int)GET_HELPER()->GetAppInstance;
      if (selected_track == 0) {
        text_drawer = (TextDrawer *)AT(int, AT(int, ((Function)get_app_address)(), 32), 508);
        warning = "No plasmids to replace in existing slot.";
      } else {
        text_drawer = (TextDrawer *)AT(int, AT(int, ((Function)get_app_address)(), 32), 508);
        warning = "No tonics to replace in existing slot.";
      }
    }
    helpers2 = TextDrawer_WrapText(text_drawer, warning, 145);
    for (j = 0; j < (int)helpers2; j = (short)(j + 1)) {
      TextDrawer_ClearGreyedOut(GetApp()->game->text);
      warning_line = (char *)((int)GetApp()->game->text + 55 * j * 2 + 20);
      TextDrawer_DrawText(GetApp()->game->text, warning_line, 55, 11 * j + 11 * (int)helpers + 195, 10, 0);
    }
  }
  Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0, 0, 0x240000, 0x240000);
  Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0xdb0000, 0xda0000, 0xff0000, 0xfe0000);
  Sprite_SetPosition((Quad *)AT(int, slot_screen, 4), (19 * AT(unsigned short, slot_screen, 60) * 2 + 65) << 16,
                     0x400000);
  Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  if (AT(short, slot_screen, 60) > 0) {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0xe0000, 0xc0000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x10000, 0xf30000, 0xf0000, 0xff0000);
    app = GetApp();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    app2 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4),
                       (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) >> 1) - 80 << 16,
                       (screen_height >> 1) - 70 << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  }
  if (AT(short, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 2) - 1 >
      AT(short, slot_screen, 60)) {
    Sprite_SetSize((Quad *)AT(int, slot_screen, 4), 0x110000, 0xf20000, 0xe0000, 0xc0000);
    Sprite_SetTextureRect((Quad *)AT(int, slot_screen, 4), 0x300000, 0xf40000, 0x3d0000, 0xff0000);
    app3 = GetApp();
    next_screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
    app4 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, slot_screen, 4),
                       (VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) >> 1) + 65 << 16,
                       (next_screen_height >> 1) - 70 << 16);
    Sprite_Render((Quad *)AT(int, slot_screen, 4), 0);
  }
  item_name = SlotScreen_GetItemName(
      slot_screen,
      (Quad *)*(short *)(AT(int, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 8) +
                         AT(short, slot_screen, 60) * 2));
  TextDrawer_DrawText(GetApp()->game->text, item_name, 66, 45, 10, 0);
  TextDrawer_WrapText(GetApp()->game->text,
                      " Use the Left and Right arrow keys to choose a slot and press LSK to confirm.", 230);
  TextDrawer_DrawAllLines(GetApp()->game->text, 20, 15, 10, 0);
  app5 = GetApp();
  hint_y = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Select Slot (LSK)", 5, hint_y - 15, 10, 0);
  app6 = GetApp();
  back_y = VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer);
  app7 = GetApp();
  screen_width = VCALL(app7->game->renderer, RENDERER_GET_WIDTH)(app7->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Back (RSK)", screen_width - 65, back_y - 15, 10, 0);
}

void SlotScreen_Reset(SlotScreen *slot_screen) {
  AT(short, slot_screen, 26) = 0;
  AT(int, slot_screen, 16) = 0;
}

int SlotScreen_Update(SlotScreen *slot_screen, int unused_value) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  Inventory *picker;
  int current_index;
  unsigned char is_current_owned;
  unsigned int index;
  StateMachine *state_machine;
  RequestedState *requested_state;
  int owner;
  int exit_call;
  int exit_owner;
  int enter_owner;
  unsigned char help_flag;

  if (AT(int, slot_screen, 16) == 1) {
    SlotScreen_UpdateSlotPicker(slot_screen);
    return 1;
  }
  AT(int, slot_screen, 32) = 0;
  AT(int, slot_screen, 40) = 0;
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_UP) != 0) {
    if (AT(short, slot_screen, 26) > 0) {
      AT(short, slot_screen, 26)--;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_UP);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_DOWN) != 0) {
    if (AT(short, slot_screen, 26) < 3) {
      AT(short, slot_screen, 26)++;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_DOWN);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SOFT_LEFT) != 0) {
    AT(int, slot_screen, 16) = 1;
    AT(int, slot_screen, 56) = 0;
    AT(short, slot_screen, 60) = 0;
    AT(short, slot_screen, 62) = 0;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_RIGHT) == 0) {
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_CLEAR) == 0) {
      return 0;
    }
  }
  Level_ChangeState(GetApp()->game->level, 35, 5);
  picker = (Inventory *)AT(int, slot_screen, 12);
  if (picker->unknown_230 == 2) {
    current_index = picker->current_index;
    is_current_owned = AT(signed char, *(int *)((int)picker + current_index * 4 + 524), 86);
    if (is_current_owned == 0) {
      index = 0;
      do {
        if (AT(unsigned char, *(int *)((int)picker + index * 4 + 524), 86) == 0) {
          index = (index + 1) & 255;
          continue;
        }
        picker->index = (signed char)index;
        state_machine = (StateMachine *)AT(int, AT(int, slot_screen, 12), 448);
        requested_state = (RequestedState *)state_machine->states[6];
        if ((int)state_machine->current_state == (int)requested_state || requested_state == NULL) {
          break;
        }
        owner = (int)state_machine->owner;
        if (owner == 0) {
          break;
        }
        state_machine->previous_state = state_machine->current_state;
        if (state_machine->current_state != NULL) {
          exit_call = state_machine->current_state->exit;
          if (exit_call != 0) {
            exit_owner = (int)state_machine->owner;
            ((Function)exit_call)(exit_owner);
          }
        }
        state_machine->current_state = (LittleSister *)requested_state;
        if (requested_state->callback != NULL) {
          enter_owner = (int)state_machine->owner;
          requested_state->callback(enter_owner);
        }
        break;
      } while (index < 3);
    }
  }
  help_flag = GetApp()->game->level->values->dialog_rumble;
  Game_SetStateFlag(GetApp()->game, help_flag);
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  return 0;
}

int SlotScreen_UpdateReplaceList(SlotScreen *slot_screen) {
  App *app;
  App *app2;
  App *app3;
  ItemList *owned;
  Items *entry;
  short old_item;
  short slot;
  short new_item;
  unsigned short *slot_count_field;
  unsigned short *owned_count_field;
  Game *game;
  App *app4;
  ItemList *list;
  short cursor;
  App *app5;
  App *app6;
  int up_pressed;
  int key;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SOFT_RIGHT) == 0) {
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) == 0) {
      app3 = GetApp();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SOFT_LEFT) != 0) {
        if (*(unsigned short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) - 65280 != 255) {
          owned = (ItemList *)*(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4);
          if (owned->count + 1 == AT(short, slot_screen, 28)) {
            *(unsigned short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) = 65535;
          } else {
            entry = (Items *)((int)owned->items + AT(short, slot_screen, 28) * 2);
            old_item = entry->item;
            slot = AT(short, slot_screen, 60);
            new_item = *(
                short *)(AT(int, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 8) +
                         slot * 2);
            entry->item = new_item;
            SlotScreen_RemoveItemEffect(slot_screen, new_item, slot, owned);
            *(short *)(AT(int, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 8) +
                       AT(short, slot_screen, 60) * 2) = old_item;
            SlotScreen_ApplyItemEffect(slot_screen, old_item);
          }
        } else {
          *(short *)(AT(int, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 8) +
                     AT(short, slot_screen, 60) * 2) =
              *(short *)(AT(int, *(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4), 8) +
                         AT(short, slot_screen, 28) * 2);
          slot_count_field =
              (unsigned short *)(*(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4) + 4);
          *(short *)&*slot_count_field = *slot_count_field + 1;
          owned_count_field =
              (unsigned short *)(*(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4) + 4);
          *(short *)&*owned_count_field = *owned_count_field - 1;
          *(unsigned short *)(AT(int, *(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4), 8) +
                              AT(short, slot_screen, 28) * 2) = 65535;
          SlotScreen_ApplyItemEffect(
              slot_screen,
              *(short *)(AT(int, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 8) +
                         AT(short, slot_screen, 60) * 2));
          SlotScreen_CloseGap(slot_screen, AT(short, slot_screen, 26));
        }
        key = KEY_SOFT_LEFT;
        AT(int, slot_screen, 20) = 0;
        game = GetApp()->game;
      } else {
        app4 = GetApp();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_DOWN) != 0) {
          if (AT(int, slot_screen, 40) == 0) {
            AT(int, slot_screen, 40) = 1;
          }
          list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4);
          cursor = AT(short, slot_screen, 28);
          if (list->count <= cursor) {
            if (*(unsigned short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) != 65535) {
              if (list->count + 1 <= cursor) {
                goto handled_down;
              }
            } else {
              goto handled_down;
            }
          }
          AT(short, slot_screen, 28) = cursor + 1;
        handled_down:;
          key = KEY_DOWN;
          app5 = GetApp();
        } else {
          app6 = GetApp();
          up_pressed = VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_UP);
          if (up_pressed == 0) {
            return 0;
          }
          if (AT(int, slot_screen, 40) == 0) {
            AT(int, slot_screen, 40) = 1;
          }
          if (AT(short, slot_screen, 28) > 0) {
            AT(short, slot_screen, 28)--;
          }
          key = KEY_UP;
          app5 = GetApp();
        }
        game = app5->game;
      }
      goto release_key;
    }
  }
  key = KEY_CLEAR;
  AT(int, slot_screen, 20) = 0;
  *(unsigned short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) = 65535;
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  game = GetApp()->game;
release_key:;
  return Game_QueueKeyRelease(game, key);
}

int SlotScreen_UpdateSlotPicker(SlotScreen *slot_screen) {
  App *app;
  Inventory *inventory;
  short track_index;
  SlotTrack *track;
  short new_cursor;
  short *pending_slot;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  int clear_pressed;
  signed char warning_kind;

  if (AT(int, slot_screen, 20) != 0) {
    return SlotScreen_UpdateReplaceList(slot_screen);
  }
  AT(int, slot_screen, 40) = 0;
  if (AT(unsigned char, slot_screen, 37) != 0) {
    AT(unsigned char, slot_screen, 37) = (signed char)(AT(unsigned char, slot_screen, 37) - 1);
  }
  if (AT(unsigned char, slot_screen, 37) == 0) {
    AT(int, slot_screen, 32) = 0;
  }
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SOFT_LEFT) != 0) {
    *(unsigned short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) = 65535;
    inventory = (Inventory *)AT(int, slot_screen, 12);
    track_index = AT(short, slot_screen, 26);
    track = inventory->tracks[track_index];
    if (track->slot_count > AT(short, slot_screen, 60)) {
      new_cursor = AT(short, *(int *)(AT(int, slot_screen, 44) + track_index * 4), 4);
      if (new_cursor >= 0) {
        pending_slot = &track->items[AT(short, slot_screen, 60)];
        if (*(unsigned short *)&*pending_slot - 65280 != 255) {
          *(short *)AT(int, *(int *)AT(int, slot_screen, 52), 8) = *pending_slot;
          new_cursor =
              (short)(AT(unsigned short, *(int *)(AT(int, slot_screen, 44) + AT(short, slot_screen, 26) * 4), 4) + 1);
        }
        AT(short, slot_screen, 28) = new_cursor;
        AT(int, slot_screen, 20) = 1;
      } else {
        AT(int, slot_screen, 32) = 1;
        AT(unsigned char, slot_screen, 37) = 15;
        warning_kind = 1;
        if (inventory->tracks[track_index]->owned_count <= 0) {
          warning_kind = 2;
        }
        AT(signed char, slot_screen, 36) = warning_kind;
      }
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_RIGHT) != 0) {
    AT(int, slot_screen, 32) = 0;
    if (AT(short, *(int *)(AT(int, AT(int, slot_screen, 12), 440) + AT(short, slot_screen, 26) * 4), 2) - 1 >
        AT(short, slot_screen, 60)) {
      AT(short, slot_screen, 60)++;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_RIGHT);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_LEFT) != 0) {
    AT(int, slot_screen, 32) = 0;
    if (AT(short, slot_screen, 60) > 0) {
      AT(short, slot_screen, 60)--;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_LEFT);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SOFT_RIGHT) == 0) {
    app5 = GetApp();
    clear_pressed = VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_CLEAR);
    if (clear_pressed == 0) {
      return 0;
    }
  }
  AT(int, slot_screen, 16) = 0;
  Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
  return Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
}

Quad *SlotScreen_Destroy(SlotScreen *slot_screen, int free_memory) {
  int index;
  ItemList *spare_list;
  int track;
  ItemList *owned_list;
  int pending_track;
  ItemList *pending_list;
  Quad *sprite;
  Quad *doomed_sprite;

  index = 0;
  do {
    spare_list = (ItemList *)*(int *)(AT(int, slot_screen, 52) + index * 4);
    if (spare_list != NULL) {
      ItemList_Destroy(spare_list, 1);
      *(int *)(AT(int, slot_screen, 52) + index * 4) = 0;
    }
    index++;
  } while (index < 1);
  if (AT(int, slot_screen, 52) != 0) {
    operator_delete_array(AT(int, slot_screen, 52));
    AT(int, slot_screen, 52) = 0;
  }
  track = 0;
  do {
    owned_list = (ItemList *)*(int *)(AT(int, slot_screen, 44) + track * 4);
    if (owned_list != NULL) {
      ItemList_Destroy(owned_list, 1);
    }
    track = (short)(track + 1);
  } while (track < 4);
  operator_delete_array(AT(int, slot_screen, 44));
  pending_track = 0;
  do {
    pending_list = (ItemList *)*(int *)(AT(int, slot_screen, 48) + pending_track * 4);
    if (pending_list != NULL) {
      ItemList_Destroy(pending_list, 1);
    }
    pending_track = (short)(pending_track + 1);
  } while (pending_track < 4);
  operator_delete_array(AT(int, slot_screen, 48));
  if (AT(int, slot_screen, 64) != 0) {
    VCALL(AT(int, slot_screen, 64), 0)(AT(int, slot_screen, 64), 1);
    AT(int, slot_screen, 64) = 0;
  }
  if (*(int *)&*slot_screen != 0) {
    VCALL(*(int *)&*slot_screen, SCREEN_DESTROY)(*(int *)&*slot_screen, 1);
    *(int *)&*slot_screen = 0;
  }
  if (AT(int, slot_screen, 4) != 0) {
    VCALL(AT(int, slot_screen, 4), 0)(AT(int, slot_screen, 4), 1);
    AT(int, slot_screen, 4) = 0;
  }
  sprite = (Quad *)AT(int, slot_screen, 8);
  if (sprite != NULL) {
    doomed_sprite = sprite;
    sprite = (Quad *)VCALL(doomed_sprite, QUAD_DESTROY)(doomed_sprite, 1);
    AT(int, slot_screen, 8) = 0;
  }
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)slot_screen);
  }
  return sprite;
}

GeneSlots *GeneSlots_Create(GeneSlots *slots) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  int index;
  short first_limit;
  short second_limit;

  if (slots == NULL) {
    slots = (GeneSlots *)operator_new(128);
    if (slots == NULL) {
      slots = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    slots->methods = (int)GeneSlots_methods;
    slots->unknown_4 = 0;
    slots->unknown_6 = 0;
    slots->unknown_26 = 0;
    slots->unknown_28 = 0;
    slots->unknown_8 = 0;
    slots->unknown_a = 0;
    slots->lists = (Lists **)operator_new_array(16);
    *slots->lists = (Lists *)SlotList_Create(NULL, 3);
    slots->lists[1] = (Lists *)SlotList_Create(NULL, 3);
    slots->lists[2] = (Lists *)SlotList_Create(NULL, 3);
    slots->lists[3] = (Lists *)SlotList_Create(NULL, 3);
    helpers = GET_HELPER();
    if (GetApp()->game->level->has_eve_upgrade != 0) {
      first_limit = helpers->GetAppInstance()->game->level->values->max_eve_upgraded;
    } else {
      first_limit = helpers->GetAppInstance()->game->level->values->max_eve;
    }
    slots->first_limit = first_limit;
    helpers2 = GET_HELPER();
    if (GetApp()->game->level->has_health_upgrade != 0) {
      second_limit = helpers2->GetAppInstance()->game->level->values->max_health_upgraded;
    } else {
      second_limit = helpers2->GetAppInstance()->game->level->values->max_health;
    }
    slots->second_limit = second_limit;
    AT(short, slots->lists[1], 4) = 0;
    AT(short, slots->lists[1], 2) = 2;
    AT(short, slots->lists[2], 4) = 0;
    AT(short, slots->lists[2], 2) = 2;
    AT(short, *slots->lists, 4) = 0;
    AT(short, *slots->lists, 2) = 2;
    AT(short, slots->lists[3], 4) = 0;
    AT(short, slots->lists[3], 2) = 2;
    slots->unknown_12 = 0;
    slots->unknown_14 = 0;
    slots->unknown_16 = 0;
    slots->unknown_18 = 0;
    slots->unknown_1a = 0;
    slots->unknown_1c = 0;
    slots->unknown_1e = 0;
    slots->unknown_20 = 0;
    slots->unknown_22 = 0;
    slots->unknown_24 = 0;
    index = 0;
    do {
      *(int *)((int)slots + index * 4 + 88) = 0;
      index = (short)(index + 1);
    } while (index < 8);
    slots->unknown_3c = 0;
    slots->unknown_38 = 0;
    slots->unknown_34 = 0;
    slots->unknown_30 = 0;
    slots->none_id = 65535;
  }
  return slots;
}

Lists **GeneSlots_Destroy(GeneSlots *slots, int free_self) {
  int index;
  Lists *list;
  Lists **result;

  slots->methods = (int)GeneSlots_methods;
  index = 0;
  do {
    list = slots->lists[index];
    if (list != NULL) {
      if (list->unknown_8 != 0) {
        operator_delete_array(list->unknown_8);
        list->unknown_8 = 0;
      }
      operator_delete((int)list);
      slots->lists[index] = NULL;
    }
    index = (short)(index + 1);
  } while (index < 4);
  result = slots->lists;
  if (result != NULL) {
    result = (Lists **)operator_delete_array((int)result);
    slots->lists = NULL;
  }
  if (free_self != 0) {
    return (Lists **)operator_delete((int)slots);
  }
  return result;
}

Items *ItemList_Destroy(ItemList *list, int free_memory) {
  Items *items;

  items = list->items;
  if (items != NULL) {
    operator_delete_array((int)items);
    list->items = NULL;
    items = NULL;
  }
  if (free_memory != 0) {
    return (Items *)operator_delete((int)list);
  }
  return items;
}

void Slot_Clear(unsigned short *slot) {
  if (slot == NULL) {
    slot = (unsigned short *)operator_new(2);
  }
  if (slot != NULL) {
    *slot = 65535;
  }
}

SlotList *SlotList_Create(SlotList *list, int count) {
  if (list == NULL) {
    list = (SlotList *)operator_new(12);
    if (list == NULL) {
      list = NULL;
      return list;
    }
  }
  list->items = (TrackEntries *)Array_New(count, 2, 0, (int)Slot_Clear, 0);
  list->count = count;
  *(unsigned short *)&list->selected = 65535;
  return list;
}
