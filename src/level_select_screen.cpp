// The level select screen.

#include "bioshock.h"

LevelSelectScreen::LevelSelectScreen() { GetApp()->game->level_number = 0; }

int LevelSelectScreen::Render() {
  char title[100];
  App *app;
  App *app2;
  BrewHelpers *helpers;
  RayHit *format_function;
  App *app3;
  int height;
  App *app4;
  int width;
  App *app5;
  int prompt_height;
  App *app6;
  int prompt_width;

  app = GetApp();
  app->game->sound->Stop();
  GetApp()->game->screens->pause_background->SpriteRender(0);
  SPRINTF(title, "%d", (short)(GetApp()->game->level_number + 1));
  app2 = GetApp();
  switch ((unsigned int)app2->game->level_number) {
  case 6:
    helpers = (BrewHelpers *)GET_HELPER();
    format_function = (RayHit *)helpers->sprintf;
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
  height = app3->game->renderer->GetHeight();
  app4 = GetApp();
  width = app4->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText(title, width >> 1, height >> 1, 10, 1);
  app5 = GetApp();
  prompt_height = app5->game->renderer->GetHeight();
  app6 = GetApp();
  prompt_width = app6->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Press OK", prompt_width >> 1, prompt_height - 20, 10, 1);
  return 1;
}

int LevelSelectScreen::Update(int) {
  App *app;
  BrewHelpers *helpers;
  Game *game;
  App *app2;
  BrewHelpers *helpers2;
  App *app3;
  BrewHelpers *helpers3;
  App *app4;
  Level *level_number;
  App *app5;
  App *app6;
  BrewHelpers *helpers4;
  Level *level;
  App *app7;
  App *app8;

  app = GetApp();
  helpers = (BrewHelpers *)GET_HELPER();
  if (app->game->input->IsKeyDown(KEY_1) != 0) {
    game = helpers->GetAppInstance()->game;
    level_number = NULL;
    game->level_number = (int)level_number;
  } else {
    app2 = helpers->GetAppInstance();
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (app2->game->input->IsKeyDown(KEY_2) != 0) {
      game = helpers2->GetAppInstance()->game;
      level_number = (Level *)2;
      game->level_number = (int)level_number;
    } else {
      app3 = helpers2->GetAppInstance();
      helpers3 = (BrewHelpers *)GET_HELPER();
      if (app3->game->input->IsKeyDown(KEY_3) != 0) {
        game = helpers3->GetAppInstance()->game;
        level_number = (Level *)4;
        game->level_number = (int)level_number;
      } else {
        app4 = helpers3->GetAppInstance();
        if (app4->game->input->IsKeyDown(KEY_4) != 0) {
          game = GetApp()->game;
          level_number = (Level *)6;
          game->level_number = (int)level_number;
        }
      }
    }
  }
  app5 = GetApp();
  if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
    app6 = GetApp();
    app6->game->input->ClearAllKeys();
    helpers4 = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->downloads->RequireLevelFiles(0) != 0) {
      if (helpers4->GetAppInstance()->game->level->state != 25 && GetApp()->game->level->state != 26 &&
          GetApp()->game->level->state != 27 && GetApp()->game->level->state != 28 &&
          GetApp()->game->level->state != 29) {
        GetApp()->game->level->is_first_choice = 1;
        level = GetApp()->game->level;
        GetApp();
        level->ChangeState(26, 10);
        GetApp()->game->screens->ChangeScreen(8);
        GetApp()->game->screens->transition_hold = 1;
        GetApp()->game->SetState(2);
      }
    } else {
      helpers4->GetAppInstance()->game->screens->ChangeScreen(8);
    }
  }
  app7 = GetApp();
  if (app7->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(4);
  }
  app8 = GetApp();
  app8->game->input->ClearAllKeys();
  return 1;
}

LevelSelectScreen::~LevelSelectScreen() {
  if (unknown_4 != NULL) {
    VCALL(unknown_4, OBJECT_DESTROY)(unknown_4, 1);
    unknown_4 = NULL;
  }
}
