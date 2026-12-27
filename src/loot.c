// Searching bodies and containers.

#include "bioshock.h"

void LootWindow_DrawAdamCounter(LootWindow *window) {
  int image_name;
  char number_text[36];
  char digits[12];
  int number;
  char *number_pointer;
  int position_x;
  Position position;
  AdamSprite *sprite;
  AdamSprite *new_sprite;
  int image_chars;
  App *app;
  AdamSprite *shown;
  App *app2;
  unsigned short gain;
  AdamSprite *drawn_sprite;
  signed char is_done;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  BrewHelpers *helpers3;
  int y;
  int digit;
  int x;
  int number_chars;
  AdamSprite *old_sprite;

  if (GetApp()->game->level->show_countdown != 0) {
    LootWindow_DrawCountdown(window);
  }
  sprite = window->adam_sprite;
  shown = NULL;
  if (sprite == NULL) {
    sprite = window->show_adam;
    if (sprite != NULL) {
      new_sprite = (AdamSprite *)Sprite_Create(NULL, GetApp()->game->engine);
      window->adam_sprite = new_sprite;
      String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
      VCALL(new_sprite, QUAD_LOAD_TEXTURE)(new_sprite, &image_name, 1);
      image_chars = image_name;
      FREE(image_chars);
      Sprite_SetSize((Quad *)window->adam_sprite, 0, 0, 0x470000, 0x1b0000);
      Sprite_SetTextureRect((Quad *)window->adam_sprite, 0x3a0000, 0, 0x810000, 0x1b0000);
      app = GetApp();
      shown = (AdamSprite *)((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) >> 1) * 0x10000);
      app2 = GetApp();
      Sprite_SetPosition((Quad *)window->adam_sprite,
                         (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) - 10 -
                          (window->adam_sprite->width >> 16)) *
                             0x10000,
                         (int)shown);
      window->adam_sprite->unknown_b8 = 1;
      sprite = window->adam_sprite;
      sprite->unknown_bc = 1;
      window->adam_count = 0;
    }
  }
  if (window->show_adam != NULL) {
    window->adam_count = (signed char)(window->adam_count + 10);
    gain = GetApp()->game->level->player->adam;
    shown = (AdamSprite *)window->adam_count;
    sprite = (AdamSprite *)(short)(gain - *(unsigned short *)&GetApp()->game->level->player->previous_adam);
    if ((int)shown >= (int)sprite) {
      shown = sprite;
    }
  }
  is_done = window->adam_count <= 0;
  if (window->adam_count != 0) {
    is_done = (int)sprite + ((int)((int)sprite + ((unsigned int)sprite >> 31)) >> 1) <= window->adam_count;
  }
  drawn_sprite = window->adam_sprite;
  if (!is_done) {
    Sprite_Render((Quad *)drawn_sprite, 0);
    helpers = GET_HELPER();
    if (GetApp()->game->level->player->previous_adam + (int)shown < 10) {
      SPRINTF(number_text, "000%d", helpers->GetAppInstance()->game->level->player->previous_adam + (int)shown);
    } else {
      helpers2 = GET_HELPER();
      if (helpers->GetAppInstance()->game->level->player->previous_adam + (int)shown < 100) {
        SPRINTF(number_text, "00%d", helpers2->GetAppInstance()->game->level->player->previous_adam + (int)shown);
      } else {
        helpers3 = GET_HELPER();
        if (helpers2->GetAppInstance()->game->level->player->previous_adam + (int)shown < 1000) {
          SPRINTF(number_text, "0%d", helpers3->GetAppInstance()->game->level->player->previous_adam + (int)shown);
        } else {
          SPRINTF(number_text, "%d", helpers3->GetAppInstance()->game->level->player->previous_adam + (int)shown);
        }
      }
    }
    number_pointer = number_text;
    String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
    STRCPY(digits, String_GetText((String *)&number));
    digit = 0;
    do {
      Sprite_GetPosition(&position, window->adam_sprite);
      y = position.y;
      Sprite_GetPosition((Position *)&position_x, window->adam_sprite);
      x = (position_x >> 16) + digit * 12 + 19;
      TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[digit], x, (y >> 16) + 10, 17, NULL);
      digit = (short)(digit + 1);
    } while (digit < 4);
    number_chars = number;
    FREE(number_chars);
  } else {
    if (drawn_sprite != NULL) {
      old_sprite = drawn_sprite;
      VCALL(old_sprite, QUAD_DESTROY)(old_sprite, 1);
      window->adam_sprite = NULL;
    }
    window->show_adam = NULL;
    window->adam_count = 0;
  }
}

void LootWindow_DrawCountdown(LootWindow *window) {
  int image_name;
  char number_text[36];
  char digits[12];
  int number;
  char *number_pointer;
  int position_x;
  Position position;
  LevelView *new_icon;
  LevelView *icon;
  int image_chars;
  App *app;
  int screen_height;
  App *app2;
  BrewHelpers *helpers;
  int y;
  int digit;
  int x;
  int number_chars;

  if (GetApp()->game->level->countdown_icon == 0) {
    new_icon = (LevelView *)Sprite_Create(NULL, GetApp()->game->engine);
    GetApp()->game->level->countdown_icon = (int)new_icon;
    icon = (LevelView *)GetApp()->game->level->countdown_icon;
    String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
    VCALL(icon, QUAD_LOAD_TEXTURE)(icon, &image_name, 1);
    image_chars = image_name;
    FREE(image_chars);
    Sprite_SetSize((Quad *)GetApp()->game->level->countdown_icon, 0, 0, 0x400000, 0x130000);
    Sprite_SetTextureRect((Quad *)GetApp()->game->level->countdown_icon, 0x7f0000, 0, 0xbf0000, 0x130000);
    app = GetApp();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    Sprite_SetPosition((Quad *)GetApp()->game->level->countdown_icon, 0x140000, (screen_height >> 1) - 25 << 16);
    AT(int, GetApp()->game->level->countdown_icon, 184) = 1;
    AT(unsigned char, GetApp()->game->level->countdown_icon, 188) = 1;
  }
  app2 = GetApp();
  helpers = GET_HELPER();
  if (app2->game->level->countdown_seconds < 10) {
    helpers->sprintf(number_text, "0%d", app2->game->level->countdown_seconds);
  } else {
    helpers->sprintf(number_text, "%d", app2->game->level->countdown_seconds);
  }
  number_pointer = number_text;
  String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
  STRCPY(digits, String_GetText((String *)&number));
  Sprite_Render((Quad *)GetApp()->game->level->countdown_icon, 0);
  digit = 0;
  do {
    Sprite_GetPosition(&position, (AdamSprite *)GetApp()->game->level->countdown_icon);
    y = position.y;
    Sprite_GetPosition((Position *)&position_x, (AdamSprite *)GetApp()->game->level->countdown_icon);
    x = (position_x >> 16) + digit * 12 + 24;
    TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[digit], x, (y >> 16) + 6, 16, NULL);
    digit = (short)(digit + 1);
  } while (digit < 2);
  number_chars = number;
  FREE(number_chars);
}

void LootWindow_DrawDollarCounter(LootWindow *window) {
  int image_name;
  char number_text[36];
  char digits[12];
  int number;
  char *number_pointer;
  int position_x;
  Position position;
  DollarSprite *new_sprite;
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

  shown = 0;
  if (window->dollar_sprite == NULL) {
    if (window->show_dollars != 0) {
      new_sprite = (DollarSprite *)Sprite_Create(NULL, GetApp()->game->engine);
      window->dollar_sprite = new_sprite;
      String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
      VCALL(new_sprite, QUAD_LOAD_TEXTURE)(new_sprite, &image_name, 1);
      image_chars = image_name;
      FREE(image_chars);
      Sprite_SetSize((Quad *)window->dollar_sprite, 0, 0, 0x380000, 0x220000);
      Sprite_SetTextureRect((Quad *)window->dollar_sprite, 0, 0, 0x380000, 0x220000);
      app = GetApp();
      shown = ((VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) >> 1) -
               (window->dollar_sprite->height >> 16)) *
              0x10000;
      app2 = GetApp();
      Sprite_SetPosition((Quad *)window->dollar_sprite,
                         (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) - 10 -
                          (window->dollar_sprite->width >> 16)) *
                             0x10000,
                         shown);
      window->dollar_sprite->unknown_b8 = 1;
      window->dollar_sprite->unknown_bc = 1;
      window->dollar_count = 0;
    }
  }
  gain = 0;
  if (window->show_dollars != 0) {
    dollars = GetApp()->game->level->player->dollars;
    gain = (short)(dollars - *(unsigned short *)&GetApp()->game->level->player->wallet);
    if (gain <= 5) {
      next_count = window->dollar_count + 1;
    } else {
      count = *(signed char *)&window->dollar_count;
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
    window->dollar_count = (signed char)next_count;
  }
  is_done = window->dollar_count >= 0;
  if (window->dollar_count != 0) {
    is_done = window->dollar_count >= gain + 30;
  }
  if (!is_done) {
    app3 = GetApp();
    screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
    sprite_height = window->dollar_sprite->height;
    app4 = GetApp();
    Sprite_SetPosition((Quad *)window->dollar_sprite,
                       (VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) - 10 -
                        (window->dollar_sprite->width >> 16)) *
                           0x10000,
                       ((screen_height >> 1) - (sprite_height >> 16)) * 0x10000);
    Sprite_Render((Quad *)window->dollar_sprite, 0);
    helpers = GET_HELPER();
    if (GetApp()->game->level->player->wallet + shown < 10) {
      SPRINTF(number_text, "000%d", helpers->GetAppInstance()->game->level->player->wallet + shown);
    } else {
      helpers2 = GET_HELPER();
      if (helpers->GetAppInstance()->game->level->player->wallet + shown < 100) {
        SPRINTF(number_text, "00%d", helpers2->GetAppInstance()->game->level->player->wallet + shown);
      } else {
        helpers3 = GET_HELPER();
        if (helpers2->GetAppInstance()->game->level->player->wallet + shown < 1000) {
          SPRINTF(number_text, "0%d", helpers3->GetAppInstance()->game->level->player->wallet + shown);
        } else {
          SPRINTF(number_text, "%d", helpers3->GetAppInstance()->game->level->player->wallet + shown);
        }
      }
    }
    number_pointer = number_text;
    String_CreateFromTextRef((String *)&number, (ImageSource *)&number_pointer, NULL);
    STRCPY(digits, String_GetText((String *)&number));
    digit = 0;
    do {
      Sprite_GetPosition(&position, (AdamSprite *)window->dollar_sprite);
      y = position.y;
      Sprite_GetPosition((Position *)&position_x, (AdamSprite *)window->dollar_sprite);
      x = (position_x >> 16) + digit * 12 + 6;
      TextDrawer_DrawTextShadowed(GetApp()->game->text, digits[digit], x, (y >> 16) + 14, 17, NULL);
      digit = (digit + 1) & 255;
    } while (digit < 4);
    number_chars = number;
    FREE(number_chars);
  } else {
    window->show_dollars = 0;
    window->dollar_count = 0;
    if (window->dollar_sprite == NULL) {
      return;
    }
    VCALL(window->dollar_sprite, QUAD_DESTROY)(window->dollar_sprite, 1);
    window->dollar_sprite = NULL;
  }
}

