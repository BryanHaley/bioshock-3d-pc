#ifndef LEVEL_H
#define LEVEL_H

#include "common.h"
#include "splicers.h"

struct Sectors {
  int reserved_0;
  Sector **items;
  int count;
  int capacity;
  int growth;
};

struct Sector {
  int *triangle_count;
  char name[16];
  Entity **entities;
  int entity_count;
  int entity_capacity;
  int entity_grow_by;
  int reserved_24[5];
  int visible;
  PendingSectorList entities_2;
  PendingSectorList doors;
  Sectors neighbors;
  unsigned char neighbor_count;
  char reserved_79[75];
  int *entity;
  int count;
  int capacity;
  int unknown_d0;
  int reserved_d4[133];
  Vec3 *player_position;
  LevelView *model;
  Entity *player;
  int is_active;
  int is_current;
  RevivePoint *vita_chamber;
  int unknown_300;
  int unknown_304;
  int reserved_308;
  int unknown_30c;
  int *nav_nodes;
  int nav_node_count;
  int nav_node_capacity;
  int nav_node_growth;
  unsigned char mode;
  char reserved_321[3];
};

struct LevelView {
  Engine *engine;
  SoftwareRenderer *renderer;
  int closing_new_z;
  RewardDialog *reward_dialog;
  SlotScreen *slot_screen;
  LootWindow *loot_window;
  PauseMenu *pause_menu;
  Camera *camera;
  Player *player;
  Hud *hud;
  LevelLoader *loader;
  CollisionWorld *collision;
  Effects *effects;
  TutorialBox *tutorial;
  unsigned char coming_back;
  char reserved_39[3];
  int unknown_3c;
  int unknown_40;
  int unknown_44;
  int unknown_48;
  int load_step;
  Shop *shop;
  PickupMessages *messages;
  HintText *hints;
  int reserved_5c[2];
  unsigned char frame;
  char reserved_65[3];
  int unknown_68;
  int reserved_6c[2];
  int unknown_74;
  int reserved_78;
  int is_door_tip_ready;
  int unknown_80;
  int unknown_84;
  unsigned int unknown_88;
  Block171 *unknown_8c;
  S3792 *unknown_90;
  int reserved_94[4];
  int resource_count;
  int reserved_a8[18];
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
  int countdown_icon;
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
  char reserved_160[10];
  unsigned char difficulty_step;
  unsigned char unknown_16b;
  unsigned char tonics_collected;
  char reserved_16d[7];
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
  LevelView *level_view;
  int trail_timer;
  Vec3 trail_position;
  short trail_index;
  short trail_forward_index;
  short trail_start_index;
  char reserved_212[2];
  Entity *trail_source;
  int is_bonus_tip_shown;
  unsigned char state;
  unsigned char previous_state;
  char reserved_21e[2];
  int saved_state_timer;
  int state_timer;
  Cutscene *dialog;
  int reserved_22c;
  RevivePoint *revive_point;
  int block;
  int *nav_graph;
  Pathfinder *pathfinder;
  PendingSectorList pending_sector_list;
  int unknown_254;
  NewSector **pending_sectors;
  int pending_sector_count;
  int capacity;
  int unknown_264;
  Quad *overlay;
  int *unknown_26c;
  int *unknown_270;
  unsigned char dialog_part;
  char reserved_275[3];
  signed char unknown_278;
  unsigned char sisters_rescued;
  unsigned char sisters_harvested;
  signed char total_rescued;
  unsigned char total_harvested;
  unsigned char little_sister_count;
  char reserved_27e[2];
  int is_choice_tip_shown;
  OwnedList *owned_list;
  int tonic_total;
  int reserved_28c[2];
  unsigned char unknown_294;
  char reserved_295[2];
  unsigned char flag;
  BalanceValues *values;
  int is_first_choice;
  int is_second_choice;
  PendingSectorList props;
  int scratch_buffer;
  int unknown_2bc;
  EventSender *event_sender;
  Camera *cutscene_camera;
  Checkpoints *checkpoints;
  int unknown_2cc;
  int is_part_finished;
  int unknown_2d4;
  int draw_mode;
};

struct LevelView2 {
  Engine *engine;
  SoftwareRenderer *software_renderer;
  unsigned char unknown_8;
  char reserved_9[11];
  Popup *popup;
  PauseMenu *pause_menu;
  int *unknown_1c;
  Player *player;
  Hud *hud;
  LevelLoader *loader;
  Collision *collision;
  PlasmidEffects *plasmid_effects;
  HelpText2 *help_text;
  int reserved_38[5];
  int load_step;
  Shop *shop;
  Table *table;
  int reserved_58;
  unsigned char unknown_5c;
  unsigned char unknown_5d;
  char reserved_5e[22];
  LevelView *level_view;
  int unknown_78;
  int unknown_7c;
  int unknown_80;
  int unknown_84;
  int unknown_88;
  int unknown_8c;
  int reserved_90[31];
  short unknown_10c;
  char reserved_10e[46];
  int unknown_13c;
  int reserved_140[2];
  int unknown_148;
  int unknown_14c;
  int unknown_150;
  int unknown_154;
  char reserved_158[18];
  signed char unknown_16a;
  char reserved_16b[1];
  unsigned char unknown_16c;
  char reserved_16d[7];
  int unknown_174;
  int unknown_178;
  int unknown_17c;
  int reserved_180;
  char unknown_184[104];
  int unknown_1ec;
  HackingGame *hacking_game;
  int reserved_1f4[2];
  int unknown_1fc;
  int reserved_200[5];
  int unknown_214;
  int unknown_218;
  unsigned char unknown_21c;
  char reserved_21d[11];
  Cutscene *cutscene;
  int reserved_22c;
  Spot *spot;
  Spot *spot_2;
  NavGraph *nav_graph;
  Pathfinder *pathfinder;
  int reserved_240[10];
  SisterSprite2 *sister_sprite;
  int reserved_26c[3];
  unsigned char unknown_278;
  signed char unknown_279;
  signed char unknown_27a;
  unsigned char unknown_27b;
  unsigned char unknown_27c;
  unsigned char unknown_27d;
  char reserved_27e[2];
  int unknown_280;
  OwnedList *owned_list;
  int unknown_288;
  signed char cutscene_shown;
  signed char second_cutscene_shown;
  char reserved_28e[9];
  unsigned char unknown_297;
  GameValues *game_values;
  int reserved_29c[4];
  int unknown_2ac;
  int reserved_2b0[2];
  BoundingBox *coder;
  int reserved_2bc;
  int unknown_2c0;
  int reserved_2c4;
  BoundingBox *coder_2;
  int unknown_2cc;
};

