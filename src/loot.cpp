// Searching bodies and containers.

#include "bioshock.h"

void LootPopup::DrawAdamCounter() {
  int image_name;
  char number_text[36];
  char digits[12];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int position_x;
    char *number_pointer;
    int number;
  } together;
  auto &position_x = together.position_x;
  auto &number_pointer = together.number_pointer;
  auto &number = together.number;
#else
  int number;
  char *number_pointer;
  int position_x;
#endif
  Position position;
  Sprite *sprite;
  Sprite *new_sprite;
  int image_chars;
  App *app;
  Sprite *shown;
  App *app2;
  unsigned short gain;
  Sprite *drawn_sprite;
  signed char is_done;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  int y;
  int digit;
  int x;
  int number_chars;
  Sprite *old_sprite;

#ifdef PC
  HudAnchor anchor(HUD_END, HUD_MIDDLE);
#endif
  if (GetApp()->game->level->show_countdown != 0) {
    DrawCountdown();
  }
  sprite = adam_sprite;
  shown = NULL;
  if (sprite == NULL) {
    sprite = show_adam;
    if (sprite != NULL) {
      new_sprite = new Sprite(GetApp()->game->engine);
      adam_sprite = new_sprite;
      String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
      VCALL(new_sprite, QUAD_LOAD_TEXTURE)(new_sprite, &image_name, 1);
      image_chars = image_name;
      FREE(image_chars);
      adam_sprite->SetSize(0, 0, 0x470000, 0x1b0000);
      adam_sprite->SetTextureRect(0x3a0000, 0, 0x810000, 0x1b0000);
      app = GetApp();
      shown = (Sprite *)((app->game->renderer->GetHeight() >> 1) * 0x10000);
      app2 = GetApp();
      Sprite_SetPosition(adam_sprite, (app2->game->renderer->GetWidth() - 10 - (adam_sprite->width >> 16)) * 0x10000,
                         (int)shown);
      adam_sprite->is_blended = 1;
      sprite = adam_sprite;
      sprite->blend_mode = 1;
      adam_count = 0;
    }
  }
  if (show_adam != NULL) {
    adam_count = (signed char)(adam_count + 10);
    gain = GetApp()->game->level->player->inventory.adam;
    shown = (Sprite *)adam_count;
    sprite = (Sprite *)(short)(gain - *(unsigned short *)&GetApp()->game->level->player->inventory.previous_adam);
    if ((int)shown >= (int)sprite) {
      shown = sprite;
    }
  }
  is_done = adam_count <= 0;
  if (adam_count != 0) {
    is_done = (int)sprite + ((int)((int)sprite + ((unsigned int)sprite >> 31)) >> 1) <= adam_count;
  }
  drawn_sprite = adam_sprite;
  if (!is_done) {
    drawn_sprite->SpriteRender(0);
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->player->inventory.previous_adam + (int)shown < 10) {
      SPRINTF(number_text, "000%d",
              helpers->GetAppInstance()->game->level->player->inventory.previous_adam + (int)shown);
    } else {
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->level->player->inventory.previous_adam + (int)shown < 100) {
        SPRINTF(number_text, "00%d",
                helpers2->GetAppInstance()->game->level->player->inventory.previous_adam + (int)shown);
      } else {
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (helpers2->GetAppInstance()->game->level->player->inventory.previous_adam + (int)shown < 1000) {
          SPRINTF(number_text, "0%d",
                  helpers3->GetAppInstance()->game->level->player->inventory.previous_adam + (int)shown);
        } else {
          SPRINTF(number_text, "%d",
                  helpers3->GetAppInstance()->game->level->player->inventory.previous_adam + (int)shown);
        }
      }
    }
    number_pointer = number_text;
    String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
    STRCPY(digits, ((String *)&number)->GetText());
    digit = 0;
    do {
      Sprite_GetPosition(&position, adam_sprite);
      y = position.y;
      Sprite_GetPosition((Position *)&position_x, adam_sprite);
      x = (position_x >> 16) + digit * 12 + 19;
      GetApp()->game->text->DrawTextShadowed(digits[digit], x, (y >> 16) + 10, 17, NULL);
      digit = (short)(digit + 1);
    } while (digit < 4);
    number_chars = number;
    FREE(number_chars);
  } else {
    if (drawn_sprite != NULL) {
      old_sprite = drawn_sprite;
      delete old_sprite;
      adam_sprite = NULL;
    }
    show_adam = NULL;
    adam_count = 0;
  }
}

void LootPopup::DrawCountdown() {
  int image_name;
  char number_text[36];
  char digits[12];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int position_x;
    char *number_pointer;
    int number;
  } together;
  auto &position_x = together.position_x;
  auto &number_pointer = together.number_pointer;
  auto &number = together.number;
#else
  int number;
  char *number_pointer;
  int position_x;
#endif
  Position position;
  Sprite *new_icon;
  Sprite *icon;
  int image_chars;
  App *app;
  int screen_height;
  App *app2;
  BrewHelpers *helpers;
  int y;
  int digit;
  int x;
  int number_chars;

#ifdef PC
  HudAnchor anchor(HUD_START, HUD_MIDDLE);
#endif
  if (GetApp()->game->level->countdown_icon == NULL) {
    new_icon = (Sprite *)(Level *)new Sprite(GetApp()->game->engine);
    GetApp()->game->level->countdown_icon = (Sprite *)(int)new_icon;
    icon = (Sprite *)(Level *)GetApp()->game->level->countdown_icon;
    String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
    VCALL(icon, QUAD_LOAD_TEXTURE)(icon, &image_name, 1);
    image_chars = image_name;
    FREE(image_chars);
    GetApp()->game->level->countdown_icon->SetSize(0, 0, 0x400000, 0x130000);
    GetApp()->game->level->countdown_icon->SetTextureRect(0x7f0000, 0, 0xbf0000, 0x130000);
    app = GetApp();
    screen_height = app->game->renderer->GetHeight();
    Sprite_SetPosition(GetApp()->game->level->countdown_icon, 0x140000, (screen_height >> 1) - 25 << 16);
    GetApp()->game->level->countdown_icon->is_blended = 1;
    GetApp()->game->level->countdown_icon->blend_mode = 1;
  }
  app2 = GetApp();
  helpers = (BrewHelpers *)GET_HELPER();
  if (app2->game->level->countdown_seconds < 10) {
    helpers->sprintf(number_text, "0%d", app2->game->level->countdown_seconds);
  } else {
    helpers->sprintf(number_text, "%d", app2->game->level->countdown_seconds);
  }
  number_pointer = number_text;
  String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
  STRCPY(digits, ((String *)&number)->GetText());
  GetApp()->game->level->countdown_icon->SpriteRender(0);
  digit = 0;
  do {
    Sprite_GetPosition(&position, GetApp()->game->level->countdown_icon);
    y = position.y;
    Sprite_GetPosition((Position *)&position_x, GetApp()->game->level->countdown_icon);
    x = (position_x >> 16) + digit * 12 + 24;
    GetApp()->game->text->DrawTextShadowed(digits[digit], x, (y >> 16) + 6, 16, NULL);
    digit = (short)(digit + 1);
  } while (digit < 2);
  number_chars = number;
  FREE(number_chars);
}

void LootPopup::DrawDollarCounter() {
  int image_name;
  char number_text[36];
  char digits[12];
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int position_x;
    char *number_pointer;
    int number;
  } together;
  auto &position_x = together.position_x;
  auto &number_pointer = together.number_pointer;
  auto &number = together.number;
#else
  int number;
  char *number_pointer;
  int position_x;
#endif
  Position position;
  Sprite *new_sprite;
  int image_chars;
  App *app;
  int shown;
  App *app2;
  unsigned short dollars;
  int gain;
  int next_count;
  unsigned char count;
  signed char is_done;
  App *app3;
  int screen_height;
  int sprite_height;
  App *app4;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  int y;
  unsigned int digit;
  int x;
  int number_chars;

#ifdef PC
  HudAnchor anchor(HUD_END, HUD_MIDDLE);
#endif
  shown = 0;
  if (dollar_sprite == NULL) {
    if (show_dollars != 0) {
      new_sprite = new Sprite(GetApp()->game->engine);
      dollar_sprite = new_sprite;
      String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
      VCALL(new_sprite, QUAD_LOAD_TEXTURE)(new_sprite, &image_name, 1);
      image_chars = image_name;
      FREE(image_chars);
      dollar_sprite->SetSize(0, 0, 0x380000, 0x220000);
      dollar_sprite->SetTextureRect(0, 0, 0x380000, 0x220000);
      app = GetApp();
      shown = ((app->game->renderer->GetHeight() >> 1) - (dollar_sprite->height >> 16)) * 0x10000;
      app2 = GetApp();
      Sprite_SetPosition(dollar_sprite,
                         (app2->game->renderer->GetWidth() - 10 - (dollar_sprite->width >> 16)) * 0x10000, shown);
      dollar_sprite->is_blended = 1;
      dollar_sprite->blend_mode = 1;
      dollar_count = 0;
    }
  }
  gain = 0;
  if (show_dollars != 0) {
    dollars = GetApp()->game->level->player->inventory.dollars;
    gain = (short)(dollars - *(unsigned short *)&GetApp()->game->level->player->inventory.wallet);
    if (gain <= 5) {
      next_count = dollar_count + 1;
    } else {
      count = *(signed char *)&dollar_count;
      if (gain <= 15) {
        next_count = count + 2;
      } else {
        next_count = count + 3;
      }
    }
    shown = next_count & 255;
    if (shown >= gain) {
      shown = gain;
    }
    dollar_count = (signed char)next_count;
  }
  is_done = dollar_count >= 0;
  if (dollar_count != 0) {
    is_done = dollar_count >= gain + 30;
  }
  if (!is_done) {
    app3 = GetApp();
    screen_height = app3->game->renderer->GetHeight();
    sprite_height = dollar_sprite->height;
    app4 = GetApp();
    Sprite_SetPosition(dollar_sprite, (app4->game->renderer->GetWidth() - 10 - (dollar_sprite->width >> 16)) * 0x10000,
                       ((screen_height >> 1) - (sprite_height >> 16)) * 0x10000);
    dollar_sprite->SpriteRender(0);
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->player->inventory.wallet + shown < 10) {
      SPRINTF(number_text, "000%d", helpers->GetAppInstance()->game->level->player->inventory.wallet + shown);
    } else {
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->level->player->inventory.wallet + shown < 100) {
        SPRINTF(number_text, "00%d", helpers2->GetAppInstance()->game->level->player->inventory.wallet + shown);
      } else {
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (helpers2->GetAppInstance()->game->level->player->inventory.wallet + shown < 1000) {
          SPRINTF(number_text, "0%d", helpers3->GetAppInstance()->game->level->player->inventory.wallet + shown);
        } else {
          SPRINTF(number_text, "%d", helpers3->GetAppInstance()->game->level->player->inventory.wallet + shown);
        }
      }
    }
    number_pointer = number_text;
    String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
    STRCPY(digits, ((String *)&number)->GetText());
    digit = 0;
    do {
      Sprite_GetPosition(&position, dollar_sprite);
      y = position.y;
      Sprite_GetPosition((Position *)&position_x, dollar_sprite);
      x = (position_x >> 16) + digit * 12 + 6;
      GetApp()->game->text->DrawTextShadowed(digits[digit], x, (y >> 16) + 14, 17, NULL);
      digit = (digit + 1) & 255;
    } while (digit < 4);
    number_chars = number;
    FREE(number_chars);
  } else {
    show_dollars = 0;
    dollar_count = 0;
    if (dollar_sprite == NULL) {
      return;
    }
    delete dollar_sprite;
    dollar_sprite = NULL;
  }
}

void LootPopup::DrawItems(LootContainer *container) {
  Sprite *first_icon;
  Sprite *second_icon;
  Sprite *third_icon;

  if (items_frames_left != 0) {
    panel_sprite->SetSize(0, 0, 0x620000, 0x4d0000);
    panel_sprite->SetTextureRect(0x670000, 0xb20000, 0xc90000, 0xff0000);
    Sprite_SetPosition(panel_sprite, (x + 22) << 16, y * 0x10000);
    panel_sprite->SpriteRender(0);
    GetApp()->game->text->DrawText("Loot (0) ", x + 22, y - 15, 16, 0);
    if (container->slot0_taken != 1) {
      first_icon = GetItemIcon(0);
      if (first_icon != NULL) {
        Sprite_SetPosition(first_icon, (x + 25) << 16, (y + 3) << 16);
        first_icon->SpriteRender(0);
        GetApp()->game->text->DrawText(((char *)((int)this + 68)), x + 53, y + 10, 2, 0);
      }
    }
    if (container->slot1_taken != 1) {
      second_icon = GetItemIcon(1);
      if (second_icon != NULL) {
        Sprite_SetPosition(second_icon, (x + 39) << 16, (y + 27) << 16);
        second_icon->SpriteRender(0);
        GetApp()->game->text->DrawText(((char *)((int)this + 168)), x + 69, y + 34, 2, 0);
      }
    }
    if (container->slot2_taken != 1) {
      third_icon = GetItemIcon(2);
      if (third_icon != NULL) {
        Sprite_SetPosition(third_icon, (x + 25) << 16, (y + 51) << 16);
        third_icon->SpriteRender(0);
        GetApp()->game->text->DrawText(((char *)((int)this + 268)), x + 57, y + 57, 2, 0);
      }
    }
  }
}

