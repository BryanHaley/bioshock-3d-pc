// The running game: the current level, its difficulty and the switch from one level to the next.

#include "bioshock.h"

Game *Game_Create(Game *game, Engine *engine) {
  if (game == NULL) {
    game = (Game *)operator_new(748);
    if (game == NULL) {
      game = NULL;
      return game;
    }
  }
  BioshockGame_Create((BioshockGame *)game);
  game->methods = (int)Game_methods;
  return game;
}

// Tells any two characters that bump into each other.
void Game_CheckEntityCollisions(int world) {
  Vec3 second_position;
  Vec3 first_position;
  unsigned int first_index;
  int next_index;
  unsigned int i;
  EntitySlot *first_slot;
  EntitySlot *second_slot;
  EntitySlot *hit_slot;
  Entity *hit_entity;
  EntitySlot *source_slot;
  Entity *source_entity;
  EntitySlot *reply_slot;
  Entity *reply_entity;
  EntitySlot *other_slot;
  Entity *other_entity;

  first_index = 0;
  while (GetApp()->game->entity_count > first_index) {
    next_index = (first_index + 1) & 255;
    for (i = next_index; GetApp()->game->entity_count > i; i = (i + 1) & 255) {
      first_slot = (EntitySlot *)&GetApp()->game->entities[first_index];
      VCALL(first_slot->entity, ENTITY_GET_POSITION)(&first_position, first_slot->entity);
      second_slot = (EntitySlot *)&GetApp()->game->entities[i];
      VCALL(second_slot->entity, ENTITY_GET_POSITION)(&second_position, second_slot->entity);
      if (Circles_Overlap(world, &first_position, &second_position, 0x20000, 0x20000) != 0) {
        hit_slot = (EntitySlot *)&GetApp()->game->entities[i];
        hit_entity = hit_slot->entity;
        source_slot = (EntitySlot *)&GetApp()->game->entities[first_index];
        source_entity = source_slot->entity;
        SendEntityEvent(GetApp()->game->dispatcher, source_entity, hit_entity, 0, 2, NULL);
        reply_slot = (EntitySlot *)&GetApp()->game->entities[first_index];
        reply_entity = reply_slot->entity;
        other_slot = (EntitySlot *)&GetApp()->game->entities[i];
        other_entity = other_slot->entity;
        SendEntityEvent(GetApp()->game->dispatcher, other_entity, reply_entity, 0, 2, NULL);
      }
    }
    first_index = next_index;
  }
}

int Game_CheckSaveSpace(Game4 *game) {
  int file_name;
  int *file_manager;
  int file;
  int old_name;

  file_manager = game->unknown_1cc->unknown_8;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(file_manager, FILE_OPEN)(file_manager, &file_name, 1);
  old_name = file_name;
  FREE(old_name);
  if (file != 0 && VCALL(game->unknown_1cc->unknown_8, 48)(game->unknown_1cc->unknown_8, file) >= 104000) {
    game->unknown_278 = 0;
    return VCALL(game->unknown_1cc->unknown_8, 8)(game->unknown_1cc->unknown_8, file);
  }
  game->unknown_278 = 1 - SaveGame_HasFreeSpace((Game6 *)game, 104000);
  return VCALL(game->unknown_1cc->unknown_8, 8)(game->unknown_1cc->unknown_8, file);
}

int Game_ClearInput(Game *game) {
  App *app;

  app = GetApp();
  VCALL(app->game->input, INPUT_CLEAR_ALL_KEYS)(app->game->input);
  return 0;
}

void Game_ClearPauseOverride(Game *game) { game->unknown_1b4 = 0; }

int Game_ContinueLoading(Game7 *game) {
  if (Level_LoadStep(game->level_view) != 0) {
    Game_SetState((GameState *)game, 2);
    return 1;
  }
  Game_SetState((GameState *)game, 0);
  return 0;
}

