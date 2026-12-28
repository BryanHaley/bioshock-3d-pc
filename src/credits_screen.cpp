// The scrolling credits.

#include "bioshock.h"

CreditsScreen::CreditsScreen() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int top_left[2];
    char *name_chars;
    int name_text[2];
    int file_name;
  } together;
  auto &top_left = together.top_left;
  auto &name_chars = together.name_chars;
  auto &name_text = together.name_text;
  auto &file_name = together.file_name;
#else
  int file_name;
  int name_text[2];
  char *name_chars;
  int top_left[2];
#endif
  Vec3 color_a;
  Vec3 color_b;
  GameEngine *engine;
  Sprite *background;
  int old_text;
  App *app;
  int screen_height;
  App *app2;

  LoadText();
  engine = GetApp()->game->engine;
  background = new Sprite(engine);
  textured_quad = background;
  file_name = 0;
  *name_text = (int)"menu_pouse_screen.png";
  name_text[1] = 0;
  name_chars = "menu_pouse_screen.png";
  ((String *)&file_name)->AssignLimited((ImageSource *)&name_chars, 0);
  if (name_text[1] != 0) {
    operator delete[]((void *)*name_text);
  }
  VCALL(background, QUAD_LOAD_TEXTURE)(background, &file_name, 0);
  old_text = file_name;
  FREE(old_text);
  app = GetApp();
  screen_height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  textured_quad->SetSize(0, 0, app2->game->engine->renderer->GetWidth() * 0x10000, screen_height * 0x10000);
  quad = new Quad(GetApp()->game->engine);
  name_chars = NULL;
  color_b.x = 0x1900000;
  color_a.x = 0x1900000;
  top_left[1] = 0x1900000;
  *name_text = 0;
  name_text[1] = 0;
  *top_left = 0;
  color_a.y = 0;
  color_a.z = 0;
  color_b.y = 0x1900000;
  color_b.z = 0;
  quad->SetScale(0x10000, 0x10000, 0x10000);
  quad->SetColour(0, 0, 0, 16214);
  quad->SetTranslation(0, 0, 0);
  quad->SetCorners((Vec3 *)name_text, (Vec3 *)top_left, &color_a, &color_b);
  quad->blend_mode = 1;
  quad->is_blended = 1;
}

void CreditsScreen::LoadText() {
  int file_name;
  int name_text[3];
  char *file_data;
  ResourceManager *resources;
  int length;
  int old_name;
  char *text;
  int line_height;
  unsigned short line_spacing;

  file_data = GetApp()->game->resources->Load((NameBuffer *)"credits.txt", NULL);
  resources = GetApp()->game->resources;
  file_name = 0;
  name_text[1] = (int)"credits.txt";
  name_text[2] = 0;
  *name_text = (int)"credits.txt";
  ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
  if (name_text[2] != 0) {
    operator delete[]((void *)name_text[1]);
  }
  length = (int)resources->GetLengthByName((String *)&file_name);
  old_name = file_name;
  FREE(old_name);
  text = (char *)operator new[]((short)length);
  this->text = (Vec3 *)text;
  MEMMOVE(text, file_data, (short)length);
  GetApp()->game->engine->resources->Unload("credits.txt");
  GetApp()->game->text->WrapText((char *)this->text, (short)length);
  *(signed char *)((int)this->text + (short)length - 15) = 0;
  GetApp()->game->text->ResetScroll();
  line_height = *(unsigned short *)&GetApp()->game->text->visible_line_count + 2;
  GetApp()->game->text->visible_line_count = line_height;
  line_spacing = GetApp()->game->text->line_count;
  GetApp()->game->text->line_count = line_spacing - 2;
}

int CreditsScreen::Render() {
  App *app;
  App *app2;
  App *app3;
  int height;
  App *app4;
  int title_x;
  App *app5;
  int prompt_height;
  App *app6;
  int prompt_x;

  app = GetApp();
  app->game->renderer->SetDepthTest(0, 0, 0, 0x10000);
  GetApp()->game->screens->pause_background->SpriteRender(0);
  app2 = GetApp();
  app2->game->sound->Play(81);
  GetApp()->game->text->DrawScrollingText(0, 80, 13, 1, 12);
  GetApp()->game->text->Flush(1);
  GetApp()->game->screens->pause_overlay->SetAlpha(0x10000);
  GetApp()->game->screens->pause_overlay->is_blended = 1;
  GetApp()->game->screens->pause_overlay->blend_mode = 1;
  GetApp()->game->screens->pause_overlay->SpriteRender(0);
  app3 = GetApp();
  height = app3->game->engine->renderer->GetHeight();
  app4 = GetApp();
  title_x = (app4->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("CREDITS", title_x, height - 250, 14, 1);
  app5 = GetApp();
  prompt_height = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  prompt_x = (app6->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("Press OK", prompt_x, prompt_height - 20, 10, 1);
  return 1;
}

int CreditsScreen::Update(int) {
  App *app;
  App *app2;
  App *app3;
  App *app4;

  app = GetApp();
  if (app->game->input->IsKeyDown(KEY_DOWN) != 0) {
    GetApp()->game->text->AutoScroll();
  }
  GetApp()->game->text->AutoScroll();
  app2 = GetApp();
  if (app2->game->input->IsKeyDown(KEY_CLEAR) == 0) {
    app3 = GetApp();
    if (app3->game->input->IsKeyDown(KEY_SELECT) == 0) {
      app4 = GetApp();
      app4->game->input->ClearAllKeys();
      return 1;
    }
  }
  GetApp()->game->screens->ChangeScreen(4);
  app4 = GetApp();
  app4->game->input->ClearAllKeys();
  return 1;
}

CreditsScreen::~CreditsScreen() {
  GetApp()->game->text->scroll_ticks = 0;
  if (text != NULL) {
    operator delete[]((void *)(int)text);
    text = NULL;
  }
  if (textured_quad != NULL) {
    delete textured_quad;
    textured_quad = NULL;
  }
  if (quad != NULL) {
    delete quad;
    quad = NULL;
  }
}
