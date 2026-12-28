// The running game: the current level, its difficulty and the switch from one level to the next.

#include "bioshock.h"

Game::Game(GameEngine *engine) {}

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
  while (*(unsigned int *)&GetApp()->game->list.entities_2.count > first_index) {
    next_index = (first_index + 1) & 255;
    for (i = next_index; *(unsigned int *)&GetApp()->game->list.entities_2.count > i; i = (i + 1) & 255) {
      first_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[first_index];
      GET_POSITION(first_slot->entity, &first_position);
      second_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      GET_POSITION(second_slot->entity, &second_position);
      if (Circles_Overlap(world, &first_position, &second_position, 0x20000, 0x20000) != 0) {
        hit_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
        hit_entity = hit_slot->entity;
        source_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[first_index];
        source_entity = source_slot->entity;
        SendEntityEvent((int)GetApp()->game->dispatcher, source_entity, hit_entity, 0, 2, NULL);
        reply_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[first_index];
        reply_entity = reply_slot->entity;
        other_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
        other_entity = other_slot->entity;
        SendEntityEvent((int)GetApp()->game->dispatcher, other_entity, reply_entity, 0, 2, NULL);
      }
    }
    first_index = next_index;
  }
}

int Game::CheckSaveSpace() {
  int file_name;
  FileManager *file_manager;
  int file;
  int old_name;

  file_manager = engine->files;
  String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
  file = VCALL(file_manager, FILE_OPEN)(file_manager, &file_name, 1);
  old_name = file_name;
  FREE(old_name);
  if (file != 0 && VCALL(engine->files, 48)(engine->files, file) >= 104000) {
    is_out_of_space = 0;
    return VCALL(engine->files, 8)(engine->files, file);
  }
  is_out_of_space = 1 - HasFreeSpace(104000);
  return VCALL(engine->files, 8)(engine->files, file);
}

int Game::ClearInput() {
  App *app;

  app = GetApp();
  app->game->input->ClearAllKeys();
  return 0;
}

void Game::ClearPauseOverride() { unknown_1b4 = 0; }

int Game::ContinueLoading() {
  if (level->LoadStep() != 0) {
    SetState(2);
    return 1;
  }
  SetState(0);
  return 0;
}

void BioshockGame::DeleteEmptyDataFiles() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char *name_pointer;
    int name;
    char file_name[12];
    int save_string;
    char *save_name;
  } together;
  auto &name_pointer = together.name_pointer;
  auto &name = together.name;
  auto &file_name = together.file_name;
  auto &save_string = together.save_string;
  auto &save_name = together.save_name;
#else
  char *save_name;
  int save_string;
  char file_name[12];
  int name;
  char *name_pointer;
#endif
  FileManager *file_system;
  int file;
  int save_chars;
  App *app;
  BrewHelpers *helpers;
  App *app2;
  FileManager *remover;
  int remove_chars;
  App *app3;
  int index;
  FileManager *part_system;
  int part_file;
  int open_chars;
  App *app4;
  BrewHelpers *helpers2;
  App *app5;
  FileManager *part_remover;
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
    helpers = (BrewHelpers *)GET_HELPER();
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
      helpers2 = (BrewHelpers *)GET_HELPER();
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

void Game::DrawPassword() {
  char spaced_password[100];
  unsigned int index;
  TextDrawer *drawer;
  App *(*get_app)(...);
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

  if (has_password == 0) {
    return;
  }
  memcpy(spaced_password, (void *)table_62, 100);
  STRCPY(spaced_password, ((char *)((int)this + 636)));
  index = 0;
  length = 0;
  for (; (unsigned int)STRLEN(((char *)((int)this + 636))) > index; index++) {
    if ((index & 3) == 0 && index != 0) {
      spaced_password[length] = 45;
      length++;
    }
    *(signed char *)&spaced_password[length] = *(signed char *)&((char *)((int)this + 636))[index];
    length++;
  }
  if (screens->current_screen == 11) {
    drawer = GetApp()->game->text;
    y = 230;
    text = spaced_password;
    style = 7;
  } else {
    get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (screens->current_screen == 8) {
      app = get_app();
      height = app->game->renderer->GetHeight();
      GetApp()->game->text->DrawText("Use this password to access your", 0, (height >> 1) - 45, 6, 1);
      app2 = GetApp();
      height_2 = app2->game->renderer->GetHeight();
      GetApp()->game->text->DrawText("inventory in Bioshock3d chapter 2.", 0, (height_2 >> 1) - 30, 6, 1);
      app3 = GetApp();
      height_3 = app3->game->renderer->GetHeight();
      GetApp()->game->text->DrawText(spaced_password, 0, height_3 >> 1, 7, 1);
      app4 = GetApp();
      row_y = (app4->game->renderer->GetHeight() >> 1) + 30;
      GetApp()->game->text->DrawText("The password can also be viewed", 0, row_y, 6, 1);
      app5 = GetApp();
      row_y_2 = (app5->game->renderer->GetHeight() >> 1) + 45;
      GetApp()->game->text->DrawText("from 'OPTIONS' of Main Menu.", 0, row_y_2, 6, 1);
      app6 = GetApp();
      y = app6->game->renderer->GetHeight() - 20;
      style = 10;
      drawer = GetApp()->game->text;
      text = "Press OK";
    } else {
      app7 = get_app();
      y = (app7->game->renderer->GetHeight() >> 1) - 10;
      drawer = GetApp()->game->text;
      text = spaced_password;
      style = 7;
    }
  }
  drawer->DrawText(text, 0, y, style, 1);
}

