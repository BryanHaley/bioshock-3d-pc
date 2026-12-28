// Switches between the title, loading, playing and menu screens.

#include "bioshock.h"

ScreenManager::ScreenManager() {
  int zero;

  zero = 0;
  next_screen = 0;
  previous_screen = 0;
  current_screen = 0;
  ChangeScreen(2);
  CreatePauseSprites();
  CreateBackdrop();
  is_fading = 1;
  this->zero = zero;
  is_first_options = 1;
}

void ScreenManager::CreateBackdrop() {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  Colour3 *backdrop_flags;
  App *app;
  int height;
  App *app2;

  backdrop = new Quad(GetApp()->game->engine);
  corner_a.x = 0;
  corner_a.y = 0;
  corner_a.z = 0;
  corner_b.x = 0;
  corner_b.y = 0x1900000;
  corner_b.z = 0;
  corner_c.y = 0;
  corner_c.z = 0;
  corner_d.z = 0;
  corner_d.x = 0x1900000;
  corner_c.x = 0x1900000;
  corner_d.y = 0x1900000;
  *(unsigned short *)&fade_step = 65516;
  fade_speed = 27;
  backdrop_opacity = 2;
  backdrop_flags = (Colour3 *)operator new(16);
  if (backdrop_flags != NULL) {
    backdrop_flags->red = 1;
    backdrop_flags->green = 1;
    backdrop_flags->blue = 1;
    backdrop_flags->alpha = 1;
  }
  fade_colour = backdrop_flags;
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  backdrop->SetScale(app2->game->engine->renderer->GetWidth() * 0x10000, height * 0x10000, 0x10000);
  backdrop->SetColour(14268, 34374, 10377, 0x4f2c0 * backdrop_opacity / 1000);
  backdrop->SetTranslation(0, 0, 0);
  backdrop->SetCorners(&corner_a, &corner_b, &corner_c, &corner_d);
  backdrop->blend_mode = 1;
  backdrop->is_blended = 1;
}

