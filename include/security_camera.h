#ifndef SECURITY_CAMERA_H
#define SECURITY_CAMERA_H

#include "common.h"
#include "entity.h"

// What a SecurityCamera has before its own part.
class SecurityCameraBase : public Machine {
public:
  SecurityCameraBase(char *name) : Machine(name) {
    security_camera = (SecurityCamera *)(void *)this;
    unknown_320 = NULL;
    unknown_350 = 0;
  }

  int reserved_30c;
  Level *level_view;
  int reserved_314[2];
  SecurityCamera *security_camera;
  Model *unknown_320;
  int reserved_324[11];
  short unknown_350;
  char reserved_352[2];
};

class SecurityCamera : public SecurityCameraBase {
public:
  SecurityCamera(char *name);
  virtual ~SecurityCamera();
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

  int CreateModel();
  int AimAtTarget();
  int CallSecurityBot(int reset_only);
  int ResetAlarm(int unused_status, int unused_flag);
  SecurityCamera *SetState(int state_id);

  CameraStateMachine *state_machine;
  NextState *next_state;
  NextState *next_state_2;
  Model *next_state_3;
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
  unsigned char sweep_count;
  char reserved_38d[3];
  char *owner_name;
  Bot6 *bot;
  Vec3 alarm_raised;
  int unknown_3a4;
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

struct Slot18 {
  int reserved_0[214];
  DoomedState *doomed_state;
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

#ifndef PC
extern const char SecurityCamera_methods[];
extern const char table_6[];
extern const char table_14[];
extern const char table_58[];
#endif

int SecurityCamera_CanSeePlayer(SecurityCamera *);
int SecurityCamera_CheckBotLost(SecurityCamera *);
int SecurityCamera_CheckPlayerEscaped(SecurityCamera *);
int SecurityCamera_EnterAlarmState(SecurityCamera *);
int SecurityCamera_EnterAlertState(SecurityCamera *);
int SecurityCamera_EnterCalmState(SecurityCamera *);
int SecurityCamera_EnterHitState(SecurityCamera *);
int SecurityCamera_EnterShocked(SecurityCamera *);
int SecurityCamera_PlayAnimation(SecurityCamera *);
int SecurityCamera_ShouldStandDown(SecurityCamera *);
int SecurityCamera_Sweep(Turret *);
int SecurityCamera_Update2(SecurityCamera *);
int SecurityCamera_UpdateAlarm(SecurityCamera *);
int SecurityCamera_UpdateAlarm2(SecurityCamera *);
int SecurityCamera_UpdateDestroyedState(SecurityCamera *);
int CreateSecurityBotWreck(SecurityBot *);

#endif
