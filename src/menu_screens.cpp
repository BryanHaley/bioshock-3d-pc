// The title, options, help, level-end and saving screens.

#include "bioshock.h"

NewGameConfirmScreen::NewGameConfirmScreen() { is_yes_selected = 1; }

int Screen::Draw() {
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
  app->game->sound->Stop();
  app2 = GetApp();
  screen_width = app2->game->renderer->GetWidth();
  GetApp()->game->text->SetFontStyle(10);
#ifdef PC
  // Only the paper at the edge goes on, not the photo.
  repeated_edge = 3;
  AT(Quad *, this, 4)->SpriteRender(0);
  repeated_edge = 0;
#else
  AT(Quad *, this, 4)->SpriteRender(0);
#endif
  if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 1) {
    GetApp()->game->text->DrawText("WELCOME TO RAPTURE", 0, 70, 13, 1);
  }
  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3) {
    GetApp()->game->text->DrawText("MEDICAL PAVILION", 0, 70, 13, 1);
  }
  if (GetApp()->game->level_number == 4 || GetApp()->game->level_number == 5) {
    GetApp()->game->text->DrawText("NEPTUNE'S BOUNTY", 0, 70, 13, 1);
  }
  if (GetApp()->game->level_number == 6) {
    GetApp()->game->text->DrawText("SMUGGLER'S HIDEOUT", 0, 70, 13, 1);
  }
  dots = AT(int, this, 12) + 1;
  AT(int, this, 12) = dots;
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
  if (AT(int, this, 8) == 0) {
    ShowTip(screen_width);
  }
  app3 = GetApp();
  screen_height = app3->game->renderer->GetHeight();
  app4 = GetApp();
  engine_width = app4->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText(loading_text, (engine_width >> 1) - 16, screen_height - 15, 10, 0);
  app5 = GetApp();
  quote_height = app5->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawAllLines(10, quote_height - 100, 10, 0);
  if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 1) {
    app6 = GetApp();
    author_height_1 = app6->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText(" - Advertisement, SportBoost Gene Tonic", 15, author_height_1 - 66, 10, 0);
  }
  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3) {
    app7 = GetApp();
    author_height_2 = app7->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText(" - Pablo Navarro", 120, author_height_2 - 56, 10, 0);
  }
  if (GetApp()->game->level_number == 6 || GetApp()->game->level_number == 7) {
    app8 = GetApp();
    author_height_3 = app8->game->engine->renderer->GetHeight();
    GetApp()->game->text->DrawText(" - Security Chief Sullivan", 85, author_height_3 - 50, 10, 0);
  }
  return 1;
}

void Screen::FinishIfReady() {
  if (AT(int, this, 16) != 0) {
    GetApp()->game->ContinueLoading();
  }
}

void Screen::ShowTip(int unused_value) {
  GetApp()->game->text->SetFontStyle(10);
  if (GetApp()->game->level_number == 0 || GetApp()->game->level_number == 1) {
    GetApp()->game->text->WrapText("You know that nine out of ten ladies prefer the athletic man\?", 230);
  }
  if (GetApp()->game->level_number == 2 || GetApp()->game->level_number == 3) {
    GetApp()->game->text->WrapText(
        "Sure, the boys in Ryan's labs can make it hack-proof. But that don't mean we ain't gonna hack it.", 230);
  }
  if (GetApp()->game->level_number == 4 || GetApp()->game->level_number == 5) {
    GetApp()->game->text->WrapText("Upgrade your weapons at a POWER TO THE PEOPLE station.", 230);
  }
  if (GetApp()->game->level_number == 6) {
    GetApp()->game->text->WrapText(
        "Now the eggs are in the scramble. Ryan'll be taking down Fontaine, or Fontaine'll be taking down Ryan.", 230);
  }
  AT(int, this, 8) = 1;
}

AboutScreen::AboutScreen() {
  int file[68];

  GetApp()->game->text->ResetScroll();
  TextFile_Create((TextFile *)file);
  if (((TextFile *)file)->Open("about.txt") != NULL) {
    ((TextFile *)file)->ReadLine(((char *)((int)this + 4)), 1000);
    GetApp()->game->text->WrapText(((char *)((int)this + 4)), 200);
  }
  ((TextFile *)file)->Destroy(0);
}

