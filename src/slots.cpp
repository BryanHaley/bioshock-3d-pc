// The screens for choosing plasmids and tonics.

#include "bioshock.h"

int GeneBankScreen::AddItem(int track_index, int item) {
  unsigned short *count_field;
  ItemList *list;

  count_field = (unsigned short *)(*(int *)(AT(int, this, 44) + track_index * 4) + 4);
  *(short *)count_field = *count_field + 1;
  list = (ItemList *)*(int *)(AT(int, this, 44) + track_index * 4);
  *(short *)((int)list->items + list->count * 2) = item;
  return 1;
}

int GeneBankScreen::ApplyItemEffect(unsigned int item) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app;
  App *app2;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (item) {
  default:
    return 0;
  case 17:
    helpers2 = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->electrobolt;
    AT(unsigned char, helpers2, 86) = 1;
    break;
  case 18:
    helpers2 = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->incinerate;
    AT(unsigned char, helpers2, 86) = 1;
    break;
  case 19:
    helpers2 = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->telekinesis;
    AT(unsigned char, helpers2, 86) = 1;
    break;
  case 2:
    helpers->GetAppInstance()->game->level->player->inventory.has_eve_link = 1;
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    app2->game->level->player->wrench->UseAmmo(3);
    break;
  case 4:
    helpers->GetAppInstance()->game->level->player->inventory.has_focused_hacker = 1;
    break;
  case 22:
    helpers->GetAppInstance()->game->level->player->inventory.has_alarm_expert = 1;
    break;
  case 5:
    helpers->GetAppInstance()->game->level->player->inventory.has_shock_tonic = 1;
    break;
  case 6:
    helpers->GetAppInstance()->game->level->player->inventory.has_armored_shell = 1;
    break;
  case 7:
    helpers->GetAppInstance()->game->level->player->inventory.has_medical_expert = 1;
    break;
  case 8:
    helpers->GetAppInstance()->game->level->player->inventory.has_extra_nutrition = 1;
    break;
  case 9:
    helpers->GetAppInstance()->game->level->player->inventory.has_hackers_delight = 1;
    break;
  case 10:
    helpers->GetAppInstance()->game->level->player->inventory.has_speedy_hacker = 1;
    break;
  case 11:
    app = helpers->GetAppInstance();
    app->game->level->player->wrench->UseAmmo(11);
    break;
  case 12:
    helpers->GetAppInstance()->game->level->player->inventory.has_machine_buster = 1;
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
void GeneBankScreen::CloseGap(int track_index) {
  ItemList *list;
  Items *items;
  int index;
  Items *entry;

  list = (ItemList *)*(int *)(AT(int, this, 44) + track_index * 4);
  items = list->items;
  index = 0;
  do {
    if (*(unsigned short *)((int)items + index * 2) - 65280 == 255 && list->count >= index) {
      while (index < 5) {
        entry = (Items *)(AT(int, *(int *)(AT(int, this, 44) + track_index * 4), 8) + index * 2);
        index = (short)(index + 1);
        entry->item = entry->next_item;
      }
      return;
    }
    index = (short)(index + 1);
  } while (index < 6);
}

int GeneBankScreen::GetFirstSlotItem(int track_index) {
  ItemList *list;

  list = (ItemList *)*(int *)(AT(int, this, 44) + track_index * 4);
  if (*(unsigned short *)list->items - 65280 != 255) {
    return list->items->item;
  }
  return -1;
}

Sprite *GeneBankScreen::GetItemIcon(unsigned int item) {
  BrewHelpers *helpers;
  Level *level;
  App *app;
  int image_id;

  helpers = (BrewHelpers *)GET_HELPER();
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
  return level->GetIconSprite(image_id, 35);
}

char *GeneBankScreen::GetItemName(Quad *item) {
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
int GeneBankScreen::RemoveItemEffect(unsigned int item, int slot, ItemList *list) {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app;
  App *app2;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (item) {
  default:
    return 0;
  case 17:
    helpers2 = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->electrobolt;
    AT(unsigned char, helpers2, 86) = 0;
    break;
  case 18:
    helpers2 = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->incinerate;
    AT(unsigned char, helpers2, 86) = 0;
    break;
  case 19:
    helpers2 = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->telekinesis;
    AT(unsigned char, helpers2, 86) = 0;
    break;
  case 2:
    helpers->GetAppInstance()->game->level->player->inventory.has_eve_link = 0;
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    app2->game->level->player->wrench->IsReady(3);
    break;
  case 4:
    helpers->GetAppInstance()->game->level->player->inventory.has_focused_hacker = 0;
    break;
  case 22:
    helpers->GetAppInstance()->game->level->player->inventory.has_alarm_expert = 0;
    break;
  case 5:
    helpers->GetAppInstance()->game->level->player->inventory.has_shock_tonic = 0;
    break;
  case 6:
    helpers->GetAppInstance()->game->level->player->inventory.has_armored_shell = 0;
    break;
  case 7:
    helpers->GetAppInstance()->game->level->player->inventory.has_medical_expert = 0;
    break;
  case 8:
    helpers->GetAppInstance()->game->level->player->inventory.has_extra_nutrition = 0;
    break;
  case 9:
    helpers->GetAppInstance()->game->level->player->inventory.has_hackers_delight = 0;
    break;
  case 10:
    helpers->GetAppInstance()->game->level->player->inventory.has_speedy_hacker = 0;
    break;
  case 11:
    app = helpers->GetAppInstance();
    app->game->level->player->wrench->IsReady(11);
    break;
  case 12:
    helpers->GetAppInstance()->game->level->player->inventory.has_machine_buster = 0;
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
int GeneBankScreen::Render(int unused_value) {
  char description[300];
  unsigned char *frame_counter;
  int is_replacing;
  signed char is_browsing;
  int page;
  int shift;
  char *header_y;
  int piece;
  int text_index;
  GeneBankScreen *text_block;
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
  Sprite *icon;

  frame_counter = &GetApp()->game->level->frame;
  *frame_counter = (signed char)(*frame_counter + 1);
  VCALL(AT(int, this, 64), 8)(AT(int, this, 64));
  is_replacing = AT(int, this, 20);
  is_browsing = is_replacing == 0;
  page = is_replacing;
  if (is_replacing == 0) {
    page = AT(int, this, 16);
    is_browsing = page == 0;
  }
  shift = 0;
  if (!is_browsing) {
    shift = 40;
  }
  ((Quad *)AT(int, this, 8))->SetSize(0, 0, 0x1c0000, 0x420000);
  ((Quad *)AT(int, this, 8))->SetTextureRect(0x940000, 0xb50000, 0xad0000, 0x1000000);
  header_y = (char *)((shift + 64) << 16);
  Sprite_SetPosition((Quad *)AT(int, this, 8), 0x1b0000, (int)header_y);
  ((Quad *)AT(int, this, 8))->SpriteRender(0);
  piece = 0;
  do {
    ((Quad *)AT(int, this, 8))->SetSize(0, 0, 0x230000, 0x420000);
    ((Quad *)AT(int, this, 8))->SetTextureRect(0xb20000, 0xb50000, 0xcb0000, 0x1000000);
    Sprite_SetPosition((Quad *)AT(int, this, 8), (35 * piece + 55) << 16, (int)header_y);
    ((Quad *)AT(int, this, 8))->SpriteRender(0);
    piece = (short)(piece + 1);
  } while (piece < 4);
  ((Quad *)AT(int, this, 8))->SetSize(0, 0, 0x1c0000, 0x420000);
  ((Quad *)AT(int, this, 8))->SetTextureRect(0xcc0000, 0xb50000, 0xe50000, 0x1000000);
  Sprite_SetPosition((Quad *)AT(int, this, 8), 0xb90000, (int)header_y);
  ((Quad *)AT(int, this, 8))->SpriteRender(0);
  text_index = AT(int, this, 20);
  if (text_index == 0) {
    if (AT(short, this, 26) == 0) {
      text_index = 13;
    } else if (AT(short, this, 26) == 1) {
      text_index = 14;
    } else if (AT(short, this, 26) == 2) {
      text_index = 16;
    } else if (AT(short, this, 26) == 3) {
      text_index = 15;
    }
    text_block = (GeneBankScreen *)((int)this + 135 * text_index * 4);
    index = 0;
    length = 0;
    for (; (unsigned int)STRLEN(((char *)((int)text_block + 68))) > index; index++) {
      letter = *(signed char *)&((char *)((int)text_block + 68))[index];
      *(signed char *)&description[length] = letter;
      length = (short)(length + 1);
    }
    for (; length < 300; length = (short)(length + 1)) {
      description[length] = 0;
    }
    helpers = GetApp()->game->text->WrapText(description, 180);
    for (i = 0; i < (int)helpers; i = (short)(i + 1)) {
      line = (char *)((int)GetApp()->game->text + 55 * i * 2 + 20);
      GetApp()->game->text->DrawText(line, 37, shift + i * 12 + 73, 10, 0);
    }
  }
  if (AT(int, this, 16) == 1) {
    RenderSlotPicker();
    return 1;
  }
  track_row = 0;
  do {
    ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0xaa0000, 0x260000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x560000, 0x620000, 0x1000000, 0x880000);
    Sprite_SetPosition((Quad *)AT(int, this, 4), 0x240000, (19 * track_row * 2 + 128) << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
    track_row = (short)(track_row + 1);
  } while (track_row < 4);
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x290000, 0x190000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0, 0x5d0000, 0x290000, 0x760000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), 0x290000, 0x880000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x290000, 0x190000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0, 0x760000, 0x290000, 0x8f0000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), 0x290000, 0xae0000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x290000, 0x190000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0, 0x8f0000, 0x290000, 0xa80000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), 0x290000, 0xd30000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x290000, 0x190000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0, 0xa80000, 0x290000, 0xc10000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), 0x290000, 0xfa0000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0xa10000, 0x240000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0x580000, 0x890000, 0xf90000, 0xad0000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), 0x270000,
                     (37 * AT(unsigned short, this, 26) + AT(unsigned short, this, 26) + 130) << 16);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x290000, 0x190000);
  highlight_offset = 25 * AT(unsigned short, this, 26);
  ((Quad *)AT(int, this, 4))
      ->SetTextureRect(0x2a0000, (highlight_offset + 93) << 16, 0x530000, (highlight_offset + 118) << 16);
  Sprite_SetPosition((Quad *)AT(int, this, 4), 0x290000,
                     (39 * AT(unsigned short, this, 26) + 136 - AT(unsigned short, this, 26)) * 0x10000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  track_index = 0;
  do {
    for (j = 0; (track = (SlotTrack *)*(int *)(AT(int, AT(int, this, 12), 440) + track_index * 4))->slot_count > j;
         j = (short)(j + 1)) {
      item = track->items[j];
      if (item != -1) {
        icon = GetItemIcon(item);
        Sprite_SetPosition(icon, (39 * j + 89) << 16, (34 * track_index + track_index * 4 + 130) << 16);
        icon->SpriteRender(0);
      }
    }
    track_index = (short)(track_index + 1);
  } while (track_index < 4);
  empty_track = 0;
  do {
    for (k = AT(short, *(int *)(AT(int, AT(int, this, 12), 440) + empty_track * 4), 2); k < 3; k = (short)(k + 1)) {
      ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x210000, 0x210000);
      ((Quad *)AT(int, this, 4))->SetTextureRect(0xde0000, 0x220000, 0xff0000, 0x430000);
      Sprite_SetPosition((Quad *)AT(int, this, 4), (39 * k + 89) << 16,
                         (34 * empty_track + empty_track * 4 + 130) << 16);
      ((Quad *)AT(int, this, 4))->SpriteRender(0);
    }
    empty_track = (short)(empty_track + 1);
  } while (empty_track < 4);
  if (AT(short, this, 26) > 0) {
    ((Quad *)AT(int, this, 4))->SetSize(0x110000, 0xf20000, 0xd0000, 0xd0000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0xff0000);
    app = GetApp();
    up_screen_height = app->game->renderer->GetHeight();
    app2 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, this, 4), (app2->game->renderer->GetWidth() - 30) << 16,
                       (up_screen_height >> 1) - 10 << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
    if (AT(short, this, 26) >= 3) {
      goto draw_help;
    }
  }
  ((Quad *)AT(int, this, 4))->SetSize(0x110000, 0xf20000, 0xd0000, 0xd0000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0xff0000);
  app3 = GetApp();
  down_screen_height = app3->game->renderer->GetHeight();
  app4 = GetApp();
  Sprite_SetPosition((Quad *)AT(int, this, 4), (app4->game->renderer->GetWidth() - 30) << 16,
                     (down_screen_height >> 1) + 110 << 16);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
