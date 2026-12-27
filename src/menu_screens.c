// The title, options, help, level-end and saving screens.

#include "bioshock.h"

Screen *LoadingScreen_Create(Screen *screen) {
  if (screen == NULL) {
    screen = (Screen *)operator_new(12);
    if (screen == NULL) {
      return screen;
    }
  }
  screen->methods = (int)Screen_methods;
  screen->unknown_4 = 1;
  return screen;
}

LoadingScreen *LoadingScreen_Create2(LoadingScreen *screen) {
  int file_name;
  int name_text[3];
  App *app;
  int screen_height;
  App *app2;
  int screen_width;
  Engine *engine;
  Quad *background;
  int old_text;
  ResumePrompt *resume_prompt;
  App *app3;

  if (screen == NULL) {
    screen = (LoadingScreen *)operator_new(20);
    if (screen == NULL) {
      screen = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    screen->method_table = (MethodOffsets2 *)LoadingScreen_methods;
    app = GetApp();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    app2 = GetApp();
    screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
    screen->is_tip_ready = 0;
    engine = GetApp()->game->engine;
    background = (Quad *)operator_new(244);
    if (background != NULL) {
      TexturedQuad_Create((TexturedQuad *)background, engine);
      background->methods = (int)Sprite_methods;
      background->unknown_a4 = 1;
    }
    screen->background = background;
    file_name = 0;
    name_text[1] = (int)"loading_screen.png";
    name_text[2] = 0;
    *name_text = (int)"loading_screen.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_text, 0);
    if (name_text[2] != 0) {
      operator_delete_array(name_text[1]);
    }
    VCALL(background, QUAD_LOAD_TEXTURE)(background, &file_name, 0);
    old_text = file_name;
    FREE(old_text);
    resume_prompt = ResumePrompt_Create(NULL);
    GetApp()->game->screens->resume_prompt = resume_prompt;
    *name_text = screen_height * 0x10000;
    Sprite_SetSize(screen->background, 0, 0, screen_width * 0x10000, *name_text);
    if (GetApp()->game->sound != NULL) {
      app3 = GetApp();
      VCALL(app3->game->sound, SOUND_STOP)(app3->game->sound);
    }
    Game_SetState((GameState *)GetApp()->game, 0);
    screen->unknown_10 = 0;
    screen->frame_count = 0;
    LoadingScreen_ShowTip(screen, screen_width);
  }
  return screen;
}

int LoadingScreen_Draw(LoadingScreen *screen) {
  char loading_text[40];
  App *app;
  App *app2;
  int screen_width;
  int dots;
  App *app3;
  int screen_height;
  App *app4;
  int engine_width;
  App *app5;
  int quote_height;
  App *app6;
  int author_height_1;
  App *app7;
  int author_height_2;
  App *app8;
  int author_height_3;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  app2 = GetApp();
  screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  Sprite_Render(screen->background, 0);
  if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 1) {
    TextDrawer_DrawText(GetApp()->game->text, "WELCOME TO RAPTURE", 0, 70, 13, 1);
  }
  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3) {
    TextDrawer_DrawText(GetApp()->game->text, "MEDICAL PAVILION", 0, 70, 13, 1);
  }
  if (GetApp()->game->level_number == 4 || GetApp()->game->level_number == 5) {
    TextDrawer_DrawText(GetApp()->game->text, "NEPTUNE'S BOUNTY", 0, 70, 13, 1);
  }
  if (GetApp()->game->level_number == 6) {
    TextDrawer_DrawText(GetApp()->game->text, "SMUGGLER'S HIDEOUT", 0, 70, 13, 1);
  }
  dots = screen->frame_count + 1;
  screen->frame_count = dots;
  switch (dots % 5) {
  default:
    break;
  case 0:
    SPRINTF(loading_text, "Loading", dots);
    break;
  case 1:
    SPRINTF(loading_text, "Loading.", dots);
    break;
  case 2:
    SPRINTF(loading_text, "Loading..", dots);
    break;
  case 3:
    SPRINTF(loading_text, "Loading...", dots);
    break;
  case 4:
    SPRINTF(loading_text, "Loading....", dots);
    break;
  }
  if (screen->is_tip_ready == 0) {
    LoadingScreen_ShowTip(screen, screen_width);
  }
  app3 = GetApp();
  screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  app4 = GetApp();
  engine_width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, loading_text, (engine_width >> 1) - 16, screen_height - 15, 10, 0);
  app5 = GetApp();
  quote_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  TextDrawer_DrawAllLines(GetApp()->game->text, 10, quote_height - 100, 10, 0);
  if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 1) {
    app6 = GetApp();
    author_height_1 = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, " - Advertisement, SportBoost Gene Tonic", 15, author_height_1 - 66, 10,
                        0);
  }
  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3) {
    app7 = GetApp();
    author_height_2 = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, " - Pablo Navarro", 120, author_height_2 - 56, 10, 0);
  }
  if (GetApp()->game->level_number == 6 || GetApp()->game->level_number == 7) {
    app8 = GetApp();
    author_height_3 = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, " - Security Chief Sullivan", 85, author_height_3 - 50, 10, 0);
  }
  return 1;
}

void LoadingScreen_FinishIfReady(LoadingScreen *screen) {
  if (screen->unknown_10 != 0) {
    Game_ContinueLoading((Game7 *)GetApp()->game);
  }
}

int LoadingScreen_Render(LoadingScreen *screen) {
  if (GetApp()->game->state != 0) {
    return 0;
  }
  LoadingScreen_Draw(screen);
  return 1;
}

void LoadingScreen_ShowTip(LoadingScreen *screen, int unused_value) {
  TextDrawer_SetFontStyle(GetApp()->game->text, 10);
  if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 1) {
    TextDrawer_WrapText(GetApp()->game->text, "You know that nine out of ten ladies prefer the athletic man\?", 230);
  }
  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3) {
    TextDrawer_WrapText(
        GetApp()->game->text,
        "Sure, the boys in Ryan's labs can make it hack-proof. But that don't mean we ain't gonna hack it.", 230);
  }
  if (GetApp()->game->level_number == 4 || GetApp()->game->level_number == 5) {
    TextDrawer_WrapText(GetApp()->game->text, "Upgrade your weapons at a POWER TO THE PEOPLE station.", 230);
  }
  if (GetApp()->game->level_number == 6) {
    TextDrawer_WrapText(
        GetApp()->game->text,
        "Now the eggs are in the scramble. Ryan'll be taking down Fontaine, or Fontaine'll be taking down Ryan.", 230);
  }
  screen->is_tip_ready = 1;
}

int LoadingScreen_Update(LoadingScreen *screen) {
  App *app;
  int screen_width;
  App *app2;
  BrewHelpers *helpers;
  App *app3;
  BrewHelpers *helpers2;
  App *app4;
  BrewHelpers *helpers3;
  App *app5;
  BrewHelpers *helpers4;
  App *app6;
  App *app7;
  App *app8;

  if (GetApp()->game->state == 4) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
    return 0;
  }
  app = GetApp();
  screen_width = VCALL(app->game->renderer, RENDERER_GET_WIDTH)(app->game->renderer);
  screen->unknown_10 = 1;
  if (GetApp()->game->level->state == 27 || GetApp()->game->level->state == 17 || GetApp()->game->level->state == 11 ||
      GetApp()->game->level->state == 7 || (GetApp()->game->level->state == 10 && GetApp()->game->state != 0)) {
    return 0;
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) != 0) {
    helpers = GET_HELPER();
    if (GetApp()->game->level_number >= 7) {
      if (helpers->GetAppInstance()->game->state != 3) {
        app3 = GetApp();
        VCALL(app3->game->input, INPUT_CLEAR_KEY)(app3->game->input, KEY_CLEAR);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      return 0;
    }
    helpers2 = GET_HELPER();
    if (helpers->GetAppInstance()->game->state == 0) {
      if (helpers2->GetAppInstance()->game->state != 3) {
        app4 = GetApp();
        VCALL(app4->game->input, INPUT_CLEAR_ALL_KEYS)(app4->game->input);
      }
      Game_SetState((GameState *)GetApp()->game, 3);
      Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
    } else {
      helpers3 = GET_HELPER();
      if (helpers2->GetAppInstance()->game->is_paused == 0) {
        app5 = helpers3->GetAppInstance();
        VCALL(app5->game->sound, SOUND_STOP)(app5->game->sound);
        helpers4 = GET_HELPER();
        if (GetApp()->game->level->state == 26) {
          if (helpers4->GetAppInstance()->game->state != 3) {
            app6 = GetApp();
            VCALL(app6->game->input, INPUT_CLEAR_KEY)(app6->game->input, KEY_CLEAR);
          }
          Game_SetState((GameState *)GetApp()->game, 3);
        } else if (helpers4->GetAppInstance()->game->level->state != 6 && GetApp()->game->state != 3 &&
                   GetApp()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                   GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                   GetApp()->game->level->state != 29) {
          Level_ChangeState(GetApp()->game->level, 10, 10);
          app7 = GetApp();
          VCALL(app7->game->input, INPUT_CLEAR_ALL_KEYS)(app7->game->input);
        }
      } else {
        Game_SetState((GameState *)helpers3->GetAppInstance()->game, 3);
        Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
        app8 = GetApp();
        VCALL(app8->game->input, INPUT_CLEAR_ALL_KEYS)(app8->game->input);
      }
    }
  }
  if (GetApp()->game->state == 0) {
    if (screen->is_tip_ready == 0) {
      LoadingScreen_ShowTip(screen, screen_width);
    }
  } else if (GetApp()->game->state == 2) {
    screen->is_tip_ready = 0;
  }
  return 1;
}

