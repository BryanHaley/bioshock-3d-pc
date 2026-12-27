#ifndef SECURITY_BOT_H
#define SECURITY_BOT_H

#include "common.h"

struct SecurityBot {
  int methods;
  int reserved_4[14];
  int is_active;
  int is_awake;
  int reserved_44;
  Vec3 offset;
  int is_moving;
  int reserved_58[4];
  int position;
  int reserved_6c[2];
  int is_solid;
  int is_dead;
  int is_active_2;
  int reserved_80;
  int is_stunned;
  int reserved_88;
  int is_dying;
  int reserved_90[3];
  int floor_height;
  int radius;
  int reserved_a4[39];
  AnimatedModel *model;
  PlayerView17 *player_view;
  unsigned char unknown_148;
  unsigned char hack_status;
  unsigned char unknown_14a;
  char reserved_14b[1];
  int is_use_pressed;
  short health;
  char reserved_152[2];
  int unknown_154;
  short pending_damage;
  char reserved_15a[46];
  short unknown_188;
  char reserved_18a[2];
  char trigger_name[100];
  char action_text[40];
  char label_text[40];
  int has_action_text;
  int has_label_text;
  int is_in_reach;
  signed char unknown_24c;
  char reserved_24d[3];
  int unknown_250;
  int unknown_254;
  int reserved_258[32];
  int *target;
  int reserved_2dc[2];
  short unknown_2e4;
  char reserved_2e6[2];
  int unknown_2e8;
  int reserved_2ec[7];
  int unknown_308;
  Vec3 offset_2;
  unsigned char spawn_kind;
  char reserved_319[3];
  int *shadow;
  unsigned char unknown_320;
  char reserved_321[3];
  Vec3 shadow_offset;
  CameraNode *camera_node;
  CameraNode *camera_node_2;
  CameraNode *camera_node_3;
  SecurityBotStateMachine *state_machine;
  SecurityBotState *security_bot_state;
  SecurityBotState *security_bot_state_2;
  SecurityBotState *security_bot_state_3;
  SecurityBotState *security_bot_state_4;
  SecurityBotState *security_bot_state_5;
  SecurityBotState *security_bot_state_6;
  int reserved_358;
  SecurityBotState *security_bot_state_7;
  SecurityBotState *security_bot_state_8;
  LastState *last_state;
  int zero;
  PlayerView17 *player;
  int unknown_370;
  int is_active_already;
  Vec3 follow_offset;
  int is_shot_down;
  int unknown_388;
  int unknown_38c;
  unsigned char unknown_390;
  char reserved_391[3];
  int owner_camera;
  Vec3 extra_offset;
  Camera4 *camera;
  char stored_name[100];
  int is_waiting;
  int reserved_410;
  int alarm_countdown;
  int unknown_418;
};

struct BotTransform {
  int unknown_0;
  int unknown_4;
};

struct ChaseHandlers {
  int unknown_0;
  int unknown_4;
};

struct SearchHandlers {
  int unknown_0;
  int unknown_4;
};

struct ReturnHandlers {
  int unknown_0;
  int unknown_4;
};

struct LastState {
  int reserved_0[2];
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct HitHandlers {
  int unknown_0;
  int unknown_4;
};

struct Bot {
  int reserved_0[80];
  AnimatedModel *animated_model;
  int reserved_144[138];
  int *unknown_36c;
  int reserved_370[9];
  int unknown_394;
};

struct Bot4 {
  int reserved_0[182];
  int unknown_2d8;
  int reserved_2dc[36];
  Entity *unknown_36c;
};

struct Bot5 {
  char reserved_0[329];
  signed char value;
};

struct Bot2 {
  MethodOffsets *methods;
  int reserved_4[79];
  AnimatedModel *animated_model;
};

struct Camera13 {
  char reserved_0[329];
  unsigned char status;
  char reserved_14a[398];
  Entity *unknown_2d8;
  int reserved_2dc[50];
};

struct Flags {
  int unknown_0;
  int reserved_4[150];
  int unknown_25c;
};

struct Bot3 {
  int reserved_0[80];
  AnimatedModel *animated_model;
  int reserved_144[4];
  int unknown_154;
  int reserved_158[134];
  int unknown_370;
  int reserved_374[4];
  int unknown_384;
};

struct BotObject {
  char reserved_0[6];
  unsigned short unknown_6;
  int reserved_8[78];
  AnimatedModel *animated_model;
  char reserved_144[5];
  unsigned char unknown_149;
  char reserved_14a[398];
  Target6 *target;
  int reserved_2dc[36];
  Player *owner;
  int reserved_370[13];
  Camera *camera;
  int reserved_3a8[28];
  int unknown_418;
};

struct Target6 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[1];
  unsigned short unknown_6;
  int reserved_8[28];
  int unknown_78;
};

struct PlayerView17 {
  int reserved_0[96];
  int unknown_180;
  int reserved_184[161];
  SecurityBot *security_bot;
};