draw_help:;
  GetApp()->game->text->WrapText("  Use the Up and Down arrow keys to choose a track and press LSK to confirm.", 230);
  GetApp()->game->text->DrawAllLines(15, 35, 10, 0);
  app5 = GetApp();
  hint_y = app5->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Select Track (LSK)", 5, hint_y - 15, 10, 0);
  app6 = GetApp();
  back_y = app6->game->renderer->GetHeight();
  app7 = GetApp();
  screen_width = app7->game->renderer->GetWidth();
  GetApp()->game->text->DrawText("Back (RSK)", screen_width - 65, back_y - 15, 10, 0);
  return 0;
}

void GeneBankScreen::RenderReplaceList(int unused_bottom, int unused_x, int unused_y) {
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
  Sprite *icon;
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
    ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x560000, 0xd0000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x580000, 0xb60000, 0xa40000, 0xc20000);
    row_offset = 13 * (entry - column * 3);
    Sprite_SetPosition((Quad *)AT(int, this, 4), (11 * column * 8 + 34) << 16, (row_offset + 118) << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
    list = (ItemList *)*(int *)(AT(int, this, 44) + AT(short, this, 26) * 4);
    if (list->count >= entry) {
      entry_item = *(short *)((int)list->items + entry * 2);
      if (entry_item != -1) {
        item_name = GetItemName((Quad *)entry_item);
        app = GetApp();
        app->game->text->DrawText(item_name, 77 * column + 52, row_offset + 119, 10, 0);
      }
    } else if (list->count + 1 == entry && *(short *)AT(int, *(int *)AT(int, this, 52), 8) != -1) {
      item_name = GetItemName((Quad *)*(short *)AT(int, *(int *)AT(int, this, 52), 8));
      app = GetApp();
      app->game->text->DrawText(item_name, 77 * column + 52, row_offset + 119, 10, 0);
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
  if (AT(short, this, 28) % 3 == 0) {
    if (AT(unsigned short, this, 28) != 0) {
      cursor_column = 1;
    }
  }
  if (cursor_column > 1) {
    cursor_column = 1;
  }
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x560000, 0xc0000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0x3f0000, 0xf40000, 0x8b0000, 0x1000000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), (11 * cursor_column * 8 + 34) << 16,
                     (13 * (AT(unsigned short, this, 28) - cursor_column * 3) + 118) << 16);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  cursor_list = (ItemList *)*(int *)(AT(int, this, 44) + AT(short, this, 26) * 4);
  if (cursor_list->count >= AT(short, this, 28)) {
    cursor_entry = (Items *)((int)cursor_list->items + AT(short, this, 28) * 2);
  } else {
    pending_list = (ItemList **)AT(int, this, 52);
    cursor_entry = (*pending_list)->items;
  }
  cursor_item = cursor_entry->item;
  if (cursor_item != -1) {
    has_moved = AT(int, this, 40);
    if (has_moved != 0) {
      icon = GetItemIcon(cursor_item);
      Sprite_SetPosition(icon, (19 * AT(unsigned short, this, 60) * 2 + 65) << 16, 0x400000);
      icon->SpriteRender(0);
      cursor_name = GetItemName((Quad *)cursor_item);
      GetApp()->game->text->DrawText(cursor_name, 66, 45, 10, 0);
    }
  }
  text_list = (ItemList *)*(int *)(AT(int, this, 44) + AT(short, this, 26) * 4);
  if (text_list->count >= AT(short, this, 28)) {
    text_entry = (Items *)((int)text_list->items + AT(short, this, 28) * 2);
  } else {
    text_pending_list = (ItemList **)AT(int, this, 52);
    text_entry = (*text_pending_list)->items;
  }
  text_item = text_entry->item;
  helpers = GetApp()->game->text->WrapText((char *)((int)this + 135 * text_item * 4 + 68), 157);
  for (i = 0; i < (int)helpers; i = (short)(i + 1)) {
    GetApp()->game->text->ClearGreyedOut();
    line = (char *)((int)GetApp()->game->text + 55 * i * 2 + 20);
    GetApp()->game->text->DrawText(line, 49, 11 * i + 190, 10, 0);
  }
  if (AT(short, this, 28) > 0) {
    ((Quad *)AT(int, this, 4))->SetSize(0x110000, 0xf20000, 0xd0000, 0xd0000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0xff0000);
    app2 = GetApp();
    up_screen_height = app2->game->renderer->GetHeight();
    app3 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, this, 4), (app3->game->renderer->GetWidth() - 25) << 16,
                       (up_screen_height - 183) << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
  }
  if (AT(short, *(int *)(AT(int, this, 44) + AT(short, this, 26) * 4), 4) + 1 > AT(short, this, 28)) {
    ((Quad *)AT(int, this, 4))->SetSize(0x110000, 0xf20000, 0xd0000, 0xd0000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0xff0000);
    app4 = GetApp();
    down_screen_height = app4->game->renderer->GetHeight();
    app5 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, this, 4), (app5->game->renderer->GetWidth() - 25) << 16,
                       (down_screen_height - 152) << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
  }
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x240000, 0x240000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0xdb0000, 0xda0000, 0xff0000, 0xfe0000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), (19 * AT(unsigned short, this, 60) * 2 + 65) << 16, 0x400000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (AT(unsigned short, this, 26) == 0) {
    app6 = helpers2->GetAppInstance();
  } else {
    app6 = helpers2->GetAppInstance();
  }
  app6->game->text->WrapText("    Use the Up / Down arrow keys to choose a plasmid & press LSK to replace.", 230);
  GetApp()->game->text->DrawAllLines(10, 10, 10, 0);
  app7 = GetApp();
  hint_y = app7->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Replace (LSK)", 5, hint_y - 15, 10, 0);
  app8 = GetApp();
  back_y = app8->game->renderer->GetHeight();
  app9 = GetApp();
  screen_width = app9->game->renderer->GetWidth();
  GetApp()->game->text->DrawText("Back (RSK)", screen_width - 65, back_y - 15, 10, 0);
}

