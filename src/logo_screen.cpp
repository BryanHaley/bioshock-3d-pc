// The company logos shown at start-up.

#include "bioshock.h"

LogoScreen::LogoScreen() {
  App *app;

  second_time = 0;
  unknown_16 = 0;
  LoadImage(1);
  app = GetApp();
  app->game->renderer->SetDepthTest(0, 0, 0, 0);
  GetApp()->game->CheckSaveSpace();
}

void LogoScreen::LoadImage(int which) {
  int path;
  int path_buffer[3];
  BrewHelpers *helpers;
  Sprite *third_sprite;
  int third_path;
  App *app;
  int third_screen_height;
  int third_height;
  App *app2;
  Sprite *second_sprite;
  int second_path;
  App *app3;
  int second_screen_height;
  int second_height;
  App *app4;
  Sprite *first_sprite;
  int first_path;
  App *app5;
  int first_screen_height;
  int first_height;
  App *app6;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (which) {
  case 3:
    third_sprite = new Sprite(helpers->GetAppInstance()->game->engine);
    third_sprite_3 = third_sprite;
    path = 0;
    path_buffer[1] = (int)"ice_logo.png";
    path_buffer[2] = 0;
    *path_buffer = (int)"ice_logo.png";
    ((String *)&path)->AssignLimited((ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator delete[]((void *)path_buffer[1]);
    }
    VCALL(third_sprite, QUAD_LOAD_TEXTURE)(third_sprite, &path, 0);
    third_path = path;
    FREE(third_path);
    third_sprite_3->SetSize(0, 0, third_sprite_3->width * 0x10000, third_sprite_3->height * 0x10000);
    app = GetApp();
    third_screen_height = app->game->renderer->GetHeight();
    third_height = third_sprite_3->height;
    app2 = GetApp();
    Sprite_SetPosition(third_sprite_3,
                       (app2->game->renderer->GetWidth() - (third_sprite_3->width >> 16)) * 0x10000 >> 1,
                       (third_screen_height - (third_height >> 16)) * 0x10000 >> 1);
    third_sprite_3->is_blended = 1;
    third_sprite_3->blend_mode = 1;
    unknown_16 = *(unsigned short *)&unknown_16 + 1;
    break;
  case 1:
    first_sprite = new Sprite(helpers->GetAppInstance()->game->engine);
    this->third_sprite = first_sprite;
    path = 0;
    path_buffer[1] = (int)"2k.png";
    path_buffer[2] = 0;
    *path_buffer = (int)"2k.png";
    ((String *)&path)->AssignLimited((ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator delete[]((void *)path_buffer[1]);
    }
    VCALL(first_sprite, QUAD_LOAD_TEXTURE)(first_sprite, &path, 0);
    first_path = path;
    FREE(first_path);
    this->third_sprite->SetSize(0, 0, this->third_sprite->width * 0x10000, this->third_sprite->height * 0x10000);
    app5 = GetApp();
    first_screen_height = app5->game->renderer->GetHeight();
    first_height = this->third_sprite->height;
    app6 = GetApp();
    Sprite_SetPosition(this->third_sprite,
                       (app6->game->renderer->GetWidth() - (this->third_sprite->width >> 16)) * 0x10000 >> 1,
                       (first_screen_height - (first_height >> 16)) * 0x10000 >> 1);
    break;
  case 2:
    second_sprite = new Sprite(helpers->GetAppInstance()->game->engine);
    third_sprite_2 = second_sprite;
    path = 0;
    path_buffer[1] = (int)"igfun.png";
    path_buffer[2] = 0;
    *path_buffer = (int)"igfun.png";
    ((String *)&path)->AssignLimited((ImageSource *)path_buffer, 0);
    if (path_buffer[2] != 0) {
      operator delete[]((void *)path_buffer[1]);
    }
    VCALL(second_sprite, QUAD_LOAD_TEXTURE)(second_sprite, &path, 0);
    second_path = path;
    FREE(second_path);
    third_sprite_2->SetSize(0, 0, third_sprite_2->width * 0x10000, third_sprite_2->height * 0x10000);
    app3 = GetApp();
    second_screen_height = app3->game->renderer->GetHeight();
    second_height = third_sprite_2->height;
    app4 = GetApp();
    Sprite_SetPosition(third_sprite_2,
                       (app4->game->renderer->GetWidth() - (third_sprite_2->width >> 16)) * 0x10000 >> 1,
                       (second_screen_height - (second_height >> 16)) * 0x10000 >> 1);
    unknown_16 = *(unsigned short *)&unknown_16 + 1;
    break;
  }
}

int LogoScreen::Render() {
  int frame_interval;
  int second_time;
  int third_time;
  Sprite *logo;
  App *app;

  frame_interval = 50;
  if (GetApp()->game->screens->is_fading != 0) {
    if (GetApp()->game->screens->fade_step < 0) {
      second_time = this->second_time;
      if (second_time == 50) {
        LoadImage(2);
      }
      third_time = this->second_time;
      if (third_time == 100) {
        LoadImage(3);
      }
    } else {
      goto next_step;
    }
  }
  this->second_time = *(unsigned short *)&this->second_time + 1;
next_step:;
  if (this->second_time >= 150) {
    GetApp()->game->save->PrepareFile();
    unknown_16 = 4;
    GetApp()->game->screens->ChangeScreen(1);
  }
  if (this->second_time % frame_interval == 0) {
    GetApp()->game->screens->is_fading = 1;
  }
  if (unknown_16 == 0) {
    logo = third_sprite;
    logo->SpriteRender(0);
  } else if (unknown_16 == 1) {
    logo = third_sprite_2;
    logo->SpriteRender(0);
  } else if (unknown_16 == 2) {
    app = GetApp();
    app->game->renderer->SetDepthTest(0, 0, 0, 0);
    logo = third_sprite_3;
    logo->SpriteRender(0);
  }
  if (GetApp()->game->screens->is_fading != 0) {
    GetApp()->game->screens->UpdateFade();
  }
  return 1;
}

int LogoScreen::Update(int) {
  App *app;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->Quit();
    GetApp()->game->QueueKeyRelease(KEY_CLEAR);
  }
  return 1;
}

LogoScreen::~LogoScreen() {
  if (unknown_4 != NULL) {
    VCALL(unknown_4, OBJECT_DESTROY)(unknown_4, 1);
    unknown_4 = NULL;
  }
  if (third_sprite != NULL) {
    delete third_sprite;
    third_sprite = NULL;
  }
  if (third_sprite_2 != NULL) {
    delete third_sprite_2;
    third_sprite_2 = NULL;
  }
  if (third_sprite_3 != NULL) {
    delete third_sprite_3;
    third_sprite_3 = NULL;
  }
}
