#ifndef SPLICERS_H
#define SPLICERS_H

#include "common.h"
#include "collision.h"
#include "entity.h"

// What a NitroSplicer has before its own part.
class NitroSplicerBase : public AnimatedEntity {
public:
  NitroSplicerBase(char *name) : AnimatedEntity(name) {
    player = this;
    work_time = 0;
    unknown_26c = 0;
  }

  int reserved_260[2];
  int unknown_268;
  short unknown_26c;
  char reserved_26e[2];
};

class NitroSplicer : public NitroSplicerBase {
public:
  NitroSplicer(char *name);
  virtual ~NitroSplicer();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  int FindFleePoint();
  int FindHiddenPathPoint();
  int HasLineOfSight();
  void UpdateTargetVisibility(int unused_flag);
  NitroSplicer *Alert();
  void CheckStillTargeted();
  int CheckSight();

  NitroStateMachine *kind;
  PlayerStateMachine *state_machine_2;
  PlayerStateMachine *state_machine_2_2;
  StateTwo *state_two;
  StateThree *state_three;
  PlayerStateMachine *state_machine_3;
  PlayerStateMachine *state_machine_4;
  PlayerStateMachine *state_machine_5;
  StateSeven *state_seven;
  PlayerStateMachine *state_machine_6;
  PlayerStateMachine *state_machine_7;
  PlayerStateMachine *state_machine_8;
  PlayerStateMachine *state_machine_9;
  PlayerStateMachine *state_machine_10;
  PlayerStateMachine *state_machine_11;
  Vent2 *vent;
  LittleSister *little_sister;
  PlayerStateMachine *sister_name;
  StateSeventeen *state_seventeen;
  PlayerStateMachine *player_2;
  PlayerStateMachine *sidestep_count;
  HasAnnounced *has_announced;
  Player *player_2_2;
  short distance_to_target;
  short throw_cooldown;
  unsigned char waypoints_passed;
  unsigned char patrol_reverse;
  char reserved_2d2[2];
  int is_charred;
  Model *player_3;
  int can_see_target;
  int patience;
  int stun_timer;
  int reserved_2e8;
  long long aim_target;
  short wait_timer;
  char reserved_2f6[2];
  Vec3 run_direction;
  Grenade *grenade;
  Grenade *variant;
  int can_see_target_2;
  int distance_to_target_2;
  int is_alerted;
  Model *harvest_timer;
  Model *extra_model;
  Model *drop_model;
  Model *corpse_model;
  char death_target_name[100];
  int has_drop;
  short variant_2;
  unsigned char voice_2;
  unsigned char light_hit_count;
  short attack_cooldown;
  short dodge_cooldown;
  short burn_cooldown;
  unsigned char goal_waypoint;
  unsigned char unknown_39b;
  int zero;
  Vec3 offset_3;
  int time_left;
  int respawns;
};

// What a LeadheadSplicer has before its own part.
class LeadheadSplicerBase : public AnimatedEntity {
public:
  LeadheadSplicerBase(char *name) : AnimatedEntity(name) {
    player = this;
    work_time = 0;
    unknown_26c = 0;
  }

  int reserved_260[3];
  short unknown_26c;
  char reserved_26e[2];
};

class LeadheadSplicer : public LeadheadSplicerBase {
public:
  LeadheadSplicer(char *name);
  virtual ~LeadheadSplicer();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  LeadheadSplicer *AnnounceOnce(PlayerView2 *player);
  int CanShootPlayer();
  int FireGun();
  int IsOutOfFiringRange();
  void CheckStillTargeted();
  int DistanceFromTarget(Vec3 *point);
  void StepAroundObstacle();
  int UpdateNothing();
  int UpdateScript();
  void WalkBackward(int distance);
  void WalkForward(int distance);