// Draws the health and EVE bars and the counts of kits and hypos.
int LootPopup::DrawStatusPanel() {
  int kit_text;
  int hypo_text;
  int one_text;
  BrewHelpers *helpers;
  int eve_scaled;
  int max_eve;
  int eve_width;
  BrewHelpers *helpers2;
  int health_width;
  App *(*get_app)(...);
  App *(*get_app_normal)(...);
  int blink;
  short first_aid_kits;
  short eve_hypos;
  TextDrawer *kit_font;
  int kit_y;
  int kit_x;
  TextDrawer *hypo_font;
  int hypo_y;
  int hypo_x;

  GetApp()->game->level->hud->DrawMessages();
  if (GetApp()->game->level->messages->unknown_9f4 != 0) {
    GetApp()->game->level->messages->Draw();
  }
  GetApp()->game->FindEntityByName("player");
#ifdef PC
  HudAnchor anchor(HUD_START, HUD_START);
#endif
  panel_sprite->is_blended = 1;
  panel_sprite->blend_mode = 1;
  panel_sprite->SetSize(0, 0, 0x460000, 0x270000);
  panel_sprite->SetTextureRect(0, 0xc70000, 0x460000, 0xee0000);
  Sprite_SetPosition(panel_sprite, panel_x * 0x10000, panel_y * 0x10000);
  panel_sprite->SpriteRender(0);
  if (GetApp()->game->level->has_health_upgrade != 0) {
    panel_sprite->SetSize(0, 0, 0x1d0000, 0xa0000);
    panel_sprite->SetTextureRect(0x490000, 0xce0000, 0x660000, 0xd80000);
    Sprite_SetPosition(panel_sprite, (panel_x + 59) << 16, (panel_y + 7) << 16);
    panel_sprite->SpriteRender(0);
  }
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    panel_sprite->SetSize(0, 0, 0x160000, 0xa0000);
    panel_sprite->SetTextureRect(0x490000, 0xdd0000, 0x5f0000, 0xe70000);
    Sprite_SetPosition(panel_sprite, (panel_x + 58) << 16, (panel_y + 22) << 16);
    panel_sprite->SpriteRender(0);
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    eve_scaled = 51 * helpers->GetAppInstance()->game->level->player->inventory.eve;
    max_eve = GetApp()->game->level->values->max_eve_upgraded;
  } else {
    eve_scaled = helpers->GetAppInstance()->game->level->player->inventory.eve * 33;
    max_eve = GetApp()->game->level->values->max_eve;
  }
  eve_width = (short)(eve_scaled / max_eve);
  if (eve_width < 0) {
    eve_width = 0;
  }
  panel_sprite->SetSize(0, 0, eve_width * 0x10000, 0x60000);
  panel_sprite->SetTextureRect(0x20000, 0xf60000, 0x230000, 0xfc0000);
  Sprite_SetPosition(panel_sprite, (panel_x + 26) << 16, (panel_y + 24) << 16);
  panel_sprite->SpriteRender(0);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    health_width = (short)(51 * helpers2->GetAppInstance()->game->level->player->inventory.health / 150);
    get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (health_width == 0) {
      health_width = 1;
    }
    if (get_app()->game->level->player->inventory.health <= 21) {
      if (health_blink == 0) {
      blink_on:;
        blink = 1;
      } else {
      blink_off:;
        blink = 0;
      }
      health_blink = blink;
    } else {
      health_blink = 0;
    }
  } else {
    health_width = (short)(helpers2->GetAppInstance()->game->level->player->inventory.health * 33 / 100);
    get_app_normal = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (health_width == 0) {
      health_width = 1;
    }
    if (get_app_normal()->game->level->player->inventory.health <= 21) {
      if (health_blink == 0) {
        goto blink_on;
      }
      goto blink_off;
    }
    health_blink = 0;
  }
  if (health_width < 0) {
    health_width = 0;
  }
  panel_sprite->SetSize(0, 0, health_width * 0x10000, 0x60000);
  panel_sprite->SetTextureRect(0x20000, 0xef0000, 0x230000, 0xf50000);
  Sprite_SetPosition(panel_sprite, (panel_x + 34) << 16, (panel_y + 9) << 16);
  if (health_blink == 0) {
    panel_sprite->SpriteRender(0);
  }
  SPRINTF(&one_text, "%d", 1);
  first_aid_kits = GetApp()->game->level->player->inventory.medkit_count;
  eve_hypos = GetApp()->game->level->player->inventory.eve_hypo_count;
  SPRINTF(&kit_text, "%d", first_aid_kits);
  SPRINTF(&hypo_text, "%d", eve_hypos);
  if (STRCMP(&kit_text, &one_text) == 0) {
    kit_font = GetApp()->game->text;
    kit_y = panel_y + 7;
    kit_x = panel_x + 18;
    kit_font->DrawText((char *)&kit_text, kit_x, kit_y, 10, 0);
  } else if (first_aid_kits != 0) {
    kit_font = GetApp()->game->text;
    kit_y = panel_y + 7;
    kit_x = panel_x + 17;
    kit_font->DrawText((char *)&kit_text, kit_x, kit_y, 10, 0);
  }
  if (STRCMP(&hypo_text, &one_text) == 0) {
    hypo_font = GetApp()->game->text;
    hypo_y = panel_y + 22;
    hypo_x = panel_x + 10;
    hypo_font->DrawText((char *)&hypo_text, hypo_x, hypo_y, 10, 0);
  } else if (eve_hypos != 0) {
    hypo_font = GetApp()->game->text;
    hypo_y = panel_y + 22;
    hypo_x = panel_x + 9;
    hypo_font->DrawText((char *)&hypo_text, hypo_x, hypo_y, 10, 0);
  }
  if (items_frames_left <= 0) {
    items_frames_left = 0;
  } else {
    items_frames_left--;
  }
  if (show_bar != 0) {
#ifdef PC
    HudAnchor bar_anchor(HUD_MIDDLE, HUD_START);
#endif
    bar_sprite->SetSize(0, 0, 0x590000, 0xa0000);
    bar_sprite->SetTextureRect(0x350000, 0xc10000, 0x8e0000, 0xcb0000);
    Sprite_SetPosition(bar_sprite, bar_x * 0x10000, bar_y * 0x10000);
    bar_sprite->SpriteRender(0);
    bar_sprite->SetSize(0, 0, bar_width * 0x10000, 0x60000);
    bar_sprite->SetTextureRect(0x3a0000, 0xcc0000, 0x880000, 0xd20000);
    Sprite_SetPosition(bar_sprite, (bar_x + 5) << 16, (bar_y + 2) << 16);
    bar_sprite->SpriteRender(0);
  }
  return 1;
}

Sprite *LootPopup::GetItemIcon(int slot) {
  LootContainer *item;
  unsigned short item_type;
  BrewHelpers *helpers;
  App *app;
  Level *level;
  App *app2;
  App *app3;
  App *app4;
  int icon_id;

  item = (LootContainer *)((int)container + slot * 8);
  if (item->item_type <= 1) {
    return NULL;
  }
  item_type = item->item_type;
  helpers = (BrewHelpers *)GET_HELPER();
  if (item_type == 4) {
    switch (item->item_kind) {
    default:
      app = helpers->GetAppInstance();
      level = app->game->level;
      icon_id = 10;
      break;
    case 10:
      icon_id = 6;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 1:
      icon_id = 4;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 2:
      icon_id = 5;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 3:
      icon_id = 29;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 4:
      icon_id = 0;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 5:
      icon_id = 3;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 6:
      icon_id = 1;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 7:
      icon_id = 2;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 8:
      icon_id = 45;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 9:
      app2 = helpers->GetAppInstance();
      level = app2->game->level;
      icon_id = 9;
      break;
    case 11:
      app = helpers->GetAppInstance();
      level = app->game->level;
      icon_id = 10;
      break;
    case 0:
      return NULL;
    }
  } else if (item_type == 3) {
    switch (item->item_kind) {
    default:
    default_ammo_icon:;
      app3 = helpers->GetAppInstance();
      level = app3->game->level;
      icon_id = 19;
      break;
    case 1:
      icon_id = 11;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 3:
      icon_id = 14;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 4:
    case 16:
      icon_id = 15;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 5:
      icon_id = 17;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 8:
      icon_id = 18;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 2:
      app4 = helpers->GetAppInstance();
      level = app4->game->level;
      icon_id = 12;
      break;
    case 7:
      icon_id = 20;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 9:
      icon_id = 21;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 10:
      icon_id = 22;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 11:
      icon_id = 24;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 12:
      icon_id = 23;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 13:
      icon_id = 25;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 14:
      app4 = helpers->GetAppInstance();
      level = app4->game->level;
      icon_id = 12;
      break;
    case 15:
      icon_id = 13;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 17:
      icon_id = 16;
      level = helpers->GetAppInstance()->game->level;
      break;
    case 18:
      app3 = helpers->GetAppInstance();
      level = app3->game->level;
      icon_id = 19;
      break;
    case 6:
      goto default_ammo_icon;
    case 0:
      return NULL;
    }
  } else {
    if (item_type != 2) {
      return NULL;
    }
    app2 = helpers->GetAppInstance();
    level = app2->game->level;
    icon_id = 9;
  }
  return level->GetIconSprite(icon_id, 23);
}

char *LootPopup::GetItemName(LootContainer2 *container) {
  char *item;
  unsigned short item_type;
  short item_kind;

  item = (char *)((int)container + container->next_slot * 8);
  item_type = AT(short, item, 14);
  if (item_type == 4) {
    item_kind = AT(short, item, 16);
    switch (item_kind) {
    default:
      return (char *)item_kind;
    case 0:
      return (char *)item_kind;
    case 1:
      return "First Aid Kit";
    case 2:
      return "EVE Hypo";
    case 3:
      return "Adam";
    case 4:
      return "Potato Chips";
    case 5:
      return "Coffee";
    case 6:
      return "Pep Bar";
    case 7:
      return "Creme Filled Cake";
    case 8:
      return "Vodka";
    case 9:
      return (char *)item_kind;
    case 10:
      return "Emergency Access Key";
    case 11:
      return "Photograph";
    }
  }
  if (item_type != 3) {
    if (item_type != 2) {
      return item;
    }
    if (AT(unsigned short, item, 18) != 1) {
      return "Dollars";
    }
    return "Dollar";
  }
  switch (AT(short, item, 16)) {
  default:
    return "Armor Piercing (MG)";
  case 0:
    return "Armor Piercing (MG)";
  case 1:
    return "Pistol Rounds";
  case 2:
    return "Armor Piercing Round";
  case 3:
    return "Buck";
  case 4:
    break;
  case 5:
    return "Machine Gun Rounds";
  case 6:
    return "Armor Piercing (MG)";
  case 7:
    return "Frag Grenade";
  case 8:
    return "Anti-Personnel (MG)";
  case 9:
    return "Wrench";
  case 10:
    return "Pistol";
  case 11:
    return "Shotgun";
  case 12:
    return "Machine Gun";
  case 13:
    return "Grenade Launcher";
  case 14:
    return "Armor Piercing (Pistol)";
  case 15:
    return "Anti-Personnel (Pistol)";
  case 16:
    break;
  case 17:
    return "Exploding Buck";
  case 18:
    return "Armor Piercing (MG)";
  }
  return "Electric Buck";
}