Entity *Game::FindEntityById(int id) {
  unsigned int i;
  EntitySlot *slot;
  EntitySlot *found_slot;

  for (i = 0; *(unsigned int *)&list.entities_2.count > i; i++) {
    slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
    if (slot->entity->id == id) {
      found_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      return found_slot->entity;
    }
  }
  return NULL;
}

Entity *Game::FindEntityByName(char *name) {
  unsigned int i;
  EntitySlot *slot;
  EntitySlot *named_slot;
  EntitySlot *found_slot;

  for (i = 0; *(unsigned int *)&list.entities_2.count > i; i++) {
    slot = (EntitySlot *)&list.entities_2.items[i];
    if (slot->entity != NULL) {
      named_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      if (STRCMP(named_slot->entity->GetName(), name) == 0) {
        found_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
        return found_slot->entity;
      }
    }
  }
  return NULL;
}

Sector *Game::FindSectorByName(char *name) {
  unsigned int index;
  SectorSlot *slot;
  SectorSlot *found_slot;

  index = 0;
  while (*(unsigned int *)&(*(Sectors *)&list_3).count > index) {
    slot = (SectorSlot *)&(*(Sectors *)&list_3).items[index];
    if (STRCMP(((char *)((int)slot->sector + 4)), name) != 0) {
      index++;
      continue;
    }
    found_slot = (SectorSlot *)&(*(Sectors *)&list_3).items[index];
    return found_slot->sector;
  }
  return NULL;
}

Sector *Game::FindSectorOfObject(Machine *object) {
  Vec3 position;
  unsigned int index;
  SectorSlot *slot;
  SectorSlot *found_slot;
  Machine *target;

  index = 0;
  while (*(unsigned int *)&(*(Sectors *)&list_3).count > index) {
    target = object;
    GET_POSITION(target, &position);
    slot = (SectorSlot *)&(*(Sectors *)&list_3).items[index];
    if (((TriggerZone *)((int)slot->sector + 624))->ContainsPoint(&position) == 0) {
      index++;
      continue;
    }
    found_slot = (SectorSlot *)&(*(Sectors *)&list_3).items[index];
    return found_slot->sector;
  }
  return NULL;
}

void Game::Initialise() {
  Shell *shell;
  Font *hud_font;
  Font *small_font;
  int unused;

  is_out_of_space = 0;
  downloads = new DownloadManager();
  shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback(shell, 0x1001003, (int)this + 484);
  second_start_time = 0;
  target_frame_rate = 13;
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  this->small_font = new Font();
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  this->small_font->Load("ken_10x10.fnt", 0);
  hud_font = new Font();
  large_font = hud_font;
  hud_font->Load("hud_font_14x14.fnt", 0);
  small_font = new Font();
  medium_font = small_font;
  small_font->Load("ken_10x12.fnt", 0);
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  text = new TextDrawer();
  sound = new SoundPlayer(GetApp()->game->engine);
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  screens = new ScreenManager();
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  level = new Level();
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  save = new SaveGame();
  CheckSaveSpace();
  level->LoadSoundSetting();
  GetApp()->game->sound->SetUpMedia();
  unknown_26c = 0;
  text_diary_total = 0;
  GetApp()->game->engine->log->Print((char *)table_63, 1);
  GetApp()->game->renderer->unknown_38 = 0;
  Graphics_SetColourKey(255, 0, 255, unused);
}