MethodOffsets2 *LoadingScreen_Destroy(LoadingScreen *screen, int should_free) {
  char message[128];
  App *app;
  TextureManager *textures;
  unsigned int index;
  Slot5 *slot;

  screen->method_table = (MethodOffsets2 *)LoadingScreen_methods;
  Game_SetState((GameState *)GetApp()->game, 4);
  if (GetApp()->game->screens->resume_prompt != NULL) {
    app = GetApp();
    if (app->game->screens->resume_prompt != NULL) {
      ResumePrompt_Destroy(app->game->screens->resume_prompt, 1);
    }
    GetApp()->game->screens->resume_prompt = NULL;
  }
  if (screen->background != NULL) {
    VCALL(screen->background, QUAD_DESTROY)(screen->background, 1);
    screen->background = NULL;
  }
  Screen_DestroyLevel((Screen5 *)GetApp()->game);
  index = 0;
  textures = GetApp()->game->engine->textures;
  for (; *(unsigned int *)&textures->textures.list.items > index; index++) {
    slot = (Slot5 *)(textures->textures.list.methods + index * 4);
    if (slot->cached_texture != NULL) {
      Texture_Destroy(slot->cached_texture, 1);
    }
  }
  textures->textures.list.items.methods = 0;
  SPRINTF(message, "TextureManager heap used %d \r\n", textures->total_bytes);
  Log_Print((Log *)AT(int, textures->engine, 12), message, 0);
  textures->total_bytes = 0;
  AnimationManager_DeleteAll(GetApp()->game->engine->animations);
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (should_free != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

MapScreen *MapScreen_Create(MapScreen *map_screen) {
  int file_name;
  int work[2];
  Vec3 *centre;
  Engine *engine;
  int zero;
  Quad *banner;
  int old_name;
  App *app;
  int banner_width;
  Quad *footer;
  int old_name2;
  App *app2;
  int footer_width;
  App *app3;
  Quad *player_marker;
  int old_name3;
  FirstMarker *first_marker;
  int old_name4;
  SecondMarker *second_marker;
  int old_name5;
  ThirdMarker *third_marker;
  int old_name6;
  FourthMarker *fourth_marker;
  int old_name7;
  int screen_width;

  if (map_screen == NULL) {
    map_screen = (MapScreen *)operator_new(120);
  }
  if (map_screen != NULL) {
    centre = &map_screen->centre;
    engine = GetApp()->engine;
    zero = 0;
    map_screen->arrow_frame = 0;
    map_screen->zoom = 1;
    map_screen->marker_size = 256;
    banner = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
    map_screen->top_banner = banner;
    String_CreateLimited2_2((String *)&file_name, "pop_up_map.png", NULL);
    VCALL(banner, QUAD_LOAD_TEXTURE)(banner, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    app = GetApp();
    banner_width = VCALL(app->game->engine->renderer, RENDERER_GET_WIDTH)(app->game->engine->renderer);
    *work = 0x2a0000;
    Sprite_SetSize(map_screen->top_banner, 0, 0, banner_width * 0x10000, *work);
    *work = 0xf20000;
    Sprite_SetTextureRect(map_screen->top_banner, 0, 0xc80000, 0x1000000, *work);
    Sprite_SetPosition(map_screen->top_banner, 0, 0);
    map_screen->top_banner->is_blended = 1;
    map_screen->top_banner->blend_mode = 1;
    footer = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
    map_screen->bottom_banner = footer;
    String_CreateLimited2_2((String *)&file_name, "pop_up_map.png", NULL);
    VCALL(footer, QUAD_LOAD_TEXTURE)(footer, &file_name, 1);
    old_name2 = file_name;
    FREE(old_name2);
    app2 = GetApp();
    footer_width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
    *work = 0xa0000;
    Sprite_SetSize(map_screen->bottom_banner, 0, 0, footer_width * 0x10000, *work);
    *work = 0xff0000;
    Sprite_SetTextureRect(map_screen->bottom_banner, 0, 0xf50000, 0x1000000, *work);
    app3 = GetApp();
    Sprite_SetPosition(map_screen->bottom_banner, 0,
                       (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 22)
                           << 16);
    map_screen->bottom_banner->is_blended = 1;
    map_screen->bottom_banner->blend_mode = 1;
    player_marker = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
    map_screen->player_marker = player_marker;
    String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
    VCALL(player_marker, QUAD_LOAD_TEXTURE)(player_marker, &file_name, 1);
    old_name3 = file_name;
    FREE(old_name3);
    *work = 0x70000;
    Sprite_SetSize(map_screen->player_marker, 0, 0, 0x70000, *work);
    *work = 0x6f0000;
    Sprite_SetTextureRect(map_screen->player_marker, 0x1c0000, 0x680000, 0x230000, *work);
    map_screen->player_marker->is_blended = 1;
    map_screen->player_marker->blend_mode = 1;
    first_marker = (FirstMarker *)Sprite_Create(NULL, engine);
    map_screen->first_marker = first_marker;
    String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
    VCALL(first_marker, 12)(first_marker, &file_name, 1);
    old_name4 = file_name;
    FREE(old_name4);
    *work = 0x20000;
    Sprite_SetSize((Quad *)map_screen->first_marker, 0, 0, 0x20000, *work);
    *work = 0x7a0000;
    Sprite_SetTextureRect((Quad *)map_screen->first_marker, 0x250000, 0x780000, 0x270000, *work);
    map_screen->first_marker->unknown_b8 = 1;
    map_screen->first_marker->unknown_bc = 1;
    second_marker = (SecondMarker *)Sprite_Create(NULL, engine);
    map_screen->second_marker = second_marker;
    String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
    VCALL(second_marker, 12)(second_marker, &file_name, 1);
    old_name5 = file_name;
    FREE(old_name5);
    *work = 0x40000;
    Sprite_SetSize((Quad *)map_screen->second_marker, 0, 0, 0x40000, *work);
    *work = 0x800000;
    Sprite_SetTextureRect((Quad *)map_screen->second_marker, 0x240000, 0x7c0000, 0x280000, *work);
    map_screen->second_marker->unknown_b8 = 1;
    map_screen->second_marker->unknown_bc = 1;
    third_marker = (ThirdMarker *)Sprite_Create(NULL, engine);
    map_screen->third_marker = third_marker;
    String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
    VCALL(third_marker, 12)(third_marker, &file_name, 1);
    old_name6 = file_name;
    FREE(old_name6);
    *work = 0x60000;
    Sprite_SetSize((Quad *)map_screen->third_marker, 0, 0, 0x60000, *work);
    *work = 0x880000;
    Sprite_SetTextureRect((Quad *)map_screen->third_marker, 0x240000, 0x820000, 0x2a0000, *work);
    map_screen->third_marker->unknown_b8 = 1;
    map_screen->third_marker->unknown_bc = 1;
    fourth_marker = (FourthMarker *)Sprite_Create(NULL, engine);
    map_screen->fourth_marker = fourth_marker;
    String_CreateLimited3((String *)&file_name, "radio_msg_map_menu.png", NULL);
    VCALL(fourth_marker, 12)(fourth_marker, &file_name, 1);
    old_name7 = file_name;
    FREE(old_name7);
    *work = 0x80000;
    Sprite_SetSize((Quad *)map_screen->fourth_marker, 0, 0, 0x80000, *work);
    *work = 0x940000;
    Sprite_SetTextureRect((Quad *)map_screen->fourth_marker, 0x240000, 0x8c0000, 0x2c0000, *work);
    map_screen->fourth_marker->unknown_b8 = 1;
    map_screen->fourth_marker->unknown_bc = 1;
    map_screen->shade = Quad_Create(NULL, GetApp()->game->engine);
    map_screen->help_x = 28;
    map_screen->help_y = 190;
    screen_width = VCALL(engine->renderer, RENDERER_GET_WIDTH)(engine->renderer);
    work[1] = VCALL(engine->renderer, RENDERER_GET_HEIGHT)(engine->renderer) * 0x10000;
    file_name = zero;
    *work = screen_width * 0x10000;
    Vec3_Copy((Vec3 *)map_screen, (Vec3 *)work);
    Vec3_Scale((Vec3 *)work, (Vec3 *)map_screen, 32768);
    Vec3_Copy(centre, (Vec3 *)work);
    map_screen->visible = 1;
  }
  return map_screen;
}

void MapScreen_AdvanceArrowFrame(MapScreen *map_screen) {
  map_screen->arrow_frame = *(unsigned short *)&map_screen->arrow_frame + 1;
  if (*(unsigned short *)&map_screen->arrow_frame == 4) {
    map_screen->arrow_frame = 1;
  }
}

void MapScreen_LoadMapImage(MapScreen *map_screen, unsigned int level_index, int unused) {
  int file_name;
  int name_parts[3];
  Engine *engine;
  Quad *map_sprite;
  int old_name;
  Quad *map_sprite2;
  int old_name2;
  Quad *map_sprite3;
  int old_name3;
  Quad *map_sprite4;
  int old_name4;
  Quad *map_sprite5;
  int old_name5;
  Quad *map_sprite6;
  int old_name6;
  Quad *map_sprite7;
  int old_name7;

  engine = GetApp()->engine;
  if (map_screen->map_sprite != NULL) {
    map_screen->map_sprite = NULL;
  }
  map_screen->map_sprite = (Quad *)Sprite_Create(NULL, engine);
  switch (level_index) {
  default:
    break;
  case 0:
    map_sprite7 = map_screen->map_sprite;
    String_CreateLimited((String *)&file_name, "level_1a.png", NULL);
    VCALL(map_sprite7, QUAD_LOAD_TEXTURE)(map_sprite7, &file_name, 1);
    old_name7 = file_name;
    FREE(old_name7);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  case 1:
    map_sprite6 = map_screen->map_sprite;
    String_CreateLimited((String *)&file_name, "level_1b.png", NULL);
    VCALL(map_sprite6, QUAD_LOAD_TEXTURE)(map_sprite6, &file_name, 1);
    old_name6 = file_name;
    FREE(old_name6);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  case 2:
    map_sprite5 = map_screen->map_sprite;
    String_CreateLimited((String *)&file_name, "level_2a.png", NULL);
    VCALL(map_sprite5, QUAD_LOAD_TEXTURE)(map_sprite5, &file_name, 1);
    old_name5 = file_name;
    FREE(old_name5);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  case 3:
    map_sprite4 = map_screen->map_sprite;
    String_CreateLimited((String *)&file_name, "level_2b.png", NULL);
    VCALL(map_sprite4, QUAD_LOAD_TEXTURE)(map_sprite4, &file_name, 1);
    old_name4 = file_name;
    FREE(old_name4);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  case 4:
    map_sprite3 = map_screen->map_sprite;
    String_CreateLimited((String *)&file_name, "level_3a.png", NULL);
    VCALL(map_sprite3, QUAD_LOAD_TEXTURE)(map_sprite3, &file_name, 1);
    old_name3 = file_name;
    FREE(old_name3);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  case 5:
    map_sprite2 = map_screen->map_sprite;
    String_CreateLimited((String *)&file_name, "level_3b.png", NULL);
    VCALL(map_sprite2, QUAD_LOAD_TEXTURE)(map_sprite2, &file_name, 1);
    old_name2 = file_name;
    FREE(old_name2);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  case 6:
    map_sprite = map_screen->map_sprite;
    file_name = 0;
    name_parts[1] = (int)"level_4.png";
    name_parts[2] = 0;
    *name_parts = (int)"level_4.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(map_sprite, QUAD_LOAD_TEXTURE)(map_sprite, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
    break;
  }
  map_screen->map_sprite->is_blended = 1;
  map_screen->map_sprite->blend_mode = 1;
}

void MapScreen_Open(MapScreen *map_screen, unsigned int level_index) {
  Vec3 offset;
  Vec3 *origin;
  BrewHelpers *helpers;
  int *sector_list;
  short route;
  int index;
  unsigned short route_id;
  int origin_y;
  int player_y;
  int origin_z;
  int player_z;
  short marker_size;
  int top;
  int x;
  short size;

  origin = &map_screen->player_offset;
  helpers = GET_HELPER();
  if (GetApp()->game->water_sectors.count == 0) {
    sector_list = (int *)&helpers->GetAppInstance()->game->sectors;
  } else {
    sector_list = (int *)&helpers->GetAppInstance()->game->water_sectors;
  }
  Vec3_Copy(origin, (Vec3 *)(*(int *)sector_list[1] + 768));
  if (GetApp()->game->level->player->guide_arrow != NULL) {
    index = 0;
    route = GetApp()->game->level->player->guide_arrow->route;
    do {
      route_id = *(short *)((int)GetApp()->game->level->loader + index * 2 + 876);
      if (route_id == *(unsigned short *)((int)GetApp()->game->level->player->guide_arrow + route * 28 + 158)) {
        break;
      }
      index = (short)(index + 1);
    } while (index < 15);
    Vec3_Copy(&map_screen->target_offset, (Vec3 *)((int)GetApp()->game->level->loader + index * 12 + 696));
  }
  origin_y = map_screen->player_offset.y;
  player_y = map_screen->centre.y;
  origin_z = map_screen->player_offset.z;
  player_z = map_screen->centre.z;
  offset.x = map_screen->centre.x - map_screen->player_offset.x;
  offset.y = player_y - origin_y;
  offset.z = player_z - origin_z;
  Vec3_Copy(&map_screen->map_position, &offset);
  if (level_index <= 6) {
    size = 256;
    switch (level_index) {
    case 0:
      size = 160;
      break;
    case 1:
      size = 255;
      break;
    case 2:
      size = 170;
      break;
    case 3:
      size = 218;
      break;
    case 4:
      size = 208;
      break;
    case 5:
      size = 206;
    case 6:
      break;
    }
  } else {
    size = 256;
  }
  map_screen->marker_size = size;
  marker_size = map_screen->marker_size;
  top = 42 - (marker_size + 46);
  map_screen->zoom_base = top + 256;
  map_screen->zoomed_top_limit = 42 - (marker_size * 2 + 46) + 256;
  if (map_screen->map_position.x > 0xb0000) {
    x = 0xb0000;
    map_screen->map_position.x = x;
  } else if (map_screen->map_position.x < -1572864) {
    x = -1572864;
    map_screen->map_position.x = x;
  }
  if (map_screen->map_position.y < (short)(top + 256) * 0x10000) {
    map_screen->map_position.y = (short)(top + 256) * 0x10000;
  }
  if (map_screen->map_position.y > 0x1e0000) {
    map_screen->map_position.y = 0x1e0000;
  }
  MapScreen_LoadMapImage(map_screen, level_index, 46);
  map_screen->level_index = (signed char)level_index;
  map_screen->visible = 1;
}

int MapScreen_Render(MapScreen *map_screen) {
  Vec3 top_left;
  Vec3 bottom_left;
  Vec3 top_right;
  Vec3 bottom_right;
  BrewHelpers *helpers;
  LevelView *level_number;
  int y;
  char *marker_y;
  int x;
  CameraNode *marker_x;
  int frame;
  int frame_offset;
  char *arrow_y;
  CameraNode *arrow_x;
  LevelView *zoomed_level_number;
  int zoomed_y;
  char *zoomed_marker_y;
  int zoomed_x;
  CameraNode *zoomed_marker_x;
  App *app;
  int close_height;
  App *app2;
  int close_width;
  App *app3;
  int legend_height;
  App *app4;
  int legend_width;
  App *app5;
  int legend_x;

  if (map_screen->visible != 0) {
    Sprite_SetPosition(map_screen->map_sprite, map_screen->map_position.x, map_screen->map_position.y);
    Sprite_Render(map_screen->map_sprite, 0);
    MapScreen_AdvanceArrowFrame(map_screen);
    helpers = GET_HELPER();
    if (*(unsigned short *)&map_screen->zoom == 1) {
      level_number = (LevelView *)helpers->GetAppInstance()->game->level_number;
      y = map_screen->map_position.y;
      x = map_screen->map_position.x;
      if (level_number != NULL) {
        marker_y = (char *)(y + map_screen->target_offset.y);
        marker_x = (CameraNode *)(x + map_screen->target_offset.x);
      } else {
        marker_y = (char *)(y + 0x6e0000);
        marker_x = (CameraNode *)(x + 0x190000);
      }
      Sprite_SetPosition(map_screen->player_marker, (int)marker_x, (int)marker_y);
      frame = map_screen->arrow_frame;
      frame_offset = frame - 1;
      arrow_y = (char *)(map_screen->map_position.y + map_screen->player_offset.y - frame_offset * 0x10000);
      arrow_x = (CameraNode *)(map_screen->map_position.x + map_screen->player_offset.x);
    } else {
      zoomed_level_number = (LevelView *)helpers->GetAppInstance()->game->level_number;
      zoomed_y = map_screen->map_position.y;
      zoomed_x = map_screen->map_position.x;
      if (zoomed_level_number != NULL) {
        zoomed_marker_y = (char *)(zoomed_y + map_screen->target_offset.y * 2);
        zoomed_marker_x = (CameraNode *)(zoomed_x + map_screen->target_offset.x * 2);
      } else {
        zoomed_marker_y = (char *)(zoomed_y + 0xdc0000);
        zoomed_marker_x = (CameraNode *)(zoomed_x + 0x320000);
      }
      Sprite_SetPosition(map_screen->player_marker, (int)zoomed_marker_x, (int)zoomed_marker_y);
      frame = map_screen->arrow_frame;
      frame_offset = frame - 1;
      arrow_y = (char *)(map_screen->map_position.y + map_screen->player_offset.y * 2 - frame_offset * 0x10000);
      arrow_x = (CameraNode *)(map_screen->map_position.x + map_screen->player_offset.x * 2);
    }
    Sprite_SetPosition((Quad *)*(int *)((int)map_screen + frame * 4 + 84), (int)arrow_x - frame_offset * 0x10000,
                       (int)arrow_y);
    Sprite_Render((Quad *)*(int *)((int)map_screen + map_screen->arrow_frame * 4 + 84), 0);
    Sprite_Render(map_screen->player_marker, 0);
    Sprite_Render(map_screen->top_banner, 0);
    top_left.x = 0;
    top_left.y = 0xf00000;
    top_left.z = 0;
    bottom_left.x = 0;
    bottom_left.y = 0x12c0000;
    bottom_left.z = 0;
    top_right.x = 0x1000000;
    top_right.y = 0xf00000;
    bottom_right.x = 0x1000000;
    bottom_right.y = 0x12c0000;
    top_right.z = 0;
    bottom_right.z = 0;
    Quad_SetCorners(map_screen->shade, &top_left, &bottom_left, &top_right, &bottom_right);
    Quad_SetColour(map_screen->shade, 1, 1, 1, 1);
    VCALL(map_screen->shade, QUAD_RENDER)(map_screen->shade);
    Sprite_Render(map_screen->bottom_banner, 0);
    Sprite_Render((Quad *)GetApp()->game->level->pause_menu->radio_icon, 0);
    TextDrawer_DrawText(GetApp()->game->text, "Use the 2, 4, 6, 8 keys to move up, left,", map_screen->help_x - 15,
                        map_screen->help_y + 55, 10, 0);
    TextDrawer_DrawText(GetApp()->game->text, "right and down respectively to explore the", map_screen->help_x - 15,
                        map_screen->help_y + 65, 10, 0);
    TextDrawer_DrawText(GetApp()->game->text, "map. Use 0 key to zoom in and out.", map_screen->help_x - 15,
                        map_screen->help_y + 75, 10, 0);
    TextDrawer_DrawText(GetApp()->game->text, "MAP", 44, 17, 15, 0);
    app = GetApp();
    close_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
    app2 = GetApp();
    close_width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "CLOSE (RSK)", close_width - 75, close_height - 12, 10, 0);
    app3 = GetApp();
    legend_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
    app4 = GetApp();
    legend_width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
    app5 = GetApp();
    legend_x = legend_width - VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer) + 2;
    TextDrawer_DrawText(GetApp()->game->text, "LEGEND (LSK)", legend_x, legend_height - 12, 10, 0);
  }
  return 1;
}

int MapScreen_Update(MapScreen *map_screen, int elapsed) {
  Vec3 *origin;
  BrewHelpers *helpers;
  int *sector_list;
  short route;
  int index;
  unsigned short route_id;
  App *app;
  int zoomed_y;
  unsigned int zoom_delta;
  unsigned short zoom_base;
  App *app2;
  int scroll_y;
  signed char at_bottom;
  App *app3;
  unsigned short top_limit;
  int up_scroll_y;
  App *app4;
  int scroll_x;
  signed char at_right;
  App *app5;
  App *app6;
  int zoomed_scroll_y;
  signed char zoomed_at_bottom;
  App *app7;
  unsigned short zoomed_top_limit;
  int zoomed_up_scroll_y;
  App *app8;
  int zoomed_right_x;
  App *app9;
  int zoomed_scroll_x;
  signed char zoomed_at_left;
  App *app10;

  origin = &map_screen->player_offset;
  helpers = GET_HELPER();
  if (GetApp()->game->water_sectors.count == 0) {
    sector_list = (int *)&helpers->GetAppInstance()->game->sectors;
  } else {
    sector_list = (int *)&helpers->GetAppInstance()->game->water_sectors;
  }
  Vec3_Copy(origin, (Vec3 *)(*(int *)sector_list[1] + 768));
  if (GetApp()->game->level->player->guide_arrow != NULL) {
    index = 0;
    route = GetApp()->game->level->player->guide_arrow->route;
    do {
      route_id = *(short *)((int)GetApp()->game->level->loader + index * 2 + 876);
      if (route_id == *(unsigned short *)((int)GetApp()->game->level->player->guide_arrow + route * 28 + 158)) {
        break;
      }
      index = (short)(index + 1);
    } while (index < 15);
    Vec3_Copy(&map_screen->target_offset, (Vec3 *)((int)GetApp()->game->level->loader + index * 12 + 696));
  }
  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_0) != 0) {
    if (*(unsigned short *)&map_screen->zoom == 1) {
      map_screen->zoom = 2;
      Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x2000000, 0x2000000);
      map_screen->map_position.x = -9437184;
      if (map_screen->map_position.y != map_screen->zoom_base * 0x10000) {
        zoomed_y = ((map_screen->map_position.y >> 16) - map_screen->zoom_base) * 2 +
                   *(unsigned short *)&map_screen->zoomed_top_limit;
      } else {
        zoomed_y = *(unsigned short *)&map_screen->zoomed_top_limit;
      }
      map_screen->map_position.y = zoomed_y * 0x10000;
    } else {
      map_screen->zoom = 1;
      Sprite_SetSize(map_screen->map_sprite, 0, 0, 0x1000000, 0x1000000);
      map_screen->map_position.x = 0xb0000;
      if (map_screen->level_index == 0) {
        map_screen->map_position.y = 0x1e0000;
      } else {
        if (map_screen->map_position.y != map_screen->zoomed_top_limit * 0x10000) {
          zoom_delta = (map_screen->map_position.y >> 16) - map_screen->zoomed_top_limit;
          zoom_base = map_screen->zoom_base;
          zoomed_y = zoom_base + ((int)(zoom_delta + (zoom_delta >> 31)) >> 1);
        } else {
          zoomed_y = *(unsigned short *)&map_screen->zoom_base;
        }
        map_screen->map_position.y = zoomed_y * 0x10000;
      }
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_0);
  }
  if (map_screen->visible != 0) {
    if (*(unsigned short *)&map_screen->zoom == 1) {
      app2 = GetApp();
      scroll_y = VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_2);
      at_bottom = scroll_y >= 0;
      if (scroll_y != 0) {
        scroll_y = map_screen->map_position.y;
        at_bottom = scroll_y >= 0x1e0000;
      }
      if (!at_bottom) {
        map_screen->map_position.y = scroll_y + 0x60000;
      }
      app3 = GetApp();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_8) != 0) {
        top_limit = map_screen->zoom_base;
        up_scroll_y = map_screen->map_position.y;
        if (up_scroll_y > top_limit * 0x10000) {
          map_screen->map_position.y = up_scroll_y - 0x60000;
        }
      }
      app4 = GetApp();
      scroll_x = VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_4);
      at_right = scroll_x >= 0;
      if (scroll_x != 0) {
        scroll_x = map_screen->map_position.x;
        at_right = scroll_x >= 0xb0000;
      }
      if (!at_right) {
        map_screen->map_position.x = scroll_x + 0x60000;
      }
      app5 = GetApp();
      if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_6) != 0) {
        if (map_screen->map_position.x > -1572864) {
          map_screen->map_position.x -= 0x60000;
        } else {
        clamp_left:;
          if (map_screen->map_position.x < -1572864) {
            map_screen->map_position.x = -1572864;
          }
          goto clamp_vertical;
        }
      }
      if (map_screen->map_position.x > 0xb0000) {
        map_screen->map_position.x = 0xb0000;
      } else {
        goto clamp_left;
      }
    clamp_vertical:;
      if (map_screen->map_position.y < map_screen->zoom_base * 0x10000) {
        map_screen->map_position.y = map_screen->zoom_base * 0x10000;
      }
      if (map_screen->map_position.y > 0x1e0000) {
        map_screen->map_position.y = 0x1e0000;
      }
    } else if (*(unsigned short *)&map_screen->zoom == 2) {
      app6 = GetApp();
      zoomed_scroll_y = VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_2);
      zoomed_at_bottom = zoomed_scroll_y >= 0;
      if (zoomed_scroll_y != 0) {
        zoomed_scroll_y = map_screen->map_position.y;
        zoomed_at_bottom = zoomed_scroll_y >= 0x1e0000;
      }
      if (!zoomed_at_bottom) {
        map_screen->map_position.y = zoomed_scroll_y + 0x60000;
      }
      app7 = GetApp();
      if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_8) != 0) {
        zoomed_top_limit = map_screen->zoomed_top_limit;
        zoomed_up_scroll_y = map_screen->map_position.y;
        if (zoomed_up_scroll_y > zoomed_top_limit * 0x10000) {
          map_screen->map_position.y = zoomed_up_scroll_y - 0x60000;
        }
      }
      app8 = GetApp();
      if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_6) != 0) {
        zoomed_right_x = map_screen->map_position.x;
        if (zoomed_right_x > -18350080) {
          map_screen->map_position.x = zoomed_right_x - 0x60000;
        }
      }
      app9 = GetApp();
      zoomed_scroll_x = VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_4);
      zoomed_at_left = zoomed_scroll_x >= 0;
      if (zoomed_scroll_x != 0) {
        zoomed_scroll_x = map_screen->map_position.x;
        zoomed_at_left = zoomed_scroll_x >= 0xb0000;
      }
      if (!zoomed_at_left) {
        map_screen->map_position.x = zoomed_scroll_x + 0x60000;
      }
      if (map_screen->map_position.x > 0xb0000) {
        map_screen->map_position.x = 0xb0000;
      } else if (map_screen->map_position.x < -18350080) {
        map_screen->map_position.x = -18350080;
      }
      if (map_screen->map_position.y < map_screen->zoomed_top_limit * 0x10000) {
        map_screen->map_position.y = map_screen->zoomed_top_limit * 0x10000;
      }
      if (map_screen->map_position.y > 0x1e0000) {
        map_screen->map_position.y = 0x1e0000;
      }
    }
  }
  app10 = GetApp();
  if (VCALL(app10->game->input, INPUT_IS_KEY_DOWN)(app10->game->input, KEY_SOFT_LEFT) != 0) {
    GetApp()->game->level->pause_menu->page = 27;
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_LEFT);
  }
  return 1;
}

