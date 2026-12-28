#ifndef MENU_SCREENS_H
#define MENU_SCREENS_H

#include "common.h"

class Screen {
public:
  virtual ~Screen() {}
  virtual int Update(int argument1) = 0;
  virtual int Render() = 0;

  int Draw();
  void FinishIfReady();
  void ShowTip(int unused_value);
  int DrawBackground(int unused);
};

class SaveBeforeExitScreen : public Screen {
public:
  SaveBeforeExitScreen();
  virtual ~SaveBeforeExitScreen();
  virtual int Update(int argument1);
  virtual int Render();

  int reserved_4[10];
};

class LoseProgressScreen : public Screen {
public:
  LoseProgressScreen();
  virtual int Update(int argument1);
  virtual int Render();

  int unknown_4;
  int unknown_8;
};

class LogoScreen : public Screen {
public:
  LogoScreen();
  virtual ~LogoScreen();
  virtual int Update(int argument1);
  virtual int Render();

  void LoadImage(int which);

  int *unknown_4;
  Sprite *third_sprite;
  Sprite *third_sprite_2;
  Sprite *third_sprite_3;
  short second_time;
  short unknown_16;
};

class CreditsScreen : public Screen {
public:
  CreditsScreen();
  virtual ~CreditsScreen();
  virtual int Update(int argument1);
  virtual int Render();

  void LoadText();

  Sprite *textured_quad;
  Quad *quad;
  Vec3 *text;
};

class OptionsScreen : public Screen {
public:
  OptionsScreen();
  virtual ~OptionsScreen();
  virtual int Update(int argument1);
  virtual int Render();

  char reserved_4[1];
  unsigned char selected_item;
  short cursor;
  short volume;
  char reserved_a[2];
  TexturedQuad *slider;
};

class LoadingScreen : public Screen {
public:
  LoadingScreen();
  virtual ~LoadingScreen();
  virtual int Update(int argument1);
  virtual int Render();

  Sprite *background;
  int is_tip_ready;
  Vec3 *frame_count;
  int unknown_10;
};

class LevelSelectScreen : public Screen {
public:
  LevelSelectScreen();
  virtual ~LevelSelectScreen();
  virtual int Update(int argument1);
  virtual int Render();

  int *unknown_4;
};

class MainMenuScreen : public Screen {
public:
  MainMenuScreen();
  virtual ~MainMenuScreen();
  virtual int Update(int argument1);
  virtual int Render();

  void ContinueGame();
  void Initialise();

  Sprite *background;
  char reserved_8[1];
  unsigned char unknown_9;
  short selected_item;
  unsigned char unknown_c;
  char reserved_d[1];
  short unknown_e;
  int can_continue;
  int has_save;
};

class AboutScreen : public Screen {
public:
  AboutScreen();
  virtual int Update(int argument1);
  virtual int Render();

  char unknown_4[1];
  char reserved_5[3];
  int reserved_8[249];
};

class TitleScreen : public Screen {
public:
  TitleScreen();
  virtual ~TitleScreen();
  virtual int Update(int argument1);
  virtual int Render();

  unsigned char blink_timer;
  char reserved_5[3];
  Sprite *background;
};

struct MethodOffsets2 {
  int reserved_0;
  int method_offset;
  int reserved_8[3];
  int method_offset_2;
  int stop_offset;
  int reserved_1c[3];
  int method_offset_3;
};

class MapScreen {
public:
  MapScreen();
  ~MapScreen();

  void AdvanceArrowFrame();
  void LoadMapImage(unsigned int level_index, int unused);
  void Open(unsigned int level_index);
  int Render();
  int Update(int elapsed);

  int reserved_0[3];
  Vec3 centre;
  Vec3 player_offset;
  Vec3 target_offset;
  Vec3 map_position;
  short help_x;
  short help_y;
  short arrow_frame;
  short zoom;
  unsigned char level_index;
  char reserved_45[1];
  short zoom_base;
  short zoomed_top_limit;
  short marker_size;
  Sprite *map_sprite;
  Sprite *top_banner;
  Sprite *player_marker;
  Sprite *first_marker;
  Sprite *second_marker;
  Sprite *third_marker;
  Sprite *fourth_marker;
  int *unknown_68;
  Sprite *bottom_banner;
  Quad *shade;
  int visible;
};

struct Screen5 {
  int reserved_0[123];
  Level *level_view;
};

struct View4 {
  int reserved_0[43];
  int *unknown_ac;
};

class NewGameConfirmScreen : public Screen {
public:
  NewGameConfirmScreen();
  virtual ~NewGameConfirmScreen() {}
  virtual int Update(int argument1);
  virtual int Render();

  int is_yes_selected;
  int is_no_selected;
};

#ifndef PC
extern const char Screen_methods[];
extern const char SaveBeforeExitScreen_methods[];
extern const char LoseProgressScreen_methods[];
extern const char Sprite_methods[];
extern const char LogoScreen_methods[];
extern const char Screen2_methods[];
extern const char CreditsScreen_methods[];
extern const char OptionsScreen_methods[];
extern const char LoadingScreen_methods[];
extern const char LevelSelectScreen_methods[];
extern const char MainMenuScreen_methods[];
extern const char AboutScreen_methods[];
extern const char TitleScreen_methods[];
extern const char other_prompt_text[];
#endif

int Screen_DestroyLevel(Screen5 *);

#endif
