// Switches between the title, loading, playing and menu screens.

#include "bioshock.h"

ScreenManager *ScreenManager_Create(ScreenManager *screens) {
  int zero;

  if (screens == NULL) {
    screens = (ScreenManager *)operator_new(68);
    if (screens == NULL) {
      screens = NULL;
      return screens;
    }
  }
  zero = 0;
  screens->next_screen = 0;
  screens->previous_screen = 0;
  screens->current_screen = 0;
  ScreenManager_ChangeScreen(screens, 2);
  ScreenManager_CreatePauseSprites(screens);
  ScreenManager_CreateBackdrop(screens);
  screens->is_fading = 1;
  screens->zero = zero;
  screens->is_first_options = 1;
  return screens;
}

void ScreenManager_CreateBackdrop(ScreenManager *screens) {
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_d;
  Colour3 *backdrop_flags;
  App *app;
  int height;
  App *app2;

  screens->backdrop = Quad_Create(NULL, GetApp()->game->engine);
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
  *(unsigned short *)&screens->fade_step = 65516;
  screens->fade_speed = 27;
  screens->backdrop_opacity = 2;
  backdrop_flags = (Colour3 *)operator_new(16);
  if (backdrop_flags != NULL) {
    backdrop_flags->red = 1;
    backdrop_flags->green = 1;
    backdrop_flags->blue = 1;
    backdrop_flags->alpha = 1;
  }
  screens->fade_colour = backdrop_flags;
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  Quad_SetScale(screens->backdrop,
                VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                height * 0x10000, 0x10000);
  Quad_SetColour(screens->backdrop, 14268, 34374, 10377, 0x4f2c0 * screens->backdrop_opacity / 1000);
  Quad_SetTranslation(screens->backdrop, 0, 0, 0);
  Quad_SetCorners(screens->backdrop, &corner_a, &corner_b, &corner_c, &corner_d);
  screens->backdrop->blend_mode = 1;
  screens->backdrop->is_blended = 1;
}

void ScreenManager_CreatePauseSprites(ScreenManager *screens) {
  int name;
  int name_parts[3];
  Quad *top_sprite;
  int top_name;
  App *app;
  int height;
  App *app2;
  int width;
  Quad *second_sprite;
  int second_name;
  App *app3;
  int second_height;
  App *app4;
  int second_width;
  RadioSprite *radio_sprite;
  int radio_name;

  top_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  screens->pause_background = top_sprite;
  name = 0;
  name_parts[1] = (int)"menu_pouse_screen.png";
  name_parts[2] = 0;
  *name_parts = (int)"menu_pouse_screen.png";
  String_AssignLimited((String *)&name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  VCALL(top_sprite, QUAD_LOAD_TEXTURE)(top_sprite, &name, 0);
  top_name = name;
  FREE(top_name);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  *name_parts = height * 0x10000;
  Sprite_SetSize(screens->pause_background, 0, 0, width * 0x10000, *name_parts);
  second_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  screens->pause_overlay = second_sprite;
  String_CreateLimited3((String *)&name, "menu_pouse_screen2.png", NULL);
  VCALL(second_sprite, QUAD_LOAD_TEXTURE)(second_sprite, &name, 0);
  second_name = name;
  FREE(second_name);
  app3 = GetApp();
  second_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  app4 = GetApp();
  second_width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  *name_parts = second_height * 0x10000;
  Sprite_SetSize(screens->pause_overlay, 0, 0, second_width * 0x10000, *name_parts);
  radio_sprite = (RadioSprite *)Sprite_Create(NULL, GetApp()->game->engine);
  screens->radio_sprite = radio_sprite;
  String_CreateLimited3((String *)&name, "radio_msg_map_menu.png", NULL);
  VCALL(radio_sprite, QUAD_LOAD_TEXTURE)(radio_sprite, &name, 0);
  radio_name = name;
  FREE(radio_name);
}

LoadingScreen *ScreenManager_CreateScreen(ScreenManager *screens, unsigned int screen_id) {
  switch (screen_id) {
  default:
    return NULL;
  case 0:
    return NULL;
  case 1:
    return (LoadingScreen *)Flag_Create(NULL);
  case 2:
    return (LoadingScreen *)LogoScreen_Create(NULL);
  case 3:
    return (LoadingScreen *)TitleScreen_Create(NULL);
  case 4:
    return (LoadingScreen *)MainMenuScreen_Create(NULL);
  case 5:
    return (LoadingScreen *)ActiveObject_Create(NULL);
  case 6:
    return (LoadingScreen *)LevelSelectScreen_Create(NULL);
  case 7:
    return NULL;
  case 8:
    return LoadingScreen_Create2(NULL);
  case 9:
    return (LoadingScreen *)HelpText_Create(NULL);
  case 10:
    return (LoadingScreen *)AboutScreen_Create(NULL);
  case 11:
    return (LoadingScreen *)OptionsScreen_Create(NULL);
  case 12:
    return (LoadingScreen *)CreditsScreen_Create(NULL);
  case 13:
    return (LoadingScreen *)SaveBeforeExitScreen_Create(NULL);
  case 14:
    return NULL;
  case 15:
    return (LoadingScreen *)LoadingScreen_Create(NULL);
  case 16:
    return (LoadingScreen *)LoseProgressScreen_Create(NULL);
  }
}

int ScreenManager_ChangeScreen(ScreenManager *screens, unsigned int screen_id) {
  unsigned char pending_screen;
  App *app;

  if (screens->is_fading == 0) {
    if (!(screen_id == 0 || screen_id >= 17) && screens->current_screen != screen_id) {
      pending_screen = *(signed char *)&screens->next_screen;
      if (pending_screen != screen_id) {
        screens->next_screen = (signed char)screen_id;
        if (screens->screen != NULL) {
          VCALL(screens->screen, SCREEN_DESTROY)(screens->screen, 1);
          screens->screen = NULL;
        }
        screens->transition_hold = 0;
        screens->screen = ScreenManager_CreateScreen(screens, screens->next_screen);
        app = GetApp();
        VCALL(app->game->renderer, RENDERER_SET_TEXTURE)(app->game->renderer, -1);
        screens->is_changing = 1;
        return 1;
      }
    }
  }
  return 0;
}

void ScreenManager_DrawSystemText(ScreenManager *screens, char *text, int x, int y, int is_centred,
                                  unsigned int colour_index) {
  int wide_text[50];
  int length;
  IDisplay *colour_display;
  int colour;
  App *(*get_app)();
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
  get_app = GET_HELPER()->GetAppInstance;
  if (is_centred != 0) {
    flags = 32800;
    display = get_app()->display;
  } else {
    display = get_app()->display;
    flags = 32768;
  }
  Display_DrawText(display, 32769, (int)wide_text, -1, x, y, 0, flags);
}

LoadingScreen *ScreenManager_GetLoadingScreen(ScreenManager *screens) { return screens->loading_screen; }

int ScreenManager_Render(ScreenManager *screens) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;
  App *app6;

  if (screens->loading_screen != NULL) {
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_BEGIN_FRAME)(app->game->renderer);
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_BEGIN_2D)(app2->game->renderer);
    VCALL(screens->loading_screen, SCREEN_RENDER)(screens->loading_screen);
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_END_2D)(app3->game->renderer);
    TextDrawer_Flush(GetApp()->game->text, 0);
    app4 = GetApp();
    VCALL(app4->game->renderer, RENDERER_BEGIN_2D)(app4->game->renderer);
    if (screens->is_fading != 0) {
      ScreenManager_UpdateFade(screens);
    }
    app5 = GetApp();
    VCALL(app5->game->renderer, RENDERER_END_2D)(app5->game->renderer);
    app6 = GetApp();
    VCALL(app6->game->renderer, RENDERER_END_FRAME)(app6->game->renderer);
  } else if (screens->is_fading != 0) {
    ScreenManager_UpdateFade(screens);
  }
  return 0;
}