void GeneBankScreen::RenderSlotPicker() {
  int row;
  SlotTrack *track;
  int slot;
  short item;
  Pending *pending;
  short pending_item;
  Sprite *icon;
  int bottom;
  BrewHelpers *helpers;
  int i;
  unsigned short selected_track;
  App *(*get_app)(...);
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

  ((Quad *)*(int *)this)->SetSize(0, 0, 0xb70000, 0x1e0000);
  ((Quad *)*(int *)this)->SetTextureRect(0x10000, 0, 0xa60000, 0x1e0000);
  Sprite_SetPosition((Quad *)*(int *)this, 0x1c0000, 0xaa0000);
  ((Quad *)*(int *)this)->SpriteRender(0);
  row = 0;
  do {
    ((Quad *)*(int *)this)->SetSize(0, 0, 0xb70000, 0x190000);
    ((Quad *)*(int *)this)->SetTextureRect(0x10000, 0x1f0000, 0xa60000, 0x3d0000);
    Sprite_SetPosition((Quad *)*(int *)this, 0x1c0000, (25 * row + 200) << 16);
    ((Quad *)*(int *)this)->SpriteRender(0);
    row = (short)(row + 1);
  } while (row < 2);
  ((Quad *)*(int *)this)->SetSize(0, 0, 0xb70000, 0x1e0000);
  ((Quad *)*(int *)this)->SetTextureRect(0x10000, 0x3e0000, 0xa60000, 0x5c0000);
  Sprite_SetPosition((Quad *)*(int *)this, 0x1c0000, 0xf50000);
  ((Quad *)*(int *)this)->SpriteRender(0);
  ((Quad *)*(int *)this)->SetSize(0, 0, 0x700000, 0xe0000);
  ((Quad *)*(int *)this)->SetTextureRect(0x7b0000, 0xf10000, 0xeb0000, 0xff0000);
  Sprite_SetPosition((Quad *)*(int *)this, 0x3c0000, 0x2b0000);
  ((Quad *)*(int *)this)->SpriteRender(0);
  ((Quad *)*(int *)this)->SetSize(0, 0, 0x7a0000, 0x290000);
  bottom = 0x1010000;
  ((Quad *)*(int *)this)->SetTextureRect(0x10000, 0xd80000, 0x7b0000, 0x1010000);
  Sprite_SetPosition((Quad *)*(int *)this, 0x3c0000, 0x3e0000);
  ((Quad *)*(int *)this)->SpriteRender(0);
  slot = 0;
  do {
    track = (SlotTrack *)*(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4);
    item = track->items[slot];
    if (item != -1) {
      pending = (Pending *)*(int *)AT(int, this, 52);
      pending_item = pending->items->item;
      if (pending_item != item) {
        icon = GetItemIcon(item);
        Sprite_SetPosition(icon, (19 * slot * 2 + 65) << 16, 0x3f0000);
        icon->SpriteRender(0);
      } else {
        goto next_step;
      }
    } else {
    next_step:;
      if (track->slot_count <= slot) {
        ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x230000, 0x230000);
        bottom = 0x210000;
        ((Quad *)AT(int, this, 4))->SetTextureRect(0xde0000, 0x10000, 0xfe0000, 0x210000);
        Sprite_SetPosition((Quad *)AT(int, this, 4), (19 * slot * 2 + 65) << 16, 0x3f0000);
        icon = (Sprite *)(Quad *)AT(int, this, 4);
        icon->SpriteRender(0);
      }
    }
    slot = (short)(slot + 1);
  } while (slot < 3);
  if (AT(int, this, 20) != 0) {
    RenderReplaceList(bottom, unused_x, unused_y);
    return;
  }
  helpers = NULL;
  if (*(unsigned short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) +
                          AT(short, this, 60) * 2) -
          65280 !=
      255) {
    helpers = GetApp()->game->text->WrapText(
        (char *)((int)this +
                 135 *
                     *(short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) +
                                AT(short, this, 60) * 2) *
                     4 +
                 68),
        157);
  }
  for (i = 0; i < (int)helpers; i = (short)(i + 1)) {
    GetApp()->game->text->ClearGreyedOut();
    line = (char *)((int)GetApp()->game->text + 55 * i * 2 + 20);
    GetApp()->game->text->DrawText(line, 49, 11 * i + 190, 10, 0);
  }
  if (AT(int, this, 32) != 0) {
    selected_track = AT(short, this, 26);
    if (AT(unsigned char, this, 36) == 2) {
      get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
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
    helpers2 = text_drawer->WrapText(warning, 145);
    for (j = 0; j < (int)helpers2; j = (short)(j + 1)) {
      GetApp()->game->text->ClearGreyedOut();
      warning_line = (char *)((int)GetApp()->game->text + 55 * j * 2 + 20);
      GetApp()->game->text->DrawText(warning_line, 55, 11 * j + 11 * (int)helpers + 195, 10, 0);
    }
  }
  ((Quad *)AT(int, this, 4))->SetSize(0, 0, 0x240000, 0x240000);
  ((Quad *)AT(int, this, 4))->SetTextureRect(0xdb0000, 0xda0000, 0xff0000, 0xfe0000);
  Sprite_SetPosition((Quad *)AT(int, this, 4), (19 * AT(unsigned short, this, 60) * 2 + 65) << 16, 0x400000);
  ((Quad *)AT(int, this, 4))->SpriteRender(0);
  if (AT(short, this, 60) > 0) {
    ((Quad *)AT(int, this, 4))->SetSize(0x110000, 0xf20000, 0xe0000, 0xc0000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x10000, 0xf30000, 0xf0000, 0xff0000);
    app = GetApp();
    screen_height = app->game->renderer->GetHeight();
    app2 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, this, 4), (app2->game->renderer->GetWidth() >> 1) - 80 << 16,
                       (screen_height >> 1) - 70 << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
  }
  if (AT(short, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 2) - 1 > AT(short, this, 60)) {
    ((Quad *)AT(int, this, 4))->SetSize(0x110000, 0xf20000, 0xe0000, 0xc0000);
    ((Quad *)AT(int, this, 4))->SetTextureRect(0x300000, 0xf40000, 0x3d0000, 0xff0000);
    app3 = GetApp();
    next_screen_height = app3->game->renderer->GetHeight();
    app4 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, this, 4), (app4->game->renderer->GetWidth() >> 1) + 65 << 16,
                       (next_screen_height >> 1) - 70 << 16);
    ((Quad *)AT(int, this, 4))->SpriteRender(0);
  }
  item_name =
      GetItemName((Quad *)*(short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) +
                                     AT(short, this, 60) * 2));
  GetApp()->game->text->DrawText(item_name, 66, 45, 10, 0);
  GetApp()->game->text->WrapText(" Use the Left and Right arrow keys to choose a slot and press LSK to confirm.", 230);
  GetApp()->game->text->DrawAllLines(20, 15, 10, 0);
  app5 = GetApp();
  hint_y = app5->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Select Slot (LSK)", 5, hint_y - 15, 10, 0);
  app6 = GetApp();
  back_y = app6->game->renderer->GetHeight();
  app7 = GetApp();
  screen_width = app7->game->renderer->GetWidth();
  GetApp()->game->text->DrawText("Back (RSK)", screen_width - 65, back_y - 15, 10, 0);
}