int LootPopup::Open(LootContainer *container) {
  int amount_text;
  unsigned int index;
  LootContainer *empty_item;
  int row;
  LootContainer *item;
  unsigned short item_type;
  int row_offset;
  BrewHelpers *helpers;

  this->container = container;
  if (container->has_items == 0) {
    slot0_visible = 1;
    slot1_visible = 1;
    slot2_visible = 1;
    index = 0;
    do {
      empty_item = (LootContainer *)((int)container + index * 8);
      empty_item->items = index + 1;
      empty_item->item_type = 0;
      empty_item->item_kind = 0;
      empty_item->amount = 0;
      index = (index + 1) & 255;
    } while (index < 3);
  }
  items_frames_left = 3;
  GetApp();
  row = 0;
  do {
    item = (LootContainer *)((int)container + row * 8);
    if (item->item_type > 1) {
      item_type = item->item_type;
      if (item_type == 4) {
        switch (item->item_kind) {
        default:
          STRCPY((int)this + 25 * row * 4 + 68, "Unknown");
          break;
        case 10:
          STRCPY((int)this + 25 * row * 4 + 68, "Emergency Access Key");
          break;
        case 1:
          STRCPY((int)this + 25 * row * 4 + 68, "First Aid Kit");
          break;
        case 2:
          STRCPY((int)this + 25 * row * 4 + 68, "EVE Hypo");
          break;
        case 3:
          STRCPY((int)this + 25 * row * 4 + 68, "Adam");
          break;
        case 4:
          STRCPY((int)this + 25 * row * 4 + 68, "Potato Chips");
          break;
        case 5:
          STRCPY((int)this + 25 * row * 4 + 68, "Coffee");
          break;
        case 6:
          STRCPY((int)this + 25 * row * 4 + 68, "Pep Bar");
          break;
        case 7:
          STRCPY((int)this + 25 * row * 4 + 68, "Creme Filled Cake");
          break;
        case 8:
          STRCPY((int)this + 25 * row * 4 + 68, "Vodka");
          break;
        case 9:
          STRCPY((int)this + 25 * row * 4 + 68, "Dollars");
          break;
        case 11:
          STRCPY((int)this + 25 * row * 4 + 68, "Photograph");
        case 0:
          break;
        }
      } else if (item_type == 3) {
        switch (item->item_kind) {
        default:
          STRCPY((int)this + 25 * row * 4 + 68, "Unknown");
          break;
        case 1:
          STRCPY((int)this + 25 * row * 4 + 68, "Pistol Rounds");
          break;
        case 2:
          STRCPY((int)this + 25 * row * 4 + 68, "Armor Piercing (Pistol)");
          break;
        case 3:
          STRCPY((int)this + 25 * row * 4 + 68, "00 Buck");
          break;
        case 4:
        case 16:
          STRCPY((int)this + 25 * row * 4 + 68, "Electric Buck");
          break;
        case 5:
          STRCPY((int)this + 25 * row * 4 + 68, "Machine Gun Rounds");
          break;
        case 6:
          STRCPY((int)this + 25 * row * 4 + 68, "Armor Piercing (MG)");
          break;
        case 7:
          STRCPY((int)this + 25 * row * 4 + 68, "Frag Grenade");
          break;
        case 8:
          STRCPY((int)this + 25 * row * 4 + 68, "Anti-personnel (MG)");
          break;
        case 9:
          STRCPY((int)this + 25 * row * 4 + 68, "Wrench");
          break;
        case 10:
          STRCPY((int)this + 25 * row * 4 + 68, "Pistol");
          break;
        case 11:
          STRCPY((int)this + 25 * row * 4 + 68, "Shot Gun");
          break;
        case 12:
          STRCPY((int)this + 25 * row * 4 + 68, "Machine Gun");
          break;
        case 13:
          STRCPY((int)this + 25 * row * 4 + 68, "Grenade Launcher");
          break;
        case 14:
          STRCPY((int)this + 25 * row * 4 + 68, "Armor Piercing (Pistol)");
          break;
        case 15:
          STRCPY((int)this + 25 * row * 4 + 68, "Anti-personnel (Pistol)");
          break;
        case 17:
          STRCPY((int)this + 25 * row * 4 + 68, "Exploding Buck");
          break;
        case 18:
          STRCPY((int)this + 25 * row * 4 + 68, "Armor Piercing (MG)");
        case 0:
          break;
        }
      } else if (item_type == 2) {
        SPRINTF(&amount_text, "%d", item->amount);
        row_offset = (int)this + 25 * row * 4;
        STRCPY(row_offset + 68, &amount_text);
        helpers = (BrewHelpers *)GET_HELPER();
        if (*(unsigned short *)&item->amount == 1) {
          helpers->strcat(row_offset + 68, " Dollar");
        } else {
          helpers->strcat(row_offset + 68, " Dollars");
        }
      }
    }
    row = (short)(row + 1);
  } while (row < 3);
  DrawItems(container);
  return 1;
}

void LootPopup::SetProgressBar(int value, int max_value) {
  int width;
  int hidden;

  width = 78 * value / max_value;
  *(short *)&bar_width = width;
  hidden = 0;
  if ((short)width < 0) {
    *(short *)&bar_width = 0;
  }
  bar_sprite->SetScale(0x10000, 16384, 0x10000);
  if (bar_width != 0) {
    show_bar = 1;
  } else {
    show_bar = hidden;
  }
}

int LootPopup::TakeAllItems(LootContainer2 *container) {
  App *app;
  App *app2;
  App *app3;
  int took_second;
  int took_third;
  unsigned char prop_id;
  short second_next;
  short third_next;

  if (*(unsigned short *)&container->next_slot == 0) {
    if (container->slot0_taken == 1) {
      container->next_slot = 1;
    } else {
      if (TakeNextItem(container) == 0) {
        container->slot0_taken = 0;
      } else {
        app = GetApp();
        app->game->sound->Play(2);
        container->slot0_taken = 1;
      }
      container->next_slot = *(unsigned short *)&container->next_slot + 1;
    }
  }
  if (*(unsigned short *)&container->next_slot == 1) {
    if (container->slot1_taken == 1) {
      second_next = 2;
    } else {
      if (TakeNextItem(container) == 0) {
        container->slot1_taken = 0;
      } else {
        app2 = GetApp();
        app2->game->sound->Play(2);
        container->slot1_taken = 1;
      }
      second_next = (short)(*(unsigned short *)&container->next_slot + 1);
    }
    container->next_slot = second_next;
  }
  if (*(unsigned short *)&container->next_slot == 2) {
    if (container->slot2_taken == 1) {
      third_next = 3;
    } else {
      if (TakeNextItem(container) == 0) {
        container->slot2_taken = 0;
      } else {
        app3 = GetApp();
        app3->game->sound->Play(2);
        container->slot2_taken = 1;
      }
      third_next = (short)(*(unsigned short *)&container->next_slot + 1);
    }
    container->next_slot = third_next;
  }
  if (container->slot0_taken != 0) {
    took_second = container->slot1_taken;
    if (took_second != 0) {
      took_third = container->slot2_taken;
      if (took_third != 0) {
        container->has_items = 0;
        if (container->target->type == 25) {
          prop_id = *(signed char *)(unsigned char *)((int)container->target + 380);
          if (prop_id == 99) {
            ((Prop *)container->target)->Collect(1);
          }
        }
        if (GetApp()->game->level_number == 0) {
          if (STRCMP(container->target->GetName(), "Splicer_Bread_1") == 0) {
            GetApp()->game->level->tutorial->Show(50, 26);
          }
          if (STRCMP(container->target->GetName(), "Prop_trash_can_2") == 0) {
            GetApp()->game->level->tutorial->Show(50, 7);
          }
        }
      }
    }
  }
  container->next_slot = 0;
  return 1;
}