void Game_DeleteEmptyDataFiles(BioshockGame *game) {
  char *save_name;
  int save_string;
  char file_name[12];
  int name;
  char *name_pointer;
  int *file_system;
  int file;
  int save_chars;
  App *app;
  BrewHelpers *helpers;
  App *app2;
  int *remover;
  int remove_chars;
  App *app3;
  int index;
  int *part_system;
  int part_file;
  int open_chars;
  App *app4;
  BrewHelpers *helpers2;
  App *app5;
  int *part_remover;
  int part_remove_chars;
  App *app6;

  save_name = "savedata.dat";
  file_system = GetApp()->game->engine->files;
  String_CreateFromTextRef((String *)&save_string, (ImageSource *)&save_name, NULL);
  file = VCALL(file_system, FILE_OPEN)(file_system, &save_string, 1);
  save_chars = save_string;
  FREE(save_chars);
  if (file != 0) {
    app = GetApp();
    helpers = GET_HELPER();
    if (VCALL(app->game->engine->files, FILE_GET_SIZE)(app->game->engine->files, file) == 0) {
      app2 = helpers->GetAppInstance();
      VCALL(app2->game->engine->files, FILE_CLOSE)(app2->game->engine->files, file);
      remover = GetApp()->game->engine->files;
      String_CreateFromTextRef((String *)&save_string, (ImageSource *)&save_name, NULL);
      VCALL(remover, 12)(remover, &save_string);
      remove_chars = save_string;
      FREE(remove_chars);
    } else {
      app3 = helpers->GetAppInstance();
      VCALL(app3->game->engine->files, FILE_CLOSE)(app3->game->engine->files, file);
    }
  }
  index = 1;
  do {
    SPRINTF(file_name, "bio%d.dat", index);
    part_system = GetApp()->game->engine->files;
    name_pointer = file_name;
    String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
    part_file = VCALL(part_system, 4)(part_system, &name, 1);
    open_chars = name;
    FREE(open_chars);
    if (part_file != 0) {
      app4 = GetApp();
      helpers2 = GET_HELPER();
      if (VCALL(app4->game->engine->files, FILE_GET_SIZE)(app4->game->engine->files, part_file) == 0) {
        app5 = helpers2->GetAppInstance();
        VCALL(app5->game->engine->files, FILE_CLOSE)(app5->game->engine->files, part_file);
        part_remover = GetApp()->game->engine->files;
        name_pointer = file_name;
        String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
        VCALL(part_remover, 12)(part_remover, &name);
        part_remove_chars = name;
        FREE(part_remove_chars);
      } else {
        app6 = helpers2->GetAppInstance();
        VCALL(app6->game->engine->files, FILE_CLOSE)(app6->game->engine->files, part_file);
      }
    }
    index++;
  } while (index < 8);
}

void Game_DrawPassword(Game *game) {
  char spaced_password[100];
  unsigned int index;
  TextDrawer *drawer;
  App *(*get_app)();
  App *app;
  int height;
  App *app2;
  int height_2;
  App *app3;
  int height_3;
  App *app4;
  int row_y;
  App *app5;
  int row_y_2;
  App *app6;
  int y;
  App *app7;
  char *text;
  int style;
  int length;

  if (game->has_password == 0) {
    return;
  }
  memcpy(spaced_password, table_62, 100);
  STRCPY(spaced_password, game->password);
  index = 0;
  length = 0;
  for (; (unsigned int)STRLEN(game->password) > index; index++) {
    if ((index & 3) == 0 && index != 0) {
      spaced_password[length] = 45;
      length++;
    }
    *(signed char *)&spaced_password[length] = *(signed char *)&game->password[index];
    length++;
  }
  if (game->screens->current_screen == 11) {
    drawer = GetApp()->game->text;
    y = 230;
    text = spaced_password;
    style = 7;
  } else {
    get_app = GET_HELPER()->GetAppInstance;
    if (game->screens->current_screen == 8) {
      app = get_app();
      height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "Use this password to access your", 0, (height >> 1) - 45, 6, 1);
      app2 = GetApp();
      height_2 = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "inventory in Bioshock3d chapter 2.", 0, (height_2 >> 1) - 30, 6, 1);
      app3 = GetApp();
      height_3 = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
      TextDrawer_DrawText(GetApp()->game->text, spaced_password, 0, height_3 >> 1, 7, 1);
      app4 = GetApp();
      row_y = (VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer) >> 1) + 30;
      TextDrawer_DrawText(GetApp()->game->text, "The password can also be viewed", 0, row_y, 6, 1);
      app5 = GetApp();
      row_y_2 = (VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer) >> 1) + 45;
      TextDrawer_DrawText(GetApp()->game->text, "from 'OPTIONS' of Main Menu.", 0, row_y_2, 6, 1);
      app6 = GetApp();
      y = VCALL(app6->game->renderer, RENDERER_GET_HEIGHT)(app6->game->renderer) - 20;
      style = 10;
      drawer = GetApp()->game->text;
      text = "Press OK";
    } else {
      app7 = get_app();
      y = (VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer) >> 1) - 10;
      drawer = GetApp()->game->text;
      text = spaced_password;
      style = 7;
    }
  }
  TextDrawer_DrawText(drawer, text, 0, y, style, 1);
}