int *MapScreen_Destroy(MapScreen *map_screen, int free_memory) {
  int marker_index;
  Slot2 *slot;
  int *marker;
  int *doomed;

  if (map_screen->map_sprite != NULL) {
    VCALL(map_screen->map_sprite, QUAD_DESTROY)(map_screen->map_sprite, 1);
    map_screen->map_sprite = NULL;
  }
  if (map_screen->top_banner != NULL) {
    VCALL(map_screen->top_banner, QUAD_DESTROY)(map_screen->top_banner, 1);
    map_screen->top_banner = NULL;
  }
  if (map_screen->bottom_banner != NULL) {
    VCALL(map_screen->bottom_banner, QUAD_DESTROY)(map_screen->bottom_banner, 1);
    map_screen->bottom_banner = NULL;
  }
  if (map_screen->unknown_68 != NULL) {
    VCALL(map_screen->unknown_68, OBJECT_DESTROY)(map_screen->unknown_68, 1);
    map_screen->unknown_68 = NULL;
  }
  if (map_screen->shade != NULL) {
    VCALL(map_screen->shade, QUAD_DESTROY)(map_screen->shade, 1);
    map_screen->shade = NULL;
  }
  if (map_screen->player_marker != NULL) {
    VCALL(map_screen->player_marker, QUAD_DESTROY)(map_screen->player_marker, 1);
    map_screen->player_marker = NULL;
  }
  marker_index = 0;
  do {
    slot = (Slot2 *)((int)map_screen + marker_index * 4);
    marker = (int *)slot->effect_slot.unknown_0;
    if (marker != NULL) {
      doomed = marker;
      marker = (int *)VCALL(doomed, OBJECT_DESTROY)(doomed, 1);
      slot->effect_slot.unknown_0 = 0;
    }
    marker_index++;
  } while (marker_index < 4);
  if (free_memory != 0) {
    return (int *)operator_delete((int)map_screen);
  }
  return marker;
}

MainMenuScreen *MainMenuScreen_Create(MainMenuScreen *menu) {
  if (menu == NULL) {
    menu = (MainMenuScreen *)operator_new(24);
    if (menu == NULL) {
      menu = NULL;
      return menu;
    }
  }
  menu->method_table = (MethodOffsets2 *)MainMenuScreen_methods;
  MainMenuScreen_Initialise(menu);
  menu->unknown_c = 0;
  menu->unknown_e = 0;
  return menu;
}

void MainMenuScreen_ContinueGame(MainMenuScreen *menu) {
  int header[25];
  int file_name;
  App *app;
  int *files;
  int file;
  int old_text;
  App *app2;
  App *app3;
  int *save_files;
  short level_number;
  App *app4;
  LevelView *level;

  if (GetApp()->game->state != 2) {
    app = GetApp();
    VCALL(app->game->input, INPUT_CLEAR_ALL_KEYS)(app->game->input);
  }
  files = GetApp()->game->engine->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
  old_text = file_name;
  FREE(old_text);
  app2 = GetApp();
  VCALL(app2->game->engine->files, FILE_SEEK)(app2->game->engine->files, file, 0, 20000);
  app3 = GetApp();
  VCALL(app3->game->engine->files, FILE_READ)(app3->game->engine->files, file, header, 100);
  save_files = GetApp()->game->engine->files;
  VCALL(save_files, 24)(save_files, file, &GetApp()->game->save->offset_8, 1432);
  if (file != 0) {
    level_number = GetApp()->game->save->level_number;
    GetApp()->game->level_number = level_number;
    GetApp();
    GetApp()->game->unknown_228 = 1;
    GetApp()->game->unknown_230 = 1;
  }
  app4 = GetApp();
  VCALL(app4->game->engine->files, FILE_CLOSE)(app4->game->engine->files, file);
  if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
    if (GetApp()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
        GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
        GetApp()->game->level->state != 29) {
      GetApp()->game->level->is_first_choice = 1;
      level = GetApp()->game->level;
      GetApp();
      Level_ChangeState(level, 26, 10);
      ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
      Game_SetState((GameState *)GetApp()->game, 2);
    }
  } else {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
  }
}

void MainMenuScreen_Initialise(MainMenuScreen *menu) {
  char header[12];
  int file_name;
  int name_parts[3];
  int *files;
  int file;
  int old_text;
  App *app;
  App *app2;
  App *app3;
  int *read_files;
  int read_file;
  int old_read_text;
  App *app4;
  App *app5;
  BrewHelpers *helpers;
  App *app6;
  BrewHelpers *helpers2;
  App *app7;
  App *app8;
  BrewHelpers *helpers3;
  Engine *engine;
  TexturedQuad *background;
  int old_sprite_name;
  short continue_choice;
  short new_choice;

  files = GetApp()->game->engine->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(files, FILE_OPEN)(files, &file_name, 2);
  old_text = file_name;
  FREE(old_text);
  if (file != 0) {
    app = GetApp();
    VCALL(app->game->engine->files, FILE_SEEK)(app->game->engine->files, file, 0, 30);
    app2 = GetApp();
    VCALL(app2->game->engine->files, FILE_READ)(app2->game->engine->files, file, header, 10);
    if (STRCMP(header, "SAVED") == 0) {
      menu->has_save = 1;
    } else {
      menu->has_save = 0;
    }
    app3 = GetApp();
    VCALL(app3->game->engine->files, FILE_CLOSE)(app3->game->engine->files, file);
  }
  read_files = GetApp()->game->engine->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  read_file = VCALL(read_files, 4)(read_files, &file_name, 1);
  old_read_text = file_name;
  FREE(old_read_text);
  if (read_file != 0) {
    app4 = GetApp();
    VCALL(app4->game->engine->files, FILE_READ)(app4->game->engine->files, read_file, header, 10);
    if (STRCMP(header, "CONTINUE") == 0) {
      menu->can_continue = 1;
    } else {
      menu->can_continue = 0;
    }
    app5 = GetApp();
    VCALL(app5->game->engine->files, FILE_CLOSE)(app5->game->engine->files, read_file);
  }
  helpers = GET_HELPER();
  if (menu->can_continue != 0) {
    app6 = helpers->GetAppInstance();
    if (VCALL(app6->game->input, INPUT_GET_LAST_KEY)(app6->game->input) - 57344 != 53) {
      helpers2 = GET_HELPER();
      if (menu->has_save != 0) {
        switch (helpers2->GetAppInstance()->game->screens->current_screen - 5) {
        default:
          menu->selected_item = 0;
          break;
        case 11:
          menu->unknown_9 = 2;
          menu->selected_item = 2;
          break;
        case 5:
        choose_fourth:;
          continue_choice = 4;
          menu->selected_item = continue_choice;
          break;
        case 0:
          continue_choice = 6;
          menu->selected_item = continue_choice;
          break;
        case 6:
          menu->selected_item = 3;
          break;
        case 7:
          menu->selected_item = 5;
          break;
        case 3:
        case 10:
          menu->selected_item = 1;
          break;
        case 1:
        case 2:
        case 4:
        case 8:
        case 9:
          menu->selected_item = 0;
          break;
        }
      } else {
        switch (helpers2->GetAppInstance()->game->screens->current_screen - 5) {
        case 7:
          goto choose_fourth;
        default:
          menu->selected_item = 0;
          break;
        case 6:
          menu->selected_item = 2;
          break;
        case 5:
          menu->selected_item = 3;
          break;
        case 0:
          menu->selected_item = 5;
          break;
        case 3:
        case 10:
          menu->selected_item = 1;
          break;
        case 1:
        case 2:
        case 4:
        case 8:
        case 9:
          menu->selected_item = 0;
          break;
        }
      }
    } else {
      menu->selected_item = 0;
    }
    app7 = GetApp();
    VCALL(app7->game->engine->files, FILE_CLOSE)(app7->game->engine->files, read_file);
  } else {
    app8 = helpers->GetAppInstance();
    if (VCALL(app8->game->input, INPUT_GET_LAST_KEY)(app8->game->input) - 57344 != 53) {
      helpers3 = GET_HELPER();
      if (menu->has_save != 0) {
        switch (helpers3->GetAppInstance()->game->screens->current_screen - 5) {
        default:
          menu->selected_item = 1;
          break;
        case 11:
          menu->unknown_9 = 2;
          menu->selected_item = 2;
          break;
        case 5:
        choose_fourth_new:;
          new_choice = 4;
          menu->selected_item = new_choice;
          break;
        case 0:
          new_choice = 6;
          menu->selected_item = new_choice;
          break;
        case 6:
          menu->selected_item = 3;
          break;
        case 7:
          menu->selected_item = 5;
          break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 8:
        case 9:
        case 10:
          menu->selected_item = 1;
          break;
        }
      } else {
        switch (helpers3->GetAppInstance()->game->screens->current_screen - 5) {
        case 7:
          goto choose_fourth_new;
        default:
          menu->selected_item = 1;
          break;
        case 6:
          menu->selected_item = 2;
          break;
        case 5:
          menu->selected_item = 3;
          break;
        case 0:
          menu->selected_item = 5;
          break;
        case 1:
        case 2:
        case 3:
        case 4:
          menu->selected_item = 1;
          break;
        }
      }
    } else {
      menu->selected_item = 1;
    }
  }
  GetApp()->game->screens->radio_sprite->unknown_b8 = 1;
  GetApp()->game->screens->radio_sprite->unknown_bc = 1;
  engine = GetApp()->game->engine;
  background = (TexturedQuad *)operator_new(244);
  if (background != NULL) {
    TexturedQuad_Create(background, engine);
    background->methods = (int)Sprite_methods;
    background->unknown_a4 = 1;
  }
  menu->background = background;
  file_name = 0;
  name_parts[1] = (int)"hack_vm_hp_loot.png";
  name_parts[2] = 0;
  *name_parts = (int)"hack_vm_hp_loot.png";
  String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  VCALL(background, QUAD_LOAD_TEXTURE)(background, &file_name, 0);
  old_sprite_name = file_name;
  FREE(old_sprite_name);
  menu->background->unknown_b8 = 1;
  menu->background->unknown_bc = 1;
}

