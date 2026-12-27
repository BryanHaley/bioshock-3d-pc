#ifndef TURRET_H
#define TURRET_H

#include "common.h"

struct Turret {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[5];
  int is_moving;
  int reserved_58[4];
  int position;
  int right;
  int facing;
  int is_solid;
  int is_dead;
  int is_active_2;
  int reserved_80;
  int is_stunned;
  int reserved_88[2];
  char *height;
  int reserved_94[3];
  int radius;
  int reserved_a4[38];
  int is_hidden;
  AnimatedModel *model;
  PlayerView25 *player_view;
  unsigned char unknown_148;
  unsigned char hack_status;
  unsigned char unknown_14a;
  char reserved_14b[5];
  short health;
  char reserved_152[2];
  int unknown_154;
  short pending_damage;
  char reserved_15a[2];
  int unknown_15c;
  int reserved_160;
  int unknown_164;
  int unknown_168;
  int unknown_16c;
  int reserved_170[3];
  Vec3 offset;
  short unknown_188;
  char reserved_18a[102];
  char action_text[40];
  char label_text[40];
  int has_action_text;
  int has_label_text;
  int is_in_reach;
  signed char unknown_24c;
  char reserved_24d[3];
  short unknown_250;
  char reserved_252[2];
  short unknown_254;
  char reserved_256[2];
  short unknown_258;
  short unknown_25a;
  short unknown_25c;
  char reserved_25e[122];
  Entity *target;
  int reserved_2dc[3];
  int unknown_2e8;
  int reserved_2ec[7];
  int unknown_308;
  int reserved_30c[4];
  Turret *turret;
  int unknown_320;
  char reserved_324[2];
  unsigned short unknown_326;
  char reserved_328[6];
  unsigned short unknown_32e;
  char reserved_330[6];
  unsigned short unknown_336;
  int reserved_338;
  int unknown_33c;
  int unknown_340;
  int unknown_344;
  int unknown_348;
  int reserved_34c;
  short unknown_350;
  char reserved_352[14];
  Model *base_model;
  Model *blast_model;
  TurretStateMachine *state_machine;
  TurretState *turret_state;
  TurretState *turret_state_2;
  TurretState *turret_state_3;
  TurretState *turret_state_4;
  TurretState *turret_state_5;
  HackState *hack_state;
  HackedState *hacked_state;
  PlayerView25 *player;
  int unknown_38c;
  int unknown_390;
  unsigned char unknown_394;
  char reserved_395[3];
};

struct AlertHandlers {
  int unknown_0;
  int unknown_4;
};

struct HackState {
  int reserved_0[2];
  int unknown_8;
};

struct HackHandlers {
  int unknown_0;
  int unknown_4;
};

struct HackedState {
  int reserved_0[2];
  int unknown_8;
};

struct HackedHandlers {
  int unknown_0;
  int unknown_4;
};

struct LastLink {
  TurretState *turret_state;
  int reserved_4[2];
  TurretState *turret_state_2;
};

struct Device {
  int reserved_0[182];
  int *unknown_2d8;
  int reserved_2dc[35];
  int zero;
};

struct Viewer {
  int reserved_0[28];
  Vec3 *facing_source;
  int reserved_74[51];
  AnimatedModel *animated_model;
  int reserved_144[95];
  int unknown_2c0;
  int unknown_2c4;
  int unknown_2c8;
  int unknown_2cc;
  int unknown_2d0;
  int unknown_2d4;
  int *target;
  int reserved_2dc[3];
  int sees_target;
};

struct Turret4 {
  int reserved_0[80];
  Block133 *unknown_140;
  int reserved_144[132];
  int unknown_354;
  int unknown_358;
  int unknown_35c;
  int *unknown_360;
};

struct Device2 {
  int reserved_0[80];
  AnimatedModel *animated_model;
  int reserved_144[4];
  int unknown_154;
  int reserved_158[138];
  int unknown_380;
};

struct Turret2 {
  int reserved_0[80];
  AnimatedModel *animated_model;
  int reserved_144[4];
  int unknown_154;
};

struct Slot22 {
  int reserved_0[219];
  TurretState *turret_state;
};