void GeneBankScreen::Reset() {
  AT(short, this, 26) = 0;
  AT(int, this, 16) = 0;
}

int GeneBankScreen::Update(int unused_value) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  Player *picker;
  int current_index;
  unsigned char is_current_owned;
  unsigned int index;
  PlayerStateMachine *state_machine;
  RequestedState *requested_state;
  int owner;
  int exit_call;
  int exit_owner;
  int enter_owner;
  unsigned char help_flag;

  if (AT(int, this, 16) == 1) {
    UpdateSlotPicker();
    return 1;
  }
  AT(int, this, 32) = 0;
  AT(int, this, 40) = 0;
  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_UP) != 0) {
    if (AT(short, this, 26) > 0) {
      AT(short, this, 26)--;
    }
    GetApp()->game->QueueKeyRelease(KEY_UP);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (AT(short, this, 26) < 3) {
      AT(short, this, 26)++;
    }
    GetApp()->game->QueueKeyRelease(KEY_DOWN);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0) {
    AT(int, this, 16) = 1;
    AT(int, this, 56) = 0;
    AT(short, this, 60) = 0;
    AT(short, this, 62) = 0;
    GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SOFT_RIGHT) == 0) {
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_CLEAR) == 0) {
      return 0;
    }
  }
  GetApp()->game->level->ChangeState(35, 5);
  picker = (Player *)(Inventory *)AT(int, this, 12);
  if (picker->active_hand == 2) {
    current_index = picker->plasmid_index;
    is_current_owned = AT(signed char, *(int *)((int)picker + current_index * 4 + 524), 86);
    if (is_current_owned == 0) {
      index = 0;
      do {
        if (AT(unsigned char, *(int *)((int)picker + index * 4 + 524), 86) == 0) {
          index = (index + 1) & 255;
          continue;
        }
        picker->pending_index = (signed char)index;
        state_machine = (PlayerStateMachine *)AT(int, AT(int, this, 12), 448);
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
          exit_call = *(int *)&state_machine->current_state->name[8];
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
  GetApp()->game->SetStateFlag(help_flag);
  GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  return 0;
}

int GeneBankScreen::UpdateReplaceList() {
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
  if (app->game->input->IsKeyDown(KEY_SOFT_RIGHT) == 0) {
    app2 = GetApp();
    if (app2->game->input->IsKeyDown(KEY_CLEAR) == 0) {
      app3 = GetApp();
      if (app3->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0) {
        if (*(unsigned short *)AT(int, *(int *)AT(int, this, 52), 8) - 65280 != 255) {
          owned = (ItemList *)*(int *)(AT(int, this, 44) + AT(short, this, 26) * 4);
          if (owned->count + 1 == AT(short, this, 28)) {
            *(unsigned short *)AT(int, *(int *)AT(int, this, 52), 8) = 65535;
          } else {
            entry = (Items *)((int)owned->items + AT(short, this, 28) * 2);
            old_item = entry->item;
            slot = AT(short, this, 60);
            new_item =
                *(short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) + slot * 2);
            entry->item = new_item;
            RemoveItemEffect(new_item, slot, owned);
            *(short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) +
                       AT(short, this, 60) * 2) = old_item;
            ApplyItemEffect(old_item);
          }
        } else {
          *(short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) +
                     AT(short, this, 60) * 2) =
              *(short *)(AT(int, *(int *)(AT(int, this, 44) + AT(short, this, 26) * 4), 8) + AT(short, this, 28) * 2);
          slot_count_field =
              (unsigned short *)(*(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4) + 4);
          *(short *)slot_count_field = *slot_count_field + 1;
          owned_count_field = (unsigned short *)(*(int *)(AT(int, this, 44) + AT(short, this, 26) * 4) + 4);
          *(short *)owned_count_field = *owned_count_field - 1;
          *(unsigned short *)(AT(int, *(int *)(AT(int, this, 44) + AT(short, this, 26) * 4), 8) +
                              AT(short, this, 28) * 2) = 65535;
          ApplyItemEffect(*(short *)(AT(int, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 8) +
                                     AT(short, this, 60) * 2));
          CloseGap(AT(short, this, 26));
        }
        key = KEY_SOFT_LEFT;
        AT(int, this, 20) = 0;
        game = GetApp()->game;
      } else {
        app4 = GetApp();
        if (app4->game->input->IsKeyDown(KEY_DOWN) != 0) {
          if (AT(int, this, 40) == 0) {
            AT(int, this, 40) = 1;
          }
          list = (ItemList *)*(int *)(AT(int, this, 44) + AT(short, this, 26) * 4);
          cursor = AT(short, this, 28);
          if (list->count <= cursor) {
            if (*(unsigned short *)AT(int, *(int *)AT(int, this, 52), 8) != 65535) {
              if (list->count + 1 <= cursor) {
                goto handled_down;
              }
            } else {
              goto handled_down;
            }
          }
          AT(short, this, 28) = cursor + 1;
        handled_down:;
          key = KEY_DOWN;
          app5 = GetApp();
        } else {
          app6 = GetApp();
          up_pressed = app6->game->input->IsKeyDown(KEY_UP);
          if (up_pressed == 0) {
            return 0;
          }
          if (AT(int, this, 40) == 0) {
            AT(int, this, 40) = 1;
          }
          if (AT(short, this, 28) > 0) {
            AT(short, this, 28)--;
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
  AT(int, this, 20) = 0;
  *(unsigned short *)AT(int, *(int *)AT(int, this, 52), 8) = 65535;
  GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  game = GetApp()->game;
release_key:;
  return game->QueueKeyRelease(key);
}

int GeneBankScreen::UpdateSlotPicker() {
  App *app;
  Player *inventory;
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

  if (AT(int, this, 20) != 0) {
    return UpdateReplaceList();
  }
  AT(int, this, 40) = 0;
  if (AT(unsigned char, this, 37) != 0) {
    AT(unsigned char, this, 37) = (signed char)(AT(unsigned char, this, 37) - 1);
  }
  if (AT(unsigned char, this, 37) == 0) {
    AT(int, this, 32) = 0;
  }
  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0) {
    *(unsigned short *)AT(int, *(int *)AT(int, this, 52), 8) = 65535;
    inventory = (Player *)(Inventory *)AT(int, this, 12);
    track_index = AT(short, this, 26);
    track = (SlotTrack *)inventory->inventory.tonic_list[track_index];
    if (track->slot_count > AT(short, this, 60)) {
      new_cursor = AT(short, *(int *)(AT(int, this, 44) + track_index * 4), 4);
      if (new_cursor >= 0) {
        pending_slot = &track->items[AT(short, this, 60)];
        if (*(unsigned short *)pending_slot - 65280 != 255) {
          *(short *)AT(int, *(int *)AT(int, this, 52), 8) = *pending_slot;
          new_cursor = (short)(AT(unsigned short, *(int *)(AT(int, this, 44) + AT(short, this, 26) * 4), 4) + 1);
        }
        AT(short, this, 28) = new_cursor;
        AT(int, this, 20) = 1;
      } else {
        AT(int, this, 32) = 1;
        AT(unsigned char, this, 37) = 15;
        warning_kind = 1;
        if (((SlotTrack *)inventory->inventory.tonic_list[track_index])->owned_count <= 0) {
          warning_kind = 2;
        }
        AT(signed char, this, 36) = warning_kind;
      }
    }
    GetApp()->game->QueueKeyRelease(KEY_SOFT_LEFT);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_RIGHT) != 0) {
    AT(int, this, 32) = 0;
    if (AT(short, *(int *)(AT(int, AT(int, this, 12), 440) + AT(short, this, 26) * 4), 2) - 1 > AT(short, this, 60)) {
      AT(short, this, 60)++;
    }
    GetApp()->game->QueueKeyRelease(KEY_RIGHT);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_LEFT) != 0) {
    AT(int, this, 32) = 0;
    if (AT(short, this, 60) > 0) {
      AT(short, this, 60)--;
    }
    GetApp()->game->QueueKeyRelease(KEY_LEFT);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SOFT_RIGHT) == 0) {
    app5 = GetApp();
    clear_pressed = app5->game->input->IsKeyDown(KEY_CLEAR);
    if (clear_pressed == 0) {
      return 0;
    }
  }
  AT(int, this, 16) = 0;
  GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
  return GetApp()->game->QueueKeyRelease(KEY_CLEAR);
}

