// Vending machines, health stations and gene banks.

#include "bioshock.h"

Shop *Shop_Create(Shop *shop) {
  int file_name;
  int name_parts[3];
  Engine *engine;
  Background2 *background;
  int old_name;
  LootSprite *loot_sprite;
  int old_name2;
  int *money_sprite;
  int old_name3;

  if (shop == NULL) {
    shop = (Shop *)operator_new(54964);
    if (shop == NULL) {
      shop = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    engine = GetApp()->engine;
    shop->unknown_20 = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
    shop->unknown_22 = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer);
    background = (Background2 *)Sprite_Create(NULL, engine);
    shop->background = (Quad *)background;
    String_CreateFromText2((String *)&file_name, "vending_machine.png", NULL);
    VCALL(background, 12)(background, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    *name_parts = *(unsigned short *)&shop->unknown_22 * 0x10000;
    Sprite_SetSize(shop->background, 0, 0, *(unsigned short *)&shop->unknown_20 * 0x10000, *name_parts);
    *name_parts = 0xe10000;
    Sprite_SetTextureRect(shop->background, 0, 0, 0x1000000, *name_parts);
    Sprite_SetPosition(shop->background, 0, 0);
    shop->background->is_blended = 1;
    loot_sprite = (LootSprite *)Sprite_Create(NULL, engine);
    shop->panel_sprite = (Quad *)loot_sprite;
    String_CreateFromText2((String *)&file_name, "hack_vm_hp_loot.png", NULL);
    VCALL(loot_sprite, QUAD_LOAD_TEXTURE)(loot_sprite, &file_name, 1);
    old_name2 = file_name;
    FREE(old_name2);
    money_sprite = (int *)Sprite_Create(NULL, engine);
    shop->arrow_sprite = (Quad *)money_sprite;
    file_name = 0;
    name_parts[1] = (int)"dollers_adams_gb.png";
    name_parts[2] = 0;
    *name_parts = (int)"dollers_adams_gb.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(money_sprite, QUAD_LOAD_TEXTURE)(money_sprite, &file_name, 1);
    old_name3 = file_name;
    FREE(old_name3);
    *name_parts = 0x220000;
    Sprite_SetSize(shop->arrow_sprite, 0, 0, 0x370000, *name_parts);
    shop->panel_sprite->is_blended = 1;
    shop->panel_sprite->blend_mode = 1;
    shop->player = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  }
  return shop;
}

int Shop_BuyWeaponUpgrade(Shop *shop) {
  unsigned int item_type;
  int is_available;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  TutorialBox *messages;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  int message_id;

  item_type = VendingMachine_GetItemType(shop->machine, (Quad *)shop->selected_index);
  is_available = *(int *)((int)shop->upgrade_store + item_type * 4 + 4);
  if (is_available == 0) {
    return 0;
  }
  *(int *)((int)GetApp()->game->level->player + item_type * 4 + 408) = 1;
  switch (item_type) {
  default:
    break;
  case 0:
    app12 = GetApp();
    VCALL(app12->game->level->player->shotgun, WEAPON_APPLY_UPGRADE)(app12->game->level->player->shotgun, 0);
    app11 = GetApp();
  shotgun_message:;
    messages = app11->game->level->tutorial;
    message_id = 24;
    TutorialBox_Show(messages, 30, message_id);
    break;
  case 1:
    app10 = GetApp();
    VCALL(app10->game->level->player->shotgun, WEAPON_APPLY_UPGRADE)(app10->game->level->player->shotgun, 1);
    app11 = GetApp();
    goto shotgun_message;
  case 2:
    app9 = GetApp();
    VCALL(app9->game->level->player->pistol, WEAPON_APPLY_UPGRADE)(app9->game->level->player->pistol, 2);
    app2 = GetApp();
  pistol_message:;
    messages = app2->game->level->tutorial;
    message_id = 22;
    TutorialBox_Show(messages, 30, message_id);
    break;
  case 7:
    app = GetApp();
    VCALL(app->game->level->player->pistol, WEAPON_APPLY_UPGRADE)(app->game->level->player->pistol, 7);
    app2 = GetApp();
    goto pistol_message;
  case 3:
    app8 = GetApp();
    VCALL(app8->game->level->player->machine_gun, WEAPON_APPLY_UPGRADE)(app8->game->level->player->machine_gun, 3);
    app7 = GetApp();
  machine_gun_message:;
    messages = app7->game->level->tutorial;
    message_id = 23;
    TutorialBox_Show(messages, 30, message_id);
    break;
  case 4:
    app6 = GetApp();
    VCALL(app6->game->level->player->machine_gun, WEAPON_APPLY_UPGRADE)(app6->game->level->player->machine_gun, 4);
    app7 = GetApp();
    goto machine_gun_message;
  case 5:
    app5 = GetApp();
    VCALL(app5->game->level->player->grenade_launcher,
          WEAPON_APPLY_UPGRADE)(app5->game->level->player->grenade_launcher, 5);
    app4 = GetApp();
  grenade_message:;
    messages = app4->game->level->tutorial;
    message_id = 25;
    TutorialBox_Show(messages, 30, message_id);
    break;
  case 6:
    app3 = GetApp();
    VCALL(app3->game->level->player->grenade_launcher,
          WEAPON_APPLY_UPGRADE)(app3->game->level->player->grenade_launcher, 6);
    app4 = GetApp();
    goto grenade_message;
  }
  shop->player->item_type = item_type;
  VendingMachine_ShowDisabledModel(shop->machine);
  return 1;
}

// Greys out shop items the player already owns or has maxed out.
void Shop_DisableOwnedItems(char *shop, VendingMachine *machine, int unused_value, NameBuffer *unused_pointer) {
  int owner;
  VendingMachine *window;
  Quad *i;
  short item;
  int j;
  VendingMachine *list_window;
  ItemList **owned;
  int shop_owner;
  int extra_owner;

  for (i = NULL; (window = (VendingMachine *)AT(int, owner = *(int *)shop, 28))->unknown_1e4 > (int)i;
       i = (Quad *)(short)((int)i + 1)) {
    item = window->unknown_1ac[(int)i];
    switch (item) {
    default:
      break;
    case 13:
      if (AT(unsigned short, AT(int, AT(int, AT(int, owner, 52), 440), 4), 2) != 3) {
        break;
      }
    next_step:;
      VendingMachine_RemoveItem(window, i);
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
          VendingMachine_RemoveItem(list_window, i);
        }
        owned = (ItemList **)AT(int, GetApp()->game->level->slot_screen, 44);
        if (*(short *)((int)owned[(int)SlotScreen_GetItemTrack(shop, item)]->items + j * 2) == item) {
          shop_owner = *(int *)shop;
          VendingMachine_RemoveItem((VendingMachine *)AT(int, shop_owner, 28), i);
        }
      }
      break;
    case 0:
      if (GetApp()->game->level->has_health_upgrade != 0) {
        extra_owner = *(int *)shop;
        VendingMachine_RemoveItem((VendingMachine *)AT(int, extra_owner, 28), i);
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

int Shop_Draw(Shop *shop, int unused_value) {
  Quad *panel_sprite;
  Quad *arrow_sprite;
  unsigned int item_type;
  LevelView *level;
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

  Shop_ShowItemText(shop, shop->selected_index);
  if (shop->background == NULL) {
    return 0;
  }
  panel_sprite = shop->panel_sprite;
  if (panel_sprite == NULL) {
    return 0;
  }
  arrow_sprite = shop->arrow_sprite;
  if (arrow_sprite == NULL) {
    return 0;
  }
  item_type = VendingMachine_GetItemType(shop->machine, (Quad *)shop->selected_index);
  if (shop->mode == 2) {
    switch (item_type) {
    default:
      goto draw_shop;
    case 0:
      icon = 4;
      level = GetApp()->game->level;
    set_icon:;
      shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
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
  Sprite_Render(shop->background, 0);
  app2 = GetApp();
  screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
  app3 = GetApp();
  scaled_margin = 70 * VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
  Sprite_SetSize(shop->panel_sprite, 0, 0,
                 (screen_width - ((int)(scaled_margin + ((unsigned int)(scaled_margin >> 31) >> 24)) >> 8)) * 0x10000,
                 0x150000);
  visible_rows = shop->machine->unknown_1e4;
  if (visible_rows > 4) {
    visible_rows = 4;
  }
  for (i = 0; i < visible_rows; i = (short)(i + 1)) {
    Sprite_SetTextureRect(shop->panel_sprite, 0x20000, 0x9a0000, 0xe20000, 0xb00000);
    Sprite_SetSize(shop->panel_sprite, 0, 0, 0xd20000, 0x160000);
    app17 = GetApp();
    row_height = VCALL(app17->game->engine->renderer, RENDERER_GET_HEIGHT)(app17->game->engine->renderer);
    scaled_row_y = row_height * 128 - row_height;
    app18 = GetApp();
    scaled_row_x = VCALL(app18->game->engine->renderer, RENDERER_GET_WIDTH)(app18->game->engine->renderer) * 5;
    Sprite_SetPosition(shop->panel_sprite,
                       ((int)(scaled_row_x + ((unsigned int)(scaled_row_x >> 31) >> 24)) >> 8) * 0x10000,
                       ((int)(scaled_row_y + ((unsigned int)(scaled_row_y >> 31) >> 24)) >> 8) + i * 32 + 1 << 16);
    Sprite_Render(shop->panel_sprite, 0);
  }
  helpers = GET_HELPER();
  if (shop->mode == 1) {
    app4 = helpers->GetAppInstance();
    scaled_icon_y = 14 * VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
    icon_y = (char *)(((int)(scaled_icon_y + ((unsigned int)(scaled_icon_y >> 31) >> 24)) >> 8) * 0x10000);
    app5 = GetApp();
    engine_width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  draw_icon_and_rows:;
    scaled_icon_x = engine_width * 17;
    Sprite_SetPosition(shop->item_icon,
                       ((int)(scaled_icon_x + ((unsigned int)(scaled_icon_x >> 31) >> 24)) >> 8) * 0x10000,
                       (int)icon_y);
    Sprite_SetTextureRect(shop->panel_sprite, 0x20000, 0x810000, 0xe20000, 0x980000);
    Sprite_SetSize(shop->panel_sprite, 0, 0, 0xd20000, 0x160000);
    app8 = GetApp();
    cursor_height = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
    scaled_cursor_y = cursor_height * 128 - cursor_height;
    cursor_row = shop->cursor_row;
    app9 = GetApp();
    scaled_cursor_x = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer) * 5;
    Sprite_SetPosition(
        shop->panel_sprite, ((int)(scaled_cursor_x + ((unsigned int)(scaled_cursor_x >> 31) >> 24)) >> 8) * 0x10000,
        ((int)(scaled_cursor_y + ((unsigned int)(scaled_cursor_y >> 31) >> 24)) >> 8) + cursor_row * 32 + 1 << 16);
    Sprite_Render(shop->panel_sprite, 0);
    Sprite_Render(shop->item_icon, 0);
    Sprite_SetTextureRect(shop->arrow_sprite, 0xdb0000, 0xb50000, 0xff0000, 0xd80000);
    Sprite_SetSize(shop->arrow_sprite, 0, 0, 0x240000, 0x240000);
    app10 = GetApp();
    scaled_arrow_y = 14 * VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    app11 = GetApp();
    scaled_arrow_x = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer) * 17;
    Sprite_SetPosition(shop->arrow_sprite,
                       ((int)(scaled_arrow_x + ((unsigned int)(scaled_arrow_x >> 31) >> 24)) >> 8) * 0x10000,
                       ((int)(scaled_arrow_y + ((unsigned int)(scaled_arrow_y >> 31) >> 24)) >> 8) * 0x10000);
    Sprite_Render(shop->arrow_sprite, 0);
    Shop_DrawItemList(shop);
    shop->description_lines = 6;
    line = 0;
    while (shop->unknown_274b + shop->description_lines > line) {
      helpers2 = GET_HELPER();
      if (shop->mode == 1) {
        app12 = helpers2->GetAppInstance();
        scaled_hack_y = 56 * VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer);
        line_y = 11 * line + ((int)(scaled_hack_y + ((unsigned int)(scaled_hack_y >> 31) >> 24)) >> 8);
        app13 = GetApp();
        hack_width = VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer);
        scaled_hack_x = hack_width * 16 - hack_width;
        line_x = (int)(scaled_hack_x + ((unsigned int)(scaled_hack_x >> 31) >> 24)) >> 8;
        line_text = (char *)((int)GetApp()->game->text + 55 * line * 2 + 20);
        app14 = GetApp();
        TextDrawer_DrawText(app14->game->text, line_text, line_x, line_y, 10, 0);
        line = (signed char)(line + 1);
        continue;
      }
      app15 = helpers2->GetAppInstance();
      scaled_text_y = 56 * VCALL(app15->game->engine->renderer, RENDERER_GET_HEIGHT)(app15->game->engine->renderer);
      line_y = 11 * line + ((int)(scaled_text_y + ((unsigned int)(scaled_text_y >> 31) >> 24)) >> 8);
      app16 = GetApp();
      text_width = VCALL(app16->game->engine->renderer, RENDERER_GET_WIDTH)(app16->game->engine->renderer);
      scaled_text_x = text_width * 16 - text_width;
      line_x = (int)(scaled_text_x + ((unsigned int)(scaled_text_x >> 31) >> 24)) >> 8;
      line_text = (char *)((int)GetApp()->game->text + 55 * line * 2 + 20);
      app14 = GetApp();
      TextDrawer_DrawText(app14->game->text, line_text, line_x, line_y, 10, 0);
      line = (signed char)(line + 1);
    }
    if (shop->mode == 0) {
      SupplyStore_Draw(shop->supply_store, shop->description_lines);
    } else if (shop->mode == 2) {
      Shop_DrawPurchaseFrame(shop->gene_store, shop->description_lines);
    } else if (shop->mode == 1) {
      UpgradeStore_Draw(shop->upgrade_store, shop->description_lines);
    }
    if (*(unsigned short *)&shop->scroll_down_timer != 0) {
      down_timer = shop->scroll_down_timer;
      shop->scroll_down_timer = down_timer - 1;
    }
    if (*(unsigned short *)&shop->scroll_up_timer != 0) {
      up_timer = shop->scroll_up_timer;
      shop->scroll_up_timer = up_timer - 1;
    }
    return 1;
  }
  app6 = helpers->GetAppInstance();
  scaled_other_icon_y = 14 * VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  icon_y = (char *)(((int)(scaled_other_icon_y + ((unsigned int)(scaled_other_icon_y >> 31) >> 24)) >> 8) * 0x10000);
  app7 = GetApp();
  engine_width = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  goto draw_icon_and_rows;
}

void Shop_DrawItemList(Shop *shop) {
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

  visible_rows = shop->machine->unknown_1e4;
  if (visible_rows > 4) {
    visible_rows = 4;
  }
  for (i = 0; i < visible_rows; i = (short)(i + 1)) {
    item_type =
        VendingMachine_GetItemType(shop->machine, (Quad *)(short)(*(unsigned short *)&shop->first_visible_item + i));
    if (shop->mode == 0) {
      if (item_type == 6) {
        if (shop->player->eve_hypo_count >= 7) {
          item = (VendingMachine *)(shop->machine->list.items +
                                    (short)(*(unsigned short *)&shop->first_visible_item + i) * 4);
          item->methods = NULL;
        }
      } else if (item_type == 5 && shop->player->medkit_count >= 7) {
        item = (VendingMachine *)(shop->machine->list.items +
                                  (short)(*(unsigned short *)&shop->first_visible_item + i) * 4);
        item->methods = NULL;
      }
    }
    if (VendingMachine_GetItemVisible(shop->machine,
                                      (Quad *)(short)(*(unsigned short *)&shop->first_visible_item + i)) != NULL) {
      if (shop->mode == 1) {
        if (*(int *)((int)shop->upgrade_store + item_type * 4 + 4) == 0) {
          TextDrawer_SetGreyedOut(GetApp()->game->text);
        }
        app = GetApp();
        scaled_name_y = 132 * VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
        name_y = ((int)(scaled_name_y + ((unsigned int)(scaled_name_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app2 = GetApp();
        scaled_name_x = 30 * VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
        TextDrawer_DrawText(GetApp()->game->text, (char *)((int)shop + 187 * item_type * 8 + 10564),
                            (int)(scaled_name_x + ((unsigned int)(scaled_name_x >> 31) >> 24)) >> 8, name_y, 10, 0);
        if (*(int *)((int)shop->upgrade_store + item_type * 4 + 4) == 0) {
          TextDrawer_ClearGreyedOut(GetApp()->game->text);
        }
      } else {
        app3 = GetApp();
        scaled_unowned_y = 132 * VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
        unowned_y = ((int)(scaled_unowned_y + ((unsigned int)(scaled_unowned_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app4 = GetApp();
        scaled_unowned_x = 30 * VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
        TextDrawer_DrawText(GetApp()->game->text, (char *)((int)shop + 187 * item_type * 8 + 10564),
                            (int)(scaled_unowned_x + ((unsigned int)(scaled_unowned_x >> 31) >> 24)) >> 8, unowned_y,
                            10, 0);
      }
      item_info = (ItemInfo *)((int)shop + 187 * item_type * 8);
      if (shop->machine->unknown_2a2 == 2) {
        price = item_info->price_2;
      } else {
        price = item_info->price;
      }
      SPRINTF(price_text, "%d", price);
      if (price != -1) {
        app5 = GetApp();
        scaled_price_y = 132 * VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
        price_y = ((int)(scaled_price_y + ((unsigned int)(scaled_price_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app6 = GetApp();
        scaled_price_x = 55 * VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
        price_x = ((int)(scaled_price_x + ((unsigned int)(scaled_price_x >> 31) >> 24)) >> 8) + 130;
        TextDrawer_DrawText(GetApp()->game->text, price_text, price_x, price_y, 10, 0);
      }
    } else {
      TextDrawer_SetGreyedOut(GetApp()->game->text);
      app7 = GetApp();
      scaled_sold_y = 132 * VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
      sold_y = ((int)(scaled_sold_y + ((unsigned int)(scaled_sold_y >> 31) >> 24)) >> 8) + i * 32 + 1;
      app8 = GetApp();
      scaled_sold_x = 30 * VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
      sold_info = (ItemInfo *)((int)shop + 187 * item_type * 8);
      TextDrawer_DrawText(GetApp()->game->text, sold_info->unknown_2944,
                          (int)(scaled_sold_x + ((unsigned int)(scaled_sold_x >> 31) >> 24)) >> 8, sold_y, 10, 0);
      if (shop->machine->unknown_2a2 == 2) {
        sold_price = sold_info->price_2;
      } else {
        sold_price = sold_info->price;
      }
      SPRINTF(price_text, "%d", sold_price);
      if (sold_price != -1) {
        app9 = GetApp();
        scaled_sold_price_y =
            132 * VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
        sold_price_y =
            ((int)(scaled_sold_price_y + ((unsigned int)(scaled_sold_price_y >> 31) >> 24)) >> 8) + i * 32 + 1;
        app10 = GetApp();
        scaled_sold_price_x =
            55 * VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer);
        sold_price_x = ((int)(scaled_sold_price_x + ((unsigned int)(scaled_sold_price_x >> 31) >> 24)) >> 8) + 130;
        TextDrawer_DrawText(GetApp()->game->text, price_text, sold_price_x, sold_price_y, 10, 0);
        TextDrawer_ClearGreyedOut(GetApp()->game->text);
      }
    }
  }
}

void Shop_DrawPurchaseFrame(char *shop_page, int unused) {
  char label[20];
  int number_text;
  char digits[100];
  int number;
  int number_pointer;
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
  FormatFunction *format_function;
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
  screen_width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  Sprite_SetSize((Quad *)AT(int, *(int *)shop_page, 24), 0, 0, 0x460000, 0x1a0000);
  Sprite_SetTextureRect((Quad *)AT(int, *(int *)shop_page, 24), 0x390000, 0, 0x7f0000, 0x1a0000);
  AT(int, AT(int, *(int *)shop_page, 24), 184) = 1;
  app3 = GetApp();
  arrow_y_scaled = 20 * VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  app4 = GetApp();
  arrow_x_scaled = 165 * VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  Sprite_SetPosition((Quad *)AT(int, *(int *)shop_page, 24),
                     ((int)(arrow_x_scaled + ((unsigned int)(arrow_x_scaled >> 31) >> 24)) >> 8) * 0x10000,
                     ((int)(arrow_y_scaled + ((unsigned int)(arrow_y_scaled >> 31) >> 24)) >> 8) * 0x10000);
  Sprite_Render((Quad *)AT(int, *(int *)shop_page, 24), 0);
  text_y = screen_height - 15;
  TextDrawer_DrawText(GetApp()->game->text, "Buy (OK)", 0, text_y, 10, 1);
  TextDrawer_DrawText(GetApp()->game->text, "Close (RSK)", screen_width - 68, text_y, 10, 0);
  SPRINTF(label, "You Have : ");
  TextDrawer_DrawText(GetApp()->game->text, label, 126, 32, 10, 1);
  adam = AT(short, AT(int, *(int *)shop_page, 52), 326);
  if (adam < 10) {
    SPRINTF(&number_text, "000%d", adam);
  } else if (adam < 100) {
    SPRINTF(&number_text, "00%d", adam);
  } else {
    format_function = (FormatFunction *)GET_HELPER()->sprintf;
    if (adam < 1000) {
      ((Function)format_function)(&number_text, "0%d", adam);
    } else {
      ((Function)format_function)(&number_text, "%d", adam);
    }
  }
  number_pointer = (int)&number_text;
  String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
  STRCPY(digits, String_GetText((String *)&number));
  digit = 0;
  do {
    app5 = GetApp();
    digit_y = 28 * VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
    app6 = GetApp();
    digit_x = 185 * VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
    TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[digit],
                                ((int)(digit_x + ((unsigned int)(digit_x >> 31) >> 24)) >> 8) + digit * 12,
                                (int)(digit_y + ((unsigned int)(digit_y >> 31) >> 24)) >> 8, 17, NULL);
    digit = (short)(digit + 1);
  } while (digit < 4);
  if (AT(short, *(int *)shop_page, 10056) > 0) {
    Sprite_SetTextureRect((Quad *)AT(int, *(int *)shop_page, 24), 0x110000, 0xf20000, 0x1e0000, 0xff0000);
    Sprite_SetSize((Quad *)AT(int, *(int *)shop_page, 24), 0, 0, 0xd0000, 0xd0000);
    app7 = GetApp();
    up_y = 130 * VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
    app8 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, *(int *)shop_page, 24),
                       (VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer) - 20) << 16,
                       ((int)(up_y + ((unsigned int)(up_y >> 31) >> 24)) >> 8) + 1 << 16);
    AT(int, AT(int, *(int *)shop_page, 24), 184) = 1;
    Sprite_Render((Quad *)AT(int, *(int *)shop_page, 24), 0);
  }
  if (AT(short, AT(int, *(int *)shop_page, 28), 484) - 1 > AT(short, *(int *)shop_page, 10056)) {
    Sprite_SetTextureRect((Quad *)AT(int, *(int *)shop_page, 24), 0x200000, 0xf20000, 0x2d0000, 0xff0000);
    Sprite_SetSize((Quad *)AT(int, *(int *)shop_page, 24), 0, 0, 0xd0000, 0xd0000);
    app9 = GetApp();
    down_y = 132 * VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
    app10 = GetApp();
    Sprite_SetPosition((Quad *)AT(int, *(int *)shop_page, 24),
                       (VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer) - 20) << 16,
                       ((int)(down_y + ((unsigned int)(down_y >> 31) >> 24)) >> 8) + 97 << 16);
    AT(int, AT(int, *(int *)shop_page, 24), 184) = 1;
    Sprite_Render((Quad *)AT(int, *(int *)shop_page, 24), 0);
  }
  number_chars = number;
  FREE(number_chars);
}

void Shop_LoadGeneItems(Shop *shop) {
  int file[68];
  int item_count;
  int index;
  ItemInfo *entry;

  TextFile_Create((TextFile *)file);
  if (TextFile_Open((TextFile *)file, "gatherergarden.txt") != NULL) {
    item_count = (int)TextFile_ReadInt((TextFile *)file);
    index = 0;
    while (index < (short)item_count) {
      entry = (ItemInfo *)((int)shop + 187 * index * 8);
      TextFile_ReadLine((TextFile *)file, (char *)((int)entry + 10608), 20);
      TextFile_ReadLine((TextFile *)file, entry->unknown_2944, 40);
      TextFile_ReadLine((TextFile *)file, entry->unknown_2750, 500);
      index++;
      entry->price = (int)TextFile_ReadInt((TextFile *)file);
    }
  }
  TextFile_Destroy((TextFile *)file, 0);
}

void Shop_LoadItems(Shop3 *shop) {
  char file_name[28];
  int file[68];
  BrewHelpers *helpers;
  FormatFunction *format_text;
  int item_count;
  int i;
  Item3 *item;
  ItemTail *item_tail;

  TextFile_Create((TextFile *)file);
  switch ((unsigned int)*(short *)&shop->kind) {
  case 2:
  case 3:
    helpers = GET_HELPER();
    format_text = (FormatFunction *)helpers->sprintf;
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
  if (TextFile_Open((TextFile *)file, file_name) != NULL) {
    item_count = (int)TextFile_ReadInt((TextFile *)file);
    for (i = 0; i < (short)item_count; i++) {
      item = (Item3 *)((int)shop + 187 * i * 8);
      TextFile_ReadLine((TextFile *)file, (char *)((int)item + 10608), 20);
      TextFile_ReadLine((TextFile *)file, &item->unknown_2750[500], 40);
      TextFile_ReadLine((TextFile *)file, item->unknown_2750, 500);
      if (shop->kind == 1) {
        item_tail = (ItemTail *)&item->unknown_2750[432];
        item->unknown_296c = 65535;
        item_tail->unknown_6e = 65535;
      } else if (shop->kind == 0) {
        *(short *)&item->unknown_296c = (int)TextFile_ReadInt((TextFile *)file);
        item->unknown_296e = (int)TextFile_ReadInt((TextFile *)file);
      } else if (shop->kind == 2) {
        *(short *)&item->unknown_296c = (int)TextFile_ReadInt((TextFile *)file);
      } else {
        item_tail = (ItemTail *)&item->unknown_2750[432];
        item_tail->unknown_6e = 65535;
      }
    }
    Shop_ShowItemText((Shop *)shop, shop->unknown_2748);
  }
  TextFile_Destroy((TextFile *)file, 0);
}

void Shop_Open(Shop3 *shop, VendingMachine *machine) {
  Quad *no_icon;
  short kind;
  unsigned int item;
  LevelView *level;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  int icon_id;

  no_icon = NULL;
  shop->unknown_2748 = 0;
  shop->unknown_4 = 0;
  shop->unknown_6 = 0;
  shop->vending_machine = machine;
  kind = machine->machine_kind;
  *(short *)&shop->kind = kind;
  switch ((unsigned int)kind) {
  case 2:
    shop->camera_3 = GatherersGarden_Create(NULL, shop);
    *(short *)&shop->kind = 2;
    break;
  case 1:
    if (GetApp()->game->level->player->pistol->is_owned != 0 || GetApp()->game->level->player->shotgun->is_owned != 0 ||
        GetApp()->game->level->player->machine_gun->is_owned != 0 ||
        GetApp()->game->level->player->grenade_launcher->is_owned != 0) {
      shop->camera = PowerToThePeople_Create(NULL, shop);
    } else {
      Level_ChangeState(GetApp()->game->level, 33, 10);
    }
    break;
  case 0:
    shop->camera_2 = CircusOfValue_Create(NULL, shop);
    break;
  }
  if (shop->kind != 1) {
    Shop_WrapText(shop,
                  (char *)((int)shop +
                           187 * VendingMachine_GetItemType(shop->vending_machine, (Quad *)shop->unknown_2748) * 8 +
                           10064));
  }
  item = VendingMachine_GetItemType(shop->vending_machine, (Quad *)shop->unknown_2748);
  shop->quad = no_icon;
  if (shop->kind == 1) {
    switch (item) {
    default:
      break;
    case 0:
    case 1:
    case 7:
      icon_id = 24;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 2:
      app = GetApp();
    use_health_icon:;
      level = app->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, 22, 35);
      break;
    case 3:
    case 4:
      icon_id = 23;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 5:
    case 6:
      icon_id = 25;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    }
  } else if (shop->kind == 2) {
    switch (item) {
    default:
      break;
    case 0:
      app3 = GetApp();
    use_ammo_icon:;
      level = app3->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, 4, 35);
      break;
    case 1:
      icon_id = 35;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 2:
      icon_id = 36;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 3:
      icon_id = 30;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 4:
      icon_id = 41;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 5:
      icon_id = 34;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 6:
      icon_id = 31;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 7:
      icon_id = 37;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 8:
      icon_id = 38;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 9:
      icon_id = 39;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 10:
      icon_id = 40;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 11:
      icon_id = 32;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 12:
      icon_id = 33;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 13:
      icon_id = 42;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 14:
      icon_id = 43;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 15:
      app = GetApp();
      goto use_health_icon;
    case 16:
      icon_id = 44;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 17:
      app2 = GetApp();
    use_tonic_icon:;
      level = app2->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, 26, 35);
      break;
    case 18:
      icon_id = 27;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 19:
      icon_id = 28;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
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
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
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
      shop->quad = Level_GetIconSprite((LevelIcons *)level, 0, 35);
      break;
    case 1:
      app4 = GetApp();
      goto use_medkit_icon;
    case 2:
      icon_id = 1;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 3:
      icon_id = 2;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 4:
      icon_id = 3;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 5:
      app3 = GetApp();
      goto use_ammo_icon;
    case 6:
      icon_id = 5;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 7:
      icon_id = 14;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 8:
      icon_id = 15;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 9:
      icon_id = 16;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 10:
      icon_id = 17;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 11:
      icon_id = 18;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 12:
      icon_id = 19;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 13:
      icon_id = 11;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 14:
      icon_id = 12;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 15:
      icon_id = 13;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 16:
      icon_id = 20;
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, icon_id, 35);
      break;
    case 17:
      level = GetApp()->game->level;
      shop->quad = Level_GetIconSprite((LevelIcons *)level, 7, 35);
      break;
    }
  }
  Shop_LoadItems(shop);
}

int Shop_ReadWord(Shop3 *shop, char *text, char *word, Lengths *lengths, unsigned short *position) {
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
  *(short *)&*position = index;
  word[count] = 0;
  return count;
}

BrewHelpers *Shop_RefreshItems(char *shop) {
  short money;
  VendingMachine *machine;
  int index;
  VendingMachine *button;
  int next;

  money = AT(short, AT(int, *(int *)shop, 52), 326);
  index = 0;
  while ((machine = (VendingMachine *)AT(int, *(int *)shop, 28))->unknown_1e4 > index) {
    button = (VendingMachine *)(machine->list.items + index * 4);
    next = (short)(index + 1);
    if (*(short *)(*(int *)shop + 187 * machine->unknown_1ac[index] * 8 + 10604) <= money) {
      button->methods = (Quad *)1;
    } else {
      button->methods = NULL;
    }
    index = next;
  }
  Shop_DisableOwnedItems(shop, machine, machine->unknown_1e4, (NameBuffer *)*(int *)shop);
  return Shop_ShowItemText((Shop *)*(int *)shop, AT(short, *(int *)shop, 10056));
}

// Writes the text under the shop list: the item's description, or why it can't be bought.
BrewHelpers *Shop_ShowItemText(Shop *shop, int index) {
  BrewHelpers *helpers;
  Player *player;
  short item_type;
  short money;
  ItemInfo2 *item_info;
  int problem;
  Machine *machine;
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
  App *(*get_app)();
  App *app14;
  int supply_width;
  App *app15;
  int other_width;
  int scaled_supply_margin;
  App *app16;
  int default_width;
  App *app17;
  int scaled_default_margin;

  helpers = GET_HELPER();
  if (shop->mode == 0) {
    player = shop->player;
    item_type = shop->machine->unknown_1ac[index];
    money = player->dollars;
    item_info = (ItemInfo2 *)((int)shop + 187 * item_type * 8);
    if (shop->machine->unknown_2a2 == 2) {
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
        machine = (Machine *)shop->machine;
        hack_only = &machine->is_hack_only[index];
        if (*hack_only != 0) {
          hack_state = *(signed char *)&machine->hack_state;
          if (hack_state != 2) {
          show_hack_only:;
            TextDrawer_SetFontStyle(GetApp()->game->text, 10);
            app5 = GetApp();
            hack_width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
            app6 = GetApp();
            scaled_hack_margin =
                40 * VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
            wrap_width =
                (AnyData *)(hack_width -
                            ((int)(scaled_hack_margin + ((unsigned int)(scaled_hack_margin >> 31) >> 24)) >> 8));
            text_drawer = GetApp()->game->text;
            text = "Hack only";
            return TextDrawer_WrapText(text_drawer, text, (unsigned int)wrap_width);
          }
        }
        if (machine->stock[index] >= 1) {
        show_description:;
          TextDrawer_SetFontStyle(GetApp()->game->text, 10);
          if (shop->mode == 1) {
            app9 = GetApp();
            upgrade_width = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
            app10 = GetApp();
            scaled_upgrade_margin =
                40 * VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer);
            wrap_width =
                (AnyData *)(upgrade_width -
                            ((int)(scaled_upgrade_margin + ((unsigned int)(scaled_upgrade_margin >> 31) >> 24)) >> 8));
            text = (char *)((int)shop + 187 * shop->machine->unknown_1ac[index] * 8 + 10064);
            app11 = GetApp();
          } else if (shop->mode == 2) {
            app12 = GetApp();
            gene_width = VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer);
            app13 = GetApp();
            scaled_gene_margin =
                20 * VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer);
            wrap_width =
                (AnyData *)(gene_width -
                            ((int)(scaled_gene_margin + ((unsigned int)(scaled_gene_margin >> 31) >> 24)) >> 8));
            text = (char *)((int)shop + 187 * shop->machine->unknown_1ac[index] * 8 + 10064);
            app11 = GetApp();
          } else {
            get_app = GET_HELPER()->GetAppInstance;
            if (shop->mode == 0) {
              app14 = get_app();
              supply_width = VCALL(app14->game->engine->renderer, RENDERER_GET_WIDTH)(app14->game->engine->renderer);
              app15 = GetApp();
              other_width = VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer);
              scaled_supply_margin = other_width * 32 - other_width;
              wrap_width =
                  (AnyData *)(supply_width -
                              ((int)(scaled_supply_margin + ((unsigned int)(scaled_supply_margin >> 31) >> 24)) >> 8));
              text = (char *)((int)shop + 187 * shop->machine->unknown_1ac[index] * 8 + 10064);
              app11 = GetApp();
            } else {
              app16 = get_app();
              default_width = VCALL(app16->game->engine->renderer, RENDERER_GET_WIDTH)(app16->game->engine->renderer);
              app17 = GetApp();
              scaled_default_margin =
                  40 * VCALL(app17->game->engine->renderer, RENDERER_GET_WIDTH)(app17->game->engine->renderer);
              wrap_width =
                  (AnyData *)(default_width -
                              ((int)(scaled_default_margin + ((unsigned int)(scaled_default_margin >> 31) >> 24)) >>
                               8));
              text = (char *)((int)shop + 187 * shop->machine->unknown_1ac[index] * 8 + 10064);
              app11 = GetApp();
            }
          }
          text_drawer = app11->game->text;
          return TextDrawer_WrapText(text_drawer, text, (unsigned int)wrap_width);
        }
      show_out_of_stock:;
        TextDrawer_SetFontStyle(GetApp()->game->text, 10);
        app7 = GetApp();
        stock_width = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
        app8 = GetApp();
        scaled_stock_margin =
            40 * VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
        wrap_width = (AnyData *)(stock_width -
                                 ((int)(scaled_stock_margin + ((unsigned int)(scaled_stock_margin >> 31) >> 24)) >> 8));
        text_drawer = GetApp()->game->text;
        text = "Out of Stock";
        return TextDrawer_WrapText(text_drawer, text, (unsigned int)wrap_width);
      case 0:
        if (player->medkit_count < 7) {
          goto check_stock;
        }
      show_cannot_carry:;
        TextDrawer_SetFontStyle(GetApp()->game->text, 10);
        app3 = GetApp();
        full_width = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
        app4 = GetApp();
        scaled_full_margin = 20 * VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
        wrap_width = (AnyData *)(full_width -
                                 ((int)(scaled_full_margin + ((unsigned int)(scaled_full_margin >> 31) >> 24)) >> 8));
        text_drawer = GetApp()->game->text;
        text = "You cannot carry any more of this item";
        return TextDrawer_WrapText(text_drawer, text, (unsigned int)wrap_width);
      case 1:
        if (player->eve_hypo_count < 7) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 12:
        if (player->bonus_item_count < 5) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 8:
        if (helpers->GetAppInstance()->game->level->values->pistol_ammo_max > shop->player->pistol_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 9:
        if (helpers->GetAppInstance()->game->level->values->pistol_special_ammo_max >
            shop->player->pistol_special_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 10:
        if (helpers->GetAppInstance()->game->level->values->pistol_piercing_ammo_max >
            shop->player->pistol_piercing_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 2:
        if (helpers->GetAppInstance()->game->level->values->shotgun_ammo_max > shop->player->shotgun_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 3:
        if (helpers->GetAppInstance()->game->level->values->shotgun_second_ammo_max >
            shop->player->shotgun_second_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 4:
        if (helpers->GetAppInstance()->game->level->values->shotgun_third_ammo_max > shop->player->shotgun_third_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 5:
        if (helpers->GetAppInstance()->game->level->values->machine_gun_ammo_max > shop->player->machine_gun_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 6:
        if (helpers->GetAppInstance()->game->level->values->max_machine_gun_ammo_2 >
            shop->player->machine_gun_piercing_rounds) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 7:
        if (helpers->GetAppInstance()->game->level->values->max_machine_gun_ammo_3 >
            shop->player->machine_gun_antipersonnel_rounds) {
          goto check_stock;
        }
        goto show_cannot_carry;
      case 11:
        if (helpers->GetAppInstance()->game->level->values->grenade_ammo_max > shop->player->grenade_ammo) {
          goto check_stock;
        }
        goto show_cannot_carry;
      }
    }
  check_problem:;
    if (problem == 1) {
      TextDrawer_SetFontStyle(helpers->GetAppInstance()->game->text, 10);
      app = GetApp();
      funds_width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
      app2 = GetApp();
      scaled_funds_margin = 30 * VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
      wrap_width = (AnyData *)(funds_width -
                               ((int)(scaled_funds_margin + ((unsigned int)(scaled_funds_margin >> 31) >> 24)) >> 8));
      text_drawer = GetApp()->game->text;
      text = "Insufficient funds to purchase this item";
      return TextDrawer_WrapText(text_drawer, text, (unsigned int)wrap_width);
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
  if (shop->mode == 2) {
    problem = -1;
    if (shop->player->adam < *(short *)((int)shop + 187 * shop->machine->unknown_1ac[index] * 8 + 10604)) {
      problem = 1;
    }
    if (problem != -1) {
      goto check_problem;
    }
  }
  goto show_description;
}

char *Shop_TranslateItemCode(Shop *shop, int code) {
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

int Shop_Update(Shop *shop, int unused_value) {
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
  VendingMachine *machine;
  unsigned char hack_state;
  int machine_kind;
  BrewHelpers *helpers;
  HackingGame *hacking;
  App *app8;
  HackingGame *new_hacking;
  unsigned int item_type;
  LevelView *level;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  int icon;
  App *app13;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (shop->machine->unknown_1e4 - 1 > shop->selected_index) {
      shop->selected_index++;
      cursor_row = shop->cursor_row;
      new_value = cursor_row;
      if (cursor_row >= 3) {
        new_value = shop->first_visible_item;
        shop->first_visible_item = new_value + 1;
        shop->scroll_down_timer = 2;
      } else {
        shop->cursor_row = new_value + 1;
      }
    }
    key = KEY_DOWN;
    Shop_ShowItemText(shop, shop->selected_index);
    app2 = GetApp();
  release_from_app:;
    game = app2->game;
  release_key:;
    Game_QueueKeyRelease(game, key);
  refresh:;
    item_type = VendingMachine_GetItemType(shop->machine, (Quad *)shop->selected_index);
    shop->item_icon = NULL;
    if (shop->mode == 1) {
      switch (item_type) {
      default:
        break;
      case 0:
      case 1:
        icon = 24;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 2:
      case 7:
        app9 = GetApp();
      icon_pistol:;
        level = app9->game->level;
        icon = 22;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 3:
      case 4:
        icon = 23;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 5:
      case 6:
        icon = 25;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      }
    } else if (shop->mode == 2) {
      switch (item_type) {
      default:
        break;
      case 0:
        app11 = GetApp();
      icon_fifth:;
        level = app11->game->level;
        icon = 4;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 1:
        icon = 35;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 2:
        icon = 36;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 3:
        icon = 30;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 4:
        icon = 41;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 5:
        icon = 34;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 6:
        icon = 31;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 7:
        icon = 37;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 8:
        icon = 38;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 9:
        icon = 39;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 10:
        icon = 40;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 11:
        icon = 32;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 12:
        icon = 33;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 13:
        icon = 42;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 14:
        icon = 43;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 15:
        app9 = GetApp();
        goto icon_pistol;
      case 16:
        icon = 44;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 17:
        app10 = GetApp();
      icon_plasmid:;
        level = app10->game->level;
        icon = 26;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 18:
        icon = 27;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 19:
        icon = 28;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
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
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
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
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 1:
        app12 = GetApp();
        goto icon_first;
      case 2:
        icon = 1;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 3:
        icon = 2;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 4:
        icon = 3;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 5:
        app11 = GetApp();
        goto icon_fifth;
      case 6:
        icon = 5;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 7:
        icon = 14;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 8:
        icon = 15;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 9:
        icon = 16;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 10:
        icon = 17;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 11:
        icon = 18;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 12:
        icon = 19;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 13:
        icon = 11;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 14:
        icon = 12;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 15:
        icon = 13;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 16:
        icon = 20;
        level = GetApp()->game->level;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      case 17:
        level = GetApp()->game->level;
        icon = 7;
        shop->item_icon = Level_GetIconSprite((LevelIcons *)level, icon, 35);
        break;
      }
    }
    if (shop->mode == 0) {
      SupplyStore_HideUnaffordable(shop->supply_store);
    } else if (shop->mode == 2) {
      Shop_RefreshItems(shop->gene_store);
    } else if (shop->mode == 1) {
      UpgradeStore_Refresh(shop->upgrade_store);
    }
    app13 = GetApp();
    VCALL(app13->game->input, INPUT_CLEAR_ALL_KEYS)(app13->game->input);
  } else {
    app3 = GetApp();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_UP) != 0) {
      if (shop->selected_index > 0) {
        shop->selected_index--;
        old_row = shop->cursor_row;
        old_first = old_row;
        if (old_row <= 0) {
          old_first = shop->first_visible_item;
        }
        new_row = (Quad *)(old_first - 1);
        if (old_row <= 0) {
          shop->first_visible_item = (int)new_row;
          shop->scroll_up_timer = 2;
        } else {
          shop->cursor_row = (int)new_row;
        }
      }
      key = KEY_UP;
      Shop_ShowItemText(shop, shop->selected_index);
      app2 = GetApp();
      goto release_from_app;
    }
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
      if (shop->mode == 0) {
        SupplyStore_BuySelected(shop->supply_store);
      } else if (shop->mode == 2) {
        GeneStore_BuySelected(shop->gene_store);
      } else if (shop->mode == 1 && Shop_BuyWeaponUpgrade(shop) != 0) {
        Level_ChangeState(GetApp()->game->level, 35, 10);
      }
      key = KEY_SELECT;
      game = GetApp()->game;
      goto release_key;
    }
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SOFT_RIGHT) == 0) {
      app6 = GetApp();
      if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_CLEAR) == 0) {
        app7 = GetApp();
        if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_SOFT_LEFT) != 0) {
          machine = shop->machine;
          hack_state = *(signed char *)&machine->unknown_2a2;
          if (hack_state != 2) {
            machine_kind = machine->machine_kind;
            if (machine_kind == 0) {
              helpers = GET_HELPER();
              if (GetApp()->game->level_number == 2) {
                if (helpers->GetAppInstance()->game->level->unknown_74 != 0) {
                  if (GetApp()->game->level->hacking == NULL) {
                    hacking = HackingGame_Create(NULL);
                    GetApp()->game->level->hacking = hacking;
                  }
                  HackingGame_SetUpSprites(GetApp()->game->level->hacking);
                  HackingGame_Start(GetApp()->game->level->hacking, shop->machine->unknown_29e,
                                    shop->machine->unknown_2a0, (LootTarget *)shop->machine,
                                    shop->machine->unknown_29c);
                  app8 = GetApp();
                  Level_ChangeState(app8->game->level, 6, 10);
                  shop->machine->unknown_2a2 = 1;
                }
              } else {
                if (helpers->GetAppInstance()->game->level->hacking == NULL) {
                  new_hacking = HackingGame_Create(NULL);
                  GetApp()->game->level->hacking = new_hacking;
                }
                HackingGame_SetUpSprites(GetApp()->game->level->hacking);
                HackingGame_Start(GetApp()->game->level->hacking, shop->machine->unknown_29e,
                                  shop->machine->unknown_2a0, (LootTarget *)shop->machine, shop->machine->unknown_29c);
                app8 = GetApp();
                Level_ChangeState(app8->game->level, 6, 10);
                shop->machine->unknown_2a2 = 1;
              }
            }
          }
        }
        goto refresh;
      }
    }
    Level_ChangeState(GetApp()->game->level, 35, 10);
    if (shop->supply_store != NULL) {
      operator_delete((int)shop->supply_store);
      shop->supply_store = NULL;
    }
    if (shop->gene_store != NULL) {
      operator_delete((int)shop->gene_store);
      shop->gene_store = NULL;
    }
    if (shop->upgrade_store != NULL) {
      operator_delete((int)shop->upgrade_store);
      shop->upgrade_store = NULL;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  return 1;
}

// Breaks a long description into lines that fit the screen.
int Shop_WrapText(Shop3 *shop, char *text) {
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
  *(short *)&lengths = ((short (*)())GET_HELPER()->strlen)(text);
  *line = 0;
  line_index = 0;
  do {
    *(unsigned char *)((int)shop + 125 * line_index * 4 + 56) = 0;
    line_index = (signed char)(line_index + 1);
  } while (line_index < 20);
  position = 0;
  is_paragraph_end = 0;
  for (; position < lengths.unknown_0; position++) {
    word_width = 0;
    letter = 0;
    lengths.unknown_4 = Shop_ReadWord(shop, text, word, &lengths, &position);
    for (; letter < *(unsigned int *)&lengths.unknown_4 && word[letter] != 0; letter = (letter + 1) & 255) {
      font = GetApp()->game->small_font;
      word_width = TextDrawer_GetCharWidth(GetApp()->game->text, font, word[letter]) + word_width;
    }
    is_break_pending = (is_break_pending + 1) & -65537;
    if (text[position] == 92) {
      if (is_break_pending != 0) {
        is_break_pending = 0;
        is_paragraph_end = 1;
      } else {
        *(unsigned char *)((int)shop + 125 * line_count * 4 + 56) = 0;
        line_count = (line_count + 1) & -65537;
      }
      position++;
    }
    new_width = (int)line_width + word_width;
    if ((unsigned int)(new_width + is_break_pending * 5) <= (unsigned int)(shop->unknown_20 - 40)) {
      STRCAT(line, word);
      if (is_paragraph_end == 0) {
        helpers = GET_HELPER();
        append_text = helpers->strcat;
        append_text(line, space);
      }
      line_width = (LineWidth3 *)((unsigned int)((new_width + 1) << 16) >> 16);
      if (is_paragraph_end == 1) {
        paragraph_row = (char *)((int)shop + 125 * line_count * 4 + 56);
        *paragraph_row = 0;
        STRCPY(paragraph_row, line);
        line_count = (line_count + 1) & -65537;
        *line = 0;
        is_break_pending = 0;
        line_width = NULL;
        is_paragraph_end = 0;
      }
    } else {
      full_row = (char *)((int)shop + 125 * line_count * 4 + 56);
      *full_row = 0;
      STRCPY(full_row, line);
      *line = 0;
      STRCPY(line, word);
      STRCAT(line, space);
      line_width = (LineWidth3 *)((unsigned int)((word_width + 1) << 16) >> 16);
      if (is_paragraph_end == 1) {
        line_count = (line_count + 1) & -65537;
        extra_row = (char *)((int)shop + 125 * line_count * 4 + 56);
        *extra_row = 0;
        STRCPY(extra_row, line);
        *line = 0;
        is_paragraph_end = 0;
      }
      line_count = (line_count + 1) & -65537;
      is_break_pending = 1;
    }
    if (position == lengths.unknown_0) {
      last_row = (char *)((int)shop + 125 * line_count * 4 + 56);
      *last_row = 0;
      STRCPY(last_row, line);
      line_count = (line_count + 1) & -65537;
    }
  }
  return line_count & 255;
}

UpgradeStore *Shop_Destroy(Shop *shop, int should_free) {
  UpgradeStore *upgrade_store;

  if (shop->background != NULL) {
    VCALL(shop->background, QUAD_DESTROY)(shop->background, 1);
    shop->background = NULL;
  }
  if (shop->panel_sprite != NULL) {
    VCALL(shop->panel_sprite, QUAD_DESTROY)(shop->panel_sprite, 1);
    shop->panel_sprite = NULL;
  }
  if (shop->supply_store != NULL) {
    operator_delete((int)shop->supply_store);
    shop->supply_store = NULL;
  }
  if (shop->arrow_sprite != NULL) {
    VCALL(shop->arrow_sprite, QUAD_DESTROY)(shop->arrow_sprite, 1);
    shop->arrow_sprite = NULL;
  }
  if (shop->gene_store != NULL) {
    operator_delete((int)shop->gene_store);
    shop->gene_store = NULL;
  }
  upgrade_store = shop->upgrade_store;
  if (upgrade_store != NULL) {
    upgrade_store = (UpgradeStore *)operator_delete((int)upgrade_store);
    shop->upgrade_store = NULL;
  }
  if (should_free != 0) {
    return (UpgradeStore *)operator_delete((int)shop);
  }
  return upgrade_store;
}

VendingMachine *VendingMachine_Create(VendingMachine *machine, char *name) {
  if (machine == NULL) {
    machine = (VendingMachine *)operator_new(676);
    if (machine == NULL) {
      machine = NULL;
      return machine;
    }
  }
  EntityBase_Create((EntityBase *)machine, name);
  machine->methods = (Quad *)VendingMachine_methods;
  Array_Construct((int)machine + 320, (int)&machine->name_count, 4, (int)Pointer_Create);
  PointerList_Create2(&machine->list);
  List_Create((Array *)((int)machine + 424));
  List_Create((Array *)((int)machine + 444));
  PointerList_Create2(&machine->list_2);
  Array_Construct((int)machine + 524, (int)machine + 620, 12, (int)Vec3_Create);
  machine->unknown_1e8 = 0;
  machine->height = 0xa0000;
  machine->radius = 0x140000;
  machine->is_active = 1;
  machine->unknown_1f8 = 0;
  machine->name_count = 0;
  return machine;
}

void VendingMachine_AddItem(VendingMachine *machine, int unused_value, String *name, int item_type, int stock,
                            int is_hack_only) {
  NameCopy *name_copy;
  NameBuffer *length;
  int name_data;
  short name_count;
  NameCopy *old_name;

  name_copy = NULL;
  length = (NameBuffer *)String_GetTextLength((String *)&name_copy, name);
  if (String_Allocate((String *)&name_copy, (int)length) != NULL) {
    name_copy->max_length = length;
    name_data = (int)name->data;
    String_CopyChars((String *)&name_copy, (char *)(name_data + 8));
  }
  if ((unsigned int)(String_GetLength((String *)&name_copy) & 255) >= 1) {
    name_count = machine->name_count;
    machine->name_count = name_count + 1;
    String_Assign((BoundingBox *)((int)machine + name_count * 4 + 320), (int *)&name_copy);
    ShortArray_Append((Array *)((int)machine + 424), (short)(item_type - 1));
    IntList_Append(&machine->list, 1);
    ShortArray_Append((Array *)((int)machine + 444), stock);
    if (is_hack_only != 0) {
      is_hack_only = 1;
    }
    IntList_Append(&machine->list_2, is_hack_only);
  }
  old_name = name_copy;
  FREE(old_name);
}

int VendingMachine_GetItemStock(VendingMachine *machine, Quad *index) { return machine->unknown_1c0[(int)index]; }

int VendingMachine_GetItemType(VendingMachine *machine, Quad *index) { return machine->unknown_1ac[(int)index]; }

Quad *VendingMachine_GetItemVisible(VendingMachine *machine, Quad *index) {
  VendingMachine *item;

  item = (VendingMachine *)(machine->list.items + (int)index * 4);
  return item->methods;
}

int VendingMachine_IsPlayerFacing(VendingMachine *machine) {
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
  VCALL(app->game->level->player, ENTITY_GET_POSITION)(&to_player, app->game->level->player);
  player_y = to_player.y;
  machine_y = machine->model->position_y;
  player_z = to_player.z;
  machine_z = machine->model->result;
  to_player.x -= (int)machine->model->position;
  to_player.y = player_y - machine_y;
  to_player.z = player_z - machine_z;
  player_direction = GetApp()->game->level->player->facing;
  facing.x = player_direction->x;
  facing.y = player_direction->y;
  direction_z = player_direction->z;
  to_player.y = 0;
  facing.z = direction_z;
  facing.y = 0;
  Vec3_Normalize(&to_player);
  Vec3_Normalize(&facing);
  is_facing = (unsigned int)(((int)ArcCos((int)Vec3_Dot(&to_player, &facing)) >> 16) - 161) < 24;
  if (!(!is_facing || (unsigned int)machine->distance >= 0x1e0000)) {
    return 1;
  }
  return 0;
}

int VendingMachine_IsPlayerInReach(VendingMachine *machine) {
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
  VCALL(app->game->level->player, ENTITY_GET_POSITION)(&player_position, app->game->level->player);
  distance = (int)CollisionMap_GetDistance((CollisionMap *)collision->tree, &player_position,
                                           (Vec3 *)&machine->model->position);
  machine->distance = distance;
  if ((unsigned int)distance < 0x210000) {
    app2 = GetApp();
    VCALL(app2->game->level->player, ENTITY_GET_POSITION)(&player_position, app2->game->level->player);
    height_difference = player_position.y - AT(int, machine->position, 4);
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
    machine_object = machine;
    VCALL(machine_object, 28)(position, machine_object);
    Vec3_Copy(&machine_eye, (Vec3 *)position);
    machine_eye.y += 0x20000;
    sight_collision = GetApp()->game->level->collision;
    return CollisionMap_HasLineOfSight((CollisionMap *)sight_collision->tree, &machine_eye,
                                       (Target3 *)GetApp()->game->level->player);
  }
  return 0;
}

void VendingMachine_LoadModel(VendingMachine *machine, int unused_value) {
  Model *model;
  char *file_name;
  CameraNode **position;

  model = Model_Create(NULL, GetApp()->game->engine);
  machine->model = model;
  switch (machine->machine_kind) {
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
  VCALL(machine->model, MODEL_SET_SCALE)(machine->model, 0, 0, 0);
  VCALL(machine->model, MODEL_SET_ROTATION)(machine->model, 0, 0, 0);
  position = &machine->model->position;
  machine->position = (int)position;
  machine->right = (int)position;
  machine->facing = (int)position;
}

int VendingMachine_RemoveItem(VendingMachine *machine, Quad *index) {
  unsigned int i;
  VendingMachine *item;
  Entry5 *entry;
  String *name;
  int *source;
  int length;
  int buffer;

  for (i = (int)index + 1; (unsigned int)machine->name_count > i; i++) {
    entry = (Entry5 *)((int)machine + i * 4);
    name = (String *)((int)entry + 316);
    source = (int *)&entry->coder;
    length = entry->coder.low;
    if ((unsigned int)length != 0) {
      length = *(int *)length;
    }
    buffer = (int)name->data;
    if (buffer == 0 || (unsigned int)AT(int, buffer, 4) < (unsigned int)length) {
      FREE(buffer);
      if (String_Allocate(name, length) == NULL) {
        goto next_name;
      }
    }
    *(int *)name->data = length;
    String_CopyChars(name, (char *)(*source + 8));
  next_name:;
  }
  machine->name_count = *(unsigned short *)&machine->name_count - 1;
  IdList_Remove((Array *)((int)machine + 424), (Quad *)machine->unknown_1ac[(short)(int)index]);
  item = (VendingMachine *)(machine->list.items + (short)(int)index * 4);
  PointerList_Remove(&machine->list, item->methods);
  IdList_Remove((Array *)((int)machine + 444), (Quad *)(short)(int)index);
  if (index != NULL) {
    index = (Quad *)1;
  }
  PointerList_Remove(&machine->list_2, index);
  machine->unknown_1e4 = *(unsigned short *)&machine->unknown_1e4 - 1;
  machine->name_count = 0;
  return 0;
}

int VendingMachine_Render(VendingMachine *machine) {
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
  App *(*get_app)();
  App *app14;
  App *app15;
  App *app16;
  App *app17;
  char *prompt;

  app = GetApp();
  VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, machine->model, 1);
  if (machine->true_value == 0) {
    return 0;
  }
  switch (machine->machine_kind) {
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
  screen_height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  app3 = GetApp();
  screen_width = VCALL(app3->game->renderer, RENDERER_GET_WIDTH)(app3->game->renderer);
  HintText_Show(GetApp()->game->level->hints, title, (short)((screen_width >> 1) - 10),
                (short)((screen_height >> 1) - 15), 2, 13, 1);
  machine_kind = machine->machine_kind;
  if (machine_kind == 0) {
    app4 = GetApp();
    height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
    app5 = GetApp();
    width = VCALL(app5->game->renderer, RENDERER_GET_WIDTH)(app5->game->renderer);
    HintText_Show(GetApp()->game->level->hints, "Purchase Item (5)", (short)(width >> 1), (short)(height >> 1), 2, 16,
                  1);
    if (machine->unknown_2a2 == 2 || (GetApp()->game->level_number == 2 && GetApp()->game->level->unknown_74 != 1)) {
      return 0;
    }
    app6 = GetApp();
    prompt_y = (short)((VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer) >> 1) + 15);
    app7 = GetApp();
    prompt_x = (short)(VCALL(app7->game->renderer, RENDERER_GET_WIDTH)(app7->game->renderer) >> 1);
    hints = GetApp()->game->level->hints;
    prompt = "Hack (0)";
    HintText_Show(hints, prompt, prompt_x, prompt_y, 2, 16, 1);
  } else if (machine_kind == 4) {
    for (i = 0; *(unsigned int *)&GetApp()->game->pending_sector_list.count > i; i++) {
      entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[i];
      if (entry->entity->type == 5) {
        same_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[i];
        if (same_entry->entity->offset_3.y != 0) {
          app8 = GetApp();
          alarm_height = VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer);
          app9 = GetApp();
          alarm_width = VCALL(app9->game->renderer, RENDERER_GET_WIDTH)(app9->game->renderer);
          HintText_Show(GetApp()->game->level->hints, "Deactivate Alarm (20$)(5)", (short)(alarm_width >> 1),
                        (short)(alarm_height >> 1), 2, 16, 1);
        }
      }
    }
  } else {
    if (machine_kind == 3) {
      app10 = GetApp();
      prompt_y = (short)(VCALL(app10->game->renderer, RENDERER_GET_HEIGHT)(app10->game->renderer) >> 1);
      app11 = GetApp();
      prompt_x = (short)(VCALL(app11->game->renderer, RENDERER_GET_WIDTH)(app11->game->renderer) >> 1);
      hints = GetApp()->game->level->hints;
      prompt = "Swap Gene Upgrades (5)";
    } else if (machine_kind == 1) {
      if (machine->unknown_1e8 != 0) {
        return 0;
      }
      app12 = GetApp();
      prompt_y = (short)(VCALL(app12->game->renderer, RENDERER_GET_HEIGHT)(app12->game->renderer) >> 1);
      app13 = GetApp();
      prompt_x = (short)(VCALL(app13->game->renderer, RENDERER_GET_WIDTH)(app13->game->renderer) >> 1);
      hints = GetApp()->game->level->hints;
      prompt = "Upgrade Weapon (5)";
    } else {
      get_app = GET_HELPER()->GetAppInstance;
      if (machine_kind == 2) {
        app14 = get_app();
        prompt_y = (short)(VCALL(app14->game->renderer, RENDERER_GET_HEIGHT)(app14->game->renderer) >> 1);
        app15 = GetApp();
        prompt_x = (short)(VCALL(app15->game->renderer, RENDERER_GET_WIDTH)(app15->game->renderer) >> 1);
        hints = GetApp()->game->level->hints;
        prompt = "Purchase Gene Upgrades (5)";
      } else {
        app16 = get_app();
        prompt_y = (short)(VCALL(app16->game->renderer, RENDERER_GET_HEIGHT)(app16->game->renderer) >> 1);
        app17 = GetApp();
        prompt_x = (short)(VCALL(app17->game->renderer, RENDERER_GET_WIDTH)(app17->game->renderer) >> 1);
        hints = GetApp()->game->level->hints;
        prompt = "Purchase Item (5)";
      }
    }
    HintText_Show(hints, prompt, prompt_x, prompt_y, 2, 16, 1);
  }
  return 0;
}