struct SecurityDevice {
  int reserved_0[15];
  int unknown_3c;
  int unknown_40;
  int reserved_44[12];
  int unknown_74;
  int is_disabled;
  int unknown_7c;
  int reserved_80;
  int unknown_84;
  int reserved_88;
  int is_blocked;
  int reserved_90[43];
  int unknown_13c;
  AnimatedModel *animated_model;
  char reserved_144[5];
  unsigned char hack_status;
  char reserved_14a[10];
  int state_timer;
  int reserved_158[96];
  int unknown_2d8;
  int reserved_2dc[3];
  int can_see_player;
  int reserved_2ec[26];
  CameraStateMachine *state_machine;
  int reserved_358[5];
  int *unknown_36c;
  int reserved_370[4];
  int unknown_380;
  int *unknown_384;
  int reserved_388[3];
  SecurityBot *bot;
  int unknown_398;
  int is_alerted;
  int alert_timer;
  Camera16 *camera;
};

struct Territory {
  int reserved_0[24];
  int bounds;
  int unknown_64;
  int unknown_68;
  int unknown_6c;
  int unknown_70;
  int unknown_74;
};

struct PlayerView25 {
  int reserved_0[96];
  int unknown_180;
  int reserved_184[81];
  Turret *turret;
  int reserved_2cc[79];
  Turret *turret_2;
};

struct Turret5 {
  int reserved_0[26];
  Vec3 *offset;
};

struct Turret3 {
  char reserved_0[329];
  unsigned char allegiance;
  char reserved_14a[278];
  Territory territory;
  int *target;
  int reserved_2dc[3];
  int sees_target;
  int reserved_2ec[39];
  int *player;
  int reserved_38c[3];
  int unknown_398;
};

struct Block82 {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Block133 {
  int reserved_0[43];
  int unknown_ac;
  int unknown_b0;
  int unknown_b4;
};

struct Device3 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[1];
  unsigned short unknown_6;
  int reserved_8[24];
  Vec3 *eye_source;
  int reserved_6c[53];
  AnimatedModel *animated_model;
  int *unknown_144;
  char reserved_148[1];
  unsigned char unknown_149;
  signed char device_kind;
  char reserved_14b[373];
  int unknown_2c0;
  int unknown_2c4;
  int unknown_2c8;
  int unknown_2cc;
  int unknown_2d0;
  int unknown_2d4;
  Entity *target;
  int reserved_2dc[5];
  Vec3 box_min;
  Vec3 box_max;
};

struct ViewBox {
  int unknown_0;
  int min_y;
  int box_min_z;
  int max_x;
  int max_y;
  int max_z;
};

struct SecurityDeviceBase {
  int reserved_0[87];
  Sector *sector;
};

struct ShotPosition {
  int reserved_0[16];
};

struct MuzzleZ {
  int reserved_0[16];
};

extern const char TurretState_methods[];
extern const char TurretStateMachine_methods[];
extern const char Turret_methods[];
extern const char text_glow_m3d[];

Turret *Turret_Create(Turret *, char *);
int Turret_CreateBlastModel(Turret *);
void Turret_CreateStateMachine(Turret *);
int Turret_Alert(Turret *);
int Turret_Attack(DeviceObject *);
int Turret_CanSeePlayer(Turret5 *);
int Turret_CheckDestroyed(Turret *);
int Turret_CopyRotationToBase(Turret4 *);
int Turret_EnterAlertState(SecurityDeviceBase *);
int Turret_EnterIdleState(SecurityDeviceBase *);
int Turret_EnterShocked(Turret2 *);
int Turret_HandleMessage(Turret *, EntityMessage *);
int Turret_Load(Turret *, AnyData *);
void Turret_LoadAnimations(Turret *);
int Turret_Render(Turret *);
int Turret_Reset(Turret *);
Turret *Turret_SetState(Turret *, int);
int Turret_TakeDamage(Turret *, int);
int Turret_Update(Turret *, Engine *);
int Turret_UpdateAnimation(Turret *);
void Turret_UpdateAnimation2(Turret *);
int Turret_UpdateBurningState(Turret *);
void Turret_UpdateFloorHeight(void);
void Turret_UpdatePromptText(Turret *);
int Turret_UpdateTarget(Turret3 *);
Quad *Turret_Destroy(Turret *, int);
int SecurityDevice_CanSeeTarget(Viewer *, int *);
void SecurityDevice_ChooseTarget(Enemy2 *);
int SecurityDevice_EnterSparking(Device2 *);
Entity *SecurityDevice_FindEnemyTarget(Device3 *, Territory *);
void SecurityDevice_FireAtTarget(DeviceObject *, int);
int SecurityDevice_IsTargetClose(Device *, int, int);
void SecurityDevice_LoseTarget(Enemy2 *, int, Entity *);

#endif
