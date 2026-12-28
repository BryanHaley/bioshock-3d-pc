#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "common.h"

struct StateTable {
  int reserved_0[2];
  int unknown_8;
};

class TurretStateMachine {
public:
  Turret *SetState(int state_id);
  int Update(BaseEngine *engine);

  int unknown_0;
  Turret *turret;
  TurretState *current_state;
  TurretState *previous_state;
  Vec3 *states;
  int reserved_14[12];
  Vec3 unknown_44;
  int reserved_50[30];
  Vec3 unknown_c8;
  Vec3 unknown_d4;
  Vec3 unknown_e0;
};

class TurretState {
public:
  void AddTransition(int condition, TurretState *next_state);

  int unknown_0;
  Turret *turret;
  Function enter;
  Function update;
  int exit;
  int reserved_14[40];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[3];
};

struct SteinmanStateMachine {
  int unknown_0;
  Steinman *owner;
  SteinmanState *current_state;
  SteinmanState *previous_state;
  int states;
};

struct SteinmanState {
  int reserved_0[2];
  Function enter;
  Function update;
  int exit;
  int reserved_14[40];
  int transition_count;
  unsigned char unknown_b8;
  char reserved_b9[3];
};

class SecurityBotStateMachine {
public:
  SecurityBot *SetState(int state_id);
  int Update(BaseEngine *engine);

  int unknown_0;
  SecurityBot *bot;
  SecurityBotState *current_state;
  SecurityBotState *previous_state;
  int states;
};

class SecurityBotState {
public:
  int unknown_0;
  SecurityBot *bot;
  int reserved_8[43];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[3];
};

struct CameraStateMachine {
  int unknown_0;
  SecurityCamera *owner;
  CameraState *current_state;
  CameraState *previous_state;
  int states;
};

struct CameraState {
  int reserved_0[2];
  Function enter;
  Function update;
  int exit;
  int reserved_14[40];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[3];
};

struct NitroStateMachine {
  int unknown_0;
  NitroSplicer *owner;
  NitroState *current_state;
  NitroState *previous_state;
  NitroState **states;
};

struct NitroState {
  int reserved_0[2];
  Function enter;
  Function update;
  int exit;
  int reserved_14[40];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[3];
};

struct LeadheadStateMachine {
  int unknown_0;
  LeadheadSplicer *leadhead_splicer;
  LeadheadState *current_state;
  LeadheadState *leadhead_state;
  int slots;
};

struct LeadheadState {
  int reserved_0[2];
  Function callback;
  Function callback_2;
  int exit_handler;
  int reserved_14[40];
  int unknown_b4;
  unsigned char state_id;
  char reserved_b9[3];
};

class PlayerStateMachine {
public:
  void Append(int key, PlayerStateMachine *value);
  LittleSister *ChangeState(int state_id);
  Player *ChangeStateById(int state_id);
  Player *RequestState(int state_id, int force);
  LittleSister *SetState(int state_id, int force);
  Player *SwitchToState(Player *state);
  int Update(BaseEngine *engine);
  void AddTransition(int condition, PlayerStateMachine *target);

  int unknown_0;
  Player *owner;
  LittleSister *current_state;
  LittleSister *previous_state;
  LittleSister **states;
  int reserved_14[40];
  int unknown_b4;
};

void StateMachine_AddTransition(NextState *, int, NextState *);
LeadheadSplicer *StateMachine_HandleEvent(LeadheadStateMachine *, int);
int StateMachine_RunTransitions(LeadheadStateMachine *, int);
SecurityCamera *CameraStateMachine_ForceState(CameraStateMachine *, int);
int CameraStateMachine_Update(CameraStateMachine *, BaseEngine *);
NitroSplicer *NitroStateMachine_ForceState(NitroStateMachine *, int);
int NitroStateMachine_Update(NitroStateMachine *, BaseEngine *);
Steinman *SteinmanStateMachine_ForceState(SteinmanStateMachine *, int);
int SteinmanStateMachine_Update(SteinmanStateMachine *, int);
void PlayerState_AddTransition(AttackState *, int, AttackState *);
void SplicerState_AddTransition(StateOne *, int, Vent *);

#endif