void LootWindow_DrawItems(LootWindow *window, LootContainer *container) {
  Quad *first_icon;
  Quad *second_icon;
  Quad *third_icon;

  if (window->items_frames_left != 0) {
    Sprite_SetSize(window->panel_sprite, 0, 0, 0x620000, 0x4d0000);
    Sprite_SetTextureRect(window->panel_sprite, 0x670000, 0xb20000, 0xc90000, 0xff0000);
    Sprite_SetPosition(window->panel_sprite, (window->x + 22) << 16, window->y * 0x10000);
    Sprite_Render(window->panel_sprite, 0);
    TextDrawer_DrawText(GetApp()->game->text, "Loot (0) ", window->x + 22, window->y - 15, 16, 0);
    if (container->slot0_taken != 1) {
      first_icon = LootWindow_GetItemIcon(window, 0);
      if (first_icon != NULL) {
        Sprite_SetPosition(first_icon, (window->x + 25) << 16, (window->y + 3) << 16);
        Sprite_Render(first_icon, 0);
        TextDrawer_DrawText(GetApp()->game->text, window->slot0_name, window->x + 53, window->y + 10, 2, 0);
      }
    }
    if (container->slot1_taken != 1) {
      second_icon = LootWindow_GetItemIcon(window, 1);
      if (second_icon != NULL) {
        Sprite_SetPosition(second_icon, (window->x + 39) << 16, (window->y + 27) << 16);
        Sprite_Render(second_icon, 0);
        TextDrawer_DrawText(GetApp()->game->text, window->slot1_name, window->x + 69, window->y + 34, 2, 0);
      }
    }
    if (container->slot2_taken != 1) {
      third_icon = LootWindow_GetItemIcon(window, 2);
      if (third_icon != NULL) {
        Sprite_SetPosition(third_icon, (window->x + 25) << 16, (window->y + 51) << 16);
        Sprite_Render(third_icon, 0);
        TextDrawer_DrawText(GetApp()->game->text, window->slot2_name, window->x + 57, window->y + 57, 2, 0);
      }
    }
  }
}

// Draws the health and EVE bars and the counts of kits and hypos.
int LootWindow_DrawStatusPanel(LootWindow *window) {
  int kit_text;
  int hypo_text;
  int one_text;
  BrewHelpers *helpers;
  int eve_scaled;
  int max_eve;
  int eve_width;
  BrewHelpers *helpers2;
  int health_width;
  App *(*get_app)();
  App *(*get_app_normal)();
  int blink;
  short first_aid_kits;
  short eve_hypos;
  TextDrawer *kit_font;
  int kit_y;
  int kit_x;
  TextDrawer *hypo_font;
  int hypo_y;
  int hypo_x;

  Hud_DrawMessages(GetApp()->game->level->hud);
  if (GetApp()->game->level->messages->unknown_9f4 != 0) {
    PickupMessages_Draw(GetApp()->game->level->messages);
  }
  Game_FindEntityByName(GetApp()->game, "player");
  window->panel_sprite->is_blended = 1;
  window->panel_sprite->blend_mode = 1;
  Sprite_SetSize(window->panel_sprite, 0, 0, 0x460000, 0x270000);
  Sprite_SetTextureRect(window->panel_sprite, 0, 0xc70000, 0x460000, 0xee0000);
  Sprite_SetPosition(window->panel_sprite, window->panel_x * 0x10000, window->panel_y * 0x10000);
  Sprite_Render(window->panel_sprite, 0);
  if (GetApp()->game->level->has_health_upgrade != 0) {
    Sprite_SetSize(window->panel_sprite, 0, 0, 0x1d0000, 0xa0000);
    Sprite_SetTextureRect(window->panel_sprite, 0x490000, 0xce0000, 0x660000, 0xd80000);
    Sprite_SetPosition(window->panel_sprite, (window->panel_x + 59) << 16, (window->panel_y + 7) << 16);
    Sprite_Render(window->panel_sprite, 0);
  }
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    Sprite_SetSize(window->panel_sprite, 0, 0, 0x160000, 0xa0000);
    Sprite_SetTextureRect(window->panel_sprite, 0x490000, 0xdd0000, 0x5f0000, 0xe70000);
    Sprite_SetPosition(window->panel_sprite, (window->panel_x + 58) << 16, (window->panel_y + 22) << 16);
    Sprite_Render(window->panel_sprite, 0);
  }
  helpers = GET_HELPER();
  if (GetApp()->game->level->has_eve_upgrade != 0) {
    eve_scaled = 51 * helpers->GetAppInstance()->game->level->player->eve;
    max_eve = GetApp()->game->level->values->max_eve_upgraded;
  } else {
    eve_scaled = helpers->GetAppInstance()->game->level->player->eve * 33;
    max_eve = GetApp()->game->level->values->max_eve;
  }
  eve_width = (short)(eve_scaled / max_eve);
  if (eve_width < 0) {
    eve_width = 0;
  }
  Sprite_SetSize(window->panel_sprite, 0, 0, eve_width * 0x10000, 0x60000);
  Sprite_SetTextureRect(window->panel_sprite, 0x20000, 0xf60000, 0x230000, 0xfc0000);
  Sprite_SetPosition(window->panel_sprite, (window->panel_x + 26) << 16, (window->panel_y + 24) << 16);
  Sprite_Render(window->panel_sprite, 0);
  helpers2 = GET_HELPER();
  if (GetApp()->game->level->has_health_upgrade != 0) {
    health_width = (short)(51 * helpers2->GetAppInstance()->game->level->player->health / 150);
    get_app = GET_HELPER()->GetAppInstance;
    if (health_width == 0) {
      health_width = 1;
    }
    if (get_app()->game->level->player->health <= 21) {
      if (window->health_blink == 0) {
      blink_on:;
        blink = 1;
      } else {
      blink_off:;
        blink = 0;
      }
      window->health_blink = blink;
    } else {
      window->health_blink = 0;
    }
  } else {
    health_width = (short)(helpers2->GetAppInstance()->game->level->player->health * 33 / 100);
    get_app_normal = GET_HELPER()->GetAppInstance;
    if (health_width == 0) {
      health_width = 1;
    }
    if (get_app_normal()->game->level->player->health <= 21) {
      if (window->health_blink == 0) {
        goto blink_on;
      }
      goto blink_off;
    }
    window->health_blink = 0;
  }
  if (health_width < 0) {
    health_width = 0;
  }
  Sprite_SetSize(window->panel_sprite, 0, 0, health_width * 0x10000, 0x60000);
  Sprite_SetTextureRect(window->panel_sprite, 0x20000, 0xef0000, 0x230000, 0xf50000);
  Sprite_SetPosition(window->panel_sprite, (window->panel_x + 34) << 16, (window->panel_y + 9) << 16);
  if (window->health_blink == 0) {
    Sprite_Render(window->panel_sprite, 0);
  }
  SPRINTF(&one_text, "%d", 1);
  first_aid_kits = GetApp()->game->level->player->medkit_count;
  eve_hypos = GetApp()->game->level->player->eve_hypo_count;
  SPRINTF(&kit_text, "%d", first_aid_kits);
  SPRINTF(&hypo_text, "%d", eve_hypos);
  if (STRCMP(&kit_text, &one_text) == 0) {
    kit_font = GetApp()->game->text;
    kit_y = window->panel_y + 7;
    kit_x = window->panel_x + 18;
    TextDrawer_DrawText(kit_font, (char *)&kit_text, kit_x, kit_y, 10, 0);
  } else if (first_aid_kits != 0) {
    kit_font = GetApp()->game->text;
    kit_y = window->panel_y + 7;
    kit_x = window->panel_x + 17;
    TextDrawer_DrawText(kit_font, (char *)&kit_text, kit_x, kit_y, 10, 0);
  }
  if (STRCMP(&hypo_text, &one_text) == 0) {
    hypo_font = GetApp()->game->text;
    hypo_y = window->panel_y + 22;
    hypo_x = window->panel_x + 10;
    TextDrawer_DrawText(hypo_font, (char *)&hypo_text, hypo_x, hypo_y, 10, 0);
  } else if (eve_hypos != 0) {
    hypo_font = GetApp()->game->text;
    hypo_y = window->panel_y + 22;
    hypo_x = window->panel_x + 9;
    TextDrawer_DrawText(hypo_font, (char *)&hypo_text, hypo_x, hypo_y, 10, 0);
  }
  if (window->items_frames_left <= 0) {
    window->items_frames_left = 0;
  } else {
    window->items_frames_left--;
  }
  if (window->show_bar != 0) {
    Sprite_SetSize(window->bar_sprite, 0, 0, 0x590000, 0xa0000);
    Sprite_SetTextureRect(window->bar_sprite, 0x350000, 0xc10000, 0x8e0000, 0xcb0000);
    Sprite_SetPosition(window->bar_sprite, window->bar_x * 0x10000, window->bar_y * 0x10000);
    Sprite_Render(window->bar_sprite, 0);
    Sprite_SetSize(window->bar_sprite, 0, 0, window->bar_width * 0x10000, 0x60000);
    Sprite_SetTextureRect(window->bar_sprite, 0x3a0000, 0xcc0000, 0x880000, 0xd20000);
    Sprite_SetPosition(window->bar_sprite, (window->bar_x + 5) << 16, (window->bar_y + 2) << 16);
    Sprite_Render(window->bar_sprite, 0);
  }
  return 1;
}