void ScreenManager::CreatePauseSprites() {
  int name;
  int name_parts[3];
  Sprite *top_sprite;
  int top_name;
  App *app;
  int height;
  App *app2;
  int width;
  Sprite *second_sprite;
  int second_name;
  App *app3;
  int second_height;
  App *app4;
  int second_width;
  Sprite *radio_sprite;
  int radio_name;

  top_sprite = new Sprite(GetApp()->game->engine);
  pause_background = top_sprite;
  name = 0;
  name_parts[1] = (int)"menu_pouse_screen.png";
  name_parts[2] = 0;
  *name_parts = (int)"menu_pouse_screen.png";
  ((String *)&name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(top_sprite, QUAD_LOAD_TEXTURE)(top_sprite, &name, 0);
  top_name = name;
  FREE(top_name);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  width = app2->game->engine->renderer->GetWidth();
  *name_parts = height * 0x10000;
  pause_background->SetSize(0, 0, width * 0x10000, *name_parts);
  second_sprite = new Sprite(GetApp()->game->engine);
  pause_overlay = second_sprite;
  String_CreateLimited3((String *)&name, "menu_pouse_screen2.png", NULL);
  VCALL(second_sprite, QUAD_LOAD_TEXTURE)(second_sprite, &name, 0);
  second_name = name;
  FREE(second_name);
  app3 = GetApp();
  second_height = app3->game->engine->renderer->GetHeight();
  app4 = GetApp();
  second_width = app4->game->engine->renderer->GetWidth();
  *name_parts = second_height * 0x10000;
  pause_overlay->SetSize(0, 0, second_width * 0x10000, *name_parts);
  radio_sprite = new Sprite(GetApp()->game->engine);
  this->radio_sprite = radio_sprite;
  String_CreateLimited3((String *)&name, "radio_msg_map_menu.png", NULL);
  VCALL(radio_sprite, QUAD_LOAD_TEXTURE)(radio_sprite, &name, 0);
  radio_name = name;
  FREE(radio_name);
}

Screen *ScreenManager::CreateScreen(unsigned int screen_id) {
  switch (screen_id) {
  default:
    return NULL;
  case 0:
    return NULL;
  case 1:
    return (LoadingScreen *)new SoundPromptScreen();
  case 2:
    return (LoadingScreen *)new LogoScreen();
  case 3:
    return (LoadingScreen *)new TitleScreen();
  case 4:
    return (LoadingScreen *)new MainMenuScreen();
  case 5:
    return (LoadingScreen *)new QuitConfirmScreen();
  case 6:
    return (LoadingScreen *)new LevelSelectScreen();
  case 7:
    return NULL;
  case 8:
    return new LoadingScreen();
  case 9:
    return (LoadingScreen *)new ControlsScreen();
  case 10:
    return (LoadingScreen *)new AboutScreen();
  case 11:
    return (LoadingScreen *)new OptionsScreen();
  case 12:
    return (LoadingScreen *)new CreditsScreen();
  case 13:
    return (LoadingScreen *)new SaveBeforeExitScreen();
  case 14:
    return NULL;
  case 15:
    return (LoadingScreen *)new NewGameConfirmScreen();
  case 16:
    return (LoadingScreen *)new LoseProgressScreen();
  }
}

int ScreenManager::ChangeScreen(unsigned int screen_id) {
  unsigned char pending_screen;
  App *app;

  if (is_fading == 0) {
    if (!(screen_id == 0 || screen_id >= 17) && current_screen != screen_id) {
      pending_screen = *(signed char *)&next_screen;
      if (pending_screen != screen_id) {
        next_screen = (signed char)screen_id;
        if (screen != NULL) {
          delete screen;
          screen = NULL;
        }
        transition_hold = 0;
        screen = CreateScreen(next_screen);
        app = GetApp();
        app->game->renderer->SetTexture(-1);
        is_changing = 1;
        return 1;
      }
    }
  }
  return 0;
}

void ScreenManager::DrawSystemText(char *text, int x, int y, int is_centred, unsigned int colour_index) {
  int wide_text[50];
  int length;
  IDisplay *colour_display;
  int colour;
  App *(*get_app)(...);
  IDisplay *display;
  int flags;

  __rt_memclr(wide_text, 200);
  length = STRLEN(text) + 1;
  switch (colour_index) {
  default:
    break;
  case 0:
    colour_display = GetApp()->display;
    colour = 65280;
    Display_SetColor(colour_display, 1, colour);
    break;
  case 1:
    colour_display = GetApp()->display;
    colour = 0xff0000;
    Display_SetColor(colour_display, 1, colour);
    break;
  case 2:
    colour_display = GetApp()->display;
    colour = 0xffff00;
    Display_SetColor(colour_display, 1, colour);
    break;
  case 3:
    colour_display = GetApp()->display;
    colour = -16711936;
    Display_SetColor(colour_display, 1, colour);
    break;
  case 4:
    colour_display = GetApp()->display;
    colour = -256;
    Display_SetColor(colour_display, 1, colour);
    break;
  case 5:
    colour_display = GetApp()->display;
    colour = 32768;
    Display_SetColor(colour_display, 1, colour);
    break;
  case 6:
    colour_display = GetApp()->display;
    colour = 0x80ff00;
    Display_SetColor(colour_display, 1, colour);
    break;
  }
  STRTOWSTR(text, wide_text, length << 1);
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (is_centred != 0) {
    flags = 32800;
    display = get_app()->display;
  } else {
    display = get_app()->display;
    flags = 32768;
  }
  Display_DrawText(display, 32769, (int)wide_text, -1, x, y, 0, flags);
}

Screen *ScreenManager::GetLoadingScreen() { return loading_screen; }

int ScreenManager::Render() {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  if (loading_screen != NULL) {
    app = GetApp();
    app->game->renderer->BeginFrame();
    app2 = GetApp();
    app2->game->renderer->Begin2D();
    loading_screen->Render();
    app3 = GetApp();
    app3->game->renderer->End2D();
    GetApp()->game->text->Flush(0);
    app4 = GetApp();
    app4->game->renderer->Begin2D();
    if (is_fading != 0) {
      UpdateFade();
    }
    app5 = GetApp();
    app5->game->renderer->End2D();
    app6 = GetApp();
    app6->game->renderer->EndFrame();
  } else if (is_fading != 0) {
    UpdateFade();
  }
  return 0;
}

int ScreenManager::Update(int elapsed) {
  signed char is_waiting;

  if (is_changing != 0) {
    if (is_fading == 0) {
      is_fading = 1;
    } else {
      is_waiting = fade_step == 0;
      if (fade_step >= 0) {
        is_waiting = transition_hold == 0;
      }
      if (!is_waiting) {
        transition_hold = 0;
        *(signed char *)&previous_screen = *(signed char *)this;
        *(signed char *)this = *(signed char *)&next_screen;
        next_screen = 0;
        DestroyScreen(loading_screen);
        loading_screen = screen;
        screen = NULL;
        is_changing = 0;
      }
    }
    if (current_screen == 1 || current_screen == 2 || current_screen == 3) {
      if (loading_screen != NULL) {
        loading_screen->Update(elapsed);
      }
    }
  } else if (loading_screen != NULL && is_fading == 0) {
    loading_screen->Update(elapsed);
  }
  return 0;
}

void ScreenManager::UpdateFade() {
  short opacity;
  int fade_speed;
  int new_opacity;

  opacity = backdrop_opacity;
  if (opacity >= 254) {
    fade_speed = this->fade_speed;
    fade_step = -fade_speed;
  }
  if (opacity <= 2) {
    fade_step = AT(short, this, 40);
    is_fading = 0;
  }
  new_opacity = opacity + *(unsigned short *)&fade_step;
  backdrop_opacity = new_opacity;
  fade_colour->alpha = (short)new_opacity;
  backdrop->SetColour(0x4f2c0 * fade_colour->red / 1000, 0x4f2c0 * fade_colour->green / 1000,
                      0x4f2c0 * fade_colour->blue / 1000, 0x4f2c0 * (short)new_opacity / 1000);
  backdrop->Render();
  return;
}

int ScreenManager::DestroyScreen(Screen *screen) {
  int result;
  Screen *doomed_screen;

  result = 0;
  if (screen != NULL) {
    doomed_screen = screen;
    delete doomed_screen;
  }
  return result;
}

PlayingScreen::PlayingScreen(char *script_name, int is_waiting) : Entity(script_name) {
  int basis;

  basis = (int)this + 320;
  SetType(20);
  is_defeated = is_waiting;
  is_active = 1;
  cutscene_frame = 0;
  STRCPY(((char *)((int)this + 380)), script_name);
  is_solid = 1;
  *(short *)&cutscene_id = 0;
  position = (Vec3 *)basis;
  right = (Vec3 *)basis;
  facing = (Vec3 *)basis;
  is_cutscene_playing = 0;
  is_holding = 0;
  hold_timer = 0;
}

// Fires each cutscene sound effect on its exact frame.
int PlayingScreen::PlayCutsceneSounds() {
  int result;
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  short frame;
  App *app9;
  App *app10;
  App *app11;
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
  short second_frame;
  App *app27;
  App *app28;
  App *app29;
  App *app30;
  App *app31;
  App *app32;
  App *app33;
  App *app34;
  App *app35;
  short first_frame;
  App *app36;

  result = (int)GET_HELPER();
  switch (*(short *)&cutscene_id) {
  default:
    return result;
  case 1:
    first_frame = cutscene_frame;
    if (first_frame != 37) {
      if (first_frame <= 37) {
        if (first_frame != 24 && first_frame != 30) {
          return result;
        }
      } else if (first_frame != 71 && first_frame != 127) {
        return result;
      }
    }
    app36 = (App *)((Function)AT(int, result, 192))();
    return app36->game->sound->Play(48);
  case 2:
    if (cutscene_frame > 5 && cutscene_frame < 65) {
      app26 = (App *)((Function)AT(int, result, 192))();
      app26->game->sound->Play(96);
    }
    second_frame = cutscene_frame;
    if (second_frame != 100) {
      if (second_frame <= 100) {
        if (second_frame != 10) {
          if (second_frame <= 10) {
            if (second_frame == 0 || second_frame == 1) {
              app27 = GetApp();
              return app27->game->sound->Stop();
            }
            return second_frame;
          }
          switch (second_frame) {
          case 68:
            app28 = GetApp();
            return app28->game->sound->Play(54);
          case 66:
            app29 = GetApp();
            return app29->game->sound->Play(56);
          default:
            return second_frame;
          }
        }
        return second_frame;
      }
      if (second_frame != 147) {
        if (second_frame <= 147) {
          switch (second_frame) {
          case 145:
            app30 = GetApp();
            return app30->game->sound->Play(5);
          case 102:
            app31 = GetApp();
            return app31->game->sound->Play(54);
          case 134:
            return second_frame;
          default:
            return second_frame;
          }
        }
        switch (second_frame) {
        case 207:
          app32 = GetApp();
          return app32->game->sound->Play(49);
        case 200:
          app33 = GetApp();
          return app33->game->sound->Play(49);
        default:
          return second_frame;
        }
      }
      app34 = GetApp();
      return app34->game->sound->Play(56);
    }
    app35 = GetApp();
    return app35->game->sound->Play(56);
  case 3:
    break;
  case 4:
    if (cutscene_frame > 5 && cutscene_frame < 10) {
      app4 = (App *)((Function)AT(int, result, 192))();
      app4->game->sound->Play(96);
    }
    switch (cutscene_frame) {
    case 66:
      app5 = GetApp();
      return app5->game->sound->Play(33);
    case 29:
      app7 = GetApp();
      return app7->game->sound->Play(45);
    case 63:
      app6 = GetApp();
      return app6->game->sound->Play(14);
    default:
      return cutscene_frame;
    }
  case 6:
    app3 = (App *)((Function)AT(int, result, 192))();
    return app3->game->sound->Play(96);
  case 7:
    if (cutscene_frame < 57) {
      app = (App *)((Function)AT(int, result, 192))();
      app->game->sound->Play(96);
    }
    if (cutscene_frame == 57) {
      app2 = GetApp();
      return app2->game->sound->Play(95);
    }
    return cutscene_frame;
  case 0:
  case 5:
    return result;
  }
  if (cutscene_frame > 220 && cutscene_frame < 230) {
    app8 = (App *)((Function)AT(int, result, 192))();
    app8->game->sound->Play(41);
  }
  frame = cutscene_frame;
  if (frame == 251) {
    app25 = GetApp();
    return app25->game->sound->Play(102);
  }
  if (frame <= 251) {
    if (frame != 166) {
      if (frame <= 166) {
        if (frame != 108) {
          if (frame <= 108) {
            switch (frame) {
            case 82:
              app9 = GetApp();
              return app9->game->sound->Play(45);
            case 3:
              app11 = GetApp();
              return app11->game->sound->Play(87);
            case 50:
              app10 = GetApp();
              return app10->game->sound->Play(87);
            default:
              return frame;
            }
          }
          switch (frame) {
          case 159:
            app12 = GetApp();
            return app12->game->sound->Play(14);
          case 127:
            app14 = GetApp();
            return app14->game->sound->Play(98);
          case 150:
            app13 = GetApp();
            return app13->game->sound->Play(99);
          default:
            return frame;
          }
        }
        app15 = GetApp();
        return app15->game->sound->Play(48);
      }
      if (frame != 186) {
        if (frame <= 186) {
          if (frame == 171 || frame == 176 || frame == 181) {
            app16 = GetApp();
            return app16->game->sound->Play(100);
          }
          return frame;
        }
        switch (frame) {
        case 222:
          app17 = GetApp();
          return app17->game->sound->Play(26);
        case 189:
          app18 = GetApp();
          return app18->game->sound->Play(42);
        default:
          return frame;
        }
      }
      app19 = GetApp();
      return app19->game->sound->Play(14);
    }
    app20 = GetApp();
    return app20->game->sound->Play(14);
  }
  if (frame == 375) {
    app24 = GetApp();
    return app24->game->sound->Play(87);
  }
  if (frame > 375) {
    if (frame != 411) {
      if (frame <= 411) {
        if (frame - 256 != 125) {
          if (frame != 391) {
            if (frame - 256 != 145) {
              return frame;
            }
          }
        }
      } else {
        switch (frame) {
        case 431:
          app22 = GetApp();
          return app22->game->sound->Play(87);
        case 421:
          app23 = GetApp();
          return app23->game->sound->Play(101);
        default:
          return frame;
        }
      }
    }
    app23 = GetApp();
    return app23->game->sound->Play(101);
  }
  if (frame != 351) {
    if (frame <= 351) {
      switch (frame) {
      case 341:
        break;
      case 273:
      case 293:
        app25 = GetApp();
        return app25->game->sound->Play(102);
      default:
        return frame;
      }
    } else if (frame - 256 != 105) {
      if (frame - 256 != 115) {
        return frame;
      }
    }
  }
  app21 = GetApp();
  return app21->game->sound->Play(101);
}

int PlayingScreen::Render() {
  UpdateCutscene();
  return 1;
}

void PlayingScreen::SpawnCutsceneBlood() {
  Vec3 position;
  int *splicer;
  int cutscene_id;
  RecordTable *effects;
  int *first_splicer;
  int *third_splicer;
  int *second_splicer;

  splicer = (int *)GetApp()->game->FindEntityByName("box_splicer_bread01");
  cutscene_id = *(short *)&this->cutscene_id;
  if (cutscene_id != 2) {
    return;
  }
  switch (cutscene_frame) {
  case 145:
    if (splicer == NULL) {
      return;
    }
    effects = GetApp()->game->level->effects;
    first_splicer = splicer;
    GET_POSITION(first_splicer, &position);
    effects->Add(8, &position, 3, (Entity *)(OwnerObject *)splicer);
    break;
  case 66:
    if (splicer == NULL) {
      return;
    }
    effects = GetApp()->game->level->effects;
    second_splicer = splicer;
    GET_POSITION(second_splicer, &position);
    effects->Add(8, &position, 3, (Entity *)(OwnerObject *)splicer);
    break;
  case 108:
    if (splicer == NULL) {
      return;
    }
    effects = GetApp()->game->level->effects;
    third_splicer = splicer;
    GET_POSITION(third_splicer, &position);
    effects->Add(8, &position, 3, (Entity *)(OwnerObject *)splicer);
    break;
  }
}

// Runs a scripted scene frame by frame: moves the camera, plays the actors' cues and hands the level back when it ends.
int PlayingScreen::Update(BaseEngine *elapsed_time) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int effect_position[2];
    int scene_id;
  } together;
  auto &effect_position = together.effect_position;
  auto &scene_id = together.scene_id;