Entity *Game_FindEntityById(Game *game, int id) {
  unsigned int i;
  EntitySlot *slot;
  EntitySlot *found_slot;

  for (i = 0; game->entity_count > i; i++) {
    slot = (EntitySlot *)&GetApp()->game->entities[i];
    if (slot->entity->id == id) {
      found_slot = (EntitySlot *)&GetApp()->game->entities[i];
      return found_slot->entity;
    }
  }
  return NULL;
}

Entity *Game_FindEntityByName(Game *game, char *name) {
  unsigned int i;
  EntitySlot *slot;
  EntitySlot *named_slot;
  EntitySlot *found_slot;

  for (i = 0; game->entity_count > i; i++) {
    slot = (EntitySlot *)&game->entities[i];
    if (slot->entity != NULL) {
      named_slot = (EntitySlot *)&GetApp()->game->entities[i];
      if (STRCMP(VCALL(named_slot->entity, ENTITY_GET_NAME)(named_slot->entity), name) == 0) {
        found_slot = (EntitySlot *)&GetApp()->game->entities[i];
        return found_slot->entity;
      }
    }
  }
  return NULL;
}

Sector *Game_FindSectorByName(Game *game, char *name) {
  unsigned int index;
  SectorSlot *slot;
  SectorSlot *found_slot;

  index = 0;
  while (*(unsigned int *)&game->sectors.count > index) {
    slot = (SectorSlot *)&game->sectors.items[index];
    if (STRCMP(slot->sector->name, name) != 0) {
      index++;
      continue;
    }
    found_slot = (SectorSlot *)&game->sectors.items[index];
    return found_slot->sector;
  }
  return NULL;
}

Sector *Game_FindSectorOfObject(Game *game, SecurityDeviceBase *object) {
  Vec3 position;
  unsigned int index;
  SectorSlot *slot;
  SectorSlot *found_slot;
  SecurityDeviceBase *target;

  index = 0;
  while (*(unsigned int *)&game->sectors.count > index) {
    target = object;
    VCALL(target, ENTITY_GET_POSITION)(&position, target);
    slot = (SectorSlot *)&game->sectors.items[index];
    if (Bounds_ContainsPoint((Bounds2 *)((int)slot->sector + 624), &position) == 0) {
      index++;
      continue;
    }
    found_slot = (SectorSlot *)&game->sectors.items[index];
    return found_slot->sector;
  }
  return NULL;
}

void Game_Initialise(Game3 *game) {
  Shell *shell;
  AnyData *hud_font;
  AnyData *small_font;
  int unused;

  game->unknown_278 = 0;
  game->download_manager = DownloadManager_Create(NULL);
  shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback(shell, 0x1001003, (int)game + 484);
  game->unknown_238 = 0;
  game->unknown_24c = 13;
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  game->angle_x = Font_Create(NULL);
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  Font_Load(game->angle_x, "ken_10x10.fnt", 0);
  hud_font = Font_Create(NULL);
  game->angle_x_2 = hud_font;
  Font_Load(hud_font, "hud_font_14x14.fnt", 0);
  small_font = Font_Create(NULL);
  game->angle_x_3 = small_font;
  Font_Load(small_font, "ken_10x12.fnt", 0);
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  game->text_drawer = TextDrawer_Create(NULL);
  game->sound_player = SoundPlayer_Create(NULL, GetApp()->game->engine);
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  game->screen_manager = ScreenManager_Create(NULL);
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  game->level_view = Level_Create(NULL);
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  game->save = SaveGame_Create(NULL);
  Game_CheckSaveSpace((Game4 *)game);
  Level_LoadSoundSetting(game->level_view);
  SoundPlayer_SetUpMedia(GetApp()->game->sound);
  game->unknown_26c = 0;
  game->unknown_270 = 0;
  Log_Print(GetApp()->game->engine->log, (char *)table_63, 1);
  GetApp()->game->renderer->unknown_38 = 0;
  Graphics_SetColourKey(255, 0, 255, unused);
}

