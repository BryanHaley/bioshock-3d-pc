// The title screen.

#include "bioshock.h"

TitleScreen::TitleScreen() {
  int file_name;
  int name_parts[3];
  GameEngine *engine;
  Sprite *background;
  int old_name;
  App *app;
  int screen_height;
  App *app2;

  engine = GetApp()->engine;
  background = new Sprite(engine);
  this->background = background;
  file_name = 0;
  name_parts[1] = (int)"title.png";
  name_parts[2] = 0;
  *name_parts = (int)"title.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator delete[]((void *)name_parts[1]);
  }
  background->LoadTexture((String *)&file_name, 0);
  old_name = file_name;
  FREE(old_name);
  app = GetApp();
  screen_height = app->game->renderer->GetHeight();
  app2 = GetApp();
  this->background->SetSize(0, 0, app2->game->renderer->GetWidth() * 0x10000, screen_height * 0x10000);
  blink_timer = 0;
}

int TitleScreen::Render() {
  BrewHelpers *helpers;
  App *app;
  int prompt_y;
  TextDrawer *drawer;
  App *app2;
  char *prompt_text;

  background->SpriteRender(0);
  helpers = (BrewHelpers *)GET_HELPER();
  if (blink_timer < 24) {
    app = helpers->GetAppInstance();
    prompt_y = app->game->renderer->GetHeight() - 20;
    drawer = GetApp()->game->text;
    prompt_text = "Press OK";
  } else {
    app2 = helpers->GetAppInstance();
    prompt_y = app2->game->renderer->GetHeight() - 20;
    drawer = GetApp()->game->text;
    prompt_text = (char *)other_prompt_text;
  }
  drawer->DrawText(prompt_text, 10, prompt_y, 10, 1);
  return 1;
}

int TitleScreen::Update(int) {
  unsigned char blink;
  App *app;
  App *app2;
  App *app3;

  blink = *(signed char *)&blink_timer;
  blink_timer = (signed char)(blink + 1);
  if ((unsigned int)((blink + 1) & 255) > 35) {
    blink_timer = 0;
  }
  app = GetApp();
  app->game->sound->Play(81);
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_SELECT) != 0) {
    GetApp()->game->screens->ChangeScreen(4);
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
  }
  app3 = GetApp();
  if (app3->game->input->IsKeyDown(KEY_CLEAR) != 0) {
    GetApp()->game->screens->ChangeScreen(5);
  }
  return 1;
}

TitleScreen::~TitleScreen() {
  TexturedQuad *zero;

  zero = NULL;
  if (background != NULL) {
    delete background;
    background = (Sprite *)zero;
  }
  blink_timer = 0;
}