#else
  int scene_id;
  int effect_position[2];
#endif
  Vec3 axis_y;
  Vec3 message;
  App *app;
  unsigned char state_flag;
  BrewHelpers *helpers;
  int events_end;
  App *app2;
  Entity *second_trigger;
  int events_trigger_two;
  Entity *eighth_trigger;
  int events_trigger_eight;
  BrewHelpers *helpers2;
  int events_player_eight;
  Entity *eighteenth_trigger;
  int events_trigger_eighteen;
  BrewHelpers *helpers3;
  int events_player_eighteen;
  Camera *camera;
  App *app3;
  int screen_height;
  App *app4;
  int screen_width;
  Camera *player_camera;
  App *app5;
  GameEngine *engine;
  Entity *twentieth_trigger;
  int events_trigger_twenty;
  Entity *twelfth_trigger;
  int events_trigger_twelve;
  Babyjane *babyjane;
  BreadOne *bread_one;
  BreadTwo *bread_two;
  SectorEight *sector_eight;
  unsigned int i;
  SectorTen *sector_ten;
  unsigned int j;
  SectorEleven *sector_eleven;
  unsigned int k;
  SectorFourteen *sector_fourteen;
  unsigned int m;
  SectorEightAgain *sector_eight_again;
  unsigned int n;
  SectorTenAgain *sector_ten_again;
  unsigned int p;
  SectorElevenAgain *sector_eleven_again;
  unsigned int q;
  SectorFourteenAgain *sector_fourteen_again;
  unsigned int material_index;
  BabyjaneAgain *babyjane_again;
  Entity *door;
  App *app6;
  int events_door;
  RecordTable *blood_effects;
  unsigned short hold_value;
  RecordTable *scene_four_effects;
  unsigned short frame_value;
  BrewHelpers *helpers4;
  int events_start;
  RecordTable *first_blood;
  RecordTable *second_blood;
  RecordTable *third_blood;
  CameraPath *camera_path;
  App *app7;
  int view_height;
  App *app8;
  int view_width;
  BrewHelpers *helpers5;
  int events_little_sister;
  PlayerStateMachine *state_machine;
  PlayerState *new_state;
  int old_state_alive;
  PlayerState *old_state;
  int exit_function;
  int exit_owner;
  int enter_owner;
  CameraPath *current_path;
  App *app9;
  int frame_height;
  App *app10;
  int frame_width;
  BrewHelpers *helpers6;
  int events_scene_two;
  unsigned short cue_frame;
  BrewHelpers *helpers7;
  int events_scene_four;
  Entries2 *cue;
  int cue_slot;
  int cue_actor_index;
  Steinman **actors;
  Steinman *cue_actor;
  short cue_index;
  int cue_offset;
  int actor_slot;
  short cue_extra;
  int unused_index;
  Steinman *actor;
  unsigned char actor_type;
  PlayerStateMachine *sister_machine;
  LittleSister *sister_state;
  LittleSister *sister_owner;
  LittleSister *sister_old_state;
  int sister_exit_function;
  LittleSister *sister_exit_owner;
  LittleSister *sister_enter_owner;
  PathMethods *path_methods;
  int update_offset;
  int camera_z;
  int camera_y;
  int camera_x;
  int target_z;
  int target_y;
  int target_x;
  GameEngine *active_engine;

  if (is_cutscene_playing == 0) {
    return is_cutscene_playing;
  }
  SpawnCutsceneBlood();
  PlayCutsceneSounds();
  *(signed char *)&GetApp()->game->level->flag = AT(signed char, this, 352);
  if (cutscene_id == 3) {
    GetApp()->game->level->unknown_294 = 1;
  }
  if (cutscene_id == 2 || cutscene_id == 6) {
    GetApp()->game->SetPauseOverride();
  }
  if (cutscene_frame >= end_frame && *(unsigned short *)&end_frame - 65280 != 255) {
    if (cutscene_id != 6) {
      app = GetApp();
      VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
    }
    GetApp();
    GetApp()->game->level->flag = 0;
    STRCPY(((char *)((int)GetApp()->game->level + 388)), text_lesister);
    *(short *)&scene_id = *(short *)&cutscene_id;
    state_flag = GetApp()->game->level->values->dialog_rumble;
    GetApp()->game->SetStateFlag(state_flag);
    helpers = (BrewHelpers *)GetApp()->game->level->player;
    events_end = (int)GetApp()->game->dispatcher;
    message.x = 61;
    message.y = (int)&scene_id;
    SendEntityEvent(events_end, this, (Entity *)helpers, 0, message.x, (char *)message.y);
    if (cutscene_id == 2) {
      app2 = GetApp();
      VCALL(app2->game->sound, SOUND_STOP_ALL)(app2->game->sound, 0);
      second_trigger = GetApp()->game->FindEntityByName("zTRIGGER_2");
      events_trigger_two = (int)GetApp()->game->dispatcher;
      message.x = 38;
      message.y = 0;
      SendEntityEvent(events_trigger_two, this, second_trigger, 0, message.x, (char *)message.y);
      is_solid = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&cutscene_id + 655) = 1;
    }
    if (cutscene_id == 3) {
      eighth_trigger = GetApp()->game->FindEntityByName("zTRIGGER_8");
      events_trigger_eight = (int)GetApp()->game->dispatcher;
      message.x = 38;
      message.y = 0;
      SendEntityEvent(events_trigger_eight, this, eighth_trigger, 0, message.x, (char *)message.y);
      helpers2 = (BrewHelpers *)GetApp()->game->level->player;
      events_player_eight = (int)GetApp()->game->dispatcher;
      message.x = 44;
      message.y = 0;
      SendEntityEvent(events_player_eight, this, (Entity *)helpers2, 0, message.x, (char *)message.y);
      is_solid = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&cutscene_id + 655) = 1;
    }
    if (cutscene_id == 1) {
      eighteenth_trigger = GetApp()->game->FindEntityByName("zTRIGGER_18");
      events_trigger_eighteen = (int)GetApp()->game->dispatcher;
      message.x = 38;
      message.y = 0;
      SendEntityEvent(events_trigger_eighteen, this, eighteenth_trigger, 0, message.x, (char *)message.y);
      helpers3 = (BrewHelpers *)GetApp()->game->level->player;
      events_player_eighteen = (int)GetApp()->game->dispatcher;
      message.x = 44;
      message.y = 0;
      SendEntityEvent(events_player_eighteen, this, (Entity *)helpers3, 0, message.x, (char *)message.y);
      is_solid = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&cutscene_id + 655) = 1;
    }
    if (cutscene_id == 4) {
      GetApp()->game->level->player->unknown_274 = 0;
      camera = (Camera *)GetApp()->game->level->player->camera;
      app3 = GetApp();
      screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
      app4 = GetApp();
      screen_width = VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer);
      message.x = 32768;
      message.y = 0x3200000;
      VCALL(camera, CAMERA_SET_PERSPECTIVE)(camera, screen_width * 0x10000, screen_height * 0x10000, 0x3c0000,
                                            message.x, message.y);
      player_camera = (Camera *)GetApp()->game->level->player->camera;
      player_camera->position.x = -15073280;
      player_camera->position.y = -2927889;
      player_camera->position.z = 0x1e0000;
      app5 = GetApp();
      VCALL(app5->game->level->player->camera, CAMERA_SET_YAW)(app5->game->level->player->camera, 0x550000);
      engine = GetApp()->game->engine;
      engine->camera = (Camera *)GetApp()->game->level->player->camera;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&cutscene_id + 655) = 1;
      is_solid = 0;
    }
    if (cutscene_id == 6) {
      twentieth_trigger = GetApp()->game->FindEntityByName("zTRIGGER_20");
      if (twentieth_trigger != NULL) {
        events_trigger_twenty = (int)GetApp()->game->dispatcher;
        message.x = 38;
        message.y = 0;
        SendEntityEvent(events_trigger_twenty, this, twentieth_trigger, 0, message.x, (char *)message.y);
      }
      is_solid = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&cutscene_id + 655) = 1;
    }
    if (cutscene_id == 7) {
      GetApp()->game->ClearPauseOverride();
      twelfth_trigger = GetApp()->game->FindEntityByName("zTRIGGER_12");
      if (twelfth_trigger != NULL) {
        events_trigger_twelve = (int)GetApp()->game->dispatcher;
        message.x = 38;
        message.y = 0;
        SendEntityEvent(events_trigger_twelve, this, twelfth_trigger, 0, message.x, (char *)message.y);
      }
      is_solid = 0;
      babyjane = (Babyjane *)GetApp()->game->FindEntityByName("box_splicer_babyjane01");
      if (babyjane != NULL) {
        babyjane->unknown_74 = 0;
      }
      bread_one = (BreadOne *)GetApp()->game->FindEntityByName("box_splicer_bread01");
      if (bread_one != NULL) {
        bread_one->unknown_74 = 0;
      }
      bread_two = (BreadTwo *)GetApp()->game->FindEntityByName("box_splicer_bread02");
      if (bread_two != NULL) {
        bread_two->unknown_74 = 0;
      }
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&cutscene_id + 655) = 1;
    }
  } else {
    if (cutscene_id == 6) {
      if (*(unsigned short *)&cutscene_frame == 1) {
        sector_eight = (SectorEight *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector08");
        for (i = 0; sector_eight->animated_model->part_count > i; i++) {
          if (STRCMP(((String *)((int)sector_eight->animated_model->meshes + 123 * i * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_eight->animated_model->ResumeAnimation(2, i);
          }
        }
        sector_ten = (SectorTen *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector10");
        for (j = 0; sector_ten->animated_model->part_count > j; j++) {
          if (STRCMP(((String *)((int)sector_ten->animated_model->meshes + 123 * j * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_ten->animated_model->ResumeAnimation(2, j);
          }
        }
        sector_eleven = (SectorEleven *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector11");
        for (k = 0; sector_eleven->animated_model->part_count > k; k++) {
          if (STRCMP(((String *)((int)sector_eleven->animated_model->meshes + 123 * k * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_eleven->animated_model->ResumeAnimation(2, k);
          }
        }
        sector_fourteen = (SectorFourteen *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector14");
        for (m = 0; sector_fourteen->animated_model->part_count > m; m++) {
          if (STRCMP(((String *)((int)sector_fourteen->animated_model->meshes + 123 * m * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_fourteen->animated_model->ResumeAnimation(2, m);
          }
        }
      } else if (*(unsigned short *)&cutscene_frame == 50) {
        sector_eight_again = (SectorEightAgain *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector08");
        for (n = 0; sector_eight_again->animated_model->part_count > n; n++) {
          if (STRCMP(((String *)((int)sector_eight_again->animated_model->meshes + 123 * n * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_eight_again->animated_model->PauseAnimation(2, n);
            ((Model *)(Level *)sector_eight_again->animated_model)->OpenPrompt(14, n);
          }
        }
        sector_ten_again = (SectorTenAgain *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector10");
        for (p = 0; sector_ten_again->animated_model->part_count > p; p++) {
          if (STRCMP(((String *)((int)sector_ten_again->animated_model->meshes + 123 * p * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_ten_again->animated_model->PauseAnimation(2, p);
            ((Model *)(Level *)sector_ten_again->animated_model)->OpenPrompt(14, p);
          }
        }
        sector_eleven_again = (SectorElevenAgain *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector11");
        for (q = 0; sector_eleven_again->animated_model->part_count > q; q++) {
          if (STRCMP(((String *)((int)sector_eleven_again->animated_model->meshes + 123 * q * 4 + 128))->GetText(),
                     "04_cutscene") == 0) {
            sector_eleven_again->animated_model->PauseAnimation(2, q);
            ((Model *)(Level *)sector_eleven_again->animated_model)->OpenPrompt(14, q);
          }
        }
        sector_fourteen_again =
            (SectorFourteenAgain *)GetApp()->game->FindSectorByName("04_smugglers_hideout_sector14");
        for (material_index = 0; sector_fourteen_again->animated_model->part_count > material_index; material_index++) {
          if (STRCMP(((String *)((int)sector_fourteen_again->animated_model->meshes + 123 * material_index * 4 + 128))
                         ->GetText(),
                     "04_cutscene") == 0) {
            sector_fourteen_again->animated_model->PauseAnimation(2, material_index);
            ((Model *)(Level *)sector_fourteen_again->animated_model)->OpenPrompt(1, material_index);
          }
        }
      }
    }
    if (cutscene_id == 7) {
      babyjane_again = (BabyjaneAgain *)GetApp()->game->FindEntityByName("box_splicer_babyjane01");
      if (babyjane_again != NULL) {
        babyjane_again->unknown_74 = 0;
      }
    }
    if (cutscene_id == 3) {
      if (*(unsigned short *)&cutscene_frame == 2) {
        door = GetApp()->game->FindEntityByName("Prop_door_thin_5");
        app6 = GetApp();
        events_door = (int)app6->game->dispatcher;
        message.x = 25;
        message.y = 0;
        SendEntityEvent(events_door, this, door, 0, message.x, (char *)message.y);
      } else if (*(unsigned short *)&cutscene_frame - 256 == 119) {
        door = GetApp()->game->FindEntityByName("Prop_door_thin_5");
        app6 = GetApp();
        events_door = (int)app6->game->dispatcher;
        message.x = 25;
        message.y = 0;
        SendEntityEvent(events_door, this, door, 0, message.x, (char *)message.y);
      }
      if (cutscene_frame >= 221 && cutscene_frame < 231) {
        *effect_position = -9596567;
        effect_position[1] = 0x1e93f7;
        scene_id = -3112960;
        blood_effects = GetApp()->game->level->effects;
        message.x = 0;
        blood_effects->Add(2, (Vec3 *)effect_position, 3, (Entity *)(OwnerObject *)message.x);
      }
    }
    if (cutscene_id == 4) {
      if (is_holding != 0) {
        hold_value = hold_timer;
        hold_timer = hold_value + 1;
      }
      if (cutscene_frame >= 63 && cutscene_frame <= 80) {
        *effect_position = -20187840;
        effect_position[1] = -2294284;
        scene_id = 0x2ed168;
        scene_four_effects = GetApp()->game->level->effects;
        message.x = 0;
        scene_four_effects->Add(2, (Vec3 *)effect_position, 3, (Entity *)(OwnerObject *)message.x);
      }
    }
    if (is_holding == 0) {
      frame_value = cutscene_frame;
      cutscene_frame = frame_value + 1;
    }
    if (cutscene_id == 1) {
      if (*(unsigned short *)&cutscene_frame == 1) {
        helpers4 = (BrewHelpers *)GetApp()->game->level->player;
        events_start = (int)GetApp()->game->dispatcher;
        message.x = 43;
        message.y = 0;
        SendEntityEvent(events_start, this, (Entity *)helpers4, 0, message.x, (char *)message.y);
      }
      if (cutscene_frame >= 24 && cutscene_frame <= 47) {
        scene_id = 0x2e1be76;
        effect_position[1] = -3560505;
        *effect_position = -9915825;
        first_blood = GetApp()->game->level->effects;
        message.x = 0;
        first_blood->Add(2, (Vec3 *)effect_position, 3, (Entity *)(OwnerObject *)message.x);
      }
      if (cutscene_frame >= 71 && cutscene_frame <= 81) {
        scene_id = 0x2e1be76;
        effect_position[1] = -3560505;
        *effect_position = -9915825;
        second_blood = GetApp()->game->level->effects;
        message.x = 0;
        second_blood->Add(2, (Vec3 *)effect_position, 3, (Entity *)(OwnerObject *)message.x);
      }
      if (cutscene_frame >= 127 && cutscene_frame <= 140) {
        scene_id = 0x2e1be76;
        effect_position[1] = -3560505;
        *effect_position = -9915825;
        third_blood = GetApp()->game->level->effects;
        message.x = 0;
        third_blood->Add(2, (Vec3 *)effect_position, 3, (Entity *)(OwnerObject *)message.x);
      }
    }
    if (cutscene_id == 4) {
      end_frame = 195;
      if (*(unsigned short *)&cutscene_frame == 1) {
        camera_path = this->camera_path;
        app7 = GetApp();
        view_height = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
        app8 = GetApp();
        view_width = VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer);
        message.x = 32768;
        message.y = 0x3e80000;
        VCALL(camera_path, CAMERA_SET_PERSPECTIVE)(camera_path, view_width * 0x10000, view_height * 0x10000, 0x460000,
                                                   message.x, message.y);
        helpers5 = (BrewHelpers *)GetApp()->game->level->player;
        events_little_sister = (int)GetApp()->game->dispatcher;
        message.x = 43;
        message.y = 0;
        SendEntityEvent(events_little_sister, this, (Entity *)helpers5, 0, message.x, (char *)message.y);
      }
      if (*(unsigned short *)&cutscene_frame == 128) {
        state_machine = GetApp()->game->level->player->hands;
        new_state = (PlayerState *)*state_machine->states;
        if (new_state != NULL) {
          old_state_alive = (int)state_machine->owner;
          if (old_state_alive != 0) {
            old_state = (PlayerState *)state_machine->current_state;
            state_machine->previous_state = (LittleSister *)old_state;
            if (old_state != NULL) {
              exit_function = old_state->exit_function;
              if (exit_function != 0) {
                exit_owner = (int)state_machine->owner;
                ((Function)exit_function)(exit_owner);
              }
            }
            state_machine->current_state = (LittleSister *)new_state;
            if (new_state->callback != NULL) {
              enter_owner = (int)state_machine->owner;
              new_state->callback(enter_owner);
            }
          }
        }
      }
      if (*(unsigned short *)&cutscene_frame == 122) {
        is_holding = 1;
        AT(AnimatedModel *, GetApp()->game->FindEntityByName("box_LittleSister"), 552)->PauseAnimation(1, 0);
        ((Steinman *)this->actors[2])->scene_model->PauseAnimation(1, 0);
      }
      current_path = this->camera_path;
      app9 = GetApp();
      frame_height = VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer);
      app10 = GetApp();
      frame_width = VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer);
      message.x = 32768;
      message.y = 0x3e80000;
      VCALL(current_path, CAMERA_SET_PERSPECTIVE)(current_path, frame_width * 0x10000, frame_height * 0x10000, 0x500000,
                                                  message.x, message.y);
    }
    if (*(unsigned short *)((int)steps + 13 * next_cue * 16 + 156) == *(unsigned short *)&cutscene_frame &&
        cue_count > next_cue) {
      if (cutscene_id == 2 && *(unsigned short *)&cutscene_frame == 1) {
        helpers6 = (BrewHelpers *)GetApp()->game->level->player;
        events_scene_two = (int)GetApp()->game->dispatcher;
        message.x = 39;
        message.y = 0;
        SendEntityEvent(events_scene_two, this, (Entity *)helpers6, 0, message.x, (char *)message.y);
      }
      if (cutscene_id == 4) {
        cue_frame = cutscene_frame;
        if (cue_frame == 1) {
          helpers7 = (BrewHelpers *)GetApp()->game->level->player;
          events_scene_four = (int)GetApp()->game->dispatcher;
          message.x = 62;
          message.y = 0;
          SendEntityEvent(events_scene_four, this, (Entity *)helpers7, 0, message.x, (char *)message.y);
        }
      }
      cue_slot = 0;
      for (;;) {
        cue = (Entries2 *)((int)steps + 13 * next_cue * 16);
        if (cue->address <= cue_slot) {
          break;
        }
        cue_actor_index = *(int *)((int)cue + cue_slot * 4 + 32);
        actors = (Steinman **)this->actors;
        cue_actor = actors[cue_actor_index];
        cue_slot = (short)(cue_slot + 1);
        cue_actor->is_active = 1;
      }
      actor_slot = 0;
      for (;;) {
        cue_index = next_cue;
        cue_offset = 13 * cue_index;
        if (*(int *)((int)steps + cue_offset * 16) <= actor_slot) {
          break;
        }
        actor = (Steinman *)this->actors[*(int *)((int)steps + cue_offset * 16 + actor_slot * 4 + 8)];
        actor_type = *(signed char *)&actor->type;
        if (actor_type == 14) {
          AT(short, actor, 784) = *(short *)&cutscene_id;
          ((BigDaddy *)actor)->ThuggishSplicerSetState(0);
          AT(int, actor, 924) = 1;
        } else if (actor_type == 10) {
          actor->should_return = *(short *)&cutscene_id;
          actor->SetState(12);
          actor->target_2 = 1;
        } else if (actor_type == 8) {
          *(signed char *)(unsigned char *)((int)actor + 564) = AT(signed char, this, 352);
          sister_machine = AT(PlayerStateMachine *, actor, 592);
          sister_state = sister_machine->states[13];
          if (sister_state != NULL) {
            sister_owner = (LittleSister *)sister_machine->owner;
            if (sister_owner != NULL) {
              sister_old_state = sister_machine->current_state;
              sister_machine->previous_state = sister_old_state;
              if (sister_old_state != NULL) {
                sister_exit_function = *(int *)&sister_old_state->name[8];
                if (sister_exit_function != 0) {
                  sister_exit_owner = (LittleSister *)sister_machine->owner;
                  ((Function)sister_exit_function)(sister_exit_owner);
                }
              }
              sister_machine->current_state = sister_state;
              if (*(Function *)&sister_state->name[0] != NULL) {
                sister_enter_owner = (LittleSister *)sister_machine->owner;
                (*(Function *)&sister_state->name[0])(sister_enter_owner);
              }
            }
          }
          AT(int, actor, 712) = 1;
          actor->is_active_2 = 1;
        } else if (actor_type == 2) {
          AT(short, actor, 796) = *(short *)&cutscene_id;
          ((BigDaddy *)actor)->SetState(0);
          AT(int, actor, 808) = 1;
          actor->is_active_2 = 1;
        } else if (actor_type == 18) {
          if (actor->scene_model->PlayAnimationSlot(0, 0) != NULL) {
            actor->is_playing = (Steinman *)1;
          }
        } else if (actor_type == 25) {
          AT(AnimatedModel *, actor, 628)->ResumeAnimation(1, 0);
        }
        actor_slot = (short)(actor_slot + 1);
      }
      cue_extra = *(short *)((int)steps + cue_offset * 16 + 158);
      for (unused_index = 0; cue_extra > unused_index; unused_index = (short)(unused_index + 1)) {
      }
      next_cue = cue_index + 1;
    }
    if (is_defeated == 1) {
      if (this->camera_path->unknown_dc->unknown_1c == 0) {
        if (is_holding == 0) {
          path_methods = this->camera_path->path_methods;
          update_offset = path_methods->update_offset;
          METHOD(METHOD_ADDRESS(update_offset, path_methods))(this->camera_path, elapsed_time);
        }
      } else {
        GetApp()->game->level->player->unknown_274 = 0;
        message.SceneNodeGetPosition(this->camera_path);
        camera_z = message.z;
        axis_y.SceneNodeGetPosition(this->camera_path);
        camera_y = axis_y.y;
        ((Vec3 *)effect_position)->SceneNodeGetPosition(this->camera_path);
        camera_x = *effect_position;
        ((Camera *)GetApp()->game->level->player->camera)->SetUp(camera_x, camera_y, camera_z);
        message.GetForwardVector(this->camera_path);
        target_z = message.z;
        axis_y.GetForwardVector(this->camera_path);
        target_y = axis_y.y;
        ((Vec3 *)effect_position)->GetForwardVector(this->camera_path);
        target_x = *effect_position;
        ((Camera *)GetApp()->game->level->player->camera)->SetForward(target_x, target_y, target_z);
        active_engine = GetApp()->game->engine;
        active_engine->camera = (Camera *)GetApp()->game->level->player->camera;
        end_frame = cutscene_frame;
        is_defeated = 0;
      }
    }
  }
  return 1;
}

// Plays the scripted scenes: shows the subtitle lines on time and queues tips.
void PlayingScreen::UpdateCutscene() {
  BrewHelpers *helpers;
  App *app;
  LittleSisterBox *little_sister_box;
  Hud *hud_first;
  App *app2;
  Hud *hud_second;
  App *app3;
  Hud *hud_third;
  App *app4;
  Hud *hud_fourth;
  App *app5;
  Hud *hud_fifth;
  App *app6;
  Hud *hud_sixth;
  App *app7;
  Hud *hud_seventh;
  App *app8;
  Hud *hud_eighth;
  App *app9;
  App *app10;
  int screen_height;
  App *app11;
  int screen_width;
  App *app12;
  TextDrawer *text;
  App *app13;
  int second_height;
  App *app14;
  int second_width;
  App *app15;
  short frame;
  App *app16;
  int third_height;
  App *app17;
  int third_width;
  App *app18;
  App *app19;
  int fourth_height;
  App *app20;
  int fourth_width;
  App *app21;
  App *app22;
  int fifth_height;
  App *app23;
  int fifth_width;
  App *app24;
  App *app25;
  int sixth_height;
  App *app26;
  int sixth_width;
  App *app27;
  App *app28;
  int seventh_height;
  App *app29;
  int seventh_width;
  App *app30;
  char *line;
  int text_x;
  int text_y;
  App *app31;
  int final_height;

  helpers = (BrewHelpers *)GET_HELPER();
  if (is_cutscene_playing == 0) {
    helpers->GetAppInstance()->game->level->unknown_15c = 0;
  } else {
    helpers->GetAppInstance()->game->level->unknown_15c = 1;
    app = GetApp();
    app->game->input->IsKeyDown(KEY_2);
    switch (*(short *)&cutscene_id) {
    case 4:
      if (*(unsigned short *)&hold_timer > 855) {
        hold_timer = 0;
        little_sister_box = (LittleSisterBox *)GetApp()->game->FindEntityByName("box_LittleSister");
        little_sister_box->animated_model->ResumeAnimation(1, 0);
        GetApp()->game->FindEntityByName("box_tenenbaum");
        little_sister_box->animated_model->ResumeAnimation(1, 0);
        is_holding = 0;
        VCALL(camera_path, CAMERA_SET_VIEW)(camera_path, 0);
      }
      if (*(unsigned short *)&hold_timer == 0 || *(unsigned short *)&hold_timer != 1) {
        break;
      }
      hud_first = GetApp()->game->level->hud;
      *(short *)((int)hud_first + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 21;
      app2 = GetApp();
      *(signed char *)&app2->game->level->hud->pending_dialogue_count =
          app2->game->level->hud->pending_dialogue_count + 1;
      hud_second = GetApp()->game->level->hud;
      *(short *)((int)hud_second + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 17;
      app3 = GetApp();
      *(signed char *)&app3->game->level->hud->pending_dialogue_count =
          app3->game->level->hud->pending_dialogue_count + 1;
      hud_third = GetApp()->game->level->hud;
      *(short *)((int)hud_third + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 22;
      app4 = GetApp();
      *(signed char *)&app4->game->level->hud->pending_dialogue_count =
          app4->game->level->hud->pending_dialogue_count + 1;
      hud_fourth = GetApp()->game->level->hud;
      *(short *)((int)hud_fourth + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 18;
      app5 = GetApp();
      *(signed char *)&app5->game->level->hud->pending_dialogue_count =
          app5->game->level->hud->pending_dialogue_count + 1;
      hud_fifth = GetApp()->game->level->hud;
      *(short *)((int)hud_fifth + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 23;
      app6 = GetApp();
      *(signed char *)&app6->game->level->hud->pending_dialogue_count =
          app6->game->level->hud->pending_dialogue_count + 1;
      hud_sixth = GetApp()->game->level->hud;
      *(short *)((int)hud_sixth + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 19;
      app7 = GetApp();
      *(signed char *)&app7->game->level->hud->pending_dialogue_count =
          app7->game->level->hud->pending_dialogue_count + 1;
      hud_seventh = GetApp()->game->level->hud;
      *(short *)((int)hud_seventh + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 24;
      app8 = GetApp();
      *(signed char *)&app8->game->level->hud->pending_dialogue_count =
          app8->game->level->hud->pending_dialogue_count + 1;
      hud_eighth = GetApp()->game->level->hud;
      *(short *)((int)hud_eighth + GetApp()->game->level->hud->pending_dialogue_count * 8 + 0x111ec) = 25;
      app9 = GetApp();
      *(signed char *)&app9->game->level->hud->pending_dialogue_count =
          app9->game->level->hud->pending_dialogue_count + 1;
      break;
    case 1:
      GetApp()->game->level->hud->is_diary_shown = 0;
      frame = cutscene_frame;
      if (frame > 10 && frame < 36) {
        text_y = 275;
        app16 = GetApp();
        third_height = app16->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (third_height - 46) << 16, 1);
        app17 = GetApp();
        third_width = app17->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(third_width * 0x10000, 0x230000, 0x10000);
        app18 = GetApp();
        app18->game->level->hud->dialogue_panel->Render();
        GetApp()->game->text->DrawText(" Steinman: What can I do with this one, ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = " Aphrodite\? ";
        text_x = 5;
        text->DrawText(line, text_x, text_y, 10, 1);
      } else if (frame >= 50 && frame < 65) {
        text_y = 260;
        app19 = GetApp();
        fourth_height = app19->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (fourth_height - 46) << 16, 1);
        app20 = GetApp();
        fourth_width = app20->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(fourth_width * 0x10000, 0x230000, 0x10000);
        app21 = GetApp();
        app21->game->level->hud->dialogue_panel->Render();
        text = GetApp()->game->text;
        line = " Steinman: SHE WON'T STAY STILL! ";
        text_x = 5;
        text->DrawText(line, text_x, text_y, 10, 1);
      } else if (frame >= 66 && frame < 95) {
        text_y = 275;
        app22 = GetApp();
        fifth_height = app22->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (fifth_height - 46) << 16, 1);
        app23 = GetApp();
        fifth_width = app23->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(fifth_width * 0x10000, 0x230000, 0x10000);
        app24 = GetApp();
        app24->game->level->hud->dialogue_panel->Render();
        GetApp()->game->text->DrawText(" Steinman: I want to make them beautiful, ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = " but they always turn out wrong! That one; ";
        text_x = 5;
        text->DrawText(line, text_x, text_y, 10, 1);
      } else if (frame >= 96 && frame < 120) {
        text_y = 275;
        app25 = GetApp();
        sixth_height = app25->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (sixth_height - 46) << 16, 1);
        app26 = GetApp();
        sixth_width = app26->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(sixth_width * 0x10000, 0x230000, 0x10000);
        app27 = GetApp();
        app27->game->level->hud->dialogue_panel->Render();
        GetApp()->game->text->DrawText(" too fat, this one; too tall or this one; ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = " too symmetrical, and now- ";
        text_x = 5;
        text->DrawText(line, text_x, text_y, 10, 1);
      } else if (frame >= 121 && frame < 150) {
        text_y = 275;
        app28 = GetApp();
        seventh_height = app28->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (seventh_height - 46) << 16, 1);
        app29 = GetApp();
        seventh_width = app29->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(seventh_width * 0x10000, 0x230000, 0x10000);
        app30 = GetApp();
        app30->game->level->hud->dialogue_panel->Render();
        GetApp()->game->text->DrawText("Steinman: What's this, goddess\? An intruder! ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = "And he is ugly! UGLY! UGLY! UGLY!!! ";
        text_x = 5;
        text->DrawText(line, text_x, text_y, 10, 1);
      }
      break;
    case 2:
      if (cutscene_frame <= 15) {
        break;
      }
      if (cutscene_frame < 50) {
        text_y = 275;
        app10 = GetApp();
        screen_height = app10->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (screen_height - 46) << 16, 1);
        app11 = GetApp();
        screen_width = app11->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(screen_width * 0x10000, 0x230000, 0x10000);
        app12 = GetApp();
        app12->game->level->hud->dialogue_panel->Render();
        GetApp()->game->text->DrawText("Johnny:  Just let me go... you can keep", 10, 260, 10, 1);
        text_x = 10;
        text = GetApp()->game->text;
        line = "my gun. You can - ";
        text->DrawText(line, text_x, text_y, 10, 1);
      } else if (cutscene_frame < 90) {
        app13 = GetApp();
        second_height = app13->game->engine->renderer->GetHeight();
        GetApp()->game->level->hud->dialogue_panel->SetTranslation(0, (second_height - 46) << 16, 1);
        app14 = GetApp();
        second_width = app14->game->engine->renderer->GetWidth();
        GetApp()->game->level->hud->dialogue_panel->SetScale(second_width * 0x10000, 0x230000, 0x10000);
        app15 = GetApp();
        text_y = 275;
        app15->game->level->hud->dialogue_panel->Render();
        GetApp()->game->text->DrawText("Johnny: Please, lady... I didn't mean no ", 10, 260, 10, 1);
        text_x = 10;
        text = GetApp()->game->text;
        line = "trespass. Just don't hurt me...";
        text->DrawText(line, text_x, text_y, 10, 1);
      }
      break;
    }
    app31 = GetApp();
    final_height = app31->game->engine->renderer->GetHeight();
    GetApp()->game->level->hud->dialogue_panel->SetTranslation(0x50000, (final_height - 40) << 16, 0);
  }
}

PlayingScreen::~PlayingScreen() {
  int index;
  Steinman *actor;
  Octree *map;
  Sector *sector;
  unsigned int entity_total;
  unsigned int slot;
  Entity **entities;

  index = 0;
  while (actor_count > index) {
    actor = (Steinman *)actors[index];
    map = GetApp()->game->level->collision->tree;
    if (*(short *)&actor->sector != -1) {
      sector = (Sector *)((int)map->sectors + *(short *)&actor->sector * 40);
      entity_total = sector->entity_count;
      slot = 0;
      while (entity_total > slot) {
        if ((int)sector->entities[slot] != (int)actor) {
          slot++;
          continue;
        }
      remove_from_sector:;
        if (slot != -1) {
          for (;;) {
            slot++;
            if (*(unsigned int *)&sector->entity_count <= slot) {
              break;
            }
            entities = sector->entities;
            *(int *)((int)&entities[slot] - 4) = (int)entities[slot];
          }
          sector->entity_count--;
        }
        goto next_actor;
      }
      slot = -1;
      goto remove_from_sector;
    }
  next_actor:;
    index = (index + 1) & 255;
    actor->sector = 65535;
  }
  if (actors != NULL) {
    operator delete[]((void *)(int)actors);
    actors = NULL;
  }
  if (steps != NULL) {
    Array_Delete((int)steps, 208, (int)CutsceneCue_Destroy, 0);
    steps = NULL;
  }
  if (camera_path != NULL) {
    VCALL(camera_path, CAMERA_DESTROY)(camera_path, 1);
    camera_path = NULL;
  }
}

void ScreenManager::DestroyParts(int should_free) {
  Sprite *last_part;
  Sprite *part;

  if (pause_background != NULL) {
    delete pause_background;
    pause_background = NULL;
  }
  if (pause_overlay != NULL) {
    delete pause_overlay;
    pause_overlay = NULL;
  }
  if (loading_screen != NULL) {
    delete loading_screen;
    loading_screen = NULL;
  }
  if (screen != NULL) {
    delete screen;
    screen = NULL;
  }
  if (backdrop != NULL) {
    delete backdrop;
    backdrop = NULL;
  }
  if (fade_colour != NULL) {
    operator delete(fade_colour);
    fade_colour = NULL;
  }
  last_part = radio_sprite;
  if (last_part != NULL) {
    part = last_part;
    delete part;
    radio_sprite = NULL;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void TextDrawer::DestroyTwoParts(int should_free) {
  Sprite *last_part;
  Sprite *part;

  if (font_image != NULL) {
    delete font_image;
    font_image = NULL;
  }
  last_part = scroll_arrows;
  if (last_part != NULL) {
    part = last_part;
    delete part;
    scroll_arrows = NULL;
  }
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

int Camera::SetView(int value) {
  Camera *self;

  animator->Update(value);
  self = this;
  self->ApplyStoredView();
}
