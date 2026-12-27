#ifndef MENU_SCREENS_H
#define MENU_SCREENS_H

#include "common.h"
#include "lists.h"

struct Screen {
  int methods;
  int unknown_4;
  int unknown_8;
};

struct SaveBeforeExitScreen {
  MethodOffsets2 *method_table;
  int reserved_4[5];
  Holder holder;
};

struct LoseProgressScreen {
  int methods;
  int unknown_4;
  int unknown_8;
};

struct LogoScreen {
  MethodOffsets2 *method_table;
  int *unknown_4;
  ThirdSprite *third_sprite;
  ThirdSprite *third_sprite_2;
  ThirdSprite *third_sprite_3;
  short second_time;
  short unknown_16;
};

struct Screen2 {
  MethodOffsets2 *method_table;
};

struct CreditsScreen {
  MethodOffsets2 *method_table;
  TexturedQuad *textured_quad;
  Quad *quad;
  char *text;
};

struct OptionsScreen {
  MethodOffsets2 *method_table;
  char reserved_4[1];
  unsigned char selected_item;
  short cursor;
  short volume;
  char reserved_a[2];
  TexturedQuad *slider;
};

struct LoadingScreen {
  MethodOffsets2 *method_table;
  Quad *background;
  int is_tip_ready;
  int frame_count;
  int unknown_10;
};

struct LevelSelectScreen {
  MethodOffsets2 *method_table;
  int *unknown_4;
};

struct MainMenuScreen {
  MethodOffsets2 *method_table;
  TexturedQuad *background;
  char reserved_8[1];
  unsigned char unknown_9;
  short selected_item;
  unsigned char unknown_c;
  char reserved_d[1];
  short unknown_e;
  int can_continue;
  int has_save;
};

struct AboutScreen {
  int methods;
  char unknown_4[1];
  char reserved_5[3];
};

struct TitleScreen {
  MethodOffsets2 *method_table;
  unsigned char blink_timer;
  char reserved_5[3];
  TexturedQuad *background;
};

struct ThirdSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int unknown_ec;
  int unknown_f0;
};

struct Screen3 {
  int reserved_0[30];
  int unknown_78;
  int reserved_7c[194];
  Model *model;
};

struct Screen4 {
  int reserved_0[4];
  int unknown_10;
  Quad *quad;
  Quad *quad_2;
  Quad *quad_3;
  Quad *quad_4;
  int reserved_24;
  int is_shown;
  int reserved_2c[3];
  short unknown_38;
  char reserved_3a[2];
  int unknown_3c;
  int reserved_40[3];
  int is_blink_on;
};

struct GameState {
  int reserved_0[110];
  unsigned char state;
  signed char previous_state;
};

struct Confirm {
  int reserved_0;
  int is_yes_selected;
  int is_no_selected;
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

struct FirstMarker {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct SecondMarker {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct ThirdMarker {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct FourthMarker {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct MapScreen {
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
  Quad *map_sprite;
  Quad *top_banner;
  Quad *player_marker;
  FirstMarker *first_marker;
  SecondMarker *second_marker;
  ThirdMarker *third_marker;
  FourthMarker *fourth_marker;
  int *unknown_68;
  Quad *bottom_banner;
  Quad *shade;
  int visible;
};

struct Screen5 {
  int reserved_0[123];
  LevelView *level_view;
};

struct View4 {
  int reserved_0[43];
  int *unknown_ac;
};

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

Screen *LoadingScreen_Create(Screen *);
LoadingScreen *LoadingScreen_Create2(LoadingScreen *);
int LoadingScreen_Draw(LoadingScreen *);
void LoadingScreen_FinishIfReady(LoadingScreen *);
int LoadingScreen_Render(LoadingScreen *);
void LoadingScreen_ShowTip(LoadingScreen *, int);
int LoadingScreen_Update(LoadingScreen *);
MethodOffsets2 *LoadingScreen_Destroy(LoadingScreen *, int);
MapScreen *MapScreen_Create(MapScreen *);
void MapScreen_AdvanceArrowFrame(MapScreen *);
void MapScreen_LoadMapImage(MapScreen *, unsigned int, int);
void MapScreen_Open(MapScreen *, unsigned int);
int MapScreen_Render(MapScreen *);
int MapScreen_Update(MapScreen *, int);
int *MapScreen_Destroy(MapScreen *, int);
MainMenuScreen *MainMenuScreen_Create(MainMenuScreen *);
void MainMenuScreen_ContinueGame(MainMenuScreen *);
void MainMenuScreen_Initialise(MainMenuScreen *);
int MainMenuScreen_Render(MainMenuScreen *);
int MainMenuScreen_Update(MainMenuScreen *);
MethodOffsets2 *MainMenuScreen_Destroy(MainMenuScreen *, int);
CreditsScreen *CreditsScreen_Create(CreditsScreen *);
void CreditsScreen_LoadText(CreditsScreen *);
int CreditsScreen_Render(void);
int CreditsScreen_Update(void);
MethodOffsets2 *CreditsScreen_Destroy(CreditsScreen *, int);
LogoScreen *LogoScreen_Create(LogoScreen *);
void LogoScreen_LoadImage(LogoScreen *, int);
int LogoScreen_Render(LogoScreen *);
int LogoScreen_Update(void);
MethodOffsets2 *LogoScreen_Destroy(LogoScreen *, int);
AboutScreen *AboutScreen_Create(AboutScreen *);
int AboutScreen_Render(void);
int AboutScreen_Update(void);
Screen2 *AboutScreen_Destroy(Screen2 *, int);
LevelSelectScreen *LevelSelectScreen_Create(LevelSelectScreen *);
int LevelSelectScreen_Render(void);
int LevelSelectScreen_Update(void);
MethodOffsets2 *LevelSelectScreen_Destroy(LevelSelectScreen *, int);
LoseProgressScreen *LoseProgressScreen_Create(LoseProgressScreen *);
int LoseProgressScreen_Render(LoseProgressScreen *);
int LoseProgressScreen_Update(LoseProgressScreen *);
Screen2 *LoseProgressScreen_Destroy(Screen2 *, int);
OptionsScreen *OptionsScreen_Create(OptionsScreen *);
int OptionsScreen_Render(OptionsScreen *);
int OptionsScreen_Update(OptionsScreen *);
MethodOffsets2 *OptionsScreen_Destroy(OptionsScreen *, int);
SaveBeforeExitScreen *SaveBeforeExitScreen_Create(SaveBeforeExitScreen *);
int SaveBeforeExitScreen_Render(SaveBeforeExitScreen *);
int SaveBeforeExitScreen_Update(SaveBeforeExitScreen *);
MethodOffsets2 *SaveBeforeExitScreen_Destroy(SaveBeforeExitScreen *, int);
TitleScreen *TitleScreen_Create(TitleScreen *);
int TitleScreen_Render(TitleScreen *);
int TitleScreen_Update(TitleScreen *);
MethodOffsets2 *TitleScreen_Destroy(TitleScreen *, int);
int Screen_DrawBackground(Screen3 *, int);
void Screen_ToNormalisedPoint(Vec3 *, View4 *, int, int);
int Screen_DestroyLevel(Screen5 *);
int NewGameConfirm_HandleInput(Confirm *);
int NewGameConfirm_Render(Screen *);
int SoundPromptScreen_Render(Screen *);
int SoundPromptScreen_Update(Screen *);
int ControlsScreen_Render(void);
Quad *MenuScreen_Render(Screen4 *);
int QuitConfirm_Render(Screen *);

#endif