void VendingMachine_ShowDisabledModel(VendingMachine *machine) {
  Vec3 position;
  Model *old_model;
  CameraNode *rotation_x;
  int rotation_y;
  CameraNode *rotation_z;
  MethodOffsets *method_table;
  int destructor_offset;
  Model *new_model;
  Model *scaled_model;

  Vec3_Copy(&position, (Vec3 *)&machine->model->position);
  old_model = machine->model;
  rotation_x = old_model->angle_x;
  rotation_y = old_model->angle_y;
  rotation_z = old_model->angle_z;
  if (old_model != NULL) {
    method_table = old_model->methods;
    destructor_offset = method_table->destructor_offset;
    ((Function)(destructor_offset + (int)method_table))(old_model, 1);
  }
  machine->model = NULL;
  new_model = Model_Create(NULL, GetApp()->game->engine);
  machine->model = new_model;
  Model_Load((ModelView *)new_model, "power_to_people_disable.m3d");
  VCALL(machine->model, MODEL_SET_POSITION)(machine->model, &position);
  VCALL(machine->model, MODEL_SET_ROTATION)(machine->model, rotation_x, rotation_y, rotation_z);
  scaled_model = machine->model;
  scaled_model->scale_x = 0x10000;
  scaled_model->scale_y = 0x10000;
  scaled_model->scale_z = 0x10000;
  machine->unknown_1e8 = 1;
}