Quad *LootWindow_GetItemIcon(LootWindow *window, int slot) {
  LootContainer *item;
  unsigned short item_type;
  BrewHelpers *helpers;
  App *app;
  LevelView *level;
  App *app2;
  App *app3;
  App *app4;
  int icon_id;

  item = (LootContainer *)((int)window->container + slot * 8);
  if (item->item_type <= 1) {
    return NULL;
  }
  item_type = item->item_type;
  helpers = GET_HELPER();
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
  return Level_GetIconSprite((LevelIcons *)level, icon_id, 23);
}

char *LootWindow_GetItemName(LootWindow *window, LootContainer2 *container) {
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

int LootWindow_Open(LootWindow *window, LootContainer *container) {
  int amount_text;
  unsigned int index;
  LootContainer *empty_item;
  int row;
  LootContainer *item;
  unsigned short item_type;
  int row_offset;
  BrewHelpers *helpers;

  window->container = container;
  if (container->has_items == 0) {
    window->slot0_visible = 1;
    window->slot1_visible = 1;
    window->slot2_visible = 1;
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
  window->items_frames_left = 3;
  GetApp();
  row = 0;
  do {
    item = (LootContainer *)((int)container + row * 8);
    if (item->item_type > 1) {
      item_type = item->item_type;
      if (item_type == 4) {
        switch (item->item_kind) {
        default:
          STRCPY((int)window + 25 * row * 4 + 68, "Unknown");
          break;
        case 10:
          STRCPY((int)window + 25 * row * 4 + 68, "Emergency Access Key");
          break;
        case 1:
          STRCPY((int)window + 25 * row * 4 + 68, "First Aid Kit");
          break;
        case 2:
          STRCPY((int)window + 25 * row * 4 + 68, "EVE Hypo");
          break;
        case 3:
          STRCPY((int)window + 25 * row * 4 + 68, "Adam");
          break;
        case 4:
          STRCPY((int)window + 25 * row * 4 + 68, "Potato Chips");
          break;
        case 5:
          STRCPY((int)window + 25 * row * 4 + 68, "Coffee");
          break;
        case 6:
          STRCPY((int)window + 25 * row * 4 + 68, "Pep Bar");
          break;
        case 7:
          STRCPY((int)window + 25 * row * 4 + 68, "Creme Filled Cake");
          break;
        case 8:
          STRCPY((int)window + 25 * row * 4 + 68, "Vodka");
          break;
        case 9:
          STRCPY((int)window + 25 * row * 4 + 68, "Dollars");
          break;
        case 11:
          STRCPY((int)window + 25 * row * 4 + 68, "Photograph");
        case 0:
          break;
        }
      } else if (item_type == 3) {
        switch (item->item_kind) {
        default:
          STRCPY((int)window + 25 * row * 4 + 68, "Unknown");
          break;
        case 1:
          STRCPY((int)window + 25 * row * 4 + 68, "Pistol Rounds");
          break;
        case 2:
          STRCPY((int)window + 25 * row * 4 + 68, "Armor Piercing (Pistol)");
          break;
        case 3:
          STRCPY((int)window + 25 * row * 4 + 68, "00 Buck");
          break;
        case 4:
        case 16:
          STRCPY((int)window + 25 * row * 4 + 68, "Electric Buck");
          break;
        case 5:
          STRCPY((int)window + 25 * row * 4 + 68, "Machine Gun Rounds");
          break;
        case 6:
          STRCPY((int)window + 25 * row * 4 + 68, "Armor Piercing (MG)");
          break;
        case 7:
          STRCPY((int)window + 25 * row * 4 + 68, "Frag Grenade");
          break;
        case 8:
          STRCPY((int)window + 25 * row * 4 + 68, "Anti-personnel (MG)");
          break;
        case 9:
          STRCPY((int)window + 25 * row * 4 + 68, "Wrench");
          break;
        case 10:
          STRCPY((int)window + 25 * row * 4 + 68, "Pistol");
          break;
        case 11:
          STRCPY((int)window + 25 * row * 4 + 68, "Shot Gun");
          break;
        case 12:
          STRCPY((int)window + 25 * row * 4 + 68, "Machine Gun");
          break;
        case 13:
          STRCPY((int)window + 25 * row * 4 + 68, "Grenade Launcher");
          break;
        case 14:
          STRCPY((int)window + 25 * row * 4 + 68, "Armor Piercing (Pistol)");
          break;
        case 15:
          STRCPY((int)window + 25 * row * 4 + 68, "Anti-personnel (Pistol)");
          break;
        case 17:
          STRCPY((int)window + 25 * row * 4 + 68, "Exploding Buck");
          break;
        case 18:
          STRCPY((int)window + 25 * row * 4 + 68, "Armor Piercing (MG)");
        case 0:
          break;
        }
      } else if (item_type == 2) {
        SPRINTF(&amount_text, "%d", item->amount);
        row_offset = (int)window + 25 * row * 4;
        STRCPY(row_offset + 68, &amount_text);
        helpers = GET_HELPER();
        if (*(unsigned short *)&item->amount == 1) {
          helpers->strcat(row_offset + 68, " Dollar");
        } else {
          helpers->strcat(row_offset + 68, " Dollars");
        }
      }
    }
    row = (short)(row + 1);
  } while (row < 3);
  LootWindow_DrawItems(window, container);
  return 1;
}

void LootWindow_SetProgressBar(LootWindow *window, int value, int max_value) {
  int width;
  int hidden;

  width = 78 * value / max_value;
  *(short *)&window->bar_width = width;
  hidden = 0;
  if ((short)width < 0) {
    *(short *)&window->bar_width = 0;
  }
  Quad_SetScale(window->bar_sprite, 0x10000, 16384, 0x10000);
  if (window->bar_width != 0) {
    window->show_bar = 1;
  } else {
    window->show_bar = hidden;
  }
}

int LootWindow_TakeAllItems(LootWindow *window, LootContainer2 *container) {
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
      if (LootWindow_TakeNextItem(window, container) == 0) {
        container->slot0_taken = 0;
      } else {
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 2);
        container->slot0_taken = 1;
      }
      container->next_slot = *(unsigned short *)&container->next_slot + 1;
    }
  }
  if (*(unsigned short *)&container->next_slot == 1) {
    if (container->slot1_taken == 1) {
      second_next = 2;
    } else {
      if (LootWindow_TakeNextItem(window, container) == 0) {
        container->slot1_taken = 0;
      } else {
        app2 = GetApp();
        VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 2);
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
      if (LootWindow_TakeNextItem(window, container) == 0) {
        container->slot2_taken = 0;
      } else {
        app3 = GetApp();
        VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 2);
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
          prop_id = *(signed char *)&container->target->unknown_17c;
          if (prop_id == 99) {
            Loot_Collect((Loot *)container->target, 1);
          }
        }
        if (GetApp()->game->level_number == 0) {
          if (STRCMP(VCALL(container->target, ENTITY_GET_NAME)(container->target), "Splicer_Bread_1") == 0) {
            TutorialBox_Show(GetApp()->game->level->tutorial, 50, 26);
          }
          if (STRCMP(VCALL(container->target, ENTITY_GET_NAME)(container->target), "Prop_trash_can_2") == 0) {
            TutorialBox_Show(GetApp()->game->level->tutorial, 50, 7);
          }
        }
      }
    }
  }
  container->next_slot = 0;
  return 1;
}

