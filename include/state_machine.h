#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "common.h"

struct State {
  int reserved_0[3973];
  Block10 *unknown_3e14;
  int unknown_3e18;
  int reserved_3e1c[48];
  int unknown_3edc;
  int reserved_3ee0[4];
  int unknown_3ef0;
  int unknown_3ef4;
  int unknown_3ef8;
  int unknown_3efc;
  int near_distance;
  int unknown_3f04;
  int reserved_3f08[1904];
};

struct StateTable {
  int reserved_0[2];
  int unknown_8;
};

struct TurretStateMachine {
  int unknown_0;
  Turret *turret;
  TurretState *current_state;
  TurretState *previous_state;
  int states;
};

struct TurretState {
  int methods;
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

struct SecurityBotStateMachine {
  int unknown_0;
  SecurityBot *bot;
  SecurityBotState *current_state;
  SecurityBotState *previous_state;
  int states;
};

struct SecurityBotState {
  int methods;
  SecurityBot *bot;
  Function enter;
  Function update;
  int exit;
  int reserved_14[40];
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

struct StateMachine {
  int unknown_0;
  LittleSister *owner;
  LittleSister *current_state;
  LittleSister *previous_state;
  LittleSister **states;
  int reserved_14[40];
  int unknown_b4;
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

void StateMachine_AddTransition(NextState *, int, NextState *);
LittleSister *StateMachine_ChangeState(StateMachine *, int);
Player *StateMachine_ChangeStateById(Player *, int);
LeadheadSplicer *StateMachine_HandleEvent(LeadheadStateMachine *, int);
Player *StateMachine_RequestState(Player *, int, int);
int StateMachine_RunTransitions(LeadheadStateMachine *, int);
LittleSister *StateMachine_SetState(StateMachine *, int, int);
Player *StateMachine_SwitchToState(Player *, Player *);
int StateMachine_Update(StateMachine *, Engine *);
BigDaddy *BigDaddyStateMachine_ChangeState(AnimatedModel *, int, int);
BigDaddy *BigDaddyStateMachine_ForceState(AnimatedModel *, int);
int BigDaddyStateMachine_Update(AnimatedModel *, Engine *);
BigDaddy *SplicerStateMachine_ChangeState(AnimatedModel *, int, int);
BigDaddy *SplicerStateMachine_ForceState(AnimatedModel *, int);
int SplicerStateMachine_Update(AnimatedModel *, Engine *);
SecurityCamera *CameraStateMachine_ForceState(CameraStateMachine *, int);
int CameraStateMachine_Update(CameraStateMachine *, Engine *);
NitroSplicer *NitroStateMachine_ForceState(NitroStateMachine *, int);
int NitroStateMachine_Update(NitroStateMachine *, Engine *);
SecurityBot *SecurityBotStateMachine_SetState(SecurityBotStateMachine *, int);
int SecurityBotStateMachine_Update(SecurityBotStateMachine *, Engine *);
Steinman *SteinmanStateMachine_ForceState(SteinmanStateMachine *, int);
int SteinmanStateMachine_Update(SteinmanStateMachine *, int);
Turret *TurretStateMachine_SetState(TurretStateMachine *, int);
int TurretStateMachine_Update(TurretStateMachine *, Engine *);
void PlayerState_AddTransition(AttackState *, int, AttackState *);
void SecurityBotState_AddTransition(SecurityBotState *, int, SecurityBotState *);
void SplicerState_AddTransition(StateOne *, int, Vent *);
void State_AddTransition(StateMachine *, int, StateMachine *);
void TurretState_AddTransition(TurretState *, int, TurretState *);

#endif