int MainMenuScreen_Render(MainMenuScreen *menu) {
  BrewHelpers *helpers;
  App *app;
  char *cursor_y;
  App *app2;
  unsigned int screen_width;
  App *app3;
  App *app4;
  App *app5;
  int logo_screen_height;
  App *app6;
  int logo_screen_width;
  App *(*get_app)();
  App *app7;
  int continue_height;
  App *app8;
  int new_game_height;
  App *app9;
  int load_height;
  App *app10;
  int options_y;
  App *app11;
  int about_y;
  App *app12;
  int credits_y;
  App *app13;
  int exit_y;
  App *app14;
  App *app15;
  int unsaved_continue_height;
  App *app16;
  int unsaved_new_game_height;
  App *app17;
  int unsaved_options_height;
  App *app18;
  int unsaved_about_y;
  App *app19;
  int unsaved_credits_y;
  App *app20;
  App *(*new_get_app)();
  App *app21;
  int fresh_new_game_height;
  App *app22;
  int fresh_load_height;
  App *app23;
  int fresh_options_y;
  App *app24;
  int fresh_about_y;
  App *app25;
  int fresh_credits_y;
  App *app26;
  App *app27;
  int first_new_game_height;
  App *app28;
  int first_options_height;
  App *app29;
  int first_about_y;
  App *app30;
  int first_credits_y;
  App *app31;

  Sprite_SetPosition(GetApp()->game->screens->pause_background, 0, 0);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  menu->background->unknown_b8 = 1;
  menu->background->unknown_bc = 1;
  Sprite_SetSize((Quad *)menu->background, 0, 0, 0x5c0000, 0x170000);
  Sprite_SetTextureRect((Quad *)menu->background, 0x10000, 0xb10000, 0x5d0000, 0xc80000);
  helpers = GET_HELPER();
  if (menu->can_continue != 0) {
    app = helpers->GetAppInstance();
    cursor_y = (char *)((VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer) >> 1) +
                            *(unsigned short *)&menu->selected_item * 20 - 46
                        << 16);
    app2 = GetApp();
    screen_width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  } else {
    app3 = helpers->GetAppInstance();
    cursor_y = (char *)((VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) +
                            *(unsigned short *)&menu->selected_item * 20 - 52
                        << 16);
    app4 = GetApp();
    screen_width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  }
  Sprite_SetPosition((Quad *)menu->background, ((int)(screen_width + (screen_width >> 31)) >> 1) - 46 << 16,
                     (int)cursor_y);
  menu->background->unknown_b8 = 1;
  menu->background->unknown_bc = 1;
  Sprite_Render((Quad *)menu->background, 0);
  Sprite_SetSize((Quad *)GetApp()->game->screens->radio_sprite, 0, 0, 0x9c0000, 0x370000);
  Sprite_SetTextureRect((Quad *)GetApp()->game->screens->radio_sprite, 0x620000, 0x690000, 0xfe0000, 0xa00000);
  app5 = GetApp();
  logo_screen_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  logo_screen_width = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  Sprite_SetPosition((Quad *)GetApp()->game->screens->radio_sprite, (logo_screen_width >> 1) - 78 << 16,
                     (logo_screen_height >> 1) - 110 << 16);
  Sprite_Render((Quad *)GetApp()->game->screens->radio_sprite, 0);
  if (menu->can_continue != 0) {
    get_app = GET_HELPER()->GetAppInstance;
    if (menu->has_save != 0) {
      app7 = get_app();
      continue_height = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "CONTINUE", 0, (continue_height >> 1) - 40, 13, 1);
      app8 = GetApp();
      new_game_height = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "NEW GAME", 0, (new_game_height >> 1) - 20, 13, 1);
      app9 = GetApp();
      load_height = VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "LOAD", 0, load_height >> 1, 13, 1);
      app10 = GetApp();
      options_y = (VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer) >> 1) + 20;
      TextDrawer_DrawText(GetApp()->game->text, "OPTIONS", 0, options_y, 13, 1);
      app11 = GetApp();
      about_y = (VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer) >> 1) + 40;
      TextDrawer_DrawText(GetApp()->game->text, "ABOUT", 0, about_y, 13, 1);
      app12 = GetApp();
      credits_y = (VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer) >> 1) + 60;
      TextDrawer_DrawText(GetApp()->game->text, "CREDITS", 0, credits_y, 13, 1);
      app13 = GetApp();
      exit_y = (VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer) >> 1) + 80;
      app14 = GetApp();
    } else {
      app15 = get_app();
      unsaved_continue_height =
          VCALL(app15->game->engine->renderer, RENDERER_GET_HEIGHT)(app15->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "CONTINUE", 0, (unsaved_continue_height >> 1) - 40, 13, 1);
      app16 = GetApp();
      unsaved_new_game_height =
          VCALL(app16->game->engine->renderer, RENDERER_GET_HEIGHT)(app16->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "NEW GAME", 0, (unsaved_new_game_height >> 1) - 20, 13, 1);
      app17 = GetApp();
      unsaved_options_height = VCALL(app17->game->engine->renderer, RENDERER_GET_HEIGHT)(app17->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "OPTIONS", 0, unsaved_options_height >> 1, 13, 1);
      app18 = GetApp();
      unsaved_about_y =
          (VCALL(app18->game->engine->renderer, RENDERER_GET_HEIGHT)(app18->game->engine->renderer) >> 1) + 20;
      TextDrawer_DrawText(GetApp()->game->text, "ABOUT", 0, unsaved_about_y, 13, 1);
      app19 = GetApp();
      unsaved_credits_y =
          (VCALL(app19->game->engine->renderer, RENDERER_GET_HEIGHT)(app19->game->engine->renderer) >> 1) + 40;
      TextDrawer_DrawText(GetApp()->game->text, "CREDITS", 0, unsaved_credits_y, 13, 1);
      app20 = GetApp();
      exit_y = (VCALL(app20->game->engine->renderer, RENDERER_GET_HEIGHT)(app20->game->engine->renderer) >> 1) + 60;
      app14 = GetApp();
    }
  } else {
    new_get_app = GET_HELPER()->GetAppInstance;
    if (menu->has_save != 0) {
      app21 = new_get_app();
      fresh_new_game_height = VCALL(app21->game->engine->renderer, RENDERER_GET_HEIGHT)(app21->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "NEW GAME", 0, (fresh_new_game_height >> 1) - 25, 13, 1);
      app22 = GetApp();
      fresh_load_height = VCALL(app22->game->engine->renderer, RENDERER_GET_HEIGHT)(app22->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "LOAD", 0, (fresh_load_height >> 1) - 5, 13, 1);
      app23 = GetApp();
      fresh_options_y =
          (VCALL(app23->game->engine->renderer, RENDERER_GET_HEIGHT)(app23->game->engine->renderer) >> 1) + 15;
      TextDrawer_DrawText(GetApp()->game->text, "OPTIONS", 0, fresh_options_y, 13, 1);
      app24 = GetApp();
      fresh_about_y =
          (VCALL(app24->game->engine->renderer, RENDERER_GET_HEIGHT)(app24->game->engine->renderer) >> 1) + 35;
      TextDrawer_DrawText(GetApp()->game->text, "ABOUT", 0, fresh_about_y, 13, 1);
      app25 = GetApp();
      fresh_credits_y =
          (VCALL(app25->game->engine->renderer, RENDERER_GET_HEIGHT)(app25->game->engine->renderer) >> 1) + 55;
      TextDrawer_DrawText(GetApp()->game->text, "CREDITS", 0, fresh_credits_y, 13, 1);
      app26 = GetApp();
      exit_y = (VCALL(app26->game->engine->renderer, RENDERER_GET_HEIGHT)(app26->game->engine->renderer) >> 1) + 75;
      app14 = GetApp();
    } else {
      app27 = new_get_app();
      first_new_game_height = VCALL(app27->game->engine->renderer, RENDERER_GET_HEIGHT)(app27->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "NEW GAME", 0, (first_new_game_height >> 1) - 25, 13, 1);
      app28 = GetApp();
      first_options_height = VCALL(app28->game->engine->renderer, RENDERER_GET_HEIGHT)(app28->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "OPTIONS", 0, (first_options_height >> 1) - 5, 13, 1);
      app29 = GetApp();
      first_about_y =
          (VCALL(app29->game->engine->renderer, RENDERER_GET_HEIGHT)(app29->game->engine->renderer) >> 1) + 15;
      TextDrawer_DrawText(GetApp()->game->text, "ABOUT", 0, first_about_y, 13, 1);
      app30 = GetApp();
      first_credits_y =
          (VCALL(app30->game->engine->renderer, RENDERER_GET_HEIGHT)(app30->game->engine->renderer) >> 1) + 35;
      TextDrawer_DrawText(GetApp()->game->text, "CREDITS", 0, first_credits_y, 13, 1);
      app31 = GetApp();
      exit_y = (VCALL(app31->game->engine->renderer, RENDERER_GET_HEIGHT)(app31->game->engine->renderer) >> 1) + 55;
      app14 = GetApp();
    }
  }
  TextDrawer_DrawText(app14->game->text, "EXIT", 0, exit_y, 13, 1);
  return 1;
}