struct SplicerBox {
  int reserved_0[138];
  int start_animator;
};

struct SisterSprite2 {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int unknown_ec;
  int unknown_f0;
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

struct LevelView3 {
  int reserved_0[6];
  PauseMenu *pause_menu;
  int reserved_1c;
  Entity *unknown_20;
  int reserved_24[172];
  int photograph_timer;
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
  Bounds2 bounds;
};

struct Game6 {
  int reserved_0[115];
  Block50 *unknown_1cc;
};

struct Group {
  Area *area;
  TrackEntries *entries;
  int reserved_8[2];
  String unknown_10;
};

struct NewSector {
  int reserved_0[97];
  Bounds2 bounds;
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

struct Block73 {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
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

struct LevelView4 {
  int reserved_0[66];
  Step *step;
  short unknown_10c;
  short unknown_10e;
  Vec3 *offset;
  int reserved_114;
  unsigned char unknown_118;
  char reserved_119[27];
  Block73 *unknown_134;
};

struct Step {
  char pad_0[10];
  short unknown_a;
  short unknown_c;
};

struct LevelView6 {
  int reserved_0[138];
  Cutscene *cutscene;
  int cutscene_active;
  int reserved_230[17];
  unsigned char cutscene_id;
  char reserved_275[27];
};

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

LevelView *Level_Create(LevelView *);
void Level_CreateFadeQuad(LevelView *);
void Level_AddActiveEntity(LevelView *, Entity *);
int Level_ApplySectorChanges(LevelView *);
BrewHelpers *Level_ApplyTonic(LevelView2 *, unsigned int);
void Level_ChangeState(LevelView *, int, int);
void Level_CheckEntityFloor(LevelView *, EntityView2 *);
void Level_CheckEntityMove(LevelView *, Entity *);
int Level_DeactivateByName(LevelView *, String *);
int Level_Draw(LevelView *);
int Level_DrawDownloadDebug(LevelView *, int);
int Level_DrawDownloadFailed(LevelView *, int);
int Level_DrawDownloadPrompt(LevelView *, int);
int Level_DrawFreeSpaceScreen(LevelView *, int);
int Level_DrawNoWeaponScreen(LevelView *);
int Level_DrawOverlay(LevelView *);
int Level_DrawReviveScreen(LevelView *);
int Level_DrawSpaceRequired(LevelView *, int);
int Level_DrawState(LevelView *);
void Level_FadeToColour(LevelView *, Color *, unsigned int);
void Level_FinishFade(LevelView *, int);
int Level_GetCutsceneNumber(LevelView *, char *);
int Level_GetDownloadSize(LevelView *);
Quad *Level_GetIconSprite(LevelIcons *, int, int);
int Level_IsWorldVisible(LevelView *);
int Level_LeaveGame(LevelView *);
int Level_LoadNearbySectors(LevelView *);
int Level_LoadSoundSetting(LevelView *);
int Level_LoadStep(LevelView2 *);
void Level_NotifyObjectAhead(LevelView *, Entity *);
int Level_OpenPrompt(LevelView *, int, int);
void Level_QueueSectorChange(LevelView *, Opener *, Door *);
AnyData *Level_ReadAudioDiaryCount(LevelView2 *);
BrewHelpers *Level_RemoveTonic(LevelView2 *, unsigned int);
int Level_Render(LevelView *);
LevelView *Level_RestoreSavedState(LevelView2 *);
void Level_RestoreRemaining(LevelView2 *, int *, int);
void Level_ReturnToPreviousState(LevelView *);
int Level_SetMeshAnimationValue(LevelView *, int, int, String *);
void Level_SetupBabyJaneLights(LevelView2 *);
void Level_StartCutscene(LevelView6 *, int);
Step *Level_StartFade(LevelView4 *, Color *, unsigned int);
void Level_Unload(LevelView *);
int Level_Update(LevelView *, int, int);
int Level_UpdateFade(LevelView *);
void Level_UpdatePhotograph(LevelView3 *);
void Level_UpdateSparkTrail(LevelView *, int);
int Level_UpdateWorld(LevelView *, int);
void Level_Destroy(LevelView *, int);
Sector *Sector_Create(Sector *, char *);
void Sector_Activate(Sector *);
int Sector_AddEntity(Sector *, int);
int Sector_CollectEntities(Sector *);
void Sector_Deactivate(Sector *);
LevelView *Sector_LoadModel(Sector *, Sector **);
int Sector_OpenDoorsFor(Sector *, Visitor *);
int Sector_SetName(Sector *, char *);
int Sector_SetVisible(Sector *, int);
LevelView *Sector_SetupSpecialMeshes(Sector *);
int Sector_Update(Sector *, int);
int Sector_Destroy(Sector *, int);

#endif