// Called when the phone interrupts the game: pauses, stops downloads and sound.
int Game_Interrupt(Game *game, int event, Engine *word_param, int long_param) {
  App *app;

  if (game->screens->current_screen == 8) {
    if (game->state == 2) {
      if (game->level->state == 10 && game->level->pause_menu != NULL) {
        game->level->pause_menu->page = 1;
      }
      if (game->level->state == 25 || game->level->state == 27) {
        DownloadManager_Cancel(GetApp()->game->downloads);
      }
      if (game->level->previous_state == 25 || game->level->previous_state == 27) {
        DownloadManager_Cancel(GetApp()->game->downloads);
      }
      if (game->level->pause_menu != NULL) {
        game->level->pause_menu->selection = 1;
      }
    }
    Game_SetState((GameState *)game, 3);
  } else if ((game->screens->current_screen == 16 || game->screens->current_screen == 4 ||
              game->screens->current_screen == 6) &&
             game->state == 2) {
    if (game->level->state == 25 || game->level->state == 27) {
      DownloadManager_Cancel(GetApp()->game->downloads);
    }
    if (game->level->previous_state == 25 || game->level->previous_state == 27) {
      DownloadManager_Cancel(GetApp()->game->downloads);
    }
  }
  SoundPlayer_Stop2(GetApp()->game->sound);
  app = GetApp();
  VCALL(app->game->input, INPUT_CLEAR_ALL_KEYS)(app->game->input);
  return 0;
}

// Records which sector the thing is in and notes enemies standing in water.
int Game_IsEntityInWater(Game *game, EntityView4 *entity) {
  Vec3 position;
  unsigned int index;
  SectorSlot *slot;
  SectorSlot *found_slot;
  int has_water;
  EntityView4 *target;

  target = entity;
  VCALL(target, ENTITY_GET_POSITION)(&position, target);
  position.y += 0x40000;
  index = 0;
  while (*(unsigned int *)&game->sectors.count > index) {
    slot = (SectorSlot *)&game->sectors.items[index];
    if (Bounds_ContainsPoint((Bounds2 *)((int)slot->sector + 624), &position) == 0) {
      index++;
      continue;
    }
    entity->sector_index = (signed char)index;
    found_slot = (SectorSlot *)&game->sectors.items[index];
    has_water = found_slot->sector->is_active;
    if (has_water != 0) {
      if (entity->unknown_78 != 0 && (entity->unknown_4 == 14 || entity->unknown_4 == 15 || entity->unknown_4 == 16) &&
          entity->unknown_230 == 0) {
        EntityList_Append(&GetApp()->game->entities_in_water, (Entity *)entity);
      }
      return 1;
    }
    index++;
  }
  return 0;
}

int Game_IsPauseBlocked(Game *game) {
  if (game->unknown_1b4 == 0 && GetApp()->game->level != NULL) {
    if (game->state == 2) {
      if (Level_IsWorldVisible(GetApp()->game->level) != 0 && GetApp()->game->level->player->is_controls_locked == 0) {
        return 1;
      }
      if (GetApp()->game->level->state == 10 && GetApp()->game->level->previous_state == 35 &&
          GetApp()->game->level->player->is_controls_locked == 0) {
        return 1;
      }
    } else if (game->state == 0 && (GetApp()->game->level->load_step == 70 || GetApp()->game->level->load_step == 72 ||
                                    GetApp()->game->level->load_step == 64)) {
      return 1;
    }
  }
  return 0;
}

int Game_IsPointInWater(Game *game, Vec3 *point) {
  Vec3 position;
  unsigned int index;
  Group *slot;
  int result;

  position.x = point->x;
  position.y = point->y;
  position.z = point->z;
  index = 0;
  while (*(unsigned int *)&game->water_sectors.count > index) {
    slot = (Group *)&game->water_sectors.items[index];
    if (Bounds_ContainsPoint(&slot->area->bounds, &position) == 0) {
      index++;
      continue;
    }
    result = 1;
    return result;
  }
  result = 0;
  return result;
}

int Game_QueueKeyRelease(Game *game, int key) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = game->pressed_key_count + 1;
  if (*(unsigned int *)&game->pressed_key_capacity < needed) {
    new_capacity = game->pressed_key_capacity + game->pressed_key_growth;
    game->pressed_key_capacity = new_capacity;
    if (new_capacity < needed) {
      game->pressed_key_capacity = needed;
    }
    game->pressed_keys = REALLOC(game->pressed_keys, game->pressed_key_capacity * 2);
  }
  index = game->pressed_key_count;
  game->pressed_key_count = index + 1;
  game->pressed_keys[index] = key;
  return 0;
}

