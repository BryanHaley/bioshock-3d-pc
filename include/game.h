#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "level.h"
#include "lists.h"
#include "splicers.h"

struct GameBase {
  int methods;
  int reserved_4[35];
  short unknown_90;
  char reserved_92[6];
  PtrList *pending;
  BoundingBox *collision;
};

struct GameValues {
  int methods;
  int reserved_4[48];
};

struct Object {
  int methods;
  int unknown_4;
};

struct World {
  int methods;
  List20 list;
  List20 list_2;
  List21 list_3;
  List21 list_4;
  List20 list_5;
  List20 list_6;
  List20 list_7;
};

struct List4 {
  int methods;
  int result;
};

struct List6 {
  int methods;
  int result;
};

struct Game {
  int methods;
  int reserved_4;
  Entity **entities;
  unsigned int entity_count;
  int reserved_10[2];
  PendingSectorList pending_sector_list;
  Sectors sectors;
  Sectors water_sectors;
  PendingSectorList entities_in_water;
  PendingSectorList pending_sector_list_2;
  int reserved_7c[2];
  int unknown_84;
  int reserved_88[2];
  short unknown_90;
  char reserved_92[6];
  int dispatcher;
  int reserved_9c[70];
  int unknown_1b4;
  unsigned char state;
  unsigned char previous_state;
  char reserved_1ba[2];
  int is_sound_on;
  int disabled;
  ScreenManager *screens;
  int *input;
  Engine *engine;
  SoftwareRenderer *renderer;
  ResourceManager *resources;
  int reserved_1d8[2];
  SoundPlayer *sound;
  int reserved_1e4[2];
  LevelView *level;
  Font *small_font;
  Font *large_font;
  Font *medium_font;
  TextDrawer *text;
  int reserved_200;
  short radio_message_count;
  short audio_diary_count;
  int reserved_208;
  int quit_to_menu;
  int is_paused;
  int reserved_214[2];
  int level_number;
  int is_loading_save;
  unsigned short current_level;
  char reserved_226[2];
  int unknown_228;
  int unknown_22c;
  unsigned char unknown_230;
  char reserved_231[3];
  SaveGame *save;
  int reserved_238[5];
  unsigned char value;
  char reserved_24d[15];
  short *pressed_keys;
  int pressed_key_count;
  int pressed_key_capacity;
  int pressed_key_growth;
  int reserved_26c;
  short text_diary_total;
  char reserved_272[2];
  DownloadManager *downloads;
  int is_out_of_space;
  char password[100];
  int has_password;
  int unknown_2e4;
};

struct BioshockGame {
  int methods;
  int reserved_4[109];
  unsigned char state;
  char reserved_1b9[11];
  Screens *screens;
  int *input;
  Engine *engine;
  LevelView *renderer;
  ResourceManager *resources;
  int unknown_1d8;
  int unknown_1dc;
  int *sound;
  Block66 *unknown_1e4;
  App *app;
  LevelView *level;
  SmallFont *small_font;
  SmallFont *large_font;
  SmallFont *medium_font;
  Text *text;
  char reserved_200[6];
  short unknown_206;
  int reserved_208[5];
  int level_number;
  int reserved_220[4];
  unsigned char unknown_230;
  char reserved_231[3];
  int save;
  int reserved_238[8];
  int unknown_258;
  int pressed_keys;
  int pressed_key_count;
  int pressed_key_capacity;
  int pressed_key_growth;
  int reserved_26c[2];
  int *downloads;
  int skip_save;
};

struct Game3 {
  int reserved_0[113];
  ScreenManager *screen_manager;
  int reserved_1c8[6];
  SoundPlayer *sound_player;
  int reserved_1e4[2];
  LevelView *level_view;
  AnyData *angle_x;
  AnyData *angle_x_2;
  AnyData *angle_x_3;
  TextDrawer *text_drawer;
  int reserved_200[13];
  Save *save;
  int unknown_238;
  int reserved_23c[4];
  unsigned char unknown_24c;
  char reserved_24d[31];
  int unknown_26c;
  short unknown_270;
  char reserved_272[2];
  DownloadManager *download_manager;
  int unknown_278;
};

