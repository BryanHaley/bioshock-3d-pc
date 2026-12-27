#ifndef SECURITY_CAMERA_H
#define SECURITY_CAMERA_H

#include "common.h"

struct SecurityCamera {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[5];
  int is_moving;
  int reserved_58[4];
  int position;
  int right;
  int facing;
  int reserved_74;
  int is_dead;
  int is_active_2;
  int reserved_80;
  int is_stunned;
  int reserved_88[6];
  int radius;
  int reserved_a4[38];
  int is_hidden;
  AnimatedModel *model;
  Player *player;
  unsigned char unknown_148;
  unsigned char allegiance;
  unsigned char unknown_14a;
  char reserved_14b[5];
  short health;
  char reserved_152[6];
  short pending_damage;
  char reserved_15a[2];
  int unknown_15c;
  int reserved_160[36];
  char hint_action[40];
  char hint_name[40];
  int is_hint_shown;
  int unknown_244;
  int is_player_near;
  signed char state_id;
  char reserved_24d[3];
  short hint_x;
  char reserved_252[2];
  short hint_y;
  char reserved_256[130];
  int unknown_2d8;
  int reserved_2dc[11];
  int was_hit;
  int reserved_30c[4];
  SecurityCamera *security_camera;
  int unknown_320;
  int reserved_324[11];
  short unknown_350;
  char reserved_352[2];
  CameraStateMachine *state_machine;
  NextState *next_state;
  NextState *next_state_2;
  NextState *next_state_3;
  NextState *next_state_4;
  NextState *next_state_5;
  NextState *next_state_6;
  NextState *next_state_7;
  StateSeven *state_seven;
  NextState *next_state_8;
  StateNine *state_nine;
  AnimatedModel *base_model;
  Model *light_model;
  Player *player_2;
  unsigned char unknown_38c;
  char reserved_38d[3];
  char *owner_name;
  Entity *owner;
  int unknown_398;
  int unknown_39c;
  int unknown_3a0;
  int unknown_3a4;
};

struct Camera8 {
  int reserved_0[228];
  char *none_copy;
};

struct Position7 {
  char *unknown_0;
  char pad_4[8];
};

struct Bot6 {
  int reserved_0[29];
  int unknown_74;
  int unknown_78;
  int unknown_7c;
  char reserved_80[201];
  unsigned char unknown_149;
  char reserved_14a[398];
  int *unknown_2d8;
  int reserved_2dc[18];
  Vec3 offset;
  int reserved_330[25];
  int unknown_394;
};

struct Camera9 {
  int reserved_0[80];
  AnimatedModel *animated_model;
  char reserved_144[5];
  unsigned char unknown_149;
  char reserved_14a[10];
  int unknown_154;
  int reserved_158[144];
  int hack_value;
  int unknown_39c;
};

struct Camera10 {
  int reserved_0[30];
  int is_destroyed;
  int reserved_7c[151];
  int unknown_2d8;
  int reserved_2dc[16];
  AnimatedModel *wreck_model;
  int reserved_320[25];
  int light_model;
  int reserved_388[7];
  int unknown_3a4;
};

struct Camera11 {
  char reserved_0[329];
  unsigned char unknown_149;
  char reserved_14a[522];
  CameraStateMachine *camera_state_machine;
};

struct Camera12 {
  int reserved_0[80];
  AnimatedModel *animated_model;
  int reserved_144;
  signed char unknown_148;
  char reserved_149[523];
  int unknown_354;
  int reserved_358[14];
  int angle;
};

struct Camera3 {
  int reserved_0[80];
  AnimatedModel *animated_model;
  int reserved_144[4];
  int unknown_154;
};

struct StateOneHandlers {
  int update;
  int exit;
};

struct Slot18 {
  int reserved_0[214];
  DoomedState *doomed_state;
};

struct Camera2 {
  int reserved_0[28];
  Vec3 *offset;
  int reserved_74[51];
  AnimatedModel *model;
  char reserved_144[5];
  unsigned char unknown_149;
  char reserved_14a[398];
  int *unknown_2d8;
  int reserved_2dc[3];
  int unknown_2e8;
  int reserved_2ec[39];
  int *player;
  unsigned char sweep_count;
  char reserved_38d[3];
  char *bot_name;
  Bot6 *bot;
  int alarm_raised;
  int alarm_countdown;
  int bot_timer;
  int unknown_3a4;
};

struct Camera5 {
  int reserved_0[26];
  Vec3 *position;
  int reserved_6c[9];
  int unknown_90;
  char reserved_94[294];
  short unknown_1ba;
  int reserved_1bc[27];
  int unknown_228;
  int reserved_22c[36];
  Block59 *unknown_2bc;
  int unknown_2c0;
  int reserved_2c4[19];
  LevelView *level_view;
};

struct Block59 {
  int reserved_0[26];
  int unknown_68;
};

struct NextState {
  int reserved_0[2];
  Function enter;
  int update;
  int exit;
  int reserved_14[40];
  int unknown_b4;
};

extern const char SecurityCamera_methods[];
extern const char table_6[];
extern const char table_14[];
extern const char table_58[];

SecurityCamera *SecurityCamera_Create(SecurityCamera *, char *);
int SecurityCamera_CreateBaseModel(SecurityCamera *);
int SecurityCamera_CreateModel(SecurityCamera *);
SecurityCamera *SecurityCamera_CreateStateMachine(SecurityCamera *);
int SecurityCamera_AimAtTarget(Camera2 *);
int SecurityCamera_CallSecurityBot(Camera2 *, int);
int SecurityCamera_CanSeePlayer(Camera5 *);
int SecurityCamera_CheckBotLost(Camera2 *);
int SecurityCamera_CheckPlayerEscaped(Camera2 *);
int SecurityCamera_EnterAlarmState(Camera9 *);
int SecurityCamera_EnterAlertState(SecurityDeviceBase *);
int SecurityCamera_EnterCalmState(Camera *);
int SecurityCamera_EnterHitState(Turret *);
int SecurityCamera_EnterShocked(Camera3 *);
int SecurityCamera_HandleMessage(SecurityCamera *, EntityMessage *);
void SecurityCamera_LoadAnimations(SecurityCamera *);
int SecurityCamera_PlayAnimation(Camera *);
int SecurityCamera_Render(SecurityCamera *);
int SecurityCamera_Reset(SecurityCamera *);
int SecurityCamera_ResetAlarm(SecurityDevice *, int, int);
SecurityCamera *SecurityCamera_SetState(SecurityCamera *, int);
void SecurityCamera_SetTargetName(Camera8 *, char *);
int SecurityCamera_ShouldStandDown(SecurityDevice *);
int SecurityCamera_Sweep(Camera12 *);
int SecurityCamera_Update(SecurityCamera *, Engine *);
int SecurityCamera_Update2(Camera2 *);
int SecurityCamera_UpdateAlarm(Camera2 *);
int SecurityCamera_UpdateAlarm2(Camera11 *);
int SecurityCamera_UpdateDestroyedState(SecurityDevice *);
void SecurityCamera_UpdateFloorHeight(void);
int SecurityCamera_UpdateHint(SecurityCamera *);
void SecurityCamera_UpdateLightColour(SecurityCamera *);
Quad *SecurityCamera_Destroy(SecurityCamera *, int);
int CreateSecurityBotWreck(Camera10 *);

#endif