int ScreenManager_Update(ScreenManager *screens, int elapsed) {
  signed char is_waiting;
  MethodOffsets2 *method_table;
  int method_offset;
  MethodOffsets2 *loaded_method_table;
  int loaded_method_offset;

  if (screens->is_changing != 0) {
    if (screens->is_fading == 0) {
      screens->is_fading = 1;
    } else {
      is_waiting = screens->fade_step == 0;
      if (screens->fade_step >= 0) {
        is_waiting = screens->transition_hold == 0;
      }
      if (!is_waiting) {
        screens->transition_hold = 0;
        *(signed char *)&screens->previous_screen = *(signed char *)&*screens;
        *(signed char *)&*screens = *(signed char *)&screens->next_screen;
        screens->next_screen = 0;
        ScreenManager_DestroyScreen(screens, screens->loading_screen);
        screens->loading_screen = screens->screen;
        screens->screen = NULL;
        screens->is_changing = 0;
      }
    }
    if (screens->current_screen == 1 || screens->current_screen == 2 || screens->current_screen == 3) {
      if (screens->loading_screen != NULL) {
        method_table = screens->loading_screen->method_table;
        method_offset = method_table->method_offset;
        ((Function)(method_offset + (int)method_table))(screens->loading_screen, elapsed);
      }
    }
  } else if (screens->loading_screen != NULL && screens->is_fading == 0) {
    loaded_method_table = screens->loading_screen->method_table;
    loaded_method_offset = loaded_method_table->method_offset;
    ((Function)(loaded_method_offset + (int)loaded_method_table))(screens->loading_screen, elapsed);
  }
  return 0;
}

int ScreenManager_UpdateFade(ScreenManager *screens) {
  short opacity;
  int fade_speed;
  int new_opacity;

  opacity = screens->backdrop_opacity;
  if (opacity >= 254) {
    fade_speed = screens->fade_speed;
    screens->fade_step = -fade_speed;
  }
  if (opacity <= 2) {
    screens->fade_step = AT(short, screens, 40);
    screens->is_fading = 0;
  }
  new_opacity = opacity + *(unsigned short *)&screens->fade_step;
  screens->backdrop_opacity = new_opacity;
  screens->fade_colour->alpha = (short)new_opacity;
  Quad_SetColour(screens->backdrop, 0x4f2c0 * screens->fade_colour->red / 1000,
                 0x4f2c0 * screens->fade_colour->green / 1000, 0x4f2c0 * screens->fade_colour->blue / 1000,
                 0x4f2c0 * (short)new_opacity / 1000);
  return VCALL(screens->backdrop, QUAD_RENDER)(screens->backdrop);
}

int ScreenManager_DestroyScreen(ScreenManager *screens, LoadingScreen *screen) {
  int result;
  LoadingScreen *doomed_screen;

  result = 0;
  if (screen != NULL) {
    doomed_screen = screen;
    VCALL(doomed_screen, SCREEN_DESTROY)(doomed_screen, 1);
  }
  return result;
}

PlayingScreen *PlayingScreen_Create(PlayingScreen *screen, char *script_name, int is_waiting) {
  int basis;

  if (screen == NULL) {
    screen = (PlayingScreen *)operator_new(528);
    if (screen == NULL) {
      screen = NULL;
      return screen;
    }
  }
  EntityBase_Create((EntityBase *)screen, script_name);
  screen->methods = (int)PlayingScreen_methods;
  basis = (int)screen + 320;
  Entity_SetType((EntityView5 *)screen, 20);
  screen->is_waiting_for_camera = is_waiting;
  screen->unknown_3c = 1;
  screen->cutscene_frame = 0;
  STRCPY(screen->unknown_17c, script_name);
  screen->unknown_74 = 1;
  *(short *)&screen->cutscene_id = 0;
  screen->basis = basis;
  screen->basis_2 = basis;
  screen->basis_3 = basis;
  screen->is_cutscene_playing = 0;
  screen->is_holding = 0;
  screen->hold_timer = 0;
  return screen;
}

