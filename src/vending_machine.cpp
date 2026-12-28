// Vending machines, health stations and gene banks.

#include "bioshock.h"

Shop::Shop() {
  int file_name;
  int name_parts[3];
  GameEngine *engine;
  Sprite *background;
  int old_name;
  Sprite *loot_sprite;
  int old_name2;
  Sprite *money_sprite;
  int old_name3;

  engine = GetApp()->engine;
  unknown_20 = engine->renderer->GetWidth();
  unknown_22 = engine->renderer->GetHeight();
  background = new Sprite(engine);
  this->background = background;
  String_CreateFromText2((String *)&file_name, "vending_machine.png", NULL);
  VCALL(background, 12)(background, &file_name, 1);
  old_name = file_name;
  FREE(old_name);
  *name_parts = *(unsigned short *)&unknown_22 * 0x10000;
  this->background->SetSize(0, 0, *(unsigned short *)&unknown_20 * 0x10000, *name_parts);
  *name_parts = 0xe10000;
  this->background->SetTextureRect(0, 0, 0x1000000, *name_parts);
  Sprite_SetPosition(this->background, 0, 0);
  this->background->is_blended = 1;
  loot_sprite = new Sprite(engine);
  panel_sprite = loot_sprite;
  String_CreateFromText2((String *)&file_name, "hack_vm_hp_loot.png", NULL);
  VCALL(loot_sprite, QUAD_LOAD_TEXTURE)(loot_sprite, &file_name, 1);
  old_name2 = file_name;
  FREE(old_name2);
  money_sprite = (Sprite *)(int *)new Sprite(engine);
  arrow_sprite = money_sprite;
  file_name = 0;
  name_parts[1] = (int)"dollers_adams_gb.png";
  name_parts[2] = 0;
  *name_parts = (int)"dollers_adams_gb.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(money_sprite, QUAD_LOAD_TEXTURE)(money_sprite, &file_name, 1);
  old_name3 = file_name;
  FREE(old_name3);
  *name_parts = 0x220000;
  arrow_sprite->SetSize(0, 0, 0x370000, *name_parts);
  panel_sprite->is_blended = 1;
  panel_sprite->blend_mode = 1;
  player = (PlayerView26 *)(Player *)GetApp()->game->FindEntityByName("player");
}

int Shop::BuyWeaponUpgrade() {
  unsigned int item_type;
  int is_available;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  HelpText *messages;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  int message_id;

  item_type = machine->GetItemType((Quad *)selected_index);
  is_available = *(int *)((int)upgrade_store + item_type * 4 + 4);
  if (is_available == 0) {
    return 0;
  }
  *(int *)((int)GetApp()->game->level->player + item_type * 4 + 408) = 1;
  switch (item_type) {
  default:
    break;
  case 0:
    app12 = GetApp();
    app12->game->level->player->shotgun->ApplyUpgrade(0);
    app11 = GetApp();
  shotgun_message:;
    messages = app11->game->level->tutorial;
    message_id = 24;
    messages->Show(30, message_id);
    break;
  case 1:
    app10 = GetApp();
    app10->game->level->player->shotgun->ApplyUpgrade(1);
    app11 = GetApp();
    goto shotgun_message;
  case 2:
    app9 = GetApp();
    app9->game->level->player->pistol->ApplyUpgrade(2);
    app2 = GetApp();
  pistol_message:;
    messages = app2->game->level->tutorial;
    message_id = 22;
    messages->Show(30, message_id);
    break;
  case 7:
    app = GetApp();
    app->game->level->player->pistol->ApplyUpgrade(7);
    app2 = GetApp();
    goto pistol_message;
  case 3:
    app8 = GetApp();
    app8->game->level->player->machine_gun->ApplyUpgrade(3);
    app7 = GetApp();
  machine_gun_message:;
    messages = app7->game->level->tutorial;
    message_id = 23;
    messages->Show(30, message_id);
    break;
  case 4:
    app6 = GetApp();
    app6->game->level->player->machine_gun->ApplyUpgrade(4);
    app7 = GetApp();
    goto machine_gun_message;
  case 5:
    app5 = GetApp();
    app5->game->level->player->grenade_launcher->ApplyUpgrade(5);
    app4 = GetApp();
  grenade_message:;
    messages = app4->game->level->tutorial;
    message_id = 25;
    messages->Show(30, message_id);
    break;
  case 6:
    app3 = GetApp();
    app3->game->level->player->grenade_launcher->ApplyUpgrade(6);
    app4 = GetApp();
    goto grenade_message;
  }
  ((Player *)player)->inventory.item_type = item_type;
  machine->ShowDisabledModel();
  return 1;
}

// Greys out shop items the player already owns or has maxed out.
void Shop_DisableOwnedItems(char *shop, Entity *machine, int unused_value, Shop *unused_pointer) {
  int owner;
  Entity *window;
  Quad *i;
  short item;
  int j;
  Entity *list_window;
  ItemList **owned;
  int shop_owner;
  int extra_owner;

  for (i = NULL; AT(short, (window = (VendingMachine *)AT(int, owner = *(int *)shop, 28)), 484) > (int)i;
       i = (Quad *)(short)((int)i + 1)) {
    item = AT(short *, window, 428)[(int)i];
    switch (item) {
    default:
      break;
    case 13:
      if (AT(unsigned short, AT(int, AT(int, AT(int, owner, 52), 440), 4), 2) != 3) {
        break;
      }
    next_step:;
      window->RemoveItem(i);
      break;
    case 14:
      if (AT(unsigned short, AT(int, AT(int, AT(int, owner, 52), 440), 12), 2) != 3) {
        break;
      }
      goto next_step;
    case 15:
      if (AT(unsigned short, AT(int, AT(int, AT(int, owner, 52), 440), 8), 2) != 3) {
        break;
      }
      goto next_step;
    case 16:
      if (AT(unsigned short, *(int *)AT(int, AT(int, owner, 52), 440), 2) != 3) {
        break;
      }
      goto next_step;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 21:
    case 22:
      for (j = 0;
           AT(short, *(int *)(AT(int, AT(int, *(int *)shop, 52), 440) + (int)SlotScreen_GetItemTrack(shop, item) * 4),
              2) > j;
           j = (short)(j + 1)) {
        if (*(short *)(AT(int,
                          *(int *)(AT(int, AT(int, *(int *)shop, 52), 440) +
                                   (int)SlotScreen_GetItemTrack(shop, item) * 4),
                          8) +
                       j * 2) == item) {
          list_window = (VendingMachine *)AT(int, *(int *)shop, 28);
          list_window->RemoveItem(i);
        }
        owned = (ItemList **)AT(int, GetApp()->game->level->slot_screen, 44);
        if (*(short *)((int)owned[(int)SlotScreen_GetItemTrack(shop, item)]->items + j * 2) == item) {
          shop_owner = *(int *)shop;
          ((VendingMachine *)AT(int, shop_owner, 28))->RemoveItem(i);
        }
      }
      break;
    case 0:
      if (GetApp()->game->level->has_health_upgrade != 0) {
        extra_owner = *(int *)shop;
        ((VendingMachine *)AT(int, extra_owner, 28))->RemoveItem(i);
      }
    case 1:
      if (GetApp()->game->level->has_eve_upgrade != 0) {
        window = (VendingMachine *)AT(int, *(int *)shop, 28);
        goto next_step;
      }
    case 17:
    case 18:
    case 19:
    case 20:
      break;
    }
  }
}

