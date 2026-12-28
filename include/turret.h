#ifndef TURRET_H
#define TURRET_H

#include "common.h"
#include "entity.h"

// What a Turret has before its own part.
class TurretBase : public Machine {
public:
  TurretBase(char *name) : Machine(name) {
    turret = (Turret *)(void *)this;
    unknown_320 = NULL;
    unknown_350 = 0;
  }

  int reserved_30c[4];
  Turret *turret;
  Model *unknown_320;
  int reserved_324[6];
  int unknown_33c;
  int reserved_340[4];
  short unknown_350;
  char reserved_352[2];
};

class Turret : public TurretBase {
public:
  Turret(char *name);
  virtual ~Turret();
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

  int CanSeePlayer2();
  Model *FindEnemyTarget(BoundingBox *territory);

  int unknown_354;
  int reserved_358[2];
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
  int angle;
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

struct Slot22 {
  int reserved_0[219];
  TurretState *turret_state;
};

struct PlayerView25 {
  int reserved_0[96];
  int unknown_180;
  int reserved_184[81];
  Turret *turret;
  int reserved_2cc[79];
  Turret *turret_2;
};

struct Block133 {
  int reserved_0[43];
  int unknown_ac;
  int unknown_b0;
  int unknown_b4;
};

struct ViewBox {
  int unknown_0;
  int min_y;
  int box_min_z;
  int max_x;
  int max_y;
  int max_z;
};

struct ShotPosition {
  int reserved_0[16];
};

struct MuzzleZ {
  int reserved_0[16];
};

#ifndef PC
extern const char TurretState_methods[];
extern const char TurretStateMachine_methods[];
extern const char Turret_methods[];
extern const char text_glow_m3d[];
#endif

int Turret_Alert(Turret *);
int Turret_Attack(Turret *);
int Turret_EnterAlertState(Turret *);
int Turret_EnterIdleState(Turret *);
int Turret_EnterShocked(Turret *);
int Turret_UpdateAnimation(Turret *);
int Turret_UpdateBurningState(Turret *);
int Turret_UpdateTarget(Turret *);
void SecurityDevice_ChooseTarget(Enemy2 *);
int SecurityDevice_EnterSparking(SecurityCamera *);
int SecurityDevice_IsTargetClose(Device *, int, int);
void SecurityDevice_LoseTarget(Enemy2 *, int, Entity *);

#endif