int MainMenuScreen_Update(MainMenuScreen *menu) {
  int file_name;
  int header[24];
  App *app;
  App *app2;
  unsigned short next_item;
  unsigned short next_fresh_item;
  App *app3;
  unsigned short previous_item;
  unsigned short previous_fresh_item;
  App *app4;
  App *app5;
  short item;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  BrewHelpers *helpers;
  ScreenManager *screens;
  int *files;
  int file;
  int old_name;
  App *app10;
  App *app11;
  int *save_files;
  short level_number;
  App *app12;
  BrewHelpers *helpers2;
  LevelView *loaded_level;
  App *app13;
  App *app14;
  BrewHelpers *helpers3;
  BrewHelpers *helpers4;
  App *app15;
  LevelView *new_level;
  App *app16;
  BrewHelpers *helpers5;
  App *app17;
  LevelView *other_level;
  BrewHelpers *helpers6;
  BrewHelpers *helpers7;
  App *app18;
  LevelView *fresh_level;
  BrewHelpers *helpers8;
  App *app19;
  LevelView *fresh_other_level;
  App *app20;
  int screen;
  App *app21;
  BrewHelpers *helpers9;
  App *app22;

  if (GetApp()->game->sound != NULL) {
    app = GetApp();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 81);
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_DOWN) != 0) {
    if (menu->can_continue != 0) {
      next_item = menu->selected_item;
      if (menu->has_save != 0) {
        if (next_item == 6) {
          menu->selected_item = 0;
        } else {
          menu->selected_item = *(unsigned short *)&menu->selected_item + 1;
        }
      } else if (next_item == 5) {
        menu->selected_item = 0;
      } else {
        menu->selected_item = *(unsigned short *)&menu->selected_item + 1;
      }
    } else {
      next_fresh_item = menu->selected_item;
      if (menu->has_save != 0) {
        if (next_fresh_item != 6) {
          menu->selected_item = *(unsigned short *)&menu->selected_item + 1;
        } else {
          menu->selected_item = 1;
        }
      } else if (next_fresh_item != 5) {
        menu->selected_item = *(unsigned short *)&menu->selected_item + 1;
      } else {
        menu->selected_item = 1;
      }
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_UP) != 0) {
    if (menu->can_continue != 0) {
      previous_item = menu->selected_item;
      if (menu->has_save != 0) {
        if (previous_item == 0) {
          menu->selected_item = 6;
        } else {
          menu->selected_item = *(unsigned short *)&menu->selected_item - 1;
        }
      } else if (previous_item != 0) {
        menu->selected_item = *(unsigned short *)&menu->selected_item - 1;
      } else {
        menu->selected_item = 5;
      }
    } else {
      previous_fresh_item = menu->selected_item;
      if (menu->has_save != 0) {
        if (previous_fresh_item == 1) {
          menu->selected_item = 6;
        } else {
          menu->selected_item = *(unsigned short *)&menu->selected_item - 1;
        }
      } else if (previous_fresh_item != 1) {
        menu->selected_item = *(unsigned short *)&menu->selected_item - 1;
      } else {
        menu->selected_item = 5;
      }
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    if (GetApp()->game->sound != NULL) {
      app5 = GetApp();
      VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 80);
    }
    item = menu->selected_item;
    if (menu->has_save != 0) {
      switch (item) {
      default:
        break;
      case 0:
        MainMenuScreen_ContinueGame(menu);
        app14 = GetApp();
      start_loading:;
        screens = app14->game->screens;
        screen = 8;
        ScreenManager_ChangeScreen(screens, screen);
        break;
      case 1:
        GetApp()->game->unknown_230 = 0;
        helpers3 = GET_HELPER();
        if (menu->can_continue != 0) {
          helpers3->GetAppInstance()->game->level_number = 0;
          helpers4 = GET_HELPER();
          if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
            if (helpers4->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app15 = GetApp();
                VCALL(app15->game->input, INPUT_CLEAR_ALL_KEYS)(app15->game->input);
              }
              GetApp()->game->level->is_first_choice = 1;
              new_level = GetApp()->game->level;
              GetApp();
              Level_ChangeState(new_level, 26, 10);
              ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
              app13 = GetApp();
              Game_SetState((GameState *)app13->game, 2);
            }
          } else {
            app16 = helpers4->GetAppInstance();
          go_to_download:;
            screens = app16->game->screens;
            screen = 15;
            ScreenManager_ChangeScreen(screens, screen);
          }
        } else {
          helpers3->GetAppInstance()->game->level_number = 0;
          helpers5 = GET_HELPER();
          if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
            if (helpers5->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app17 = GetApp();
                VCALL(app17->game->input, INPUT_CLEAR_ALL_KEYS)(app17->game->input);
              }
              GetApp()->game->level->is_first_choice = 1;
              other_level = GetApp()->game->level;
              GetApp();
              Level_ChangeState(other_level, 26, 10);
              ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
              app13 = GetApp();
              Game_SetState((GameState *)app13->game, 2);
            }
          } else {
            app14 = helpers5->GetAppInstance();
            goto start_loading;
          }
        }
        break;
      case 2:
        helpers = GET_HELPER();
        if (menu->can_continue != 0) {
          screen = 16;
          screens = helpers->GetAppInstance()->game->screens;
          ScreenManager_ChangeScreen(screens, screen);
        } else {
          files = helpers->GetAppInstance()->game->engine->files;
          String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
          file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
          old_name = file_name;
          FREE(old_name);
          app10 = GetApp();
          VCALL(app10->game->engine->files, FILE_SEEK)(app10->game->engine->files, file, 0, 22000);
          app11 = GetApp();
          VCALL(app11->game->engine->files, FILE_READ)(app11->game->engine->files, file, header, 100);
          save_files = GetApp()->game->engine->files;
          VCALL(save_files, 24)(save_files, file, &GetApp()->game->save->offset_8, 1432);
          level_number = GetApp()->game->save->level_number;
          GetApp()->game->level_number = level_number;
          GetApp()->game->unknown_230 = 2;
          GetApp()->game->level->level_view = (LevelView *)1;
          app12 = GetApp();
          VCALL(app12->game->engine->files, FILE_CLOSE)(app12->game->engine->files, file);
          helpers2 = GET_HELPER();
          if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
            if (helpers2->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              GetApp()->game->level->is_first_choice = 1;
              loaded_level = GetApp()->game->level;
              GetApp();
              Level_ChangeState(loaded_level, 26, 10);
              ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
              app13 = GetApp();
              Game_SetState((GameState *)app13->game, 2);
            }
          } else {
            app14 = helpers2->GetAppInstance();
            goto start_loading;
          }
        }
        break;
      case 3:
        app9 = GetApp();
      go_to_options:;
        screens = app9->game->screens;
        screen = 11;
        ScreenManager_ChangeScreen(screens, screen);
        break;
      case 4:
        TextDrawer_ResetScroll(GetApp()->game->text);
        app8 = GetApp();
      go_to_about:;
        screens = app8->game->screens;
        screen = 10;
        ScreenManager_ChangeScreen(screens, screen);
        break;
      case 5:
        app7 = GetApp();
      go_to_credits:;
        screens = app7->game->screens;
        screen = 12;
        ScreenManager_ChangeScreen(screens, screen);
        break;
      case 6:
        app6 = GetApp();
      go_to_exit:;
        screens = app6->game->screens;
        screen = 5;
        ScreenManager_ChangeScreen(screens, screen);
        break;
      }
    } else {
      switch (item) {
      default:
        break;
      case 0:
        if (GetApp()->game->state != 2) {
          app20 = GetApp();
          VCALL(app20->game->input, INPUT_CLEAR_ALL_KEYS)(app20->game->input);
        }
        MainMenuScreen_ContinueGame(menu);
        app14 = GetApp();
        goto start_loading;
      case 1:
        GetApp()->game->unknown_230 = 0;
        helpers6 = GET_HELPER();
        if (menu->can_continue != 0) {
          helpers6->GetAppInstance()->game->level_number = 0;
          helpers7 = GET_HELPER();
          if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
            if (helpers7->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app18 = GetApp();
                VCALL(app18->game->input, INPUT_CLEAR_ALL_KEYS)(app18->game->input);
              }
              GetApp()->game->level->is_first_choice = 1;
              fresh_level = GetApp()->game->level;
              GetApp();
              Level_ChangeState(fresh_level, 26, 10);
              ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
              app13 = GetApp();
              Game_SetState((GameState *)app13->game, 2);
            }
          } else {
            app16 = helpers7->GetAppInstance();
            goto go_to_download;
          }
        } else {
          helpers6->GetAppInstance()->game->level_number = 0;
          helpers8 = GET_HELPER();
          if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
            if (helpers8->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app19 = GetApp();
                VCALL(app19->game->input, INPUT_CLEAR_ALL_KEYS)(app19->game->input);
              }
              GetApp()->game->level->is_first_choice = 1;
              fresh_other_level = GetApp()->game->level;
              GetApp();
              Level_ChangeState(fresh_other_level, 26, 10);
              ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
              app13 = GetApp();
              Game_SetState((GameState *)app13->game, 2);
            }
          } else {
            app14 = helpers8->GetAppInstance();
            goto start_loading;
          }
        }
        break;
      case 2:
        app9 = GetApp();
        goto go_to_options;
      case 3:
        TextDrawer_ResetScroll(GetApp()->game->text);
        app8 = GetApp();
        goto go_to_about;
      case 4:
        app7 = GetApp();
        goto go_to_credits;
      case 5:
        app6 = GetApp();
        goto go_to_exit;
      }
    }
  }
  app21 = GetApp();
  if (VCALL(app21->game->input, INPUT_IS_KEY_DOWN)(app21->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 5);
  }
  helpers9 = GET_HELPER();
  if (GetApp()->game->state != 2) {
    app22 = helpers9->GetAppInstance();
    VCALL(app22->game->input, INPUT_CLEAR_ALL_KEYS)(app22->game->input);
  } else {
    Game_ReleaseQueuedKeys(helpers9->GetAppInstance()->game);
  }
  return 1;
}

MethodOffsets2 *MainMenuScreen_Destroy(MainMenuScreen *screen, int free_memory) {
  screen->method_table = (MethodOffsets2 *)MainMenuScreen_methods;
  if (screen->background != NULL) {
    VCALL(screen->background, QUAD_DESTROY)(screen->background, 1);
    screen->background = NULL;
  }
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (free_memory != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

CreditsScreen *CreditsScreen_Create(CreditsScreen *screen) {
  int file_name;
  int name_text[2];
  char *name_chars;
  int top_left[2];
  Vec3 color_a;
  Vec3 color_b;
  Engine *engine;
  TexturedQuad *background;
  int old_text;
  App *app;
  int screen_height;
  App *app2;

  if (screen == NULL) {
    screen = (CreditsScreen *)operator_new(16);
    if (screen == NULL) {
      screen = NULL;
      return screen;
    }
  }
  screen->method_table = (MethodOffsets2 *)CreditsScreen_methods;
  CreditsScreen_LoadText(screen);
  engine = GetApp()->game->engine;
  background = (TexturedQuad *)operator_new(244);
  if (background != NULL) {
    TexturedQuad_Create(background, engine);
    background->methods = (int)Sprite_methods;
    background->unknown_a4 = 1;
  }
  screen->textured_quad = background;
  file_name = 0;
  *name_text = (int)"menu_pouse_screen.png";
  name_text[1] = 0;
  name_chars = "menu_pouse_screen.png";
  String_AssignLimited((String *)&file_name, (ImageSource *)&name_chars, 0);
  if (name_text[1] != 0) {
    operator_delete_array(*name_text);
  }
  VCALL(background, QUAD_LOAD_TEXTURE)(background, &file_name, 0);
  old_text = file_name;
  FREE(old_text);
  app = GetApp();
  screen_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize((Quad *)screen->textured_quad, 0, 0,
                 VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                 screen_height * 0x10000);
  screen->quad = Quad_Create(NULL, GetApp()->game->engine);
  name_chars = NULL;
  color_b.x = 0x1900000;
  color_a.x = 0x1900000;
  top_left[1] = 0x1900000;
  *name_text = 0;
  name_text[1] = 0;
  *top_left = 0;
  color_a.y = 0;
  color_a.z = 0;
  color_b.y = 0x1900000;
  color_b.z = 0;
  Quad_SetScale(screen->quad, 0x10000, 0x10000, 0x10000);
  Quad_SetColour(screen->quad, 0, 0, 0, 16214);
  Quad_SetTranslation(screen->quad, 0, 0, 0);
  Quad_SetCorners(screen->quad, (Vec3 *)name_text, (Vec3 *)top_left, &color_a, &color_b);
  screen->quad->blend_mode = 1;
  screen->quad->is_blended = 1;
  return screen;
}

void CreditsScreen_LoadText(CreditsScreen *screen) {
  int file_name;
  int name_text[3];
  char *file_data;
  ResourceManager *resources;
  int length;
  int old_name;
  char *text;
  int line_height;
  unsigned short line_spacing;

  file_data = ResourceManager_Load(GetApp()->game->resources, (NameBuffer *)"credits.txt", NULL);
  resources = GetApp()->game->resources;
  file_name = 0;
  name_text[1] = (int)"credits.txt";
  name_text[2] = 0;
  *name_text = (int)"credits.txt";
  String_AssignLimited((String *)&file_name, (ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator_delete_array(name_text[1]);
  }
  length = (int)ResourceManager_GetLengthByName(resources, (String *)&file_name);
  old_name = file_name;
  FREE(old_name);
  text = (char *)operator_new_array((short)length);
  screen->text = text;
  MEMMOVE(text, file_data, (short)length);
  ResourceManager_Unload(GetApp()->game->engine->resources, "credits.txt");
  TextDrawer_WrapText(GetApp()->game->text, screen->text, (short)length);
  *(signed char *)((int)screen->text + (short)length - 15) = 0;
  TextDrawer_ResetScroll(GetApp()->game->text);
  line_height = *(unsigned short *)&GetApp()->game->text->visible_line_count + 2;
  GetApp()->game->text->visible_line_count = line_height;
  line_spacing = GetApp()->game->text->line_count;
  GetApp()->game->text->line_count = line_spacing - 2;
}

int CreditsScreen_Render(void) {
  App *app;
  App *app2;
  App *app3;
  int height;
  App *app4;
  int title_x;
  App *app5;
  int prompt_height;
  App *app6;
  int prompt_x;

  app = GetApp();
  VCALL(app->game->renderer, RENDERER_SET_DEPTH_TEST)(app->game->renderer, 0, 0, 0, 0x10000);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 81);
  TextDrawer_DrawScrollingText(GetApp()->game->text, 0, 80, 13, 1, 12);
  TextDrawer_Flush(GetApp()->game->text, 1);
  Quad_SetAlpha(GetApp()->game->screens->pause_overlay, 0x10000);
  GetApp()->game->screens->pause_overlay->is_blended = 1;
  GetApp()->game->screens->pause_overlay->blend_mode = 1;
  Sprite_Render(GetApp()->game->screens->pause_overlay, 0);
  app3 = GetApp();
  height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  app4 = GetApp();
  title_x = (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "CREDITS", title_x, height - 250, 14, 1);
  app5 = GetApp();
  prompt_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  prompt_x = (VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 1;
}

int CreditsScreen_Update(void) {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    TextDrawer_AutoScroll(GetApp()->game->text);
  }
  TextDrawer_AutoScroll(GetApp()->game->text);
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) == 0) {
    app3 = GetApp();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) == 0) {
      app4 = GetApp();
      VCALL(app4->game->input, INPUT_CLEAR_ALL_KEYS)(app4->game->input);
      return 1;
    }
  }
  ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
  app4 = GetApp();
  VCALL(app4->game->input, INPUT_CLEAR_ALL_KEYS)(app4->game->input);
  return 1;
}

MethodOffsets2 *CreditsScreen_Destroy(CreditsScreen *screen, int should_free) {
  screen->method_table = (MethodOffsets2 *)CreditsScreen_methods;
  GetApp()->game->text->scroll_ticks = 0;
  if (screen->text != NULL) {
    operator_delete_array((int)screen->text);
    screen->text = NULL;
  }
  if (screen->textured_quad != NULL) {
    VCALL(screen->textured_quad, QUAD_DESTROY)(screen->textured_quad, 1);
    screen->textured_quad = NULL;
  }
  if (screen->quad != NULL) {
    VCALL(screen->quad, QUAD_DESTROY)(screen->quad, 1);
    screen->quad = NULL;
  }
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (should_free != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

LogoScreen *LogoScreen_Create(LogoScreen *screen) {
  App *app;

  if (screen == NULL) {
    screen = (LogoScreen *)operator_new(24);
    if (screen == NULL) {
      screen = NULL;
      return screen;
    }
  }
  screen->method_table = (MethodOffsets2 *)LogoScreen_methods;
  screen->second_time = 0;
  screen->unknown_16 = 0;
  LogoScreen_LoadImage(screen, 1);
  app = GetApp();
  VCALL(app->game->renderer, RENDERER_SET_DEPTH_TEST)(app->game->renderer, 0, 0, 0, 0);
  Game_CheckSaveSpace((Game4 *)GetApp()->game);
  return screen;
}

void LogoScreen_LoadImage(LogoScreen *screen, int which) {
  int path;
  int path_buffer[3];
  BrewHelpers *helpers;
  ThirdSprite *third_sprite;
  int third_path;
  App *app;
  int third_screen_height;
  int third_height;
  App *app2;
  ThirdSprite *second_sprite;
  int second_path;
  App *app3;
  int second_screen_height;
  int second_height;
  App *app4;
  ThirdSprite *first_sprite;
  int first_path;
  App *app5;
  int first_screen_height;
  int first_height;
  App *app6;

  helpers = GET_HELPER();
  switch (which) {
  case 3:
    third_sprite = (ThirdSprite *)Sprite_Create(NULL, helpers->GetAppInstance()->game->engine);
    screen->third_sprite_3 = third_sprite;
    path = 0;
    path_buffer[1] = (int)"ice_logo.png";
    path_buffer[2] = 0;
    *path_buffer = (int)"ice_logo.png";
    String_AssignLimited((String *)&path, (ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator_delete_array(path_buffer[1]);
    }
    VCALL(third_sprite, QUAD_LOAD_TEXTURE)(third_sprite, &path, 0);
    third_path = path;
    FREE(third_path);
    Sprite_SetSize((Quad *)screen->third_sprite_3, 0, 0, screen->third_sprite_3->unknown_ec * 0x10000,
                   screen->third_sprite_3->unknown_f0 * 0x10000);
    app = GetApp();
    third_screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    third_height = screen->third_sprite_3->unknown_f0;
    app2 = GetApp();
    Sprite_SetPosition((Quad *)screen->third_sprite_3,
                       (VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) -
                        (screen->third_sprite_3->unknown_ec >> 16)) *
                               0x10000 >>
                           1,
                       (third_screen_height - (third_height >> 16)) * 0x10000 >> 1);
    screen->third_sprite_3->unknown_b8 = 1;
    screen->third_sprite_3->unknown_bc = 1;
    screen->unknown_16 = *(unsigned short *)&screen->unknown_16 + 1;
    break;
  case 1:
    first_sprite = (ThirdSprite *)Sprite_Create(NULL, helpers->GetAppInstance()->game->engine);
    screen->third_sprite = first_sprite;
    path = 0;
    path_buffer[1] = (int)"2k.png";
    path_buffer[2] = 0;
    *path_buffer = (int)"2k.png";
    String_AssignLimited((String *)&path, (ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator_delete_array(path_buffer[1]);
    }
    VCALL(first_sprite, QUAD_LOAD_TEXTURE)(first_sprite, &path, 0);
    first_path = path;
    FREE(first_path);
    Sprite_SetSize((Quad *)screen->third_sprite, 0, 0, screen->third_sprite->unknown_ec * 0x10000,
                   screen->third_sprite->unknown_f0 * 0x10000);
    app5 = GetApp();
    first_screen_height = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
    first_height = screen->third_sprite->unknown_f0;
    app6 = GetApp();
    Sprite_SetPosition((Quad *)screen->third_sprite,
                       (VCALL(app6->game->renderer, RENDERER_GET_WIDTH)(app6->game->renderer) -
                        (screen->third_sprite->unknown_ec >> 16)) *
                               0x10000 >>
                           1,
                       (first_screen_height - (first_height >> 16)) * 0x10000 >> 1);
    break;
  case 2:
    second_sprite = (ThirdSprite *)Sprite_Create(NULL, helpers->GetAppInstance()->game->engine);
    screen->third_sprite_2 = second_sprite;
    path = 0;
    path_buffer[1] = (int)"igfun.png";
    path_buffer[2] = 0;
    *path_buffer = (int)"igfun.png";
    String_AssignLimited((String *)&path, (ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator_delete_array(path_buffer[1]);
    }
    VCALL(second_sprite, QUAD_LOAD_TEXTURE)(second_sprite, &path, 0);
    second_path = path;
    FREE(second_path);
    Sprite_SetSize((Quad *)screen->third_sprite_2, 0, 0, screen->third_sprite_2->unknown_ec * 0x10000,
                   screen->third_sprite_2->unknown_f0 * 0x10000);
    app3 = GetApp();
    second_screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
    second_height = screen->third_sprite_2->unknown_f0;
    app4 = GetApp();
    Sprite_SetPosition((Quad *)screen->third_sprite_2,
                       (VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) -
                        (screen->third_sprite_2->unknown_ec >> 16)) *
                               0x10000 >>
                           1,
                       (second_screen_height - (second_height >> 16)) * 0x10000 >> 1);
    screen->unknown_16 = *(unsigned short *)&screen->unknown_16 + 1;
    break;
  }
}

int LogoScreen_Render(LogoScreen *screen) {
  int frame_interval;
  int second_time;
  int third_time;
  ThirdSprite *logo;
  App *app;

  frame_interval = 50;
  if (GetApp()->game->screens->is_fading != 0) {
    if (GetApp()->game->screens->fade_step < 0) {
      second_time = screen->second_time;
      if (second_time == 50) {
        LogoScreen_LoadImage(screen, 2);
      }
      third_time = screen->second_time;
      if (third_time == 100) {
        LogoScreen_LoadImage(screen, 3);
      }
    } else {
      goto next_step;
    }
  }
  screen->second_time = *(unsigned short *)&screen->second_time + 1;
next_step:;
  if (screen->second_time >= 150) {
    SaveGame_PrepareFile(GetApp()->game->save);
    screen->unknown_16 = 4;
    ScreenManager_ChangeScreen(GetApp()->game->screens, 1);
  }
  if (screen->second_time % frame_interval == 0) {
    GetApp()->game->screens->is_fading = 1;
  }
  if (screen->unknown_16 == 0) {
    logo = screen->third_sprite;
    Sprite_Render((Quad *)logo, 0);
  } else if (screen->unknown_16 == 1) {
    logo = screen->third_sprite_2;
    Sprite_Render((Quad *)logo, 0);
  } else if (screen->unknown_16 == 2) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_SET_DEPTH_TEST)(app->game->renderer, 0, 0, 0, 0);
    logo = screen->third_sprite_3;
    Sprite_Render((Quad *)logo, 0);
  }
  if (GetApp()->game->screens->is_fading != 0) {
    ScreenManager_UpdateFade(GetApp()->game->screens);
  }
  return 1;
}

int LogoScreen_Update(void) {
  App *app;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_CLEAR) != 0) {
    Game_Quit(GetApp()->game);
    Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
  }
  return 1;
}