  LeadheadStateMachine *kind;
  PlayerStateMachine *state_machine_2;
  PlayerStateMachine *state_machine_2_2;
  PlayerStateMachine *state_machine_3;
  StateThree *state_three;
  StateFour *state_four;
  PlayerStateMachine *state_machine_4;
  StateSix *state_six;
  StateSeven *state_seven;
  int reserved_294;
  StateNine *state_nine;
  PlayerStateMachine *state_machine_5;
  PlayerStateMachine *state_machine_6;
  StateTwelve *state_twelve;
  PlayerStateMachine *state_machine_7;
  short vent;
  char reserved_2ae[2];
  Vec3 direction;
  Entity *player_2;
  int sidestep_count;
  int has_announced;
  int player_2_2;
  int distance_to_target;
  Vec3 waypoints_passed;
  short can_see_target;
  unsigned char unknown_2de;
  char reserved_2df[1];
  short patience;
  short retreat_timer;
  char reserved_2e4[2];
  unsigned char gun_type;
  unsigned char variant;
  int reserved_2e8;
  Entity *aim_target;
  Model *unknown_2f0;
  Model *wait_timer;
  Model *move_choice;
  signed char attack_step;
  unsigned char waypoints_passed_2;
  unsigned char patrol_reverse;
  char reserved_2ff[1];
  int grab_timer;
  Vec3 grenade;
  int distance_to_target_2;
  short shot_cooldown;
  short shots_in_burst;
  int reserved_318;
  Vec3 unknown_31c;
  unsigned char back_steps;
  char reserved_329[3];
  int is_provoked;
  Model *corpse_model;
  int ticks;
  char unknown_338[1];
  char reserved_339[3];
  int reserved_33c[24];
  unsigned char behaviour;
  char reserved_39d[3];
};

// What a ThuggishSplicer has before its own part.
class ThuggishSplicerBase : public AnimatedEntity {
public:
  ThuggishSplicerBase(char *name) : AnimatedEntity(name) {
    this->player = this;
    work_time = 0;
    unknown_26c = 0;
  }

  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[2];
};

class ThuggishSplicer : public ThuggishSplicerBase {
public:
  ThuggishSplicer(char *name, int is_scripted);
  virtual ~ThuggishSplicer();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  int CanSeeTarget();
  int UpdateTargetDistance();
  int CreateStateMachine();
  void CheckStillTargeted();
  int SlideAgainstEntity(Entity *other);
  int UpdateNothing();
  int UpdateScript();

  unsigned char kind;
  char reserved_271[3];
  AnimatedModel *state_machine_2;
  Slots *slots;
  StateOne2 *state_one;
  StateTwo2 *state_two;
  StateThree2 *state_three;
  StateFour2 *state_four;
  StateFive *state_five;
  StateSix2 *state_six;
  StateSeven2 *state_seven;
  StateEight2 *state_eight;
  StateNine *state_nine;
  StateTen2 *state_ten;
  StateEleven2 *state_eleven;
  StateTwelve2 *state_twelve;
  Vent2 *vent;
  LittleSister *little_sister;
  int reserved_2b4[2];
  int player_2;
  int sidestep_count;
  int reserved_2c4;
  Entity *player_2_2;
  int distance_to_target;
  Vec3 waypoints_passed;
  int can_see_target;
  unsigned char patience;
  char reserved_2e1[3];
  int reserved_2e4;
  int health;
  int aim_target;
  Model *model_2_2;
  Model *wait_timer;
  Model *move_choice;
  int reserved_2fc[3];
  int attack_count;
  unsigned short is_angry;
  unsigned char kind_2;
  char reserved_30f[1];
  short distance_to_target_2;
  char reserved_312[2];
  int shot_cooldown;
  int reserved_318;
  int model_4;
  Model *player_3;
  BoundingBox unknown_324;
  int reserved_39c[26];
  unsigned char behaviour;
  char reserved_405[3];
  int has_pending_sound;
};