// Called when the phone interrupts the game: pauses, stops downloads and sound.
int Game::Interrupt(int event, GameEngine *word_param, int long_param) {
  App *app;

  if (screens->current_screen == 8) {
    if (state == 2) {
      if (level->state == 10 && level->pause_menu != NULL) {
        level->pause_menu->page = 1;
      }
      if (level->state == 25 || level->state == 27) {
        GetApp()->game->downloads->Cancel();
      }
      if (level->previous_state == 25 || level->previous_state == 27) {
        GetApp()->game->downloads->Cancel();
      }
      if (level->pause_menu != NULL) {
        level->pause_menu->selection = 1;
      }
    }
    SetState(3);
  } else if ((screens->current_screen == 16 || screens->current_screen == 4 || screens->current_screen == 6) &&
             state == 2) {
    if (level->state == 25 || level->state == 27) {
      GetApp()->game->downloads->Cancel();
    }
    if (level->previous_state == 25 || level->previous_state == 27) {
      GetApp()->game->downloads->Cancel();
    }
  }
  GetApp()->game->sound->Stop2();
  app = GetApp();
  app->game->input->ClearAllKeys();
  return 0;
}

// Records which sector the thing is in and notes enemies standing in water.
int Game::IsEntityInWater(Entity *entity) {
  Vec3 position;
  unsigned int index;
  SectorSlot *slot;
  SectorSlot *found_slot;
  int has_water;
  Entity *target;

  target = entity;
  GET_POSITION(target, &position);
  position.y += 0x40000;
  index = 0;
  while (*(unsigned int *)&(*(Sectors *)&list_3).count > index) {
    slot = (SectorSlot *)&(*(Sectors *)&list_3).items[index];
    if (((TriggerZone *)((int)slot->sector + 624))->ContainsPoint(&position) == 0) {
      index++;
      continue;
    }
    entity->sector_index = (signed char)index;
    found_slot = (SectorSlot *)&(*(Sectors *)&list_3).items[index];
    has_water = found_slot->sector->is_active;
    if (has_water != 0) {
      if (entity->is_dead != 0 && (entity->type == 14 || entity->type == 15 || entity->type == 16) &&
          AT(int, entity, 560) == 0) {
        EntityList_Append((PendingSectorList *)&GetApp()->game->list_5, entity);
      }
      return 1;
    }
    index++;
  }
  return 0;
}

int Game::IsPauseBlocked() {
  if (unknown_1b4 == 0 && GetApp()->game->level != NULL) {
    if (state == 2) {
      if (GetApp()->game->level->IsWorldVisible() != 0 && GetApp()->game->level->player->is_controls_locked == 0) {
        return 1;
      }
      if (GetApp()->game->level->state == 10 && GetApp()->game->level->previous_state == 35 &&
          GetApp()->game->level->player->is_controls_locked == 0) {
        return 1;
      }
    } else if (state == 0 && (GetApp()->game->level->unknown_44.z == 70 || GetApp()->game->level->unknown_44.z == 72 ||
                              GetApp()->game->level->unknown_44.z == 64)) {
      return 1;
    }
  }
  return 0;
}

int Game::IsPointInWater(Vec3 *point) {
  Vec3 position;
  unsigned int index;
  Group *slot;
  int result;

  position.x = point->x;
  position.y = point->y;
  position.z = point->z;
  index = 0;
  while (*(unsigned int *)&(*(Sectors *)&list_4).count > index) {
    slot = (Group *)&(*(Sectors *)&list_4).items[index];
    if (((TriggerZone *)slot->area->bounds)->ContainsPoint(&position) == 0) {
      index++;
      continue;
    }
    result = 1;
    return result;
  }
  result = 0;
  return result;
}

int Game::QueueKeyRelease(int key) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  needed = pressed_key_count + 1;
  if (*(unsigned int *)&pressed_key_capacity < needed) {
    new_capacity = pressed_key_capacity + pressed_key_growth;
    pressed_key_capacity = new_capacity;
    if (new_capacity < needed) {
      pressed_key_capacity = needed;
    }
    pressed_keys = (short *)REALLOC(pressed_keys, pressed_key_capacity * 2);
  }
  index = pressed_key_count;
  pressed_key_count = index + 1;
  pressed_keys[index] = key;
  return 0;
}

void Game::Quit() {
  GetApp()->Close();
  GetApp()->game->sound->Stop2();
}