// Shows the prompt when the player stands at a machine and opens whatever it offers.
int VendingMachine_Update(VendingMachine *machine) {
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
  if (machine->unknown_1f8 != 0) {
    if (VendingMachine_IsPlayerInReach(machine) != 0) {
      machine->radius = 0x70000;
      if (VendingMachine_IsPlayerFacing(machine) != 0) {
        machine->true_value = true_value;
      check_keys:;
        is_shown = Player_SetUseTarget((PlayerView20 *)GetApp()->game->level->player, machine->true_value,
                                       (UseTarget *)machine);
        machine->true_value = is_shown;
        if (is_shown != 0) {
          app = GetApp();
          if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_5) != 0) {
            use_kind = machine->machine_kind;
            if (use_kind == 0) {
              app2 = GetApp();
              VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 6);
            }
            if (machine->machine_kind == 2 || machine->machine_kind == 3 || machine->machine_kind == 1) {
              app3 = GetApp();
              VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 18);
            }
            if (machine->machine_kind == 3) {
              Level_ChangeState(GetApp()->game->level, 11, 10);
              Game_SetStateFlag(GetApp()->game, 25);
              SlotScreen_Reset(GetApp()->game->level->slot_screen);
            } else if (machine->machine_kind == 1) {
              if (machine->unknown_1e8 == 0) {
                Level_ChangeState(GetApp()->game->level, 7, 10);
                app4 = GetApp();
                Shop_Open((Shop3 *)app4->game->level->shop, machine);
              }
            } else if (machine->machine_kind == 4) {
              index = 0;
              bot = NULL;
              for (; *(unsigned int *)&GetApp()->game->pending_sector_list.count > index; index++) {
                entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
                if (entry->entity->type == 4) {
                  bot_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
                  bot = bot_entry->entity;
                  if (bot->is_active_2 != 0) {
                  shut_down_bot:;
                    if (bot != NULL) {
                      if (GetApp()->game->level->player->dollars >= 20) {
                        if (Enemy_TryStartAttack(bot) != 0) {
                          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)machine, bot, 0, 37, NULL);
                          Inventory_SpendDollars((Inventory *)&GetApp()->game->level->player->inventory, 20);
                        }
                      } else {
                        app5 = GetApp();
                        screen_height = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
                        app6 = GetApp();
                        screen_width = VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer);
                        HintText_Show(GetApp()->game->level->hints, "Not enough cash",
                                      (short)((screen_width >> 1) + 15), (short)((screen_height >> 1) - 30), 2, 16, 1);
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
              Level_ChangeState(GetApp()->game->level, 7, 10);
              app4 = GetApp();
              Shop_Open((Shop3 *)app4->game->level->shop, machine);
            }
          release_use_key:;
            key = KEY_5;
            game = GetApp()->game;
            Game_QueueKeyRelease(game, key);
          } else {
            app7 = GetApp();
            if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_0) != 0) {
              hack_kind = machine->machine_kind;
              if (hack_kind == 0 && machine->unknown_2a2 != 2) {
                helpers = GET_HELPER();
                if (GetApp()->game->level_number == 2) {
                  if (helpers->GetAppInstance()->game->level->unknown_74 != 0) {
                    if (GetApp()->game->level->hacking == NULL) {
                      hacking = HackingGame_Create(NULL);
                      GetApp()->game->level->hacking = hacking;
                    }
                    HackingGame_SetUpSprites(GetApp()->game->level->hacking);
                    HackingGame_Start(GetApp()->game->level->hacking, machine->unknown_29e, machine->unknown_2a0,
                                      (LootTarget *)machine, machine->unknown_29c);
                    Level_ChangeState(GetApp()->game->level, 6, 10);
                    machine->unknown_2a2 = 1;
                    app8 = GetApp();
                  release_hack_key:;
                    game = app8->game;
                    key = KEY_0;
                    Game_QueueKeyRelease(game, key);
                  }
                } else {
                  if (helpers->GetAppInstance()->game->level->hacking == NULL) {
                    new_hacking = HackingGame_Create(NULL);
                    GetApp()->game->level->hacking = new_hacking;
                  }
                  HackingGame_SetUpSprites(GetApp()->game->level->hacking);
                  HackingGame_Start(GetApp()->game->level->hacking, machine->unknown_29e, machine->unknown_2a0,
                                    (LootTarget *)machine, machine->unknown_29c);
                  Level_ChangeState(GetApp()->game->level, 6, 10);
                  machine->unknown_2a2 = 1;
                  app8 = GetApp();
                  goto release_hack_key;
                }
              }
            }
          }
        }
      } else {
        machine->true_value = 0;
      }
    } else {
      machine->radius = 0x140000;
      machine->unknown_1f8 = 0;
      machine->true_value = 0;
      Player_SetUseTarget((PlayerView20 *)GetApp()->game->level->player, machine->true_value, (UseTarget *)machine);
      goto check_hint;
    }
  } else {
  check_hint:;
    if (machine->true_value != 0) {
      goto check_keys;
    }
  }
  machine->is_moving = 0;
  return 0;
}

