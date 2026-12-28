#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "common.h"
#include "entity.h"

class PlayingScreen : public Entity {
public:
  PlayingScreen(char *script_name, int is_waiting);
  virtual ~PlayingScreen();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  int PlayCutsceneSounds();
  void SpawnCutsceneBlood();
  void UpdateCutscene();

  Vec3 unknown_140;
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
  Actors **actors;
  char owns_text[16];
  Steps2 *steps;
  char file_name[1];
  char reserved_17d[3];
  int reserved_180;
  Vec3 unknown_184;
  int reserved_190[21];
  short hold_timer;
  char reserved_1e6[2];
  int is_holding;
  int reserved_1ec[9];
};

struct LittleSisterBox {
  int reserved_0[138];
  AnimatedModel *animated_model;
};

class ScreenManager {
public:
  ScreenManager();

  void CreateBackdrop();
  void CreatePauseSprites();
  Screen *CreateScreen(unsigned int screen_id);
  int ChangeScreen(unsigned int screen_id);
  void DrawSystemText(char *text, int x, int y, int is_centred, unsigned int colour_index);
  Screen *GetLoadingScreen();
  int Render();
  int Update(int elapsed);
  void UpdateFade();
  int DestroyScreen(Screen *screen);
  void DestroyParts(int should_free);

  unsigned char current_screen;
  unsigned char previous_screen;
  unsigned char next_screen;
  char reserved_3[1];
  int is_changing;
  Screen *screen;
  Sprite *radio_sprite;
  Sprite *pause_background;
  Sprite *pause_overlay;
  int reserved_18;
  ResumePrompt *resume_prompt;
  Screen *loading_screen;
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

#ifndef PC
extern const char PlayingScreen_methods[];
extern const char text_lesister[];
#endif

#endif
