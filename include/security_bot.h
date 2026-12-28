#ifndef SECURITY_BOT_H
#define SECURITY_BOT_H

#include "common.h"
#include "entity.h"

class SecurityBot : public Machine {
public:
  SecurityBot(char *name);
  virtual ~SecurityBot();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();
  virtual void LoadAnimations();
  virtual int UpdatePromptText();
  virtual int UpdateLightColour();
  virtual Machine *CreateStateMachine();
  virtual int CheckDestroyed();
  virtual int CreateBaseModel();

  int ActivateOnce();
  int CheckUseKey();
  int FaceEntity(Model *target, int follow_flag, Entity *context);
  void Hover();
  void LoadModel();
  SecurityBot *SetState(int state_id);
  int StepToward(SecurityBot *mover, Vec3 *target, Vec3 *direction);
  int UpdateAlarmCountdown();

  Vec3 offset_2;
  unsigned char spawn_kind;
  char reserved_319[3];
  Model *wreck_model;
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
  Model *security_bot_state_8;
  LastState *last_state;
  int zero;
  PlayerView17 *player;
  int at_height;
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
  int hover_ticks;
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

struct PositionY2 {
  int reserved_0[16];
};

struct PositionZ2 {
  int reserved_0[16];
};

struct Status {
  int unknown_0;
  int reserved_4[163];
  int unknown_290;
};

#ifndef PC
extern const char SecurityBot_methods[];
extern const char SecurityBotState_methods[];
extern const char SecurityBotStateMachine_methods[];
extern const char table_59[];
#endif

int SecurityBot_Activate(SecurityBot *, int, int, Entity *);
int SecurityBot_Attack(SecurityBot *);
void SecurityBot_ChooseTarget(BotObject *);
int SecurityBot_Drain(SecurityBot *);
int SecurityBot_EnterChaseState(SecurityBot *, int, int, Entity *);
int SecurityBot_EnterDisabled(SecurityBot *);
int SecurityBot_EnterReturning(SecurityBot *);
int SecurityBot_EnterShocked(SecurityBot *);
int SecurityBot_EnterSpawnState(SecurityBot *, int, int, Entity *);
int SecurityBot_FinishLevel(SecurityBot *);
int SecurityBot_FlyToward(Bot *, Vec3 *);
int SecurityBot_FollowTarget(SecurityBot *, Vec3 *, int, Entity *);
int SecurityBot_IsCameraAlarmed(SecurityBot *);
void SecurityBot_LoseTarget(Bot4 *, int, int);
void SecurityBot_TurnAndApproach(Vec3 *, SecurityBot *, Vec3 *, char *);
int SecurityBot_UpdateDyingState(SecurityBot *);
int SecurityBot_UpdateHitState(SecurityBot *);
int SecurityBot_UpdateHoldPosition(SecurityBot *);
int SecurityBot_UpdateLeaveState(SecurityBot *);
int SecurityBot_UpdateSpawnState(SecurityBot *, int, int, Entity *);

#endif