void Game_Quit(Game *game) {
  App_Close(GetApp());
  SoundPlayer_Stop2(GetApp()->game->sound);
}

void Game_ReleaseQueuedKeys(Game *game) {
  unsigned int i;
  App *app;

  for (i = 0; *(unsigned int *)&game->pressed_key_count > i; i++) {
    app = GetApp();
    VCALL(app->game->input, INPUT_CLEAR_KEY)(app->game->input, *(unsigned short *)&game->pressed_keys[i]);
  }
  game->pressed_key_count = 0;
}

void Game_RestorePreviousState(Game *game) { Game_SetState((GameState *)game, game->previous_state); }

void Game_SetPauseOverride(Game *game) { game->unknown_1b4 = 1; }

void Game_SetState(GameState *game, int new_state) {
  if (game->state != new_state) {
    game->previous_state = *(signed char *)&game->state;
    game->state = (signed char)new_state;
  }
}

void Game_SetStateFlag(Game *game, int value) { game->value = (signed char)value; }

int Game_ShouldSkipFrame(Game2 *game) {
  int now;
  unsigned int elapsed;
  int frames;

  if (game->target_frame_rate > 20) {
    return 0;
  }
  now = AEE_GETTIMEMS();
  game->current_time = now;
  elapsed = now - game->second_start_time;
  game->elapsed_time = elapsed;
  if (elapsed >= 1000) {
    game->second_start_time = now;
    game->elapsed_time = 0;
    game->frame_rate = game->frame_count;
    frames = 1;
  } else {
    if (elapsed / *(unsigned int *)&game->frame_count <= 1000 / game->target_frame_rate) {
      return 1;
    }
    frames = game->frame_count + 1;
  }
  game->frame_count = frames;
  return 0;
}

int Game_ShowInsufficientSpace(Game *game) {
  App *app;
  int height_1;
  App *app2;
  int height_2;
  App *app3;
  int height_3;
  App *app4;
  int fourth_y;
  App *app5;
  int prompt_y;
  App *app6;
  App *app7;
  App *app8;
  App *app9;

  app = GetApp();
  height_1 = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "BioShock 3D", 0, (height_1 >> 1) - 40, 0, 1);
  app2 = GetApp();
  height_2 = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Insufficient space!", 0, (height_2 >> 1) - 20, 0, 1);
  app3 = GetApp();
  height_3 = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Please delete some", 0, height_3 >> 1, 0, 1);
  app4 = GetApp();
  fourth_y = (VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer) >> 1) + 20;
  TextDrawer_DrawText(GetApp()->game->text, "files and try again.", 0, fourth_y, 0, 1);
  app5 = GetApp();
  prompt_y = (VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer) >> 1) + 40;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", 0, prompt_y, 0, 1);
  app6 = GetApp();
  VCALL(app6->game->renderer, RENDERER_BEGIN_FRAME)(app6->game->renderer);
  TextDrawer_Flush(game->text, 0);
  app7 = GetApp();
  VCALL(app7->game->renderer, RENDERER_END_FRAME)(app7->game->renderer);
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SELECT) == 0) {
    app9 = GetApp();
    if (VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_CLEAR) == 0) {
      return 0;
    }
  }
  Game_Quit(game);
  return 0;
}

int Game_Tick(Game *game) {
  App *app;

  app = GetApp();
  VCALL(app->game->engine->timer, 24)(app->game->engine->timer);
  if (game->is_out_of_space != 0) {
    Game_ShowInsufficientSpace(game);
  } else {
    ScreenManager_Update(game->screens, 0);
    if (Game_UpdateLoading((Game2 *)game, game->state) == 0) {
      ScreenManager_Render(game->screens);
    }
    Game_ReleaseQueuedKeys(game);
    TextDrawer_Clear(game->text);
  }
  return 0;
}