MethodOffsets2 *LogoScreen_Destroy(LogoScreen *screen, int free_memory) {
  screen->method_table = (MethodOffsets2 *)LogoScreen_methods;
  if (screen->unknown_4 != NULL) {
    VCALL(screen->unknown_4, OBJECT_DESTROY)(screen->unknown_4, 1);
    screen->unknown_4 = NULL;
  }
  if (screen->third_sprite != NULL) {
    VCALL(screen->third_sprite, QUAD_DESTROY)(screen->third_sprite, 1);
    screen->third_sprite = NULL;
  }
  if (screen->third_sprite_2 != NULL) {
    VCALL(screen->third_sprite_2, QUAD_DESTROY)(screen->third_sprite_2, 1);
    screen->third_sprite_2 = NULL;
  }
  if (screen->third_sprite_3 != NULL) {
    VCALL(screen->third_sprite_3, QUAD_DESTROY)(screen->third_sprite_3, 1);
    screen->third_sprite_3 = NULL;
  }
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (free_memory != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

AboutScreen *AboutScreen_Create(AboutScreen *screen) {
  int file[68];

  if (screen == NULL) {
    screen = (AboutScreen *)operator_new(1004);
    if (screen == NULL) {
      screen = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    screen->methods = (int)AboutScreen_methods;
    TextDrawer_ResetScroll(GetApp()->game->text);
    TextFile_Create((TextFile *)file);
    if (TextFile_Open((TextFile *)file, "about.txt") != NULL) {
      TextFile_ReadLine((TextFile *)file, screen->unknown_4, 1000);
      TextDrawer_WrapText(GetApp()->game->text, screen->unknown_4, 200);
    }
    TextFile_Destroy((TextFile *)file, 0);
  }
  return screen;
}

int AboutScreen_Render(void) {
  App *app;
  App *app2;
  int height;
  App *app3;
  int title_x;
  App *app4;
  int body_height;
  App *app5;
  int ok_height;
  App *app6;
  int ok_x;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 81);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  app3 = GetApp();
  title_x = (VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "ABOUT", title_x, height - 250, 14, 1);
  app4 = GetApp();
  body_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  TextDrawer_DrawScrollingText(GetApp()->game->text, 10, body_height - 225, 10, 1, 12);
  app5 = GetApp();
  ok_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  ok_x = (VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", ok_x, ok_height - 20, 10, 1);
  return 1;
}

int AboutScreen_Update(void) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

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
      app5 = GetApp();
      VCALL(app5->game->input, INPUT_CLEAR_ALL_KEYS)(app5->game->input);
      return 1;
    }
  }
  ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
  app5 = GetApp();
  VCALL(app5->game->input, INPUT_CLEAR_ALL_KEYS)(app5->game->input);
  return 1;
}

Screen2 *AboutScreen_Destroy(Screen2 *screen, int should_free) {
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (should_free == 0) {
    return screen;
  }
  return (Screen2 *)operator_delete((int)screen);
}

LevelSelectScreen *LevelSelectScreen_Create(LevelSelectScreen *screen) {
  if (screen == NULL) {
    screen = (LevelSelectScreen *)operator_new(8);
    if (screen == NULL) {
      screen = NULL;
      return screen;
    }
  }
  screen->method_table = (MethodOffsets2 *)LevelSelectScreen_methods;
  GetApp()->game->level_number = 0;
  return screen;
}

int LevelSelectScreen_Render(void) {
  char title[100];
  App *app;
  App *app2;
  BrewHelpers *helpers;
  FormatFunction *format_function;
  App *app3;
  int height;
  App *app4;
  int width;
  App *app5;
  int prompt_height;
  App *app6;
  int prompt_width;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  SPRINTF(title, "%d", (short)(GetApp()->game->level_number + 1));
  app2 = GetApp();
  switch ((unsigned int)app2->game->level_number) {
  case 6:
    helpers = GET_HELPER();
    format_function = (FormatFunction *)helpers->sprintf;
    ((Function)format_function)(title, "SMUGGLER'S HIDEOUT");
  default:
    break;
  case 0:
    SPRINTF(title, "WELCOME TO RAPTURE ");
    break;
  case 2:
    SPRINTF(title, "MEDICAL PAVILION ");
    break;
  case 4:
    SPRINTF(title, "NEPTUNE'S BOUNTY ");
    break;
  }
  app3 = GetApp();
  height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  app4 = GetApp();
  width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, title, width >> 1, height >> 1, 10, 1);
  app5 = GetApp();
  prompt_height = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
  app6 = GetApp();
  prompt_width = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", prompt_width >> 1, prompt_height - 20, 10, 1);
  return 1;
}

int LevelSelectScreen_Update(void) {
  App *app;
  BrewHelpers *helpers;
  Game *game;
  App *app2;
  BrewHelpers *helpers2;
  App *app3;
  BrewHelpers *helpers3;
  App *app4;
  LevelView *level_number;
  App *app5;
  App *app6;
  BrewHelpers *helpers4;
  LevelView *level;
  App *app7;
  App *app8;

  app = GetApp();
  helpers = GET_HELPER();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_1) != 0) {
    game = helpers->GetAppInstance()->game;
    level_number = NULL;
    game->level_number = (int)level_number;
  } else {
    app2 = helpers->GetAppInstance();
    helpers2 = GET_HELPER();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_2) != 0) {
      game = helpers2->GetAppInstance()->game;
      level_number = (LevelView *)2;
      game->level_number = (int)level_number;
    } else {
      app3 = helpers2->GetAppInstance();
      helpers3 = GET_HELPER();
      if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_3) != 0) {
        game = helpers3->GetAppInstance()->game;
        level_number = (LevelView *)4;
        game->level_number = (int)level_number;
      } else {
        app4 = helpers3->GetAppInstance();
        if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_4) != 0) {
          game = GetApp()->game;
          level_number = (LevelView *)6;
          game->level_number = (int)level_number;
        }
      }
    }
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
    app6 = GetApp();
    VCALL(app6->game->input, INPUT_CLEAR_ALL_KEYS)(app6->game->input);
    helpers4 = GET_HELPER();
    if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
      if (helpers4->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
          GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
          GetApp()->game->level->state != 29) {
        GetApp()->game->level->is_first_choice = 1;
        level = GetApp()->game->level;
        GetApp();
        Level_ChangeState(level, 26, 10);
        ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
        GetApp()->game->screens->transition_hold = 1;
        Game_SetState((GameState *)GetApp()->game, 2);
      }
    } else {
      ScreenManager_ChangeScreen(helpers4->GetAppInstance()->game->screens, 8);
    }
  }
  app7 = GetApp();
  if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
  }
  app8 = GetApp();
  VCALL(app8->game->input, INPUT_CLEAR_ALL_KEYS)(app8->game->input);
  return 1;
}

MethodOffsets2 *LevelSelectScreen_Destroy(LevelSelectScreen *screen, int should_free) {
  screen->method_table = (MethodOffsets2 *)LevelSelectScreen_methods;
  if (screen->unknown_4 != NULL) {
    VCALL(screen->unknown_4, OBJECT_DESTROY)(screen->unknown_4, 1);
    screen->unknown_4 = NULL;
  }
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (should_free != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

LoseProgressScreen *LoseProgressScreen_Create(LoseProgressScreen *screen) {
  if (screen == NULL) {
    screen = (LoseProgressScreen *)operator_new(12);
    if (screen == NULL) {
      return screen;
    }
  }
  screen->methods = (int)LoseProgressScreen_methods;
  screen->unknown_4 = 1;
  return screen;
}

int LoseProgressScreen_Render(LoseProgressScreen *screen) {
  App *app;
  App *app2;
  int screen_height;
  App *app3;
  int middle_height;
  BrewHelpers *helpers;
  App *app4;
  int yes_y;
  TextDrawer *yes_text;
  App *app5;
  int yes_font;
  BrewHelpers *helpers2;
  App *app6;
  int no_y;
  TextDrawer *no_text;
  App *app7;
  int no_font;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Your current progress will be lost, ", 0, (screen_height >> 1) - 20, 14,
                      1);
  app3 = GetApp();
  middle_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Are you sure you want to continue\?", 0, middle_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (screen->unknown_4 == 1) {
    app4 = helpers->GetAppInstance();
    yes_y = (VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer) >> 1) + 25;
    yes_font = 13;
    yes_text = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) + 25;
    yes_text = GetApp()->game->text;
    yes_font = 14;
  }
  TextDrawer_DrawText(yes_text, "YES", 0, yes_y, yes_font, 1);
  helpers2 = GET_HELPER();
  if (screen->unknown_8 == 1) {
    app6 = helpers2->GetAppInstance();
    no_y = (VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) >> 1) + 40;
    no_font = 13;
    no_text = GetApp()->game->text;
  } else {
    app7 = helpers2->GetAppInstance();
    no_y = (VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer) >> 1) + 40;
    no_text = GetApp()->game->text;
    no_font = 14;
  }
  TextDrawer_DrawText(no_text, "NO", 0, no_y, no_font, 1);
  return 1;
}

int LoseProgressScreen_Update(LoseProgressScreen *screen) {
  int path;
  int path_source[3];
  int header[21];
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  BrewHelpers *helpers;
  ScreenManager *screen_manager;
  int *clock;
  int handle;
  int path_data;
  App *app7;
  App *app8;
  int *read_clock;
  short level_number;
  App *app9;
  BrewHelpers *helpers2;
  LevelView *level;
  App *app10;
  int target_screen;
  App *app11;
  App *app12;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    app2 = GetApp();
    VCALL(app2->game->input, INPUT_CLEAR_ALL_KEYS)(app2->game->input);
    if (screen->unknown_4 == 1) {
      screen->unknown_4 = 0;
      screen->unknown_8 = 1;
    } else {
      return 1;
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_UP) != 0) {
    app4 = GetApp();
    VCALL(app4->game->input, INPUT_CLEAR_ALL_KEYS)(app4->game->input);
    if (screen->unknown_8 == 1) {
      screen->unknown_8 = 0;
      screen->unknown_4 = 1;
    } else {
      return 1;
    }
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
    app6 = GetApp();
    VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 80);
    helpers = GET_HELPER();
    if (screen->unknown_8 == 1) {
      target_screen = 4;
      screen_manager = helpers->GetAppInstance()->game->screens;
      ScreenManager_ChangeScreen(screen_manager, target_screen);
    } else {
      clock = helpers->GetAppInstance()->game->engine->files;
      path = 0;
      path_source[1] = (int)"savedata.dat";
      path_source[2] = 0;
      *path_source = (int)"savedata.dat";
      String_AssignLimited((String *)&path, (ImageSource *)path_source, 0);
      if (path_source[2] != 0) {
        operator_delete_array(path_source[1]);
      }
      handle = VCALL(clock, ENTITY_UPDATE)(clock, &path, 1);
      path_data = path;
      FREE(path_data);
      app7 = GetApp();
      VCALL(app7->game->engine->files, FILE_SEEK)(app7->game->engine->files, handle, 0, 22000);
      app8 = GetApp();
      VCALL(app8->game->engine->files, FILE_READ)(app8->game->engine->files, handle, header, 100);
      read_clock = GetApp()->game->engine->files;
      VCALL(read_clock, ENTITY_GET_NAME)(read_clock, handle, &GetApp()->game->save->offset_8, 1432);
      level_number = GetApp()->game->save->level_number;
      GetApp()->game->level_number = level_number;
      GetApp()->game->unknown_230 = 2;
      GetApp()->game->level->level_view = (LevelView *)1;
      app9 = GetApp();
      VCALL(app9->game->engine->files, FILE_CLOSE)(app9->game->engine->files, handle);
      helpers2 = GET_HELPER();
      if (DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 0) != 0) {
        if (helpers2->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
            GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
            GetApp()->game->level->state != 29) {
          GetApp()->game->level->is_first_choice = 1;
          level = GetApp()->game->level;
          GetApp();
          Level_ChangeState(level, 26, 10);
          if (GetApp()->game->state != 2) {
            app10 = GetApp();
            VCALL(app10->game->input, INPUT_CLEAR_ALL_KEYS)(app10->game->input);
          }
          ScreenManager_ChangeScreen(GetApp()->game->screens, 8);
          Game_SetState((GameState *)GetApp()->game, 2);
        }
      } else {
        target_screen = 8;
        screen_manager = helpers2->GetAppInstance()->game->screens;
        ScreenManager_ChangeScreen(screen_manager, target_screen);
      }
    }
  }
  app11 = GetApp();
  if (VCALL(app11->game->input, INPUT_IS_KEY_DOWN)(app11->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
    if (GetApp()->game->state != 2) {
      app12 = GetApp();
      VCALL(app12->game->input, INPUT_CLEAR_ALL_KEYS)(app12->game->input);
    }
  }
  return 1;
}