void Game::ReleaseQueuedKeys() {
  unsigned int i;
  App *app;

  for (i = 0; *(unsigned int *)&pressed_key_count > i; i++) {
    app = GetApp();
    app->game->input->ClearKey(*(unsigned short *)&pressed_keys[i]);
  }
  pressed_key_count = 0;
}

void Game::RestorePreviousState() { SetState(previous_state); }

void Game::SetPauseOverride() { unknown_1b4 = 1; }

void Game::SetState(int new_state) {
  if (state != new_state) {
    *(signed char *)&previous_state = *(signed char *)&state;
    state = (signed char)new_state;
  }
}

void Game::SetStateFlag(int value) { target_frame_rate = (signed char)value; }

int Game::ShouldSkipFrame() {
  int now;
  unsigned int elapsed;
  int frames;

  if (target_frame_rate > 20) {
    return 0;
  }
  now = AEE_GETTIMEMS();
  current_time = now;
  elapsed = now - second_start_time;
  elapsed_time = elapsed;
  if (elapsed >= 1000) {
    second_start_time = now;
    elapsed_time = 0;
    frame_rate = frame_count;
    frames = 1;
  } else {
    if (elapsed / *(unsigned int *)&frame_count <= 1000 / target_frame_rate) {
      return 1;
    }
    frames = frame_count + 1;
  }
  frame_count = frames;
  return 0;
}

int Game::ShowInsufficientSpace() {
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
  height_1 = app->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("BioShock 3D", 0, (height_1 >> 1) - 40, 0, 1);
  app2 = GetApp();
  height_2 = app2->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Insufficient space!", 0, (height_2 >> 1) - 20, 0, 1);
  app3 = GetApp();
  height_3 = app3->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Please delete some", 0, height_3 >> 1, 0, 1);
  app4 = GetApp();
  fourth_y = (app4->game->renderer->GetHeight() >> 1) + 20;
  GetApp()->game->text->DrawText("files and try again.", 0, fourth_y, 0, 1);
  app5 = GetApp();
  prompt_y = (app5->game->renderer->GetHeight() >> 1) + 40;
  GetApp()->game->text->DrawText("Press OK", 0, prompt_y, 0, 1);
  app6 = GetApp();
  app6->game->renderer->BeginFrame();
  text->Flush(0);
  app7 = GetApp();
  app7->game->renderer->EndFrame();
  app8 = GetApp();
  if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_SELECT) == 0) {
    app9 = GetApp();
    if (VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_CLEAR) == 0) {
      return 0;
    }
  }
  Quit();
  return 0;
}

int Game::Tick() {
  App *app;

  app = GetApp();
  app->game->engine->timer->Method6();
  if (is_out_of_space != 0) {
    ShowInsufficientSpace();
  } else {
    screens->Update(0);
    if (UpdateLoading(state) == 0) {
      screens->Render();
    }
    ReleaseQueuedKeys();
    text->Clear();
  }
  return 0;
}

// Throws away the old level, loads the next one and starts it, a step at a time.
int Game::UpdateLoading(int load_step) {
  char message[128];
  App *app;
  TextureManager *textures;
  unsigned int index;
  Slot5 *slot;
  Screen *loading_screen;
  App *app2;
  App *app3;
  Screen *current_screen;

  if (level == NULL) {
    level = new Level();
    return 0;
  }
  if (needs_cleanup != 0) {
    if (GetApp()->game->sound != NULL) {
      app = GetApp();
      app->game->sound->Stop();
    }
    GetApp()->game->level->Unload();
    index = 0;
    textures = GetApp()->game->engine->textures;
    for (; *(unsigned int *)(PointerList *)((int)&(*(IntList *)textures->textures.list) + 4) > index; index++) {
      slot = (Slot5 *)(AT(int, &(*(IntList *)textures->textures.list), 0) + index * 4);
      if (slot->cached_texture != NULL) {
        delete (Texture *)slot->cached_texture;
      }
    }
    AT(PointerList, &(*(IntList *)textures->textures.list), 4).unknown_0 = 0;
    SPRINTF(message, "TextureManager heap used %d \r\n", textures->total_bytes);
    ((Log *)AT(int, textures->engine, 12))->Print(message, 0);
    textures->total_bytes = 0;
    GetApp()->game->engine->animations->DeleteAll();
    needs_cleanup = 0;
    if (screens->current_screen == 8) {
      screens->GetLoadingScreen()->ShowTip(0);
    }
    if (GetApp()->game->level_number == 7) {
      GetApp()->game->screens->ChangeScreen(4);
    }
  }
  switch ((unsigned int)load_step) {
  case 3:
    GetApp()->game->screens->resume_prompt->Update(0);
    GetApp()->game->screens->resume_prompt->Draw();
    break;
  case 0:
    if (screens->current_screen == 8) {
      screens->GetLoadingScreen()->FinishIfReady();
    }
    if (level->state != 18) {
      app3 = GetApp();
      app3->game->renderer->SetTexture(-1);
      unknown_254 = 0;
      return 0;
    }
    if (ShouldSkipFrame() == 0) {
      if (level->fade_mode == 0 && level->fade_alpha <= 40) {
        level->ChangeState(35, 10);
      }
      level->state_timer = 10;
      renderer->BeginFrame();
      renderer->Begin2D();
      loading_screen = screens->GetLoadingScreen();
      current_screen = loading_screen;
      current_screen->Render();
      renderer->End2D();
      GetApp()->game->text->Flush(0);
      level->UpdateFade();
      renderer->EndFrame();
    }
    app2 = GetApp();
    app2->game->renderer->SetTexture(-1);
    break;
  case 2:
    if (ShouldSkipFrame() == 0) {
      level->UpdateWorld(GetApp()->game->engine->unknown_4c);
    }
    level->Render();
    break;
  default:
    return 0;
  }
  return 1;
}