int Shop::Draw(int unused_value) {
  Sprite *panel_sprite;
  Sprite *arrow_sprite;
  unsigned int item_type;
  Level *level;
  App *app;
  int icon;
  App *app2;
  int screen_width;
  App *app3;
  int scaled_margin;
  short visible_rows;
  int i;
  BrewHelpers *helpers;
  App *app4;
  int scaled_icon_y;
  char *icon_y;
  App *app5;
  int engine_width;
  App *app6;
  int scaled_other_icon_y;
  App *app7;
  int scaled_icon_x;
  App *app8;
  int cursor_height;
  int scaled_cursor_y;
  unsigned short cursor_row;
  App *app9;
  int scaled_cursor_x;
  App *app10;
  int scaled_arrow_y;
  App *app11;
  int scaled_arrow_x;
  int line;
  unsigned short down_timer;
  unsigned short up_timer;
  BrewHelpers *helpers2;
  App *app12;
  int scaled_hack_y;
  int line_y;
  App *app13;
  int hack_width;
  int scaled_hack_x;
  int line_x;
  char *line_text;
  App *app14;
  App *app15;
  int scaled_text_y;
  App *app16;
  int text_width;
  int scaled_text_x;
  App *app17;
  int row_height;
  int scaled_row_y;
  App *app18;
  int scaled_row_x;

  ShowItemText(selected_index);
  if (background == NULL) {
    return 0;
  }
  panel_sprite = this->panel_sprite;
  if (panel_sprite == NULL) {
    return 0;
  }
  arrow_sprite = this->arrow_sprite;
  if (arrow_sprite == NULL) {
    return 0;
  }
  item_type = machine->GetItemType((Quad *)selected_index);
  if (mode == 2) {
    switch (item_type) {
    default:
      goto draw_shop;
    case 0:
      icon = 4;
      level = GetApp()->game->level;
    set_icon:;
      item_icon = level->GetIconSprite(icon, 35);
      goto draw_shop;
    case 1:
      icon = 35;
      level = GetApp()->game->level;
      goto set_icon;
    case 2:
      icon = 36;
      level = GetApp()->game->level;
      goto set_icon;
    case 3:
      icon = 30;
      level = GetApp()->game->level;
      goto set_icon;
    case 4:
      icon = 41;
      level = GetApp()->game->level;
      goto set_icon;
    case 5:
      icon = 34;
      level = GetApp()->game->level;
      goto set_icon;
    case 6:
      icon = 31;
      level = GetApp()->game->level;
      goto set_icon;
    case 7:
      icon = 37;
      level = GetApp()->game->level;
      goto set_icon;
    case 8:
      icon = 38;
      level = GetApp()->game->level;
      goto set_icon;
    case 9:
      icon = 39;
      level = GetApp()->game->level;
      goto set_icon;
    case 10:
      icon = 40;
      level = GetApp()->game->level;
      goto set_icon;
    case 11:
      icon = 32;
      level = GetApp()->game->level;
      goto set_icon;
    case 12:
      icon = 33;
      level = GetApp()->game->level;
      goto set_icon;
    case 13:
      icon = 42;
      level = GetApp()->game->level;
      goto set_icon;
    case 14:
      icon = 43;
      level = GetApp()->game->level;
      goto set_icon;
    case 15:
      icon = 22;
      level = GetApp()->game->level;
      goto set_icon;
    case 16:
      icon = 44;
      level = GetApp()->game->level;
      goto set_icon;
    case 17:
      app = GetApp();
    icon_for_slot_unlock:;
      level = app->game->level;
      icon = 26;
      goto set_icon;
    case 18:
      icon = 27;
      level = GetApp()->game->level;
      goto set_icon;
    case 19:
      icon = 28;
      level = GetApp()->game->level;
      goto set_icon;
    case 20:
      app = GetApp();
      goto icon_for_slot_unlock;
    case 21:
      app = GetApp();
      goto icon_for_slot_unlock;
    case 22:
      level = GetApp()->game->level;
      icon = 49;
      goto set_icon;
    }
  }
draw_shop:;
  background->SpriteRender(0);
  app2 = GetApp();
  screen_width = app2->game->renderer->GetWidth();
  app3 = GetApp();
  scaled_margin = 70 * app3->game->engine->renderer->GetWidth();
  this->panel_sprite->SetSize(
      0, 0, (screen_width - ((int)(scaled_margin + ((unsigned int)(scaled_margin >> 31) >> 24)) >> 8)) * 0x10000,
      0x150000);
  visible_rows = AT(short, machine, 484);
  if (visible_rows > 4) {
    visible_rows = 4;
  }
  for (i = 0; i < visible_rows; i = (short)(i + 1)) {
    this->panel_sprite->SetTextureRect(0x20000, 0x9a0000, 0xe20000, 0xb00000);
    this->panel_sprite->SetSize(0, 0, 0xd20000, 0x160000);
    app17 = GetApp();
    row_height = app17->game->engine->renderer->GetHeight();
    scaled_row_y = row_height * 128 - row_height;
    app18 = GetApp();
    scaled_row_x = app18->game->engine->renderer->GetWidth() * 5;
    Sprite_SetPosition(this->panel_sprite,
                       ((int)(scaled_row_x + ((unsigned int)(scaled_row_x >> 31) >> 24)) >> 8) * 0x10000,
                       ((int)(scaled_row_y + ((unsigned int)(scaled_row_y >> 31) >> 24)) >> 8) + i * 32 + 1 << 16);
    this->panel_sprite->SpriteRender(0);
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (mode == 1) {
    app4 = helpers->GetAppInstance();
    scaled_icon_y = 14 * app4->game->engine->renderer->GetHeight();
    icon_y = (char *)(((int)(scaled_icon_y + ((unsigned int)(scaled_icon_y >> 31) >> 24)) >> 8) * 0x10000);
    app5 = GetApp();
    engine_width = app5->game->engine->renderer->GetWidth();
  draw_icon_and_rows:;
    scaled_icon_x = engine_width * 17;
    Sprite_SetPosition(item_icon, ((int)(scaled_icon_x + ((unsigned int)(scaled_icon_x >> 31) >> 24)) >> 8) * 0x10000,
                       (int)icon_y);
    this->panel_sprite->SetTextureRect(0x20000, 0x810000, 0xe20000, 0x980000);
    this->panel_sprite->SetSize(0, 0, 0xd20000, 0x160000);
    app8 = GetApp();
    cursor_height = app8->game->engine->renderer->GetHeight();
    scaled_cursor_y = cursor_height * 128 - cursor_height;
    cursor_row = this->cursor_row;
    app9 = GetApp();
    scaled_cursor_x = app9->game->engine->renderer->GetWidth() * 5;
    Sprite_SetPosition(
        this->panel_sprite, ((int)(scaled_cursor_x + ((unsigned int)(scaled_cursor_x >> 31) >> 24)) >> 8) * 0x10000,
        ((int)(scaled_cursor_y + ((unsigned int)(scaled_cursor_y >> 31) >> 24)) >> 8) + cursor_row * 32 + 1 << 16);
    this->panel_sprite->SpriteRender(0);
    item_icon->SpriteRender(0);
    this->arrow_sprite->SetTextureRect(0xdb0000, 0xb50000, 0xff0000, 0xd80000);
    this->arrow_sprite->SetSize(0, 0, 0x240000, 0x240000);
    app10 = GetApp();
    scaled_arrow_y = 14 * app10->game->engine->renderer->GetHeight();
    app11 = GetApp();
    scaled_arrow_x = app11->game->engine->renderer->GetWidth() * 17;
    Sprite_SetPosition(this->arrow_sprite,
                       ((int)(scaled_arrow_x + ((unsigned int)(scaled_arrow_x >> 31) >> 24)) >> 8) * 0x10000,
                       ((int)(scaled_arrow_y + ((unsigned int)(scaled_arrow_y >> 31) >> 24)) >> 8) * 0x10000);
    this->arrow_sprite->SpriteRender(0);
    DrawItemList();
    description_lines = 6;
    line = 0;
    while (unknown_274b + description_lines > line) {
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (mode == 1) {
        app12 = helpers2->GetAppInstance();
        scaled_hack_y = 56 * app12->game->engine->renderer->GetHeight();
        line_y = 11 * line + ((int)(scaled_hack_y + ((unsigned int)(scaled_hack_y >> 31) >> 24)) >> 8);
        app13 = GetApp();
        hack_width = app13->game->engine->renderer->GetWidth();
        scaled_hack_x = hack_width * 16 - hack_width;
        line_x = (int)(scaled_hack_x + ((unsigned int)(scaled_hack_x >> 31) >> 24)) >> 8;
        line_text = (char *)((int)GetApp()->game->text + 55 * line * 2 + 20);
        app14 = GetApp();
        app14->game->text->DrawText(line_text, line_x, line_y, 10, 0);
        line = (signed char)(line + 1);
        continue;
      }
      app15 = helpers2->GetAppInstance();
      scaled_text_y = 56 * app15->game->engine->renderer->GetHeight();
      line_y = 11 * line + ((int)(scaled_text_y + ((unsigned int)(scaled_text_y >> 31) >> 24)) >> 8);
      app16 = GetApp();
      text_width = app16->game->engine->renderer->GetWidth();
      scaled_text_x = text_width * 16 - text_width;
      line_x = (int)(scaled_text_x + ((unsigned int)(scaled_text_x >> 31) >> 24)) >> 8;
      line_text = (char *)((int)GetApp()->game->text + 55 * line * 2 + 20);
      app14 = GetApp();
      app14->game->text->DrawText(line_text, line_x, line_y, 10, 0);
      line = (signed char)(line + 1);
    }
    if (mode == 0) {
      supply_store->Draw(description_lines);
    } else if (mode == 2) {
      Shop_DrawPurchaseFrame((char *)gene_store, description_lines);
    } else if (mode == 1) {
      upgrade_store->Draw(description_lines);
    }
    if (*(unsigned short *)&scroll_down_timer != 0) {
      down_timer = scroll_down_timer;
      scroll_down_timer = down_timer - 1;
    }
    if (*(unsigned short *)&scroll_up_timer != 0) {
      up_timer = scroll_up_timer;
      scroll_up_timer = up_timer - 1;
    }
    return 1;
  }
  app6 = helpers->GetAppInstance();
  scaled_other_icon_y = 14 * app6->game->engine->renderer->GetHeight();
  icon_y = (char *)(((int)(scaled_other_icon_y + ((unsigned int)(scaled_other_icon_y >> 31) >> 24)) >> 8) * 0x10000);
  app7 = GetApp();
  engine_width = app7->game->engine->renderer->GetWidth();
  goto draw_icon_and_rows;
}

void Shop::DrawItemList() {
  char price_text[8];
  short visible_rows;
  int i;
  int item_type;
  VendingMachine *item;
  App *app;
  int scaled_name_y;
  int name_y;
  App *app2;
  int scaled_name_x;
  App *app3;
  int scaled_unowned_y;
  int unowned_y;
  App *app4;
  int scaled_unowned_x;
  ItemInfo *item_info;
  int price;
  App *app5;
  int scaled_price_y;
  int price_y;
  App *app6;
  int scaled_price_x;
  int price_x;
  App *app7;
  int scaled_sold_y;
  int sold_y;
  App *app8;
  int scaled_sold_x;
  ItemInfo *sold_info;
  int sold_price;
  App *app9;
  int scaled_sold_price_y;
  int sold_price_y;
  App *app10;
  int scaled_sold_price_x;
  int sold_price_x;

  visible_rows = AT(short, machine, 484);
  if (visible_rows > 4) {
    visible_rows = 4;
  }
  for (i = 0; i < visible_rows; i = (short)(i + 1)) {
    item_type = machine->GetItemType((Quad *)(short)(*(unsigned short *)&first_visible_item + i));
    if (mode == 0) {
      if (item_type == 6) {
        if (((Player *)player)->inventory.eve_hypo_count >= 7) {
          item = (VendingMachine *)(AT(ProductList, machine, 404).items +
                                    (short)(*(unsigned short *)&first_visible_item + i) * 4);
          AT(Quad *, item, 0) = NULL;
        }
      } else if (item_type == 5 && ((Player *)player)->inventory.medkit_count >= 7) {
        item = (VendingMachine *)(AT(ProductList, machine, 404).items +
                                  (short)(*(unsigned short *)&first_visible_item + i) * 4);
        AT(Quad *, item, 0) = NULL;
      }
    }
    if (machine->GetItemVisible((Quad *)(short)(*(unsigned short *)&first_visible_item + i)) != NULL) {
      if (mode == 1) {
        if (*(int *)((int)upgrade_store + item_type * 4 + 4) == 0) {
          GetApp()->game->text->SetGreyedOut();
        }
        app = GetApp();
        scaled_name_y = 132 * app->game->engine->renderer->GetHeight();
        name_y = ((int)(scaled_name_y + ((unsigned int)(scaled_name_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app2 = GetApp();
        scaled_name_x = 30 * app2->game->engine->renderer->GetWidth();
        GetApp()->game->text->DrawText((char *)((int)this + 187 * item_type * 8 + 10564),
                                       (int)(scaled_name_x + ((unsigned int)(scaled_name_x >> 31) >> 24)) >> 8, name_y,
                                       10, 0);
        if (*(int *)((int)upgrade_store + item_type * 4 + 4) == 0) {
          GetApp()->game->text->ClearGreyedOut();
        }
      } else {
        app3 = GetApp();
        scaled_unowned_y = 132 * app3->game->engine->renderer->GetHeight();
        unowned_y = ((int)(scaled_unowned_y + ((unsigned int)(scaled_unowned_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app4 = GetApp();
        scaled_unowned_x = 30 * app4->game->engine->renderer->GetWidth();
        GetApp()->game->text->DrawText((char *)((int)this + 187 * item_type * 8 + 10564),
                                       (int)(scaled_unowned_x + ((unsigned int)(scaled_unowned_x >> 31) >> 24)) >> 8,
                                       unowned_y, 10, 0);
      }
      item_info = (ItemInfo *)((int)this + 187 * item_type * 8);
      if (AT(unsigned char, machine, 674) == 2) {
        price = item_info->price_2;
      } else {
        price = item_info->price;
      }
      SPRINTF(price_text, "%d", price);
      if (price != -1) {
        app5 = GetApp();
        scaled_price_y = 132 * app5->game->engine->renderer->GetHeight();
        price_y = ((int)(scaled_price_y + ((unsigned int)(scaled_price_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app6 = GetApp();
        scaled_price_x = 55 * app6->game->engine->renderer->GetWidth();
        price_x = ((int)(scaled_price_x + ((unsigned int)(scaled_price_x >> 31) >> 24)) >> 8) + 130;
        GetApp()->game->text->DrawText(price_text, price_x, price_y, 10, 0);
      }
    } else {
      GetApp()->game->text->SetGreyedOut();
      app7 = GetApp();
      scaled_sold_y = 132 * app7->game->engine->renderer->GetHeight();
      sold_y = ((int)(scaled_sold_y + ((unsigned int)(scaled_sold_y >> 31) >> 24)) >> 8) + i * 32 + 1;
      app8 = GetApp();
      scaled_sold_x = 30 * app8->game->engine->renderer->GetWidth();
      sold_info = (ItemInfo *)((int)this + 187 * item_type * 8);
      GetApp()->game->text->DrawText(sold_info->unknown_2944,
                                     (int)(scaled_sold_x + ((unsigned int)(scaled_sold_x >> 31) >> 24)) >> 8, sold_y,
                                     10, 0);
      if (AT(unsigned char, machine, 674) == 2) {
        sold_price = sold_info->price_2;
      } else {
        sold_price = sold_info->price;
      }
      SPRINTF(price_text, "%d", sold_price);
      if (sold_price != -1) {
        app9 = GetApp();
        scaled_sold_price_y = 132 * app9->game->engine->renderer->GetHeight();
        sold_price_y =
            ((int)(scaled_sold_price_y + ((unsigned int)(scaled_sold_price_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app10 = GetApp();
        scaled_sold_price_x = 55 * app10->game->engine->renderer->GetWidth();
        sold_price_x = ((int)(scaled_sold_price_x + ((unsigned int)(scaled_sold_price_x >> 31) >> 24)) >> 8) + 130;
        GetApp()->game->text->DrawText(price_text, sold_price_x, sold_price_y, 10, 0);
        GetApp()->game->text->ClearGreyedOut();
      }
    }
  }
}

void Shop_DrawPurchaseFrame(char *shop_page, int unused) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int number_pointer;
    int number;
    char digits[100];
    int number_text;
    char label[20];
  } together;
  auto &number_pointer = together.number_pointer;
  auto &number = together.number;
  auto &digits = together.digits;
  auto &number_text = together.number_text;
  auto &label = together.label;
#else
  char label[20];
  int number_text;
  char digits[100];
  int number;
  int number_pointer;
#endif
  App *app;
  int screen_width;
  App *app2;
  int screen_height;
  App *app3;
  int arrow_y_scaled;
  App *app4;
  int arrow_x_scaled;
  int text_y;
  short adam;
  RayHit *format_function;
  App *app5;
  int digit_y;
  App *app6;
  int digit_x;
  int digit;
  App *app7;
  int up_y;
  App *app8;
  App *app9;
  int down_y;
  App *app10;
  int number_chars;

  app = GetApp();
  screen_width = app->game->engine->renderer->GetWidth();
  app2 = GetApp();
  screen_height = app2->game->engine->renderer->GetHeight();
  ((Quad *)AT(int, *(int *)shop_page, 24))->SetSize(0, 0, 0x460000, 0x1a0000);
  ((Quad *)AT(int, *(int *)shop_page, 24))->SetTextureRect(0x390000, 0, 0x7f0000, 0x1a0000);
  AT(int, AT(int, *(int *)shop_page, 24), 184) = 1;
  app3 = GetApp();
  arrow_y_scaled = 20 * app3->game->engine->renderer->GetHeight();
  app4 = GetApp();
  arrow_x_scaled = 165 * app4->game->engine->renderer->GetWidth();
  Sprite_SetPosition((Quad *)AT(int, *(int *)shop_page, 24),
                     ((int)(arrow_x_scaled + ((unsigned int)(arrow_x_scaled >> 31) >> 24)) >> 8) * 0x10000,
                     ((int)(arrow_y_scaled + ((unsigned int)(arrow_y_scaled >> 31) >> 24)) >> 8) * 0x10000);
  ((Quad *)AT(int, *(int *)shop_page, 24))->SpriteRender(0);
  text_y = screen_height - 15;
  GetApp()->game->text->DrawText("Buy (OK)", 0, text_y, 10, 1);
  GetApp()->game->text->DrawText("Close (RSK)", screen_width - 68, text_y, 10, 0);
  SPRINTF(label, "You Have : ");
  GetApp()->game->text->DrawText(label, 126, 32, 10, 1);
  adam = AT(short, AT(int, *(int *)shop_page, 52), 326);
  if (adam < 10) {
    SPRINTF(&number_text, "000%d", adam);
  } else if (adam < 100) {
    SPRINTF(&number_text, "00%d", adam);
  } else {
    format_function = (RayHit *)GET_HELPER()->sprintf;
    if (adam < 1000) {
      ((Function)format_function)(&number_text, "0%d", adam);
    } else {
      ((Function)format_function)(&number_text, "%d", adam);
    }
  }
  number_pointer = (int)&number_text;
  String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
  STRCPY(digits, ((String *)&number)->GetText());
  digit = 0;
  do {
    app5 = GetApp();
    digit_y = 28 * app5->game->engine->renderer->GetHeight();
    app6 = GetApp();
    digit_x = 185 * app6->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawTextShadowed(digits[digit],
                                           ((int)(digit_x + ((unsigned int)(digit_x >> 31) >> 24)) >> 8) + digit * 12,
                                           (int)(digit_y + ((unsigned int)(digit_y >> 31) >> 24)) >> 8, 17, NULL);
    digit = (short)(digit + 1);
  } while (digit < 4);
  if (AT(short, *(int *)shop_page, 10056) > 0) {
    ((Quad *)AT(int, *(int *)shop_page, 24))->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0xff0000);
    ((Quad *)AT(int, *(int *)shop_page, 24))->SetSize(0, 0, 0xd0000, 0xd0000);
    app7 = GetApp();
    up_y = 130 * app7->game->engine->renderer->GetHeight();
    app8 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, *(int *)shop_page, 24), (app8->game->renderer->GetWidth() - 20) << 16,
                       ((int)(up_y + ((unsigned int)(up_y >> 31) >> 24)) >> 8) + 1 << 16);
    AT(int, AT(int, *(int *)shop_page, 24), 184) = 1;
    ((Quad *)AT(int, *(int *)shop_page, 24))->SpriteRender(0);
  }
  if (AT(short, AT(int, *(int *)shop_page, 28), 484) - 1 > AT(short, *(int *)shop_page, 10056)) {
    ((Quad *)AT(int, *(int *)shop_page, 24))->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0xff0000);
    ((Quad *)AT(int, *(int *)shop_page, 24))->SetSize(0, 0, 0xd0000, 0xd0000);
    app9 = GetApp();
    down_y = 132 * app9->game->engine->renderer->GetHeight();
    app10 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, *(int *)shop_page, 24), (app10->game->renderer->GetWidth() - 20) << 16,
                       ((int)(down_y + ((unsigned int)(down_y >> 31) >> 24)) >> 8) + 97 << 16);
    AT(int, AT(int, *(int *)shop_page, 24), 184) = 1;
    ((Quad *)AT(int, *(int *)shop_page, 24))->SpriteRender(0);
  }
  number_chars = number;
  FREE(number_chars);
}

void Shop::LoadGeneItems() {
  int file[68];
  int item_count;
  int index;
  ItemInfo *entry;

  TextFile_Create((TextFile *)file);
  if (((TextFile *)file)->Open("gatherergarden.txt") != NULL) {
    item_count = (int)((TextFile *)file)->ReadInt();
    index = 0;
    while (index < (short)item_count) {
      entry = (ItemInfo *)((int)this + 187 * index * 8);
      ((TextFile *)file)->ReadLine((char *)((int)entry + 10608), 20);
      ((TextFile *)file)->ReadLine(entry->unknown_2944, 40);
      ((TextFile *)file)->ReadLine(entry->unknown_2750, 500);
      index++;
      entry->price = (int)((TextFile *)file)->ReadInt();
    }
  }
  ((TextFile *)file)->Destroy(0);
}

void Shop::LoadItems() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int file[68];
    char file_name[28];
  } together;
  auto &file = together.file;
  auto &file_name = together.file_name;
#else
  char file_name[28];
  int file[68];
#endif
  BrewHelpers *helpers;
  RayHit *format_text;
  int item_count;
  int i;
  Item3 *item;
  ItemTail *item_tail;

  TextFile_Create((TextFile *)file);
  switch ((unsigned int)*(short *)&mode) {
  case 2:
  case 3:
    helpers = (BrewHelpers *)GET_HELPER();
    format_text = (RayHit *)helpers->sprintf;
    ((Function)format_text)(file_name, "gatherergarden.txt");
  default:
    break;
  case 0:
    SPRINTF(file_name, "circusofvalue.txt");
    break;
  case 1:
    SPRINTF(file_name, "powertothepeople.txt");
    break;
  }
  if (((TextFile *)file)->Open(file_name) != NULL) {
    item_count = (int)((TextFile *)file)->ReadInt();
    for (i = 0; i < (short)item_count; i++) {
      item = (Item3 *)((int)this + 187 * i * 8);
      ((TextFile *)file)->ReadLine((char *)((int)item + 10608), 20);
      ((TextFile *)file)->ReadLine(&item->unknown_2750[500], 40);
      ((TextFile *)file)->ReadLine(item->unknown_2750, 500);
      if (mode == 1) {
        item_tail = (ItemTail *)&item->unknown_2750[432];
        item->unknown_296c = 65535;
        item_tail->unknown_6e = 65535;
      } else if (mode == 0) {
        *(short *)&item->unknown_296c = (int)((TextFile *)file)->ReadInt();
        item->unknown_296e = (int)((TextFile *)file)->ReadInt();
      } else if (mode == 2) {
        *(short *)&item->unknown_296c = (int)((TextFile *)file)->ReadInt();
      } else {
        item_tail = (ItemTail *)&item->unknown_2750[432];
        item_tail->unknown_6e = 65535;
      }
    }
    ShowItemText(selected_index);
  }
  ((TextFile *)file)->Destroy(0);
}

void Shop::Open(Entity *machine) {
  Quad *no_icon;
  short kind;
  unsigned int item;
  Level *level;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int icon_id;

  no_icon = NULL;
  selected_index = 0;
  first_visible_item = 0;
  cursor_row = 0;
  this->machine = machine;
  kind = AT(short, machine, 500);
  *(short *)&mode = kind;
  switch ((unsigned int)kind) {
  case 2:
    gene_store = new GatherersGarden(this);
    *(short *)&mode = 2;
    break;
  case 1:
    if (GetApp()->game->level->player->pistol->is_owned != 0 || GetApp()->game->level->player->shotgun->is_owned != 0 ||
        GetApp()->game->level->player->machine_gun->is_owned != 0 ||
        GetApp()->game->level->player->grenade_launcher->is_owned != 0) {
      upgrade_store = new PowerToThePeople(this);
    } else {
      GetApp()->game->level->ChangeState(33, 10);
    }
    break;
  case 0:
    supply_store = new CircusOfValue(this);
    break;
  }
  if (mode != 1) {
    WrapText((char *)((int)this + 187 * this->machine->GetItemType((Quad *)selected_index) * 8 + 10064));
  }
  item = this->machine->GetItemType((Quad *)selected_index);
  item_icon = (Sprite *)no_icon;
  if (mode == 1) {
    switch (item) {
    default:
      break;
    case 0:
    case 1:
    case 7:
      icon_id = 24;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 2:
      app = GetApp();
    use_health_icon:;
      level = app->game->level;
      item_icon = level->GetIconSprite(22, 35);
      break;
    case 3:
    case 4:
      icon_id = 23;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 5:
    case 6:
      icon_id = 25;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    }
  } else if (mode == 2) {
    switch (item) {
    default:
      break;
    case 0:
      app3 = GetApp();
    use_ammo_icon:;
      level = app3->game->level;
      item_icon = level->GetIconSprite(4, 35);
      break;
    case 1:
      icon_id = 35;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 2:
      icon_id = 36;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 3:
      icon_id = 30;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 4:
      icon_id = 41;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 5:
      icon_id = 34;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 6:
      icon_id = 31;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 7:
      icon_id = 37;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 8:
      icon_id = 38;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 9:
      icon_id = 39;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 10:
      icon_id = 40;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 11:
      icon_id = 32;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 12:
      icon_id = 33;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 13:
      icon_id = 42;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 14:
      icon_id = 43;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 15:
      app = GetApp();
      goto use_health_icon;
    case 16:
      icon_id = 44;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 17:
      app2 = GetApp();
    use_tonic_icon:;
      level = app2->game->level;
      item_icon = level->GetIconSprite(26, 35);
      break;
    case 18:
      icon_id = 27;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 19:
      icon_id = 28;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 20:
      app2 = GetApp();
      goto use_tonic_icon;
    case 21:
      app2 = GetApp();
      goto use_tonic_icon;
    case 22:
      icon_id = 49;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    }
  } else {
    switch (item) {
    default:
      break;
    case 0:
      app4 = GetApp();
    use_medkit_icon:;
      level = app4->game->level;
      item_icon = level->GetIconSprite(0, 35);
      break;
    case 1:
      app4 = GetApp();
      goto use_medkit_icon;
    case 2:
      icon_id = 1;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 3:
      icon_id = 2;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 4:
      icon_id = 3;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 5:
      app3 = GetApp();
      goto use_ammo_icon;
    case 6:
      icon_id = 5;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 7:
      icon_id = 14;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 8:
      icon_id = 15;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 9:
      icon_id = 16;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 10:
      icon_id = 17;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 11:
      icon_id = 18;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 12:
      icon_id = 19;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 13:
      icon_id = 11;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 14:
      icon_id = 12;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 15:
      icon_id = 13;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 16:
      icon_id = 20;
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(icon_id, 35);
      break;
    case 17:
      level = GetApp()->game->level;
      item_icon = level->GetIconSprite(7, 35);
      break;
    }
  }
  LoadItems();
}

int Shop::ReadWord(char *text, char *word, Lengths *lengths, unsigned short *position) {
  unsigned int index;
  unsigned char character;
  int count;

  index = *position;
  count = 0;
  while (lengths->unknown_0 > index) {
    character = *(signed char *)&text[index];
    switch (character) {
    case 92:
      if (lengths->unknown_0 - 1 != index && text[index + 1] == 110) {
        break;
      }
    default:
      word[count] = character;
      index = (index + 1) & -65537;
      count = (count + 1) & 255;
      continue;
    case 32:
      break;
    }
    break;
  }
  *(short *)position = index;
  word[count] = 0;
  return count;
}

BrewHelpers *Shop_RefreshItems(char *shop) {
  short money;
  Entity *machine;
  int index;
  VendingMachine *button;
  int next;

  money = AT(short, AT(int, *(int *)shop, 52), 326);
  index = 0;
  while (AT(short, (machine = (VendingMachine *)AT(int, *(int *)shop, 28)), 484) > index) {
    button = (VendingMachine *)(AT(ProductList, machine, 404).items + index * 4);
    next = (short)(index + 1);
    if (*(short *)(*(int *)shop + 187 * AT(short *, machine, 428)[index] * 8 + 10604) <= money) {
      AT(Quad *, button, 0) = (Quad *)1;
    } else {
      AT(Quad *, button, 0) = NULL;
    }
    index = next;
  }
  Shop_DisableOwnedItems(shop, machine, AT(short, machine, 484), (Shop *)(NameBuffer *)*(int *)shop);
  return ((Shop *)*(int *)shop)->ShowItemText(AT(short, *(int *)shop, 10056));
}

// Writes the text under the shop list: the item's description, or why it can't be bought.
BrewHelpers *Shop::ShowItemText(int index) {
  BrewHelpers *helpers;
  Player *player;
  short item_type;
  short money;
  ItemInfo2 *item_info;
  int problem;
  Entity *machine;
  int *hack_only;
  unsigned char hack_state;
  App *app;
  int funds_width;
  App *app2;
  int scaled_funds_margin;
  AnyData *wrap_width;
  TextDrawer *text_drawer;
  App *app3;
  int full_width;
  App *app4;
  int scaled_full_margin;
  App *app5;
  int hack_width;
  App *app6;
  int scaled_hack_margin;
  App *app7;
  int stock_width;
  App *app8;
  int scaled_stock_margin;
  App *app9;
  int upgrade_width;
  App *app10;
  int scaled_upgrade_margin;
  char *text;
  App *app11;
  App *app12;
  int gene_width;
  App *app13;
  int scaled_gene_margin;
  App *(*get_app)(...);
  App *app14;
  int supply_width;
  App *app15;
  int other_width;
  int scaled_supply_margin;
  App *app16;
  int default_width;
  App *app17;
  int scaled_default_margin;

  helpers = (BrewHelpers *)GET_HELPER();
  if (mode == 0) {
    player = (Player *)this->player;
    item_type = AT(short *, this->machine, 428)[index];
    money = player->inventory.dollars;
    item_info = (ItemInfo2 *)((int)this + 187 * item_type * 8);
    if (AT(unsigned char, this->machine, 674) == 2) {
      problem = -1;
      if (item_info->unknown_296e > money) {
        problem = 1;
      }
    } else {
      problem = -1;
      if (item_info->unknown_296c > money) {
        problem = 1;
      }
    }
    if (problem == -1) {
      switch (item_type - 5) {
      default:
      check_stock:;
        machine = (Machine *)this->machine;
        hack_only = &AT(int *, machine, 468)[index];
        if (*hack_only != 0) {
          hack_state = *(signed char *)(unsigned char *)((int)machine + 674);
          if (hack_state != 2) {
          show_hack_only:;
            GetApp()->game->text->SetFontStyle(10);
            app5 = GetApp();
            hack_width = app5->game->engine->renderer->GetWidth();
            app6 = GetApp();
            scaled_hack_margin = 40 * app6->game->engine->renderer->GetWidth();
            wrap_width =
                (AnyData *)(hack_width -
                            ((int)(scaled_hack_margin + ((unsigned int)(scaled_hack_margin >> 31) >> 24)) >> 8));
            text_drawer = GetApp()->game->text;
            text = "Hack only";
            return text_drawer->WrapText(text, (unsigned int)wrap_width);
          }
        }
        if (AT(short *, machine, 448)[index] >= 1) {
        show_description:;
          GetApp()->game->text->SetFontStyle(10);
          if (mode == 1) {
            app9 = GetApp();
            upgrade_width = app9->game->engine->renderer->GetWidth();
            app10 = GetApp();
            scaled_upgrade_margin = 40 * app10->game->engine->renderer->GetWidth();
            wrap_width =
                (AnyData *)(upgrade_width -
                            ((int)(scaled_upgrade_margin + ((unsigned int)(scaled_upgrade_margin >> 31) >> 24)) >> 8));
            text = (char *)((int)this + 187 * AT(short *, this->machine, 428)[index] * 8 + 10064);
            app11 = GetApp();
          } else if (mode == 2) {
            app12 = GetApp();
            gene_width = app12->game->engine->renderer->GetWidth();
            app13 = GetApp();
            scaled_gene_margin = 20 * app13->game->engine->renderer->GetWidth();
            wrap_width =
                (AnyData *)(gene_width -
                            ((int)(scaled_gene_margin + ((unsigned int)(scaled_gene_margin >> 31) >> 24)) >> 8));
            text = (char *)((int)this + 187 * AT(short *, this->machine, 428)[index] * 8 + 10064);
            app11 = GetApp();
          } else {
            get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
            if (mode == 0) {
              app14 = get_app();
              supply_width = app14->game->engine->renderer->GetWidth();
              app15 = GetApp();
              other_width = app15->game->engine->renderer->GetWidth();
              scaled_supply_margin = other_width * 32 - other_width;
              wrap_width =
                  (AnyData *)(supply_width -
                              ((int)(scaled_supply_margin + ((unsigned int)(scaled_supply_margin >> 31) >> 24)) >> 8));
              text = (char *)((int)this + 187 * AT(short *, this->machine, 428)[index] * 8 + 10064);
              app11 = GetApp();
            } else {
              app16 = get_app();
              default_width = app16->game->engine->renderer->GetWidth();
              app17 = GetApp();
              scaled_default_margin = 40 * app17->game->engine->renderer->GetWidth();
              wrap_width =
                  (AnyData *)(default_width -
                              ((int)(scaled_default_margin + ((unsigned int)(scaled_default_margin >> 31) >> 24)) >>
                               8));
              text = (char *)((int)this + 187 * AT(short *, this->machine, 428)[index] * 8 + 10064);
              app11 = GetApp();
            }
          }
          text_drawer = app11->game->text;
          return text_drawer->WrapText(text, (unsigned int)wrap_width);
        }
      show_out_of_stock:;
        GetApp()->game->text->SetFontStyle(10);
        app7 = GetApp();
        stock_width = app7->game->engine->renderer->GetWidth();
        app8 = GetApp();
        scaled_stock_margin = 40 * app8->game->engine->renderer->GetWidth();
        wrap_width = (AnyData *)(stock_width -
                                 ((int)(scaled_stock_margin + ((unsigned int)(scaled_stock_margin >> 31) >> 24)) >> 8));
        text_drawer = GetApp()->game->text;
        text = "Out of Stock";
        return text_drawer->WrapText(text, (unsigned int)wrap_width);
      case 0:
        if (player->inventory.medkit_count < 7) {
          goto check_stock;
        }
      show_cannot_carry:;
        GetApp()->game->text->SetFontStyle(10);
        app3 = GetApp();
        full_width = app3->game->engine->renderer->GetWidth();
        app4 = GetApp();
        scaled_full_margin = 20 * app4->game->engine->renderer->GetWidth();
        wrap_width = (AnyData *)(full_width -
                                 ((int)(scaled_full_margin + ((unsigned int)(scaled_full_margin >> 31) >> 24)) >> 8));
        text_drawer = GetApp()->game->text;
        text = "You cannot carry any more of this item";
        return text_drawer->WrapText(text, (unsigned int)wrap_width);
      case 1:
        if (player->inventory.eve_hypo_count < 7) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 12:
        if (player->inventory.bonus_item_count < 5) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 8:
        if (helpers->GetAppInstance()->game->level->values->pistol_ammo_max >
            ((Player *)this->player)->inventory.pistol_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 9:
        if (helpers->GetAppInstance()->game->level->values->pistol_special_ammo_max >
            ((Player *)this->player)->inventory.pistol_special_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 10:
        if (helpers->GetAppInstance()->game->level->values->pistol_piercing_ammo_max >
            ((Player *)this->player)->inventory.pistol_piercing_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 2:
        if (helpers->GetAppInstance()->game->level->values->shotgun_ammo_max >
            ((Player *)this->player)->inventory.shotgun_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 3:
        if (helpers->GetAppInstance()->game->level->values->shotgun_second_ammo_max >
            ((Player *)this->player)->inventory.shotgun_second_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 4:
        if (helpers->GetAppInstance()->game->level->values->shotgun_third_ammo_max >
            ((Player *)this->player)->inventory.shotgun_third_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 5:
        if (helpers->GetAppInstance()->game->level->values->machine_gun_ammo_max >
            ((Player *)this->player)->inventory.machine_gun_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 6:
        if (helpers->GetAppInstance()->game->level->values->max_machine_gun_ammo_2 >
            ((Player *)this->player)->inventory.machine_gun_piercing_rounds) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 7:
        if (helpers->GetAppInstance()->game->level->values->max_machine_gun_ammo_3 >
            ((Player *)this->player)->inventory.machine_gun_antipersonnel_rounds) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 11:
        if (helpers->GetAppInstance()->game->level->values->grenade_ammo_max >
            ((Player *)this->player)->inventory.grenade_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      }
    }
  check_problem:;
    if (problem == 1) {
      helpers->GetAppInstance()->game->text->SetFontStyle(10);
      app = GetApp();
      funds_width = app->game->engine->renderer->GetWidth();
      app2 = GetApp();
      scaled_funds_margin = 30 * app2->game->engine->renderer->GetWidth();
      wrap_width = (AnyData *)(funds_width -
                               ((int)(scaled_funds_margin + ((unsigned int)(scaled_funds_margin >> 31) >> 24)) >> 8));
      text_drawer = GetApp()->game->text;
      text = "Insufficient funds to purchase this item";
      return text_drawer->WrapText(text, (unsigned int)wrap_width);
    }
    if (problem == 2) {
      goto show_cannot_carry;
    }
    if (problem == 3) {
      goto show_hack_only;
    }
    if (problem == 4) {
      goto show_out_of_stock;
    }
    return helpers;
  }
  if (mode == 2) {
    problem = -1;
    if (((Player *)this->player)->inventory.adam <
        *(short *)((int)this + 187 * AT(short *, this->machine, 428)[index] * 8 + 10604)) {
      problem = 1;
    }
    if (problem != -1) {
      goto check_problem;
    }
  }
  goto show_description;
}

char *Shop::TranslateItemCode(int code) {
  char *result;
  short category;
  short item_type;
  int unset_value;

  if ((short)code == 1) {
    category = 0;
    result = (char *)((short)(unset_value >> 16) << 16 | (unsigned short)category);
  } else if ((short)code != 2) {
    if ((short)code == 3) {
      result = (char *)((short)(unset_value >> 16) << 16 | 2);
    } else if ((short)code == 4) {
      result = (char *)((short)(unset_value >> 16) << 16 | 3);
    }
  } else {
    category = 1;
    result = (char *)((short)(unset_value >> 16) << 16 | (unsigned short)category);
  }
  if ((unsigned int)(short)(code >> 16) <= 15) {
    item_type = 2;
    switch ((short)(code >> 16)) {
    case 1:
      item_type = 17;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 2:
      item_type = 18;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 3:
      item_type = 19;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 4:
      item_type = 20;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 5:
      item_type = 21;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 7:
      item_type = 8;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 8:
      item_type = 9;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 9:
      item_type = 7;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 10:
      item_type = 6;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 11:
      item_type = 5;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 12:
      result = (char *)((3 << 16) | (unsigned short)(int)result);
      break;
    case 13:
      item_type = 22;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 14:
      item_type = 4;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    case 15:
      item_type = 10;
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
    case 0:
      break;
    case 6:
      result = (char *)((item_type << 16) | (unsigned short)(int)result);
      break;
    }
  }
  return result;
}

int Shop::Update(int unused_value) {
  App *app;
  short cursor_row;
  unsigned short new_value;
  App *app2;
  App *app3;
  short old_row;
  unsigned short old_first;
  Quad *new_row;
  Game *game;
  int key;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  Entity *machine;
  unsigned char hack_state;
  int machine_kind;
  BrewHelpers *helpers;
  HackingGame *hacking;
  App *app8;
  HackingGame *new_hacking;
  unsigned int item_type;
  Level *level;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  int icon;
  App *app13;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (AT(short, this->machine, 484) - 1 > selected_index) {
      selected_index++;
      cursor_row = this->cursor_row;
      new_value = cursor_row;
      if (cursor_row >= 3) {
        new_value = first_visible_item;
        first_visible_item = new_value + 1;
        scroll_down_timer = 2;
      } else {
        this->cursor_row = new_value + 1;
      }
    }
    key = KEY_DOWN;
    ShowItemText(selected_index);
    app2 = GetApp();
  release_from_app:;
    game = app2->game;
  release_key:;
    game->QueueKeyRelease(key);
  refresh:;
    item_type = this->machine->GetItemType((Quad *)selected_index);
    item_icon = NULL;
    if (mode == 1) {
      switch (item_type) {
      default:
        break;
      case 0:
      case 1:
        icon = 24;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 2:
      case 7:
        app9 = GetApp();
      icon_pistol:;
        level = app9->game->level;
        icon = 22;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 3:
      case 4:
        icon = 23;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 5:
      case 6:
        icon = 25;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      }
    } else if (mode == 2) {
      switch (item_type) {
      default:
        break;
      case 0:
        app11 = GetApp();
      icon_fifth:;
        level = app11->game->level;
        icon = 4;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 1:
        icon = 35;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 2:
        icon = 36;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 3:
        icon = 30;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 4:
        icon = 41;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 5:
        icon = 34;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 6:
        icon = 31;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 7:
        icon = 37;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 8:
        icon = 38;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 9:
        icon = 39;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 10:
        icon = 40;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 11:
        icon = 32;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 12:
        icon = 33;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 13:
        icon = 42;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 14:
        icon = 43;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 15:
        app9 = GetApp();
        goto icon_pistol;
      case 16:
        icon = 44;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 17:
        app10 = GetApp();
      icon_plasmid:;
        level = app10->game->level;
        icon = 26;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 18:
        icon = 27;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 19:
        icon = 28;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 20:
        app10 = GetApp();
        goto icon_plasmid;
      case 21:
        app10 = GetApp();
        goto icon_plasmid;
      case 22:
        icon = 49;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      }
    } else {
      switch (item_type) {
      default:
        break;
      case 0:
        app12 = GetApp();
      icon_first:;
        level = app12->game->level;
        icon = 0;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 1:
        app12 = GetApp();
        goto icon_first;
      case 2:
        icon = 1;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 3:
        icon = 2;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 4:
        icon = 3;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 5:
        app11 = GetApp();
        goto icon_fifth;
      case 6:
        icon = 5;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 7:
        icon = 14;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 8:
        icon = 15;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 9:
        icon = 16;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 10:
        icon = 17;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 11:
        icon = 18;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 12:
        icon = 19;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 13:
        icon = 11;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 14:
        icon = 12;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 15:
        icon = 13;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 16:
        icon = 20;
        level = GetApp()->game->level;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      case 17:
        level = GetApp()->game->level;
        icon = 7;
        item_icon = level->GetIconSprite(icon, 35);
        break;
      }
    }
    if (mode == 0) {
      supply_store->HideUnaffordable();
    } else if (mode == 2) {
      Shop_RefreshItems((char *)gene_store);
    } else if (mode == 1) {
      upgrade_store->Refresh();
    }
    app13 = GetApp();
    app13->game->input->ClearAllKeys();
  } else {
    app3 = GetApp();
    if (app3->game->input->IsKeyDown(KEY_UP) != 0) {
      if (selected_index > 0) {
        selected_index--;
        old_row = this->cursor_row;
        old_first = old_row;
        if (old_row <= 0) {
          old_first = first_visible_item;
        }
        new_row = (Quad *)(old_first - 1);
        if (old_row <= 0) {
          first_visible_item = (int)new_row;
          scroll_up_timer = 2;
        } else {
          this->cursor_row = (int)new_row;
        }
      }
      key = KEY_UP;
      ShowItemText(selected_index);
      app2 = GetApp();
      goto release_from_app;
    }
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
      if (mode == 0) {
        supply_store->BuySelected();
      } else if (mode == 2) {
        gene_store->BuySelected();
      } else if (mode == 1 && BuyWeaponUpgrade() != 0) {
        GetApp()->game->level->ChangeState(35, 10);
      }
      key = KEY_SELECT;
      game = GetApp()->game;
      goto release_key;
    }
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SOFT_RIGHT) == 0) {
      app6 = GetApp();
      if (app6->game->input->IsKeyDown(KEY_CLEAR) == 0) {
        app7 = GetApp();
        if (app7->game->input->IsKeyDown(KEY_SOFT_LEFT) != 0) {
          machine = this->machine;
          hack_state = *(signed char *)(unsigned char *)((int)machine + 674);
          if (hack_state != 2) {
            machine_kind = AT(short, machine, 500);
            if (machine_kind == 0) {
              helpers = (BrewHelpers *)GET_HELPER();
              if (GetApp()->game->level_number == 2) {
                if (helpers->GetAppInstance()->game->level->level_view != 0) {
                  if (GetApp()->game->level->hacking == NULL) {
                    hacking = new HackingGame();
                    GetApp()->game->level->hacking = hacking;
                  }
                  GetApp()->game->level->hacking->SetUpSprites();
                  GetApp()->game->level->hacking->Start(AT(short, this->machine, 670), AT(short, this->machine, 672),
                                                        this->machine, AT(short, this->machine, 668));
                  app8 = GetApp();
                  app8->game->level->ChangeState(6, 10);
                  AT(unsigned char, this->machine, 674) = 1;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->hacking == NULL) {
                  new_hacking = new HackingGame();
                  GetApp()->game->level->hacking = new_hacking;
                }
                GetApp()->game->level->hacking->SetUpSprites();
                GetApp()->game->level->hacking->Start(AT(short, this->machine, 670), AT(short, this->machine, 672),
                                                      this->machine, AT(short, this->machine, 668));
                app8 = GetApp();
                app8->game->level->ChangeState(6, 10);
                AT(unsigned char, this->machine, 674) = 1;
              }
            }
          }
        }
        goto refresh;
      }
    }
    GetApp()->game->level->ChangeState(35, 10);
    if (supply_store != NULL) {
      operator delete((void *)(int)supply_store);
      supply_store = NULL;
    }
    if (gene_store != NULL) {
      operator delete((void *)(int)gene_store);
      gene_store = NULL;
    }
    if (upgrade_store != NULL) {
      operator delete((void *)(int)upgrade_store);
      upgrade_store = NULL;
    }
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  return 1;
}

// Breaks a long description into lines that fit the screen.
int Shop::WrapText(char *text) {
  unsigned short position;
  Lengths lengths;
  char space[4];
  char line[1600];
  char word[252];
  LineWidth3 *line_width;
  int is_break_pending;
  int line_count;
  int line_index;
  unsigned int letter;
  Font *font;
  int word_width;
  int new_width;
  int is_paragraph_end;
  BrewHelpers *helpers;
  Function append_text;
  char *paragraph_row;
  char *full_row;
  char *extra_row;
  char *last_row;

  space[1] = 0;
  *space = 32;
  line_width = NULL;
  is_break_pending = 0;
  line_count = 0;
  MEMSET(line, 0, 1600);
  MEMSET(word, 0, 250);
  *(short *)&lengths = ((short (*)(...))GET_HELPER()->strlen)(text);
  *line = 0;
  line_index = 0;
  do {
    *(unsigned char *)((int)this + 125 * line_index * 4 + 56) = 0;
    line_index = (signed char)(line_index + 1);
  } while (line_index < 20);
  position = 0;
  is_paragraph_end = 0;
  for (; position < lengths.unknown_0; position++) {
    word_width = 0;
    letter = 0;
    lengths.unknown_4 = ReadWord(text, word, &lengths, &position);
    for (; letter < *(unsigned int *)&lengths.unknown_4 && word[letter] != 0; letter = (letter + 1) & 255) {
      font = GetApp()->game->small_font;
      word_width = GetApp()->game->text->GetCharWidth(font, word[letter]) + word_width;
    }
    is_break_pending = (is_break_pending + 1) & -65537;
    if (text[position] == 92) {
      if (is_break_pending != 0) {
        is_break_pending = 0;
        is_paragraph_end = 1;
      } else {
        *(unsigned char *)((int)this + 125 * line_count * 4 + 56) = 0;
        line_count = (line_count + 1) & -65537;
      }
      position++;
    }
    new_width = (int)line_width + word_width;
    if ((unsigned int)(new_width + is_break_pending * 5) <= (unsigned int)(unknown_20 - 40)) {
      STRCAT(line, word);
      if (is_paragraph_end == 0) {
        helpers = (BrewHelpers *)GET_HELPER();
        append_text = helpers->strcat;
        append_text(line, space);
      }
      line_width = (LineWidth3 *)((unsigned int)((new_width + 1) << 16) >> 16);
      if (is_paragraph_end == 1) {
        paragraph_row = (char *)((int)this + 125 * line_count * 4 + 56);
        *paragraph_row = 0;
        STRCPY(paragraph_row, line);
        line_count = (line_count + 1) & -65537;
        *line = 0;
        is_break_pending = 0;
        line_width = NULL;
        is_paragraph_end = 0;
      }
    } else {
      full_row = (char *)((int)this + 125 * line_count * 4 + 56);
      *full_row = 0;
      STRCPY(full_row, line);
      *line = 0;
      STRCPY(line, word);
      STRCAT(line, space);
      line_width = (LineWidth3 *)((unsigned int)((word_width + 1) << 16) >> 16);
      if (is_paragraph_end == 1) {
        line_count = (line_count + 1) & -65537;
        extra_row = (char *)((int)this + 125 * line_count * 4 + 56);
        *extra_row = 0;
        STRCPY(extra_row, line);
        *line = 0;
        is_paragraph_end = 0;
      }
      line_count = (line_count + 1) & -65537;
      is_break_pending = 1;
    }
    if (position == lengths.unknown_0) {
      last_row = (char *)((int)this + 125 * line_count * 4 + 56);
      *last_row = 0;
      STRCPY(last_row, line);
      line_count = (line_count + 1) & -65537;
    }
  }
  return line_count & 255;
}

Shop::~Shop() {
  PowerToThePeople *upgrade_store;

  if (background != NULL) {
    delete background;
    background = NULL;
  }
  if (panel_sprite != NULL) {
    delete panel_sprite;
    panel_sprite = NULL;
  }
  if (supply_store != NULL) {
    operator delete((void *)(int)supply_store);
    supply_store = NULL;
  }
  if (arrow_sprite != NULL) {
    delete arrow_sprite;
    arrow_sprite = NULL;
  }
  if (gene_store != NULL) {
    operator delete((void *)(int)gene_store);
    gene_store = NULL;
  }
  upgrade_store = this->upgrade_store;
  if (upgrade_store != NULL) {
    operator delete((void *)(int)upgrade_store);
    this->upgrade_store = NULL;
  }
}

VendingMachine *VendingMachine_Create(VendingMachine *machine, char *name) {
  if (machine == NULL) {
    machine = (VendingMachine *)operator new(676);
    if (machine == NULL) {
      machine = NULL;
      return machine;
    }
  }
#ifdef PC
  CONSTRUCT(machine, BasicEntity, (name));
#else
  CONSTRUCT(machine, Entity, (name));
#endif
  AT(Quad *, machine, 0) = (Quad *)VendingMachine_methods;
  Array_Construct((int)machine + 320, (int)&machine->name_count, 4, (int)Pointer_Create);
  CONSTRUCT(&machine->list, ProductList, ());
  List_Create((StockList *)(Array *)((int)machine + 424));
  List_Create((StockList *)(Array *)((int)machine + 444));
  CONSTRUCT(&machine->list_2, ProductList, ());
  Array_Construct((int)machine + 524, (int)machine + 620, 12, (int)Vec3_Create);
  machine->unknown_1e8 = 0;
  machine->height = 0xa0000;
  machine->radius = 0x140000;
  machine->is_active_2 = 1;
  machine->unknown_1f8 = 0;
  machine->name_count = 0;
  return machine;
}

void VendingMachine::AddItem(int unused_value, String *name, int item_type, int stock, int is_hack_only) {
  NameCopy *name_copy;
  NameBuffer *length;
  int name_data;
  short name_count;
  NameCopy *old_name;

  name_copy = NULL;
  length = (NameBuffer *)((String *)&name_copy)->GetTextLength(name);
  if (((String *)&name_copy)->Allocate((int)length) != NULL) {
    name_copy->max_length = length;
    name_data = (int)name->data;
    ((String *)&name_copy)->CopyChars((char *)(name_data + 8));
  }
  if ((unsigned int)(((String *)&name_copy)->GetLength() & 255) >= 1) {
    name_count = this->name_count;
    this->name_count = name_count + 1;
    ((BoundingBox *)((int)this + name_count * 4 + 320))->StringAssign((int *)&name_copy);
    ((StockList *)(Array *)((int)this + 424))->Append((short)(item_type - 1));
    list.Append(1);
    ((StockList *)(Array *)((int)this + 444))->Append(stock);
    if (is_hack_only != 0) {
      is_hack_only = 1;
    }
    list_2.Append(is_hack_only);
  }
  old_name = name_copy;
  FREE(old_name);
}

int Entity::GetItemStock(Quad *index) { return AT(short *, this, 448)[(int)index]; }

int Entity::GetItemType(Quad *index) { return AT(short *, this, 428)[(int)index]; }

Quad *Entity::GetItemVisible(Quad *index) {
  VendingMachine *item;

  item = (VendingMachine *)(AT(ProductList, this, 404).items + (int)index * 4);
  return AT(Quad *, item, 0);
}

int VendingMachine::IsPlayerFacing() {
  Vec3 to_player;
  Vec3 facing;
  App *app;
  int player_y;
  int machine_y;
  int player_z;
  int machine_z;
  Vec3 *player_direction;
  int direction_z;
  signed char is_facing;

  app = GetApp();
  GET_POSITION(app->game->level->player, &to_player);
  player_y = to_player.y;
  machine_y = (int)model->position_y;
  player_z = to_player.z;
  machine_z = (int)model->position_z;
  to_player.x -= (int)model->position;
  to_player.y = player_y - machine_y;
  to_player.z = player_z - machine_z;
  player_direction = GetApp()->game->level->player->facing;
  facing.x = player_direction->x;
  facing.y = player_direction->y;
  direction_z = player_direction->z;
  to_player.y = 0;
  facing.z = direction_z;
  facing.y = 0;
  to_player.Normalize();
  facing.Normalize();
  is_facing = (unsigned int)(((int)ArcCos((int)to_player.Dot(&facing)) >> 16) - 161) < 24;
  if (!(!is_facing || (unsigned int)distance >= 0x1e0000)) {
    return 1;
  }
  return 0;
}

int VendingMachine::IsPlayerInReach() {
  Vec3 player_position;
  Vec3 machine_eye;
  int position[3];
  CollisionWorld *collision;
  App *app;
  int distance;
  App *app2;
  int height_difference;
  int is_close;
  CollisionWorld *sight_collision;
  VendingMachine *machine_object;

  collision = GetApp()->game->level->collision;
  app = GetApp();
  GET_POSITION(app->game->level->player, &player_position);
  distance = (int)collision->tree->GetDistance(&player_position, (Vec3 *)&model->position);
  this->distance = distance;
  if ((unsigned int)distance < 0x210000) {
    app2 = GetApp();
    GET_POSITION(app2->game->level->player, &player_position);
    height_difference = player_position.y - this->position->y;
    if (height_difference < 0) {
      height_difference = -height_difference;
    }
    if (height_difference <= 0x190000) {
      is_close = 1;
    } else {
      is_close = 0;
    }
  } else {
    is_close = 0;
  }
  if (is_close != 0) {
    machine_object = this;
    GET_POSITION(machine_object, (Vec3 *)position);
    machine_eye.Copy2((Vec3 *)position);
    machine_eye.y += 0x20000;
    sight_collision = GetApp()->game->level->collision;
    return sight_collision->tree->HasLineOfSight(&machine_eye, (Target3 *)GetApp()->game->level->player);
  }
  return 0;
}

void VendingMachine::LoadModel(int unused_value) {
  Model *model;
  char *file_name;
  CameraNode **position;

  model = new Model(GetApp()->game->engine);
  this->model = model;
  switch (machine_kind) {
  default:
    break;
  case 0:
    file_name = "circus_value.m3d";
    Model_Load((ModelView *)model, file_name);
    break;
  case 2:
    file_name = "gatherer_garden.m3d";
    Model_Load((ModelView *)model, file_name);
    break;
  case 1:
    file_name = "power_to_people.m3d";
    Model_Load((ModelView *)model, file_name);
    break;
  case 3:
    file_name = "genebank.m3d";
    Model_Load((ModelView *)model, file_name);
    break;
  case 4:
    file_name = "bot_shutdown_panel.m3d";
    Model_Load((ModelView *)model, file_name);
    break;
  }
  this->model->SetScale(0, 0, 0);
  this->model->SetRotation(0, 0, 0);
  position = (CameraNode **)&this->model->position;
  this->position = (Vec3 *)(int)position;
  right = (Vec3 *)(int)position;
  facing = (Vec3 *)(int)position;
}

int Entity::RemoveItem(Quad *index) {
  unsigned int i;
  VendingMachine *item;
  Entry5 *entry;
  String *name;
  int *source;
  int length;
  int buffer;

  for (i = (int)index + 1; (unsigned int)AT(short, this, 400) > i; i++) {
    entry = (Entry5 *)((int)this + i * 4);
    name = (String *)((int)entry + 316);
    source = (int *)(BoundingBox *)entry->coder;
    length = (int)(*(BoundingBox *)entry->coder).low;
    if ((unsigned int)length != 0) {
      length = *(int *)length;
    }
    buffer = (int)name->data;
    if (buffer == 0 || (unsigned int)AT(int, buffer, 4) < (unsigned int)length) {
      FREE(buffer);
      if (name->Allocate(length) == NULL) {
        goto next_name;
      }
    }
    *(int *)name->data = length;
    name->CopyChars((char *)(*source + 8));
  next_name:;
  }
  AT(short, this, 400) = *(unsigned short *)(short *)((int)this + 400) - 1;
  ((StockList *)(Array *)((int)this + 424))->Remove((Quad *)AT(short *, this, 428)[(short)(int)index]);
  item = (VendingMachine *)(AT(ProductList, this, 404).items + (short)(int)index * 4);
  ((ProductList *)((int)this + 404))->Remove(AT(Quad *, item, 0));
  ((StockList *)(Array *)((int)this + 444))->Remove((Quad *)(short)(int)index);
  if (index != NULL) {
    index = (Quad *)1;
  }
  ((ProductList *)((int)this + 464))->Remove(index);
  AT(short, this, 484) = *(unsigned short *)(short *)((int)this + 484) - 1;
  AT(short, this, 400) = 0;
  return 0;
}

int VendingMachine::Render() {
  char title[32];
  App *app;
  App *app2;
  int screen_height;
  App *app3;
  int screen_width;
  short machine_kind;
  App *app4;
  int height;
  App *app5;
  int width;
  App *app6;
  int prompt_y;
  App *app7;
  int prompt_x;
  HintText *hints;
  unsigned int i;
  EntityEntry *entry;
  EntityEntry *same_entry;
  App *app8;
  int alarm_height;
  App *app9;
  int alarm_width;
  App *app10;
  App *app11;
  App *app12;
  App *app13;
  App *(*get_app)(...);
  App *app14;
  App *app15;
  App *app16;
  App *app17;
  char *prompt;

  app = GetApp();
  app->game->renderer->DrawModel(model, 1);
  if (true_value == 0) {
    return 0;
  }
  switch (this->machine_kind) {
  default:
    break;
  case 1:
    STRCPY(title, "WEAPON UPGRADE STATION");
    break;
  case 0:
    STRCPY(title, "VENDING MACHINE");
    break;
  case 2:
    STRCPY(title, "GATHERER'S GARDEN");
    break;
  case 3:
    STRCPY(title, "GENE BANK");
    break;
  case 4:
    STRCPY(title, "BOT SHUTDOWN PANEL");
    break;
  }
  app2 = GetApp();
  screen_height = app2->game->renderer->GetHeight();
  app3 = GetApp();
  screen_width = app3->game->renderer->GetWidth();
  GetApp()->game->level->hints->Show((Prop *)title, (short)((screen_width >> 1) - 10),
                                     (short)((screen_height >> 1) - 15), 2, 13, 1);
  machine_kind = this->machine_kind;
  if (machine_kind == 0) {
    app4 = GetApp();
    height = app4->game->renderer->GetHeight();
    app5 = GetApp();
    width = app5->game->renderer->GetWidth();
    GetApp()->game->level->hints->Show((Prop *)"Purchase Item (5)", (short)(width >> 1), (short)(height >> 1), 2, 16,
                                       1);
    if (unknown_2a2 == 2 || (GetApp()->game->level_number == 2 && GetApp()->game->level->level_view != 1)) {
      return 0;
    }
    app6 = GetApp();
    prompt_y = (short)((app6->game->renderer->GetHeight() >> 1) + 15);
    app7 = GetApp();
    prompt_x = (short)(app7->game->renderer->GetWidth() >> 1);
    hints = GetApp()->game->level->hints;
    prompt = "Hack (0)";
    hints->Show((Prop *)prompt, prompt_x, prompt_y, 2, 16, 1);
  } else if (machine_kind == 4) {
    for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_2).count > i; i++) {
      entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[i];
      if (entry->entity->type == 5) {
        same_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[i];
        if (AT(Vec3, same_entry->entity, 928).y != 0) {
          app8 = GetApp();
          alarm_height = app8->game->renderer->GetHeight();
          app9 = GetApp();
          alarm_width = app9->game->renderer->GetWidth();
          GetApp()->game->level->hints->Show((Prop *)"Deactivate Alarm (20$)(5)", (short)(alarm_width >> 1),
                                             (short)(alarm_height >> 1), 2, 16, 1);
        }
      }
    }
  } else {
    if (machine_kind == 3) {
      app10 = GetApp();
      prompt_y = (short)(app10->game->renderer->GetHeight() >> 1);
      app11 = GetApp();
      prompt_x = (short)(app11->game->renderer->GetWidth() >> 1);
      hints = GetApp()->game->level->hints;
      prompt = "Swap Gene Upgrades (5)";
    } else if (machine_kind == 1) {
      if (unknown_1e8 != 0) {
        return 0;
      }
      app12 = GetApp();
      prompt_y = (short)(app12->game->renderer->GetHeight() >> 1);
      app13 = GetApp();
      prompt_x = (short)(app13->game->renderer->GetWidth() >> 1);
      hints = GetApp()->game->level->hints;
      prompt = "Upgrade Weapon (5)";
    } else {
      get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (machine_kind == 2) {
        app14 = get_app();
        prompt_y = (short)(app14->game->renderer->GetHeight() >> 1);
        app15 = GetApp();
        prompt_x = (short)(app15->game->renderer->GetWidth() >> 1);
        hints = GetApp()->game->level->hints;
        prompt = "Purchase Gene Upgrades (5)";
      } else {
        app16 = get_app();
        prompt_y = (short)(app16->game->renderer->GetHeight() >> 1);
        app17 = GetApp();
        prompt_x = (short)(app17->game->renderer->GetWidth() >> 1);
        hints = GetApp()->game->level->hints;
        prompt = "Purchase Item (5)";
      }
    }
    hints->Show((Prop *)prompt, prompt_x, prompt_y, 2, 16, 1);
  }
  return 0;
}

void Entity::ShowDisabledModel() {
  Vec3 position;
  Model *old_model;
  CameraNode *rotation_x;
  int rotation_y;
  CameraNode *rotation_z;
  Model *new_model;
  Model *scaled_model;

  position.Copy2((Vec3 *)&AT(Model *, this, 508)->position);
  old_model = AT(Model *, this, 508);
  rotation_x = old_model->yaw;
  rotation_y = (int)old_model->pitch;
  rotation_z = old_model->roll;
  delete old_model;
  AT(Model *, this, 508) = NULL;
  new_model = new Model(GetApp()->game->engine);
  AT(Model *, this, 508) = new_model;
  Model_Load((ModelView *)new_model, "power_to_people_disable.m3d");
  AT(Model *, this, 508)->SetTranslation(&position);
  AT(Model *, this, 508)->SetRotation((int)rotation_x, rotation_y, (int)rotation_z);
  scaled_model = AT(Model *, this, 508);
  scaled_model->scale_x = 0x10000;
  scaled_model->scale_y = 0x10000;
  scaled_model->scale_z = 0x10000;
  AT(int, this, 488) = 1;
}

// Shows the prompt when the player stands at a machine and opens whatever it offers.
int VendingMachine::Update(BaseEngine *) {
  int true_value;
  int is_shown;
  App *app;
  int use_kind;
  App *app2;
  App *app3;
  App *app4;
  unsigned int index;
  EntityEntry *entry;
  EntityEntry *bot_entry;
  Entity *bot;
  App *app5;
  int screen_height;
  App *app6;
  int screen_width;
  Game *game;
  App *app7;
  int hack_kind;
  BrewHelpers *helpers;
  HackingGame *hacking;
  App *app8;
  HackingGame *new_hacking;
  int key;

  true_value = 1;
  if (unknown_1f8 != 0) {
    if (IsPlayerInReach() != 0) {
      radius = 0x70000;
      if (IsPlayerFacing() != 0) {
        this->true_value = true_value;
      check_keys:;
        is_shown = GetApp()->game->level->player->SetUseTarget(this->true_value, this);
        this->true_value = is_shown;
        if (is_shown != 0) {
          app = GetApp();
          if (app->game->input->IsKeyDown(KEY_5) != 0) {
            use_kind = machine_kind;
            if (use_kind == 0) {
              app2 = GetApp();
              app2->game->sound->Play(6);
            }
            if (machine_kind == 2 || machine_kind == 3 || machine_kind == 1) {
              app3 = GetApp();
              app3->game->sound->Play(18);
            }
            if (machine_kind == 3) {
              GetApp()->game->level->ChangeState(11, 10);
              GetApp()->game->SetStateFlag(25);
              GetApp()->game->level->slot_screen->Reset();
            } else if (machine_kind == 1) {
              if (unknown_1e8 == 0) {
                GetApp()->game->level->ChangeState(7, 10);
                app4 = GetApp();
                app4->game->level->shop->Open(this);
              }
            } else if (machine_kind == 4) {
              index = 0;
              bot = NULL;
              for (; *(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_2).count > index; index++) {
                entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
                if (entry->entity->type == 4) {
                  bot_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
                  bot = bot_entry->entity;
                  if (bot->is_active_2 != 0) {
                  shut_down_bot:;
                    if (bot != NULL) {
                      if (GetApp()->game->level->player->inventory.dollars >= 20) {
                        if (bot->TryStartAttack() != 0) {
                          SendEntityEvent((int)GetApp()->game->dispatcher, this, bot, 0, 37, NULL);
                          Inventory_SpendDollars((Inventory *)&GetApp()->game->level->player->inventory, 20);
                        }
                      } else {
                        app5 = GetApp();
                        screen_height = app5->game->renderer->GetHeight();
                        app6 = GetApp();
                        screen_width = app6->game->renderer->GetWidth();
                        GetApp()->game->level->hints->Show((Prop *)"Not enough cash", (short)((screen_width >> 1) + 15),
                                                           (short)((screen_height >> 1) - 30), 2, 16, 1);
                      }
                    }
                    goto release_use_key;
                  }
                }
              }
              if (!1) {
                goto shut_down_bot;
              }
            } else {
              GetApp()->game->level->ChangeState(7, 10);
              app4 = GetApp();
              app4->game->level->shop->Open(this);
            }
          release_use_key:;
            key = KEY_5;
            game = GetApp()->game;
            game->QueueKeyRelease(key);
          } else {
            app7 = GetApp();
            if (app7->game->input->IsKeyDown(KEY_0) != 0) {
              hack_kind = machine_kind;
              if (hack_kind == 0 && unknown_2a2 != 2) {
                helpers = (BrewHelpers *)GET_HELPER();
                if (GetApp()->game->level_number == 2) {
                  if (helpers->GetAppInstance()->game->level->level_view != 0) {
                    if (GetApp()->game->level->hacking == NULL) {
                      hacking = new HackingGame();
                      GetApp()->game->level->hacking = hacking;
                    }
                    GetApp()->game->level->hacking->SetUpSprites();
                    GetApp()->game->level->hacking->Start(unknown_29e, unknown_2a0, this, unknown_29c);
                    GetApp()->game->level->ChangeState(6, 10);
                    unknown_2a2 = 1;
                    app8 = GetApp();
                  release_hack_key:;
                    game = app8->game;
                    key = KEY_0;
                    game->QueueKeyRelease(key);
                  }
                } else {
                  if (helpers->GetAppInstance()->game->level->hacking == NULL) {
                    new_hacking = new HackingGame();
                    GetApp()->game->level->hacking = new_hacking;
                  }
                  GetApp()->game->level->hacking->SetUpSprites();
                  GetApp()->game->level->hacking->Start(unknown_29e, unknown_2a0, this, unknown_29c);
                  GetApp()->game->level->ChangeState(6, 10);
                  unknown_2a2 = 1;
                  app8 = GetApp();
                  goto release_hack_key;
                }
              }
            }
          }
        }
      } else {
        this->true_value = 0;
      }
    } else {
      radius = 0x140000;
      unknown_1f8 = 0;
      this->true_value = 0;
      GetApp()->game->level->player->SetUseTarget(this->true_value, this);
      goto check_hint;
    }
  } else {
  check_hint:;
    if (this->true_value != 0) {
      goto check_keys;
    }
  }
  is_moving = 0;
  return 0;
}

VendingMachine::~VendingMachine() {
  list.count = 0;
  unknown_1a8.index = 0;
  list_2.count = 0;
  unknown_1bc.index = 0;
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  Array_Destruct((int)this + 608, (int)this + 512, -12, (int)PointSlot_Destroy);
  list_2.Destroy2(0);
  ((Array *)((int)this + 444))->DestroyAlternate(0);
  ((Array *)((int)this + 424))->DestroyAlternate(0);
  list.Destroy2(0);
  Array_Destruct((int)this + 396, (int)this + 316, -4, (int)String_Destroy);
}

// Pays for the highlighted item in the vending machine and hands it to the player.
void CircusOfValue::BuySelected() {
  unsigned int item_type;
  Shop *shop;
  ShopItemInfo *item_info;
  int price;
  BrewHelpers *helpers;
  unsigned short grenade_reserve;
  int grenade_total;
  unsigned char grenade_pack;
  Shop *grenade_shop;
  unsigned short *clamped_ammo;
  unsigned short *ammo;
  unsigned short pistol_reserve_3;
  short total_ammo;
  unsigned char pistol_pack_3;
  Shop *pistol_shop_3;
  App *app;
  unsigned short pistol_reserve_2;
  unsigned char pistol_pack_2;
  Shop *pistol_shop_2;
  unsigned short pistol_reserve;
  unsigned char pistol_pack;
  Shop *pistol_shop;
  unsigned short machine_gun_reserve_3;
  unsigned char machine_gun_pack_3;
  Shop *machine_gun_shop_3;
  App *app2;
  unsigned short machine_gun_reserve_2;
  unsigned char machine_gun_pack_2;
  Shop *machine_gun_shop_2;
  unsigned short machine_gun_reserve;
  unsigned char machine_gun_pack;
  Shop *machine_gun_shop;
  BrewHelpers *helpers2;
  unsigned short shotgun_reserve_3;
  int shotgun_total_3;
  unsigned char shotgun_pack_3;
  Shop *shotgun_shop_3;
  App *app3;
  BrewHelpers *helpers3;
  unsigned short shotgun_reserve_2;
  int shotgun_total_2;
  unsigned char shotgun_pack_2;
  Shop *shotgun_shop_2;
  BrewHelpers *helpers4;
  unsigned short shotgun_reserve;
  int shotgun_total;
  unsigned char shotgun_pack;
  Shop *shotgun_shop;
  int health_gain;
  int inventory;
  int use_tonic_bonus;
  Entity *machine;
  short selected;
  App *app4;
  Shop *paid_shop;
  unsigned short max_ammo;
  unsigned short ammo_bought;

  GetApp();
  if (this->shop->machine->GetItemVisible((Quad *)this->shop->selected_index) == NULL) {
    return;
  }
  item_type = this->shop->machine->GetItemType((Quad *)this->shop->selected_index);
  shop = this->shop;
  item_info = (ShopItemInfo *)((int)shop + 187 * item_type * 8);
  if (AT(unsigned char, shop->machine, 674) == 2) {
    price = item_info->hacked_price;
  } else {
    price = item_info->price;
  }
  switch (item_type) {
  default:
    break;
  case 5:
    if (((GeneSlots *)(Inventory *)((int)shop->player + 320))->AddFirstAidKit() == 0) {
      break;
    }
    Inventory_SpendDollars((Inventory *)((int)this->shop->player + 320), price);
    machine = this->shop->machine;
    selected = this->shop->selected_index;
    AT(short *, machine, 448)[selected] = machine->GetItemStock((Quad *)selected) - 1;
    break;
  case 6:
    if (((GeneSlots *)(Inventory *)((int)shop->player + 320))->AddEveHypo() == 0) {
      break;
    }
    Inventory_SpendDollars((Inventory *)((int)this->shop->player + 320), price);
    machine = this->shop->machine;
    selected = this->shop->selected_index;
    AT(short *, machine, 448)[selected] = machine->GetItemStock((Quad *)selected) - 1;
    break;
  case 1:
    health_gain = GetApp()->game->level->values->large_hypo_amount;
  add_health:;
    inventory = (int)this->shop->player + 320;
    use_tonic_bonus = 0;
  apply_health:;
    ((GeneSlots *)inventory)->ChangeHealth(health_gain, use_tonic_bonus);
    Inventory_SpendDollars((Inventory *)((int)this->shop->player + 320), price);
    machine = this->shop->machine;
    selected = this->shop->selected_index;
    AT(short *, machine, 448)[selected] = machine->GetItemStock((Quad *)selected) - 1;
    break;
  case 4:
    health_gain = GetApp()->game->level->values->small_hypo_amount;
    goto add_health;
  case 3:
    use_tonic_bonus = 1;
    health_gain = GetApp()->game->level->values->drink_health_amount;
    inventory = (int)this->shop->player + 320;
    goto apply_health;
  case 17:
    shop->player->auto_hack_tools = *(unsigned short *)&shop->player->auto_hack_tools + 1;
    Inventory_SpendDollars((Inventory *)((int)this->shop->player + 320), price);
    machine = this->shop->machine;
    selected = this->shop->selected_index;
    AT(short *, machine, 448)[selected] = machine->GetItemStock((Quad *)selected) - 1;
    break;
  case 2:
    ((GeneSlots *)((int)this->shop->player + 320))->ChangeHealth(GetApp()->game->level->values->meal_health_amount, 1);
    ((GeneSlots *)((int)this->shop->player + 320))->AddEve(GetApp()->game->level->values->meal_eve_amount);
    Inventory_SpendDollars((Inventory *)((int)this->shop->player + 320), price);
    machine = this->shop->machine;
    selected = this->shop->selected_index;
    AT(short *, machine, 448)[selected] = machine->GetItemStock((Quad *)selected) - 1;
    break;
  case 13:
    pistol_reserve = GetApp()->game->level->player->inventory.pistol_ammo;
    total_ammo = (short)(pistol_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->clip);
    pistol_pack = *(signed char *)&GetApp()->game->level->values->pistol_ammo_pickup;
    pistol_shop = this->shop;
    if (pistol_pack + total_ammo > GetApp()->game->level->values->pistol_ammo_max) {
      clamped_ammo = (unsigned short *)&pistol_shop->player->pistol_ammo;
      max_ammo = GetApp()->game->level->values->pistol_ammo_max;
    fill_to_max:;
      *(short *)clamped_ammo = max_ammo - (unsigned short)total_ammo + *clamped_ammo;
    } else {
      ammo = (unsigned short *)&pistol_shop->player->pistol_ammo;
      app = GetApp();
    add_pistol_pack:;
      ammo_bought = app->game->level->values->pistol_ammo_pickup;
    add_pack:;
      *(short *)ammo = ammo_bought + *ammo;
    }
    Inventory_SpendDollars((Inventory *)((int)this->shop->player + 320), price);
    machine = this->shop->machine;
    selected = this->shop->selected_index;
    AT(short *, machine, 448)[selected] = machine->GetItemStock((Quad *)selected) - 1;
    break;
  case 14:
    pistol_reserve_2 = GetApp()->game->level->player->inventory.pistol_special_ammo;
    total_ammo = (short)(pistol_reserve_2 + *(unsigned short *)&GetApp()->game->level->player->pistol->third_clip);
    pistol_pack_2 = *(signed char *)&GetApp()->game->level->values->pistol_ammo_pickup;
    pistol_shop_2 = this->shop;
    if (pistol_pack_2 + total_ammo > GetApp()->game->level->values->pistol_special_ammo_max) {
      clamped_ammo = (unsigned short *)&pistol_shop_2->player->pistol_ammo_2;
      max_ammo = GetApp()->game->level->values->pistol_special_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&pistol_shop_2->player->pistol_ammo_2;
    app = GetApp();
    goto add_pistol_pack;
  case 15:
    pistol_reserve_3 = GetApp()->game->level->player->inventory.pistol_piercing_ammo;
    total_ammo = (short)(pistol_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->pistol->second_clip);
    pistol_pack_3 = *(signed char *)&GetApp()->game->level->values->pistol_ammo_pickup;
    pistol_shop_3 = this->shop;
    if (pistol_pack_3 + total_ammo > GetApp()->game->level->values->pistol_piercing_ammo_max) {
      clamped_ammo = (unsigned short *)&pistol_shop_3->player->pistol_ammo_3;
      max_ammo = GetApp()->game->level->values->pistol_piercing_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&pistol_shop_3->player->pistol_ammo_3;
    app = GetApp();
    goto add_pistol_pack;
  case 7:
    helpers4 = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_reserve = helpers4->GetAppInstance()->game->level->player->inventory.shotgun_ammo;
      shotgun_total = (short)(shotgun_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->clip);
    } else {
      shotgun_total = helpers4->GetAppInstance()->game->level->player->inventory.shotgun_ammo;
    }
    shotgun_pack = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_pickup;
    total_ammo = (short)shotgun_total;
    shotgun_shop = this->shop;
    if (shotgun_pack + shotgun_total > GetApp()->game->level->values->shotgun_ammo_max) {
      clamped_ammo = (unsigned short *)&shotgun_shop->player->shotgun_ammo;
      max_ammo = GetApp()->game->level->values->shotgun_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&shotgun_shop->player->shotgun_ammo;
    app3 = GetApp();
  add_shotgun_pack:;
    ammo_bought = app3->game->level->values->shotgun_ammo_pickup;
    goto add_pack;
  case 8:
    helpers3 = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_reserve_2 = helpers3->GetAppInstance()->game->level->player->inventory.shotgun_second_ammo;
      shotgun_total_2 =
          (short)(shotgun_reserve_2 + *(unsigned short *)&GetApp()->game->level->player->shotgun->second_clip);
    } else {
      shotgun_total_2 = helpers3->GetAppInstance()->game->level->player->inventory.shotgun_second_ammo;
    }
    shotgun_pack_2 = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_pickup;
    total_ammo = (short)shotgun_total_2;
    shotgun_shop_2 = this->shop;
    if (shotgun_pack_2 + shotgun_total_2 > GetApp()->game->level->values->shotgun_second_ammo_max) {
      clamped_ammo = (unsigned short *)&shotgun_shop_2->player->shotgun_ammo_2;
      max_ammo = GetApp()->game->level->values->shotgun_second_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&shotgun_shop_2->player->shotgun_ammo_2;
    app3 = GetApp();
    goto add_shotgun_pack;
  case 9:
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_reserve_3 = helpers2->GetAppInstance()->game->level->player->inventory.shotgun_third_ammo;
      shotgun_total_3 =
          (short)(shotgun_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->shotgun->third_clip);
    } else {
      shotgun_total_3 = helpers2->GetAppInstance()->game->level->player->inventory.shotgun_third_ammo;
    }
    shotgun_pack_3 = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_pickup;
    total_ammo = (short)shotgun_total_3;
    shotgun_shop_3 = this->shop;
    if (shotgun_pack_3 + shotgun_total_3 > GetApp()->game->level->values->shotgun_third_ammo_max) {
      clamped_ammo = (unsigned short *)&shotgun_shop_3->player->shotgun_ammo_3;
      max_ammo = GetApp()->game->level->values->shotgun_third_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&shotgun_shop_3->player->shotgun_ammo_3;
    app3 = GetApp();
    goto add_shotgun_pack;
  case 10:
    machine_gun_reserve = GetApp()->game->level->player->inventory.machine_gun_ammo;
    total_ammo = (short)(machine_gun_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->clip);
    machine_gun_pack = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_pickup;
    machine_gun_shop = this->shop;
    if (machine_gun_pack + total_ammo > GetApp()->game->level->values->machine_gun_ammo_max) {
      clamped_ammo = (unsigned short *)&machine_gun_shop->player->machine_gun_ammo;
      max_ammo = GetApp()->game->level->values->machine_gun_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&machine_gun_shop->player->machine_gun_ammo;
    app2 = GetApp();
  add_machine_gun_pack:;
    ammo_bought = app2->game->level->values->machine_gun_ammo_pickup;
    goto add_pack;
  case 11:
    machine_gun_reserve_2 = GetApp()->game->level->player->inventory.machine_gun_piercing_rounds;
    total_ammo =
        (short)(machine_gun_reserve_2 + *(unsigned short *)&GetApp()->game->level->player->machine_gun->second_clip);
    machine_gun_pack_2 = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_pickup;
    machine_gun_shop_2 = this->shop;
    if (machine_gun_pack_2 + total_ammo > GetApp()->game->level->values->max_machine_gun_ammo_2) {
      clamped_ammo = (unsigned short *)&machine_gun_shop_2->player->machine_gun_ammo_2;
      max_ammo = GetApp()->game->level->values->max_machine_gun_ammo_2;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&machine_gun_shop_2->player->machine_gun_ammo_2;
    app2 = GetApp();
    goto add_machine_gun_pack;
  case 12:
    machine_gun_reserve_3 = GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
    total_ammo =
        (short)(machine_gun_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip);
    machine_gun_pack_3 = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_pickup;
    machine_gun_shop_3 = this->shop;
    if (machine_gun_pack_3 + total_ammo > GetApp()->game->level->values->max_machine_gun_ammo_3) {
      clamped_ammo = (unsigned short *)&machine_gun_shop_3->player->machine_gun_ammo_3;
      max_ammo = GetApp()->game->level->values->max_machine_gun_ammo_3;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&machine_gun_shop_3->player->machine_gun_ammo_3;
    app2 = GetApp();
    goto add_machine_gun_pack;
  case 16:
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->player->grenade_launcher != NULL) {
      grenade_reserve = helpers->GetAppInstance()->game->level->player->inventory.grenade_ammo;
      grenade_total =
          (short)(grenade_reserve + *(unsigned short *)&GetApp()->game->level->player->grenade_launcher->clip);
    } else {
      grenade_total = helpers->GetAppInstance()->game->level->player->inventory.grenade_ammo;
    }
    grenade_pack = *(signed char *)&GetApp()->game->level->values->grenade_ammo_pickup;
    total_ammo = (short)grenade_total;
    grenade_shop = this->shop;
    if (grenade_pack + grenade_total > GetApp()->game->level->values->grenade_ammo_max) {
      clamped_ammo = (unsigned short *)&grenade_shop->player->grenade_ammo;
      max_ammo = GetApp()->game->level->values->grenade_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&grenade_shop->player->grenade_ammo;
    ammo_bought = GetApp()->game->level->values->grenade_ammo_pickup;
    goto add_pack;
  case 0:
    break;
  }
  app4 = GetApp();
  app4->game->sound->Play(2);
  if (item_type - 7 <= 9) {
    paid_shop = this->shop;
    ((Player *)paid_shop->player)->UpdateWeapons();
  }
  this->shop->ShowItemText(this->shop->selected_index);
}

void CircusOfValue::Draw(int unused_value) {
  int dollar_text;
  char digits[100];
  int digits_name;
  int dollar_pointer;
  App *app;
  int screen_width;
  App *app2;
  int screen_height;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app3;
  int prompt_y;
  App *app4;
  int scaled_arrow_y;
  App *app5;
  int scaled_arrow_x;
  short dollars;
  RayHit *format;
  App *app6;
  int scaled_digit_y;
  App *app7;
  int scaled_digit_x;
  int digit;
  App *app8;
  int scaled_up_y;
  App *app9;
  App *app10;
  int scaled_down_y;
  App *app11;
  int old_text;

  if (shop->arrow_sprite == NULL) {
    return;
  }
  app = GetApp();
  screen_width = app->game->engine->renderer->GetWidth();
  app2 = GetApp();
  screen_height = app2->game->engine->renderer->GetHeight();
  helpers = (BrewHelpers *)GET_HELPER();
  if (AT(unsigned char, shop->machine, 674) != 2) {
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (helpers->GetAppInstance()->game->level_number == 2) {
      if (helpers2->GetAppInstance()->game->level->level_view != 0) {
        app3 = GetApp();
        app3->game->text->DrawText("Hack (LSK)", 10, screen_height - 15, 10, 0);
      }
    } else {
      app3 = helpers2->GetAppInstance();
      app3->game->text->DrawText("Hack (LSK)", 10, screen_height - 15, 10, 0);
    }
  } else {
    helpers->GetAppInstance()->game->text->DrawText("HACKED", 10, screen_height - 15, 10, 0);
    GetApp()->game->text->ClearGreyedOut();
  }
  prompt_y = screen_height - 15;
  GetApp()->game->text->DrawText("Buy (OK)", 0, prompt_y, 10, 1);
  GetApp()->game->text->DrawText("Close (RSK)", screen_width - 68, prompt_y, 10, 0);
  shop->arrow_sprite->SetSize(0, 0, 0x370000, 0x220000);
  shop->arrow_sprite->SetTextureRect(0, 0, 0x380000, 0x220000);
  shop->arrow_sprite->is_blended = 1;
  app4 = GetApp();
  scaled_arrow_y = 20 * app4->game->engine->renderer->GetHeight();
  app5 = GetApp();
  scaled_arrow_x = 175 * app5->game->engine->renderer->GetWidth();
  Sprite_SetPosition(shop->arrow_sprite,
                     ((int)(scaled_arrow_x + ((unsigned int)(scaled_arrow_x >> 31) >> 24)) >> 8) * 0x10000,
                     ((int)(scaled_arrow_y + ((unsigned int)(scaled_arrow_y >> 31) >> 24)) >> 8) * 0x10000);
  shop->arrow_sprite->SpriteRender(0);
  dollars = shop->player->dollars;
  if (dollars < 10) {
    SPRINTF(&dollar_text, "000%d", dollars);
  } else if (dollars < 100) {
    SPRINTF(&dollar_text, "00%d", dollars);
  } else {
    format = (RayHit *)GET_HELPER()->sprintf;
    if (dollars < 1000) {
      ((Function)format)(&dollar_text, "0%d", dollars);
    } else {
      ((Function)format)(&dollar_text, "%d", dollars);
    }
  }
  dollar_pointer = (int)&dollar_text;
  String_CreateFromTextRef((String *)&digits_name, (ImageSource *)&dollar_pointer, NULL);
  STRCPY(digits, ((String *)&digits_name)->GetText());
  digit = 0;
  do {
    app6 = GetApp();
    scaled_digit_y = app6->game->engine->renderer->GetHeight() * 32;
    app7 = GetApp();
    scaled_digit_x = 183 * app7->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawTextShadowed(
        digits[digit], ((int)(scaled_digit_x + ((unsigned int)(scaled_digit_x >> 31) >> 24)) >> 8) + digit * 12 - 1,
        (int)(scaled_digit_y + ((unsigned int)(scaled_digit_y >> 31) >> 24)) >> 8, 17, NULL);
    digit = (short)(digit + 1);
  } while (digit < 4);
  DrawOwnedCount();
  if (shop->selected_index > 0) {
    shop->arrow_sprite->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0xff0000);
    shop->arrow_sprite->SetSize(0, 0, 0xd0000, 0xd0000);
    app8 = GetApp();
    scaled_up_y = 130 * app8->game->engine->renderer->GetHeight();
    app9 = GetApp();
    Sprite_SetPosition(shop->arrow_sprite, (app9->game->renderer->GetWidth() - 20) << 16,
                       ((int)(scaled_up_y + ((unsigned int)(scaled_up_y >> 31) >> 24)) >> 8) + 1 << 16);
    shop->arrow_sprite->is_blended = 1;
    shop->arrow_sprite->SpriteRender(0);
  }
  if (AT(short, shop->machine, 484) - 1 > shop->selected_index) {
    shop->arrow_sprite->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0xff0000);
    shop->arrow_sprite->SetSize(0, 0, 0xd0000, 0xd0000);
    app10 = GetApp();
    scaled_down_y = 132 * app10->game->engine->renderer->GetHeight();
    app11 = GetApp();
    Sprite_SetPosition(shop->arrow_sprite, (app11->game->renderer->GetWidth() - 20) << 16,
                       ((int)(scaled_down_y + ((unsigned int)(scaled_down_y >> 31) >> 24)) >> 8) + 97 << 16);
    shop->arrow_sprite->is_blended = 1;
    shop->arrow_sprite->SpriteRender(0);
  }
  old_text = digits_name;
  FREE(old_text);
}

void CircusOfValue::DrawOwnedCount() {
  char text[28];
  Quad *item_type;
  App *app;
  int scaled_x;
  App *app2;
  int scaled_y;
  int grenade_loaded;
  unsigned char pistol_max_3;
  unsigned char pistol_max_2;
  unsigned char pistol_max;
  unsigned char machine_gun_max_3;
  unsigned char machine_gun_max_2;
  unsigned char machine_gun_max;
  int shotgun_loaded_3;
  int shotgun_loaded_2;
  int shotgun_loaded;

  item_type = (Quad *)shop->machine->GetItemType((Quad *)shop->selected_index);
  SPRINTF(text, "You Have : ");
  app = GetApp();
  scaled_x = 60 * app->game->engine->renderer->GetWidth();
  app2 = GetApp();
  scaled_y = 30 * app2->game->engine->renderer->GetHeight();
  switch ((int)item_type - 5) {
  default:
    SPRINTF(text, "%s", text);
    break;
  case 0:
    SPRINTF(text, "%s%d/7", text, shop->player->first_aid_kits);
    break;
  case 1:
    SPRINTF(text, "%s%d/7", text, shop->player->eve_hypos);
    break;
  case 12:
    SPRINTF(text, "%s%d/5", text, shop->player->auto_hack_tools);
    break;
  case 8:
    pistol_max = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
    SPRINTF(text, "%s%d/%d", text, GetApp()->game->level->player->pistol->clip + shop->player->pistol_ammo, pistol_max);
    break;
  case 9:
    pistol_max_2 = *(signed char *)&GetApp()->game->level->values->pistol_special_ammo_max;
    SPRINTF(text, "%s%d/%d", text, GetApp()->game->level->player->pistol->second_clip + shop->player->pistol_ammo_2,
            pistol_max_2);
    break;
  case 10:
    pistol_max_3 = *(signed char *)&GetApp()->game->level->values->pistol_piercing_ammo_max;
    SPRINTF(text, "%s%d/%d", text, GetApp()->game->level->player->pistol->third_clip + shop->player->pistol_ammo_3,
            pistol_max_3);
    break;
  case 2:
    shotgun_loaded = 0;
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_loaded = GetApp()->game->level->player->shotgun->clip;
    }
    SPRINTF(text, "%s%d/%d", text, shop->player->shotgun_ammo + shotgun_loaded,
            GetApp()->game->level->values->shotgun_ammo_max);
    break;
  case 3:
    shotgun_loaded_2 = 0;
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_loaded_2 = GetApp()->game->level->player->shotgun->second_clip;
    }
    SPRINTF(text, "%s%d/%d", text, shop->player->shotgun_ammo_2 + shotgun_loaded_2,
            GetApp()->game->level->values->shotgun_second_ammo_max);
    break;
  case 4:
    shotgun_loaded_3 = 0;
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_loaded_3 = GetApp()->game->level->player->shotgun->third_clip;
    }
    SPRINTF(text, "%s%d/%d", text, shop->player->shotgun_ammo_3 + shotgun_loaded_3,
            GetApp()->game->level->values->shotgun_third_ammo_max);
    break;
  case 5:
    machine_gun_max = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
    SPRINTF(text, "%s%d/%d", text, GetApp()->game->level->player->machine_gun->clip + shop->player->machine_gun_ammo,
            machine_gun_max);
    break;
  case 6:
    machine_gun_max_2 = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_2;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->machine_gun->third_clip + shop->player->machine_gun_ammo_2,
            machine_gun_max_2);
    break;
  case 7:
    machine_gun_max_3 = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->machine_gun->second_clip + shop->player->machine_gun_ammo_3,
            machine_gun_max_3);
    break;
  case 11:
    grenade_loaded = 0;
    if (GetApp()->game->level->player->grenade_launcher != NULL) {
      grenade_loaded = GetApp()->game->level->player->grenade_launcher->clip;
    }
    SPRINTF(text, "%s%d/%d", text, shop->player->grenade_ammo + grenade_loaded,
            GetApp()->game->level->values->grenade_ammo_max);
    break;
  }
  GetApp()->game->text->DrawText(text, (short)((int)(scaled_x + ((unsigned int)(scaled_x >> 31) >> 24)) >> 8),
                                 (short)((int)(scaled_y + ((unsigned int)(scaled_y >> 31) >> 24)) >> 8), 10, 0);
}

// Takes things off the shop shelf once the player can't carry any more of them.
void CircusOfValue::HideFullItems(int unused_index, Entity *unused_machine, int unused_value) {
  Shop *shop;
  int i;
  short item_type;
  VendingMachine *item;
  BrewHelpers *helpers;
  short grenade_reserve;
  short grenade_loaded;
  Shop *current_shop;
  short pistol_reserve_3;
  short pistol_loaded_3;
  short pistol_reserve_2;
  short pistol_loaded_2;
  short pistol_reserve;
  short pistol_loaded;
  short machine_gun_reserve_3;
  short machine_gun_loaded_3;
  short machine_gun_reserve_2;
  short machine_gun_loaded_2;
  short machine_gun_reserve;
  short machine_gun_loaded;
  BrewHelpers *helpers2;
  short shotgun_reserve_3;
  short shotgun_loaded_3;
  BrewHelpers *helpers3;
  short shotgun_reserve_2;
  short shotgun_loaded_2;
  BrewHelpers *helpers4;
  short shotgun_reserve;
  short shotgun_loaded;

  for (i = 0; AT(short, (shop = this->shop)->machine, 484) > i; i = (short)(i + 1)) {
    item_type = AT(short *, shop->machine, 428)[i];
    item = (VendingMachine *)(AT(ProductList, shop->machine, 404).items + i * 4);
    if (AT(Quad *, item, 0) != NULL) {
      switch (item_type - 5) {
      default:
        break;
      case 0:
        if (shop->player->first_aid_kits < 7) {
          break;
        }
      hide_item:;
        AT(Quad *, item, 0) = NULL;
        break;
      case 1:
        if (shop->player->eve_hypos < 7) {
          break;
        }
        goto hide_item;
      case 12:
        if (shop->player->auto_hack_tools < 5) {
          break;
        }
        goto hide_item;
      case 8:
        pistol_reserve = this->shop->player->pistol_ammo;
        pistol_loaded = GetApp()->game->level->player->pistol->clip;
        if (pistol_loaded + pistol_reserve < GetApp()->game->level->values->pistol_ammo_max) {
          break;
        }
      hide_ammo:;
        current_shop = this->shop;
      hide_ammo_no_gun:;
        item = (VendingMachine *)(AT(ProductList, current_shop->machine, 404).items + i * 4);
        goto hide_item;
      case 9:
        pistol_reserve_2 = this->shop->player->pistol_ammo_2;
        pistol_loaded_2 = GetApp()->game->level->player->pistol->third_clip;
        if (pistol_loaded_2 + pistol_reserve_2 >= GetApp()->game->level->values->pistol_special_ammo_max) {
          goto hide_ammo;
        }
        break;
      case 10:
        pistol_reserve_3 = this->shop->player->pistol_ammo_3;
        pistol_loaded_3 = GetApp()->game->level->player->pistol->second_clip;
        if (pistol_loaded_3 + pistol_reserve_3 >= GetApp()->game->level->values->pistol_piercing_ammo_max) {
          goto hide_ammo;
        }
        break;
      case 2:
        helpers4 = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->level->player->shotgun != NULL) {
          shotgun_reserve = this->shop->player->shotgun_ammo;
          shotgun_loaded = helpers4->GetAppInstance()->game->level->player->shotgun->clip;
          if (shotgun_loaded + shotgun_reserve >= GetApp()->game->level->values->shotgun_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = this->shop;
          if (helpers4->GetAppInstance()->game->level->values->shotgun_ammo_max <= current_shop->player->shotgun_ammo) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      case 3:
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->level->player->shotgun != NULL) {
          shotgun_reserve_2 = this->shop->player->shotgun_ammo_2;
          shotgun_loaded_2 = helpers3->GetAppInstance()->game->level->player->shotgun->second_clip;
          if (shotgun_loaded_2 + shotgun_reserve_2 >= GetApp()->game->level->values->shotgun_second_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = this->shop;
          if (helpers3->GetAppInstance()->game->level->values->shotgun_second_ammo_max <=
              current_shop->player->shotgun_ammo_2) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      case 4:
        helpers2 = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->level->player->shotgun != NULL) {
          shotgun_reserve_3 = this->shop->player->shotgun_ammo_3;
          shotgun_loaded_3 = helpers2->GetAppInstance()->game->level->player->shotgun->third_clip;
          if (shotgun_loaded_3 + shotgun_reserve_3 >= GetApp()->game->level->values->shotgun_third_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = this->shop;
          if (helpers2->GetAppInstance()->game->level->values->shotgun_third_ammo_max <=
              current_shop->player->shotgun_ammo_3) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      case 5:
        machine_gun_reserve = this->shop->player->machine_gun_ammo;
        machine_gun_loaded = GetApp()->game->level->player->machine_gun->clip;
        if (machine_gun_loaded + machine_gun_reserve >= GetApp()->game->level->values->machine_gun_ammo_max) {
          goto hide_ammo;
        }
        break;
      case 6:
        machine_gun_reserve_2 = this->shop->player->machine_gun_ammo_2;
        machine_gun_loaded_2 = GetApp()->game->level->player->machine_gun->second_clip;
        if (machine_gun_loaded_2 + machine_gun_reserve_2 >= GetApp()->game->level->values->max_machine_gun_ammo_2) {
          goto hide_ammo;
        }
        break;
      case 7:
        machine_gun_reserve_3 = this->shop->player->machine_gun_ammo_3;
        machine_gun_loaded_3 = GetApp()->game->level->player->machine_gun->third_clip;
        if (machine_gun_loaded_3 + machine_gun_reserve_3 >= GetApp()->game->level->values->max_machine_gun_ammo_3) {
          goto hide_ammo;
        }
        break;
      case 11:
        helpers = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->level->player->grenade_launcher != NULL) {
          grenade_reserve = this->shop->player->grenade_ammo;
          grenade_loaded = helpers->GetAppInstance()->game->level->player->grenade_launcher->clip;
          if (grenade_loaded + grenade_reserve >= GetApp()->game->level->values->grenade_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = this->shop;
          if (helpers->GetAppInstance()->game->level->values->grenade_ammo_max <= current_shop->player->grenade_ammo) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      }
    }
  }
}

void CircusOfValue::HideUnaffordable() {
  short money;
  Entity *machine;
  int i;
  Entity *stock_machine;
  int index;
  Entity *locked_machine;
  int j;
  int *is_hack_only;
  VendingMachine *locked_item;
  short stock;
  ShopItemInfo *item_info;
  VendingMachine *hidden_item;
  VendingMachine *shown_item;
  int unused_value;

  money = shop->player->dollars;
  for (i = 0; AT(short, (machine = shop->machine), 484) > i; i = (short)(i + 1)) {
    item_info = (ShopItemInfo *)((int)shop + 187 * AT(short *, machine, 428)[i] * 8);
    if (AT(unsigned char, machine, 674) == 2) {
      if (item_info->hacked_price > money) {
        hidden_item = (VendingMachine *)(AT(ProductList, machine, 404).items + i * 4);
        AT(Quad *, hidden_item, 0) = NULL;
      } else {
        shown_item = (VendingMachine *)(AT(ProductList, machine, 404).items + i * 4);
        AT(Quad *, shown_item, 0) = (Quad *)1;
      }
    } else if (item_info->price > money) {
      hidden_item = (VendingMachine *)(AT(ProductList, machine, 404).items + i * 4);
      AT(Quad *, hidden_item, 0) = NULL;
    } else {
      shown_item = (VendingMachine *)(AT(ProductList, machine, 404).items + i * 4);
      AT(Quad *, shown_item, 0) = (Quad *)1;
    }
  }
  index = 0;
  while (AT(short, (stock_machine = shop->machine), 484) > index) {
    stock = AT(short *, stock_machine, 448)[index];
    if (stock < 1) {
      stock_machine = (VendingMachine *)(AT(ProductList, stock_machine, 404).items + index * 4);
    }
    index = (short)(index + 1);
    if (stock >= 1) {
      continue;
    }
    AT(Quad *, stock_machine, 0) = NULL;
  }
  for (j = 0; AT(short, (locked_machine = shop->machine), 484) > j; j = (short)(j + 1)) {
    is_hack_only = (int *)(AT(ProductList, locked_machine, 464).items + j * 4);
    if (*is_hack_only != 0) {
      locked_item = (VendingMachine *)(AT(ProductList, locked_machine, 404).items + j * 4);
      if (AT(unsigned char, locked_machine, 674) != 2) {
        AT(Quad *, locked_item, 0) = NULL;
      }
    }
  }
  HideFullItems(j, locked_machine, unused_value);
}

void PowerToThePeople::Draw(int unused_value) {
  char message[152];
  App *app;
  int screen_width;
  App *app2;
  int screen_height;
  App *app3;
  int scaled_text_x;
  App *app4;
  int engine_height;
  int scaled_text_y;
  int prompt_y;
  App *app5;
  int scaled_up_y;
  App *app6;
  App *app7;
  int scaled_down_y;
  App *app8;

  app = GetApp();
  screen_width = app->game->engine->renderer->GetWidth();
  app2 = GetApp();
  screen_height = app2->game->engine->renderer->GetHeight();
  app3 = GetApp();
  scaled_text_x = app3->game->engine->renderer->GetWidth() * 65;
  app4 = GetApp();
  engine_height = app4->game->engine->renderer->GetHeight();
  scaled_text_y = engine_height * 16 - engine_height;
  SPRINTF(message, "Select An Upgrade. (This machine will be disabled after the upgrade is applied.)");
  GetApp()->game->text->SetFontStyle(10);
  GetApp()->game->text->WrapText(message, 160);
  GetApp()->game->text->DrawAllLines((short)((int)(scaled_text_x + ((unsigned int)(scaled_text_x >> 31) >> 24)) >> 8),
                                     (short)((int)(scaled_text_y + ((unsigned int)(scaled_text_y >> 31) >> 24)) >> 8),
                                     10, 0);
  prompt_y = screen_height - 15;
  GetApp()->game->text->DrawText("Select (OK)", 0, prompt_y, 10, 1);
  GetApp()->game->text->DrawText("Close (RSK)", screen_width - 68, prompt_y, 10, 0);
  if (shop->selected_index > 0) {
    shop->arrow_sprite->SetTextureRect(0x110000, 0xf20000, 0x1e0000, 0xff0000);
    shop->arrow_sprite->SetSize(0, 0, 0xd0000, 0xd0000);
    app5 = GetApp();
    scaled_up_y = 130 * app5->game->engine->renderer->GetHeight();
    app6 = GetApp();
    Sprite_SetPosition(shop->arrow_sprite, (app6->game->renderer->GetWidth() - 20) << 16,
                       ((int)(scaled_up_y + ((unsigned int)(scaled_up_y >> 31) >> 24)) >> 8) + 1 << 16);
    shop->arrow_sprite->is_blended = 1;
    shop->arrow_sprite->SpriteRender(0);
  }
  if (AT(short, shop->machine, 484) - 1 > shop->selected_index) {
    shop->arrow_sprite->SetTextureRect(0x200000, 0xf20000, 0x2d0000, 0xff0000);
    shop->arrow_sprite->SetSize(0, 0, 0xd0000, 0xd0000);
    app7 = GetApp();
    scaled_down_y = 132 * app7->game->engine->renderer->GetHeight();
    app8 = GetApp();
    Sprite_SetPosition(shop->arrow_sprite, (app8->game->renderer->GetWidth() - 20) << 16,
                       ((int)(scaled_down_y + ((unsigned int)(scaled_down_y >> 31) >> 24)) >> 8) + 97 << 16);
    shop->arrow_sprite->is_blended = 1;
    shop->arrow_sprite->SpriteRender(0);
  }
}

void PowerToThePeople::HideMissingWeapons() {
  int i;

  for (i = 0; AT(short, shop->machine, 484) > i; i = (short)(i + 1)) {
    switch (AT(short *, shop->machine, 428)[i] - 1) {
    default:
      break;
    case 0:
    case 1:
      if (GetApp()->game->level->player->shotgun != NULL && GetApp()->game->level->player->shotgun->is_owned != 0) {
        break;
      }
      unknown_4 = 0;
      unknown_8 = 0;
      break;
    case 2:
    case 7:
      if (GetApp()->game->level->player->pistol != NULL && GetApp()->game->level->player->pistol->is_owned != 0) {
        break;
      }
      unknown_c = 0;
      unknown_20 = 0;
      break;
    case 3:
    case 4:
      if (GetApp()->game->level->player->machine_gun != NULL &&
          GetApp()->game->level->player->machine_gun->is_owned != 0) {
        break;
      }
      unknown_10 = 0;
      unknown_14 = 0;
      break;
    case 5:
    case 6:
      if (GetApp()->game->level->player->grenade_launcher != NULL &&
          GetApp()->game->level->player->grenade_launcher->is_owned != 0) {
        break;
      }
      unknown_18 = 0;
      unknown_1c = 0;
      break;
    }
  }
}

BrewHelpers *PowerToThePeople::Refresh() {
  App *app;
  Quad *i;
  App *app2;
  int screen_width;
  int description;
  short item_type;
  VendingMachine *item;
  Shop *shop;

  if (unknown_30 != 0) {
    HideMissingWeapons();
    unknown_30 = 0;
    app = GetApp();
    app->game->sound->Play(2);
  }
  for (i = NULL; AT(short, this->shop->machine, 484) > (int)i; i = (Quad *)(short)((int)i + 1)) {
    item_type = AT(short *, this->shop->machine, 428)[(int)i];
    item = (VendingMachine *)(AT(ProductList, this->shop->machine, 404).items + item_type * 4);
    if (AT(Quad *, item, 0) != NULL && *(int *)((int)GetApp()->game->level->player + item_type * 4 + 408) != 0) {
      shop = this->shop;
      shop->machine->RemoveItem(i);
    }
  }
  GetApp()->game->text->SetFontStyle(10);
  app2 = GetApp();
  screen_width = app2->game->engine->renderer->GetWidth();
  description =
      (int)this->shop + 187 * this->shop->machine->GetItemType((Quad *)this->shop->selected_index) * 8 + 10064;
  return GetApp()->game->text->WrapText((char *)description, screen_width - 40);
}

GeneBankScreen::GeneBankScreen(Player *player) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int second_point[2];
    char *file_name;
    int first_point[2];
    int path;
  } together;
  auto &second_point = together.second_point;
  auto &file_name = together.file_name;
  auto &first_point = together.first_point;
  auto &path = together.path;
#else
  int path;
  int first_point[2];
  char *file_name;
  int second_point[2];
#endif
  Vec3 third_point;
  Vec3 fourth_point;
  Sprite *sprite;
  int path_text;
  Sprite *second_sprite;
  int second_path;
  Sprite *third_sprite;
  int third_path;

  *(int *)this = (int)new Sprite(GetApp()->game->engine);
  AT(int, this, 4) = (int)new Sprite(GetApp()->game->engine);
  AT(int, this, 8) = (int)new Sprite(GetApp()->game->engine);
  sprite = (Sprite *)*(int *)this;
  path = 0;
  *first_point = (int)"gene_bank.png";
  first_point[1] = 0;
  file_name = "gene_bank.png";
  ((String *)&path)->AssignLimited((ImageSource *)&file_name, 0);
  if (first_point[1] != 0) {
    operator delete[]((void *)*first_point);
  }
  VCALL(sprite, QUAD_LOAD_TEXTURE)(sprite, &path, 1);
  path_text = path;
  FREE(path_text);
  second_sprite = (Sprite *)AT(int, this, 4);
  String_CreateFromTextC((String *)&path, "dollers_adams_gb.png", NULL);
  VCALL(second_sprite, QUAD_LOAD_TEXTURE)(second_sprite, &path, 1);
  second_path = path;
  FREE(second_path);
  third_sprite = (Sprite *)AT(int, this, 8);
  String_CreateFromTextC((String *)&path, "vc_lil_sis_pipes.png", NULL);
  VCALL(third_sprite, QUAD_LOAD_TEXTURE)(third_sprite, &path, 0);
  third_path = path;
  FREE(third_path);
  AT(int, *(int *)this, 184) = 1;
  AT(int, AT(int, this, 4), 184) = 1;
  AT(int, AT(int, this, 8), 184) = 1;
  AT(int, this, 32) = 0;
  AT(unsigned char, this, 37) = 0;
  AT(int, this, 40) = 0;
  AT(int, this, 44) = (int)operator new[](16);
  AT(int, AT(int, this, 44), 4) = (int)new SlotList(6);
  *(int *)AT(int, this, 44) = (int)new SlotList(6);
  AT(int, AT(int, this, 44), 8) = (int)new SlotList(6);
  AT(int, AT(int, this, 44), 12) = (int)new SlotList(6);
  AT(int, this, 48) = (int)operator new[](16);
  AT(int, AT(int, this, 48), 4) = (int)new SlotList(6);
  *(int *)AT(int, this, 48) = (int)new SlotList(6);
  AT(int, AT(int, this, 48), 8) = (int)new SlotList(6);
  AT(int, AT(int, this, 48), 12) = (int)new SlotList(6);
  AT(int, this, 52) = (int)operator new[](4);
  *(int *)AT(int, this, 52) = (int)new SlotList(1);
  AT(int, this, 12) = (int)player;
  AT(int, this, 64) = (int)new Quad(GetApp()->game->engine);
  file_name = NULL;
  fourth_point.x = 0xa0000;
  third_point.x = 0xa0000;
  second_point[1] = 0xa0000;
  *first_point = 0;
  first_point[1] = 0;
  *second_point = 0;
  third_point.y = 0;
  third_point.z = 0;
  fourth_point.y = 0xa0000;
  fourth_point.z = 0;
  ((Quad *)AT(int, this, 64))->SetTranslation(0, 0, 0);
  ((Quad *)AT(int, this, 64))->SetColour(0, 0, 0, 0x10000);
  ((Quad *)AT(int, this, 64))->SetCorners((Vec3 *)first_point, (Vec3 *)second_point, &third_point, &fourth_point);
  ((Quad *)AT(int, this, 64))->SetScale(0x1400000, 0xdf0000, 0x10000);
  AT(unsigned char, AT(int, this, 64), 188) = 1;
  AT(int, AT(int, this, 64), 184) = 1;
  LoadTexts();
}

void GeneBankScreen::LoadTexts() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int unused_buffer[3];
    int skipped_text[147];
    char skipped_line[12];
    int bank_file[68];
    int item_file[68];
    char bank_path[28];
    char item_path[28];
  } together;
  auto &unused_buffer = together.unused_buffer;
  auto &skipped_text = together.skipped_text;
  auto &skipped_line = together.skipped_line;
  auto &bank_file = together.bank_file;
  auto &item_file = together.item_file;
  auto &bank_path = together.bank_path;
  auto &item_path = together.item_path;
#else
  char item_path[28];
  char bank_path[28];
  int item_file[68];
  int bank_file[68];
  char skipped_line[12];
  int skipped_text[147];
  int unused_buffer[3];
#endif
  int item_count;
  int i;
  int item;
  int description;
  int bank_count;
  int row;
  int slot;
  int next_slot;

  TextFile_Create((TextFile *)item_file);
  TextFile_Create((TextFile *)bank_file);
  SPRINTF(item_path, "gatherergarden.txt");
  if (((TextFile *)item_file)->Open(item_path) != NULL) {
    item_count = (int)((TextFile *)item_file)->ReadInt();
    for (i = 0; i < (short)item_count; i++) {
      item = (int)this + 135 * i * 4;
      if ((unsigned int)(i - 13) <= 3) {
        ((TextFile *)item_file)->ReadLine((char *)(item + 408), 20);
        ((TextFile *)item_file)->ReadLine((char *)(item + 368), 40);
        description = (int)unused_buffer;
      } else {
        ((TextFile *)item_file)->ReadLine((char *)(item + 408), 20);
        ((TextFile *)item_file)->ReadLine((char *)(item + 368), 40);
        description = item + 68;
      }
      ((TextFile *)item_file)->ReadLine((char *)description, 500);
      ((TextFile *)item_file)->ReadString(skipped_line, 20);
    }
  }
  SPRINTF(bank_path, "gene_bank_text.txt");
  if (((TextFile *)bank_file)->Open(bank_path) != NULL) {
    bank_count = (int)((TextFile *)bank_file)->ReadInt();
    row = 0;
    while (row < (short)bank_count) {
      slot = 13;
      for (;;) {
        ((TextFile *)bank_file)->ReadLine((char *)skipped_text, 20);
        ((TextFile *)bank_file)->ReadLine((char *)skipped_text, 40);
        ((TextFile *)bank_file)->ReadLine((char *)((int)this + 135 * slot * 4 + 68), 500);
        next_slot = slot + 1;
        if (next_slot >= 17) {
          break;
        }
        slot = next_slot;
      }
      row = slot + 2;
    }
  }
  ((TextFile *)bank_file)->Destroy(0);
  ((TextFile *)item_file)->Destroy(0);
}

CircusOfValue::CircusOfValue(Shop *shop) { this->shop = shop; }

GatherersGarden::GatherersGarden(Shop *shop) { unknown_0 = shop; }

// Spends Adam on the highlighted gene upgrade and shows the reward box.
int GatherersGarden::BuySelected() {
  Quad *is_available;
  Quad *item_type;
  int item_offset;
  RewardDialog *no_dialog;
  RewardDialog *dialog;
  App *app;
  App *app2;
  int health;
  int eve;
  App *app3;

  is_available = ((VendingMachine *)AT(int, *(int *)this, 28))->GetItemVisible((Quad *)AT(short, *(int *)this, 10056));
  if (is_available == NULL) {
    return 0;
  }
  item_type =
      (Quad *)((VendingMachine *)AT(int, *(int *)this, 28))->GetItemType((Quad *)AT(short, *(int *)this, 10056));
  ((VendingMachine *)AT(int, *(int *)this, 28))->RemoveItem((Quad *)AT(short, *(int *)this, 10056));
  item_offset = 187 * (int)item_type;
  Item_Spend((Item *)(AT(int, *(int *)this, 52) + 320), *(short *)(*(int *)this + item_offset * 8 + 10604),
             item_offset);
  no_dialog = NULL;
  if (GetApp()->game->level->reward_dialog == NULL) {
    dialog =
        RewardDialog_Create(NULL, (int)SlotScreen_GetItemTrack((char *)this, (unsigned int)item_type), (int)item_type);
    app = GetApp();
  } else {
    if (GetApp()->game->level->reward_dialog != NULL) {
      app2 = GetApp();
      delete app2->game->level->reward_dialog;
      GetApp()->game->level->reward_dialog = no_dialog;
    }
    dialog =
        RewardDialog_Create(NULL, (int)SlotScreen_GetItemTrack((char *)this, (unsigned int)item_type), (int)item_type);
    app = GetApp();
  }
  app->game->level->reward_dialog = dialog;
  GetApp()->game->level->ChangeState(8, 10);
  AT(short, *(int *)this, 10056) = 0;
  AT(short, *(int *)this, 4) = 0;
  AT(short, *(int *)this, 6) = 0;
  if (item_type == NULL) {
    GetApp()->game->level->has_health_upgrade = 1;
    health = GetApp()->game->level->player->inventory.health;
    if (health == 100) {
      (&GetApp()->game->level->player->inventory)->ClampHealth();
    }
  } else if ((int)item_type == 1) {
    GetApp()->game->level->has_eve_upgrade = 1;
    eve = GetApp()->game->level->player->inventory.eve;
    if (eve == 100) {
      (&GetApp()->game->level->player->inventory)->ClampEve();
    }
  }
  app3 = GetApp();
  return app3->game->sound->Play(2);
}

PowerToThePeople::PowerToThePeople(Shop *shop) {
  int index;
  int *flag;

  flag = (int *)((int)this + 48);
  *flag = 1;
  this->shop = shop;
  index = 0;
  do {
    *(int *)((int)this + index * 4 + 4) = 1;
    index = (index + 1) & 255;
  } while (index < 11);
}
