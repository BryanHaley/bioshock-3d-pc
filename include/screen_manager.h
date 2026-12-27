#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "common.h"

struct PlayingScreen {
  int methods;
  int reserved_4[14];
  int unknown_3c;
  int reserved_40[10];
  int basis;
  int basis_2;
  int basis_3;
  int unknown_74;
  int reserved_78[2];
  int is_waiting_for_camera;
  int reserved_84[50];
  short cutscene_frame;
  short next_cue;
  int is_cutscene_playing;
  CameraPath *camera_path;
  short actor_count;
  short end_frame;
  short cue_count;
  char reserved_15e[2];
  unsigned short cutscene_id;
  char reserved_162[2];
  Steinman **actors;
  int reserved_168[4];
  TrackEntries *cues;
  char unknown_17c[104];
  short hold_timer;
  char reserved_1e6[2];
  int is_holding;
};

struct RadioSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct LittleSisterBox {
  int reserved_0[138];
  AnimatedModel *animated_model;
};

struct ScreenManager {
  unsigned char current_screen;
  unsigned char previous_screen;
  unsigned char next_screen;
  char reserved_3[1];
  int is_changing;
  LoadingScreen *screen;
  RadioSprite *radio_sprite;
  Quad *pause_background;
  Quad *pause_overlay;
  int reserved_18;
  ResumePrompt *resume_prompt;
  LoadingScreen *loading_screen;
  Quad *backdrop;
  int fade_speed;
  short backdrop_opacity;
  short fade_step;
  Colour3 *fade_colour;
  int zero;
  int is_fading;
  int is_first_options;
  int transition_hold;
};

struct View {
  int reserved_0[55];
  int *unknown_dc;
};

struct Babyjane {
  int reserved_0[29];
  int unknown_74;
};

struct BreadOne {
  int reserved_0[29];
  int unknown_74;
};

struct BreadTwo {
  int reserved_0[29];
  int unknown_74;
};

struct SectorEight {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorTen {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorEleven {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorFourteen {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorEightAgain {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorTenAgain {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorElevenAgain {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct SectorFourteenAgain {
  int reserved_0[187];
  AnimatedModel *animated_model;
};

struct BabyjaneAgain {
  int reserved_0[29];
  int unknown_74;
};

struct PathMethods {
  int reserved_0[6];
  int update_offset;
};

struct Menu {
  int reserved_0;
  int unknown_4;
  int unknown_8;
};

struct Screens {
  int reserved_0[2];
  int *unknown_8;
  int *last_part;
  int *unknown_10;
  int *unknown_14;
  int reserved_18[2];
  int *unknown_20;
  int *unknown_24;
  int reserved_28[2];
  int unknown_30;
};

struct Block75 {
  int reserved_0[7];
  int unknown_1c;
};

struct CameraPath {
  PathMethods *path_methods;
  int reserved_4[27];
  int unknown_70;
  int unknown_74;
  int reserved_78[2];
  int unknown_80;
  int unknown_84;
  int reserved_88[2];
  int unknown_90;
  int unknown_94;
  int reserved_98[8];
  int source;
  int unknown_bc;
  int unknown_c0;
  int cached;
  int unknown_c8;
  int unknown_cc;
  int reserved_d0[3];
  Block75 *unknown_dc;
};

struct Colour3 {
  int red;
  int green;
  int blue;
  int alpha;
};

extern const char PlayingScreen_methods[];
extern const char text_lesister[];

ScreenManager *ScreenManager_Create(ScreenManager *);
void ScreenManager_CreateBackdrop(ScreenManager *);
void ScreenManager_CreatePauseSprites(ScreenManager *);
LoadingScreen *ScreenManager_CreateScreen(ScreenManager *, unsigned int);
int ScreenManager_ChangeScreen(ScreenManager *, unsigned int);
void ScreenManager_DrawSystemText(ScreenManager *, char *, int, int, int, unsigned int);
LoadingScreen *ScreenManager_GetLoadingScreen(ScreenManager *);
int ScreenManager_Render(ScreenManager *);
int ScreenManager_Update(ScreenManager *, int);
int ScreenManager_UpdateFade(ScreenManager *);
int ScreenManager_DestroyScreen(ScreenManager *, LoadingScreen *);
PlayingScreen *PlayingScreen_Create(PlayingScreen *, char *, int);
int PlayingScreen_PlayCutsceneSounds(PlayingScreen *);
int PlayingScreen_Render(PlayingScreen *);
void PlayingScreen_SpawnCutsceneBlood(PlayingScreen *);
int PlayingScreen_Update(PlayingScreen *, int);
void PlayingScreen_UpdateCutscene(PlayingScreen *);
Quad *PlayingScreen_Destroy(PlayingScreen *, int);
int *Menu_DestroyParts(Screens *, int);
int *Menu_DestroyTwoParts(Text *, int);
int View_SetValueAndRefresh(View *, int);

#endif
