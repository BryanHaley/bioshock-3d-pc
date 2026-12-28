// The loading screen and its tips.

#include "bioshock.h"

LoadingScreen::LoadingScreen() {
  int file_name;
  int name_text[3];
  App *app;
  int screen_height;
  App *app2;
  int screen_width;
  GameEngine *engine;
  Sprite *background;
  int old_text;
  ResumePrompt *resume_prompt;
  App *app3;

  app = GetApp();
  screen_height = app->game->renderer->GetHeight();
  app2 = GetApp();
  screen_width = app2->game->renderer->GetWidth();
  is_tip_ready = 0;
  engine = GetApp()->game->engine;
  background = new Sprite(engine);
  this->background = background;
  file_name = 0;
  name_text[1] = (int)"loading_screen.png";
  name_text[2] = 0;
  *name_text = (int)"loading_screen.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator delete[]((void *)name_text[1]);
  }
  background->LoadTexture((String *)&file_name, 0);
  old_text = file_name;
  FREE(old_text);
  resume_prompt = new ResumePrompt();
  GetApp()->game->screens->resume_prompt = resume_prompt;
  *name_text = screen_height * 0x10000;
  this->background->SetSize(0, 0, screen_width * 0x10000, *name_text);
  if (GetApp()->game->sound != NULL) {
    app3 = GetApp();
    app3->game->sound->Stop();
  }
  GetApp()->game->SetState(0);
  unknown_10 = 0;
  frame_count = NULL;
  ShowTip(screen_width);
}

int LoadingScreen::Render() {
  if (GetApp()->game->state != 0) {
    return 0;
  }
  Draw();
  return 1;
}

int LoadingScreen::Update(int) {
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
    GetApp()->game->screens->ChangeScreen(4);
    return 0;
  }
  app = GetApp();
  screen_width = app->game->renderer->GetWidth();
  unknown_10 = 1;
  if (GetApp()->game->level->state == 27 || GetApp()->game->level->state == 17 || GetApp()->game->level->state == 11 ||
      GetApp()->game->level->state == 7 || (GetApp()->game->level->state == 10 && GetApp()->game->state != 0)) {
    return 0;
  }
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level_number >= 7) {
      if (helpers->GetAppInstance()->game->state != 3) {
        app3 = GetApp();
        app3->game->input->ClearKey(KEY_CLEAR);
      }
      GetApp()->game->SetState(3);
      return 0;
    }
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (helpers->GetAppInstance()->game->state == 0) {
      if (helpers2->GetAppInstance()->game->state != 3) {
        app4 = GetApp();
        app4->game->input->ClearAllKeys();
      }
      GetApp()->game->SetState(3);
      GetApp()->game->QueueKeyRelease(KEY_CLEAR);
    } else {
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (helpers2->GetAppInstance()->game->is_paused == 0) {
        app5 = helpers3->GetAppInstance();
        app5->game->sound->Stop();
        helpers4 = (BrewHelpers *)GET_HELPER();
        if (GetApp()->game->level->state == 26) {
          if (helpers4->GetAppInstance()->game->state != 3) {
            app6 = GetApp();
            app6->game->input->ClearKey(KEY_CLEAR);
          }
          GetApp()->game->SetState(3);
        } else if (helpers4->GetAppInstance()->game->level->state != 6 && GetApp()->game->state != 3 &&
                   GetApp()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
                   GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
                   GetApp()->game->level->state != 29) {
          GetApp()->game->level->ChangeState(10, 10);
          app7 = GetApp();
          app7->game->input->ClearAllKeys();
        }
      } else {
        helpers3->GetAppInstance()->game->SetState(3);
        GetApp()->game->QueueKeyRelease(KEY_CLEAR);
        app8 = GetApp();
        app8->game->input->ClearAllKeys();
      }
    }
  }
  if (GetApp()->game->state == 0) {
    if (is_tip_ready == 0) {
      ShowTip(screen_width);
    }
  } else if (GetApp()->game->state == 2) {
    is_tip_ready = 0;
  }
  return 1;
}

LoadingScreen::~LoadingScreen() {
  char message[128];
  App *app;
  TextureManager *textures;
  unsigned int index;
  Slot5 *slot;

  GetApp()->game->SetState(4);
  if (GetApp()->game->screens->resume_prompt != NULL) {
    app = GetApp();
    delete app->game->screens->resume_prompt;
    GetApp()->game->screens->resume_prompt = NULL;
  }
  if (background != NULL) {
    delete background;
    background = NULL;
  }
  Screen_DestroyLevel((Screen5 *)GetApp()->game);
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
}