Game::~Game() {}

int SceneNode::SetView(int) {}

int PngImage::FlipVertically() { return 1; }

int Animator::Accept() { return 1; }

BioshockGame::BioshockGame() {
  char message[100];
  int index_name;
  int name_parts[3];
  App *app;
  GameEngine *engine;
  int name_chars;
  int index;
  Entry6 *entry;

  Array_Construct((int)this + 160, (int)this + 436, 12, (int)Vec3_CreateEmpty);
  unknown_258 = (int)KeyList_methods;
  pressed_key_growth = 16;
  pressed_key_capacity = 0;
  pressed_keys = (short *)(int)MALLOC(0);
  pressed_key_count = 0;
  app = GetApp();
  this->app = app;
  SPRINTF(message, "heap started %d", app->unknown_34);
  engine = this->app->engine;
  this->engine = engine;
  renderer = (SoftwareRenderer *)(Level *)engine->renderer;
  input = engine->input;
  state = 4;
  resources = engine->resources;
  level = NULL;
  index_name = 0;
  name_parts[1] = (int)"bio3d.idx";
  name_parts[2] = 0;
  *name_parts = (int)"bio3d.idx";
  ((String *)&index_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  this->engine->resources->OpenIndex((String *)&index_name);
  name_chars = index_name;
  FREE(name_chars);
  level_number = 0;
  unknown_230 = 0;
  audio_diary_count = 0;
  index = 0;
  do {
    entry = (Entry6 *)((int)this + index * 12);
    entry->unknown_a0 = 0;
    index++;
    entry->unknown_a4 = 0;
  } while (index < 23);
}

BioshockGame::~BioshockGame() {
  int name;
  FileManager *file_system;
  int file;
  int name_chars;
  App *app;
  MethodOffsets *methods;

  file_system = GetApp()->game->engine->files;
  String_CreateLimited((String *)&name, "savedata.dat", NULL);
  file = VCALL(file_system, FILE_OPEN)(file_system, &name, 1);
  name_chars = name;
  FREE(name_chars);
  if (GetApp()->game->save != NULL && is_out_of_space == 0) {
    GetApp()->game->save->CreateFile();
  }
  if (file != 0) {
    app = GetApp();
    VCALL(app->game->engine->files, FILE_CLOSE)(app->game->engine->files, file);
  }
  if (unknown_1e4 != NULL) {
    methods = unknown_1e4->methods;
    methods->effect_offset(unknown_1e4);
  }
  if (screens != NULL) {
    screens->DestroyParts(1);
    screens = NULL;
  }
  if (small_font != NULL) {
    small_font->Destroy(1);
    small_font = NULL;
  }
  if (large_font != NULL) {
    large_font->Destroy(1);
    large_font = NULL;
  }
  if (medium_font != NULL) {
    medium_font->Destroy(1);
    medium_font = NULL;
  }
  if (text != NULL) {
    text->DestroyTwoParts(1);
    text = NULL;
  }
  if (unknown_1d8 != 0) {
    operator delete((void *)unknown_1d8);
    unknown_1d8 = 0;
  }
  if (unknown_1dc != 0) {
    delete (SaveGame *)unknown_1dc;
    unknown_1dc = 0;
  }
  if (level != NULL) {
    delete level;
    level = NULL;
  }
  DeleteEmptyDataFiles();
  ((Block33 *)this->app->unknown_30)->unknown_0->callback(this->app->unknown_30);
  this->app->unknown_30 = NULL;
  pressed_key_count = 0;
  if (save != NULL) {
    delete save;
    save = NULL;
  }
  if (downloads != NULL) {
    delete downloads;
    downloads = NULL;
  }
  DeleteEmptyDataFiles();
  if (sound != NULL) {
    delete sound;
    sound = NULL;
  }
  unknown_258 = (int)KeyList_methods;
  if (pressed_keys != NULL) {
    FREE(pressed_keys);
    pressed_keys = NULL;
  }
}

GameBase::GameBase() {
  PtrList *list;

  unknown_90 = 0;
  list = (PtrList *)operator new(20);
  if (list != NULL) {
    list->entities_2.reserved_0 = (int)PtrList_methods;
    list->entities_2.growth = 16;
    list->entities_2.capacity = 0;
    list->entities_2.items = (Entity **)(int)MALLOC(0);
    list->entities_2.count = 0;
  }
  dispatcher = list;
  collision = TriggerSounds_Create(NULL);
}

GameBase::~GameBase() {
  PtrList *list;
  int items;

  list = dispatcher;
  if (list != NULL) {
    list->entities_2.reserved_0 = (int)PtrList_methods;
    list->entities_2.count = 0;
    if (list->entities_2.items != NULL) {
      items = (int)list->entities_2.items;
      FREE(items);
      list->entities_2.items = NULL;
    }
    operator delete((void *)(int)list);
    dispatcher = NULL;
  }
  if (collision != NULL) {
    collision->Destroy(1);
    collision = NULL;
  }
}

GameValues::GameValues() { Load(); }

void GameValues::Load() {
  int text_file[68];
  char word[100];
  unsigned int column;
  unsigned int row;
  unsigned int index;

  TextFile_Create((TextFile *)text_file);
  if (((TextFile *)text_file)->Open("gamevalues.txt") != NULL) {
    ((TextFile *)text_file)->NextLine();
    row = 0;
    do {
      ((TextFile *)text_file)->ReadString(word, 100);
      column = 0;
      do {
        *(unsigned char *)(column * 21 + (int)this + row + 4) = (signed char)(int)((TextFile *)text_file)->ReadInt();
        column = (column + 1) & 255;
      } while (column < 9);
      ((TextFile *)text_file)->NextLine();
      row = (row + 1) & 255;
    } while (row < 21);
    index = 0;
    do {
      ((TextFile *)text_file)->ReadString(word, 100);
      *(unsigned char *)((int)this + index + 193) = (signed char)(int)((TextFile *)text_file)->ReadInt();
      ((TextFile *)text_file)->NextLine();
      index = (index + 1) & 255;
    } while (index < 67);
  }
  ((TextFile *)text_file)->Destroy(0);
}

World::World() {
  PtrList_Create(&list);
  PtrList_Create(&list_2);
  ModelList_Create(&list_3);
  ModelList_Create(&list_4);
  PtrList_Create(&list_5);
  PtrList_Create(&list_6);
  PtrList_Create(&list_7);
  EntityList_Reserve((PendingSectorList *)&list, 200);
  EntityList_Reserve((PendingSectorList *)&list_6, 5);
  EntityList_Reserve((PendingSectorList *)&list_7, 10);
}

World::~World() {
  list.entities_2.count = 0;
  list_2.entities_2.count = 0;
  list_3.sectors.count = 0;
  list_4.sectors.count = 0;
  list_5.entities_2.count = 0;
  list_6.entities_2.count = 0;
  list_7.entities_2.count = 0;
  ((List4 *)&list_7)->Destroy(0);
  ((List4 *)&list_6)->Destroy(0);
  ((List4 *)&list_5)->Destroy(0);
  ModelList_Destroy((List6 *)&list_4, 0);
  ModelList_Destroy((List6 *)&list_3, 0);
  ((List4 *)&list_2)->Destroy(0);
  ((List4 *)&list)->Destroy(0);
}

int GetBalanceValue(int owner, unsigned int kind) {
  BrewHelpers *helpers;
  App *app;

  helpers = (BrewHelpers *)GET_HELPER();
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

BrewHelpers *Shotgun::ApplyUpgrade(int event) {
  if (event != 0 && event == 1) {
    damage_bonus = GetApp()->game->level->values->unknown_cf;
  }
}