Quad *VendingMachine_Destroy(VendingMachine *machine, int should_free) {
  Quad *result;

  machine->methods = (Quad *)VendingMachine_methods;
  machine->list.count = 0;
  machine->unknown_1b0 = 0;
  machine->list_2.count = 0;
  machine->unknown_1c4 = 0;
  if (machine->model != NULL) {
    VCALL(machine->model, MODEL_DESTROY)(machine->model, 1);
    machine->model = NULL;
  }
  Array_Destruct((int)machine + 608, (int)machine + 512, -12, (int)PointSlot_Destroy);
  PointerList_Destroy2(&machine->list_2, 0);
  IntList_DestroyAlternate((Array *)((int)machine + 444), 0);
  IntList_DestroyAlternate((Array *)((int)machine + 424), 0);
  PointerList_Destroy2(&machine->list, 0);
  Array_Destruct((int)machine + 396, (int)machine + 316, -4, (int)String_Destroy);
  result = EntityBase_Destroy((EntityBase *)machine, 0);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)machine);
  }
  return result;
}

// Pays for the highlighted item in the vending machine and hands it to the player.
void SupplyStore_BuySelected(SupplyStore *store) {
  unsigned int item_type;
  Shop2 *shop;
  ShopItemInfo *item_info;
  int price;
  BrewHelpers *helpers;
  unsigned short grenade_reserve;
  int grenade_total;
  unsigned char grenade_pack;
  Shop2 *grenade_shop;
  unsigned short *clamped_ammo;
  unsigned short *ammo;
  unsigned short pistol_reserve_3;
  short total_ammo;
  unsigned char pistol_pack_3;
  Shop2 *pistol_shop_3;
  App *app;
  unsigned short pistol_reserve_2;
  unsigned char pistol_pack_2;
  Shop2 *pistol_shop_2;
  unsigned short pistol_reserve;
  unsigned char pistol_pack;
  Shop2 *pistol_shop;
  unsigned short machine_gun_reserve_3;
  unsigned char machine_gun_pack_3;
  Shop2 *machine_gun_shop_3;
  App *app2;
  unsigned short machine_gun_reserve_2;
  unsigned char machine_gun_pack_2;
  Shop2 *machine_gun_shop_2;
  unsigned short machine_gun_reserve;
  unsigned char machine_gun_pack;
  Shop2 *machine_gun_shop;
  BrewHelpers *helpers2;
  unsigned short shotgun_reserve_3;
  int shotgun_total_3;
  unsigned char shotgun_pack_3;
  Shop2 *shotgun_shop_3;
  App *app3;
  BrewHelpers *helpers3;
  unsigned short shotgun_reserve_2;
  int shotgun_total_2;
  unsigned char shotgun_pack_2;
  Shop2 *shotgun_shop_2;
  BrewHelpers *helpers4;
  unsigned short shotgun_reserve;
  int shotgun_total;
  unsigned char shotgun_pack;
  Shop2 *shotgun_shop;
  int health_gain;
  int inventory;
  int use_tonic_bonus;
  VendingMachine *machine;
  short selected;
  App *app4;
  Shop2 *paid_shop;
  unsigned short max_ammo;
  unsigned short ammo_bought;

  GetApp();
  if (VendingMachine_GetItemVisible(store->shop->machine, (Quad *)store->shop->selected_index) == NULL) {
    return;
  }
  item_type = VendingMachine_GetItemType(store->shop->machine, (Quad *)store->shop->selected_index);
  shop = store->shop;
  item_info = (ShopItemInfo *)((int)shop + 187 * item_type * 8);
  if (shop->machine->unknown_2a2 == 2) {
    price = item_info->hacked_price;
  } else {
    price = item_info->price;
  }
  switch (item_type) {
  default:
    break;
  case 5:
    if (Inventory_AddFirstAidKit((Inventory *)((int)shop->player + 320)) == 0) {
      break;
    }
    Inventory_SpendDollars((Inventory *)((int)store->shop->player + 320), price);
    machine = store->shop->machine;
    selected = store->shop->selected_index;
    machine->unknown_1c0[selected] = VendingMachine_GetItemStock(machine, (Quad *)selected) - 1;
    break;
  case 6:
    if (Inventory_AddEveHypo((Inventory *)((int)shop->player + 320)) == 0) {
      break;
    }
    Inventory_SpendDollars((Inventory *)((int)store->shop->player + 320), price);
    machine = store->shop->machine;
    selected = store->shop->selected_index;
    machine->unknown_1c0[selected] = VendingMachine_GetItemStock(machine, (Quad *)selected) - 1;
    break;
  case 1:
    health_gain = GetApp()->game->level->values->large_hypo_amount;
  add_health:;
    inventory = (int)store->shop->player + 320;
    use_tonic_bonus = 0;
  apply_health:;
    Player_ChangeHealth((PlayerView4 *)inventory, health_gain, use_tonic_bonus);
    Inventory_SpendDollars((Inventory *)((int)store->shop->player + 320), price);
    machine = store->shop->machine;
    selected = store->shop->selected_index;
    machine->unknown_1c0[selected] = VendingMachine_GetItemStock(machine, (Quad *)selected) - 1;
    break;
  case 4:
    health_gain = GetApp()->game->level->values->small_hypo_amount;
    goto add_health;
  case 3:
    use_tonic_bonus = 1;
    health_gain = GetApp()->game->level->values->drink_health_amount;
    inventory = (int)store->shop->player + 320;
    goto apply_health;
  case 17:
    shop->player->auto_hack_tools = *(unsigned short *)&shop->player->auto_hack_tools + 1;
    Inventory_SpendDollars((Inventory *)((int)store->shop->player + 320), price);
    machine = store->shop->machine;
    selected = store->shop->selected_index;
    machine->unknown_1c0[selected] = VendingMachine_GetItemStock(machine, (Quad *)selected) - 1;
    break;
  case 2:
    Player_ChangeHealth((PlayerView4 *)((int)store->shop->player + 320),
                        GetApp()->game->level->values->meal_health_amount, 1);
    Player_AddEve((PlayerView5 *)((int)store->shop->player + 320), GetApp()->game->level->values->meal_eve_amount);
    Inventory_SpendDollars((Inventory *)((int)store->shop->player + 320), price);
    machine = store->shop->machine;
    selected = store->shop->selected_index;
    machine->unknown_1c0[selected] = VendingMachine_GetItemStock(machine, (Quad *)selected) - 1;
    break;
  case 13:
    pistol_reserve = GetApp()->game->level->player->pistol_ammo;
    total_ammo = (short)(pistol_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->clip);
    pistol_pack = *(signed char *)&GetApp()->game->level->values->pistol_ammo_pickup;
    pistol_shop = store->shop;
    if (pistol_pack + total_ammo > GetApp()->game->level->values->pistol_ammo_max) {
      clamped_ammo = (unsigned short *)&pistol_shop->player->pistol_ammo;
      max_ammo = GetApp()->game->level->values->pistol_ammo_max;
    fill_to_max:;
      *(short *)&*clamped_ammo = max_ammo - (unsigned short)total_ammo + *clamped_ammo;
    } else {
      ammo = (unsigned short *)&pistol_shop->player->pistol_ammo;
      app = GetApp();
    add_pistol_pack:;
      ammo_bought = app->game->level->values->pistol_ammo_pickup;
    add_pack:;
      *(short *)&*ammo = ammo_bought + *ammo;
    }
    Inventory_SpendDollars((Inventory *)((int)store->shop->player + 320), price);
    machine = store->shop->machine;
    selected = store->shop->selected_index;
    machine->unknown_1c0[selected] = VendingMachine_GetItemStock(machine, (Quad *)selected) - 1;
    break;
  case 14:
    pistol_reserve_2 = GetApp()->game->level->player->pistol_special_ammo;
    total_ammo = (short)(pistol_reserve_2 + *(unsigned short *)&GetApp()->game->level->player->pistol->third_clip);
    pistol_pack_2 = *(signed char *)&GetApp()->game->level->values->pistol_ammo_pickup;
    pistol_shop_2 = store->shop;
    if (pistol_pack_2 + total_ammo > GetApp()->game->level->values->pistol_special_ammo_max) {
      clamped_ammo = (unsigned short *)&pistol_shop_2->player->pistol_ammo_2;
      max_ammo = GetApp()->game->level->values->pistol_special_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&pistol_shop_2->player->pistol_ammo_2;
    app = GetApp();
    goto add_pistol_pack;
  case 15:
    pistol_reserve_3 = GetApp()->game->level->player->pistol_piercing_ammo;
    total_ammo = (short)(pistol_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->pistol->second_clip);
    pistol_pack_3 = *(signed char *)&GetApp()->game->level->values->pistol_ammo_pickup;
    pistol_shop_3 = store->shop;
    if (pistol_pack_3 + total_ammo > GetApp()->game->level->values->pistol_piercing_ammo_max) {
      clamped_ammo = (unsigned short *)&pistol_shop_3->player->pistol_ammo_3;
      max_ammo = GetApp()->game->level->values->pistol_piercing_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&pistol_shop_3->player->pistol_ammo_3;
    app = GetApp();
    goto add_pistol_pack;
  case 7:
    helpers4 = GET_HELPER();
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_reserve = helpers4->GetAppInstance()->game->level->player->shotgun_ammo;
      shotgun_total = (short)(shotgun_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->clip);
    } else {
      shotgun_total = helpers4->GetAppInstance()->game->level->player->shotgun_ammo;
    }
    shotgun_pack = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_pickup;
    total_ammo = (short)shotgun_total;
    shotgun_shop = store->shop;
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
    helpers3 = GET_HELPER();
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_reserve_2 = helpers3->GetAppInstance()->game->level->player->shotgun_second_ammo;
      shotgun_total_2 =
          (short)(shotgun_reserve_2 + *(unsigned short *)&GetApp()->game->level->player->shotgun->second_clip);
    } else {
      shotgun_total_2 = helpers3->GetAppInstance()->game->level->player->shotgun_second_ammo;
    }
    shotgun_pack_2 = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_pickup;
    total_ammo = (short)shotgun_total_2;
    shotgun_shop_2 = store->shop;
    if (shotgun_pack_2 + shotgun_total_2 > GetApp()->game->level->values->shotgun_second_ammo_max) {
      clamped_ammo = (unsigned short *)&shotgun_shop_2->player->shotgun_ammo_2;
      max_ammo = GetApp()->game->level->values->shotgun_second_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&shotgun_shop_2->player->shotgun_ammo_2;
    app3 = GetApp();
    goto add_shotgun_pack;
  case 9:
    helpers2 = GET_HELPER();
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_reserve_3 = helpers2->GetAppInstance()->game->level->player->shotgun_third_ammo;
      shotgun_total_3 =
          (short)(shotgun_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->shotgun->third_clip);
    } else {
      shotgun_total_3 = helpers2->GetAppInstance()->game->level->player->shotgun_third_ammo;
    }
    shotgun_pack_3 = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_pickup;
    total_ammo = (short)shotgun_total_3;
    shotgun_shop_3 = store->shop;
    if (shotgun_pack_3 + shotgun_total_3 > GetApp()->game->level->values->shotgun_third_ammo_max) {
      clamped_ammo = (unsigned short *)&shotgun_shop_3->player->shotgun_ammo_3;
      max_ammo = GetApp()->game->level->values->shotgun_third_ammo_max;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&shotgun_shop_3->player->shotgun_ammo_3;
    app3 = GetApp();
    goto add_shotgun_pack;
  case 10:
    machine_gun_reserve = GetApp()->game->level->player->machine_gun_ammo;
    total_ammo = (short)(machine_gun_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->clip);
    machine_gun_pack = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_pickup;
    machine_gun_shop = store->shop;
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
    machine_gun_reserve_2 = GetApp()->game->level->player->machine_gun_piercing_rounds;
    total_ammo =
        (short)(machine_gun_reserve_2 + *(unsigned short *)&GetApp()->game->level->player->machine_gun->second_clip);
    machine_gun_pack_2 = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_pickup;
    machine_gun_shop_2 = store->shop;
    if (machine_gun_pack_2 + total_ammo > GetApp()->game->level->values->max_machine_gun_ammo_2) {
      clamped_ammo = (unsigned short *)&machine_gun_shop_2->player->machine_gun_ammo_2;
      max_ammo = GetApp()->game->level->values->max_machine_gun_ammo_2;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&machine_gun_shop_2->player->machine_gun_ammo_2;
    app2 = GetApp();
    goto add_machine_gun_pack;
  case 12:
    machine_gun_reserve_3 = GetApp()->game->level->player->machine_gun_antipersonnel_rounds;
    total_ammo =
        (short)(machine_gun_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip);
    machine_gun_pack_3 = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_pickup;
    machine_gun_shop_3 = store->shop;
    if (machine_gun_pack_3 + total_ammo > GetApp()->game->level->values->max_machine_gun_ammo_3) {
      clamped_ammo = (unsigned short *)&machine_gun_shop_3->player->machine_gun_ammo_3;
      max_ammo = GetApp()->game->level->values->max_machine_gun_ammo_3;
      goto fill_to_max;
    }
    ammo = (unsigned short *)&machine_gun_shop_3->player->machine_gun_ammo_3;
    app2 = GetApp();
    goto add_machine_gun_pack;
  case 16:
    helpers = GET_HELPER();
    if (GetApp()->game->level->player->grenade_launcher != NULL) {
      grenade_reserve = helpers->GetAppInstance()->game->level->player->grenade_ammo;
      grenade_total =
          (short)(grenade_reserve + *(unsigned short *)&GetApp()->game->level->player->grenade_launcher->loaded_ammo);
    } else {
      grenade_total = helpers->GetAppInstance()->game->level->player->grenade_ammo;
    }
    grenade_pack = *(signed char *)&GetApp()->game->level->values->grenade_ammo_pickup;
    total_ammo = (short)grenade_total;
    grenade_shop = store->shop;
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
  VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 2);
  if (item_type - 7 <= 9) {
    paid_shop = store->shop;
    Player_UpdateWeapons((Player *)paid_shop->player);
  }
  Shop_ShowItemText((Shop *)store->shop, store->shop->selected_index);
}

void SupplyStore_Draw(SupplyStore *store, int unused_value) {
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
  FormatFunction *format;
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

  if (store->shop->arrow_sprite == NULL) {
    return;
  }
  app = GetApp();
  screen_width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  helpers = GET_HELPER();
  if (store->shop->machine->unknown_2a2 != 2) {
    helpers2 = GET_HELPER();
    if (helpers->GetAppInstance()->game->level_number == 2) {
      if (helpers2->GetAppInstance()->game->level->unknown_74 != 0) {
        app3 = GetApp();
        TextDrawer_DrawText(app3->game->text, "Hack (LSK)", 10, screen_height - 15, 10, 0);
      }
    } else {
      app3 = helpers2->GetAppInstance();
      TextDrawer_DrawText(app3->game->text, "Hack (LSK)", 10, screen_height - 15, 10, 0);
    }
  } else {
    TextDrawer_DrawText(helpers->GetAppInstance()->game->text, "HACKED", 10, screen_height - 15, 10, 0);
    TextDrawer_ClearGreyedOut(GetApp()->game->text);
  }
  prompt_y = screen_height - 15;
  TextDrawer_DrawText(GetApp()->game->text, "Buy (OK)", 0, prompt_y, 10, 1);
  TextDrawer_DrawText(GetApp()->game->text, "Close (RSK)", screen_width - 68, prompt_y, 10, 0);
  Sprite_SetSize(store->shop->arrow_sprite, 0, 0, 0x370000, 0x220000);
  Sprite_SetTextureRect(store->shop->arrow_sprite, 0, 0, 0x380000, 0x220000);
  store->shop->arrow_sprite->is_blended = 1;
  app4 = GetApp();
  scaled_arrow_y = 20 * VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  scaled_arrow_x = 175 * VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  Sprite_SetPosition(store->shop->arrow_sprite,
                     ((int)(scaled_arrow_x + ((unsigned int)(scaled_arrow_x >> 31) >> 24)) >> 8) * 0x10000,
                     ((int)(scaled_arrow_y + ((unsigned int)(scaled_arrow_y >> 31) >> 24)) >> 8) * 0x10000);
  Sprite_Render(store->shop->arrow_sprite, 0);
  dollars = store->shop->player->dollars;
  if (dollars < 10) {
    SPRINTF(&dollar_text, "000%d", dollars);
  } else if (dollars < 100) {
    SPRINTF(&dollar_text, "00%d", dollars);
  } else {
    format = (FormatFunction *)GET_HELPER()->sprintf;
    if (dollars < 1000) {
      ((Function)format)(&dollar_text, "0%d", dollars);
    } else {
      ((Function)format)(&dollar_text, "%d", dollars);
    }
  }
  dollar_pointer = (int)&dollar_text;
  String_CreateFromTextRef((String *)&digits_name, (ImageSource *)&dollar_pointer, NULL);
  STRCPY(digits, String_GetText((String *)&digits_name));
  digit = 0;
  do {
    app6 = GetApp();
    scaled_digit_y = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) * 32;
    app7 = GetApp();
    scaled_digit_x = 183 * VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
    TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[digit],
                                ((int)(scaled_digit_x + ((unsigned int)(scaled_digit_x >> 31) >> 24)) >> 8) +
                                    digit * 12 - 1,
                                (int)(scaled_digit_y + ((unsigned int)(scaled_digit_y >> 31) >> 24)) >> 8, 17, NULL);
    digit = (short)(digit + 1);
  } while (digit < 4);
  SupplyStore_DrawOwnedCount(store);
  if (store->shop->selected_index > 0) {
    Sprite_SetTextureRect(store->shop->arrow_sprite, 0x110000, 0xf20000, 0x1e0000, 0xff0000);
    Sprite_SetSize(store->shop->arrow_sprite, 0, 0, 0xd0000, 0xd0000);
    app8 = GetApp();
    scaled_up_y = 130 * VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
    app9 = GetApp();
    Sprite_SetPosition(store->shop->arrow_sprite,
                       (VCALL(app9->game->renderer, RENDERER_GET_WIDTH)(app9->game->renderer) - 20) << 16,
                       ((int)(scaled_up_y + ((unsigned int)(scaled_up_y >> 31) >> 24)) >> 8) + 1 << 16);
    store->shop->arrow_sprite->is_blended = 1;
    Sprite_Render(store->shop->arrow_sprite, 0);
  }
  if (store->shop->machine->unknown_1e4 - 1 > store->shop->selected_index) {
    Sprite_SetTextureRect(store->shop->arrow_sprite, 0x200000, 0xf20000, 0x2d0000, 0xff0000);
    Sprite_SetSize(store->shop->arrow_sprite, 0, 0, 0xd0000, 0xd0000);
    app10 = GetApp();
    scaled_down_y = 132 * VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    app11 = GetApp();
    Sprite_SetPosition(store->shop->arrow_sprite,
                       (VCALL(app11->game->renderer, RENDERER_GET_WIDTH)(app11->game->renderer) - 20) << 16,
                       ((int)(scaled_down_y + ((unsigned int)(scaled_down_y >> 31) >> 24)) >> 8) + 97 << 16);
    store->shop->arrow_sprite->is_blended = 1;
    Sprite_Render(store->shop->arrow_sprite, 0);
  }
  old_text = digits_name;
  FREE(old_text);
}