// Takes the next item out of a searched body or box, respecting how much the player can carry.
int LootWindow_TakeNextItem(LootWindow *window, LootContainer2 *container) {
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
  TutorialBox *hints;
  PickupMessages *messages;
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
  helpers = GET_HELPER();
  if (item_type == 4) {
    switch (AT(short, slot, 16)) {
    default:
      return 0;
    case 1:
      if (Inventory_AddFirstAidKit((Inventory *)&helpers->GetAppInstance()->game->level->player->inventory) == 0) {
        hint_id = 14;
        hints = GetApp()->game->level->tutorial;
        TutorialBox_Show(hints, 15, hint_id);
        return 0;
      }
      kit_name = LootWindow_GetItemName(window, container);
      app = GetApp();
    next_step:;
      messages = app->game->level->messages;
      shown_amount = 1;
      PickupMessages_Add(messages, kit_name, shown_amount);
      break;
    case 2:
      if (Inventory_AddEveHypo((Inventory *)&helpers->GetAppInstance()->game->level->player->inventory) == 0) {
        hint_id = 18;
        hints = GetApp()->game->level->tutorial;
        TutorialBox_Show(hints, 15, hint_id);
        return 0;
      }
      kit_name = LootWindow_GetItemName(window, container);
      app = GetApp();
      goto next_step;
    case 3:
      if (Inventory_AddAdam((Inventory *)&helpers->GetAppInstance()->game->level->player->inventory, 30) == 0) {
        return 0;
      }
      SendEntityEvent(GetApp()->game->dispatcher, NULL, (Entity *)window->machine_gun_owner, 0, 53, NULL);
      kit_name = LootWindow_GetItemName(window, container);
      shown_amount = 30;
      messages = GetApp()->game->level->messages;
      PickupMessages_Add(messages, kit_name, shown_amount);
      break;
    case 4:
      helpers4 = GET_HELPER();
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
        tonic_health = helpers4->GetAppInstance()->game->level->player->health;
        if (tonic_health >= GetApp()->game->level->values->max_health_upgraded) {
        next_step_2:;
          app2 = GetApp();
        next_step_3:;
          hints = app2->game->level->tutorial;
          hint_id = 19;
          TutorialBox_Show(hints, 15, hint_id);
          return 0;
        }
      } else {
        tonic_health_2 = helpers4->GetAppInstance()->game->level->player->health;
        if (tonic_health_2 >= GetApp()->game->level->values->max_health) {
          goto next_step_2;
        }
      }
      TutorialBox_Show(GetApp()->game->level->tutorial, 30, 7);
      tonic_byte_amount = *(signed char *)&GetApp()->game->level->values->large_hypo_amount;
      Player_ChangeHealth((PlayerView4 *)&GetApp()->game->level->player->inventory, tonic_byte_amount, 0);
      kit_name = LootWindow_GetItemName(window, container);
      app = GetApp();
      goto next_step;
    case 5:
      helpers3 = GET_HELPER();
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
        snack_health = helpers3->GetAppInstance()->game->level->player->health;
        if (snack_health >= GetApp()->game->level->values->max_health_upgraded) {
        next_step_4:;
          app2 = GetApp();
          goto next_step_3;
        }
      } else {
        snack_health_2 = helpers3->GetAppInstance()->game->level->player->health;
        if (snack_health_2 >= GetApp()->game->level->values->max_health) {
          goto next_step_4;
        }
      }
      TutorialBox_Show(GetApp()->game->level->tutorial, 30, 9);
      snack_byte_amount = *(signed char *)&GetApp()->game->level->values->small_hypo_amount;
      Player_ChangeHealth((PlayerView4 *)&GetApp()->game->level->player->inventory, snack_byte_amount, 0);
      kit_name = LootWindow_GetItemName(window, container);
      app = GetApp();
      goto next_step;
    case 6:
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0 ||
          GetApp()->game->level->has_eve_upgrade != 0) {
        meal_health_2 = GetApp()->game->level->player->health;
        if (meal_health_2 >= GetApp()->game->level->values->max_health_upgraded) {
          if (GetApp()->game->level->has_eve_upgrade != 0) {
            meal_eve_2 = GetApp()->game->level->player->eve;
            if (meal_eve_2 < GetApp()->game->level->values->max_eve_upgraded) {
              goto next_step_6;
            }
          }
          meal_eve_3 = GetApp()->game->level->player->eve;
          if (meal_eve_3 >= GetApp()->game->level->values->max_eve) {
          next_step_5:;
            app2 = GetApp();
            goto next_step_3;
          }
        }
      } else {
        meal_health = GetApp()->game->level->player->health;
        if (meal_health >= GetApp()->game->level->values->max_health) {
          meal_eve = GetApp()->game->level->player->eve;
          if (meal_eve >= GetApp()->game->level->values->max_eve) {
            goto next_step_5;
          }
        }
      }
    next_step_6:;
      meal_byte_amount = *(signed char *)&GetApp()->game->level->values->meal_health_amount;
      Player_ChangeHealth((PlayerView4 *)&GetApp()->game->level->player->inventory, meal_byte_amount, 0);
      meal_byte_amount_2 = *(signed char *)&GetApp()->game->level->values->meal_eve_amount;
      Player_AddEve((PlayerView5 *)&GetApp()->game->level->player->inventory, meal_byte_amount_2);
      meal_name = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, meal_name, 1);
      TutorialBox_Show(GetApp()->game->level->tutorial, 30, 8);
      break;
    case 7:
      helpers2 = GET_HELPER();
      if (helpers->GetAppInstance()->game->level->has_health_upgrade != 0) {
        drink_health = helpers2->GetAppInstance()->game->level->player->health;
        if (drink_health >= GetApp()->game->level->values->max_health_upgraded) {
        next_step_7:;
          app2 = GetApp();
          goto next_step_3;
        }
      } else {
        drink_health_2 = helpers2->GetAppInstance()->game->level->player->health;
        if (drink_health_2 >= GetApp()->game->level->values->max_health) {
          goto next_step_7;
        }
      }
      TutorialBox_Show(GetApp()->game->level->tutorial, 30, 11);
      drink_byte_amount = *(signed char *)&GetApp()->game->level->values->drink_health_amount;
      Player_ChangeHealth((PlayerView4 *)&GetApp()->game->level->player->inventory, drink_byte_amount, 0);
      kit_name = LootWindow_GetItemName(window, container);
      app = GetApp();
      goto next_step;
    case 8:
      Player_ChangeHealth((PlayerView4 *)&helpers->GetAppInstance()->game->level->player->inventory, 5, 0);
      Player_AddEve((PlayerView5 *)&GetApp()->game->level->player->inventory, -5);
      kit_name = LootWindow_GetItemName(window, container);
      app = GetApp();
      goto next_step;
    case 10:
      helpers->GetAppInstance()->game->level->unknown_154 = 1;
      key_name = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, key_name, 1);
      trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_19");
      if (trigger == NULL) {
        break;
      }
      SendEntityEvent(GetApp()->game->dispatcher, container->target, trigger, 0, 38, NULL);
      break;
    case 11:
      step_pointer = &helpers->GetAppInstance()->game->level->difficulty_step;
      *(signed char *)&*step_pointer = *step_pointer + 1;
      PauseMenu_CreateSisterSprite(GetApp()->game->level->pause_menu);
      GetApp()->game->level->unknown_2d4 = 50;
      Game_SetPauseOverride(GetApp()->game);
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
      pistol_reserve = helpers->GetAppInstance()->game->level->player->pistol_ammo;
      pistol_total = pistol_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->clip;
      if (GetApp()->game->level->values->pistol_ammo_max <= (short)pistol_total) {
        app6 = GetApp();
      next_step_8:;
        hints = app6->game->level->tutorial;
        hint_id = 20;
        TutorialBox_Show(hints, 15, hint_id);
        return 0;
      }
      helpers19 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app17 = helpers19->GetAppInstance();
        app17->game->level->player->pistol_ammo = *(unsigned short *)&app17->game->level->player->pistol_ammo +
                                                  *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        pistol_reserve_pointer = (unsigned short *)&helpers19->GetAppInstance()->game->level->player->pistol_ammo;
        *(short *)&*pistol_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *pistol_reserve_pointer;
      }
      pistol_reserve_2 = GetApp()->game->level->player->pistol_ammo;
      pistol_loaded = GetApp()->game->level->player->pistol->clip;
      if (pistol_reserve_2 + pistol_loaded > GetApp()->game->level->values->pistol_ammo_max) {
        pistol_accepted = GetApp()->game->level->values->pistol_ammo_max - (short)pistol_total;
        pistol_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, pistol_name, (short)pistol_accepted);
        pistol_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
        pistol_loaded_2 = GetApp()->game->level->player->pistol->clip;
        GetApp()->game->level->player->pistol_ammo = pistol_byte_amount - pistol_loaded_2;
        pistol_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *pistol_slot_amount = *(unsigned short *)&*pistol_slot_amount - (short)pistol_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      pistol_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      pistol_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, pistol_name_2, pistol_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 2:
      machine_gun_reserve_first = helpers->GetAppInstance()->game->level->player->machine_gun_antipersonnel_rounds;
      pistol_type_2_total =
          machine_gun_reserve_first + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_3 <= (short)pistol_type_2_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers18 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app16 = helpers18->GetAppInstance();
        app16->game->level->player->machine_gun_antipersonnel_rounds =
            *(unsigned short *)&app16->game->level->player->machine_gun_antipersonnel_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        pistol_type_2_reserve_pointer =
            (unsigned short *)&helpers18->GetAppInstance()->game->level->player->machine_gun_antipersonnel_rounds;
        *(short *)&*pistol_type_2_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *pistol_type_2_reserve_pointer;
      }
      pistol_type_2_reserve = GetApp()->game->level->player->machine_gun_antipersonnel_rounds;
      pistol_type_2_loaded = GetApp()->game->level->player->machine_gun->third_clip;
      if (pistol_type_2_reserve + pistol_type_2_loaded > GetApp()->game->level->values->max_machine_gun_ammo_3) {
        pistol_type_2_accepted = GetApp()->game->level->values->max_machine_gun_ammo_3 - (short)pistol_type_2_total;
        pistol_type_2_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, pistol_type_2_name, (short)pistol_type_2_accepted);
        pistol_type_2_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
        pistol_type_2_loaded_2 = GetApp()->game->level->player->machine_gun->third_clip;
        GetApp()->game->level->player->machine_gun_antipersonnel_rounds =
            pistol_type_2_byte_amount - pistol_type_2_loaded_2;
        pistol_type_2_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *pistol_type_2_slot_amount = *(unsigned short *)&*pistol_type_2_slot_amount - (short)pistol_type_2_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      pistol_type_2_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      pistol_type_2_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, pistol_type_2_name_2, pistol_type_2_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 3:
      shotgun_reserve = helpers->GetAppInstance()->game->level->player->shotgun_ammo;
      shotgun_total = shotgun_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->clip;
      if (GetApp()->game->level->values->shotgun_ammo_max <= (short)shotgun_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers17 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app15 = helpers17->GetAppInstance();
        app15->game->level->player->shotgun_ammo = *(unsigned short *)&app15->game->level->player->shotgun_ammo +
                                                   *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        shotgun_reserve_pointer = (unsigned short *)&helpers17->GetAppInstance()->game->level->player->shotgun_ammo;
        *(short *)&*shotgun_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *shotgun_reserve_pointer;
      }
      shotgun_reserve_2 = GetApp()->game->level->player->shotgun_ammo;
      shotgun_loaded = GetApp()->game->level->player->shotgun->clip;
      if (shotgun_reserve_2 + shotgun_loaded > GetApp()->game->level->values->shotgun_ammo_max) {
        shotgun_accepted = GetApp()->game->level->values->shotgun_ammo_max - (short)shotgun_total;
        shotgun_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, shotgun_name, (short)shotgun_accepted);
        shotgun_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_max;
        shotgun_loaded_2 = GetApp()->game->level->player->shotgun->clip;
        GetApp()->game->level->player->shotgun_ammo = shotgun_byte_amount - shotgun_loaded_2;
        shotgun_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *shotgun_slot_amount = *(unsigned short *)&*shotgun_slot_amount - (short)shotgun_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      shotgun_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      shotgun_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, shotgun_name_2, shotgun_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 4:
    case 16:
      electric_reserve = helpers->GetAppInstance()->game->level->player->shotgun_second_ammo;
      electric_total = electric_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->second_clip;
      if (GetApp()->game->level->values->shotgun_second_ammo_max <= (short)electric_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers16 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app14 = helpers16->GetAppInstance();
        app14->game->level->player->shotgun_second_ammo =
            *(unsigned short *)&app14->game->level->player->shotgun_second_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        electric_reserve_pointer =
            (unsigned short *)&helpers16->GetAppInstance()->game->level->player->shotgun_second_ammo;
        *(short *)&*electric_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *electric_reserve_pointer;
      }
      electric_reserve_2 = GetApp()->game->level->player->shotgun_second_ammo;
      electric_loaded = GetApp()->game->level->player->shotgun->second_clip;
      if (electric_reserve_2 + electric_loaded > GetApp()->game->level->values->shotgun_second_ammo_max) {
        electric_accepted = GetApp()->game->level->values->shotgun_second_ammo_max - (short)electric_total;
        electric_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, electric_name, (short)electric_accepted);
        electric_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_second_ammo_max;
        electric_loaded_2 = GetApp()->game->level->player->shotgun->second_clip;
        GetApp()->game->level->player->shotgun_second_ammo = electric_byte_amount - electric_loaded_2;
        electric_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *electric_slot_amount = *(unsigned short *)&*electric_slot_amount - (short)electric_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      electric_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      electric_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, electric_name_2, electric_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 5:
      mg_reserve = helpers->GetAppInstance()->game->level->player->machine_gun_ammo;
      mg_total = mg_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->clip;
      if (GetApp()->game->level->values->machine_gun_ammo_max <= (short)mg_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers15 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app13 = helpers15->GetAppInstance();
        app13->game->level->player->machine_gun_ammo =
            *(unsigned short *)&app13->game->level->player->machine_gun_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_reserve_pointer = (unsigned short *)&helpers15->GetAppInstance()->game->level->player->machine_gun_ammo;
        *(short *)&*mg_reserve_pointer = GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_reserve_pointer;
      }
      mg_reserve_2 = GetApp()->game->level->player->machine_gun_ammo;
      mg_loaded = GetApp()->game->level->player->machine_gun->clip;
      if (mg_reserve_2 + mg_loaded > GetApp()->game->level->values->machine_gun_ammo_max) {
        mg_accepted = GetApp()->game->level->values->machine_gun_ammo_max - (short)mg_total;
        mg_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, mg_name, (short)mg_accepted);
        mg_byte_amount = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
        mg_loaded_2 = GetApp()->game->level->player->machine_gun->clip;
        GetApp()->game->level->player->machine_gun_ammo = mg_byte_amount - mg_loaded_2;
        mg_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_slot_amount = *(unsigned short *)&*mg_slot_amount - (short)mg_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      mg_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      mg_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, mg_name_2, mg_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 6:
      mg_special_reserve = helpers->GetAppInstance()->game->level->player->machine_gun_antipersonnel_rounds;
      mg_special_total =
          mg_special_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_3 <= (short)mg_special_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers14 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app12 = helpers14->GetAppInstance();
        app12->game->level->player->machine_gun_antipersonnel_rounds =
            *(unsigned short *)&app12->game->level->player->machine_gun_antipersonnel_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_special_reserve_pointer =
            (unsigned short *)&helpers14->GetAppInstance()->game->level->player->machine_gun_antipersonnel_rounds;
        *(short *)&*mg_special_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_special_reserve_pointer;
      }
      mg_special_reserve_2 = GetApp()->game->level->player->machine_gun_antipersonnel_rounds;
      mg_special_loaded = GetApp()->game->level->player->machine_gun->third_clip;
      if (mg_special_reserve_2 + mg_special_loaded > GetApp()->game->level->values->max_machine_gun_ammo_3) {
        mg_special_accepted = GetApp()->game->level->values->max_machine_gun_ammo_3 - (short)mg_special_total;
        mg_special_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, mg_special_name, (short)mg_special_accepted);
        mg_special_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
        mg_special_loaded_2 = GetApp()->game->level->player->machine_gun->third_clip;
        GetApp()->game->level->player->machine_gun_antipersonnel_rounds = mg_special_byte_amount - mg_special_loaded_2;
        mg_special_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_special_slot_amount = *(unsigned short *)&*mg_special_slot_amount - (short)mg_special_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      mg_special_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      mg_special_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, mg_special_name_2, mg_special_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 7:
      grenade_reserve = helpers->GetAppInstance()->game->level->player->grenade_ammo;
      grenade_total =
          grenade_reserve + *(unsigned short *)&GetApp()->game->level->player->grenade_launcher->loaded_ammo;
      if (GetApp()->game->level->values->grenade_ammo_max <= (short)grenade_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers13 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app11 = helpers13->GetAppInstance();
        app11->game->level->player->grenade_ammo = *(unsigned short *)&app11->game->level->player->grenade_ammo +
                                                   *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        grenade_reserve_pointer = (unsigned short *)&helpers13->GetAppInstance()->game->level->player->grenade_ammo;
        *(short *)&*grenade_reserve_pointer =
            GetApp()->game->level->values->grenade_ammo_pickup + *grenade_reserve_pointer;
      }
      grenade_reserve_2 = GetApp()->game->level->player->grenade_ammo;
      grenade_app = GetApp()->game->level->player->grenade_launcher->loaded_ammo;
      if (grenade_reserve_2 + grenade_app > GetApp()->game->level->values->grenade_ammo_max) {
        grenade_accepted = GetApp()->game->level->values->grenade_ammo_max - (short)grenade_total;
        grenade_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, grenade_name, (short)grenade_accepted);
        grenade_byte_amount = *(signed char *)&GetApp()->game->level->values->grenade_ammo_max;
        grenade_app_2 = GetApp()->game->level->player->grenade_launcher->loaded_ammo;
        GetApp()->game->level->player->grenade_ammo = grenade_byte_amount - grenade_app_2;
        grenade_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *grenade_slot_amount = *(unsigned short *)&*grenade_slot_amount - (short)grenade_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      grenade_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      grenade_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, grenade_name_2, grenade_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 8:
      mg_piercing_reserve = helpers->GetAppInstance()->game->level->player->machine_gun_piercing_rounds;
      mg_piercing_total =
          mg_piercing_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->second_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_2 <= (short)mg_piercing_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers12 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app10 = helpers12->GetAppInstance();
        app10->game->level->player->machine_gun_piercing_rounds =
            *(unsigned short *)&app10->game->level->player->machine_gun_piercing_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_piercing_reserve_pointer =
            (unsigned short *)&helpers12->GetAppInstance()->game->level->player->machine_gun_piercing_rounds;
        *(short *)&*mg_piercing_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_piercing_reserve_pointer;
      }
      mg_piercing_reserve_2 = GetApp()->game->level->player->machine_gun_piercing_rounds;
      mg_piercing_loaded = GetApp()->game->level->player->machine_gun->second_clip;
      if (mg_piercing_reserve_2 + mg_piercing_loaded > GetApp()->game->level->values->max_machine_gun_ammo_2) {
        mg_piercing_accepted = GetApp()->game->level->values->max_machine_gun_ammo_2 - (short)mg_piercing_total;
        mg_piercing_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, mg_piercing_name, (short)mg_piercing_accepted);
        mg_piercing_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_2;
        mg_piercing_loaded_2 = GetApp()->game->level->player->machine_gun->second_clip;
        GetApp()->game->level->player->machine_gun_piercing_rounds = mg_piercing_byte_amount - mg_piercing_loaded_2;
        mg_piercing_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_piercing_slot_amount = *(unsigned short *)&*mg_piercing_slot_amount - (short)mg_piercing_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      mg_piercing_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      mg_piercing_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, mg_piercing_name_2, mg_piercing_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 10:
      if (window->machine_gun_owner->unknown_1fc->unknown_5b == 0) {
        window->machine_gun_owner->unknown_1fc->unknown_5b = 1;
        window->machine_gun_owner->unknown_22e = 0;
        window->machine_gun_owner->unknown_21c = 1;
        window->machine_gun_owner->unknown_22d = 1;
        pistol_pickup_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, pistol_pickup_name, 1);
        if (window->machine_gun_owner->unknown_230 != 0) {
          window->machine_gun_owner->unknown_230 = 1;
          pistol_owner = window->machine_gun_owner;
          StateMachine_RequestState(pistol_owner->player, 7, 0);
        }
        pistol_pickup_reserve = GetApp()->game->level->player->pistol_ammo;
        pistol_pickup_loaded = GetApp()->game->level->player->pistol->clip;
        if (GetApp()->game->level->values->pistol_ammo_max <= (short)(pistol_pickup_reserve + pistol_pickup_loaded)) {
          return 1;
        }
        pistol_pickup_reserve_pointer = (unsigned short *)&GetApp()->game->level->player->pistol_ammo;
        *(short *)&*pistol_pickup_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *pistol_pickup_reserve_pointer;
        pistol_pickup_reserve_2 = GetApp()->game->level->player->pistol_ammo;
        pistol_pickup_loaded_2 = GetApp()->game->level->player->pistol->clip;
        if (pistol_pickup_reserve_2 + pistol_pickup_loaded_2 > GetApp()->game->level->values->pistol_ammo_max) {
          pistol_pickup_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
          pistol_pickup_loaded_3 = GetApp()->game->level->player->pistol->clip;
          GetApp()->game->level->player->pistol_ammo = pistol_pickup_byte_amount - pistol_pickup_loaded_3;
        }
        app5 = GetApp();
      } else {
        pistol_pickup_reserve_3 = helpers->GetAppInstance()->game->level->player->pistol_ammo;
        pistol_pickup_total = pistol_pickup_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->pistol->clip;
        if (GetApp()->game->level->values->pistol_ammo_max <= (short)pistol_pickup_total) {
          app6 = GetApp();
          goto next_step_8;
        }
        pistol_pickup_reserve_pointer_2 = (unsigned short *)&GetApp()->game->level->player->pistol_ammo;
        *(short *)&*pistol_pickup_reserve_pointer_2 =
            GetApp()->game->level->values->pistol_ammo_pickup + *pistol_pickup_reserve_pointer_2;
        pistol_pickup_reserve_4 = GetApp()->game->level->player->pistol_ammo;
        pistol_pickup_loaded_4 = GetApp()->game->level->player->pistol->clip;
        helpers11 = GET_HELPER();
        if (pistol_pickup_reserve_4 + pistol_pickup_loaded_4 > GetApp()->game->level->values->pistol_ammo_max) {
          pistol_pickup_byte_amount_2 =
              *(signed char *)&helpers11->GetAppInstance()->game->level->values->pistol_ammo_max;
          PickupMessages_Add(GetApp()->game->level->messages, "Pistol Rounds",
                             (short)(pistol_pickup_byte_amount_2 - (short)pistol_pickup_total));
          pistol_pickup_byte_amount_3 = *(signed char *)&GetApp()->game->level->values->pistol_ammo_max;
          pistol_pickup_loaded_5 = GetApp()->game->level->player->pistol->clip;
          GetApp()->game->level->player->pistol_ammo = pistol_pickup_byte_amount_3 - pistol_pickup_loaded_5;
          app5 = GetApp();
        } else {
          pistol_pickup_byte_amount_4 =
              *(signed char *)&helpers11->GetAppInstance()->game->level->values->pistol_ammo_pickup;
          PickupMessages_Add(GetApp()->game->level->messages, "Pistol Rounds", pistol_pickup_byte_amount_4);
          app5 = GetApp();
        }
      }
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 11:
      if (window->machine_gun_owner->unknown_204->unknown_5b == 0) {
        window->machine_gun_owner->unknown_204->unknown_5b = 1;
        window->machine_gun_owner->unknown_22e = 0;
        window->machine_gun_owner->unknown_21c = 3;
        window->machine_gun_owner->unknown_22d = 3;
        shotgun_pickup_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, shotgun_pickup_name, 1);
        if (window->machine_gun_owner->unknown_230 != 0) {
          window->machine_gun_owner->unknown_230 = 1;
          shotgun_owner = window->machine_gun_owner;
          StateMachine_RequestState(shotgun_owner->player, 7, 0);
        }
        shotgun_pickup_reserve = GetApp()->game->level->player->shotgun_ammo;
        shotgun_pickup_loaded = GetApp()->game->level->player->shotgun->clip;
        if (GetApp()->game->level->values->shotgun_ammo_max <=
            (short)(shotgun_pickup_reserve + shotgun_pickup_loaded)) {
          return 1;
        }
        shotgun_pickup_reserve_pointer = (unsigned short *)&GetApp()->game->level->player->shotgun_ammo;
        *(short *)&*shotgun_pickup_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *shotgun_pickup_reserve_pointer;
        shotgun_pickup_reserve_2 = GetApp()->game->level->player->shotgun_ammo;
        shotgun_pickup_loaded_2 = GetApp()->game->level->player->shotgun->clip;
        if (shotgun_pickup_reserve_2 + shotgun_pickup_loaded_2 > GetApp()->game->level->values->shotgun_ammo_max) {
          shotgun_pickup_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_max;
          shotgun_pickup_loaded_3 = GetApp()->game->level->player->shotgun->clip;
          GetApp()->game->level->player->shotgun_ammo = shotgun_pickup_byte_amount - shotgun_pickup_loaded_3;
        }
        app5 = GetApp();
      } else {
        shotgun_pickup_reserve_3 = helpers->GetAppInstance()->game->level->player->shotgun_ammo;
        shotgun_pickup_total =
            shotgun_pickup_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->shotgun->clip;
        if (GetApp()->game->level->values->shotgun_ammo_max <= (short)shotgun_pickup_total) {
          app6 = GetApp();
          goto next_step_8;
        }
        shotgun_pickup_reserve_pointer_2 = (unsigned short *)&GetApp()->game->level->player->shotgun_ammo;
        *(short *)&*shotgun_pickup_reserve_pointer_2 =
            GetApp()->game->level->values->shotgun_ammo_pickup + *shotgun_pickup_reserve_pointer_2;
        shotgun_pickup_reserve_4 = GetApp()->game->level->player->shotgun_ammo;
        shotgun_pickup_loaded_4 = GetApp()->game->level->player->shotgun->clip;
        helpers10 = GET_HELPER();
        if (shotgun_pickup_reserve_4 + shotgun_pickup_loaded_4 > GetApp()->game->level->values->shotgun_ammo_max) {
          shotgun_pickup_byte_amount_2 =
              *(signed char *)&helpers10->GetAppInstance()->game->level->values->shotgun_ammo_max;
          PickupMessages_Add(GetApp()->game->level->messages, "00 Buck",
                             (short)(shotgun_pickup_byte_amount_2 - (short)shotgun_pickup_total));
          shotgun_pickup_byte_amount_3 = *(signed char *)&GetApp()->game->level->values->shotgun_ammo_max;
          shotgun_pickup_loaded_5 = GetApp()->game->level->player->shotgun->clip;
          GetApp()->game->level->player->shotgun_ammo = shotgun_pickup_byte_amount_3 - shotgun_pickup_loaded_5;
          app5 = GetApp();
        } else {
          shotgun_pickup_byte_amount_4 =
              *(signed char *)&helpers10->GetAppInstance()->game->level->values->shotgun_ammo_pickup;
          PickupMessages_Add(GetApp()->game->level->messages, "00 Buck", shotgun_pickup_byte_amount_4);
          app5 = GetApp();
        }
      }
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 12:
      if (window->machine_gun_owner->unknown_200->unknown_5b == 0) {
        window->machine_gun_owner->unknown_200->unknown_5b = 1;
        window->machine_gun_owner->unknown_22e = 0;
        window->machine_gun_owner->unknown_21c = 2;
        window->machine_gun_owner->unknown_22d = 2;
        machine_gun_pickup_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, machine_gun_pickup_name, 1);
        if (window->machine_gun_owner->unknown_230 != 0) {
          window->machine_gun_owner->unknown_230 = 1;
          machine_gun_owner = window->machine_gun_owner;
          StateMachine_RequestState(machine_gun_owner->player, 7, 0);
        }
        machine_gun_pickup_reserve = GetApp()->game->level->player->machine_gun_ammo;
        machine_gun_pickup_loaded = GetApp()->game->level->player->machine_gun->clip;
        if (GetApp()->game->level->values->machine_gun_ammo_max <=
            (short)(machine_gun_pickup_reserve + machine_gun_pickup_loaded)) {
          return 1;
        }
        machine_gun_pickup_reserve_pointer = (unsigned short *)&GetApp()->game->level->player->shotgun_ammo;
        *(short *)&*machine_gun_pickup_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *machine_gun_pickup_reserve_pointer;
        machine_gun_pickup_reserve_2 = GetApp()->game->level->player->machine_gun_ammo;
        machine_gun_pickup_loaded_2 = GetApp()->game->level->player->machine_gun->clip;
        if (machine_gun_pickup_reserve_2 + machine_gun_pickup_loaded_2 >
            GetApp()->game->level->values->machine_gun_ammo_max) {
          machine_gun_pickup_byte_amount = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
          machine_gun_pickup_loaded_3 = GetApp()->game->level->player->machine_gun->clip;
          GetApp()->game->level->player->machine_gun_ammo =
              machine_gun_pickup_byte_amount - machine_gun_pickup_loaded_3;
        }
        app5 = GetApp();
      } else {
        machine_gun_pickup_reserve_3 = helpers->GetAppInstance()->game->level->player->machine_gun_ammo;
        machine_gun_pickup_total =
            machine_gun_pickup_reserve_3 + *(unsigned short *)&GetApp()->game->level->player->machine_gun->clip;
        if (GetApp()->game->level->values->machine_gun_ammo_max <= (short)machine_gun_pickup_total) {
          app6 = GetApp();
          goto next_step_8;
        }
        machine_gun_pickup_reserve_pointer_2 = (unsigned short *)&GetApp()->game->level->player->shotgun_ammo;
        *(short *)&*machine_gun_pickup_reserve_pointer_2 =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *machine_gun_pickup_reserve_pointer_2;
        machine_gun_pickup_reserve_4 = GetApp()->game->level->player->machine_gun_ammo;
        machine_gun_pickup_loaded_4 = GetApp()->game->level->player->machine_gun->clip;
        helpers9 = GET_HELPER();
        if (machine_gun_pickup_reserve_4 + machine_gun_pickup_loaded_4 >
            GetApp()->game->level->values->machine_gun_ammo_max) {
          machine_gun_pickup_byte_amount_2 =
              *(signed char *)&helpers9->GetAppInstance()->game->level->values->machine_gun_ammo_max;
          PickupMessages_Add(GetApp()->game->level->messages, "Machine Gun Rounds",
                             (short)(machine_gun_pickup_byte_amount_2 - (short)machine_gun_pickup_total));
          machine_gun_pickup_byte_amount_3 = *(signed char *)&GetApp()->game->level->values->machine_gun_ammo_max;
          machine_gun_pickup_loaded_5 = GetApp()->game->level->player->machine_gun->clip;
          GetApp()->game->level->player->machine_gun_ammo =
              machine_gun_pickup_byte_amount_3 - machine_gun_pickup_loaded_5;
          app5 = GetApp();
        } else {
          machine_gun_pickup_byte_amount_4 =
              *(signed char *)&helpers9->GetAppInstance()->game->level->values->machine_gun_ammo_pickup;
          PickupMessages_Add(GetApp()->game->level->messages, "Machine Gun Rounds", machine_gun_pickup_byte_amount_4);
          app5 = GetApp();
        }
      }
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 14:
      antipersonnel_reserve = helpers->GetAppInstance()->game->level->player->pistol_special_ammo;
      antipersonnel_total =
          antipersonnel_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->third_clip;
      if (GetApp()->game->level->values->pistol_special_ammo_max <= (short)antipersonnel_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers8 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app9 = helpers8->GetAppInstance();
        app9->game->level->player->pistol_special_ammo =
            *(unsigned short *)&app9->game->level->player->pistol_special_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        antipersonnel_reserve_pointer =
            (unsigned short *)&helpers8->GetAppInstance()->game->level->player->pistol_special_ammo;
        *(short *)&*antipersonnel_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *antipersonnel_reserve_pointer;
      }
      antipersonnel_reserve_2 = GetApp()->game->level->player->pistol_special_ammo;
      antipersonnel_loaded = GetApp()->game->level->player->pistol->third_clip;
      if (antipersonnel_reserve_2 + antipersonnel_loaded > GetApp()->game->level->values->pistol_special_ammo_max) {
        antipersonnel_accepted = GetApp()->game->level->values->pistol_special_ammo_max - (short)antipersonnel_total;
        antipersonnel_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, antipersonnel_name, (short)antipersonnel_accepted);
        antipersonnel_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_special_ammo_max;
        antipersonnel_loaded_2 = GetApp()->game->level->player->pistol->third_clip;
        GetApp()->game->level->player->pistol_special_ammo = antipersonnel_byte_amount - antipersonnel_loaded_2;
        antipersonnel_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *antipersonnel_slot_amount = *(unsigned short *)&*antipersonnel_slot_amount - (short)antipersonnel_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      antipersonnel_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      antipersonnel_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, antipersonnel_name_2, antipersonnel_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 15:
      armor_piercing_reserve = helpers->GetAppInstance()->game->level->player->pistol_piercing_ammo;
      armor_piercing_total =
          armor_piercing_reserve + *(unsigned short *)&GetApp()->game->level->player->pistol->second_clip;
      if (GetApp()->game->level->values->pistol_piercing_ammo_max <= (short)armor_piercing_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers7 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app8 = helpers7->GetAppInstance();
        app8->game->level->player->pistol_piercing_ammo =
            *(unsigned short *)&app8->game->level->player->pistol_piercing_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        armor_piercing_reserve_pointer =
            (unsigned short *)&helpers7->GetAppInstance()->game->level->player->pistol_piercing_ammo;
        *(short *)&*armor_piercing_reserve_pointer =
            GetApp()->game->level->values->pistol_ammo_pickup + *armor_piercing_reserve_pointer;
      }
      armor_piercing_reserve_2 = GetApp()->game->level->player->pistol_piercing_ammo;
      armor_piercing_loaded = GetApp()->game->level->player->pistol->second_clip;
      if (armor_piercing_reserve_2 + armor_piercing_loaded > GetApp()->game->level->values->pistol_piercing_ammo_max) {
        armor_piercing_accepted = GetApp()->game->level->values->pistol_piercing_ammo_max - (short)armor_piercing_total;
        armor_piercing_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, armor_piercing_name, (short)armor_piercing_accepted);
        armor_piercing_byte_amount = *(signed char *)&GetApp()->game->level->values->pistol_piercing_ammo_max;
        armor_piercing_loaded_2 = GetApp()->game->level->player->pistol->second_clip;
        GetApp()->game->level->player->pistol_piercing_ammo = armor_piercing_byte_amount - armor_piercing_loaded_2;
        armor_piercing_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *armor_piercing_slot_amount = *(unsigned short *)&*armor_piercing_slot_amount - (short)armor_piercing_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      armor_piercing_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      armor_piercing_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, armor_piercing_name_2, armor_piercing_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 17:
      exploding_reserve = helpers->GetAppInstance()->game->level->player->shotgun_third_ammo;
      exploding_total = exploding_reserve + *(unsigned short *)&GetApp()->game->level->player->shotgun->third_clip;
      if (GetApp()->game->level->values->shotgun_third_ammo_max <= (short)exploding_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers6 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app7 = helpers6->GetAppInstance();
        app7->game->level->player->shotgun_third_ammo =
            *(unsigned short *)&app7->game->level->player->shotgun_third_ammo +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        exploding_reserve_pointer =
            (unsigned short *)&helpers6->GetAppInstance()->game->level->player->shotgun_third_ammo;
        *(short *)&*exploding_reserve_pointer =
            GetApp()->game->level->values->shotgun_ammo_pickup + *exploding_reserve_pointer;
      }
      exploding_reserve_2 = GetApp()->game->level->player->shotgun_third_ammo;
      exploding_loaded = GetApp()->game->level->player->shotgun->third_clip;
      if (exploding_reserve_2 + exploding_loaded > GetApp()->game->level->values->shotgun_third_ammo_max) {
        exploding_accepted = GetApp()->game->level->values->shotgun_third_ammo_max - (short)exploding_total;
        exploding_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, exploding_name, (short)exploding_accepted);
        exploding_byte_amount = *(signed char *)&GetApp()->game->level->values->shotgun_third_ammo_max;
        exploding_loaded_2 = GetApp()->game->level->player->shotgun->third_clip;
        GetApp()->game->level->player->shotgun_third_ammo = exploding_byte_amount - exploding_loaded_2;
        exploding_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *exploding_slot_amount = *(unsigned short *)&*exploding_slot_amount - (short)exploding_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
        return 0;
      }
      exploding_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
      exploding_name_2 = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, exploding_name_2, exploding_picked_amount);
      app5 = GetApp();
      Player_UpdateWeapons(app5->game->level->player);
      break;
    case 18:
      mg_special_2_reserve = helpers->GetAppInstance()->game->level->player->machine_gun_antipersonnel_rounds;
      mg_special_2_total =
          mg_special_2_reserve + *(unsigned short *)&GetApp()->game->level->player->machine_gun->third_clip;
      if (GetApp()->game->level->values->max_machine_gun_ammo_3 <= (short)mg_special_2_total) {
        app6 = GetApp();
        goto next_step_8;
      }
      helpers5 = GET_HELPER();
      if (*(short *)((int)container + container->next_slot * 8 + 18) > 0) {
        app3 = helpers5->GetAppInstance();
        app3->game->level->player->machine_gun_antipersonnel_rounds =
            *(unsigned short *)&app3->game->level->player->machine_gun_antipersonnel_rounds +
            *(unsigned short *)((int)container + container->next_slot * 8 + 18);
      } else {
        mg_special_2_reserve_pointer =
            (unsigned short *)&helpers5->GetAppInstance()->game->level->player->machine_gun_antipersonnel_rounds;
        *(short *)&*mg_special_2_reserve_pointer =
            GetApp()->game->level->values->machine_gun_ammo_pickup + *mg_special_2_reserve_pointer;
      }
      mg_special_2_reserve_2 = GetApp()->game->level->player->machine_gun_antipersonnel_rounds;
      mg_special_2_loaded = GetApp()->game->level->player->machine_gun->third_clip;
      if (mg_special_2_reserve_2 + mg_special_2_loaded > GetApp()->game->level->values->max_machine_gun_ammo_3) {
        mg_special_2_accepted = GetApp()->game->level->values->max_machine_gun_ammo_3 - (short)mg_special_2_total;
        mg_special_2_name = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, mg_special_2_name, (short)mg_special_2_accepted);
        mg_special_2_byte_amount = *(signed char *)&GetApp()->game->level->values->max_machine_gun_ammo_3;
        mg_special_2_loaded_2 = GetApp()->game->level->player->machine_gun->third_clip;
        GetApp()->game->level->player->machine_gun_antipersonnel_rounds =
            mg_special_2_byte_amount - mg_special_2_loaded_2;
        mg_special_2_slot_amount = (short *)((int)container + container->next_slot * 8 + 18);
        *mg_special_2_slot_amount = *(unsigned short *)&*mg_special_2_slot_amount - (short)mg_special_2_accepted;
        app4 = GetApp();
        Player_UpdateWeapons(app4->game->level->player);
      } else {
        mg_special_2_picked_amount = *(short *)((int)container + container->next_slot * 8 + 18);
        mg_special_2_name_2 = LootWindow_GetItemName(window, container);
        PickupMessages_Add(GetApp()->game->level->messages, mg_special_2_name_2, mg_special_2_picked_amount);
        app5 = GetApp();
        Player_UpdateWeapons(app5->game->level->player);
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
    if (Inventory_AddDollars((Inventory *)&helpers->GetAppInstance()->game->level->player->inventory,
                             *(short *)((int)container + container->next_slot * 8 + 18)) != 0) {
      helpers20 = (BrewHelpers *)GetApp()->game->level->player;
      SendEntityEvent(GetApp()->game->dispatcher, NULL, (Entity *)helpers20, 0, 52, NULL);
      dollars = GetApp()->game->level->player->dollars;
      old_dollars = GetApp()->game->level->player->wallet;
      dollar_name = LootWindow_GetItemName(window, container);
      PickupMessages_Add(GetApp()->game->level->messages, dollar_name, (short)(dollars - old_dollars));
    }
    if (GetApp()->game->level->player->wallet + *(short *)((int)container + container->next_slot * 8 + 18) > 500) {
      full_slot = (char *)((int)container + container->next_slot * 8);
      AT(short, full_slot, 18) =
          *(unsigned short *)&GetApp()->game->level->player->wallet + AT(unsigned short, full_slot, 18) - 500;
      return 0;
    }
  }
  return 1;
}