void GeneBankScreen::Destroy(int free_memory) {
  int index;
  ItemList *spare_list;
  int track;
  ItemList *owned_list;
  int pending_track;
  ItemList *pending_list;
  Sprite *sprite;
  Sprite *doomed_sprite;

  index = 0;
  do {
    spare_list = (ItemList *)*(int *)(AT(int, this, 52) + index * 4);
    if (spare_list != NULL) {
      ItemList_Destroy(spare_list, 1);
      *(int *)(AT(int, this, 52) + index * 4) = 0;
    }
    index++;
  } while (index < 1);
  if (AT(int, this, 52) != 0) {
    operator delete[]((void *)AT(int, this, 52));
    AT(int, this, 52) = 0;
  }
  track = 0;
  do {
    owned_list = (ItemList *)*(int *)(AT(int, this, 44) + track * 4);
    if (owned_list != NULL) {
      ItemList_Destroy(owned_list, 1);
    }
    track = (short)(track + 1);
  } while (track < 4);
  operator delete[]((void *)AT(int, this, 44));
  pending_track = 0;
  do {
    pending_list = (ItemList *)*(int *)(AT(int, this, 48) + pending_track * 4);
    if (pending_list != NULL) {
      ItemList_Destroy(pending_list, 1);
    }
    pending_track = (short)(pending_track + 1);
  } while (pending_track < 4);
  operator delete[]((void *)AT(int, this, 48));
  if (AT(int, this, 64) != 0) {
    VCALL(AT(int, this, 64), 0)(AT(int, this, 64), 1);
    AT(int, this, 64) = 0;
  }
  if (*(int *)this != 0) {
    VCALL(*(int *)this, SCREEN_DESTROY)(*(int *)this, 1);
    *(int *)this = 0;
  }
  if (AT(int, this, 4) != 0) {
    VCALL(AT(int, this, 4), 0)(AT(int, this, 4), 1);
    AT(int, this, 4) = 0;
  }
  sprite = (Sprite *)(Quad *)AT(int, this, 8);
  if (sprite != NULL) {
    doomed_sprite = sprite;
    delete doomed_sprite;
    AT(int, this, 8) = 0;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

GeneSlots::GeneSlots() {
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  int index;
  short first_limit;
  short second_limit;

  dollars = 0;
  adam = 0;
  wallet = 0;
  previous_adam = 0;
  eve_hypo_count = 0;
  medkit_count = 0;
  tonic_list = (TonicList **)(Lists **)operator new[](16);
  *tonic_list = (TonicList *)new SlotList(3);
  tonic_list[1] = (TonicList *)new SlotList(3);
  tonic_list[2] = (TonicList *)new SlotList(3);
  tonic_list[3] = (TonicList *)new SlotList(3);
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    first_limit = helpers->GetAppInstance()->game->level->values->max_eve_upgraded;
  } else {
    first_limit = helpers->GetAppInstance()->game->level->values->max_eve;
  }
  eve = first_limit;
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    second_limit = helpers2->GetAppInstance()->game->level->values->max_health_upgraded;
  } else {
    second_limit = helpers2->GetAppInstance()->game->level->values->max_health;
  }
  health = second_limit;
  AT(short, tonic_list[1], 4) = 0;
  AT(short, tonic_list[1], 2) = 2;
  AT(short, tonic_list[2], 4) = 0;
  AT(short, tonic_list[2], 2) = 2;
  AT(short, *tonic_list, 4) = 0;
  AT(short, *tonic_list, 2) = 2;
  AT(short, tonic_list[3], 4) = 0;
  AT(short, tonic_list[3], 2) = 2;
  pistol_ammo = 0;
  pistol_special_ammo = 0;
  pistol_piercing_ammo = 0;
  shotgun_ammo = 0;
  shotgun_second_ammo = 0;
  shotgun_third_ammo = 0;
  machine_gun_ammo = 0;
  machine_gun_piercing_rounds = 0;
  machine_gun_antipersonnel_rounds = 0;
  grenade_ammo = 0;
  index = 0;
  do {
    *(int *)((int)this + index * 4 + 88) = 0;
    index = (short)(index + 1);
  } while (index < 8);
  has_armored_shell = 0;
  has_medical_expert = 0;
  has_extra_nutrition = 0;
  has_eve_link = 0;
  *(unsigned short *)&item_type = 65535;
}