void SupplyStore_DrawOwnedCount(SupplyStore *store) {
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

  item_type = (Quad *)VendingMachine_GetItemType(store->shop->machine, (Quad *)store->shop->selected_index);
  SPRINTF(text, "You Have : ");
  app = GetApp();
  scaled_x = 60 * VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
  app2 = GetApp();
  scaled_y = 30 * VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  switch ((int)item_type - 5) {
  default:
    SPRINTF(text, "%s", text);
    break;
  case 0:
    SPRINTF(text, "%s%d/7", text, store->shop->player->first_aid_kits);
    break;
  case 1:
    SPRINTF(text, "%s%d/7", text, store->shop->player->eve_hypos);
    break;
  case 12:
    SPRINTF(text, "%s%d/5", text, store->shop->player->auto_hack_tools);
    break;
  case 8:
    pistol_max = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
    SPRINTF(text, "%s%d/%d", text, GetApp()->game->level->player->pistol->clip + store->shop->player->pistol_ammo,
            pistol_max);
    break;
  case 9:
    pistol_max_2 = *(signed char *)&GetApp()->game->level->values->pistol_special_ammo_max;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->pistol->second_clip + store->shop->player->pistol_ammo_2, pistol_max_2);
    break;
  case 10:
    pistol_max_3 = *(signed char *)&GetApp()->game->level->values->pistol_piercing_ammo_max;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->pistol->third_clip + store->shop->player->pistol_ammo_3, pistol_max_3);
    break;
  case 2:
    shotgun_loaded = 0;
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_loaded = GetApp()->game->level->player->shotgun->clip;
    }
    SPRINTF(text, "%s%d/%d", text, store->shop->player->shotgun_ammo + shotgun_loaded,
            GetApp()->game->level->values->shotgun_ammo_max);
    break;
  case 3:
    shotgun_loaded_2 = 0;
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_loaded_2 = GetApp()->game->level->player->shotgun->second_clip;
    }
    SPRINTF(text, "%s%d/%d", text, store->shop->player->shotgun_ammo_2 + shotgun_loaded_2,
            GetApp()->game->level->values->shotgun_second_ammo_max);
    break;
  case 4:
    shotgun_loaded_3 = 0;
    if (GetApp()->game->level->player->shotgun != NULL) {
      shotgun_loaded_3 = GetApp()->game->level->player->shotgun->third_clip;
    }
    SPRINTF(text, "%s%d/%d", text, store->shop->player->shotgun_ammo_3 + shotgun_loaded_3,
            GetApp()->game->level->values->shotgun_third_ammo_max);
    break;
  case 5:
    machine_gun_max = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->machine_gun->clip + store->shop->player->machine_gun_ammo, machine_gun_max);
    break;
  case 6:
    machine_gun_max_2 = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_2;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->machine_gun->third_clip + store->shop->player->machine_gun_ammo_2,
            machine_gun_max_2);
    break;
  case 7:
    machine_gun_max_3 = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
    SPRINTF(text, "%s%d/%d", text,
            GetApp()->game->level->player->machine_gun->second_clip + store->shop->player->machine_gun_ammo_3,
            machine_gun_max_3);
    break;
  case 11:
    grenade_loaded = 0;
    if (GetApp()->game->level->player->grenade_launcher != NULL) {
      grenade_loaded = GetApp()->game->level->player->grenade_launcher->loaded_ammo;
    }
    SPRINTF(text, "%s%d/%d", text, store->shop->player->grenade_ammo + grenade_loaded,
            GetApp()->game->level->values->grenade_ammo_max);
    break;
  }
  TextDrawer_DrawText(GetApp()->game->text, text,
                      (short)((int)(scaled_x + ((unsigned int)(scaled_x >> 31) >> 24)) >> 8),
                      (short)((int)(scaled_y + ((unsigned int)(scaled_y >> 31) >> 24)) >> 8), 10, 0);
}