int AboutScreen::Render() {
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
  app->game->sound->Play(81);
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  height = app2->game->engine->renderer->GetHeight();
  app3 = GetApp();
  title_x = (app3->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("ABOUT", title_x, height - 250, 14, 1);
  app4 = GetApp();
  body_height = app4->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawScrollingText(10, body_height - 225, 10, 1, 12);
  app5 = GetApp();
  ok_height = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  ok_x = (app6->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("Press OK", ok_x, ok_height - 20, 10, 1);
  return 1;
}

int AboutScreen::Update(int) {
  App *app;
  App *app2;
  App *app3;
  App *app4;
  App *app5;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    GetApp()->game->text->ScrollDown();
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    GetApp()->game->text->ScrollUp();
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app4 = GetApp();
    if (app4->game->input->IsKeyDown(KEY_SELECT) == 0) {
      app5 = GetApp();
      app5->game->input->ClearAllKeys();
      return 1;
    }
  }
  GetApp()->game->screens->ChangeScreen(4);
  app5 = GetApp();
  app5->game->input->ClearAllKeys();
  return 1;
}

LoseProgressScreen::LoseProgressScreen() { unknown_4 = 1; }

int LoseProgressScreen::Render() {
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
  app->game->sound->Stop();
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  screen_height = app2->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Your current progress will be lost, ", 0, (screen_height >> 1) - 20, 14, 1);
  app3 = GetApp();
  middle_height = app3->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Are you sure you want to continue\?", 0, middle_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (unknown_4 == 1) {
    app4 = helpers->GetAppInstance();
    yes_y = (app4->game->engine->renderer->GetHeight() >> 1) + 25;
    yes_font = 13;
    yes_text = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (app5->game->engine->renderer->GetHeight() >> 1) + 25;
    yes_text = GetApp()->game->text;
    yes_font = 14;
  }
  yes_text->DrawText("YES", 0, yes_y, yes_font, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (unknown_8 == 1) {
    app6 = helpers2->GetAppInstance();
    no_y = (app6->game->engine->renderer->GetHeight() >> 1) + 40;
    no_font = 13;
    no_text = GetApp()->game->text;
  } else {
    app7 = helpers2->GetAppInstance();
    no_y = (app7->game->engine->renderer->GetHeight() >> 1) + 40;
    no_text = GetApp()->game->text;
    no_font = 14;
  }
  no_text->DrawText("NO", 0, no_y, no_font, 1);
  return 1;
}

int LoseProgressScreen::Update(int) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int header[21];
    int path_source[3];
    int path;
  } together;
  auto &header = together.header;
  auto &path_source = together.path_source;
  auto &path = together.path;
#else
  int path;
  int path_source[3];
  int header[21];
#endif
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
  FileManager *read_clock;
  short level_number;
  App *app9;
  BrewHelpers *helpers2;
  Level *level;
  App *app10;
  int target_screen;
  App *app11;
  App *app12;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    app2 = GetApp();
    app2->game->input->ClearAllKeys();
    if (unknown_4 == 1) {
      unknown_4 = 0;
      unknown_8 = 1;
    } else {
      return 1;
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_UP) != 0) {
    app4 = GetApp();
    app4->game->input->ClearAllKeys();
    if (unknown_8 == 1) {
      unknown_8 = 0;
      unknown_4 = 1;
    } else {
      return 1;
    }
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app6 = GetApp();
    app6->game->sound->Play(80);
    helpers = (BrewHelpers *)GET_HELPER();
    if (unknown_8 == 1) {
      target_screen = 4;
      screen_manager = helpers->GetAppInstance()->game->screens;
      screen_manager->ChangeScreen(target_screen);
    } else {
      clock = (int *)helpers->GetAppInstance()->game->engine->files;
      path = 0;
      path_source[1] = (int)"savedata.dat";
      path_source[2] = 0;
      *path_source = (int)"savedata.dat";
      ((String *)&path)->AssignLimited((ImageSource *)path_source, 0);
      if (path_source[2] != 0) {
        operator delete[]((void *)path_source[1]);
      }
      handle = VCALL(clock, ENTITY_UPDATE)(clock, &path, 1);
      path_data = path;
      FREE(path_data);
      app7 = GetApp();
      app7->game->engine->files->Seek(handle, 0, 22000);
      app8 = GetApp();
      app8->game->engine->files->Read(handle, (int)header, 100);
      read_clock = GetApp()->game->engine->files;
      read_clock->Read(handle, (int)&GetApp()->game->save->offset_8, 1432);
      level_number = GetApp()->game->save->level_number;
      GetApp()->game->level_number = level_number;
      GetApp()->game->unknown_230 = 2;
      GetApp()->game->level->level_view_2 = (Level *)1;
      app9 = GetApp();
      app9->game->engine->files->Close((File *)handle);
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
        if (helpers2->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
            GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
            GetApp()->game->level->state != 29) {
          GetApp()->game->level->is_first_choice = 1;
          level = GetApp()->game->level;
          GetApp();
          level->ChangeState(26, 10);
          if (GetApp()->game->state != 2) {
            app10 = GetApp();
            app10->game->input->ClearAllKeys();
          }
          GetApp()->game->screens->ChangeScreen(8);
          GetApp()->game->SetState(2);
        }
      } else {
        target_screen = 8;
        screen_manager = helpers2->GetAppInstance()->game->screens;
        screen_manager->ChangeScreen(target_screen);
      }
    }
  }
  app11 = GetApp();
  if (app11->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(4);
    if (GetApp()->game->state != 2) {
      app12 = GetApp();
      app12->game->input->ClearAllKeys();
    }
  }
  return 1;
}