// Takes the next item out of a searched body or box, respecting how much the player can carry.
int LootPopup::TakeNextItem(LootContainer2 *container) {
  char *slot;
  unsigned short item_type;
  BrewHelpers *helpers;
  unsigned char *step_pointer;
  char *key_name;
  Entity *trigger;
  char *kit_name;
  App *app;
  BrewHelpers *helpers2;
  short drink_health;
  short drink_health_2;
  unsigned char drink_byte_amount;
  App *app2;
  short meal_health;
  short meal_eve;
  short meal_health_2;
  short meal_eve_2;
  short meal_eve_3;
  unsigned char meal_byte_amount;
  unsigned char meal_byte_amount_2;
  char *meal_name;
  BrewHelpers *helpers3;
  short snack_health;
  short snack_health_2;
  unsigned char snack_byte_amount;
  BrewHelpers *helpers4;
  short tonic_health;
  short tonic_health_2;
  unsigned char tonic_byte_amount;
  HelpText *hints;
  EntryTable *messages;
  int shown_amount;
  unsigned short mg_special_2_reserve;
  int mg_special_2_total;
  BrewHelpers *helpers5;
  App *app3;
  unsigned short *mg_special_2_reserve_pointer;
  short mg_special_2_reserve_2;
  short mg_special_2_loaded;
  int mg_special_2_accepted;
  char *mg_special_2_name;
  unsigned char mg_special_2_byte_amount;
  unsigned short mg_special_2_loaded_2;
  short *mg_special_2_slot_amount;
  App *app4;
  short mg_special_2_picked_amount;
  char *mg_special_2_name_2;
  App *app5;
  App *app6;
  unsigned short exploding_reserve;
  int exploding_total;
  BrewHelpers *helpers6;
  App *app7;
  unsigned short *exploding_reserve_pointer;
  short exploding_reserve_2;
  short exploding_loaded;
  int exploding_accepted;
  char *exploding_name;
  unsigned char exploding_byte_amount;
  unsigned short exploding_loaded_2;
  short *exploding_slot_amount;
  short exploding_picked_amount;
  char *exploding_name_2;
  unsigned short armor_piercing_reserve;
  int armor_piercing_total;
  BrewHelpers *helpers7;
  App *app8;
  unsigned short *armor_piercing_reserve_pointer;
  short armor_piercing_reserve_2;
  short armor_piercing_loaded;
  int armor_piercing_accepted;
  char *armor_piercing_name;
  unsigned char armor_piercing_byte_amount;
  unsigned short armor_piercing_loaded_2;
  short *armor_piercing_slot_amount;
  short armor_piercing_picked_amount;
  char *armor_piercing_name_2;
  unsigned short antipersonnel_reserve;
  int antipersonnel_total;
  BrewHelpers *helpers8;
  App *app9;
  unsigned short *antipersonnel_reserve_pointer;
  short antipersonnel_reserve_2;
  short antipersonnel_loaded;
  int antipersonnel_accepted;
  char *antipersonnel_name;
  unsigned char antipersonnel_byte_amount;
  unsigned short antipersonnel_loaded_2;
  short *antipersonnel_slot_amount;
  short antipersonnel_picked_amount;
  char *antipersonnel_name_2;
  char *machine_gun_pickup_name;
  MachineGunOwner *machine_gun_owner;
  unsigned short machine_gun_pickup_reserve;
  unsigned short machine_gun_pickup_loaded;
  unsigned short *machine_gun_pickup_reserve_pointer;
  short machine_gun_pickup_reserve_2;
  short machine_gun_pickup_loaded_2;
  unsigned char machine_gun_pickup_byte_amount;
  unsigned short machine_gun_pickup_loaded_3;
  unsigned short machine_gun_pickup_reserve_3;
  int machine_gun_pickup_total;
  unsigned short *machine_gun_pickup_reserve_pointer_2;
  short machine_gun_pickup_reserve_4;
  short machine_gun_pickup_loaded_4;
  BrewHelpers *helpers9;
  unsigned char machine_gun_pickup_byte_amount_2;
  unsigned char machine_gun_pickup_byte_amount_3;
  unsigned short machine_gun_pickup_loaded_5;
  unsigned char machine_gun_pickup_byte_amount_4;
  char *shotgun_pickup_name;
  MachineGunOwner *shotgun_owner;
  unsigned short shotgun_pickup_reserve;
  unsigned short shotgun_pickup_loaded;
  unsigned short *shotgun_pickup_reserve_pointer;
  short shotgun_pickup_reserve_2;
  short shotgun_pickup_loaded_2;
  unsigned char shotgun_pickup_byte_amount;
  unsigned short shotgun_pickup_loaded_3;
  unsigned short shotgun_pickup_reserve_3;
  int shotgun_pickup_total;
  unsigned short *shotgun_pickup_reserve_pointer_2;
  short shotgun_pickup_reserve_4;
  short shotgun_pickup_loaded_4;
  BrewHelpers *helpers10;
  unsigned char shotgun_pickup_byte_amount_2;
  unsigned char shotgun_pickup_byte_amount_3;
  unsigned short shotgun_pickup_loaded_5;
  unsigned char shotgun_pickup_byte_amount_4;
  char *pistol_pickup_name;
  MachineGunOwner *pistol_owner;
  unsigned short pistol_pickup_reserve;
  unsigned short pistol_pickup_loaded;
  unsigned short *pistol_pickup_reserve_pointer;
  short pistol_pickup_reserve_2;
  short pistol_pickup_loaded_2;
  unsigned char pistol_pickup_byte_amount;
  unsigned short pistol_pickup_loaded_3;
  unsigned short pistol_pickup_reserve_3;
  int pistol_pickup_total;
  unsigned short *pistol_pickup_reserve_pointer_2;
  short pistol_pickup_reserve_4;
  short pistol_pickup_loaded_4;
  BrewHelpers *helpers11;
  unsigned char pistol_pickup_byte_amount_2;
  unsigned char pistol_pickup_byte_amount_3;
  unsigned short pistol_pickup_loaded_5;
  unsigned char pistol_pickup_byte_amount_4;
  unsigned short mg_piercing_reserve;
  int mg_piercing_total;
  BrewHelpers *helpers12;
  App *app10;
  unsigned short *mg_piercing_reserve_pointer;
  short mg_piercing_reserve_2;
  short mg_piercing_loaded;
  int mg_piercing_accepted;
  char *mg_piercing_name;
  unsigned char mg_piercing_byte_amount;
  unsigned short mg_piercing_loaded_2;
  short *mg_piercing_slot_amount;
  short mg_piercing_picked_amount;
  char *mg_piercing_name_2;
  unsigned short grenade_reserve;
  int grenade_total;
  BrewHelpers *helpers13;
  App *app11;
  unsigned short *grenade_reserve_pointer;
  short grenade_reserve_2;
  short grenade_app;
  int grenade_accepted;
  char *grenade_name;
  unsigned char grenade_byte_amount;
  unsigned short grenade_app_2;
  short *grenade_slot_amount;
  short grenade_picked_amount;
  char *grenade_name_2;
  unsigned short mg_special_reserve;
  int mg_special_total;
  BrewHelpers *helpers14;
  App *app12;
  unsigned short *mg_special_reserve_pointer;
  short mg_special_reserve_2;
  short mg_special_loaded;
  int mg_special_accepted;
  char *mg_special_name;
  unsigned char mg_special_byte_amount;
  unsigned short mg_special_loaded_2;
  short *mg_special_slot_amount;
  short mg_special_picked_amount;
  char *mg_special_name_2;
  unsigned short mg_reserve;
  int mg_total;
  BrewHelpers *helpers15;
  App *app13;
  unsigned short *mg_reserve_pointer;
  short mg_reserve_2;
  short mg_loaded;
  int mg_accepted;
  char *mg_name;
  unsigned char mg_byte_amount;
  unsigned short mg_loaded_2;
  short *mg_slot_amount;
  short mg_picked_amount;
  char *mg_name_2;
  unsigned short electric_reserve;
  int electric_total;
  BrewHelpers *helpers16;
  App *app14;
  unsigned short *electric_reserve_pointer;
  short electric_reserve_2;
  short electric_loaded;
  int electric_accepted;
  char *electric_name;
  unsigned char electric_byte_amount;
  unsigned short electric_loaded_2;
  short *electric_slot_amount;
  short electric_picked_amount;
  char *electric_name_2;
  unsigned short shotgun_reserve;
  int shotgun_total;
  BrewHelpers *helpers17;
  App *app15;
  unsigned short *shotgun_reserve_pointer;
  short shotgun_reserve_2;
  short shotgun_loaded;
  int shotgun_accepted;
  char *shotgun_name;
  unsigned char shotgun_byte_amount;
  unsigned short shotgun_loaded_2;
  short *shotgun_slot_amount;
  short shotgun_picked_amount;
  char *shotgun_name_2;
  unsigned short machine_gun_reserve_first;
  int pistol_type_2_total;
  BrewHelpers *helpers18;
  App *app16;
  unsigned short *pistol_type_2_reserve_pointer;
  short pistol_type_2_reserve;
  short pistol_type_2_loaded;
  int pistol_type_2_accepted;
  char *pistol_type_2_name;
  unsigned char pistol_type_2_byte_amount;
  unsigned short pistol_type_2_loaded_2;
  short *pistol_type_2_slot_amount;
  short pistol_type_2_picked_amount;
  char *pistol_type_2_name_2;
  unsigned short pistol_reserve;
  int pistol_total;
  BrewHelpers *helpers19;
  App *app17;
  unsigned short *pistol_reserve_pointer;
  short pistol_reserve_2;
  short pistol_loaded;
  int pistol_accepted;
  char *pistol_name;
  unsigned char pistol_byte_amount;
  unsigned short pistol_loaded_2;
  short *pistol_slot_amount;
  short pistol_picked_amount;
  char *pistol_name_2;
  int hint_id;
  BrewHelpers *helpers20;
  unsigned short dollars;
  unsigned short old_dollars;
  char *dollar_name;
  char *full_slot;

  slot = (char *)((int)container + container->next_slot * 8);
  if (AT(short, slot, 14) <= 1) {
    return 0;
  }
  item_type = AT(short, slot, 14);
  helpers = (BrewHelpers *)GET_HELPER();
  if (item_type == 4) {
    switch (AT(short, slot, 16)) {
    default:
      return 0;
    case 1:
      if ((&helpers->GetAppInstance()->game->level->player->inventory)->AddFirstAidKit() == 0) {
        hint_id = 14;
        hints = GetApp()->game->level->tutorial;
        hints->Show(15, hint_id);
        return 0;
      }
      kit_name = GetItemName(container);
      app = GetApp();
    next_step:;
      messages = app->game->level->messages;
      shown_amount = 1;
      messages->Add(kit_name, shown_amount);
      break;
    case 2:
      if ((&helpers->GetAppInstance()->game->level->player->inventory)->AddEveHypo() == 0) {
        hint_id = 18;
        hints = GetApp()->game->level->tutorial;
        hints->Show(15, hint_id);
        return 0;
      }
      kit_name = GetItemName(container);
      app = GetApp();
      goto next_step;
    case 3:
      if (Inventory_AddAdam((Inventory *)&helpers->GetAppInstance()->game->level->player->inventory, 30) == 0) {
        return 0;
      }
      SendEntityEvent((int)GetApp()->game->dispatcher, NULL, (Entity *)this->machine_gun_owner, 0, 53, NULL);
      kit_name = GetItemName(container);
      shown_amount = 30;
      messages = GetApp()->game->level->messages;
      messages->Add(kit_name, shown_amount);
      break;
    case 4:
      helpers4 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
        tonic_health = helpers4->GetAppInstance()->game->level->player->inventory.health;
        if (tonic_health >= GetApp()->game->level->values->max_health_upgraded) {
        next_step_2:;
          app2 = GetApp();
        next_step_3:;
          hints = app2->game->level->tutorial;
          hint_id = 19;
          hints->Show(15, hint_id);
          return 0;
        }
      } else {
        tonic_health_2 = helpers4->GetAppInstance()->game->level->player->inventory.health;
        if (tonic_health_2 >= GetApp()->game->level->values->max_health) {
          goto next_step_2;
        }
      }
      GetApp()->game->level->tutorial->Show(30, 7);
      tonic_byte_amount = *(signed char *)&GetApp()->game->level->values->large_hypo_amount;
      (&GetApp()->game->level->player->inventory)->ChangeHealth(tonic_byte_amount, 0);
      kit_name = GetItemName(container);
      app = GetApp();
      goto next_step;
    case 5:
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
        snack_health = helpers3->GetAppInstance()->game->level->player->inventory.health;
        if (snack_health >= GetApp()->game->level->values->max_health_upgraded) {
        next_step_4:;
          app2 = GetApp();
          goto next_step_3;
        }
      } else {
        snack_health_2 = helpers3->GetAppInstance()->game->level->player->inventory.health;
        if (snack_health_2 >= GetApp()->game->level->values->max_health) {
          goto next_step_4;
        }
      }
      GetApp()->game->level->tutorial->Show(30, 9);
      snack_byte_amount = *(signed char *)&GetApp()->game->level->values->small_hypo_amount;
      (&GetApp()->game->level->player->inventory)->ChangeHealth(snack_byte_amount, 0);
      kit_name = GetItemName(container);
      app = GetApp();
      goto next_step;
    case 6:
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0 ||
          GetApp()->game->level->has_eve_upgrade != 0) {
        meal_health_2 = GetApp()->game->level->player->inventory.health;
        if (meal_health_2 >= GetApp()->game->level->values->max_health_upgraded) {
          if (GetApp()->game->level->has_eve_upgrade != 0) {
            meal_eve_2 = GetApp()->game->level->player->inventory.eve;
            if (meal_eve_2 < GetApp()->game->level->values->max_eve_upgraded) {
              goto next_step_6;
            }
          }
          meal_eve_3 = GetApp()->game->level->player->inventory.eve;
          if (meal_eve_3 >= GetApp()->game->level->values->max_eve) {
          next_step_5:;
            app2 = GetApp();
            goto next_step_3;
          }
        }
      } else {
        meal_health = GetApp()->game->level->player->inventory.health;
        if (meal_health >= GetApp()->game->level->values->max_health) {
          meal_eve = GetApp()->game->level->player->inventory.eve;
          if (meal_eve >= GetApp()->game->level->values->max_eve) {
            goto next_step_5;
          }
        }
      }
    next_step_6:;
      meal_byte_amount = *(signed char *)&GetApp()->game->level->values->meal_health_amount;
      (&GetApp()->game->level->player->inventory)->ChangeHealth(meal_byte_amount, 0);
      meal_byte_amount_2 = *(signed char *)&GetApp()->game->level->values->meal_eve_amount;
      (&GetApp()->game->level->player->inventory)->AddEve(meal_byte_amount_2);
      meal_name = GetItemName(container);
      GetApp()->game->level->messages->Add(meal_name, 1);
      GetApp()->game->level->tutorial->Show(30, 8);
      break;
    case 7:
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
        drink_health = helpers2->GetAppInstance()->game->level->player->inventory.health;
        if (drink_health >= GetApp()->game->level->values->max_health_upgraded) {
        next_step_7:;
          app2 = GetApp();
          goto next_step_3;
        }
      } else {
        drink_health_2 = helpers2->GetAppInstance()->game->level->player->inventory.health;
        if (drink_health_2 >= GetApp()->game->level->values->max_health) {
          goto next_step_7;
        }
      }
      GetApp()->game->level->tutorial->Show(30, 11);
      drink_byte_amount = *(signed char *)&GetApp()->game->level->values->drink_health_amount;
      (&GetApp()->game->level->player->inventory)->ChangeHealth(drink_byte_amount, 0);
      kit_name = GetItemName(container);
      app = GetApp();
      goto next_step;
    case 8:
      (&helpers->GetAppInstance()->game->level->player->inventory)->ChangeHealth(5, 0);
      (&GetApp()->game->level->player->inventory)->AddEve(-5);
      kit_name = GetItemName(container);
      app = GetApp();
      goto next_step;
    case 10:
      helpers->GetAppInstance()->game->level->unknown_154 = 1;
      key_name = GetItemName(container);
      GetApp()->game->level->messages->Add(key_name, 1);
      trigger = GetApp()->game->FindEntityByName("zTRIGGER_19");
      if (trigger == NULL) {
        break;
      }
      SendEntityEvent((int)GetApp()->game->dispatcher, container->target, trigger, 0, 38, NULL);
      break;
    case 11:
      step_pointer = &helpers->GetAppInstance()->game->level->difficulty_step;
      *(signed char *)step_pointer = *step_pointer + 1;
      GetApp()->game->level->pause_menu->CreateSisterSprite();
      GetApp()->game->level->photograph_timer = 50;
      GetApp()->game->SetPauseOverride();
      break;
    case 0:
    case 9:
      return 0;
    }
  } else if (item_type == 3) {
    switch (AT(short, slot, 16)) {
    default:
      return 0;
    case 1:
      pistol_reserve = helpers->GetAppInstance()->game->level->player->inventory.pistol_ammo;
      pistol_total = pistol_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->clip;
      if (GetApp()->game->level->values->pistol_ammo_max <= (short)pistol_total) {
        app6 = GetApp();
      next_step_8:;
        hints = app6->game->level->tutorial;
        hint_id = 20;
        hints->Show(15, hint_id);
        return 0;
      }
      helpers19 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app17 = helpers19->GetAppInstance();
        app17->game->level->player->inventory.pistol_ammo =
            *(unsigned short *)&app17->game->level->player->inventory.pistol_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        pistol_reserve_pointer =
            (unsigned short *)&helpers19->GetAppInstance()->game->level->player->inventory.pistol_ammo;
        *(short *)pistol_reserve_pointer = GetApp()->game->level->values->pistol_ammo_pickup + *pistol_reserve_pointer;
      }
      pistol_reserve_2 = GetApp()->game->level->player->inventory.pistol_ammo;
      pistol_loaded = GetApp()->game->level->player->pistol->clip;
      if (pistol_reserve_2 + pistol_loaded > GetApp()->game->level->values->pistol_ammo_max) {
        pistol_accepted = GetApp()->game->level->values->pistol_ammo_max - (short)pistol_total;
        pistol_name = GetItemName(container);
        GetApp()->game->level->messages->Add(pistol_name, (short)pistol_accepted);
        pistol_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
        pistol_loaded_2 = GetApp()->game->level->player->pistol->clip;
        GetApp()->game->level->player->inventory.pistol_ammo = pistol_byte_amount - pistol_loaded_2;
        pistol_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *pistol_slot_amount = *(unsigned short *)pistol_slot_amount - (short)pistol_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      pistol_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      pistol_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(pistol_name_2, pistol_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 2:
      machine_gun_reserve_first =
          helpers->GetAppInstance()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
      pistol_type_2_total =
          machine_gun_reserve_first + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_3 <= (short)pistol_type_2_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers18 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app16 = helpers18->GetAppInstance();
        app16->game->level->player->inventory.machine_gun_antipersonnel_rounds =
            *(unsigned short *)&app16->game->level->player->inventory.machine_gun_antipersonnel_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        pistol_type_2_reserve_pointer = (unsigned short *)&helpers18->GetAppInstance()
                                            ->game->level->player->inventory.machine_gun_antipersonnel_rounds;
        *(short *)pistol_type_2_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *pistol_type_2_reserve_pointer;
      }
      pistol_type_2_reserve = GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
      pistol_type_2_loaded = GetApp()->game->level->player->machine_gun->third_clip;
      if (pistol_type_2_reserve + pistol_type_2_loaded > GetApp()->game->level->values->max_machine_gun_ammo_3) {
        pistol_type_2_accepted = GetApp()->game->level->values->max_machine_gun_ammo_3 - (short)pistol_type_2_total;
        pistol_type_2_name = GetItemName(container);
        GetApp()->game->level->messages->Add(pistol_type_2_name, (short)pistol_type_2_accepted);
        pistol_type_2_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
        pistol_type_2_loaded_2 = GetApp()->game->level->player->machine_gun->third_clip;
        GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds =
            pistol_type_2_byte_amount - pistol_type_2_loaded_2;
        pistol_type_2_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *pistol_type_2_slot_amount = *(unsigned short *)pistol_type_2_slot_amount - (short)pistol_type_2_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      pistol_type_2_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      pistol_type_2_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(pistol_type_2_name_2, pistol_type_2_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 3:
      shotgun_reserve = helpers->GetAppInstance()->game->level->player->inventory.shotgun_ammo;
      shotgun_total = shotgun_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->clip;
      if (GetApp()->game->level->values->shotgun_ammo_max <= (short)shotgun_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers17 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app15 = helpers17->GetAppInstance();
        app15->game->level->player->inventory.shotgun_ammo =
            *(unsigned short *)&app15->game->level->player->inventory.shotgun_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        shotgun_reserve_pointer =
            (unsigned short *)&helpers17->GetAppInstance()->game->level->player->inventory.shotgun_ammo;
        *(short *)shotgun_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *shotgun_reserve_pointer;
      }
      shotgun_reserve_2 = GetApp()->game->level->player->inventory.shotgun_ammo;
      shotgun_loaded = GetApp()->game->level->player->shotgun->clip;
      if (shotgun_reserve_2 + shotgun_loaded > GetApp()->game->level->values->shotgun_ammo_max) {
        shotgun_accepted = GetApp()->game->level->values->shotgun_ammo_max - (short)shotgun_total;
        shotgun_name = GetItemName(container);
        GetApp()->game->level->messages->Add(shotgun_name, (short)shotgun_accepted);
        shotgun_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_max;
        shotgun_loaded_2 = GetApp()->game->level->player->shotgun->clip;
        GetApp()->game->level->player->inventory.shotgun_ammo = shotgun_byte_amount - shotgun_loaded_2;
        shotgun_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *shotgun_slot_amount = *(unsigned short *)shotgun_slot_amount - (short)shotgun_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      shotgun_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      shotgun_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(shotgun_name_2, shotgun_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 4:
    case 16:
      electric_reserve = helpers->GetAppInstance()->game->level->player->inventory.shotgun_second_ammo;
      electric_total = electric_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->second_clip;
      if (GetApp()->game->level->values->shotgun_second_ammo_max <= (short)electric_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers16 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app14 = helpers16->GetAppInstance();
        app14->game->level->player->inventory.shotgun_second_ammo =
            *(unsigned short *)&app14->game->level->player->inventory.shotgun_second_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        electric_reserve_pointer =
            (unsigned short *)&helpers16->GetAppInstance()->game->level->player->inventory.shotgun_second_ammo;
        *(short *)electric_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *electric_reserve_pointer;
      }
      electric_reserve_2 = GetApp()->game->level->player->inventory.shotgun_second_ammo;
      electric_loaded = GetApp()->game->level->player->shotgun->second_clip;
      if (electric_reserve_2 + electric_loaded > GetApp()->game->level->values->shotgun_second_ammo_max) {
        electric_accepted = GetApp()->game->level->values->shotgun_second_ammo_max - (short)electric_total;
        electric_name = GetItemName(container);
        GetApp()->game->level->messages->Add(electric_name, (short)electric_accepted);
        electric_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_second_ammo_max;
        electric_loaded_2 = GetApp()->game->level->player->shotgun->second_clip;
        GetApp()->game->level->player->inventory.shotgun_second_ammo = electric_byte_amount - electric_loaded_2;
        electric_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *electric_slot_amount = *(unsigned short *)electric_slot_amount - (short)electric_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      electric_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      electric_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(electric_name_2, electric_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 5:
      mg_reserve = helpers->GetAppInstance()->game->level->player->inventory.machine_gun_ammo;
      mg_total = mg_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->clip;
      if (GetApp()->game->level->values->machine_gun_ammo_max <= (short)mg_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers15 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app13 = helpers15->GetAppInstance();
        app13->game->level->player->inventory.machine_gun_ammo =
            *(unsigned short *)&app13->game->level->player->inventory.machine_gun_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_reserve_pointer =
            (unsigned short *)&helpers15->GetAppInstance()->game->level->player->inventory.machine_gun_ammo;
        *(short *)mg_reserve_pointer = GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_reserve_pointer;
      }
      mg_reserve_2 = GetApp()->game->level->player->inventory.machine_gun_ammo;
      mg_loaded = GetApp()->game->level->player->machine_gun->clip;
      if (mg_reserve_2 + mg_loaded > GetApp()->game->level->values->machine_gun_ammo_max) {
        mg_accepted = GetApp()->game->level->values->machine_gun_ammo_max - (short)mg_total;
        mg_name = GetItemName(container);
        GetApp()->game->level->messages->Add(mg_name, (short)mg_accepted);
        mg_byte_amount = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
        mg_loaded_2 = GetApp()->game->level->player->machine_gun->clip;
        GetApp()->game->level->player->inventory.machine_gun_ammo = mg_byte_amount - mg_loaded_2;
        mg_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_slot_amount = *(unsigned short *)mg_slot_amount - (short)mg_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      mg_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      mg_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(mg_name_2, mg_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 6:
      mg_special_reserve = helpers->GetAppInstance()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
      mg_special_total =
          mg_special_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_3 <= (short)mg_special_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers14 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app12 = helpers14->GetAppInstance();
        app12->game->level->player->inventory.machine_gun_antipersonnel_rounds =
            *(unsigned short *)&app12->game->level->player->inventory.machine_gun_antipersonnel_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_special_reserve_pointer = (unsigned short *)&helpers14->GetAppInstance()
                                         ->game->level->player->inventory.machine_gun_antipersonnel_rounds;
        *(short *)mg_special_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_special_reserve_pointer;
      }
      mg_special_reserve_2 = GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
      mg_special_loaded = GetApp()->game->level->player->machine_gun->third_clip;
      if (mg_special_reserve_2 + mg_special_loaded > GetApp()->game->level->values->max_machine_gun_ammo_3) {
        mg_special_accepted = GetApp()->game->level->values->max_machine_gun_ammo_3 - (short)mg_special_total;
        mg_special_name = GetItemName(container);
        GetApp()->game->level->messages->Add(mg_special_name, (short)mg_special_accepted);
        mg_special_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
        mg_special_loaded_2 = GetApp()->game->level->player->machine_gun->third_clip;
        GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds =
            mg_special_byte_amount - mg_special_loaded_2;
        mg_special_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_special_slot_amount = *(unsigned short *)mg_special_slot_amount - (short)mg_special_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      mg_special_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      mg_special_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(mg_special_name_2, mg_special_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 7:
      grenade_reserve = helpers->GetAppInstance()->game->level->player->inventory.grenade_ammo;
      grenade_total = grenade_reserve + *(unsigned short *)&GetApp()->game->level->player->grenade_launcher->clip;
      if (GetApp()->game->level->values->grenade_ammo_max <= (short)grenade_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers13 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app11 = helpers13->GetAppInstance();
        app11->game->level->player->inventory.grenade_ammo =
            *(unsigned short *)&app11->game->level->player->inventory.grenade_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        grenade_reserve_pointer =
            (unsigned short *)&helpers13->GetAppInstance()->game->level->player->inventory.grenade_ammo;
        *(short *)grenade_reserve_pointer =
            GetApp()->game->level->values->grenade_ammo_pickup + *grenade_reserve_pointer;
      }
      grenade_reserve_2 = GetApp()->game->level->player->inventory.grenade_ammo;
      grenade_app = GetApp()->game->level->player->grenade_launcher->clip;
      if (grenade_reserve_2 + grenade_app > GetApp()->game->level->values->grenade_ammo_max) {
        grenade_accepted = GetApp()->game->level->values->grenade_ammo_max - (short)grenade_total;
        grenade_name = GetItemName(container);
        GetApp()->game->level->messages->Add(grenade_name, (short)grenade_accepted);
        grenade_byte_amount = *(signed char *)&GetApp()->game->level->values->grenade_ammo_max;
        grenade_app_2 = GetApp()->game->level->player->grenade_launcher->clip;
        GetApp()->game->level->player->inventory.grenade_ammo = grenade_byte_amount - grenade_app_2;
        grenade_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *grenade_slot_amount = *(unsigned short *)grenade_slot_amount - (short)grenade_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      grenade_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      grenade_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(grenade_name_2, grenade_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 8:
      mg_piercing_reserve = helpers->GetAppInstance()->game->level->player->inventory.machine_gun_piercing_rounds;
      mg_piercing_total =
          mg_piercing_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->second_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_2 <= (short)mg_piercing_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers12 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app10 = helpers12->GetAppInstance();
        app10->game->level->player->inventory.machine_gun_piercing_rounds =
            *(unsigned short *)&app10->game->level->player->inventory.machine_gun_piercing_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_piercing_reserve_pointer =
            (unsigned short *)&helpers12->GetAppInstance()->game->level->player->inventory.machine_gun_piercing_rounds;
        *(short *)mg_piercing_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_piercing_reserve_pointer;
      }
      mg_piercing_reserve_2 = GetApp()->game->level->player->inventory.machine_gun_piercing_rounds;
      mg_piercing_loaded = GetApp()->game->level->player->machine_gun->second_clip;
      if (mg_piercing_reserve_2 + mg_piercing_loaded > GetApp()->game->level->values->max_machine_gun_ammo_2) {
        mg_piercing_accepted = GetApp()->game->level->values->max_machine_gun_ammo_2 - (short)mg_piercing_total;
        mg_piercing_name = GetItemName(container);
        GetApp()->game->level->messages->Add(mg_piercing_name, (short)mg_piercing_accepted);
        mg_piercing_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_2;
        mg_piercing_loaded_2 = GetApp()->game->level->player->machine_gun->second_clip;
        GetApp()->game->level->player->inventory.machine_gun_piercing_rounds =
            mg_piercing_byte_amount - mg_piercing_loaded_2;
        mg_piercing_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_piercing_slot_amount = *(unsigned short *)mg_piercing_slot_amount - (short)mg_piercing_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      mg_piercing_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      mg_piercing_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(mg_piercing_name_2, mg_piercing_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 10:
      if (this->machine_gun_owner->unknown_1fc->unknown_5b == 0) {
        this->machine_gun_owner->unknown_1fc->unknown_5b = 1;
        this->machine_gun_owner->unknown_22e = 0;
        this->machine_gun_owner->unknown_21c = 1;
        this->machine_gun_owner->unknown_22d = 1;
        pistol_pickup_name = GetItemName(container);
        GetApp()->game->level->messages->Add(pistol_pickup_name, 1);
        if (this->machine_gun_owner->unknown_230 != 0) {
          this->machine_gun_owner->unknown_230 = 1;
          pistol_owner = this->machine_gun_owner;
          ((PlayerStateMachine *)pistol_owner->player)->RequestState(7, 0);
        }
        pistol_pickup_reserve = GetApp()->game->level->player->inventory.pistol_ammo;
        pistol_pickup_loaded = GetApp()->game->level->player->pistol->clip;
        if (GetApp()->game->level->values->pistol_ammo_max <= (short)(pistol_pickup_reserve + pistol_pickup_loaded)) {
          return 1;
        }
        pistol_pickup_reserve_pointer = (unsigned short *)&GetApp()->game->level->player->inventory.pistol_ammo;
        *(short *)pistol_pickup_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *pistol_pickup_reserve_pointer;
        pistol_pickup_reserve_2 = GetApp()->game->level->player->inventory.pistol_ammo;
        pistol_pickup_loaded_2 = GetApp()->game->level->player->pistol->clip;
        if (pistol_pickup_reserve_2 + pistol_pickup_loaded_2 > GetApp()->game->level->values->pistol_ammo_max) {
          pistol_pickup_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
          pistol_pickup_loaded_3 = GetApp()->game->level->player->pistol->clip;
          GetApp()->game->level->player->inventory.pistol_ammo = pistol_pickup_byte_amount - pistol_pickup_loaded_3;
        }
        app5 = GetApp();
      } else {
        pistol_pickup_reserve_3 = helpers->GetAppInstance()->game->level->player->inventory.pistol_ammo;
        pistol_pickup_total = pistol_pickup_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->pistol->clip;
        if (GetApp()->game->level->values->pistol_ammo_max <= (short)pistol_pickup_total) {
          app6 = GetApp();
          goto next_step_8;
        }
        pistol_pickup_reserve_pointer_2 = (unsigned short *)&GetApp()->game->level->player->inventory.pistol_ammo;
        *(short *)pistol_pickup_reserve_pointer_2 =
            GetApp()->game->level->values->pistol_ammo_pickup + *pistol_pickup_reserve_pointer_2;
        pistol_pickup_reserve_4 = GetApp()->game->level->player->inventory.pistol_ammo;
        pistol_pickup_loaded_4 = GetApp()->game->level->player->pistol->clip;
        helpers11 = (BrewHelpers *)GET_HELPER();
        if (pistol_pickup_reserve_4 + pistol_pickup_loaded_4 > GetApp()->game->level->values->pistol_ammo_max) {
          pistol_pickup_byte_amount_2 =
              *(signed char *)&helpers11->GetAppInstance()->game->level->values->pistol_ammo_max;
          GetApp()->game->level->messages->Add("Pistol Rounds",
                                               (short)(pistol_pickup_byte_amount_2 - (short)pistol_pickup_total));
          pistol_pickup_byte_amount_3 = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
          pistol_pickup_loaded_5 = GetApp()->game->level->player->pistol->clip;
          GetApp()->game->level->player->inventory.pistol_ammo = pistol_pickup_byte_amount_3 - pistol_pickup_loaded_5;
          app5 = GetApp();
        } else {
          pistol_pickup_byte_amount_4 =
              *(signed char *)&helpers11->GetAppInstance()->game->level->values->pistol_ammo_pickup;
          GetApp()->game->level->messages->Add("Pistol Rounds", pistol_pickup_byte_amount_4);
          app5 = GetApp();
        }
      }
      app5->game->level->player->UpdateWeapons();
      break;
    case 11:
      if (this->machine_gun_owner->unknown_204->unknown_5b == 0) {
        this->machine_gun_owner->unknown_204->unknown_5b = 1;
        this->machine_gun_owner->unknown_22e = 0;
        this->machine_gun_owner->unknown_21c = 3;
        this->machine_gun_owner->unknown_22d = 3;
        shotgun_pickup_name = GetItemName(container);
        GetApp()->game->level->messages->Add(shotgun_pickup_name, 1);
        if (this->machine_gun_owner->unknown_230 != 0) {
          this->machine_gun_owner->unknown_230 = 1;
          shotgun_owner = this->machine_gun_owner;
          ((PlayerStateMachine *)shotgun_owner->player)->RequestState(7, 0);
        }
        shotgun_pickup_reserve = GetApp()->game->level->player->inventory.shotgun_ammo;
        shotgun_pickup_loaded = GetApp()->game->level->player->shotgun->clip;
        if (GetApp()->game->level->values->shotgun_ammo_max <=
            (short)(shotgun_pickup_reserve + shotgun_pickup_loaded)) {
          return 1;
        }
        shotgun_pickup_reserve_pointer = (unsigned short *)&GetApp()->game->level->player->inventory.shotgun_ammo;
        *(short *)shotgun_pickup_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *shotgun_pickup_reserve_pointer;
        shotgun_pickup_reserve_2 = GetApp()->game->level->player->inventory.shotgun_ammo;
        shotgun_pickup_loaded_2 = GetApp()->game->level->player->shotgun->clip;
        if (shotgun_pickup_reserve_2 + shotgun_pickup_loaded_2 > GetApp()->game->level->values->shotgun_ammo_max) {
          shotgun_pickup_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_max;
          shotgun_pickup_loaded_3 = GetApp()->game->level->player->shotgun->clip;
          GetApp()->game->level->player->inventory.shotgun_ammo = shotgun_pickup_byte_amount - shotgun_pickup_loaded_3;
        }
        app5 = GetApp();
      } else {
        shotgun_pickup_reserve_3 = helpers->GetAppInstance()->game->level->player->inventory.shotgun_ammo;
        shotgun_pickup_total =
            shotgun_pickup_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->shotgun->clip;
        if (GetApp()->game->level->values->shotgun_ammo_max <= (short)shotgun_pickup_total) {
          app6 = GetApp();
          goto next_step_8;
        }
        shotgun_pickup_reserve_pointer_2 = (unsigned short *)&GetApp()->game->level->player->inventory.shotgun_ammo;
        *(short *)shotgun_pickup_reserve_pointer_2 =
            GetApp()->game->level->values->shotgun_ammo_pickup + *shotgun_pickup_reserve_pointer_2;
        shotgun_pickup_reserve_4 = GetApp()->game->level->player->inventory.shotgun_ammo;
        shotgun_pickup_loaded_4 = GetApp()->game->level->player->shotgun->clip;
        helpers10 = (BrewHelpers *)GET_HELPER();
        if (shotgun_pickup_reserve_4 + shotgun_pickup_loaded_4 > GetApp()->game->level->values->shotgun_ammo_max) {
          shotgun_pickup_byte_amount_2 =
              *(signed char *)&helpers10->GetAppInstance()->game->level->values->shotgun_ammo_max;
          GetApp()->game->level->messages->Add("00 Buck",
                                               (short)(shotgun_pickup_byte_amount_2 - (short)shotgun_pickup_total));
          shotgun_pickup_byte_amount_3 = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_max;
          shotgun_pickup_loaded_5 = GetApp()->game->level->player->shotgun->clip;
          GetApp()->game->level->player->inventory.shotgun_ammo =
              shotgun_pickup_byte_amount_3 - shotgun_pickup_loaded_5;
          app5 = GetApp();
        } else {
          shotgun_pickup_byte_amount_4 =
              *(signed char *)&helpers10->GetAppInstance()->game->level->values->shotgun_ammo_pickup;
          GetApp()->game->level->messages->Add("00 Buck", shotgun_pickup_byte_amount_4);
          app5 = GetApp();
        }
      }
      app5->game->level->player->UpdateWeapons();
      break;
    case 12:
      if (this->machine_gun_owner->unknown_200->unknown_5b == 0) {
        this->machine_gun_owner->unknown_200->unknown_5b = 1;
        this->machine_gun_owner->unknown_22e = 0;
        this->machine_gun_owner->unknown_21c = 2;
        this->machine_gun_owner->unknown_22d = 2;
        machine_gun_pickup_name = GetItemName(container);
        GetApp()->game->level->messages->Add(machine_gun_pickup_name, 1);
        if (this->machine_gun_owner->unknown_230 != 0) {
          this->machine_gun_owner->unknown_230 = 1;
          machine_gun_owner = this->machine_gun_owner;
          ((PlayerStateMachine *)machine_gun_owner->player)->RequestState(7, 0);
        }
        machine_gun_pickup_reserve = GetApp()->game->level->player->inventory.machine_gun_ammo;
        machine_gun_pickup_loaded = GetApp()->game->level->player->machine_gun->clip;
        if (GetApp()->game->level->values->machine_gun_ammo_max <=
            (short)(machine_gun_pickup_reserve + machine_gun_pickup_loaded)) {
          return 1;
        }
        machine_gun_pickup_reserve_pointer = (unsigned short *)&GetApp()->game->level->player->inventory.shotgun_ammo;
        *(short *)machine_gun_pickup_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *machine_gun_pickup_reserve_pointer;
        machine_gun_pickup_reserve_2 = GetApp()->game->level->player->inventory.machine_gun_ammo;
        machine_gun_pickup_loaded_2 = GetApp()->game->level->player->machine_gun->clip;
        if (machine_gun_pickup_reserve_2 + machine_gun_pickup_loaded_2 >
            GetApp()->game->level->values->machine_gun_ammo_max) {
          machine_gun_pickup_byte_amount = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
          machine_gun_pickup_loaded_3 = GetApp()->game->level->player->machine_gun->clip;
          GetApp()->game->level->player->inventory.machine_gun_ammo =
              machine_gun_pickup_byte_amount - machine_gun_pickup_loaded_3;
        }
        app5 = GetApp();
      } else {
        machine_gun_pickup_reserve_3 = helpers->GetAppInstance()->game->level->player->inventory.machine_gun_ammo;
        machine_gun_pickup_total =
            machine_gun_pickup_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->machine_gun->clip;
        if (GetApp()->game->level->values->machine_gun_ammo_max <= (short)machine_gun_pickup_total) {
          app6 = GetApp();
          goto next_step_8;
        }
        machine_gun_pickup_reserve_pointer_2 = (unsigned short *)&GetApp()->game->level->player->inventory.shotgun_ammo;
        *(short *)machine_gun_pickup_reserve_pointer_2 =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *machine_gun_pickup_reserve_pointer_2;
        machine_gun_pickup_reserve_4 = GetApp()->game->level->player->inventory.machine_gun_ammo;
        machine_gun_pickup_loaded_4 = GetApp()->game->level->player->machine_gun->clip;
        helpers9 = (BrewHelpers *)GET_HELPER();
        if (machine_gun_pickup_reserve_4 + machine_gun_pickup_loaded_4 >
            GetApp()->game->level->values->machine_gun_ammo_max) {
          machine_gun_pickup_byte_amount_2 =
              *(signed char *)&helpers9->GetAppInstance()->game->level->values->machine_gun_ammo_max;
          GetApp()->game->level->messages->Add(
              "Machine Gun Rounds", (short)(machine_gun_pickup_byte_amount_2 - (short)machine_gun_pickup_total));
          machine_gun_pickup_byte_amount_3 = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
          machine_gun_pickup_loaded_5 = GetApp()->game->level->player->machine_gun->clip;
          GetApp()->game->level->player->inventory.machine_gun_ammo =
              machine_gun_pickup_byte_amount_3 - machine_gun_pickup_loaded_5;
          app5 = GetApp();
        } else {
          machine_gun_pickup_byte_amount_4 =
              *(signed char *)&helpers9->GetAppInstance()->game->level->values->machine_gun_ammo_pickup;
          GetApp()->game->level->messages->Add("Machine Gun Rounds", machine_gun_pickup_byte_amount_4);
          app5 = GetApp();
        }
      }
      app5->game->level->player->UpdateWeapons();
      break;
    case 14:
      antipersonnel_reserve = helpers->GetAppInstance()->game->level->player->inventory.pistol_special_ammo;
      antipersonnel_total =
          antipersonnel_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->third_clip;
      if (GetApp()->game->level->values->pistol_special_ammo_max <= (short)antipersonnel_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers8 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app9 = helpers8->GetAppInstance();
        app9->game->level->player->inventory.pistol_special_ammo =
            *(unsigned short *)&app9->game->level->player->inventory.pistol_special_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        antipersonnel_reserve_pointer =
            (unsigned short *)&helpers8->GetAppInstance()->game->level->player->inventory.pistol_special_ammo;
        *(short *)antipersonnel_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *antipersonnel_reserve_pointer;
      }
      antipersonnel_reserve_2 = GetApp()->game->level->player->inventory.pistol_special_ammo;
      antipersonnel_loaded = GetApp()->game->level->player->pistol->third_clip;
      if (antipersonnel_reserve_2 + antipersonnel_loaded > GetApp()->game->level->values->pistol_special_ammo_max) {
        antipersonnel_accepted = GetApp()->game->level->values->pistol_special_ammo_max - (short)antipersonnel_total;
        antipersonnel_name = GetItemName(container);
        GetApp()->game->level->messages->Add(antipersonnel_name, (short)antipersonnel_accepted);
        antipersonnel_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_special_ammo_max;
        antipersonnel_loaded_2 = GetApp()->game->level->player->pistol->third_clip;
        GetApp()->game->level->player->inventory.pistol_special_ammo =
            antipersonnel_byte_amount - antipersonnel_loaded_2;
        antipersonnel_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *antipersonnel_slot_amount = *(unsigned short *)antipersonnel_slot_amount - (short)antipersonnel_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      antipersonnel_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      antipersonnel_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(antipersonnel_name_2, antipersonnel_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 15:
      armor_piercing_reserve = helpers->GetAppInstance()->game->level->player->inventory.pistol_piercing_ammo;
      armor_piercing_total =
          armor_piercing_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->second_clip;
      if (GetApp()->game->level->values->pistol_piercing_ammo_max <= (short)armor_piercing_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers7 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app8 = helpers7->GetAppInstance();
        app8->game->level->player->inventory.pistol_piercing_ammo =
            *(unsigned short *)&app8->game->level->player->inventory.pistol_piercing_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        armor_piercing_reserve_pointer =
            (unsigned short *)&helpers7->GetAppInstance()->game->level->player->inventory.pistol_piercing_ammo;
        *(short *)armor_piercing_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *armor_piercing_reserve_pointer;
      }
      armor_piercing_reserve_2 = GetApp()->game->level->player->inventory.pistol_piercing_ammo;
      armor_piercing_loaded = GetApp()->game->level->player->pistol->second_clip;
      if (armor_piercing_reserve_2 + armor_piercing_loaded > GetApp()->game->level->values->pistol_piercing_ammo_max) {
        armor_piercing_accepted = GetApp()->game->level->values->pistol_piercing_ammo_max - (short)armor_piercing_total;
        armor_piercing_name = GetItemName(container);
        GetApp()->game->level->messages->Add(armor_piercing_name, (short)armor_piercing_accepted);
        armor_piercing_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_piercing_ammo_max;
        armor_piercing_loaded_2 = GetApp()->game->level->player->pistol->second_clip;
        GetApp()->game->level->player->inventory.pistol_piercing_ammo =
            armor_piercing_byte_amount - armor_piercing_loaded_2;
        armor_piercing_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *armor_piercing_slot_amount = *(unsigned short *)armor_piercing_slot_amount - (short)armor_piercing_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      armor_piercing_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      armor_piercing_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(armor_piercing_name_2, armor_piercing_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 17:
      exploding_reserve = helpers->GetAppInstance()->game->level->player->inventory.shotgun_third_ammo;
      exploding_total = exploding_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->third_clip;
      if (GetApp()->game->level->values->shotgun_third_ammo_max <= (short)exploding_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers6 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app7 = helpers6->GetAppInstance();
        app7->game->level->player->inventory.shotgun_third_ammo =
            *(unsigned short *)&app7->game->level->player->inventory.shotgun_third_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        exploding_reserve_pointer =
            (unsigned short *)&helpers6->GetAppInstance()->game->level->player->inventory.shotgun_third_ammo;
        *(short *)exploding_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *exploding_reserve_pointer;
      }
      exploding_reserve_2 = GetApp()->game->level->player->inventory.shotgun_third_ammo;
      exploding_loaded = GetApp()->game->level->player->shotgun->third_clip;
      if (exploding_reserve_2 + exploding_loaded > GetApp()->game->level->values->shotgun_third_ammo_max) {
        exploding_accepted = GetApp()->game->level->values->shotgun_third_ammo_max - (short)exploding_total;
        exploding_name = GetItemName(container);
        GetApp()->game->level->messages->Add(exploding_name, (short)exploding_accepted);
        exploding_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_third_ammo_max;
        exploding_loaded_2 = GetApp()->game->level->player->shotgun->third_clip;
        GetApp()->game->level->player->inventory.shotgun_third_ammo = exploding_byte_amount - exploding_loaded_2;
        exploding_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *exploding_slot_amount = *(unsigned short *)exploding_slot_amount - (short)exploding_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
        return 0;
      }
      exploding_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      exploding_name_2 = GetItemName(container);
      GetApp()->game->level->messages->Add(exploding_name_2, exploding_picked_amount);
      app5 = GetApp();
      app5->game->level->player->UpdateWeapons();
      break;
    case 18:
      mg_special_2_reserve = helpers->GetAppInstance()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
      mg_special_2_total =
          mg_special_2_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_3 <= (short)mg_special_2_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers5 = (BrewHelpers *)GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app3 = helpers5->GetAppInstance();
        app3->game->level->player->inventory.machine_gun_antipersonnel_rounds =
            *(unsigned short *)&app3->game->level->player->inventory.machine_gun_antipersonnel_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_special_2_reserve_pointer = (unsigned short *)&helpers5->GetAppInstance()
                                           ->game->level->player->inventory.machine_gun_antipersonnel_rounds;
        *(short *)mg_special_2_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_special_2_reserve_pointer;
      }
      mg_special_2_reserve_2 = GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds;
      mg_special_2_loaded = GetApp()->game->level->player->machine_gun->third_clip;
      if (mg_special_2_reserve_2 + mg_special_2_loaded > GetApp()->game->level->values->max_machine_gun_ammo_3) {
        mg_special_2_accepted = GetApp()->game->level->values->max_machine_gun_ammo_3 - (short)mg_special_2_total;
        mg_special_2_name = GetItemName(container);
        GetApp()->game->level->messages->Add(mg_special_2_name, (short)mg_special_2_accepted);
        mg_special_2_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
        mg_special_2_loaded_2 = GetApp()->game->level->player->machine_gun->third_clip;
        GetApp()->game->level->player->inventory.machine_gun_antipersonnel_rounds =
            mg_special_2_byte_amount - mg_special_2_loaded_2;
        mg_special_2_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_special_2_slot_amount = *(unsigned short *)mg_special_2_slot_amount - (short)mg_special_2_accepted;
        app4 = GetApp();
        app4->game->level->player->UpdateWeapons();
      } else {
        mg_special_2_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
        mg_special_2_name_2 = GetItemName(container);
        GetApp()->game->level->messages->Add(mg_special_2_name_2, mg_special_2_picked_amount);
        app5 = GetApp();
        app5->game->level->player->UpdateWeapons();
        break;
      }
    case 0:
    case 9:
      return 0;
    case 13:
      break;
    }
  } else {
    if (item_type != 2) {
      return 0;
    }
    if ((&helpers->GetAppInstance()->game->level->player->inventory)
            ->AddDollars(*(short *)((int)container + container->next_slot * 8 + 18)) != 0) {
      helpers20 = (BrewHelpers *)GetApp()->game->level->player;
      SendEntityEvent((int)GetApp()->game->dispatcher, NULL, (Entity *)helpers20, 0, 52, NULL);
      dollars = GetApp()->game->level->player->inventory.dollars;
      old_dollars = GetApp()->game->level->player->inventory.wallet;
      dollar_name = GetItemName(container);
      GetApp()->game->level->messages->Add(dollar_name, (short)(dollars - old_dollars));
    }
    if (GetApp()->game->level->player->inventory.wallet + *(short *)((int)container + container->next_slot * 8 + 18) >
        500) {
      full_slot = (char *)((int)container + container->next_slot * 8);
      AT(short, full_slot, 18) =
          *(unsigned short *)&GetApp()->game->level->player->inventory.wallet + AT(unsigned short, full_slot, 18) - 500;
      return 0;
    }
  }
  return 1;
}

// Keeps the health bar of whatever the player is aiming at.
int LootPopup::UpdateEnemyHealthBar(int unused) {
  Vec3 eye;
  Sum sum;
  MachineGunOwner *player;
  Enemy5 *enemy;
  int has_weapon;
  signed char is_hidden;
  App *app;
  char *camera_x;
  Vec3 *offset;
  int offset_x;
  int offset_y;
  char *camera_y;
  int is_active;
  Enemy5 *target;
  int health;
  int splicer_kind;
  int max_health;

  if (GetApp()->game->level->messages->unknown_9f4 != 0) {
    GetApp()->game->level->messages->Update();
  }
  if (machine_gun_owner == NULL) {
    machine_gun_owner = (MachineGunOwner *)GetApp()->game->FindEntityByName("player");
  }
  player = machine_gun_owner;
  enemy = player->enemy_2;
  is_hidden = 1;
  if (enemy != NULL) {
    enemy = player->enemy;
    if (enemy != NULL) {
      has_weapon = player->has_weapon;
      if (has_weapon != 0) {
        is_hidden = enemy->type >= 19;
      }
    }
  }
  if (!is_hidden && enemy->is_alive != 0) {
    player->aimed_enemy = enemy;
  update_bar:;
    app = GetApp();
    camera_x = (char *)app->game->level->camera->position.x;
    offset = (Vec3 *)((int)app->game->level->camera + 256);
    offset_x = offset->x;
    offset_y = offset->y;
    camera_y = (char *)app->game->level->camera->position.y;
    sum.unknown_8 = (char *)(app->game->level->camera->position.z + offset->z);
    sum.unknown_0 = &camera_x[offset_x];
    sum.unknown_4 = &camera_y[offset_y];
    eye.Copy2((Vec3 *)&sum);
    if (machine_gun_owner->aimed_enemy->is_alive != 0) {
      is_active = machine_gun_owner->aimed_enemy->unknown_74;
      if (is_active != 0 && GetApp()->game->level->collision->tree->HasLineOfSight(
                                &eye, (Target3 *)machine_gun_owner->aimed_enemy) != 0) {
        target = machine_gun_owner->aimed_enemy;
        if (target->type == 33) {
          return 1;
        }
        switch (target->type - 2) {
        default:
          health = -1;
          max_health = 1;
          break;
        case 0:
          health = target->big_daddy_health;
          max_health = 300;
          break;
        case 12:
          health = target->thuggish_health;
          max_health = 100;
          break;
        case 14:
          health = target->leadhead_health;
          max_health = 150;
          break;
        case 13:
          splicer_kind = target->splicer_kind;
          health = target->nitro_health;
          if (splicer_kind != 4) {
            max_health = 175;
          } else {
          tough_splicer:;
            max_health = 200;
          }
          break;
        case 8:
          health = target->steinman_health;
          goto tough_splicer;
        case 2:
        case 3:
        case 4:
          health = target->device_health;
          max_health = 100;
          break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
          health = -1;
          max_health = 1;
          break;
        }
        if (health >= 0) {
          SetProgressBar(health, max_health);
        }
      } else {
        goto lose_target;
      }
    } else {
    lose_target:;
      machine_gun_owner->aimed_enemy = NULL;
      show_bar = 0;
    }
  } else {
    if (player->aimed_enemy != NULL) {
      goto update_bar;
    }
    show_bar = 0;
  }
  return 1;
}

void LootPopup::Destroy(int free_memory) {
  Level *result;
  App *app;
  int *methods;
  int destroy_offset;

  if (panel_sprite != NULL) {
    delete panel_sprite;
    panel_sprite = NULL;
  }
  if (bar_sprite != NULL) {
    delete bar_sprite;
    bar_sprite = NULL;
  }
  if (dollar_sprite != NULL) {
    delete dollar_sprite;
    dollar_sprite = NULL;
  }
  if (adam_sprite != NULL) {
    delete adam_sprite;
    adam_sprite = NULL;
  }
  result = (Level *)GetApp()->game->level->countdown_icon;
  if (result != NULL) {
    app = GetApp();
    if (app->game->level->countdown_icon != NULL) {
      methods = (int *)*(int *)app->game->level->countdown_icon;
      destroy_offset = *methods;
      METHOD(METHOD_ADDRESS(destroy_offset, methods))(app->game->level->countdown_icon, 1);
    }
    result = GetApp()->game->level;
    result->countdown_icon = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

// Picks the item up and says on screen what was found.
int Prop::Collect(int collect) {
  Machine *machine;
  PlayerState *new_state;
  int owner;
  PlayerState *old_state;
  int exit_function;
  int exiting_owner;
  int entering_owner;
  unsigned char kind;
  char *item_name;
  App *app;
  EntryTable *messages;
  int amount;

  if (collect == 0) {
    is_collected = 0;
    is_in_use = 1;
    is_solid = 1;
    return 0;
  }
  if (swing_state != 0) {
    player->telekinesis->is_cast_pending = 0;
    player->held_object = NULL;
    player->inventory.AddEve(-10);
    machine = (Machine *)player->hands;
    new_state = (*(Block124 **)&machine->name[8])->new_state;
    if (new_state != NULL) {
      owner = *(int *)&machine->type;
      if (owner != 0) {
        old_state = *(PlayerState **)&machine->name[0];
        *(PlayerState **)&machine->name[4] = old_state;
        if (old_state != NULL) {
          exit_function = old_state->exit_function;
          if (exit_function != 0) {
            exiting_owner = *(int *)&machine->type;
            ((Function)exit_function)(exiting_owner);
          }
        }
        *(PlayerState **)&machine->name[0] = new_state;
        if (new_state->callback != NULL) {
          entering_owner = *(int *)&machine->type;
          new_state->callback(entering_owner);
        }
      }
    }
  }
  is_in_use = 0;
  is_collected = 1;
  is_solid = 0;
  kind = *(signed char *)&prop_kind;
  if (kind == 25) {
    item_name = (char *)LootGetName(kind);
    app = GetApp();
  show_message:;
    messages = app->game->level->messages;
    amount = 1;
  } else {
    if (*(unsigned short *)&this->amount == 0 && kind != 5) {
      item_name = (char *)LootGetName(kind);
      app = GetApp();
      goto show_message;
    }
    if (kind == 5) {
      return 1;
    }
    item_name = (char *)LootGetName(kind);
    messages = GetApp()->game->level->messages;
    amount = *&this->amount;
  }
  messages->Add(item_name, amount);
  return 1;
}

// The on-screen name of a kind of pickup.
int Prop::LootGetName(int kind) {
  int value;

  value = kind;
  if (kind == 26) {
    value = 0x27270;
    return (int)table_46 + value;
  }
  if (kind <= 26) {
    switch (value - 2) {
    default:;
    case 10:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 18:
    case 20:
    case 21:
      break;
    case 0:
      return (int)"Liqour Bottle";
    case 1:
      return (int)"First Aid Kit";
    case 2:
      return (int)"Bathy Sphere";
    case 3:
      if (amount <= 1) {
        return (int)"Dollar";
      }
      return (int)"Dollars";
    case 4:
      return (int)"Door";
    case 5:
      return (int)"EVE Hypo";
    case 6:
      return (int)"Pep Bar";
    case 7:
      return (int)"Pneuotube";
    case 8:
      return (int)"Short Wave Radio";
    case 9:
      return (int)"Storage Crate";
    case 11:
      return (int)"Vita-Chamber";
    case 16:
      return (int)"Wrench";
    case 19:
      return (int)"Coffee";
    case 22:
      return (int)"Cigarettes";
    case 23:
      return (int)"Audio Diary";
    }
  } else {
    if (value == 34) {
      return (int)"Armor Piercing(Pistol)";
    }
    if (value <= 34) {
      switch (value - 27) {
      case 0:
        return (int)"Potato Chips";
      case 1:
        if (player->shotgun->is_owned == 0) {
          amount = 1;
          return (int)"Shotgun";
        }
        return (int)"00 Buck";
      case 2:
        if (player->machine_gun->is_owned == 0) {
          amount = 1;
          return (int)"Machine Gun";
        }
      case 5:
        return (int)"Machine Gun Rounds";
      case 3:
        if (player->grenade_launcher->is_owned == 0) {
          amount = 1;
          return (int)"Grenade Launcher";
        }
        return (int)"Frag Grenades";
      case 4:
        if (player->pistol->is_owned == 0) {
          amount = 1;
          return (int)"Pistol";
        }
        return (int)"Pistol Rounds";
      case 6:
        return (int)"Pistol Rounds";
      }
    } else {
      if (value == 38) {
        return (int)"Exploding Buck";
      }
      if (value <= 38) {
        if (value == 35) {
          return (int)"Anti-personnel(Pistol)";
        }
        switch (value) {
        case 37:
          return (int)"Electric Buck";
        case 36:
          return (int)"00 Buck";
        }
      } else {
        if (value == 39) {
          return (int)"Auto Hack Tool";
        }
        if (value == 100) {
          return (int)"Smuggler's Rod ";
        }
        if (value == 150) {
          return (int)"Smuggler's Rod_2";
        }
      }
    }
  }
  return (int)empty_text2;
}

// Shows the search prompt when the player faces a body, and opens or closes the loot window.
int LootContainer_Update(LootContainer *container) {
  int is_facing;
  App *(*get_app)(...);
  LootTarget *target;
  unsigned char type;
  HelpText *prompt;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app;
  App *app2;
  App *app3;
  int splicer_kind;
  BrewHelpers *helpers3;
  BrewHelpers *helpers4;
  char *title;
  int has_loot;
  App *app4;
  int is_hacked;
  HackingGame *new_hacking;
  App *app5;
  App *app6;
  unsigned int i;
  EntitySlot *slot;
  Entity *entity;
  unsigned int j;
  EntitySlot *other_slot;
  LootTarget *owner;
  unsigned char other_id;
  unsigned char owner_id;

  if (container->looter == NULL) {
    container->looter = GetApp()->game->FindEntityByName("player");
  }
  is_facing = Player_IsFacingTarget((PlayerView3 *)container->looter, (Entity *)container->target);
  if (is_facing == 0) {
    return 0;
  }
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (container->has_items == 0 && container->has_loot == 0) {
    get_app()->game->level->unknown_2bc = 0;
  } else {
    get_app()->game->level->unknown_2bc = 1;
  }
  if (GetApp()->game->level->state != 19) {
    target = container->target;
    if (target != NULL) {
      type = target->type;
      if (type != 14) {
        if (type <= 14) {
          switch (type) {
          case 10:
            if (target->unknown_148 != 0) {
              break;
            }
            prompt = GetApp()->game->level->tutorial;
            title = "Steinman";
          show_prompt:;
            prompt->DrawPage((Prop *)title, (Prop *)"Search (0)", 3);
            break;
          case 2:
            if (target->unknown_23c != 0) {
              break;
            }
            helpers = (BrewHelpers *)GET_HELPER();
            if (target->unknown_270 == 1) {
              prompt = helpers->GetAppInstance()->game->level->tutorial;
              title = "Bouncer";
            } else {
              prompt = helpers->GetAppInstance()->game->level->tutorial;
              title = "  Rosie";
            }
            goto show_prompt;
          case 6:
            if (target->unknown_320 != 0) {
              break;
            }
            prompt = GetApp()->game->level->tutorial;
            title = "Turret";
            goto show_prompt;
          default:
          other_type:;
            if (type == 25) {
              break;
            }
            app3 = GetApp();
          take_loot:;
            prompt = app3->game->level->tutorial;
            title = "Take Loot";
            goto show_prompt;
          }
        } else {
          switch (type) {
          case 16:
            if (target->unknown_23c != 0) {
              break;
            }
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (target->is_lock_box != 0) {
              app = helpers2->GetAppInstance();
              prompt = app->game->level->tutorial;
              title = "Lock Box";
            } else {
              app2 = helpers2->GetAppInstance();
              prompt = app2->game->level->tutorial;
              title = "LeadHead Splicer";
            }
            goto show_prompt;
          case 15:
            if (target->unknown_23c != 0) {
              break;
            }
            if (target->is_lock_box != 0) {
              app = GetApp();
              prompt = app->game->level->tutorial;
              title = "Lock Box";
            } else {
              splicer_kind = target->splicer_kind;
              helpers3 = (BrewHelpers *)GET_HELPER();
              if (splicer_kind == 4) {
                prompt = helpers3->GetAppInstance()->game->level->tutorial;
                title = "Peach Wilkins";
              } else {
                prompt = helpers3->GetAppInstance()->game->level->tutorial;
                title = "Nitro Splicer";
              }
            }
            goto show_prompt;
          default:
            goto other_type;
          }
        }
      } else if (target->unknown_23c == 0) {
        if (target->unknown_80 == 0) {
          helpers4 = (BrewHelpers *)GET_HELPER();
          if (target->is_lock_box != 0) {
            app = helpers4->GetAppInstance();
            prompt = app->game->level->tutorial;
            title = "Lock Box";
          } else {
            prompt = helpers4->GetAppInstance()->game->level->tutorial;
            title = "Thuggish Splicer";
          }
        } else {
          app2 = GetApp();
          prompt = app2->game->level->tutorial;
          title = "LeadHead Splicer";
        }
        goto show_prompt;
      }
    } else {
      app3 = GetApp();
      goto take_loot;
    }
  }
  if (container->has_items == 0) {
    has_loot = container->has_loot;
    if (has_loot == 0) {
      goto done;
    }
  }
  if (container->is_open == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_0) != 0) {
      if (GetApp()->game->level->state == 19) {
        if (container->target->unknown_298 != 1) {
          return 1;
        }
        if (container->target->unknown_17c == 22) {
          is_hacked = container->target->unknown_290;
          if (is_hacked == 0) {
            if (GetApp()->game->level->hacking == NULL) {
              new_hacking = new HackingGame();
              GetApp()->game->level->hacking = new_hacking;
            }
            GetApp()->game->level->hacking->SetUpSprites();
            GetApp()->game->level->hacking->Start(container->target->unknown_28a, container->target->unknown_28c,
                                                  (Entity *)container->target, 0);
            GetApp()->game->level->ChangeState(6, 10);
            goto after_open;
          }
        }
        container->is_open = 1;
      after_open:;
        app5 = GetApp();
      } else {
        container->is_open = 1;
        app5 = GetApp();
      }
      app5->game->QueueKeyRelease(KEY_0);
    } else {
      if (container->is_open == 0) {
        goto done;
      }
      goto opened;
    }
  } else {
  opened:;
    app6 = GetApp();
    if (app6->game->input->IsKeyDown(KEY_0) == 0) {
      GetApp()->game->level->loot_window->Open(container);
    } else {
      if (GetApp()->game->level->loot_window->TakeAllItems((LootContainer2 *)container) == 0) {
        return 1;
      }
      if ((*(unsigned char *)&container->target->type == 14 || *(unsigned char *)&container->target->type == 15 ||
           *(unsigned char *)&container->target->type == 16) &&
          container->has_loot != 0) {
        for (i = 0; *(unsigned int *)&GetApp()->game->list.entities_2.count > i; i++) {
          slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
          entity = slot->entity;
          if (entity != NULL && (entity->type == 14 || entity->type == 15 || entity->type == 16)) {
            AT(AnyData *, entity, 616) = NULL;
          }
        }
      }
      if (*(unsigned char *)&container->target->type == 25 && container->has_loot != 0) {
        for (j = 0; *(unsigned int *)&GetApp()->game->list.entities_2.count > j; j++) {
          other_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[j];
          if (other_slot->entity != NULL && other_slot->entity->type == 25) {
            owner = container->target;
            other_id = *(signed char *)(unsigned char *)((int)other_slot->entity + 380);
            owner_id = *(signed char *)&owner->unknown_17c;
            if (other_id == owner_id) {
              AT(int, other_slot->entity, 372) = 0;
            }
          }
        }
      }
      if (GetApp()->game->level->state == 19 && container->target->unknown_284 != 0) {
        container->target->unknown_29c = 1;
      }
      container->is_open = 0;
      app5 = GetApp();
      app5->game->QueueKeyRelease(KEY_0);
    }
  }
done:;
  return 1;
}

LootPopup::LootPopup() {
  int name;
  int name_parts[3];
  App *app;
  App *app2;
  App *app3;
  App *app4;
  Sprite *item_icons;
  int icons_name;
  Sprite *item_frame;
  int frame_name;

  slot0_visible = 0;
  slot1_visible = 0;
  slot2_visible = 0;
  show_bar = 0;
  health_blink = 0;
  panel_x = 1;
  app = GetApp();
  panel_y = 1747 * app->game->engine->renderer->GetHeight() >> 16;
  app2 = GetApp();
  x = 22664 * app2->game->engine->renderer->GetWidth() >> 16;
  app3 = GetApp();
  y = 18350 * app3->game->engine->renderer->GetHeight() >> 16;
  app4 = GetApp();
  bar_x = (app4->game->engine->renderer->GetWidth() >> 1) - 50;
  bar_y = 50;
  item_icons = new Sprite(GetApp()->game->engine);
  panel_sprite = item_icons;
  name = 0;
  name_parts[1] = (int)"hack_vm_hp_loot.png";
  name_parts[2] = 0;
  *name_parts = (int)"hack_vm_hp_loot.png";
  ((String *)&name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  item_icons->LoadTexture((String *)&name, 1);
  icons_name = name;
  FREE(icons_name);
  panel_sprite->is_blended = 1;
  panel_sprite->blend_mode = 1;
  item_frame = new Sprite(GetApp()->game->engine);
  bar_sprite = item_frame;
  name_parts[1] = (int)"radio_msg_map_menu.png";
  name_parts[2] = 0;
  *name_parts = (int)"radio_msg_map_menu.png";
  ((String *)&name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  item_frame->LoadTexture((String *)&name, 1);
  frame_name = name;
  FREE(frame_name);
  bar_sprite->is_blended = 1;
  bar_sprite->blend_mode = 1;
}

void GeneMachine::LoadModel(char *unused_value) {
  Model *model;
  char *file_name;

  model = (Model *)(int *)new Model(GetApp()->game->engine);
  this->model = model;
  if (category == 1) {
    file_name = "plasmids.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (category == 2) {
    file_name = "physical_tonic.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (category == 3) {
    file_name = "combat_tonic.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (category == 4) {
    file_name = "engineering_tonic.m3d";
    Model_Load((ModelView *)model, file_name);
  }
  PropLoadGlowModel("plasmid_glow.m3d", 2);
  this->model->SetScale(0, 0, 0);
  this->model->SetRotation(0, 0, 0);
  position = (Vec3 *)(int)&((int *)this->model)[17];
}