// Throws away the old level, loads the next one and starts it, a step at a time.
int Game_UpdateLoading(Game2 *game, int load_step) {
  char message[128];
  App *app;
  TextureManager *textures;
  unsigned int index;
  Slot5 *slot;
  LoadingScreen *loading_screen;
  App *app2;
  App *app3;
  LoadingScreen *current_screen;

  if (game->level == NULL) {
    game->level = Level_Create(NULL);
    return 0;
  }
  if (game->needs_cleanup != 0) {
    if (GetApp()->game->sound != NULL) {
      app = GetApp();
      VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
    }
    Level_Unload(GetApp()->game->level);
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
    game->needs_cleanup = 0;
    if (game->screens->current_screen == 8) {
      LoadingScreen_ShowTip(ScreenManager_GetLoadingScreen(game->screens), 0);
    }
    if (GetApp()->game->level_number == 7) {
      ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
    }
  }
  switch ((unsigned int)load_step) {
  case 3:
    ResumePrompt_Update(GetApp()->game->screens->resume_prompt, 0);
    ResumePrompt_Draw(GetApp()->game->screens->resume_prompt);
    break;
  case 0:
    if (game->screens->current_screen == 8) {
      LoadingScreen_FinishIfReady(ScreenManager_GetLoadingScreen(game->screens));
    }
    if (game->level->state != 18) {
      app3 = GetApp();
      VCALL(app3->game->renderer, RENDERER_SET_TEXTURE)(app3->game->renderer, -1);
      game->unknown_254 = 0;
      return 0;
    }
    if (Game_ShouldSkipFrame(game) == 0) {
      if (game->level->fade_mode == 0 && game->level->fade_alpha <= 40) {
        Level_ChangeState(game->level, 35, 10);
      }
      game->level->state_timer = 10;
      VCALL(game->renderer, RENDERER_BEGIN_FRAME)(game->renderer);
      VCALL(game->renderer, RENDERER_BEGIN_2D)(game->renderer);
      loading_screen = ScreenManager_GetLoadingScreen(game->screens);
      current_screen = loading_screen;
      VCALL(current_screen, SCREEN_RENDER)(current_screen);
      VCALL(game->renderer, RENDERER_END_2D)(game->renderer);
      TextDrawer_Flush(GetApp()->game->text, 0);
      Level_UpdateFade(game->level);
      VCALL(game->renderer, RENDERER_END_FRAME)(game->renderer);
    }
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_SET_TEXTURE)(app2->game->renderer, -1);
    break;
  case 2:
    if (Game_ShouldSkipFrame(game) == 0) {
      Level_UpdateWorld(game->level, GetApp()->game->engine->unknown_4c);
    }
    Level_Render(game->level);
    break;
  default:
    return 0;
  }
  return 1;
}

int Game_Destroy(Game *game, int free_memory) {
  int result;

  game->methods = (int)Game_methods;
  result = BioshockGame_Destroy((BioshockGame *)game, 0);
  if (free_memory != 0) {
    return operator_delete((int)game);
  }
  return result;
}

void Object_DoNothing(void) {}

int Object_ReturnTrue(void) { return 1; }

int Object_ReturnTrue2(void) { return 1; }