struct StateSixteen {
  int reserved_0[2];
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct StateNine2 {
  int reserved_0[2];
  int unknown_8;
};

struct StateEight {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct SisterName {
  int reserved_0[2];
  int unknown_8;
};

struct StateTen {
  int reserved_0[2];
  int enter;
  int state_ten_handlers;
  int unknown_10;
};

struct StateEleven {
  int reserved_0[2];
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct LittleSister2 {
  int reserved_0[2];
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct StateFourLink {
  Vent *vent;
  int reserved_4[4];
  StateOne *state_one;
};

struct Difference2 {
  int x;
  char pad_4[4];
  int z;
};

struct SectorSlot {
  Sector *sector;
};

struct BodySlot {
  AnimatedModel *animated_model;
  int reserved_4[43];
  Attachment *attachment;
};

struct Attachment2 {
  AnimatedModel *animated_model;
  int reserved_4[51];
  Attachment *attachment;
};

struct Work {
  int unknown_0;
  char pad_4[8];
};

struct Splicer12 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  char reserved_22c[187];
  unsigned char unknown_2e7;
  int reserved_2e8[4];
  int unknown_2f8;
};

struct Scratch5 {
  int unknown_0;
  char pad_4[8];
};

struct PropSlot {
  int reserved_0[83];
  short unknown_14c;
  short unknown_14e;
  short unknown_150;
  short unknown_152;
};

struct Scratch7 {
  int unknown_0;
  char *to_y;
  char pad_8[4];
};

struct Rosie {
  int reserved_0[30];
  int unknown_78;
};

struct Scratch8 {
  ThuggishSplicer *thuggish_splicer;
  char pad_4[8];
};

struct StateTwo {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateFourteenHandlers {
  int update;
  int exit;
};

struct StateSeventeen {
  int reserved_0[2];
  int enter;
};

struct StateSeventeenHandlers {
  int update;
  int exit;
};

struct HasAnnounced {
  int reserved_0[2];
  int enter;
};

struct StateTwentyHandlers {
  int update;
  int exit;
};

struct StateSeven {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateFour {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateNine {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateTwelve {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateThree {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct DoomedState {
  int unknown_0;
  Steinman *owner;
  int reserved_8[43];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[3];
};

struct StateSix {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct Slot20 {
  int reserved_0[157];
  DoomedState *doomed_state;
};

struct Slot21 {
  int reserved_0[157];
  DoomedState *doomed_state;
};

struct Slot23 {
  int reserved_0[158];
  DoomedState *doomed_state;
};

struct Splicer {
  int reserved_0[31];
  int unknown_7c;
  int reserved_80[4];
  char *unknown_90;
  int reserved_94[101];
  int *unknown_228;
  char reserved_22c[22];
  short first_attack_kind;
  char reserved_244[6];
  unsigned short unknown_24a;
  char reserved_24c[6];
  unsigned short unknown_252;
  int reserved_254;
  int unknown_258;
  int unknown_25c;
  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[186];
  char unknown_328[104];
  short kind;
  char reserved_392[2];
};

struct SourceSlot {
  int reserved_0[144];
  short unknown_240;
  short unknown_242;
  short unknown_244;
  short unknown_246;
};

struct Attachment {
  int reserved_0[34];
  unsigned int unknown_88;
  int reserved_8c;
  SkeletalModel *skeletal_model;
};

struct Data3 {
  short damage;
  char reserved_2[10];
  int unknown_c;
};

struct StateOne {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
  int reserved_14[40];
  int unknown_b4;
};

struct Vent {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct EntityMessage {
  Entity *sender;
  int reserved_4;
  signed char kind;
  char reserved_9[7];
  MessageData *data;
};

struct MessageData {
  short amount;
  char pad_2[6];
  Vec3 contact_point;
  Vec3 contact_normal;
};

struct Event {
  Entity *sender;
  EventName *event_name;
  signed char type;
  char reserved_9[7];
  Data3 *data;
  int unknown_14;
};

struct Scratch10 {
  char *unknown_0;
  char pad_4[8];
};

#ifndef PC
extern const char NitroSplicer_methods[];
extern const char LeadheadSplicer_methods[];
extern const char table_2[];
extern const char table_9[];
extern const char table_10[];
extern const char table_13[];
extern const char table_16[];
extern const char table_17[];
extern const char ThuggishSplicer_methods[];
extern const char table_24[];
extern const char table_28[];
extern const int table_29;
extern const long long table_30;
extern const char table_31[];
extern const char mask_file_base[];
extern const char table_32[];
extern const long long nitro_far_attack_range;
extern const long long nitro_near_attack_range;
extern const int table_44;
extern const int table_45;
extern const char table_47[];
extern const char empty_path[];
extern const char table_61[];
extern const char text_ption_1_a3d[];
#endif

int NitroSplicer_ArriveAtWaypoint(NitroSplicer *);
int NitroSplicer_ChooseAttackByDistance(NitroSplicer *);
int NitroSplicer_ChooseRunDirection(NitroSplicer *);
int NitroSplicer_ChooseState(NitroSplicer *);
int NitroSplicer_Die(NitroSplicer *);
Enemy *NitroSplicer_Electrocute(LeadheadSplicer *);
int NitroSplicer_EnterAimState(NitroSplicer *);
int NitroSplicer_EnterFlee(NitroSplicer *);
int NitroSplicer_EnterReactState(NitroSplicer *);
Enemy *NitroSplicer_EnterReaction(NitroSplicer *);
int NitroSplicer_EnterRunToGoal(NitroSplicer *);
int NitroSplicer_EnterWalkToGoal(NitroSplicer *);
int NitroSplicer_EnterWalkWaypoints(NitroSplicer *);
int NitroSplicer_FindThrowSpot(NitroSplicer *);
int NitroSplicer_GoToThirdPoint(NitroSplicer *);
int NitroSplicer_HasNoticedPlayer(NitroSplicer *);
int NitroSplicer_IsAnimationDone(NitroSplicer *);
int NitroSplicer_IsOutOfRange(NitroSplicer *);
int NitroSplicer_IsPlayerClose(NitroSplicer *);
int NitroSplicer_JumpToFirstWaypoint(NitroSplicer *);
Enemy *NitroSplicer_PlayDeathCry(NitroSplicer *);
int NitroSplicer_ShowBurnedBody(NitroSplicer *);
int NitroSplicer_StopElectrified(BigDaddy *);
int NitroSplicer_UpdateAim(NitroSplicer *);
int NitroSplicer_UpdateEntrance(NitroSplicer *);
int NitroSplicer_UpdateRun(NitroSplicer *);
int NitroSplicer_UpdateThrow(NitroSplicer *);
int LeadheadSplicer_BackAway(LeadheadSplicer *);
int LeadheadSplicer_ChooseRetreat(LeadheadSplicer *);
int LeadheadSplicer_EnterFlee(LeadheadSplicer *);
int LeadheadSplicer_EnterIdleState(LeadheadSplicer *);
int LeadheadSplicer_EnterShootOnce(LeadheadSplicer *);
Enemy *LeadheadSplicer_HoldShootAnimation(LeadheadSplicer *);
int LeadheadSplicer_IsOnLastFrame(LeadheadSplicer *);
int LeadheadSplicer_UpdateAim(LeadheadSplicer *);
int LeadheadSplicer_UpdateBackAway(LeadheadSplicer *);
int LeadheadSplicer_UpdateBurning(LeadheadSplicer *);
int LeadheadSplicer_UpdateChase(LeadheadSplicer *);
int LeadheadSplicer_UpdateFlee(LeadheadSplicer *);
int LeadheadSplicer_UpdateKeepDistance(LeadheadSplicer *);
int LeadheadSplicer_UpdateShootOnce(LeadheadSplicer *);
int LeadheadSplicer_UpdateSidestep(LeadheadSplicer *);
int LeadheadSplicer_UpdateStrafeShoot(LeadheadSplicer *);
int LeadheadSplicer_UpdateWait(LeadheadSplicer *);
int ThuggishSplicer_EnterDeadState(ThuggishSplicer *);
int ThuggishSplicer_EnterDeath(ThuggishSplicer *);
int ThuggishSplicer_EnterPatrol(ThuggishSplicer *);
int ThuggishSplicer_TryStandUp(ThuggishSplicer *);
int ThuggishSplicer_UpdateAttack(ThuggishSplicer *);
int ThuggishSplicer_UpdateBackStep(ThuggishSplicer *);
int ThuggishSplicer_UpdateBurning(ThuggishSplicer *);
int ThuggishSplicer_UpdateChase(ThuggishSplicer *);
int ThuggishSplicer_UpdateCutsceneAction(ThuggishSplicer *);
int ThuggishSplicer_UpdateLookout(ThuggishSplicer *);
int ThuggishSplicer_UpdatePatrol(ThuggishSplicer *);
int ThuggishSplicer_UpdateScriptedAction(ThuggishSplicer *);
int ThuggishSplicer_UpdateSearch(ThuggishSplicer *);
int ThuggishSplicer_UpdateSidestep(ThuggishSplicer *);
int ThuggishSplicer_UpdateStrafe(ThuggishSplicer *);
void Splicer_DropLoot(Enemy *);
void Splicer_DropLoot2(Enemy *);
void Splicer_DropLoot3(Enemy *);
Enemy *Splicer_Electrocute(NitroSplicer *);
int Splicer_EnterElectrified(ThuggishSplicer *);
int Splicer_FaceWaypoint(NitroSplicer *);
int Splicer_PlayDeathCry(ThuggishSplicer *);
int Splicer_PlayScriptedAnimation(ThuggishSplicer *);
int Splicer_PlayStateAnimation(ThuggishSplicer *);
int Splicer_PlayThrowAnimation(LeadheadSplicer *);
int Splicer_ShowBurntBody(Splicer12 *);
int Splicer_StartCharging(NitroSplicer *);
int Splicer_StartRunning(NitroSplicer *);
int Splicer_StopElectrified(ThuggishSplicer *);
void Splicer_Strafe(Enemy *, char *);

#endif