SaveBeforeExitScreen::SaveBeforeExitScreen() {
  int *item_count;

  item_count = (int *)((int)this + 16);
  *item_count = 0;
  AT(int, this, 36) = 1;
  AT(ListHolder, this, 24).items = 0;
}

int SaveBeforeExitScreen::Render() {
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  screen_height = app->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("SAVE YOUR CURRENT GAME BEFORE EXITING\?", 0, screen_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (AT(int, this, 36) == 1) {
    app2 = helpers->GetAppInstance();
    yes_y = (app2->game->engine->renderer->GetHeight() >> 1) + 15;
    app3 = GetApp();
    yes_x = app3->game->engine->renderer->GetWidth() >> 1;
    yes_font = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (app4->game->engine->renderer->GetHeight() >> 1) + 15;
    app5 = GetApp();
    yes_x = app5->game->engine->renderer->GetWidth() >> 1;
    yes_drawer = GetApp()->game->text;
    yes_font = 14;
  }
  yes_drawer->DrawText("YES", yes_x, yes_y, yes_font, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (AT(int, this, 40) == 1) {
    app6 = helpers2->GetAppInstance();
    no_y = (app6->game->engine->renderer->GetHeight() >> 1) + 30;
    app7 = GetApp();
    no_x = app7->game->engine->renderer->GetWidth() >> 1;
    no_font = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app8 = helpers2->GetAppInstance();
    no_y = (app8->game->engine->renderer->GetHeight() >> 1) + 30;
    app9 = GetApp();
    no_x = app9->game->engine->renderer->GetWidth() >> 1;
    no_drawer = GetApp()->game->text;
    no_font = 14;
  }
  no_drawer->DrawText("NO", no_x, no_y, no_font, 1);
  return 1;
}

int SaveBeforeExitScreen::Update(int) {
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
  app->game->sound->Play(80);
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (AT(int, this, 36) == 1) {
      AT(int, this, 36) = 0;
      AT(int, this, 40) = 1;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_UP) != 0) {
    if (AT(int, this, 40) == 1) {
      AT(int, this, 40) = 0;
      AT(int, this, 36) = 1;
    } else {
      goto done;
    }
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_SELECT) != 0) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (AT(int, this, 40) == 1) {
      helpers2 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->quit_to_menu != 0) {
        helpers2->GetAppInstance()->game->SetState(4);
        app5 = GetApp();
        app5->game->screens->ChangeScreen(4);
      } else {
        helpers2->GetAppInstance()->game->SetState(4);
        app6 = GetApp();
        app6->game->Quit();
      }
    } else {
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (helpers->GetAppInstance()->game->quit_to_menu != 0) {
        helpers3->GetAppInstance()->game->save->Write(0);
        GetApp()->game->save->WritePlayer(0);
        GetApp()->game->SetState(4);
        app5 = GetApp();
        app5->game->screens->ChangeScreen(4);
      } else {
        helpers3->GetAppInstance()->game->save->Write(0);
        GetApp()->game->save->WritePlayer(0);
        GetApp()->game->SetState(4);
        app6 = GetApp();
        app6->game->Quit();
      }
    }
  }
  app7 = GetApp();
  if (app7->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(5);
  }
  app8 = GetApp();
  app8->game->input->ClearAllKeys();
done:;
  return 1;
}

SaveBeforeExitScreen::~SaveBeforeExitScreen() {
  ((ListHolder *)((int)this + 24))->Destroy(0);
  ((ListHolder *)((int)this + 12))->Destroy(0);
}