Screen2 *LoseProgressScreen_Destroy(Screen2 *screen, int should_free) {
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (should_free == 0) {
    return screen;
  }
  return (Screen2 *)operator_delete((int)screen);
}

OptionsScreen *OptionsScreen_Create(OptionsScreen *screen) {
  int file_name;
  int name_parts[3];
  App *app;
  BrewHelpers *helpers;
  Engine *engine;
  TexturedQuad *slider;
  int old_name;

  if (screen == NULL) {
    screen = (OptionsScreen *)operator_new(16);
    if (screen == NULL) {
      screen = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    screen->method_table = (MethodOffsets2 *)OptionsScreen_methods;
    app = GetApp();
    if (VCALL(app->game->input, INPUT_GET_LAST_KEY)(app->game->input) - 57344 == 53) {
      screen->selected_item = 0;
      screen->cursor = 0;
    } else {
      screen->selected_item = 1;
      screen->cursor = 1;
    }
    helpers = GET_HELPER();
    if (GetApp()->game->screens->is_first_options != 0) {
      screen->volume = helpers->GetAppInstance()->game->sound->volume / 20;
      GetApp()->game->screens->is_first_options = 0;
    } else {
      screen->volume = helpers->GetAppInstance()->game->sound->volume / 20;
    }
    if (GetApp()->game->is_sound_on == 0) {
      screen->volume = 0;
    }
    engine = GetApp()->game->engine;
    slider = (TexturedQuad *)operator_new(244);
    if (slider != NULL) {
      TexturedQuad_Create(slider, engine);
      slider->methods = (int)Sprite_methods;
      slider->unknown_a4 = 1;
    }
    screen->slider = slider;
    file_name = 0;
    name_parts[1] = (int)"radio_msg_map_menu.png";
    name_parts[2] = 0;
    *name_parts = (int)"radio_msg_map_menu.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(slider, QUAD_LOAD_TEXTURE)(slider, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    screen->slider->unknown_b8 = 1;
    screen->slider->unknown_bc = 1;
  }
  return screen;
}

int OptionsScreen_Render(OptionsScreen *screen) {
  App *app;
  App *app2;
  int screen_height;
  App *app3;
  int title_x;
  App *app4;
  unsigned int volume_height;
  App *app5;
  unsigned int volume_width;
  App *app6;
  unsigned int controls_height;
  int controls_y;
  App *app7;
  unsigned int controls_width;
  App *app8;
  unsigned int password_height;
  int password_y;
  App *app9;
  unsigned int password_width;
  App *app10;
  unsigned int selected_height;
  int selected_y;
  App *app11;
  unsigned int selected_width;
  App *app12;
  unsigned int view_height;
  int label_y;
  App *app13;
  unsigned int view_width;
  int label_x;
  TextDrawer *drawer;
  App *app14;
  unsigned int slider_height;
  App *app15;
  unsigned int slider_width;
  char *label;
  App *app16;
  unsigned int bar_height;
  App *app17;
  unsigned int bar_width;
  App *app18;
  unsigned int knob_height;
  App *app19;
  unsigned int knob_width;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 81);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  app3 = GetApp();
  title_x = (VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "OPTIONS", title_x, screen_height - 250, 14, 1);
  app4 = GetApp();
  volume_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  app5 = GetApp();
  volume_width = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "VOLUME", ((int)(volume_width + (volume_width >> 31)) >> 1) - 70,
                      (int)(volume_height + (volume_height >> 31)) >> 1, 14, 0);
  app6 = GetApp();
  controls_height = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  controls_y = ((int)(controls_height + (controls_height >> 31)) >> 1) + 25;
  app7 = GetApp();
  controls_width = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "VIEW CONTROLS", ((int)(controls_width + (controls_width >> 31)) >> 1) - 70,
                      controls_y, 14, 0);
  if (GetApp()->game->has_password != 0) {
    app8 = GetApp();
    password_height = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
    password_y = ((int)(password_height + (password_height >> 31)) >> 1) + 45;
    app9 = GetApp();
    password_width = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Part II Password",
                        ((int)(password_width + (password_width >> 31)) >> 1) - 70, password_y, 14, 0);
  }
  switch ((unsigned int)screen->selected_item) {
  case 2:
    app10 = GetApp();
    selected_height = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
    selected_y = ((int)(selected_height + (selected_height >> 31)) >> 1) + 45;
    app11 = GetApp();
    selected_width = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Part II Password",
                        ((int)(selected_width + (selected_width >> 31)) >> 1) - 70, selected_y, 13, 0);
    Game_DrawPassword(GetApp()->game);
    break;
  case 0:
    app14 = GetApp();
    slider_height = VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer);
    label_y = (int)(slider_height + (slider_height >> 31)) >> 1;
    app15 = GetApp();
    slider_width = VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer);
    label_x = ((int)(slider_width + (slider_width >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    label = "VOLUME";
    TextDrawer_DrawText(drawer, label, label_x, label_y, 13, 0);
    break;
  case 1:
    app12 = GetApp();
    view_height = VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer);
    label_y = ((int)(view_height + (view_height >> 31)) >> 1) + 25;
    app13 = GetApp();
    view_width = VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer);
    label_x = ((int)(view_width + (view_width >> 31)) >> 1) - 70;
    drawer = GetApp()->game->text;
    label = "VIEW CONTROLS";
    TextDrawer_DrawText(drawer, label, label_x, label_y, 13, 0);
    break;
  }
  Sprite_SetSize((Quad *)screen->slider, 0, 0, 0x710000, 0x30000);
  Sprite_SetTextureRect((Quad *)screen->slider, 0x350000, 0xd60000, 0xa60000, 0xd90000);
  app16 = GetApp();
  bar_height = VCALL(app16->game->engine->renderer, RENDERER_GET_HEIGHT)(app16->game->engine->renderer);
  app17 = GetApp();
  bar_width = VCALL(app17->game->engine->renderer, RENDERER_GET_WIDTH)(app17->game->engine->renderer);
  Sprite_SetPosition((Quad *)screen->slider, ((int)(bar_width + (bar_width >> 31)) >> 1) - 10 << 16,
                     ((int)(bar_height + (bar_height >> 31)) >> 1) + 3 << 16);
  Sprite_Render((Quad *)screen->slider, 0);
  Sprite_SetSize((Quad *)screen->slider, 0, 0, 0xe0000, 0xe0000);
  Sprite_SetTextureRect((Quad *)screen->slider, 0x240000, 0x680000, 0x320000, 0x760000);
  app18 = GetApp();
  knob_height = VCALL(app18->game->engine->renderer, RENDERER_GET_HEIGHT)(app18->game->engine->renderer);
  app19 = GetApp();
  knob_width = VCALL(app19->game->engine->renderer, RENDERER_GET_WIDTH)(app19->game->engine->renderer);
  Sprite_SetPosition((Quad *)screen->slider,
                     (*(unsigned short *)&screen->volume * 20 + ((int)(knob_width + (knob_width >> 31)) >> 1) - 10)
                         << 16,
                     ((int)(knob_height + (knob_height >> 31)) >> 1) * 0x10000);
  Sprite_Render((Quad *)screen->slider, 0);
  return 1;
}

int OptionsScreen_Update(OptionsScreen *screen) {
  int one;
  int zero;
  BrewHelpers *helpers;
  App *app;
  unsigned short item;
  App *app2;
  App *app3;
  unsigned short other_item;
  App *app4;
  int previous_item;
  App *app5;
  App *app6;
  unsigned short volume;
  App *app7;
  int lower_volume;
  App *app8;
  BrewHelpers *helpers2;
  App *app9;
  signed char selection;

  one = 1;
  zero = 0;
  helpers = GET_HELPER();
  if (GetApp()->game->has_password != 0) {
    app = helpers->GetAppInstance();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
      if (screen->selected_item != 2) {
        item = screen->cursor;
        screen->cursor = item + 1;
        screen->selected_item = (signed char)(item + 1);
      } else {
        screen->cursor = 0;
        screen->selected_item = 0;
      }
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
      if (screen->selected_item == 0) {
        screen->cursor = 1;
        selection = 2;
      } else {
      move_up:;
        previous_item = *(unsigned short *)&screen->cursor - 1;
        selection = (signed char)previous_item;
        screen->cursor = previous_item;
      }
      *(signed char *)&screen->selected_item = selection;
    }
  } else {
    app3 = helpers->GetAppInstance();
    if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_DOWN) != 0) {
      if (screen->selected_item != 1) {
        other_item = screen->cursor;
        screen->cursor = other_item + 1;
        screen->selected_item = (signed char)(other_item + 1);
      } else {
        screen->cursor = 0;
        screen->selected_item = 0;
      }
    }
    app4 = GetApp();
    if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_UP) != 0) {
      if (screen->selected_item == 0) {
        screen->cursor = 1;
        screen->selected_item = 1;
      } else {
        goto move_up;
      }
    }
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0 && screen->selected_item == 1) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 9);
  }
  app6 = GetApp();
  if (VCALL(app6->game->input, INPUT_IS_KEY_DOWN)(app6->game->input, KEY_RIGHT) != 0 && screen->selected_item == 0) {
    volume = screen->volume;
    screen->volume = volume + 1;
    if ((short)(volume + 1) % 6 == 0) {
      screen->volume = 5;
    }
    SoundPlayer_SetVolume(GetApp()->game->sound, 20 * screen->volume);
  }
  app7 = GetApp();
  if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_LEFT) != 0 && screen->selected_item == 0) {
    lower_volume = *(unsigned short *)&screen->volume - 1;
    screen->volume = lower_volume;
    if ((short)lower_volume < 0) {
      screen->volume = 0;
    }
    SoundPlayer_SetVolume(GetApp()->game->sound, 20 * screen->volume);
  }
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
  }
  helpers2 = GET_HELPER();
  if (screen->volume <= 0) {
    helpers2->GetAppInstance()->game->is_sound_on = zero;
  } else {
    helpers2->GetAppInstance()->game->is_sound_on = one;
  }
  app9 = GetApp();
  VCALL(app9->game->input, INPUT_CLEAR_ALL_KEYS)(app9->game->input);
  return 1;
}

MethodOffsets2 *OptionsScreen_Destroy(OptionsScreen *screen, int free_memory) {
  screen->method_table = (MethodOffsets2 *)OptionsScreen_methods;
  if (screen->slider != NULL) {
    VCALL(screen->slider, QUAD_DESTROY)(screen->slider, 1);
    screen->slider = NULL;
  }
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (free_memory != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

SaveBeforeExitScreen *SaveBeforeExitScreen_Create(SaveBeforeExitScreen *screen) {
  int *item_count;

  if (screen == NULL) {
    screen = (SaveBeforeExitScreen *)operator_new(44);
    if (screen == NULL) {
      return screen;
    }
  }
  screen->method_table = (MethodOffsets2 *)SaveBeforeExitScreen_methods;
  item_count = (int *)((int)screen + 16);
  *item_count = 0;
  AT(int, screen, 36) = 1;
  screen->holder.items = 0;
  return screen;
}

int SaveBeforeExitScreen_Render(SaveBeforeExitScreen *screen) {
  App *app;
  int screen_height;
  BrewHelpers *helpers;
  App *app2;
  int yes_y;
  App *app3;
  int yes_x;
  TextDrawer *yes_drawer;
  App *app4;
  App *app5;
  int yes_font;
  BrewHelpers *helpers2;
  App *app6;
  int no_y;
  App *app7;
  int no_x;
  TextDrawer *no_drawer;
  App *app8;
  App *app9;
  int no_font;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  screen_height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "SAVE YOUR CURRENT GAME BEFORE EXITING\?", 0, screen_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (AT(int, screen, 36) == 1) {
    app2 = helpers->GetAppInstance();
    yes_y = (VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer) >> 1) + 15;
    app3 = GetApp();
    yes_x = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1;
    yes_font = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer) >> 1) + 15;
    app5 = GetApp();
    yes_x = VCALL(app5->game->engine->renderer, RENDERER_GET_WIDTH)(app5->game->engine->renderer) >> 1;
    yes_drawer = GetApp()->game->text;
    yes_font = 14;
  }
  TextDrawer_DrawText(yes_drawer, "YES", yes_x, yes_y, yes_font, 1);
  helpers2 = GET_HELPER();
  if (AT(int, screen, 40) == 1) {
    app6 = helpers2->GetAppInstance();
    no_y = (VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) >> 1) + 30;
    app7 = GetApp();
    no_x = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer) >> 1;
    no_font = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app8 = helpers2->GetAppInstance();
    no_y = (VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer) >> 1) + 30;
    app9 = GetApp();
    no_x = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer) >> 1;
    no_drawer = GetApp()->game->text;
    no_font = 14;
  }
  TextDrawer_DrawText(no_drawer, "NO", no_x, no_y, no_font, 1);
  return 1;
}

int SaveBeforeExitScreen_Update(SaveBeforeExitScreen *screen) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  BrewHelpers *helpers;
  BrewHelpers *helpers2;
  App *app5;
  App *app6;
  BrewHelpers *helpers3;
  App *app7;
  App *app8;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 80);
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_DOWN) != 0) {
    if (AT(int, screen, 36) == 1) {
      AT(int, screen, 36) = 0;
      AT(int, screen, 40) = 1;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_UP) != 0) {
    if (AT(int, screen, 40) == 1) {
      AT(int, screen, 40) = 0;
      AT(int, screen, 36) = 1;
    } else {
      goto done;
    }
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_SELECT) != 0) {
    helpers = GET_HELPER();
    if (AT(int, screen, 40) == 1) {
      helpers2 = GET_HELPER();
      if (helpers->GetAppInstance()->game->quit_to_menu != 0) {
        Game_SetState((GameState *)helpers2->GetAppInstance()->game, 4);
        app5 = GetApp();
        ScreenManager_ChangeScreen(app5->game->screens, 4);
      } else {
        Game_SetState((GameState *)helpers2->GetAppInstance()->game, 4);
        app6 = GetApp();
        Game_Quit(app6->game);
      }
    } else {
      helpers3 = GET_HELPER();
      if (helpers->GetAppInstance()->game->quit_to_menu != 0) {
        SaveGame_Write(helpers3->GetAppInstance()->game->save, 0);
        SaveGame_WritePlayer(GetApp()->game->save, 0);
        Game_SetState((GameState *)GetApp()->game, 4);
        app5 = GetApp();
        ScreenManager_ChangeScreen(app5->game->screens, 4);
      } else {
        SaveGame_Write(helpers3->GetAppInstance()->game->save, 0);
        SaveGame_WritePlayer(GetApp()->game->save, 0);
        Game_SetState((GameState *)GetApp()->game, 4);
        app6 = GetApp();
        Game_Quit(app6->game);
      }
    }
  }
  app7 = GetApp();
  if (VCALL(app7->game->input, INPUT_IS_KEY_DOWN)(app7->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 5);
  }
  app8 = GetApp();
  VCALL(app8->game->input, INPUT_CLEAR_ALL_KEYS)(app8->game->input);