// Keeps the health bar of whatever the player is aiming at.
int LootWindow_UpdateEnemyHealthBar(LootWindow *window, int unused) {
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
    PickupMessages_Update(GetApp()->game->level->messages);
  }
  if (window->machine_gun_owner == NULL) {
    window->machine_gun_owner = (MachineGunOwner *)Game_FindEntityByName(GetApp()->game, "player");
  }
  player = window->machine_gun_owner;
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
    offset = &app->game->level->camera->eye_offset;
    offset_x = offset->x;
    offset_y = offset->y;
    camera_y = (char *)app->game->level->camera->position.y;
    sum.unknown_8 = (char *)(app->game->level->camera->position.z + offset->z);
    sum.unknown_0 = &camera_x[offset_x];
    sum.unknown_4 = &camera_y[offset_y];
    Vec3_Copy(&eye, (Vec3 *)&sum);
    if (window->machine_gun_owner->aimed_enemy->is_alive != 0) {
      is_active = window->machine_gun_owner->aimed_enemy->unknown_74;
      if (is_active != 0 && CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &eye,
                                                        (Target3 *)window->machine_gun_owner->aimed_enemy) != 0) {
        target = window->machine_gun_owner->aimed_enemy;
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
          LootWindow_SetProgressBar(window, health, max_health);
        }
      } else {
        goto lose_target;
      }
    } else {
    lose_target:;
      window->machine_gun_owner->aimed_enemy = NULL;
      window->show_bar = 0;
    }
  } else {
    if (player->aimed_enemy != NULL) {
      goto update_bar;
    }
    window->show_bar = 0;
  }
  return 1;
}