int Screen::DrawBackground(int unused) {
  App *app;
  App *app2;
  App *app3;

  if (AT(int, this, 120) == 0) {
    app = GetApp();
    app->game->renderer->SetDepthWrite(1);
    app2 = GetApp();
    app2->game->renderer->DrawModel(AT(Model *, this, 900), 1);
    app3 = GetApp();
    app3->game->renderer->SetDepthWrite(0);
  }
  return 0;
}

void Vec3::ToNormalisedPoint(View4 *view, int x, int y) {
  int height;
  int width;

  height = VCALL(view->unknown_ac, 44)(view->unknown_ac);
  width = VCALL(view->unknown_ac, 40)(view->unknown_ac);
  this->y = (height - y) * 0x20000 / VCALL(view->unknown_ac, 44)(view->unknown_ac) - 0x10000;
  z = 0x10000;
  this->x = x * 0x20000 / width - 0x10000;
}

int Screen_DestroyLevel(Screen5 *screen) {
  if (screen->level_view != NULL) {
    delete screen->level_view;
    screen->level_view = NULL;
  }
  return 0;
}

int NewGameConfirmScreen::Update(int) {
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
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (is_yes_selected == 1) {
      is_no_selected = 1;
      is_yes_selected = 0;
    } else {
      goto done;
    }
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (is_no_selected == 1) {
      is_yes_selected = 1;
      is_no_selected = 0;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app4 = GetApp();
    app4->game->sound->Play(80);
    helpers = (BrewHelpers *)GET_HELPER();
    if (is_no_selected == 1) {
      next_screen = 4;
      screens = helpers->GetAppInstance()->game->screens;
    } else {
      file_manager = (int *)helpers->GetAppInstance()->game->engine->files;
      file_name = 0;
      name_storage[1] = (int)"savedata.dat";
      name_storage[2] = 0;
      *name_storage = (int)"savedata.dat";
      ((String *)&file_name)->AssignLimited((ImageSource *)name_storage, 0);
      if (name_storage[2] != 0) {
        operator delete[]((void *)name_storage[1]);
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
    screens->ChangeScreen(next_screen);
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(4);
  }
  app6 = GetApp();
  app6->game->input->ClearAllKeys();
done:;
  return 1;
}

int NewGameConfirmScreen::Render() {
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
  app->game->sound->Stop();
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  warning_height = app2->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Your current progress will be lost, ", 0, (warning_height >> 1) - 20, 14, 1);
  app3 = GetApp();
  question_height = app3->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("Are you sure you want to continue\?", 0, question_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (is_yes_selected == 1) {
    app4 = helpers->GetAppInstance();
    yes_y = (app4->game->engine->renderer->GetHeight() >> 1) + 25;
    yes_font = 13;
    yes_text = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (app5->game->engine->renderer->GetHeight() >> 1) + 25;
    yes_text = GetApp()->game->text;
    yes_font = 14;
  }
  yes_text->DrawText("YES", 0, yes_y, yes_font, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (is_no_selected == 1) {
    app6 = helpers2->GetAppInstance();
    no_y = (app6->game->engine->renderer->GetHeight() >> 1) + 40;
    no_font = 13;
    no_text = GetApp()->game->text;
  } else {
    app7 = helpers2->GetAppInstance();
    no_y = (app7->game->engine->renderer->GetHeight() >> 1) + 40;
    no_text = GetApp()->game->text;
    no_font = 14;
  }
  no_text->DrawText("NO", 0, no_y, no_font, 1);
  return 1;
}

int SoundPromptScreen::Render() {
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  width = app2->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("ENABLE SOUND\?", width >> 1, height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (unknown_4 == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (app3->game->engine->renderer->GetHeight() >> 1) + 15;
    app4 = GetApp();
    yes_x = app4->game->engine->renderer->GetWidth() >> 1;
    yes_colour = 13;
    yes_drawer = GetApp()->game->text;
  } else {
    app5 = helpers->GetAppInstance();
    yes_y = (app5->game->engine->renderer->GetHeight() >> 1) + 15;
    app6 = GetApp();
    yes_x = app6->game->engine->renderer->GetWidth() >> 1;
    yes_drawer = GetApp()->game->text;
    yes_colour = 14;
  }
  yes_drawer->DrawText("YES", yes_x, yes_y, yes_colour, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (unknown_8 == 1) {
    app7 = helpers2->GetAppInstance();
    no_y = (app7->game->engine->renderer->GetHeight() >> 1) + 30;
    app8 = GetApp();
    no_x = app8->game->engine->renderer->GetWidth() >> 1;
    no_colour = 13;
    no_drawer = GetApp()->game->text;
  } else {
    app9 = helpers2->GetAppInstance();
    no_y = (app9->game->engine->renderer->GetHeight() >> 1) + 30;
    app10 = GetApp();
    no_x = app10->game->engine->renderer->GetWidth() >> 1;
    no_drawer = GetApp()->game->text;
    no_colour = 14;
  }
  no_drawer->DrawText("NO", no_x, no_y, no_colour, 1);
  return 1;
}

int SoundPromptScreen::Update(int) {
  App *app;
  App *app2;
  App *app3;
  BrewHelpers *helpers;
  App *app4;
  App *app5;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    if (unknown_4 == 1) {
      unknown_4 = 0;
      unknown_8 = 1;
    } else {
      goto done;
    }
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_UP) != 0) {
    if (unknown_8 == 1) {
      unknown_8 = 0;
      unknown_4 = 1;
    } else {
      goto done;
    }
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_SELECT) != 0) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (unknown_8 == 1) {
      helpers->GetAppInstance()->game->is_sound_on = 0;
    } else {
      helpers->GetAppInstance()->game->is_sound_on = 1;
      if (GetApp()->game->sound->volume == 0) {
        GetApp()->game->sound->SetVolume2(40);
      }
    }
    GetApp()->game->screens->ChangeScreen(3);
  }
  app4 = GetApp();
  if (app4->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->Quit();
  }
  app5 = GetApp();
  app5->game->input->ClearAllKeys();
done:;
  return 1;
}

// Draws the page that lists the controls.
int ControlsScreen::Render() {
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
  app->game->sound->Play(81);
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  screen_height = app2->game->engine->renderer->GetHeight();
  app3 = GetApp();
  title_x = (app3->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("CONTROLS", title_x, screen_height - 250, 14, 1);
  app4 = GetApp();
  body_height = app4->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawScrollingText(30, body_height - 225, 10, 1, 12);
  app5 = GetApp();
  prompt_height = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  prompt_x = (app6->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 1;
}

Texture *HackingTile::Render() {
  int is_shown;
  int is_blink_on;
  Quad *sprite;

  if (unknown_3c != 0) {
    unknown_38 = 1;
  }
  if (held_flow_sprite != NULL) {
    held_flow_sprite->SpriteRender(0);
  }
  if (quad_4 != NULL) {
    is_shown = this->is_shown;
    if (is_shown != 0) {
      is_blink_on = this->is_blink_on;
      if (is_blink_on != 0) {
        quad_4->SpriteRender(0);
      }
    }
  }
  if (held_tile_sprite != NULL) {
    held_tile_sprite->SpriteRender(0);
  }
  sprite = (Quad *)quad_3;
  if (sprite != NULL && unknown_10 == 0) {
    return sprite->SpriteRender(unknown_10);
  }
  return (Texture *)sprite;
}

int QuitConfirmScreen::Render() {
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
  app->game->sound->Stop();
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  title_height = app2->game->engine->renderer->GetHeight();
  GetApp()->game->text->DrawText("QUIT GAME\?", 0, title_height >> 1, 14, 1);
  helpers = (BrewHelpers *)GET_HELPER();
  if (unknown_4 == 1) {
    app3 = helpers->GetAppInstance();
    yes_y = (app3->game->engine->renderer->GetHeight() >> 1) + 15;
    yes_font = 13;
    yes_text = GetApp()->game->text;
  } else {
    app4 = helpers->GetAppInstance();
    yes_y = (app4->game->engine->renderer->GetHeight() >> 1) + 15;
    yes_text = GetApp()->game->text;
    yes_font = 14;
  }
  yes_text->DrawText("YES", 0, yes_y, yes_font, 1);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (unknown_8 == 1) {
    app5 = helpers2->GetAppInstance();
    no_y = (app5->game->engine->renderer->GetHeight() >> 1) + 30;
    no_font = 13;
    no_text = GetApp()->game->text;
  } else {
    app6 = helpers2->GetAppInstance();
    no_y = (app6->game->engine->renderer->GetHeight() >> 1) + 30;
    no_text = GetApp()->game->text;
    no_font = 14;
  }
  no_text->DrawText("NO", 0, no_y, no_font, 1);
  return 1;
}