// Fires each cutscene sound effect on its exact frame.
int PlayingScreen_PlayCutsceneSounds(PlayingScreen *screen) {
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
  switch (*(short *)&screen->cutscene_id) {
  default:
    return result;
  case 1:
    first_frame = screen->cutscene_frame;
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
    return VCALL(app36->game->sound, SOUND_PLAY)(app36->game->sound, 48);
  case 2:
    if (screen->cutscene_frame > 5 && screen->cutscene_frame < 65) {
      app26 = (App *)((Function)AT(int, result, 192))();
      VCALL(app26->game->sound, SOUND_PLAY)(app26->game->sound, 96);
    }
    second_frame = screen->cutscene_frame;
    if (second_frame != 100) {
      if (second_frame <= 100) {
        if (second_frame != 10) {
          if (second_frame <= 10) {
            if (second_frame == 0 || second_frame == 1) {
              app27 = GetApp();
              return VCALL(app27->game->sound, SOUND_STOP)(app27->game->sound);
            }
            return second_frame;
          }
          switch (second_frame) {
          case 68:
            app28 = GetApp();
            return VCALL(app28->game->sound, SOUND_PLAY)(app28->game->sound, 54);
          case 66:
            app29 = GetApp();
            return VCALL(app29->game->sound, SOUND_PLAY)(app29->game->sound, 56);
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
            return VCALL(app30->game->sound, SOUND_PLAY)(app30->game->sound, 5);
          case 102:
            app31 = GetApp();
            return VCALL(app31->game->sound, SOUND_PLAY)(app31->game->sound, 54);
          case 134:
            return second_frame;
          default:
            return second_frame;
          }
        }
        switch (second_frame) {
        case 207:
          app32 = GetApp();
          return VCALL(app32->game->sound, SOUND_PLAY)(app32->game->sound, 49);
        case 200:
          app33 = GetApp();
          return VCALL(app33->game->sound, SOUND_PLAY)(app33->game->sound, 49);
        default:
          return second_frame;
        }
      }
      app34 = GetApp();
      return VCALL(app34->game->sound, SOUND_PLAY)(app34->game->sound, 56);
    }
    app35 = GetApp();
    return VCALL(app35->game->sound, SOUND_PLAY)(app35->game->sound, 56);
  case 3:
    break;
  case 4:
    if (screen->cutscene_frame > 5 && screen->cutscene_frame < 10) {
      app4 = (App *)((Function)AT(int, result, 192))();
      VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 96);
    }
    switch (screen->cutscene_frame) {
    case 66:
      app5 = GetApp();
      return VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 33);
    case 29:
      app7 = GetApp();
      return VCALL(app7->game->sound, SOUND_PLAY)(app7->game->sound, 45);
    case 63:
      app6 = GetApp();
      return VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 14);
    default:
      return screen->cutscene_frame;
    }
  case 6:
    app3 = (App *)((Function)AT(int, result, 192))();
    return VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 96);
  case 7:
    if (screen->cutscene_frame < 57) {
      app = (App *)((Function)AT(int, result, 192))();
      VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 96);
    }
    if (screen->cutscene_frame == 57) {
      app2 = GetApp();
      return VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 95);
    }
    return screen->cutscene_frame;
  case 0:
  case 5:
    return result;
  }
  if (screen->cutscene_frame > 220 && screen->cutscene_frame < 230) {
    app8 = (App *)((Function)AT(int, result, 192))();
    VCALL(app8->game->sound, SOUND_PLAY)(app8->game->sound, 41);
  }
  frame = screen->cutscene_frame;
  if (frame == 251) {
    app25 = GetApp();
    return VCALL(app25->game->sound, SOUND_PLAY)(app25->game->sound, 102);
  }
  if (frame <= 251) {
    if (frame != 166) {
      if (frame <= 166) {
        if (frame != 108) {
          if (frame <= 108) {
            switch (frame) {
            case 82:
              app9 = GetApp();
              return VCALL(app9->game->sound, SOUND_PLAY)(app9->game->sound, 45);
            case 3:
              app11 = GetApp();
              return VCALL(app11->game->sound, SOUND_PLAY)(app11->game->sound, 87);
            case 50:
              app10 = GetApp();
              return VCALL(app10->game->sound, SOUND_PLAY)(app10->game->sound, 87);
            default:
              return frame;
            }
          }
          switch (frame) {
          case 159:
            app12 = GetApp();
            return VCALL(app12->game->sound, SOUND_PLAY)(app12->game->sound, 14);
          case 127:
            app14 = GetApp();
            return VCALL(app14->game->sound, SOUND_PLAY)(app14->game->sound, 98);
          case 150:
            app13 = GetApp();
            return VCALL(app13->game->sound, SOUND_PLAY)(app13->game->sound, 99);
          default:
            return frame;
          }
        }
        app15 = GetApp();
        return VCALL(app15->game->sound, SOUND_PLAY)(app15->game->sound, 48);
      }
      if (frame != 186) {
        if (frame <= 186) {
          if (frame == 171 || frame == 176 || frame == 181) {
            app16 = GetApp();
            return VCALL(app16->game->sound, SOUND_PLAY)(app16->game->sound, 100);
          }
          return frame;
        }
        switch (frame) {
        case 222:
          app17 = GetApp();
          return VCALL(app17->game->sound, SOUND_PLAY)(app17->game->sound, 26);
        case 189:
          app18 = GetApp();
          return VCALL(app18->game->sound, SOUND_PLAY)(app18->game->sound, 42);
        default:
          return frame;
        }
      }
      app19 = GetApp();
      return VCALL(app19->game->sound, SOUND_PLAY)(app19->game->sound, 14);
    }
    app20 = GetApp();
    return VCALL(app20->game->sound, SOUND_PLAY)(app20->game->sound, 14);
  }
  if (frame == 375) {
    app24 = GetApp();
    return VCALL(app24->game->sound, SOUND_PLAY)(app24->game->sound, 87);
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
          return VCALL(app22->game->sound, SOUND_PLAY)(app22->game->sound, 87);
        case 421:
          app23 = GetApp();
          return VCALL(app23->game->sound, SOUND_PLAY)(app23->game->sound, 101);
        default:
          return frame;
        }
      }
    }
    app23 = GetApp();
    return VCALL(app23->game->sound, SOUND_PLAY)(app23->game->sound, 101);
  }
  if (frame != 351) {
    if (frame <= 351) {
      switch (frame) {
      case 341:
        break;
      case 273:
      case 293:
        app25 = GetApp();
        return VCALL(app25->game->sound, SOUND_PLAY)(app25->game->sound, 102);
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
  return VCALL(app21->game->sound, SOUND_PLAY)(app21->game->sound, 101);
}

int PlayingScreen_Render(PlayingScreen *screen) {
  PlayingScreen_UpdateCutscene(screen);
  return 1;
}

void PlayingScreen_SpawnCutsceneBlood(PlayingScreen *screen) {
  Vec3 position;
  int *splicer;
  int cutscene_id;
  Effects *effects;
  int *first_splicer;
  int *third_splicer;
  int *second_splicer;

  splicer = (int *)Game_FindEntityByName(GetApp()->game, "box_splicer_bread01");
  cutscene_id = *(short *)&screen->cutscene_id;
  if (cutscene_id != 2) {
    return;
  }
  switch (screen->cutscene_frame) {
  case 145:
    if (splicer == NULL) {
      return;
    }
    effects = GetApp()->game->level->effects;
    first_splicer = splicer;
    VCALL(first_splicer, ENTITY_GET_POSITION)(&position, first_splicer);
    Effects_Add(effects, 8, &position, 3, (OwnerObject *)splicer);
    break;
  case 66:
    if (splicer == NULL) {
      return;
    }
    effects = GetApp()->game->level->effects;
    second_splicer = splicer;
    VCALL(second_splicer, ENTITY_GET_POSITION)(&position, second_splicer);
    Effects_Add(effects, 8, &position, 3, (OwnerObject *)splicer);
    break;
  case 108:
    if (splicer == NULL) {
      return;
    }
    effects = GetApp()->game->level->effects;
    third_splicer = splicer;
    VCALL(third_splicer, ENTITY_GET_POSITION)(&position, third_splicer);
    Effects_Add(effects, 8, &position, 3, (OwnerObject *)splicer);
    break;
  }
}

// Runs a scripted scene frame by frame: moves the camera, plays the actors' cues and hands the level back when it ends.
int PlayingScreen_Update(PlayingScreen *screen, int elapsed_time) {
  int scene_id;
  int effect_position[2];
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
  Engine *engine;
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
  Effects *blood_effects;
  unsigned short hold_value;
  Effects *scene_four_effects;
  unsigned short frame_value;
  BrewHelpers *helpers4;
  int events_start;
  Effects *first_blood;
  Effects *second_blood;
  Effects *third_blood;
  CameraPath *camera_path;
  App *app7;
  int view_height;
  App *app8;
  int view_width;
  BrewHelpers *helpers5;
  int events_little_sister;
  StateMachine *state_machine;
  NewState *new_state;
  int old_state_alive;
  NewState *old_state;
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
  StateMachine *sister_machine;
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
  Engine *active_engine;

  if (screen->is_cutscene_playing == 0) {
    return screen->is_cutscene_playing;
  }
  PlayingScreen_SpawnCutsceneBlood(screen);
  PlayingScreen_PlayCutsceneSounds(screen);
  *(signed char *)&GetApp()->game->level->flag = AT(signed char, screen, 352);
  if (screen->cutscene_id == 3) {
    GetApp()->game->level->unknown_294 = 1;
  }
  if (screen->cutscene_id == 2 || screen->cutscene_id == 6) {
    Game_SetPauseOverride(GetApp()->game);
  }
  if (screen->cutscene_frame >= screen->end_frame && *(unsigned short *)&screen->end_frame - 65280 != 255) {
    if (screen->cutscene_id != 6) {
      app = GetApp();
      VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
    }
    GetApp();
    GetApp()->game->level->flag = 0;
    STRCPY(GetApp()->game->level->message_text, text_lesister);
    *(short *)&scene_id = *(short *)&screen->cutscene_id;
    state_flag = GetApp()->game->level->values->dialog_rumble;
    Game_SetStateFlag(GetApp()->game, state_flag);
    helpers = (BrewHelpers *)GetApp()->game->level->player;
    events_end = GetApp()->game->dispatcher;
    message.x = 61;
    message.y = (int)&scene_id;
    SendEntityEvent(events_end, (Entity *)screen, (Entity *)helpers, 0, message.x, (char *)message.y);
    if (screen->cutscene_id == 2) {
      app2 = GetApp();
      VCALL(app2->game->sound, SOUND_STOP_ALL)(app2->game->sound, 0);
      second_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_2");
      events_trigger_two = GetApp()->game->dispatcher;
      message.x = 38;
      message.y = 0;
      SendEntityEvent(events_trigger_two, (Entity *)screen, second_trigger, 0, message.x, (char *)message.y);
      screen->unknown_74 = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&screen->cutscene_id + 655) = 1;
    }
    if (screen->cutscene_id == 3) {
      eighth_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_8");
      events_trigger_eight = GetApp()->game->dispatcher;
      message.x = 38;
      message.y = 0;
      SendEntityEvent(events_trigger_eight, (Entity *)screen, eighth_trigger, 0, message.x, (char *)message.y);
      helpers2 = (BrewHelpers *)GetApp()->game->level->player;
      events_player_eight = GetApp()->game->dispatcher;
      message.x = 44;
      message.y = 0;
      SendEntityEvent(events_player_eight, (Entity *)screen, (Entity *)helpers2, 0, message.x, (char *)message.y);
      screen->unknown_74 = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&screen->cutscene_id + 655) = 1;
    }
    if (screen->cutscene_id == 1) {
      eighteenth_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_18");
      events_trigger_eighteen = GetApp()->game->dispatcher;
      message.x = 38;
      message.y = 0;
      SendEntityEvent(events_trigger_eighteen, (Entity *)screen, eighteenth_trigger, 0, message.x, (char *)message.y);
      helpers3 = (BrewHelpers *)GetApp()->game->level->player;
      events_player_eighteen = GetApp()->game->dispatcher;
      message.x = 44;
      message.y = 0;
      SendEntityEvent(events_player_eighteen, (Entity *)screen, (Entity *)helpers3, 0, message.x, (char *)message.y);
      screen->unknown_74 = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&screen->cutscene_id + 655) = 1;
    }
    if (screen->cutscene_id == 4) {
      GetApp()->game->level->player->unknown_274 = 0;
      camera = GetApp()->game->level->player->camera;
      app3 = GetApp();
      screen_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
      app4 = GetApp();
      screen_width = VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer);
      message.x = 32768;
      message.y = 0x3200000;
      VCALL(camera, CAMERA_SET_PERSPECTIVE)(camera, screen_width * 0x10000, screen_height * 0x10000, 0x3c0000,
                                            message.x, message.y);
      player_camera = GetApp()->game->level->player->camera;
      player_camera->position.x = -15073280;
      player_camera->position.y = -2927889;
      player_camera->position.z = 0x1e0000;
      app5 = GetApp();
      VCALL(app5->game->level->player->camera, CAMERA_SET_YAW)(app5->game->level->player->camera, 0x550000);
      engine = GetApp()->game->engine;
      engine->camera = GetApp()->game->level->player->camera;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&screen->cutscene_id + 655) = 1;
      screen->unknown_74 = 0;
    }
    if (screen->cutscene_id == 6) {
      twentieth_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_20");
      if (twentieth_trigger != NULL) {
        events_trigger_twenty = GetApp()->game->dispatcher;
        message.x = 38;
        message.y = 0;
        SendEntityEvent(events_trigger_twenty, (Entity *)screen, twentieth_trigger, 0, message.x, (char *)message.y);
      }
      screen->unknown_74 = 0;
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&screen->cutscene_id + 655) = 1;
    }
    if (screen->cutscene_id == 7) {
      Game_ClearPauseOverride(GetApp()->game);
      twelfth_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_12");
      if (twelfth_trigger != NULL) {
        events_trigger_twelve = GetApp()->game->dispatcher;
        message.x = 38;
        message.y = 0;
        SendEntityEvent(events_trigger_twelve, (Entity *)screen, twelfth_trigger, 0, message.x, (char *)message.y);
      }
      screen->unknown_74 = 0;
      babyjane = (Babyjane *)Game_FindEntityByName(GetApp()->game, "box_splicer_babyjane01");
      if (babyjane != NULL) {
        babyjane->unknown_74 = 0;
      }
      bread_one = (BreadOne *)Game_FindEntityByName(GetApp()->game, "box_splicer_bread01");
      if (bread_one != NULL) {
        bread_one->unknown_74 = 0;
      }
      bread_two = (BreadTwo *)Game_FindEntityByName(GetApp()->game, "box_splicer_bread02");
      if (bread_two != NULL) {
        bread_two->unknown_74 = 0;
      }
      *(unsigned char *)((int)GetApp()->game->level + *(short *)&screen->cutscene_id + 655) = 1;
    }
  } else {
    if (screen->cutscene_id == 6) {
      if (*(unsigned short *)&screen->cutscene_frame == 1) {
        sector_eight = (SectorEight *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector08");
        for (i = 0; sector_eight->animated_model->part_count > i; i++) {
          if (STRCMP(String_GetText((String *)((int)sector_eight->animated_model->parts + 123 * i * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_ResumeAnimation(sector_eight->animated_model, 2, i);
          }
        }
        sector_ten = (SectorTen *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector10");
        for (j = 0; sector_ten->animated_model->part_count > j; j++) {
          if (STRCMP(String_GetText((String *)((int)sector_ten->animated_model->parts + 123 * j * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_ResumeAnimation(sector_ten->animated_model, 2, j);
          }
        }
        sector_eleven = (SectorEleven *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector11");
        for (k = 0; sector_eleven->animated_model->part_count > k; k++) {
          if (STRCMP(String_GetText((String *)((int)sector_eleven->animated_model->parts + 123 * k * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_ResumeAnimation(sector_eleven->animated_model, 2, k);
          }
        }
        sector_fourteen = (SectorFourteen *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector14");
        for (m = 0; sector_fourteen->animated_model->part_count > m; m++) {
          if (STRCMP(String_GetText((String *)((int)sector_fourteen->animated_model->parts + 123 * m * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_ResumeAnimation(sector_fourteen->animated_model, 2, m);
          }
        }
      } else if (*(unsigned short *)&screen->cutscene_frame == 50) {
        sector_eight_again = (SectorEightAgain *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector08");
        for (n = 0; sector_eight_again->animated_model->part_count > n; n++) {
          if (STRCMP(String_GetText((String *)((int)sector_eight_again->animated_model->parts + 123 * n * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_PauseAnimation(sector_eight_again->animated_model, 2, n);
            Level_OpenPrompt((LevelView *)sector_eight_again->animated_model, 14, n);
          }
        }
        sector_ten_again = (SectorTenAgain *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector10");
        for (p = 0; sector_ten_again->animated_model->part_count > p; p++) {
          if (STRCMP(String_GetText((String *)((int)sector_ten_again->animated_model->parts + 123 * p * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_PauseAnimation(sector_ten_again->animated_model, 2, p);
            Level_OpenPrompt((LevelView *)sector_ten_again->animated_model, 14, p);
          }
        }
        sector_eleven_again =
            (SectorElevenAgain *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector11");
        for (q = 0; sector_eleven_again->animated_model->part_count > q; q++) {
          if (STRCMP(String_GetText((String *)((int)sector_eleven_again->animated_model->parts + 123 * q * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_PauseAnimation(sector_eleven_again->animated_model, 2, q);
            Level_OpenPrompt((LevelView *)sector_eleven_again->animated_model, 14, q);
          }
        }
        sector_fourteen_again =
            (SectorFourteenAgain *)Game_FindSectorByName(GetApp()->game, "04_smugglers_hideout_sector14");
        for (material_index = 0; sector_fourteen_again->animated_model->part_count > material_index; material_index++) {
          if (STRCMP(String_GetText((String *)((int)sector_fourteen_again->animated_model->parts +
                                               123 * material_index * 4 + 128)),
                     "04_cutscene") == 0) {
            AnimatedModel_PauseAnimation(sector_fourteen_again->animated_model, 2, material_index);
            Level_OpenPrompt((LevelView *)sector_fourteen_again->animated_model, 1, material_index);
          }
        }
      }
    }
    if (screen->cutscene_id == 7) {
      babyjane_again = (BabyjaneAgain *)Game_FindEntityByName(GetApp()->game, "box_splicer_babyjane01");
      if (babyjane_again != NULL) {
        babyjane_again->unknown_74 = 0;
      }
    }
    if (screen->cutscene_id == 3) {
      if (*(unsigned short *)&screen->cutscene_frame == 2) {
        door = Game_FindEntityByName(GetApp()->game, "Prop_door_thin_5");
        app6 = GetApp();
        events_door = app6->game->dispatcher;
        message.x = 25;
        message.y = 0;
        SendEntityEvent(events_door, (Entity *)screen, door, 0, message.x, (char *)message.y);
      } else if (*(unsigned short *)&screen->cutscene_frame - 256 == 119) {
        door = Game_FindEntityByName(GetApp()->game, "Prop_door_thin_5");
        app6 = GetApp();
        events_door = app6->game->dispatcher;
        message.x = 25;
        message.y = 0;
        SendEntityEvent(events_door, (Entity *)screen, door, 0, message.x, (char *)message.y);
      }
      if (screen->cutscene_frame >= 221 && screen->cutscene_frame < 231) {
        *effect_position = -9596567;
        effect_position[1] = 0x1e93f7;
        scene_id = -3112960;
        blood_effects = GetApp()->game->level->effects;
        message.x = 0;
        Effects_Add(blood_effects, 2, (Vec3 *)effect_position, 3, (OwnerObject *)message.x);
      }
    }
    if (screen->cutscene_id == 4) {
      if (screen->is_holding != 0) {
        hold_value = screen->hold_timer;
        screen->hold_timer = hold_value + 1;
      }
      if (screen->cutscene_frame >= 63 && screen->cutscene_frame <= 80) {
        *effect_position = -20187840;
        effect_position[1] = -2294284;
        scene_id = 0x2ed168;
        scene_four_effects = GetApp()->game->level->effects;
        message.x = 0;
        Effects_Add(scene_four_effects, 2, (Vec3 *)effect_position, 3, (OwnerObject *)message.x);
      }
    }
    if (screen->is_holding == 0) {
      frame_value = screen->cutscene_frame;
      screen->cutscene_frame = frame_value + 1;
    }
    if (screen->cutscene_id == 1) {
      if (*(unsigned short *)&screen->cutscene_frame == 1) {
        helpers4 = (BrewHelpers *)GetApp()->game->level->player;
        events_start = GetApp()->game->dispatcher;
        message.x = 43;
        message.y = 0;
        SendEntityEvent(events_start, (Entity *)screen, (Entity *)helpers4, 0, message.x, (char *)message.y);
      }
      if (screen->cutscene_frame >= 24 && screen->cutscene_frame <= 47) {
        scene_id = 0x2e1be76;
        effect_position[1] = -3560505;
        *effect_position = -9915825;
        first_blood = GetApp()->game->level->effects;
        message.x = 0;
        Effects_Add(first_blood, 2, (Vec3 *)effect_position, 3, (OwnerObject *)message.x);
      }
      if (screen->cutscene_frame >= 71 && screen->cutscene_frame <= 81) {
        scene_id = 0x2e1be76;
        effect_position[1] = -3560505;
        *effect_position = -9915825;
        second_blood = GetApp()->game->level->effects;
        message.x = 0;
        Effects_Add(second_blood, 2, (Vec3 *)effect_position, 3, (OwnerObject *)message.x);
      }
      if (screen->cutscene_frame >= 127 && screen->cutscene_frame <= 140) {
        scene_id = 0x2e1be76;
        effect_position[1] = -3560505;
        *effect_position = -9915825;
        third_blood = GetApp()->game->level->effects;
        message.x = 0;
        Effects_Add(third_blood, 2, (Vec3 *)effect_position, 3, (OwnerObject *)message.x);
      }
    }
    if (screen->cutscene_id == 4) {
      screen->end_frame = 195;
      if (*(unsigned short *)&screen->cutscene_frame == 1) {
        camera_path = screen->camera_path;
        app7 = GetApp();
        view_height = VCALL(app7->game->renderer, RENDERER_GET_HEIGHT)(app7->game->renderer);
        app8 = GetApp();
        view_width = VCALL(app8->game->renderer, RENDERER_GET_WIDTH)(app8->game->renderer);
        message.x = 32768;
        message.y = 0x3e80000;
        VCALL(camera_path, CAMERA_SET_PERSPECTIVE)(camera_path, view_width * 0x10000, view_height * 0x10000, 0x460000,
                                                   message.x, message.y);
        helpers5 = (BrewHelpers *)GetApp()->game->level->player;
        events_little_sister = GetApp()->game->dispatcher;
        message.x = 43;
        message.y = 0;
        SendEntityEvent(events_little_sister, (Entity *)screen, (Entity *)helpers5, 0, message.x, (char *)message.y);
      }
      if (*(unsigned short *)&screen->cutscene_frame == 128) {
        state_machine = (StateMachine *)GetApp()->game->level->player->hands;
        new_state = (NewState *)*state_machine->states;
        if (new_state != NULL) {
          old_state_alive = (int)state_machine->owner;
          if (old_state_alive != 0) {
            old_state = (NewState *)state_machine->current_state;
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
      if (*(unsigned short *)&screen->cutscene_frame == 122) {
        screen->is_holding = 1;
        AnimatedModel_PauseAnimation(Game_FindEntityByName(GetApp()->game, "box_LittleSister")->model, 1, 0);
        AnimatedModel_PauseAnimation(screen->actors[2]->scene_model, 1, 0);
      }
      current_path = screen->camera_path;
      app9 = GetApp();
      frame_height = VCALL(app9->game->renderer, RENDERER_GET_HEIGHT)(app9->game->renderer);
      app10 = GetApp();
      frame_width = VCALL(app10->game->renderer, RENDERER_GET_WIDTH)(app10->game->renderer);
      message.x = 32768;
      message.y = 0x3e80000;
      VCALL(current_path, CAMERA_SET_PERSPECTIVE)(current_path, frame_width * 0x10000, frame_height * 0x10000, 0x500000,
                                                  message.x, message.y);
    }
    if (*(unsigned short *)((int)screen->cues + 13 * screen->next_cue * 16 + 156) ==
            *(unsigned short *)&screen->cutscene_frame &&
        screen->cue_count > screen->next_cue) {
      if (screen->cutscene_id == 2 && *(unsigned short *)&screen->cutscene_frame == 1) {
        helpers6 = (BrewHelpers *)GetApp()->game->level->player;
        events_scene_two = GetApp()->game->dispatcher;
        message.x = 39;
        message.y = 0;
        SendEntityEvent(events_scene_two, (Entity *)screen, (Entity *)helpers6, 0, message.x, (char *)message.y);
      }
      if (screen->cutscene_id == 4) {
        cue_frame = screen->cutscene_frame;
        if (cue_frame == 1) {
          helpers7 = (BrewHelpers *)GetApp()->game->level->player;
          events_scene_four = GetApp()->game->dispatcher;
          message.x = 62;
          message.y = 0;
          SendEntityEvent(events_scene_four, (Entity *)screen, (Entity *)helpers7, 0, message.x, (char *)message.y);
        }
      }
      cue_slot = 0;
      for (;;) {
        cue = (Entries2 *)((int)screen->cues + 13 * screen->next_cue * 16);
        if (cue->address <= cue_slot) {
          break;
        }
        cue_actor_index = *(int *)((int)cue + cue_slot * 4 + 32);
        actors = screen->actors;
        cue_actor = actors[cue_actor_index];
        cue_slot = (short)(cue_slot + 1);
        cue_actor->is_active = 1;
      }
      actor_slot = 0;
      for (;;) {
        cue_index = screen->next_cue;
        cue_offset = 13 * cue_index;
        if (*(int *)((int)screen->cues + cue_offset * 16) <= actor_slot) {
          break;
        }
        actor = screen->actors[*(int *)((int)screen->cues + cue_offset * 16 + actor_slot * 4 + 8)];
        actor_type = actor->type;
        if (actor_type == 14) {
          actor->distance_to_target_2 = *(short *)&screen->cutscene_id;
          ThuggishSplicer_SetState((BigDaddy *)actor, 0);
          actor->unknown_39c = 1;
        } else if (actor_type == 10) {
          actor->should_return = *(short *)&screen->cutscene_id;
          Steinman_SetState(actor, 12);
          actor->target_2 = 1;
        } else if (actor_type == 8) {
          *(signed char *)&actor->unknown_234 = AT(signed char, screen, 352);
          sister_machine = actor->state_machine_2;
          sister_state = sister_machine->states[13];
          if (sister_state != NULL) {
            sister_owner = sister_machine->owner;
            if (sister_owner != NULL) {
              sister_old_state = sister_machine->current_state;
              sister_machine->previous_state = sister_old_state;
              if (sister_old_state != NULL) {
                sister_exit_function = sister_old_state->exit;
                if (sister_exit_function != 0) {
                  sister_exit_owner = sister_machine->owner;
                  ((Function)sister_exit_function)(sister_exit_owner);
                }
              }
              sister_machine->current_state = sister_state;
              if (sister_state->name != NULL) {
                sister_enter_owner = sister_machine->owner;
                sister_state->name(sister_enter_owner);
              }
            }
          }
          actor->player = 1;
          actor->is_active_2 = 1;
        } else if (actor_type == 2) {
          actor->extra_model = *(short *)&screen->cutscene_id;
          BigDaddy_SetState((BigDaddy *)actor, 0);
          actor->unknown_328 = 1;
          actor->is_active_2 = 1;
        } else if (actor_type == 18) {
          if (AnimatedModel_PlayAnimationSlot(actor->scene_model, 0, 0) != NULL) {
            actor->is_playing = (Steinman *)1;
          }
        } else if (actor_type == 25) {
          AnimatedModel_ResumeAnimation(actor->state_machine_3, 1, 0);
        }
        actor_slot = (short)(actor_slot + 1);
      }
      cue_extra = *(short *)((int)screen->cues + cue_offset * 16 + 158);
      for (unused_index = 0; cue_extra > unused_index; unused_index = (short)(unused_index + 1)) {
      }
      screen->next_cue = cue_index + 1;
    }
    if (screen->is_waiting_for_camera == 1) {
      if (screen->camera_path->unknown_dc->unknown_1c == 0) {
        if (screen->is_holding == 0) {
          path_methods = screen->camera_path->path_methods;
          update_offset = path_methods->update_offset;
          ((Function)(update_offset + (int)path_methods))(screen->camera_path, elapsed_time);
        }
      } else {
        GetApp()->game->level->player->unknown_274 = 0;
        SceneNode_GetPosition(&message, screen->camera_path);
        camera_z = message.z;
        SceneNode_GetPosition(&axis_y, screen->camera_path);
        camera_y = axis_y.y;
        SceneNode_GetPosition((Vec3 *)effect_position, screen->camera_path);
        camera_x = *effect_position;
        Camera_SetUp(GetApp()->game->level->player->camera, camera_x, camera_y, camera_z);
        Camera_GetForwardVector(&message, screen->camera_path);
        target_z = message.z;
        Camera_GetForwardVector(&axis_y, screen->camera_path);
        target_y = axis_y.y;
        Camera_GetForwardVector((Vec3 *)effect_position, screen->camera_path);
        target_x = *effect_position;
        Camera_SetForward(GetApp()->game->level->player->camera, target_x, target_y, target_z);
        active_engine = GetApp()->game->engine;
        active_engine->camera = GetApp()->game->level->player->camera;
        screen->end_frame = screen->cutscene_frame;
        screen->is_waiting_for_camera = 0;
      }
    }
  }
  return 1;
}

// Plays the scripted scenes: shows the subtitle lines on time and queues tips.
void PlayingScreen_UpdateCutscene(PlayingScreen *screen) {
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

  helpers = GET_HELPER();
  if (screen->is_cutscene_playing == 0) {
    helpers->GetAppInstance()->game->level->unknown_15c = 0;
  } else {
    helpers->GetAppInstance()->game->level->unknown_15c = 1;
    app = GetApp();
    VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_2);
    switch (*(short *)&screen->cutscene_id) {
    case 4:
      if (*(unsigned short *)&screen->hold_timer > 855) {
        screen->hold_timer = 0;
        little_sister_box = (LittleSisterBox *)Game_FindEntityByName(GetApp()->game, "box_LittleSister");
        AnimatedModel_ResumeAnimation(little_sister_box->animated_model, 1, 0);
        Game_FindEntityByName(GetApp()->game, "box_tenenbaum");
        AnimatedModel_ResumeAnimation(little_sister_box->animated_model, 1, 0);
        screen->is_holding = 0;
        VCALL(screen->camera_path, CAMERA_SET_VIEW)(screen->camera_path, 0);
      }
      if (*(unsigned short *)&screen->hold_timer == 0 || *(unsigned short *)&screen->hold_timer != 1) {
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
      frame = screen->cutscene_frame;
      if (frame > 10 && frame < 36) {
        text_y = 275;
        app16 = GetApp();
        third_height = VCALL(app16->game->engine->renderer, RENDERER_GET_HEIGHT)(app16->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (third_height - 46) << 16, 1);
        app17 = GetApp();
        third_width = VCALL(app17->game->engine->renderer, RENDERER_GET_WIDTH)(app17->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, third_width * 0x10000, 0x230000, 0x10000);
        app18 = GetApp();
        VCALL(app18->game->level->hud->dialogue_panel, QUAD_RENDER)(app18->game->level->hud->dialogue_panel);
        TextDrawer_DrawText(GetApp()->game->text, " Steinman: What can I do with this one, ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = " Aphrodite\? ";
        text_x = 5;
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      } else if (frame >= 50 && frame < 65) {
        text_y = 260;
        app19 = GetApp();
        fourth_height = VCALL(app19->game->engine->renderer, RENDERER_GET_HEIGHT)(app19->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (fourth_height - 46) << 16, 1);
        app20 = GetApp();
        fourth_width = VCALL(app20->game->engine->renderer, RENDERER_GET_WIDTH)(app20->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, fourth_width * 0x10000, 0x230000, 0x10000);
        app21 = GetApp();
        VCALL(app21->game->level->hud->dialogue_panel, QUAD_RENDER)(app21->game->level->hud->dialogue_panel);
        text = GetApp()->game->text;
        line = " Steinman: SHE WON'T STAY STILL! ";
        text_x = 5;
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      } else if (frame >= 66 && frame < 95) {
        text_y = 275;
        app22 = GetApp();
        fifth_height = VCALL(app22->game->engine->renderer, RENDERER_GET_HEIGHT)(app22->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (fifth_height - 46) << 16, 1);
        app23 = GetApp();
        fifth_width = VCALL(app23->game->engine->renderer, RENDERER_GET_WIDTH)(app23->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, fifth_width * 0x10000, 0x230000, 0x10000);
        app24 = GetApp();
        VCALL(app24->game->level->hud->dialogue_panel, QUAD_RENDER)(app24->game->level->hud->dialogue_panel);
        TextDrawer_DrawText(GetApp()->game->text, " Steinman: I want to make them beautiful, ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = " but they always turn out wrong! That one; ";
        text_x = 5;
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      } else if (frame >= 96 && frame < 120) {
        text_y = 275;
        app25 = GetApp();
        sixth_height = VCALL(app25->game->engine->renderer, RENDERER_GET_HEIGHT)(app25->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (sixth_height - 46) << 16, 1);
        app26 = GetApp();
        sixth_width = VCALL(app26->game->engine->renderer, RENDERER_GET_WIDTH)(app26->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, sixth_width * 0x10000, 0x230000, 0x10000);
        app27 = GetApp();
        VCALL(app27->game->level->hud->dialogue_panel, QUAD_RENDER)(app27->game->level->hud->dialogue_panel);
        TextDrawer_DrawText(GetApp()->game->text, " too fat, this one; too tall or this one; ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = " too symmetrical, and now- ";
        text_x = 5;
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      } else if (frame >= 121 && frame < 150) {
        text_y = 275;
        app28 = GetApp();
        seventh_height = VCALL(app28->game->engine->renderer, RENDERER_GET_HEIGHT)(app28->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (seventh_height - 46) << 16, 1);
        app29 = GetApp();
        seventh_width = VCALL(app29->game->engine->renderer, RENDERER_GET_WIDTH)(app29->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, seventh_width * 0x10000, 0x230000, 0x10000);
        app30 = GetApp();
        VCALL(app30->game->level->hud->dialogue_panel, QUAD_RENDER)(app30->game->level->hud->dialogue_panel);
        TextDrawer_DrawText(GetApp()->game->text, "Steinman: What's this, goddess\? An intruder! ", 5, 260, 10, 1);
        text = GetApp()->game->text;
        line = "And he is ugly! UGLY! UGLY! UGLY!!! ";
        text_x = 5;
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      }
      break;
    case 2:
      if (screen->cutscene_frame <= 15) {
        break;
      }
      if (screen->cutscene_frame < 50) {
        text_y = 275;
        app10 = GetApp();
        screen_height = VCALL(app10->game->engine->renderer, RENDERER_GET_HEIGHT)(app10->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (screen_height - 46) << 16, 1);
        app11 = GetApp();
        screen_width = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, screen_width * 0x10000, 0x230000, 0x10000);
        app12 = GetApp();
        VCALL(app12->game->level->hud->dialogue_panel, QUAD_RENDER)(app12->game->level->hud->dialogue_panel);
        TextDrawer_DrawText(GetApp()->game->text, "Johnny:  Just let me go... you can keep", 10, 260, 10, 1);
        text_x = 10;
        text = GetApp()->game->text;
        line = "my gun. You can - ";
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      } else if (screen->cutscene_frame < 90) {
        app13 = GetApp();
        second_height = VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer);
        Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (second_height - 46) << 16, 1);
        app14 = GetApp();
        second_width = VCALL(app14->game->engine->renderer, RENDERER_GET_WIDTH)(app14->game->engine->renderer);
        Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, second_width * 0x10000, 0x230000, 0x10000);
        app15 = GetApp();
        text_y = 275;
        VCALL(app15->game->level->hud->dialogue_panel, QUAD_RENDER)(app15->game->level->hud->dialogue_panel);
        TextDrawer_DrawText(GetApp()->game->text, "Johnny: Please, lady... I didn't mean no ", 10, 260, 10, 1);
        text_x = 10;
        text = GetApp()->game->text;
        line = "trespass. Just don't hurt me...";
        TextDrawer_DrawText(text, line, text_x, text_y, 10, 1);
      }
      break;
    }
    app31 = GetApp();
    final_height = VCALL(app31->game->engine->renderer, RENDERER_GET_HEIGHT)(app31->game->engine->renderer);
    Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0x50000, (final_height - 40) << 16, 0);
  }
}

Quad *PlayingScreen_Destroy(PlayingScreen *screen, int free_memory) {
  int index;
  Quad *result;
  Steinman *actor;
  CollisionMap *map;
  Sector *sector;
  unsigned int entity_total;
  unsigned int slot;
  Entity **entities;

  screen->methods = (int)PlayingScreen_methods;
  index = 0;
  while (screen->actor_count > index) {
    actor = screen->actors[index];
    map = (CollisionMap *)GetApp()->game->level->collision->tree;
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
  if (screen->actors != NULL) {
    operator_delete_array((int)screen->actors);
    screen->actors = NULL;
  }
  if (screen->cues != NULL) {
    Array_Delete((int)screen->cues, 208, (int)CutsceneCue_Destroy, 0);
    screen->cues = NULL;
  }
  if (screen->camera_path != NULL) {
    VCALL(screen->camera_path, CAMERA_DESTROY)(screen->camera_path, 1);
    screen->camera_path = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)screen, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)screen);
  }
  return result;
}

int *Menu_DestroyParts(Screens *menu, int should_free) {
  int *last_part;
  int *part;

  if (menu->unknown_10 != NULL) {
    VCALL(menu->unknown_10, OBJECT_DESTROY)(menu->unknown_10, 1);
    menu->unknown_10 = NULL;
  }
  if (menu->unknown_14 != NULL) {
    VCALL(menu->unknown_14, OBJECT_DESTROY)(menu->unknown_14, 1);
    menu->unknown_14 = NULL;
  }
  if (menu->unknown_20 != NULL) {
    VCALL(menu->unknown_20, OBJECT_DESTROY)(menu->unknown_20, 1);
    menu->unknown_20 = NULL;
  }
  if (menu->unknown_8 != NULL) {
    VCALL(menu->unknown_8, OBJECT_DESTROY)(menu->unknown_8, 1);
    menu->unknown_8 = NULL;
  }
  if (menu->unknown_24 != NULL) {
    VCALL(menu->unknown_24, OBJECT_DESTROY)(menu->unknown_24, 1);
    menu->unknown_24 = NULL;
  }
  if (menu->unknown_30 != 0) {
    operator_delete(menu->unknown_30);
    menu->unknown_30 = 0;
  }
  last_part = menu->last_part;
  if (last_part != NULL) {
    part = last_part;
    last_part = (int *)VCALL(part, OBJECT_DESTROY)(part, 1);
    menu->last_part = NULL;
  }
  if (should_free != 0) {
    return (int *)operator_delete((int)menu);
  }
  return last_part;
}

int *Menu_DestroyTwoParts(Text *menu, int should_free) {
  int *last_part;
  int *part;

  if (menu->unknown_4088 != NULL) {
    VCALL(menu->unknown_4088, OBJECT_DESTROY)(menu->unknown_4088, 1);
    menu->unknown_4088 = NULL;
  }
  last_part = menu->last_part;
  if (last_part != NULL) {
    part = last_part;
    last_part = (int *)VCALL(part, OBJECT_DESTROY)(part, 1);
    menu->last_part = NULL;
  }
  if (should_free != 0) {
    return (int *)operator_delete((int)menu);
  }
  return last_part;
}

int View_SetValueAndRefresh(View *view, int value) {
  View *self;

  VCALL(view->unknown_dc, 24)(view->unknown_dc, value);
  self = view;
  return VCALL(self, 52)(self);
}