struct Game4 {
  int reserved_0[115];
  Block93 *unknown_1cc;
  int reserved_1d0[42];
  int unknown_278;
};

struct EntityView4 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[115];
  int unknown_78;
  int reserved_7c[7];
  unsigned char sector_index;
  char reserved_99[407];
  int unknown_230;
};

struct Trap {
  int reserved_0[2];
  short unknown_8;
};

struct Entry6 {
  int reserved_0[40];
  int unknown_a0;
  int unknown_a4;
};

struct Block33 {
  Block164 *unknown_0;
};

struct Block66 {
  MethodOffsets *methods;
};

struct Block93 {
  int reserved_0[2];
  int *unknown_8;
};

struct Block164 {
  int reserved_0;
  Function callback;
};

struct Game2 {
  int reserved_0[113];
  ScreenManager *screens;
  int reserved_1c8[2];
  int *renderer;
  int reserved_1d4[6];
  LevelView *level;
  int reserved_1f0[12];
  int needs_cleanup;
  int reserved_224[5];
  int second_start_time;
  int reserved_23c;
  int current_time;
  int elapsed_time;
  int frame_count;
  unsigned char target_frame_rate;
  char reserved_24d[3];
  int frame_rate;
  int unknown_254;
};

struct Game7 {
  int reserved_0[123];
  LevelView2 *level_view;
};

extern const char GameBase_methods[];
extern const char GameValues_methods[];
extern const char World_methods[];
extern const char KeyList_methods[];
extern const char PtrList_methods[];
extern const char Game_methods[];
extern const char BioshockGame_methods[];
extern const char table_62[];
extern const char table_63[];

Game *Game_Create(Game *, Engine *);
void Game_CheckEntityCollisions(int);
int Game_CheckSaveSpace(Game4 *);
int Game_ClearInput(Game *);
void Game_ClearPauseOverride(Game *);
int Game_ContinueLoading(Game7 *);
void Game_DeleteEmptyDataFiles(BioshockGame *);
void Game_DrawPassword(Game *);
Entity *Game_FindEntityById(Game *, int);
Entity *Game_FindEntityByName(Game *, char *);
Sector *Game_FindSectorByName(Game *, char *);
Sector *Game_FindSectorOfObject(Game *, SecurityDeviceBase *);
void Game_Initialise(Game3 *);
int Game_Interrupt(Game *, int, Engine *, int);
int Game_IsEntityInWater(Game *, EntityView4 *);
int Game_IsPauseBlocked(Game *);
int Game_IsPointInWater(Game *, Vec3 *);
int Game_QueueKeyRelease(Game *, int);
void Game_Quit(Game *);
void Game_ReleaseQueuedKeys(Game *);
void Game_RestorePreviousState(Game *);
void Game_SetPauseOverride(Game *);
void Game_SetState(GameState *, int);
void Game_SetStateFlag(Game *, int);
int Game_ShouldSkipFrame(Game2 *);
int Game_ShowInsufficientSpace(Game *);
int Game_Tick(Game *);
int Game_UpdateLoading(Game2 *, int);
int Game_Destroy(Game *, int);
void Object_DoNothing(void);
int Object_ReturnTrue(void);
int Object_ReturnTrue2(void);
BioshockGame *BioshockGame_Create(BioshockGame *);
int BioshockGame_Destroy(BioshockGame *, int);
GameBase *GameBase_Create(GameBase *);
int GameBase_Destroy(GameBase *, int);
GameValues *GameValues_Create(GameValues *);
void GameValues_Load(GameValues *);
World *World_Create(World *);
int World_Destroy(World *, int);
int GetBalanceValue(int, unsigned int);
void Trap_ResetDelay(Trap *, int);

#endif
