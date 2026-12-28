#ifndef LEVEL_H
#define LEVEL_H

#include "common.h"
#include "collision.h"
#include "lists.h"
#include "strings.h"

class Sector {
public:
  Sector(char *name);
  virtual ~Sector();

  void Activate();
  int CollectEntities();
  void Deactivate();
  Model *LoadModel(Sector **sectors);
  int OpenDoorsFor(AnimatedEntity *visitor);
  int SetName(char *name);
  int SetVisible(int visible);
  Model *SetupSpecialMeshes();
  int Update(int elapsed);

  char name[16];
  Entity **entities;
  int entity_count;
  int entity_capacity;
  int entity_grow_by;
  int reserved_24[5];
  int visible;
  PtrList entities_2;
  PtrList doors;
  IntList neighbors;
  unsigned char neighbor_count;
  char reserved_79[3];
  int reserved_7c[125];
  BoundingBox unknown_270;
  Vec3 *player_position;
  Model *model;
  Entity *player;
  int is_active;
  int is_current;
  RevivePoint *vita_chamber;
  int unknown_300;
  int unknown_304;
  int reserved_308;
  IntList unknown_30c;
  unsigned char mode;
  char reserved_321[3];
};

struct SplicerBox {
  int reserved_0[138];
  int start_animator;
};

struct FoundEntry {
  Threat *threat;
};

struct BigDaddy2 {
  int reserved_0[29];
  int unknown_74;
  int reserved_78;
  int unknown_7c;
  int reserved_80[3];
  int unknown_8c;
  int reserved_90[114];
  int unknown_258;
  int reserved_25c[42];
  int daddy_health;
};

struct NeighbourEntry {
  Sector *sector;
};

struct Slot13 {
  Door *door;
};

struct Submarine {
  SubmarineMethods *submarine_methods;
};

struct SubmarineModel {
  int unknown_0;
  int reserved_4[80];
  int unknown_144;
};

struct SubmarineMethods {
  int reserved_0;
  int destroy_offset;
};

struct SubmarineProp {
  int reserved_0[29];
  int unknown_74;
};

struct Rubble {
  int reserved_0[31];
  int unknown_7c;
};

struct LateIndices {
  unsigned char unknown_0;
  char pad_1[11];
};

struct ObjectSlot {
  Block125 *unknown_0;
};

struct ObjectMethods {
  int reserved_0;
  int object_offset;
  int draw_offset;
};

struct Request {
  unsigned short key_number;
  char pad_2[14];
  int name_list;
  int name_list_end;
  BoundingBox *coder;
  Position9 *position;
};

struct EntityEntry {
  Entity *entity;
};

struct Slot15 {
  Block131 *unknown_0;
};

struct UsedEntry {
  NewSector *new_sector;
};

struct EntityView2 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[103];
  Vec3 *facing_vector;
  int reserved_70[8];
  int unknown_90;
  int reserved_94[2];
  int unknown_9c;
};

struct Neighbour {
  Sector *sector;
};

struct RevivePoint {
  int unknown_0;
  int chamber_y;
  int chamber_z;
  AnyData *angle_x;
  int reserved_10[2];
  int bounds[61];
};

struct Group {
  Area *area;
  TrackEntries *entries;
  int reserved_8[2];
  String unknown_10;
};

struct NewSector {
  int reserved_0[97];
  int bounds[61];
  int reserved_278[157];
  Sector **sector;
  unsigned int unknown_4f0;
  int reserved_4f4[2];
  int unknown_4fc;
};

struct Block44 {
  int reserved_0[15];
  int unknown_3c;
};

struct Block125 {
  ObjectMethods *object_methods;
  int reserved_4[28];
  int unknown_74;
};

struct Block131 {
  int reserved_0[2];
  int value;
};

struct Block151 {
  Block198 *unknown_0;
};

struct Block198 {
  char reserved_0[10];
  unsigned short unknown_a;
};

#ifdef PC
struct alignas(4) StepData {
#else
struct StepData {
#endif
  char pad_0[10];
  short unknown_a;
  short unknown_c;
};

class Level {
public:
  Level();
  ~Level();

  void StartScreenFlash(Color *color, unsigned int duration);
  void CreateFadeQuad();
  void AddActiveEntity(TriggerZone *entity);
  int ApplySectorChanges();
  BrewHelpers *ApplyTonic(unsigned int tonic);
  void ChangeState(int state, int timer);
  void CheckEntityFloor(EntityView2 *entity);
  void CheckEntityMove(Entity *entity);
  int DeactivateByName(String *name);
  int Draw();
  int DrawDownloadDebug(int unused);
  int DrawDownloadFailed(int unused);
  int DrawDownloadPrompt(int unused);
  int DrawFreeSpaceScreen(int unused);
  int DrawNoWeaponScreen();
  int DrawOverlay();
  int DrawReviveScreen();
  int DrawSpaceRequired(int unused);
  int DrawState();
  void FadeToColour(Color *colour, unsigned int duration);
  void FinishFade(int unused);
  int GetCutsceneNumber(char *file_name);
  int GetDownloadSize();
  Sprite *GetIconSprite(int icon, int size);
  int IsWorldVisible();
  int LeaveGame();
  int LoadNearbySectors();
  int LoadSoundSetting();
  int LoadStep();
  void NotifyObjectAhead(Entity *entity);
  void QueueSectorChange(AnimatedEntity *requester, Door *sector);
  AnyData *ReadAudioDiaryCount();
  BrewHelpers *RemoveTonic(unsigned int tonic);
  int Render();
  Level *RestoreSavedState();
  void ReturnToPreviousState();
  int SetMeshAnimationValue(int kind, int value, String *name);
  void SetupBabyJaneLights();
  void StartCutscene(int cutscene_id);
  StepData *StartFade(Color *colour, unsigned int frames);
  void Unload();
  void UpdateFade();
  void UpdatePhotograph();
  void UpdateSparkTrail(int reverse_only);
  int UpdateWorld(int elapsed);
  void RestoreRemaining(FileManager *files, int file);
  void LoadSavedPlayer();

