#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "lists.h"

class World {
public:
  World();
  virtual ~World();

  PtrList list;
  PtrList list_2;
  ModelList list_3;
  ModelList list_4;
  PtrList list_5;
  PtrList list_6;
  PtrList list_7;
  short unknown_90;
  char reserved_92[2];
};

class GameBase : public World {
public:
  GameBase();
  virtual ~GameBase();

  int reserved_94;
  PtrList *dispatcher;
  TriggerSounds *collision;
};

class GameValues {
public:
  GameValues();
  virtual ~GameValues() {}

  void Load();

  char reserved_4[1];
  unsigned char unknown_5;
  unsigned char unknown_6;
  unsigned char unknown_7;
  unsigned char unknown_8;
  unsigned char unknown_9;
  unsigned char unknown_a;
  unsigned char unknown_b;
  unsigned char unknown_c;
  unsigned char unknown_d;
  unsigned char unknown_e;
  char reserved_f[1];
  unsigned char unknown_10;
  char reserved_11[3];
  unsigned char thuggish_stunned_damage_multiplier;
  unsigned char thuggish_melee_damage;
  char reserved_16[2];
  char reserved_18[2];
  unsigned char unknown_1a;
  unsigned char unknown_1b;
  unsigned char unknown_1c;
  unsigned char unknown_1d;
  unsigned char unknown_1e;
  unsigned char unknown_1f;
  unsigned char unknown_20;
  unsigned char unknown_21;
  unsigned char unknown_22;
  unsigned char unknown_23;
  char reserved_24[1];
  unsigned char unknown_25;
  char reserved_26[2];
  char reserved_28[1];
  unsigned char stunned_damage_multiplier;
  char reserved_2a[2];
  char reserved_2c[3];
  unsigned char unknown_2f;
  int reserved_30[3];
  char reserved_3c[3];
  unsigned char unknown_3f;
  int reserved_40;
  unsigned char unknown_44;
  unsigned char unknown_45;
  unsigned char unknown_46;
  unsigned char unknown_47;
  unsigned char unknown_48;
  unsigned char unknown_49;
  unsigned char unknown_4a;
  unsigned char unknown_4b;
  unsigned char unknown_4c;
  unsigned char unknown_4d;
  char reserved_4e[2];
  char reserved_50[3];
  unsigned char big_daddy_stunned_damage_multiplier;
  char reserved_54[2];
  unsigned char big_daddy_gun_damage;
  unsigned char big_daddy_projectile_damage;
  char reserved_58[1];
  unsigned char unknown_59;
  unsigned char unknown_5a;
  unsigned char unknown_5b;
  unsigned char unknown_5c;
  unsigned char unknown_5d;
  unsigned char unknown_5e;
  unsigned char unknown_5f;
  unsigned char unknown_60;
  unsigned char unknown_61;
  unsigned char unknown_62;
  char reserved_63[1];
  unsigned char unknown_64;
  char reserved_65[3];
  int reserved_68;
  char reserved_6c[2];
  unsigned char unknown_6e;
  unsigned char unknown_6f;
  unsigned char unknown_70;
  unsigned char unknown_71;
  unsigned char unknown_72;
  unsigned char unknown_73;
  unsigned char unknown_74;
  unsigned char unknown_75;
  unsigned char unknown_76;
  unsigned char unknown_77;
  int reserved_78[2];
  char reserved_80[3];
  unsigned char unknown_83;
  unsigned char unknown_84;
  unsigned char unknown_85;
  unsigned char unknown_86;
  unsigned char unknown_87;
  unsigned char unknown_88;
  unsigned char unknown_89;
  unsigned char unknown_8a;
  unsigned char unknown_8b;
  unsigned char unknown_8c;
  char reserved_8d[1];
  unsigned char unknown_8e;
  char reserved_8f[1];
  int reserved_90[2];
  unsigned char unknown_98;
  unsigned char unknown_99;
  unsigned char unknown_9a;
  unsigned char unknown_9b;
  unsigned char unknown_9c;
  unsigned char unknown_9d;
  unsigned char unknown_9e;
  unsigned char unknown_9f;
  unsigned char unknown_a0;
  unsigned char unknown_a1;
  char reserved_a2[1];
  unsigned char unknown_a3;
  char reserved_a4[3];
  unsigned char steinman_stunned_damage_multiplier;
  unsigned char steinman_gun_damage;
  char reserved_a9[3];
  char reserved_ac[1];
  unsigned char unknown_ad;
  unsigned char unknown_ae;
  unsigned char unknown_af;
  unsigned char unknown_b0;
  unsigned char unknown_b1;
  unsigned char unknown_b2;
  unsigned char unknown_b3;
  unsigned char unknown_b4;
  unsigned char unknown_b5;
  unsigned char unknown_b6;
  char reserved_b7[1];
  int reserved_b8;
  char reserved_bc[1];
  unsigned char unknown_bd;
  char reserved_be[2];
  char reserved_c0[2];
  unsigned char max_health;
  unsigned char max_health_upgraded;
  signed char max_first_aid_kits;
  unsigned char max_eve;
  unsigned char max_eve_upgraded;
  signed char max_eve_hypos;
  int reserved_c8;
  char reserved_cc[2];
  unsigned char unknown_ce;
  unsigned char unknown_cf;
  unsigned char unknown_d0;
  char reserved_d1[3];
  unsigned char unknown_d4;
  unsigned char shock_tonic_damage;
  unsigned char unknown_d6;
  char reserved_d7[1];
  unsigned char unknown_d8;
  unsigned char unknown_d9;
  signed char unknown_da;
  signed char unknown_db;
  unsigned char unknown_dc;
  char reserved_dd[1];
  unsigned char harvest_adam;
  unsigned char rescue_adam;
  char reserved_e0[1];
  unsigned char unknown_e1;
  unsigned char unknown_e2;
  char reserved_e3[1];
  char reserved_e4[1];
  unsigned char large_hypo_amount;
  unsigned char small_hypo_amount;
  unsigned char meal_health_amount;
  unsigned char meal_eve_amount;
  unsigned char drink_health_amount;
  unsigned char medium_hypo_amount;
  char reserved_eb[1];
  unsigned char pistol_ammo_pickup;
  unsigned char pistol_ammo_max;
  unsigned char pistol_special_ammo_max;
  unsigned char pistol_piercing_ammo_max;
  signed char unknown_f0;
  unsigned char machine_gun_ammo_pickup;
  unsigned char machine_gun_ammo_max;
  unsigned char max_machine_gun_ammo_3;
  unsigned char max_machine_gun_ammo_2;
  signed char unknown_f5;
  unsigned char shotgun_ammo_pickup;
  unsigned char shotgun_ammo_max;
  unsigned char shotgun_second_ammo_max;
  unsigned char shotgun_third_ammo_max;
  signed char unknown_fa;
  unsigned char grenade_ammo_pickup;
  unsigned char grenade_ammo_max;
  signed char grenade_clip_size;
  unsigned char plasmid_eve_cost;
  char reserved_ff[1];
  signed char unknown_100;
  char reserved_101[1];
  signed char dialog_rumble;
  unsigned char hazard_damage;
};

