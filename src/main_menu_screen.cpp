// The main menu.

#include "bioshock.h"

MainMenuScreen::MainMenuScreen() {
  Initialise();
  unknown_c = 0;
  unknown_e = 0;
}

void MainMenuScreen::ContinueGame() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int file_name;
    int header[25];
  } together;
  auto &file_name = together.file_name;
  auto &header = together.header;
#else
  int header[25];
  int file_name;
#endif
  App *app;
  FileManager *files;
  int file;
  int old_text;
  App *app2;
  App *app3;
  FileManager *save_files;
  short level_number;
  App *app4;
  Level *level;

  if (GetApp()->game->state != 2) {
    app = GetApp();
    app->game->input->ClearAllKeys();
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
  if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
    if (GetApp()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
        GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
        GetApp()->game->level->state != 29) {
      GetApp()->game->level->is_first_choice = 1;
      level = GetApp()->game->level;
      GetApp();
      level->ChangeState(26, 10);
      GetApp()->game->screens->ChangeScreen(8);
      GetApp()->game->SetState(2);
    }
  } else {
    GetApp()->game->screens->ChangeScreen(8);
  }
}

void MainMenuScreen::Initialise() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int name_parts[3];
    int file_name;
    char header[12];
  } together;
  auto &name_parts = together.name_parts;
  auto &file_name = together.file_name;
  auto &header = together.header;
#else
  char header[12];
  int file_name;
  int name_parts[3];
#endif
  FileManager *files;
  int file;
  int old_text;
  App *app;
  App *app2;
  App *app3;
  FileManager *read_files;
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
  GameEngine *engine;
  Sprite *background;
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
      has_save = 1;
    } else {
      has_save = 0;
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
      can_continue = 1;
    } else {
      can_continue = 0;
    }
    app5 = GetApp();
    VCALL(app5->game->engine->files, FILE_CLOSE)(app5->game->engine->files, read_file);
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (can_continue != 0) {
    app6 = helpers->GetAppInstance();
    if (app6->game->input->GetLastKey() - 57344 != 53) {
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (has_save != 0) {
        switch (helpers2->GetAppInstance()->game->screens->current_screen - 5) {
        default:
          selected_item = 0;
          break;
        case 11:
          unknown_9 = 2;
          selected_item = 2;
          break;
        case 5:
        choose_fourth:;
          continue_choice = 4;
          selected_item = continue_choice;
          break;
        case 0:
          continue_choice = 6;
          selected_item = continue_choice;
          break;
        case 6:
          selected_item = 3;
          break;
        case 7:
          selected_item = 5;
          break;
        case 3:
        case 10:
          selected_item = 1;
          break;
        case 1:
        case 2:
        case 4:
        case 8:
        case 9:
          selected_item = 0;
          break;
        }
      } else {
        switch (helpers2->GetAppInstance()->game->screens->current_screen - 5) {
        case 7:
          goto choose_fourth;
        default:
          selected_item = 0;
          break;
        case 6:
          selected_item = 2;
          break;
        case 5:
          selected_item = 3;
          break;
        case 0:
          selected_item = 5;
          break;
        case 3:
        case 10:
          selected_item = 1;
          break;
        case 1:
        case 2:
        case 4:
        case 8:
        case 9:
          selected_item = 0;
          break;
        }
      }
    } else {
      selected_item = 0;
    }
    app7 = GetApp();
    VCALL(app7->game->engine->files, FILE_CLOSE)(app7->game->engine->files, read_file);
  } else {
    app8 = helpers->GetAppInstance();
    if (app8->game->input->GetLastKey() - 57344 != 53) {
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (has_save != 0) {
        switch (helpers3->GetAppInstance()->game->screens->current_screen - 5) {
        default:
          selected_item = 1;
          break;
        case 11:
          unknown_9 = 2;
          selected_item = 2;
          break;
        case 5:
        choose_fourth_new:;
          new_choice = 4;
          selected_item = new_choice;
          break;
        case 0:
          new_choice = 6;
          selected_item = new_choice;
          break;
        case 6:
          selected_item = 3;
          break;
        case 7:
          selected_item = 5;
          break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 8:
        case 9:
        case 10:
          selected_item = 1;
          break;
        }
      } else {
        switch (helpers3->GetAppInstance()->game->screens->current_screen - 5) {
        case 7:
          goto choose_fourth_new;
        default:
          selected_item = 1;
          break;
        case 6:
          selected_item = 2;
          break;
        case 5:
          selected_item = 3;
          break;
        case 0:
          selected_item = 5;
          break;
        case 1:
        case 2:
        case 3:
        case 4:
          selected_item = 1;
          break;
        }
      }
    } else {
      selected_item = 1;
    }
  }
  GetApp()->game->screens->radio_sprite->is_blended = 1;
  GetApp()->game->screens->radio_sprite->blend_mode = 1;
  engine = GetApp()->game->engine;
  background = new Sprite(engine);
  this->background = background;
  file_name = 0;
  name_parts[1] = (int)"hack_vm_hp_loot.png";
  name_parts[2] = 0;
  *name_parts = (int)"hack_vm_hp_loot.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  VCALL(background, QUAD_LOAD_TEXTURE)(background, &file_name, 0);
  old_sprite_name = file_name;
  FREE(old_sprite_name);
  this->background->is_blended = 1;
  this->background->blend_mode = 1;
}