LevelView *LootWindow_Destroy(LootWindow *window, int free_memory) {
  LevelView *result;
  App *app;
  int *methods;
  int destroy_offset;

  if (window->panel_sprite != NULL) {
    VCALL(window->panel_sprite, QUAD_DESTROY)(window->panel_sprite, 1);
    window->panel_sprite = NULL;
  }
  if (window->bar_sprite != NULL) {
    VCALL(window->bar_sprite, QUAD_DESTROY)(window->bar_sprite, 1);
    window->bar_sprite = NULL;
  }
  if (window->dollar_sprite != NULL) {
    VCALL(window->dollar_sprite, QUAD_DESTROY)(window->dollar_sprite, 1);
    window->dollar_sprite = NULL;
  }
  if (window->adam_sprite != NULL) {
    VCALL(window->adam_sprite, QUAD_DESTROY)(window->adam_sprite, 1);
    window->adam_sprite = NULL;
  }
  result = (LevelView *)GetApp()->game->level->countdown_icon;
  if (result != NULL) {
    app = GetApp();
    if (app->game->level->countdown_icon != 0) {
      methods = (int *)*(int *)app->game->level->countdown_icon;
      destroy_offset = *methods;
      ((Function)(destroy_offset + (int)methods))(app->game->level->countdown_icon, 1);
    }
    result = GetApp()->game->level;
    result->countdown_icon = 0;
  }
  if (free_memory != 0) {
    return (LevelView *)operator_delete((int)window);
  }
  return result;
}