GeneSlots::~GeneSlots() {
  int index;
  Lists *list;
  Lists **result;

  index = 0;
  do {
    list = (Lists *)tonic_list[index];
    if (list != NULL) {
      if (list->unknown_8 != 0) {
        operator delete[]((void *)list->unknown_8);
        list->unknown_8 = 0;
      }
      operator delete((void *)(int)list);
      tonic_list[index] = NULL;
    }
    index = (short)(index + 1);
  } while (index < 4);
  result = (Lists **)tonic_list;
  if (result != NULL) {
    operator delete[]((void *)(int)result);
    tonic_list = NULL;
  }
}

void ItemList_Destroy(ItemList *list, int free_memory) {
  Items *items;

  items = list->items;
  if (items != NULL) {
    operator delete[]((void *)(int)items);
    list->items = NULL;
    items = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)list);
    return;
  }
  return;
}

void Slot_Clear(unsigned short *slot) {
  if (slot == NULL) {
    slot = (unsigned short *)operator new(2);
  }
  if (slot != NULL) {
    *slot = 65535;
  }
}

SlotList::SlotList(int count) {
  items = (TrackEntries *)Array_New(count, 2, 0, (int)Slot_Clear, 0);
  this->count = count;
  *(unsigned short *)&selected = 65535;
}