BioshockGame *BioshockGame_Create(BioshockGame *game) {
  char message[100];
  int index_name;
  int name_parts[3];
  App *app;
  Engine *engine;
  int name_chars;
  int index;
  Entry6 *entry;

  if (game == NULL) {
    game = (BioshockGame *)operator_new(748);
    if (game == NULL) {
      game = NULL;
      return game;
    }
  }
  GameBase_Create((GameBase *)game);
  game->methods = (int)BioshockGame_methods;
  Array_Construct((int)game + 160, (int)game + 436, 12, (int)Vec3_CreateEmpty);
  game->unknown_258 = (int)KeyList_methods;
  game->pressed_key_growth = 16;
  game->pressed_key_capacity = 0;
  game->pressed_keys = (int)MALLOC(0);
  game->pressed_key_count = 0;
  app = GetApp();
  game->app = app;
  SPRINTF(message, "heap started %d", app->unknown_34);
  engine = game->app->engine;
  game->engine = engine;
  game->renderer = (LevelView *)engine->renderer;
  game->input = engine->input;
  game->state = 4;
  game->resources = engine->resources;
  game->level = NULL;
  index_name = 0;
  name_parts[1] = (int)"bio3d.idx";
  name_parts[2] = 0;
  *name_parts = (int)"bio3d.idx";
  String_AssignLimited((String *)&index_name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  ResourceManager_OpenIndex(game->engine->resources, (String *)&index_name);
  name_chars = index_name;
  FREE(name_chars);
  game->level_number = 0;
  game->unknown_230 = 0;
  game->unknown_206 = 0;
  index = 0;
  do {
    entry = (Entry6 *)((int)game + index * 12);
    entry->unknown_a0 = 0;
    index++;
    entry->unknown_a4 = 0;
  } while (index < 23);
  return game;
}

int BioshockGame_Destroy(BioshockGame *game, int free_memory) {
  int name;
  int *file_system;
  int file;
  int name_chars;
  App *app;
  MethodOffsets *methods;
  int result;

  game->methods = (int)BioshockGame_methods;
  file_system = GetApp()->game->engine->files;
  String_CreateLimited((String *)&name, "savedata.dat", NULL);
  file = VCALL(file_system, FILE_OPEN)(file_system, &name, 1);
  name_chars = name;
  FREE(name_chars);
  if (GetApp()->game->save != NULL && game->skip_save == 0) {
    SaveGame_CreateFile(GetApp()->game->save);
  }
  if (file != 0) {
    app = GetApp();
    VCALL(app->game->engine->files, FILE_CLOSE)(app->game->engine->files, file);
  }
  if (game->unknown_1e4 != NULL) {
    methods = game->unknown_1e4->methods;
    methods->effect_offset(game->unknown_1e4);
  }
  if (game->screens != NULL) {
    Menu_DestroyParts(game->screens, 1);
    game->screens = NULL;
  }
  if (game->small_font != NULL) {
    Array_Destroy(game->small_font, 1);
    game->small_font = NULL;
  }
  if (game->large_font != NULL) {
    Array_Destroy(game->large_font, 1);
    game->large_font = NULL;
  }
  if (game->medium_font != NULL) {
    Array_Destroy(game->medium_font, 1);
    game->medium_font = NULL;
  }
  if (game->text != NULL) {
    Menu_DestroyTwoParts(game->text, 1);
    game->text = NULL;
  }
  if (game->unknown_1d8 != 0) {
    operator_delete(game->unknown_1d8);
    game->unknown_1d8 = 0;
  }
  if (game->unknown_1dc != 0) {
    SaveGame_Destroy(game->unknown_1dc, 1);
    game->unknown_1dc = 0;
  }
  if (game->level != NULL) {
    Level_Destroy(game->level, 1);
    game->level = NULL;
  }
  Game_DeleteEmptyDataFiles(game);
  game->app->unknown_30->unknown_0->callback(game->app->unknown_30);
  game->app->unknown_30 = NULL;
  game->pressed_key_count = 0;
  if (game->save != 0) {
    SaveGame_Destroy(game->save, 1);
    game->save = 0;
  }
  if (game->downloads != NULL) {
    VCALL(game->downloads, OBJECT_DESTROY)(game->downloads, 1);
    game->downloads = NULL;
  }
  Game_DeleteEmptyDataFiles(game);
  if (game->sound != NULL) {
    VCALL(game->sound, SOUND_DESTROY)(game->sound, 1);
    game->sound = NULL;
  }
  game->unknown_258 = (int)KeyList_methods;
  if (game->pressed_keys != 0) {
    FREE(game->pressed_keys);
    game->pressed_keys = 0;
  }
  result = GameBase_Destroy((GameBase *)game, 0);
  if (free_memory != 0) {
    return operator_delete((int)game);
  }
  return result;
}

GameBase *GameBase_Create(GameBase *game) {
  PtrList *list;

  if (game == NULL) {
    game = (GameBase *)operator_new(160);
    if (game == NULL) {
      game = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    World_Create((World *)game);
    game->methods = (int)GameBase_methods;
    game->unknown_90 = 0;
    list = (PtrList *)operator_new(20);
    if (list != NULL) {
      list->unknown_0 = (int)PtrList_methods;
      list->growth = 16;
      list->capacity = 0;
      list->items = (int)MALLOC(0);
      list->count = 0;
    }
    game->pending = list;
    game->collision = TriggerSounds_Create(NULL);
  }
  return game;
}

int GameBase_Destroy(GameBase *game, int free_memory) {
  PtrList *list;
  int items;
  int result;

  game->methods = (int)GameBase_methods;
  list = game->pending;
  if (list != NULL) {
    list->unknown_0 = (int)PtrList_methods;
    list->count = 0;
    if (list->items != 0) {
      items = list->items;
      FREE(items);
      list->items = 0;
    }
    operator_delete((int)list);
    game->pending = NULL;
  }
  if (game->collision != NULL) {
    SmallObject_Destroy(game->collision, 1);
    game->collision = NULL;
  }
  result = World_Destroy((World *)game, 0);
  if (free_memory != 0) {
    return operator_delete((int)game);
  }
  return result;
}

GameValues *GameValues_Create(GameValues *values) {
  if (values == NULL) {
    values = (GameValues *)operator_new(260);
    if (values == NULL) {
      values = NULL;
      return values;
    }
  }
  values->methods = (int)GameValues_methods;
  GameValues_Load(values);
  return values;
}

void GameValues_Load(GameValues *values) {
  int text_file[68];
  char word[100];
  unsigned int column;
  unsigned int row;
  unsigned int index;

  TextFile_Create((TextFile *)text_file);
  if (TextFile_Open((TextFile *)text_file, "gamevalues.txt") != NULL) {
    TextFile_NextLine((TextFile *)text_file);
    row = 0;
    do {
      TextFile_ReadString((TextFile *)text_file, word, 100);
      column = 0;
      do {
        *(unsigned char *)(column * 21 + (int)values + row + 4) =
            (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
        column = (column + 1) & 255;
      } while (column < 9);
      TextFile_NextLine((TextFile *)text_file);
      row = (row + 1) & 255;
    } while (row < 21);
    index = 0;
    do {
      TextFile_ReadString((TextFile *)text_file, word, 100);
      *(unsigned char *)((int)values + index + 193) = (signed char)(int)TextFile_ReadInt((TextFile *)text_file);
      TextFile_NextLine((TextFile *)text_file);
      index = (index + 1) & 255;
    } while (index < 67);
  }
  TextFile_Destroy((TextFile *)text_file, 0);
}

World *World_Create(World *world) {
  if (world == NULL) {
    world = (World *)operator_new(148);
    if (world == NULL) {
      world = NULL;
      return world;
    }
  }
  world->methods = (int)World_methods;
  PtrList_Create(&world->list);
  PtrList_Create(&world->list_2);
  ModelList_Create(&world->list_3);
  ModelList_Create(&world->list_4);
  PtrList_Create(&world->list_5);
  PtrList_Create(&world->list_6);
  PtrList_Create(&world->list_7);
  EntityList_Reserve((PendingSectorList *)&world->list, 200);
  EntityList_Reserve((PendingSectorList *)&world->list_6, 5);
  EntityList_Reserve((PendingSectorList *)&world->list_7, 10);
  return world;
}

int World_Destroy(World *world, int free_memory) {
  int result;

  world->methods = (int)World_methods;
  world->list.unknown_8 = 0;
  world->list_2.unknown_8 = 0;
  world->list_3.unknown_8 = 0;
  world->list_4.unknown_8 = 0;
  world->list_5.unknown_8 = 0;
  world->list_6.unknown_8 = 0;
  world->list_7.unknown_8 = 0;
  PtrList_Destroy((List4 *)&world->list_7, 0);
  PtrList_Destroy((List4 *)&world->list_6, 0);
  PtrList_Destroy((List4 *)&world->list_5, 0);
  ModelList_Destroy((List6 *)&world->list_4, 0);
  ModelList_Destroy((List6 *)&world->list_3, 0);
  PtrList_Destroy((List4 *)&world->list_2, 0);
  result = PtrList_Destroy((List4 *)&world->list, 0);
  if (free_memory != 0) {
    return operator_delete((int)world);
  }
  return result;
}

int GetBalanceValue(int owner, unsigned int kind) {
  BrewHelpers *helpers;
  App *app;

  helpers = GET_HELPER();
  switch (kind) {
  default:
    return owner;
  case 0:
    return helpers->GetAppInstance()->game->level->values->max_eve;
  case 1:
    return helpers->GetAppInstance()->game->level->values->max_eve_upgraded;
  case 2:
    app = helpers->GetAppInstance();
    break;
  case 3:
    app = helpers->GetAppInstance();
    break;
  case 4:
    return AT(short, owner, 8);
  case 5:
    return AT(short, owner, 14);
  }
  return *(unsigned char *)&app->game->level->values->max_eve_hypos;
}

void Trap_ResetDelay(Trap *trap, int event) {
  if (event != 0 && event == 1) {
    trap->unknown_8 = GetApp()->game->level->values->unknown_cf;
  }
}