int MainMenuScreen::Render() {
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
  App *(*get_app)(...);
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
  App *(*new_get_app)(...);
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
  GetApp()->game->screens->pause_background->SpriteRender(0);
  background->is_blended = 1;
  background->blend_mode = 1;
  background->SetSize(0, 0, 0x5c0000, 0x170000);
  background->SetTextureRect(0x10000, 0xb10000, 0x5d0000, 0xc80000);
  helpers = (BrewHelpers *)GET_HELPER();
  if (can_continue != 0) {
    app = helpers->GetAppInstance();
    cursor_y =
        (char *)((app->game->engine->renderer->GetHeight() >> 1) + *(unsigned short *)&selected_item * 20 - 46 << 16);
    app2 = GetApp();
    screen_width = app2->game->engine->renderer->GetWidth();
  } else {
    app3 = helpers->GetAppInstance();
    cursor_y =
        (char *)((app3->game->engine->renderer->GetHeight() >> 1) + *(unsigned short *)&selected_item * 20 - 52 << 16);
    app4 = GetApp();
    screen_width = app4->game->engine->renderer->GetWidth();
  }
  Sprite_SetPosition(background, ((int)(screen_width + (screen_width >> 31)) >> 1) - 46 << 16, (int)cursor_y);
  background->is_blended = 1;
  background->blend_mode = 1;
  background->SpriteRender(0);
  GetApp()->game->screens->radio_sprite->SetSize(0, 0, 0x9c0000, 0x370000);
  GetApp()->game->screens->radio_sprite->SetTextureRect(0x620000, 0x690000, 0xfe0000, 0xa00000);
  app5 = GetApp();
  logo_screen_height = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  logo_screen_width = app6->game->engine->renderer->GetWidth();
  Sprite_SetPosition(GetApp()->game->screens->radio_sprite, (logo_screen_width >> 1) - 78 << 16,
                     (logo_screen_height >> 1) - 110 << 16);
  GetApp()->game->screens->radio_sprite->SpriteRender(0);
  if (can_continue != 0) {
    get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (has_save != 0) {
      app7 = get_app();
      continue_height = app7->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("CONTINUE", 0, (continue_height >> 1) - 40, 13, 1);
      app8 = GetApp();
      new_game_height = app8->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("NEW GAME", 0, (new_game_height >> 1) - 20, 13, 1);
      app9 = GetApp();
      load_height = app9->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("LOAD", 0, load_height >> 1, 13, 1);
      app10 = GetApp();
      options_y = (app10->game->engine->renderer->GetHeight() >> 1) + 20;
      GetApp()->game->text->DrawText("OPTIONS", 0, options_y, 13, 1);
      app11 = GetApp();
      about_y = (app11->game->engine->renderer->GetHeight() >> 1) + 40;
      GetApp()->game->text->DrawText("ABOUT", 0, about_y, 13, 1);
      app12 = GetApp();
      credits_y = (app12->game->engine->renderer->GetHeight() >> 1) + 60;
      GetApp()->game->text->DrawText("CREDITS", 0, credits_y, 13, 1);
      app13 = GetApp();
      exit_y = (app13->game->engine->renderer->GetHeight() >> 1) + 80;
      app14 = GetApp();
    } else {
      app15 = get_app();
      unsaved_continue_height = app15->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("CONTINUE", 0, (unsaved_continue_height >> 1) - 40, 13, 1);
      app16 = GetApp();
      unsaved_new_game_height = app16->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("NEW GAME", 0, (unsaved_new_game_height >> 1) - 20, 13, 1);
      app17 = GetApp();
      unsaved_options_height = app17->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("OPTIONS", 0, unsaved_options_height >> 1, 13, 1);
      app18 = GetApp();
      unsaved_about_y = (app18->game->engine->renderer->GetHeight() >> 1) + 20;
      GetApp()->game->text->DrawText("ABOUT", 0, unsaved_about_y, 13, 1);
      app19 = GetApp();
      unsaved_credits_y = (app19->game->engine->renderer->GetHeight() >> 1) + 40;
      GetApp()->game->text->DrawText("CREDITS", 0, unsaved_credits_y, 13, 1);
      app20 = GetApp();
      exit_y = (app20->game->engine->renderer->GetHeight() >> 1) + 60;
      app14 = GetApp();
    }
  } else {
    new_get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (has_save != 0) {
      app21 = new_get_app();
      fresh_new_game_height = app21->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("NEW GAME", 0, (fresh_new_game_height >> 1) - 25, 13, 1);
      app22 = GetApp();
      fresh_load_height = app22->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("LOAD", 0, (fresh_load_height >> 1) - 5, 13, 1);
      app23 = GetApp();
      fresh_options_y = (app23->game->engine->renderer->GetHeight() >> 1) + 15;
      GetApp()->game->text->DrawText("OPTIONS", 0, fresh_options_y, 13, 1);
      app24 = GetApp();
      fresh_about_y = (app24->game->engine->renderer->GetHeight() >> 1) + 35;
      GetApp()->game->text->DrawText("ABOUT", 0, fresh_about_y, 13, 1);
      app25 = GetApp();
      fresh_credits_y = (app25->game->engine->renderer->GetHeight() >> 1) + 55;
      GetApp()->game->text->DrawText("CREDITS", 0, fresh_credits_y, 13, 1);
      app26 = GetApp();
      exit_y = (app26->game->engine->renderer->GetHeight() >> 1) + 75;
      app14 = GetApp();
    } else {
      app27 = new_get_app();
      first_new_game_height = app27->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("NEW GAME", 0, (first_new_game_height >> 1) - 25, 13, 1);
      app28 = GetApp();
      first_options_height = app28->game->engine->renderer->GetHeight();
      GetApp()->game->text->DrawText("OPTIONS", 0, (first_options_height >> 1) - 5, 13, 1);
      app29 = GetApp();
      first_about_y = (app29->game->engine->renderer->GetHeight() >> 1) + 15;
      GetApp()->game->text->DrawText("ABOUT", 0, first_about_y, 13, 1);
      app30 = GetApp();
      first_credits_y = (app30->game->engine->renderer->GetHeight() >> 1) + 35;
      GetApp()->game->text->DrawText("CREDITS", 0, first_credits_y, 13, 1);
      app31 = GetApp();
      exit_y = (app31->game->engine->renderer->GetHeight() >> 1) + 55;
      app14 = GetApp();
    }
  }
  app14->game->text->DrawText("EXIT", 0, exit_y, 13, 1);
  return 1;
}