// Takes things off the shop shelf once the player can't carry any more of them.
void SupplyStore_HideFullItems(SupplyStore *store, int unused_index, VendingMachine *unused_machine, int unused_value) {
  Shop2 *shop;
  int i;
  short item_type;
  VendingMachine *item;
  BrewHelpers *helpers;
  short grenade_reserve;
  short grenade_loaded;
  Shop2 *current_shop;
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

  for (i = 0; (shop = store->shop)->machine->unknown_1e4 > i; i = (short)(i + 1)) {
    item_type = shop->machine->unknown_1ac[i];
    item = (VendingMachine *)(shop->machine->list.items + i * 4);
    if (item->methods != NULL) {
      switch (item_type - 5) {
      default:
        break;
      case 0:
        if (shop->player->first_aid_kits < 7) {
          break;
        }
      hide_item:;
        item->methods = NULL;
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
        pistol_reserve = store->shop->player->pistol_ammo;
        pistol_loaded = GetApp()->game->level->player->pistol->clip;
        if (pistol_loaded + pistol_reserve < GetApp()->game->level->values->pistol_ammo_max) {
          break;
        }
      hide_ammo:;
        current_shop = store->shop;
      hide_ammo_no_gun:;
        item = (VendingMachine *)(current_shop->machine->list.items + i * 4);
        goto hide_item;
      case 9:
        pistol_reserve_2 = store->shop->player->pistol_ammo_2;
        pistol_loaded_2 = GetApp()->game->level->player->pistol->third_clip;
        if (pistol_loaded_2 + pistol_reserve_2 >= GetApp()->game->level->values->pistol_special_ammo_max) {
          goto hide_ammo;
        }
        break;
      case 10:
        pistol_reserve_3 = store->shop->player->pistol_ammo_3;
        pistol_loaded_3 = GetApp()->game->level->player->pistol->second_clip;
        if (pistol_loaded_3 + pistol_reserve_3 >= GetApp()->game->level->values->pistol_piercing_ammo_max) {
          goto hide_ammo;
        }
        break;
      case 2:
        helpers4 = GET_HELPER();
        if (GetApp()->game->level->player->shotgun != NULL) {
          shotgun_reserve = store->shop->player->shotgun_ammo;
          shotgun_loaded = helpers4->GetAppInstance()->game->level->player->shotgun->clip;
          if (shotgun_loaded + shotgun_reserve >= GetApp()->game->level->values->shotgun_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = store->shop;
          if (helpers4->GetAppInstance()->game->level->values->shotgun_ammo_max <= current_shop->player->shotgun_ammo) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      case 3:
        helpers3 = GET_HELPER();
        if (GetApp()->game->level->player->shotgun != NULL) {
          shotgun_reserve_2 = store->shop->player->shotgun_ammo_2;
          shotgun_loaded_2 = helpers3->GetAppInstance()->game->level->player->shotgun->second_clip;
          if (shotgun_loaded_2 + shotgun_reserve_2 >= GetApp()->game->level->values->shotgun_second_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = store->shop;
          if (helpers3->GetAppInstance()->game->level->values->shotgun_second_ammo_max <=
              current_shop->player->shotgun_ammo_2) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      case 4:
        helpers2 = GET_HELPER();
        if (GetApp()->game->level->player->shotgun != NULL) {
          shotgun_reserve_3 = store->shop->player->shotgun_ammo_3;
          shotgun_loaded_3 = helpers2->GetAppInstance()->game->level->player->shotgun->third_clip;
          if (shotgun_loaded_3 + shotgun_reserve_3 >= GetApp()->game->level->values->shotgun_third_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = store->shop;
          if (helpers2->GetAppInstance()->game->level->values->shotgun_third_ammo_max <=
              current_shop->player->shotgun_ammo_3) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      case 5:
        machine_gun_reserve = store->shop->player->machine_gun_ammo;
        machine_gun_loaded = GetApp()->game->level->player->machine_gun->clip;
        if (machine_gun_loaded + machine_gun_reserve >= GetApp()->game->level->values->machine_gun_ammo_max) {
          goto hide_ammo;
        }
        break;
      case 6:
        machine_gun_reserve_2 = store->shop->player->machine_gun_ammo_2;
        machine_gun_loaded_2 = GetApp()->game->level->player->machine_gun->second_clip;
        if (machine_gun_loaded_2 + machine_gun_reserve_2 >= GetApp()->game->level->values->max_machine_gun_ammo_2) {
          goto hide_ammo;
        }
        break;
      case 7:
        machine_gun_reserve_3 = store->shop->player->machine_gun_ammo_3;
        machine_gun_loaded_3 = GetApp()->game->level->player->machine_gun->third_clip;
        if (machine_gun_loaded_3 + machine_gun_reserve_3 >= GetApp()->game->level->values->max_machine_gun_ammo_3) {
          goto hide_ammo;
        }
        break;
      case 11:
        helpers = GET_HELPER();
        if (GetApp()->game->level->player->grenade_launcher != NULL) {
          grenade_reserve = store->shop->player->grenade_ammo;
          grenade_loaded = helpers->GetAppInstance()->game->level->player->grenade_launcher->loaded_ammo;
          if (grenade_loaded + grenade_reserve >= GetApp()->game->level->values->grenade_ammo_max) {
            goto hide_ammo;
          }
        } else {
          current_shop = store->shop;
          if (helpers->GetAppInstance()->game->level->values->grenade_ammo_max <= current_shop->player->grenade_ammo) {
            goto hide_ammo_no_gun;
          }
        }
        break;
      }
    }
  }
}

void SupplyStore_HideUnaffordable(SupplyStore *store) {
  short money;
  VendingMachine *machine;
  int i;
  VendingMachine *stock_machine;
  int index;
  VendingMachine *locked_machine;
  int j;
  int *is_hack_only;
  VendingMachine *locked_item;
  short stock;
  ShopItemInfo *item_info;
  VendingMachine *hidden_item;
  VendingMachine *shown_item;
  int unused_value;

  money = store->shop->player->dollars;
  for (i = 0; (machine = store->shop->machine)->unknown_1e4 > i; i = (short)(i + 1)) {
    item_info = (ShopItemInfo *)((int)store->shop + 187 * machine->unknown_1ac[i] * 8);
    if (machine->unknown_2a2 == 2) {
      if (item_info->hacked_price > money) {
        hidden_item = (VendingMachine *)(machine->list.items + i * 4);
        hidden_item->methods = NULL;
      } else {
        shown_item = (VendingMachine *)(machine->list.items + i * 4);
        shown_item->methods = (Quad *)1;
      }
    } else if (item_info->price > money) {
      hidden_item = (VendingMachine *)(machine->list.items + i * 4);
      hidden_item->methods = NULL;
    } else {
      shown_item = (VendingMachine *)(machine->list.items + i * 4);
      shown_item->methods = (Quad *)1;
    }
  }
  index = 0;
  while ((stock_machine = store->shop->machine)->unknown_1e4 > index) {
    stock = stock_machine->unknown_1c0[index];
    if (stock < 1) {
      stock_machine = (VendingMachine *)(stock_machine->list.items + index * 4);
    }
    index = (short)(index + 1);
    if (stock >= 1) {
      continue;
    }
    stock_machine->methods = NULL;
  }
  for (j = 0; (locked_machine = store->shop->machine)->unknown_1e4 > j; j = (short)(j + 1)) {
    is_hack_only = (int *)(locked_machine->list_2.items + j * 4);
    if (*is_hack_only != 0) {
      locked_item = (VendingMachine *)(locked_machine->list.items + j * 4);
      if (locked_machine->unknown_2a2 != 2) {
        locked_item->methods = NULL;
      }
    }
  }
  SupplyStore_HideFullItems(store, j, locked_machine, unused_value);
}

void UpgradeStore_Draw(UpgradeStore *store, int unused_value) {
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
  screen_width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  app3 = GetApp();
  scaled_text_x = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) * 65;
  app4 = GetApp();
  engine_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  scaled_text_y = engine_height * 16 - engine_height;
  SPRINTF(message, "Select An Upgrade. (This machine will be disabled after the upgrade is applied.)");
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  TextDrawer_WrapText(GetApp()->game->text, message, 160);
  TextDrawer_DrawAllLines(GetApp()->game->text,
                          (short)((int)(scaled_text_x + ((unsigned int)(scaled_text_x >> 31) >> 24)) >> 8),
                          (short)((int)(scaled_text_y + ((unsigned int)(scaled_text_y >> 31) >> 24)) >> 8), 10, 0);
  prompt_y = screen_height - 15;
  TextDrawer_DrawText(GetApp()->game->text, "Select (OK)", 0, prompt_y, 10, 1);
  TextDrawer_DrawText(GetApp()->game->text, "Close (RSK)", screen_width - 68, prompt_y, 10, 0);
  if (store->shop->selected_index > 0) {
    Sprite_SetTextureRect(store->shop->arrow_sprite, 0x110000, 0xf20000, 0x1e0000, 0xff0000);
    Sprite_SetSize(store->shop->arrow_sprite, 0, 0, 0xd0000, 0xd0000);
    app5 = GetApp();
    scaled_up_y = 130 * VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
    app6 = GetApp();
    Sprite_SetPosition(store->shop->arrow_sprite,
                       (VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer) - 20) << 16,
                       ((int)(scaled_up_y + ((unsigned int)(scaled_up_y >> 31) >> 24)) >> 8) + 1 << 16);
    store->shop->arrow_sprite->is_blended = 1;
    Sprite_Render(store->shop->arrow_sprite, 0);
  }
  if (store->shop->machine->unknown_1e4 - 1 > store->shop->selected_index) {
    Sprite_SetTextureRect(store->shop->arrow_sprite, 0x200000, 0xf20000, 0x2d0000, 0xff0000);
    Sprite_SetSize(store->shop->arrow_sprite, 0, 0, 0xd0000, 0xd0000);
    app7 = GetApp();
    scaled_down_y = 132 * VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
    app8 = GetApp();
    Sprite_SetPosition(store->shop->arrow_sprite,
                       (VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer) - 20) << 16,
                       ((int)(scaled_down_y + ((unsigned int)(scaled_down_y >> 31) >> 24)) >> 8) + 97 << 16);
    store->shop->arrow_sprite->is_blended = 1;
    Sprite_Render(store->shop->arrow_sprite, 0);
  }
}

void UpgradeStore_HideMissingWeapons(UpgradeStore *store) {
  int i;

  for (i = 0; store->shop->machine->unknown_1e4 > i; i = (short)(i + 1)) {
    switch (store->shop->machine->unknown_1ac[i] - 1) {
    default:
      break;
    case 0:
    case 1:
      if (GetApp()->game->level->player->shotgun != NULL && GetApp()->game->level->player->shotgun->is_owned != 0) {
        break;
      }
      store->unknown_4 = 0;
      store->unknown_8 = 0;
      break;
    case 2:
    case 7:
      if (GetApp()->game->level->player->pistol != NULL && GetApp()->game->level->player->pistol->is_owned != 0) {
        break;
      }
      store->unknown_c = 0;
      store->unknown_20 = 0;
      break;
    case 3:
    case 4:
      if (GetApp()->game->level->player->machine_gun != NULL &&
          GetApp()->game->level->player->machine_gun->is_owned != 0) {
        break;
      }
      store->unknown_10 = 0;
      store->unknown_14 = 0;
      break;
    case 5:
    case 6:
      if (GetApp()->game->level->player->grenade_launcher != NULL &&
          GetApp()->game->level->player->grenade_launcher->is_owned != 0) {
        break;
      }
      store->unknown_18 = 0;
      store->unknown_1c = 0;
      break;
    }
  }
}

BrewHelpers *UpgradeStore_Refresh(UpgradeStore *store) {
  App *app;
  Quad *i;
  App *app2;
  int screen_width;
  int description;
  short item_type;
  VendingMachine *item;
  Shop *shop;

  if (store->unknown_30 != 0) {
    UpgradeStore_HideMissingWeapons(store);
    store->unknown_30 = 0;
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 2);
  }
  for (i = NULL; store->shop->machine->unknown_1e4 > (int)i; i = (Quad *)(short)((int)i + 1)) {
    item_type = store->shop->machine->unknown_1ac[(int)i];
    item = (VendingMachine *)(store->shop->machine->list.items + item_type * 4);
    if (item->methods != NULL && *(int *)((int)GetApp()->game->level->player + item_type * 4 + 408) != 0) {
      shop = store->shop;
      VendingMachine_RemoveItem(shop->machine, i);
    }
  }
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  app2 = GetApp();
  screen_width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  description = (int)store->shop +
                187 * VendingMachine_GetItemType(store->shop->machine, (Quad *)store->shop->selected_index) * 8 + 10064;
  return TextDrawer_WrapText(GetApp()->game->text, (char *)description, screen_width - 40);
}

GeneBankScreen *GeneBankScreen_Create(GeneBankScreen *screen, Player *player) {
  int path;
  int first_point[2];
  char *file_name;
  int second_point[2];
  Vec3 third_point;
  Vec3 fourth_point;
  Sprite *sprite;
  int path_text;
  SecondSprite *second_sprite;
  int second_path;
  ThirdSprite2 *third_sprite;
  int third_path;

  if (screen == NULL) {
    screen = (GeneBankScreen *)operator_new(17668);
    if (screen == NULL) {
      screen = NULL;
      return screen;
    }
  }
  *(int *)&*screen = (int)Sprite_Create(NULL, GetApp()->game->engine);
  AT(int, screen, 4) = (int)Sprite_Create(NULL, GetApp()->game->engine);
  AT(int, screen, 8) = (int)Sprite_Create(NULL, GetApp()->game->engine);
  sprite = (Sprite *)*(int *)&*screen;
  path = 0;
  *first_point = (int)"gene_bank.png";
  first_point[1] = 0;
  file_name = "gene_bank.png";
  String_AssignLimited((String *)&path, (ImageSource *)&file_name, 0);
  if (first_point[1] != 0) {
    operator_delete_array(*first_point);
  }
  VCALL(sprite, QUAD_LOAD_TEXTURE)(sprite, &path, 1);
  path_text = path;
  FREE(path_text);
  second_sprite = (SecondSprite *)AT(int, screen, 4);
  String_CreateFromTextC((String *)&path, "dollers_adams_gb.png", NULL);
  VCALL(second_sprite, QUAD_LOAD_TEXTURE)(second_sprite, &path, 1);
  second_path = path;
  FREE(second_path);
  third_sprite = (ThirdSprite2 *)AT(int, screen, 8);
  String_CreateFromTextC((String *)&path, "vc_lil_sis_pipes.png", NULL);
  VCALL(third_sprite, QUAD_LOAD_TEXTURE)(third_sprite, &path, 0);
  third_path = path;
  FREE(third_path);
  AT(int, *(int *)&*screen, 184) = 1;
  AT(int, AT(int, screen, 4), 184) = 1;
  AT(int, AT(int, screen, 8), 184) = 1;
  AT(int, screen, 32) = 0;
  AT(unsigned char, screen, 37) = 0;
  AT(int, screen, 40) = 0;
  AT(int, screen, 44) = (int)operator_new_array(16);
  AT(int, AT(int, screen, 44), 4) = (int)SlotList_Create(NULL, 6);
  *(int *)AT(int, screen, 44) = (int)SlotList_Create(NULL, 6);
  AT(int, AT(int, screen, 44), 8) = (int)SlotList_Create(NULL, 6);
  AT(int, AT(int, screen, 44), 12) = (int)SlotList_Create(NULL, 6);
  AT(int, screen, 48) = (int)operator_new_array(16);
  AT(int, AT(int, screen, 48), 4) = (int)SlotList_Create(NULL, 6);
  *(int *)AT(int, screen, 48) = (int)SlotList_Create(NULL, 6);
  AT(int, AT(int, screen, 48), 8) = (int)SlotList_Create(NULL, 6);
  AT(int, AT(int, screen, 48), 12) = (int)SlotList_Create(NULL, 6);
  AT(int, screen, 52) = (int)operator_new_array(4);
  *(int *)AT(int, screen, 52) = (int)SlotList_Create(NULL, 1);
  AT(int, screen, 12) = (int)player;
  AT(int, screen, 64) = (int)Quad_Create(NULL, GetApp()->game->engine);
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
  Quad_SetTranslation((Quad *)AT(int, screen, 64), 0, 0, 0);
  Quad_SetColour((Quad *)AT(int, screen, 64), 0, 0, 0, 0x10000);
  Quad_SetCorners((Quad *)AT(int, screen, 64), (Vec3 *)first_point, (Vec3 *)second_point, &third_point, &fourth_point);
  Quad_SetScale((Quad *)AT(int, screen, 64), 0x1400000, 0xdf0000, 0x10000);
  AT(unsigned char, AT(int, screen, 64), 188) = 1;
  AT(int, AT(int, screen, 64), 184) = 1;
  GeneBankScreen_LoadTexts(screen);
  return screen;
}

void GeneBankScreen_LoadTexts(GeneBankScreen *screen) {
  char item_path[28];
  char bank_path[28];
  int item_file[68];
  int bank_file[68];
  char skipped_line[12];
  int skipped_text[147];
  int unused_buffer[3];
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
  if (TextFile_Open((TextFile *)item_file, item_path) != NULL) {
    item_count = (int)TextFile_ReadInt((TextFile *)item_file);
    for (i = 0; i < (short)item_count; i++) {
      item = (int)screen + 135 * i * 4;
      if ((unsigned int)(i - 13) <= 3) {
        TextFile_ReadLine((TextFile *)item_file, (char *)(item + 408), 20);
        TextFile_ReadLine((TextFile *)item_file, (char *)(item + 368), 40);
        description = (int)unused_buffer;
      } else {
        TextFile_ReadLine((TextFile *)item_file, (char *)(item + 408), 20);
        TextFile_ReadLine((TextFile *)item_file, (char *)(item + 368), 40);
        description = item + 68;
      }
      TextFile_ReadLine((TextFile *)item_file, (char *)description, 500);
      TextFile_ReadString((TextFile *)item_file, skipped_line, 20);
    }
  }
  SPRINTF(bank_path, "gene_bank_text.txt");
  if (TextFile_Open((TextFile *)bank_file, bank_path) != NULL) {
    bank_count = (int)TextFile_ReadInt((TextFile *)bank_file);
    row = 0;
    while (row < (short)bank_count) {
      slot = 13;
      for (;;) {
        TextFile_ReadLine((TextFile *)bank_file, (char *)skipped_text, 20);
        TextFile_ReadLine((TextFile *)bank_file, (char *)skipped_text, 40);
        TextFile_ReadLine((TextFile *)bank_file, (char *)((int)screen + 135 * slot * 4 + 68), 500);
        next_slot = slot + 1;
        if (next_slot >= 17) {
          break;
        }
        slot = next_slot;
      }
      row = slot + 2;
    }
  }
  TextFile_Destroy((TextFile *)bank_file, 0);
  TextFile_Destroy((TextFile *)item_file, 0);
}

Camera *CircusOfValue_Create(Camera *panel, Shop3 *shop) {
  if (panel == NULL) {
    panel = (Camera *)operator_new(4);
    if (panel == NULL) {
      return panel;
    }
  }
  panel->methods = (MethodOffsets *)shop;
  return panel;
}

Camera *GatherersGarden_Create(Camera *panel, Shop3 *shop) {
  if (panel == NULL) {
    panel = (Camera *)operator_new(4);
    if (panel == NULL) {
      return panel;
    }
  }
  panel->methods = (MethodOffsets *)shop;
  return panel;
}

// Spends Adam on the highlighted gene upgrade and shows the reward box.
int GeneStore_BuySelected(char *store) {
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

  is_available = VendingMachine_GetItemVisible((VendingMachine *)AT(int, *(int *)store, 28),
                                               (Quad *)AT(short, *(int *)store, 10056));
  if (is_available == NULL) {
    return 0;
  }
  item_type = (Quad *)VendingMachine_GetItemType((VendingMachine *)AT(int, *(int *)store, 28),
                                                 (Quad *)AT(short, *(int *)store, 10056));
  VendingMachine_RemoveItem((VendingMachine *)AT(int, *(int *)store, 28), (Quad *)AT(short, *(int *)store, 10056));
  item_offset = 187 * (int)item_type;
  Item_Spend((Item *)(AT(int, *(int *)store, 52) + 320), *(short *)(*(int *)store + item_offset * 8 + 10604),
             item_offset);
  no_dialog = NULL;
  if (GetApp()->game->level->reward_dialog == NULL) {
    dialog = RewardDialog_Create(NULL, (int)SlotScreen_GetItemTrack(store, (unsigned int)item_type), (int)item_type);
    app = GetApp();
  } else {
    if (GetApp()->game->level->reward_dialog != NULL) {
      app2 = GetApp();
      if (app2->game->level->reward_dialog != NULL) {
        RewardDialog_Destroy(app2->game->level->reward_dialog, 1);
      }
      GetApp()->game->level->reward_dialog = no_dialog;
    }
    dialog = RewardDialog_Create(NULL, (int)SlotScreen_GetItemTrack(store, (unsigned int)item_type), (int)item_type);
    app = GetApp();
  }
  app->game->level->reward_dialog = dialog;
  Level_ChangeState(GetApp()->game->level, 8, 10);
  AT(short, *(int *)store, 10056) = 0;
  AT(short, *(int *)store, 4) = 0;
  AT(short, *(int *)store, 6) = 0;
  if (item_type == NULL) {
    GetApp()->game->level->has_health_upgrade = 1;
    health = GetApp()->game->level->player->health;
    if (health == 100) {
      Player_ClampHealth((PlayerView4 *)&GetApp()->game->level->player->inventory);
    }
  } else if ((int)item_type == 1) {
    GetApp()->game->level->has_eve_upgrade = 1;
    eve = GetApp()->game->level->player->eve;
    if (eve == 100) {
      Player_ClampEve((PlayerView10 *)&GetApp()->game->level->player->inventory);
    }
  }
  app3 = GetApp();
  return VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 2);
}

Camera *PowerToThePeople_Create(Camera *panel, Shop3 *shop) {
  int index;
  int *flag;

  if (panel == NULL) {
    panel = (Camera *)operator_new(52);
    if (panel == NULL) {
      return panel;
    }
  }
  flag = (int *)((int)panel + 48);
  *flag = 1;
  panel->methods = (MethodOffsets *)shop;
  index = 0;
  do {
    *(int *)((int)panel + index * 4 + 4) = 1;
    index = (index + 1) & 255;
  } while (index < 11);
  return panel;
}