// Picks the item up and says on screen what was found.
int Loot_Collect(Loot *loot, int collect) {
  Machine *machine;
  NewState *new_state;
  int owner;
  NewState *old_state;
  int exit_function;
  int exiting_owner;
  int entering_owner;
  unsigned char kind;
  char *item_name;
  App *app;
  PickupMessages *messages;
  int amount;

  if (collect == 0) {
    loot->is_collected = 0;
    loot->is_available = 1;
    loot->unknown_74 = 1;
    return 0;
  }
  if (loot->unknown_2a8 != 0) {
    loot->unknown_194->unknown_214->unknown_57 = 0;
    loot->unknown_194->unknown_234 = 0;
    Player_AddEve(&loot->unknown_194->player_view, -10);
    machine = loot->unknown_194->machine;
    new_state = machine->unknown_10->new_state;
    if (new_state != NULL) {
      owner = machine->owner;
      if (owner != 0) {
        old_state = machine->current_state;
        machine->previous_state = old_state;
        if (old_state != NULL) {
          exit_function = old_state->exit_function;
          if (exit_function != 0) {
            exiting_owner = machine->owner;
            ((Function)exit_function)(exiting_owner);
          }
        }
        machine->current_state = new_state;
        if (new_state->callback != NULL) {
          entering_owner = machine->owner;
          new_state->callback(entering_owner);
        }
      }
    }
  }
  loot->is_available = 0;
  loot->is_collected = 1;
  loot->unknown_74 = 0;
  kind = loot->kind;
  if (kind == 25) {
    item_name = (char *)Loot_GetName((Loot2 *)loot, kind);
    app = GetApp();
  show_message:;
    messages = app->game->level->messages;
    amount = 1;
  } else {
    if (loot->amount == 0 && kind != 5) {
      item_name = (char *)Loot_GetName((Loot2 *)loot, kind);
      app = GetApp();
      goto show_message;
    }
    if (kind == 5) {
      return 1;
    }
    item_name = (char *)Loot_GetName((Loot2 *)loot, kind);
    messages = GetApp()->game->level->messages;
    amount = *(short *)&loot->amount;
  }
  PickupMessages_Add(messages, item_name, amount);
  return 1;
}