  GameEngine *engine;
  SoftwareRenderer *renderer;
  int closing_new_z;
  RewardDialog *reward_dialog;
  GeneBankScreen *slot_screen;
  LootPopup *loot_window;
  PauseMenu *pause_menu;
  Camera *camera;
  Player *player;
  Hud *hud;
  LevelLoader *loader;
  CollisionWorld *collision;
  RecordTable *effects;
  HelpText *tutorial;
  unsigned char coming_back;
  char reserved_39[3];
  int unknown_3c;
  int unknown_40;
  Vec3 unknown_44;
  Shop *shop;
  EntryTable *messages;
  HintText *hints;
  unsigned char unknown_5c;
  unsigned char unknown_5d;
  char reserved_5e[2];
  int reserved_60;
  unsigned char frame;
  char reserved_65[3];
  int unknown_68;
  int reserved_6c[2];
  int level_view;
  int unknown_78;
  int is_door_tip_ready;
  int unknown_80;
  int unknown_84;
  unsigned int unknown_88;
  Block171 *unknown_8c;
  S3792 *unknown_90;
  int reserved_94[23];
  int tip_zone_min_x;
  int tip_zone_min_y;
  int tip_zone_min_z;
  int tip_zone_max_x;
  int tip_zone_max_y;
  int tip_zone_max_z;
  int fade_step;
  short fade_alpha;
  short fade_delta;
  Color *fade_position;
  int unknown_114;
  unsigned char fade_mode;
  char reserved_119[3];
  Sprite *countdown_icon;
  short countdown_seconds;
  char reserved_122[2];
  int show_countdown;
  int unknown_128;
  int is_download_debug_shown;
  int unknown_130;
  Quad *fade_quad;
  int unknown_138;
  int sectors_changed;
  int is_sector_change_pending;
  NewSector *new_sector;
  int unknown_148;
  int has_health_upgrade;
  int has_eve_upgrade;
  int unknown_154;
  int unknown_158;
  int unknown_15c;
  int reserved_160[2];
  char reserved_168[2];
  unsigned char difficulty_step;
  unsigned char unknown_16b;
  unsigned char tonics_collected;
  char reserved_16d[3];
  int reserved_170;
  int is_pistol_ammo_tip_shown;
  int is_machine_gun_ammo_tip_shown;
  int is_shotgun_ammo_tip_shown;
  int reserved_180;
  char message_text[32];
  Threat **threat;
  int count;
  int reserved_1ac[15];
  int can_override;
  int unknown_1ec;
  HackingGame *hacking;
  int unknown_1f4;
  Level *level_view_2;
  int trail_timer;
  Vec3 trail_position;
  short trail_index;
  short trail_forward_index;
  short trail_start_index;
  char reserved_212[2];
  OilSlick *trail_source;
  int is_bonus_tip_shown;
  unsigned char state;
  unsigned char previous_state;
  char reserved_21e[2];
  int saved_state_timer;
  int state_timer;
  Cutscene *dialog;
  int cutscene_active;
  RevivePoint *revive_point;
  Spot *spot_2;
  NavGraph *nav_graph;
  Pathfinder *pathfinder;
  PtrList pending_sector_list;
  int unknown_254;
  NewSector **pending_sectors;
  int pending_sector_count;
  int capacity;
  int unknown_264;
  Sprite *overlay;
  Sprite *quad;
  Sprite *quad_2;
  unsigned char dialog_part;
  char reserved_275[3];
  unsigned char unknown_278;
  unsigned char sisters_rescued;
  unsigned char sisters_harvested;
  signed char total_rescued;
  unsigned char total_harvested;
  unsigned char little_sister_count;
  char reserved_27e[2];
  int is_choice_tip_shown;
  OwnedList *owned_list;
  int tonic_total;
  signed char cutscene_shown;
  signed char second_cutscene_shown;
  char reserved_28e[2];
  int reserved_290;
  unsigned char unknown_294;
  char reserved_295[2];
  unsigned char flag;
  GameValues *values;
  int is_first_choice;
  int is_second_choice;
  PtrList props;
  TriggerSounds *coder;
  int unknown_2bc;
  EventSender *event_sender;
  Camera *cutscene_camera;
  Checkpoints *checkpoints;
  int unknown_2cc;
  int is_part_finished;
  int photograph_timer;
  int draw_mode;
};

#ifdef PC
struct alignas(4) Step {
#else
struct Step {
#endif
  char pad_0[10];
  short unknown_a;
  short unknown_c;
};

#ifndef PC
extern const char IntList_methods[];
extern const char List14_methods[];
extern const char Sector_methods[];
extern const unsigned int table_42;
extern const int table_43;
extern const char blank_log_text[];
extern const char download_size_defaults[];
extern const char download_request_defaults[];
extern const char download_title_defaults[];
extern const char download_text_defaults[];
extern const char download_name_format[];
extern const char empty_text_5[];
#endif

int Level_Update(Level *, int, int);

#endif