done:;
  return 1;
}

MethodOffsets2 *SaveBeforeExitScreen_Destroy(SaveBeforeExitScreen *screen, int free_memory) {
  screen->method_table = (MethodOffsets2 *)SaveBeforeExitScreen_methods;
  ArrayHolder_Destroy(&screen->holder, 0);
  ArrayHolder_Destroy((Holder *)((int)screen + 12), 0);
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (free_memory != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

TitleScreen *TitleScreen_Create(TitleScreen *screen) {
  int file_name;
  int name_parts[3];
  Engine *engine;
  TexturedQuad *background;
  int old_name;
  App *app;
  int screen_height;
  App *app2;

  if (screen == NULL) {
    screen = (TitleScreen *)operator_new(12);
    if (screen == NULL) {
      screen = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    screen->method_table = (MethodOffsets2 *)TitleScreen_methods;
    engine = GetApp()->engine;
    background = (TexturedQuad *)operator_new(244);
    if (background != NULL) {
      TexturedQuad_Create(background, engine);
      background->methods = (int)Sprite_methods;
      background->unknown_a4 = 1;
    }
    screen->background = background;
    file_name = 0;
    name_parts[1] = (int)"title.png";
    name_parts[2] = 0;
    *name_parts = (int)"title.png";
    String_AssignLimited((String *)&file_name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    VCALL(background, QUAD_LOAD_TEXTURE)(background, &file_name, 0);
    old_name = file_name;
    FREE(old_name);
    app = GetApp();
    screen_height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
    app2 = GetApp();
    Sprite_SetSize((Quad *)screen->background, 0, 0,
                   VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer) * 0x10000,
                   screen_height * 0x10000);
    screen->blink_timer = 0;
  }
  return screen;
}

int TitleScreen_Render(TitleScreen *screen) {
  BrewHelpers *helpers;
  App *app;
  int prompt_y;
  TextDrawer *drawer;
  App *app2;
  char *prompt_text;

  Sprite_Render((Quad *)screen->background, 0);
  helpers = GET_HELPER();
  if (screen->blink_timer < 24) {
    app = helpers->GetAppInstance();
    prompt_y = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) - 20;
    drawer = GetApp()->game->text;
    prompt_text = "Press OK";
  } else {
    app2 = helpers->GetAppInstance();
    prompt_y = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) - 20;
    drawer = GetApp()->game->text;
    prompt_text = (char *)other_prompt_text;
  }
  TextDrawer_DrawText(drawer, prompt_text, 10, prompt_y, 10, 1);
  return 1;
}

int TitleScreen_Update(TitleScreen *screen) {
  unsigned char blink;
  App *app;
  App *app2;
  App *app3;

  blink = *(signed char *)&screen->blink_timer;
  screen->blink_timer = (signed char)(blink + 1);
  if ((unsigned int)((blink + 1) & 255) > 35) {
    screen->blink_timer = 0;
  }
  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 81);
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_SELECT) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 5);
  }
  return 1;
}

MethodOffsets2 *TitleScreen_Destroy(TitleScreen *screen, int free_memory) {
  TexturedQuad *zero;

  screen->method_table = (MethodOffsets2 *)TitleScreen_methods;
  zero = NULL;
  if (screen->background != NULL) {
    VCALL(screen->background, QUAD_DESTROY)(screen->background, 1);
    screen->background = zero;
  }
  screen->blink_timer = 0;
  screen->method_table = (MethodOffsets2 *)Screen2_methods;
  if (free_memory != 0) {
    return (MethodOffsets2 *)operator_delete((int)screen);
  }
  return (MethodOffsets2 *)Screen2_methods;
}

int Screen_DrawBackground(Screen3 *screen, int unused) {
  App *app;
  App *app2;
  App *app3;

  if (screen->unknown_78 == 0) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_SET_DEPTH_WRITE)(app->game->renderer, 1);
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, screen->model, 1);
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_SET_DEPTH_WRITE)(app3->game->renderer, 0);
  }
  return 0;
}

void Screen_ToNormalisedPoint(Vec3 *point, View4 *view, int x, int y) {
  int height;
  int width;

  height = VCALL(view->unknown_ac, 44)(view->unknown_ac);
  width = VCALL(view->unknown_ac, 40)(view->unknown_ac);
  point->y = (height - y) * 0x20000 / VCALL(view->unknown_ac, 44)(view->unknown_ac) - 0x10000;
  point->z = 0x10000;
  point->x = x * 0x20000 / width - 0x10000;
}

int Screen_DestroyLevel(Screen5 *screen) {
  if (screen->level_view != NULL) {
    Level_Destroy(screen->level_view, 1);
    screen->level_view = NULL;
  }
  return 0;
}

int NewGameConfirm_HandleInput(Confirm *confirm) {
  int file_name;
  int name_storage[3];
  int header;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  BrewHelpers *helpers;
  ScreenManager *screens;
  int *file_manager;
  int file;
  int name_text;
  int next_screen;
  App *app5;
  App *app6;
  int *header_writer;
  int *first_note_writer;
  int *second_note_writer;
  int *closer;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (confirm->is_yes_selected == 1) {
      confirm->is_no_selected = 1;
      confirm->is_yes_selected = 0;
    } else {
      goto done;
    }
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (confirm->is_no_selected == 1) {
      confirm->is_yes_selected = 1;
      confirm->is_no_selected = 0;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
    app4 = GetApp();
    VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 80);
    helpers = GET_HELPER();
    if (confirm->is_no_selected == 1) {
      next_screen = 4;
      screens = helpers->GetAppInstance()->game->screens;
    } else {
      file_manager = helpers->GetAppInstance()->game->engine->files;
      file_name = 0;
      name_storage[1] = (int)"savedata.dat";
      name_storage[2] = 0;
      *name_storage = (int)"savedata.dat";
      String_AssignLimited((String *)&file_name, (ImageSource *)name_storage, 0);
      if (name_storage[2] != 0) {
        operator_delete_array(name_storage[1]);
      }
      file = VCALL(file_manager, FILE_OPEN)(file_manager, &file_name, 2);
      name_text = file_name;
      FREE(name_text);
      memcpy(&header, "NEW", 20);
      header_writer = file_manager;
      VCALL(header_writer, 16)(header_writer, file, &header, 10);
      first_note_writer = file_manager;
      VCALL(first_note_writer, 16)(first_note_writer, file, "NOT1", 10);
      second_note_writer = file_manager;
      VCALL(second_note_writer, 16)(second_note_writer, file, "NOT2", 10);
      closer = file_manager;
      VCALL(closer, 8)(closer, file);
      GetApp()->game->level_number = 0;
      next_screen = 8;
      screens = GetApp()->game->screens;
    }
    ScreenManager_ChangeScreen(screens, next_screen);
  }
  app5 = GetApp();
  if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_CLEAR) != 0) {
    ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
  }
  app6 = GetApp();
  VCALL(app6->game->input, INPUT_CLEAR_ALL_KEYS)(app6->game->input);
done:;
  return 1;
}

int NewGameConfirm_Render(Screen *screen) {
  App *app;
  App *app2;
  int warning_height;
  App *app3;
  int question_height;
  BrewHelpers *helpers;
  App *app4;
  int yes_y;
  TextDrawer *yes_text;
  App *app5;
  int yes_font;
  BrewHelpers *helpers2;
  App *app6;
  int no_y;
  TextDrawer *no_text;
  App *app7;
  int no_font;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  warning_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Your current progress will be lost, ", 0, (warning_height >> 1) - 20, 14,
                      1);
  app3 = GetApp();
  question_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Are you sure you want to continue\?", 0, question_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (screen->unknown_4 == 1) {
    app4 = helpers->GetAppInstance();
    yes_y = (VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer) >> 1) + 25;
    yes_font = 13;
    yes_text = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) + 25;
    yes_text = GetApp()->game->text;
    yes_font = 14;
  }
  TextDrawer_DrawText(yes_text, "YES", 0, yes_y, yes_font, 1);
  helpers2 = GET_HELPER();
  if (screen->unknown_8 == 1) {
    app6 = helpers2->GetAppInstance();
    no_y = (VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) >> 1) + 40;
    no_font = 13;
    no_text = GetApp()->game->text;
  } else {
    app7 = helpers2->GetAppInstance();
    no_y = (VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer) >> 1) + 40;
    no_text = GetApp()->game->text;
    no_font = 14;
  }
  TextDrawer_DrawText(no_text, "NO", 0, no_y, no_font, 1);
  return 1;
}

int SoundPromptScreen_Render(Screen *screen) {
  App *app;
  int height;
  App *app2;
  int width;
  BrewHelpers *helpers;
  App *app3;
  int yes_y;
  App *app4;
  int yes_x;
  TextDrawer *yes_drawer;
  App *app5;
  App *app6;
  int yes_colour;
  BrewHelpers *helpers2;
  App *app7;
  int no_y;
  App *app8;
  int no_x;
  TextDrawer *no_drawer;
  App *app9;
  App *app10;
  int no_colour;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "ENABLE SOUND\?", width >> 1, height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (screen->unknown_4 == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) + 15;
    app4 = GetApp();
    yes_x = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1;
    yes_colour = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) + 15;
    app6 = GetApp();
    yes_x = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1;
    yes_drawer = GetApp()->game->text;
    yes_colour = 14;
  }
  TextDrawer_DrawText(yes_drawer, "YES", yes_x, yes_y, yes_colour, 1);
  helpers2 = GET_HELPER();
  if (screen->unknown_8 == 1) {
    app7 = helpers2->GetAppInstance();
    no_y = (VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer) >> 1) + 30;
    app8 = GetApp();
    no_x = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer) >> 1;
    no_colour = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app9 = helpers2->GetAppInstance();
    no_y = (VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer) >> 1) + 30;
    app10 = GetApp();
    no_x = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer) >> 1;
    no_drawer = GetApp()->game->text;
    no_colour = 14;
  }
  TextDrawer_DrawText(no_drawer, "NO", no_x, no_y, no_colour, 1);
  return 1;
}

int SoundPromptScreen_Update(Screen *screen) {
  App *app;
  App *app2;
  App *app3;
  BrewHelpers *helpers;
  App *app4;
  App *app5;

  app = GetApp();
  if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_DOWN) != 0) {
    if (screen->unknown_4 == 1) {
      screen->unknown_4 = 0;
      screen->unknown_8 = 1;
    } else {
      goto done;
    }
  }
  app2 = GetApp();
  if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_UP) != 0) {
    if (screen->unknown_8 == 1) {
      screen->unknown_8 = 0;
      screen->unknown_4 = 1;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (VCALL(app3->game->input, INPUT_IS_KEY_DOWN)(app3->game->input, KEY_SELECT) != 0) {
    helpers = GET_HELPER();
    if (screen->unknown_8 == 1) {
      helpers->GetAppInstance()->game->is_sound_on = 0;
    } else {
      helpers->GetAppInstance()->game->is_sound_on = 1;
      if (GetApp()->game->sound->volume == 0) {
        SoundPlayer_SetVolume(GetApp()->game->sound, 40);
      }
    }
    ScreenManager_ChangeScreen(GetApp()->game->screens, 3);
  }
  app4 = GetApp();
  if (VCALL(app4->game->input, INPUT_IS_KEY_DOWN)(app4->game->input, KEY_CLEAR) != 0) {
    Game_Quit(GetApp()->game);
  }
  app5 = GetApp();
  VCALL(app5->game->input, INPUT_CLEAR_ALL_KEYS)(app5->game->input);
done:;
  return 1;
}

// Draws the page that lists the controls.
int ControlsScreen_Render(void) {
  App *app;
  App *app2;
  int screen_height;
  App *app3;
  int title_x;
  App *app4;
  int body_height;
  App *app5;
  int prompt_height;
  App *app6;
  int prompt_x;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 81);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  screen_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  app3 = GetApp();
  title_x = (VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "CONTROLS", title_x, screen_height - 250, 14, 1);
  app4 = GetApp();
  body_height = VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer);
  TextDrawer_DrawScrollingText(GetApp()->game->text, 30, body_height - 225, 10, 1, 12);
  app5 = GetApp();
  prompt_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  prompt_x = (VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 1;
}

Quad *MenuScreen_Render(Screen4 *screen) {
  int is_shown;
  int is_blink_on;
  Quad *sprite;

  if (screen->unknown_3c != 0) {
    screen->unknown_38 = 1;
  }
  if (screen->quad_2 != NULL) {
    Sprite_Render(screen->quad_2, 0);
  }
  if (screen->quad_4 != NULL) {
    is_shown = screen->is_shown;
    if (is_shown != 0) {
      is_blink_on = screen->is_blink_on;
      if (is_blink_on != 0) {
        Sprite_Render(screen->quad_4, 0);
      }
    }
  }
  if (screen->quad != NULL) {
    Sprite_Render(screen->quad, 0);
  }
  sprite = screen->quad_3;
  if (sprite != NULL && screen->unknown_10 == 0) {
    return Sprite_Render(sprite, screen->unknown_10);
  }
  return sprite;
}

int QuitConfirm_Render(Screen *screen) {
  App *app;
  App *app2;
  int title_height;
  BrewHelpers *helpers;
  App *app3;
  int yes_y;
  TextDrawer *yes_text;
  App *app4;
  int yes_font;
  BrewHelpers *helpers2;
  App *app5;
  int no_y;
  TextDrawer *no_text;
  App *app6;
  int no_font;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app2 = GetApp();
  title_height = VCALL(app2->game->engine->renderer, RENDERER_GET_HEIGHT)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "QUIT GAME\?", 0, title_height >> 1, 14, 1);
  helpers = GET_HELPER();
  if (screen->unknown_4 == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) + 15;
    yes_font = 13;
    yes_text = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (VCALL(app4->game->engine->renderer, RENDERER_GET_HEIGHT)(app4->game->engine->renderer) >> 1) + 15;
    yes_text = GetApp()->game->text;
    yes_font = 14;
  }
  TextDrawer_DrawText(yes_text, "YES", 0, yes_y, yes_font, 1);
  helpers2 = GET_HELPER();
  if (screen->unknown_8 == 1) {
    app5 = helpers2->GetAppInstance();
    no_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) + 30;
    no_font = 13;
    no_text = GetApp()->game->text;
  } else {
    app6 = helpers2->GetAppInstance();
    no_y = (VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer) >> 1) + 30;
    no_text = GetApp()->game->text;
    no_font = 14;
  }
  TextDrawer_DrawText(no_text, "NO", 0, no_y, no_font, 1);
  return 1;
}