int MainMenuScreen::Update(int) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int header[24];
    int file_name;
  } together;
  auto &header = together.header;
  auto &file_name = together.file_name;
#else
  int file_name;
  int header[24];
#endif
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
  FileManager *save_files;
  short level_number;
  App *app12;
  BrewHelpers *helpers2;
  Level *loaded_level;
  App *app13;
  App *app14;
  BrewHelpers *helpers3;
  BrewHelpers *helpers4;
  App *app15;
  Level *new_level;
  App *app16;
  BrewHelpers *helpers5;
  App *app17;
  Level *other_level;
  BrewHelpers *helpers6;
  BrewHelpers *helpers7;
  App *app18;
  Level *fresh_level;
  BrewHelpers *helpers8;
  App *app19;
  Level *fresh_other_level;
  App *app20;
  int screen;
  App *app21;
  BrewHelpers *helpers9;
  App *app22;

  if (GetApp()->game->sound != NULL) {
    app = GetApp();
    app->game->sound->Play(81);
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (can_continue != 0) {
      next_item = selected_item;
      if (has_save != 0) {
        if (next_item == 6) {
          selected_item = 0;
        } else {
          selected_item = *(unsigned short *)&selected_item + 1;
        }
      } else if (next_item == 5) {
        selected_item = 0;
      } else {
        selected_item = *(unsigned short *)&selected_item + 1;
      }
    } else {
      next_fresh_item = selected_item;
      if (has_save != 0) {
        if (next_fresh_item != 6) {
          selected_item = *(unsigned short *)&selected_item + 1;
        } else {
          selected_item = 1;
        }
      } else if (next_fresh_item != 5) {
        selected_item = *(unsigned short *)&selected_item + 1;
      } else {
        selected_item = 1;
      }
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_UP) != 0) {
    if (can_continue != 0) {
      previous_item = selected_item;
      if (has_save != 0) {
        if (previous_item == 0) {
          selected_item = 6;
        } else {
          selected_item = *(unsigned short *)&selected_item - 1;
        }
      } else if (previous_item != 0) {
        selected_item = *(unsigned short *)&selected_item - 1;
      } else {
        selected_item = 5;
      }
    } else {
      previous_fresh_item = selected_item;
      if (has_save != 0) {
        if (previous_fresh_item == 1) {
          selected_item = 6;
        } else {
          selected_item = *(unsigned short *)&selected_item - 1;
        }
      } else if (previous_fresh_item != 1) {
        selected_item = *(unsigned short *)&selected_item - 1;
      } else {
        selected_item = 5;
      }
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
    if (GetApp()->game->sound != NULL) {
      app5 = GetApp();
      app5->game->sound->Play(80);
    }
    item = selected_item;
    if (has_save != 0) {
      switch (item) {
      default:
        break;
      case 0:
        ContinueGame();
        app14 = GetApp();
      start_loading:;
        screens = app14->game->screens;
        screen = 8;
        screens->ChangeScreen(screen);
        break;
      case 1:
        GetApp()->game->unknown_230 = 0;
        helpers3 = (BrewHelpers *)GET_HELPER();
        if (can_continue != 0) {
          helpers3->GetAppInstance()->game->level_number = 0;
          helpers4 = (BrewHelpers *)GET_HELPER();
          if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
            if (helpers4->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app15 = GetApp();
                app15->game->input->ClearAllKeys();
              }
              GetApp()->game->level->is_first_choice = 1;
              new_level = GetApp()->game->level;
              GetApp();
              new_level->ChangeState(26, 10);
              GetApp()->game->screens->ChangeScreen(8);
              app13 = GetApp();
              app13->game->SetState(2);
            }
          } else {
            app16 = helpers4->GetAppInstance();
          go_to_download:;
            screens = app16->game->screens;
            screen = 15;
            screens->ChangeScreen(screen);
          }
        } else {
          helpers3->GetAppInstance()->game->level_number = 0;
          helpers5 = (BrewHelpers *)GET_HELPER();
          if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
            if (helpers5->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app17 = GetApp();
                app17->game->input->ClearAllKeys();
              }
              GetApp()->game->level->is_first_choice = 1;
              other_level = GetApp()->game->level;
              GetApp();
              other_level->ChangeState(26, 10);
              GetApp()->game->screens->ChangeScreen(8);
              app13 = GetApp();
              app13->game->SetState(2);
            }
          } else {
            app14 = helpers5->GetAppInstance();
            goto start_loading;
          }
        }
        break;
      case 2:
        helpers = (BrewHelpers *)GET_HELPER();
        if (can_continue != 0) {
          screen = 16;
          screens = helpers->GetAppInstance()->game->screens;
          screens->ChangeScreen(screen);
        } else {
          files = (int *)helpers->GetAppInstance()->game->engine->files;
          String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
          file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
          old_name = file_name;
          FREE(old_name);
          app10 = GetApp();
          app10->game->engine->files->Seek(file, 0, 22000);
          app11 = GetApp();
          app11->game->engine->files->Read(file, (int)header, 100);
          save_files = GetApp()->game->engine->files;
          save_files->Read(file, (int)&GetApp()->game->save->offset_8, 1432);
          level_number = GetApp()->game->save->level_number;
          GetApp()->game->level_number = level_number;
          GetApp()->game->unknown_230 = 2;
          GetApp()->game->level->level_view_2 = (Level *)1;
          app12 = GetApp();
          app12->game->engine->files->Close((File *)file);
          helpers2 = (BrewHelpers *)GET_HELPER();
          if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
            if (helpers2->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              GetApp()->game->level->is_first_choice = 1;
              loaded_level = GetApp()->game->level;
              GetApp();
              loaded_level->ChangeState(26, 10);
              GetApp()->game->screens->ChangeScreen(8);
              app13 = GetApp();
              app13->game->SetState(2);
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
        screens->ChangeScreen(screen);
        break;
      case 4:
        GetApp()->game->text->ResetScroll();
        app8 = GetApp();
      go_to_about:;
        screens = app8->game->screens;
        screen = 10;
        screens->ChangeScreen(screen);
        break;
      case 5:
        app7 = GetApp();
      go_to_credits:;
        screens = app7->game->screens;
        screen = 12;
        screens->ChangeScreen(screen);
        break;
      case 6:
        app6 = GetApp();
      go_to_exit:;
        screens = app6->game->screens;
        screen = 5;
        screens->ChangeScreen(screen);
        break;
      }
    } else {
      switch (item) {
      default:
        break;
      case 0:
        if (GetApp()->game->state != 2) {
          app20 = GetApp();
          app20->game->input->ClearAllKeys();
        }
        ContinueGame();
        app14 = GetApp();
        goto start_loading;
      case 1:
        GetApp()->game->unknown_230 = 0;
        helpers6 = (BrewHelpers *)GET_HELPER();
        if (can_continue != 0) {
          helpers6->GetAppInstance()->game->level_number = 0;
          helpers7 = (BrewHelpers *)GET_HELPER();
          if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
            if (helpers7->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app18 = GetApp();
                app18->game->input->ClearAllKeys();
              }
              GetApp()->game->level->is_first_choice = 1;
              fresh_level = GetApp()->game->level;
              GetApp();
              fresh_level->ChangeState(26, 10);
              GetApp()->game->screens->ChangeScreen(8);
              app13 = GetApp();
              app13->game->SetState(2);
            }
          } else {
            app16 = helpers7->GetAppInstance();
            goto go_to_download;
          }
        } else {
          helpers6->GetAppInstance()->game->level_number = 0;
          helpers8 = (BrewHelpers *)GET_HELPER();
          if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
            if (helpers8->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                GetApp()->game->level->state != 29) {
              if (GetApp()->game->state != 2) {
                app19 = GetApp();
                app19->game->input->ClearAllKeys();
              }
              GetApp()->game->level->is_first_choice = 1;
              fresh_other_level = GetApp()->game->level;
              GetApp();
              fresh_other_level->ChangeState(26, 10);
              GetApp()->game->screens->ChangeScreen(8);
              app13 = GetApp();
              app13->game->SetState(2);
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
        GetApp()->game->text->ResetScroll();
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
  if (app21->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(5);
  }
  helpers9 = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->state != 2) {
    app22 = helpers9->GetAppInstance();
    app22->game->input->ClearAllKeys();
  } else {
    helpers9->GetAppInstance()->game->ReleaseQueuedKeys();
  }
  return 1;
}

MainMenuScreen::~MainMenuScreen() {
  if (background != NULL) {
    delete background;
    background = NULL;
  }
}