// The on-screen name of a kind of pickup.
int Loot_GetName(Loot2 *loot, int kind) {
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
      if (loot->unknown_288 <= 1) {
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
        if (loot->unknown_194->unknown_204->unknown_5b == 0) {
          loot->unknown_288 = 1;
          return (int)"Shotgun";
        }
        return (int)"00 Buck";
      case 2:
        if (loot->unknown_194->unknown_200->unknown_5b == 0) {
          loot->unknown_288 = 1;
          return (int)"Machine Gun";
        }
      case 5:
        return (int)"Machine Gun Rounds";
      case 3:
        if (loot->unknown_194->unknown_208->unknown_5b == 0) {
          loot->unknown_288 = 1;
          return (int)"Grenade Launcher";
        }
        return (int)"Frag Grenades";
      case 4:
        if (loot->unknown_194->unknown_1fc->unknown_5b == 0) {
          loot->unknown_288 = 1;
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
  App *(*get_app)();
  LootTarget *target;
  unsigned char type;
  TutorialBox *prompt;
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
    container->looter = Game_FindEntityByName(GetApp()->game, "player");
  }
  is_facing = Player_IsFacingTarget((PlayerView3 *)container->looter, (Target2 *)container->target);
  if (is_facing == 0) {
    return 0;
  }
  get_app = GET_HELPER()->GetAppInstance;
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
            TutorialBox_DrawPage(prompt, title, "Search (0)", 3);
            break;
          case 2:
            if (target->unknown_23c != 0) {
              break;
            }
            helpers = GET_HELPER();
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
            helpers2 = GET_HELPER();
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
              helpers3 = GET_HELPER();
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
          helpers4 = GET_HELPER();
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
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_0) != 0) {
      if (GetApp()->game->level->state == 19) {
        if (container->target->unknown_298 != 1) {
          return 1;
        }
        if (container->target->unknown_17c == 22) {
          is_hacked = container->target->unknown_290;
          if (is_hacked == 0) {
            if (GetApp()->game->level->hacking == NULL) {
              new_hacking = HackingGame_Create(NULL);
              GetApp()->game->level->hacking = new_hacking;
            }
            HackingGame_SetUpSprites(GetApp()->game->level->hacking);
            HackingGame_Start(GetApp()->game->level->hacking, container->target->unknown_28a,
                              container->target->unknown_28c, container->target, 0);
            Level_ChangeState(GetApp()->game->level, 6, 10);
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
      Game_QueueKeyRelease(app5->game, KEY_0);
    } else {
      if (container->is_open == 0) {
        goto done;
      }
      goto opened;
    }
  } else {
  opened:;
    app6 = GetApp();
    if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_0) == 0) {
      LootWindow_Open(GetApp()->game->level->loot_window, container);
    } else {
      if (LootWindow_TakeAllItems(GetApp()->game->level->loot_window, (LootContainer2 *)container) == 0) {
        return 1;
      }
      if ((*(unsigned char *)&container->target->type == 14 || *(unsigned char *)&container->target->type == 15 ||
           *(unsigned char *)&container->target->type == 16) &&
          container->has_loot != 0) {
        for (i = 0; GetApp()->game->entity_count > i; i++) {
          slot = (EntitySlot *)&GetApp()->game->entities[i];
          entity = slot->entity;
          if (entity != NULL && (entity->type == 14 || entity->type == 15 || entity->type == 16)) {
            entity->angle_x_3 = NULL;
          }
        }
      }
      if (*(unsigned char *)&container->target->type == 25 && container->has_loot != 0) {
        for (j = 0; GetApp()->game->entity_count > j; j++) {
          other_slot = (EntitySlot *)&GetApp()->game->entities[j];
          if (other_slot->entity != NULL && other_slot->entity->type == 25) {
            owner = container->target;
            other_id = *(signed char *)&other_slot->entity->unknown_17c;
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
      Game_QueueKeyRelease(app5->game, KEY_0);
    }
  }
done:;
  return 1;
}

Popup *LootPopup_Create(Popup *popup) {
  int name;
  int name_parts[3];
  App *app;
  App *app2;
  App *app3;
  App *app4;
  ItemIcons *item_icons;
  int icons_name;
  ItemFrame *item_frame;
  int frame_name;

  if (popup == NULL) {
    popup = (Popup *)operator_new(388);
    if (popup == NULL) {
      popup = NULL;
    } else {
      goto set_up;
    }
  } else {
  set_up:;
    popup->unknown_30 = 0;
    popup->unknown_34 = 0;
    popup->unknown_38 = 0;
    popup->unknown_170 = 0;
    popup->unknown_1c = 0;
    popup->unknown_4 = 1;
    app = GetApp();
    popup->unknown_8 =
        1747 * VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer) >> 16;
    app2 = GetApp();
    popup->unknown_c =
        22664 * VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) >> 16;
    app3 = GetApp();
    popup->unknown_10 =
        18350 * VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 16;
    app4 = GetApp();
    popup->unknown_14 =
        (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) - 50;
    popup->unknown_18 = 50;
    item_icons = (ItemIcons *)Sprite_Create(NULL, GetApp()->game->engine);
    popup->item_icons = item_icons;
    name = 0;
    name_parts[1] = (int)"hack_vm_hp_loot.png";
    name_parts[2] = 0;
    *name_parts = (int)"hack_vm_hp_loot.png";
    String_AssignLimited((String *)&name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(item_icons, QUAD_LOAD_TEXTURE)(item_icons, &name, 1);
    icons_name = name;
    FREE(icons_name);
    popup->item_icons->unknown_b8 = 1;
    popup->item_icons->unknown_bc = 1;
    item_frame = (ItemFrame *)Sprite_Create(NULL, GetApp()->game->engine);
    popup->item_frame = item_frame;
    name_parts[1] = (int)"radio_msg_map_menu.png";
    name_parts[2] = 0;
    *name_parts = (int)"radio_msg_map_menu.png";
    String_AssignLimited((String *)&name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(item_frame, 12)(item_frame, &name, 1);
    frame_name = name;
    FREE(frame_name);
    popup->item_frame->unknown_b8 = 1;
    popup->item_frame->unknown_bc = 1;
  }
  return popup;
}

void TonicPickup_LoadModel(Pickup *pickup, char *unused_value) {
  int *model;
  char *file_name;

  model = (int *)Model_Create(NULL, GetApp()->game->engine);
  pickup->model = model;
  if (pickup->unknown_388 == 1) {
    file_name = "plasmids.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (pickup->unknown_388 == 2) {
    file_name = "physical_tonic.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (pickup->unknown_388 == 3) {
    file_name = "combat_tonic.m3d";
    Model_Load((ModelView *)model, file_name);
  } else if (pickup->unknown_388 == 4) {
    file_name = "engineering_tonic.m3d";
    Model_Load((ModelView *)model, file_name);
  }
  Prop_LoadGlowModel((Prop4 *)pickup, "plasmid_glow.m3d", 2);
  VCALL(pickup->model, MODEL_SET_SCALE)(pickup->model, 0, 0, 0);
  VCALL(pickup->model, MODEL_SET_ROTATION)(pickup->model, 0, 0, 0);
  pickup->unknown_68 = (int)&pickup->model[17];
}