struct Camera4 {
  char reserved_0[329];
  unsigned char unknown_149;
  char reserved_14a[590];
  int unknown_398;
  int reserved_39c;
  int unknown_3a0;
  int unknown_3a4;
};

struct Slot17 {
  int reserved_0[208];
  SecurityBotState *security_bot_state;
};

struct Camera16 {
  int reserved_0[30];
  int unknown_78;
  int reserved_7c[201];
  int unknown_3a0;
};

struct Block61 {
  int reserved_0[231];
  int unknown_39c;
};

struct Bot8 {
  int reserved_0[233];
  Block61 *unknown_3a4;
};

struct Block83 {
  int reserved_0[3];
  Block185 *unknown_c;
};

struct PositionY2 {
  int reserved_0[16];
};

struct PositionZ2 {
  int reserved_0[16];
};

struct Block185 {
  int reserved_0[46];
  signed char unknown_b8;
};

struct DeviceObject {
  int reserved_0;
  signed char own_type;
  char reserved_5[103];
  Block82 *unknown_6c;
  int reserved_70[52];
  AnimatedModel *animated_model;
  int reserved_144;
  signed char hover_direction;
  unsigned char unknown_149;
  unsigned char unknown_14a;
  char reserved_14b[21];
  short shot_index;
  short burst_length;
  Vec3 offset;
  Vec3 offset_2;
  ShotPosition *shot_position;
  int unknown_180;
  MuzzleZ *muzzle_z;
  unsigned short burst_delay;
  short hover_steps;
  int reserved_18c[83];
  Entity *target;
  int unknown_2dc;
  int unknown_2e0;
  int reserved_2e4[2];
  short spread_step;
  char reserved_2ee[26];
  int unknown_308;
  Vec3 offset_3;
  int reserved_318[9];
  Block83 *unknown_33c;
  int reserved_340[11];
  int *player;
  int at_height;
  int reserved_374[4];
  int unknown_384;
  int reserved_388[34];
  int hover_ticks;
};

struct Status {
  int unknown_0;
  int reserved_4[163];
  int unknown_290;
};

extern const char SecurityBot_methods[];
extern const char SecurityBotState_methods[];
extern const char SecurityBotStateMachine_methods[];
extern const char table_59[];

SecurityBot *SecurityBot_Create(SecurityBot *, char *);
SecurityBot *SecurityBot_CreateStateMachine(SecurityBot *);
int SecurityBot_Activate(SecurityBot *, int, int, Entity *);
int SecurityBot_ActivateOnce(SecurityBot *);
int SecurityBot_Attack(DeviceObject *);
int SecurityBot_CheckUseKey(SecurityBot *);
void SecurityBot_ChooseTarget(BotObject *);
int SecurityBot_Drain(SecurityBot *);
int SecurityBot_EnterChaseState(SecurityBot *, int, int, Entity *);
int SecurityBot_EnterDisabled(SecurityBot *);
int SecurityBot_EnterReturning(SecurityBot *);
int SecurityBot_EnterShocked(Bot3 *);
int SecurityBot_EnterSpawnState(SecurityBot *, int, int, Entity *);
int SecurityBot_FaceEntity(SecurityBot *, Entity *, int, Entity *);
int SecurityBot_FinishLevel(SecurityBot *);
int SecurityBot_FlyToward(Bot *, Vec3 *);
int SecurityBot_FollowTarget(SecurityBot *, Vec3 *, int, Entity *);
char *SecurityBot_HandleMessage(SecurityBot *, EntityMessage *);
void SecurityBot_Hover(DeviceObject *);
int SecurityBot_InitByName(SecurityBot *);
int SecurityBot_IsCameraAlarmed(Bot8 *);
void SecurityBot_LoadAnimations(SecurityBot *);
void SecurityBot_LoadModel(SecurityBot *);
void SecurityBot_LoseTarget(Bot4 *, int, int);
int SecurityBot_Render(SecurityBot *);
int SecurityBot_Reset(SecurityBot *);
void SecurityBot_SetHackStatus(Bot5 *, AnyData *);
int SecurityBot_SetName(SecurityBot *, char *);
SecurityBot *SecurityBot_SetState(SecurityBot *, int);
int SecurityBot_StepToward(SecurityBot *, SecurityBot *, Vec3 *, Vec3 *);
void SecurityBot_TurnAndApproach(Vec3 *, SecurityBot *, Vec3 *, char *);
int SecurityBot_Update(SecurityBot *, Engine *);
int SecurityBot_UpdateAlarmCountdown(SecurityBot *);
int SecurityBot_UpdateDyingState(SecurityDevice *);
void SecurityBot_UpdateFloorHeight(SecurityBot *);
int SecurityBot_UpdateHitState(SecurityBot *);
int SecurityBot_UpdateHoldPosition(Bot2 *);
int SecurityBot_UpdateLeaveState(SecurityDevice *);
int SecurityBot_UpdatePromptText(SecurityBot *);
int SecurityBot_UpdateSpawnState(SecurityBot *, int, int, Entity *);
Quad *SecurityBot_Destroy(SecurityBot *, int);

#endif