struct List6 {
  int methods;
  int result;
};

class BioshockGame : public GameBase {
public:
  BioshockGame();
  virtual ~BioshockGame();

  void DeleteEmptyDataFiles();

  int reserved_a0[69];
  int unknown_1b4;
  unsigned char state;
  unsigned char previous_state;
  char reserved_1ba[2];
  int is_sound_on;
  int disabled;
  ScreenManager *screens;
  InputManager *input;
  GameEngine *engine;
  SoftwareRenderer *renderer;
  ResourceManager *resources;
  int unknown_1d8;
  int unknown_1dc;
  SoundPlayer *sound;
  Block66 *unknown_1e4;
  App *app;
  Level *level;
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
  int needs_cleanup;
  unsigned short current_level;
  char reserved_226[2];
  int unknown_228;
  int unknown_22c;
  unsigned char unknown_230;
  char reserved_231[3];
  SaveGame *save;
  int second_start_time;
  int reserved_23c;
  int current_time;
  int elapsed_time;
  int frame_count;
  unsigned char target_frame_rate;
  char reserved_24d[3];
  int frame_rate;
  int unknown_254;
  int unknown_258;
  short *pressed_keys;
  int pressed_key_count;
  int pressed_key_capacity;
  int pressed_key_growth;
  int unknown_26c;
  short text_diary_total;
  char reserved_272[2];
  DownloadManager *downloads;
  int is_out_of_space;
  char password[100];
  int has_password;
  int unknown_2e4;
  int reserved_2e8;
};

class Game : public BioshockGame {
public:
  Game(GameEngine *engine);
  virtual ~Game();

  int CheckSaveSpace();
  int ClearInput();
  void ClearPauseOverride();
  int ContinueLoading();
  void DrawPassword();
  Entity *FindEntityById(int id);
  Entity *FindEntityByName(char *name);
  Sector *FindSectorByName(char *name);
  Sector *FindSectorOfObject(Machine *object);
  void Initialise();
  int Interrupt(int event, GameEngine *word_param, int long_param);
  int IsEntityInWater(Entity *entity);
  int IsPauseBlocked();
  int IsPointInWater(Vec3 *point);
  int QueueKeyRelease(int key);
  void Quit();
  void ReleaseQueuedKeys();
  void RestorePreviousState();
  void SetPauseOverride();
  void SetState(int new_state);
  void SetStateFlag(int value);
  int ShouldSkipFrame();
  int ShowInsufficientSpace();
  int Tick();
  int UpdateLoading(int load_step);
  int HasFreeSpace(unsigned int bytes_needed);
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

struct Block164 {
  int reserved_0;
  Function callback;
};

#ifndef PC
extern const char GameBase_methods[];
extern const char GameValues_methods[];
extern const char World_methods[];
extern const char KeyList_methods[];
extern const char PtrList_methods[];
extern const char Game_methods[];
extern const char BioshockGame_methods[];
extern const char table_62[];
extern const char table_63[];
#endif

void Game_CheckEntityCollisions(int);
int GetBalanceValue(int, unsigned int);

#endif
