#ifndef SPLICERS_H
#define SPLICERS_H

#include "common.h"

struct NitroSplicer {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[5];
  int is_moving;
  int reserved_58[4];
  int position;
  int reserved_6c[2];
  int is_solid;
  int is_dead;
  int is_active_2;
  int reserved_80;
  int is_stunned;
  int is_triggered;
  int is_dying;
  int reserved_90[2];
  unsigned char sector_index;
  char reserved_99[3];
  int floor_height;
  int radius;
  int reserved_a4[33];
  int is_in_hazard;
  unsigned short unknown_12c;
  char reserved_12e[14];
  int is_hidden;
  int reserved_140[30];
  short current_waypoint;
  short waypoint_count;
  int reserved_1bc;
  Vec3 *waypoints;
  unsigned int waypoint_count_2;
  int reserved_1c8[24];
  AnimatedModel *model;
  int reserved_22c;
  int is_corpse;
  int reserved_234;
  NitroSplicer *look_target;
  int unknown_23c;
  int reserved_240[6];
  int loot_count;
  int reserved_25c[3];
  int unknown_268;
  short unknown_26c;
  char reserved_26e[2];
  NitroStateMachine *kind;
  StateMachine *state_machine;
  StateMachine *state_machine_2;
  StateTwo *state_two;
  StateThree *state_three;
  StateMachine *state_machine_3;
  StateMachine *state_machine_4;
  StateMachine *state_machine_5;
  StateSeven *state_seven;
  StateMachine *state_machine_6;
  StateMachine *state_machine_7;
  StateMachine *state_machine_8;
  StateMachine *state_machine_9;
  StateMachine *state_machine_10;
  StateMachine *state_machine_11;
  Vent2 *vent;
  LittleSister *little_sister;
  StateMachine *sister_name;
  StateSeventeen *state_seventeen;
  StateMachine *player;
  StateMachine *sidestep_count;
  HasAnnounced *has_announced;
  Player *player_2;
  short distance_to_target;
  short throw_cooldown;
  unsigned char waypoints_passed;
  unsigned char patrol_reverse;
  char reserved_2d2[2];
  int is_charred;
  PlayerView24 *player_3;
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
  int is_angry;
  int distance_to_target_2;
  int shot_cooldown;
  Model *harvest_timer;
  Model *extra_model;
  Model *drop_model;
  Model *corpse_model;
  char death_target_name[100];
  int has_drop;
  short variant_2;
  unsigned char skin;
  unsigned char light_hit_count;
  short attack_cooldown;
  short dodge_cooldown;
  short burn_cooldown;
  unsigned char goal_waypoint;
  char reserved_39b[1];
  int has_arrived;
  int reserved_3a0[4];
  int respawns;
};

struct EntityView {
  int methods;
  int reserved_4[137];
  int *unknown_228;
};

struct Vec3List2 {
  int reserved_0;
  Items5 *items;
  int count;
};

struct LeadheadSplicer {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[10];
  int position;
  int reserved_6c[2];
  int is_solid;
  int is_dead;
  int is_active_2;
  int reserved_80[7];
  int floor_height;
  char *radius;
  int reserved_a4[33];
  int is_in_hazard;
  unsigned short unknown_12c;
  char reserved_12e[14];
  int is_hidden;
  int reserved_140[30];
  short current_waypoint;
  short waypoint_count;
  Vec3List2 patrol_path;
  int reserved_1c8[21];
  Entity *target;
  int reserved_220[2];
  AnimatedModel *model;
  int reserved_22c;
  int is_corpse;
  int reserved_234;
  LeadheadSplicer *look_target;
  int unknown_23c;
  int reserved_240[11];
  short unknown_26c;
  char reserved_26e[2];
  LeadheadStateMachine *kind;
  StateMachine *state_machine;
  StateMachine *state_machine_2;
  StateMachine *state_machine_3;
  StateThree *state_three;
  StateFour *state_four;
  StateMachine *state_machine_4;
  StateSix *state_six;
  StateSeven *state_seven;
  int reserved_294;
  StateNine *state_nine;
  StateMachine *state_machine_5;
  StateMachine *state_machine_6;
  StateTwelve *state_twelve;
  StateMachine *state_machine_7;
  short vent;
  char reserved_2ae[2];
  Vec3 direction;
  Entity *player;
  int sidestep_count;
  int has_announced;
  int player_2;
  int distance_to_target;
  int waypoints_passed;
  Model *is_charred;
  Model *player_3;
  short can_see_target;
  unsigned char unknown_2de;
  char reserved_2df[1];
  short patience;
  short retreat_timer;
  int reserved_2e4[2];
  Entity *aim_target;
  int unknown_2f0;
  int wait_timer;
  int move_choice;
  signed char attack_step;
  unsigned char waypoints_passed_2;
  unsigned char patrol_reverse;
  char reserved_2ff[1];
  int grab_timer;
  Vec3 grenade;
  int distance_to_target_2;
  short shot_cooldown;
  unsigned short shots_in_burst;
  int reserved_318[4];
  unsigned char back_steps;
  char reserved_329[7];
  Model *corpse_model;
  int start_delay;
  int reserved_338[25];
  unsigned char behaviour;
  char reserved_39d[3];
};

struct PendingSectorList {
  int reserved_0;
  Entity **items;
  int count;
  int capacity;
  int growth;
};

struct ThuggishSplicer {
  int methods;
  int reserved_4[14];
  int is_active;
  int is_awake;
  int reserved_44;
  Vec3 offset;
  int reserved_54[5];
  int position;
  int reserved_6c;
  Vec3 *facing;
  int reserved_74;
  int is_dead;
  int is_active_2;
  int is_defeated;
  int reserved_84[6];
  int floor_height;
  int radius;
  int reserved_a4[33];
  int is_in_hazard;
  unsigned short unknown_12c;
  char reserved_12e[14];
  int is_hidden;
  int reserved_140[30];
  short current_waypoint;
  char reserved_1ba[2];
  Vec3List2 patrol_path;
  int reserved_1c8[12];
  int dodge_direction;
  int reserved_1fc;
  int velocity_z;
  int reserved_204[6];
  Entity *target;
  int reserved_220[2];
  AnimatedModel *model;
  int reserved_22c;
  int is_corpse;
  int reserved_234;
  ThuggishSplicer *look_target;
  int unknown_23c;
  int reserved_240[11];
  short unknown_26c;
  char reserved_26e[6];
  AnimatedModel *state_machine;
  int reserved_278[17];
  int player;
  int reserved_2c0[2];
  Entity *player_2;
  int reserved_2cc[4];
  int can_see_target;
  unsigned char patience;
  char reserved_2e1[7];
  int health;
  int aim_target;
  Model *model_2;
  Model *wait_timer;
  Model *move_choice;
  int reserved_2fc[4];
  unsigned short is_angry;
  char reserved_30e[6];
  int shot_cooldown;
  int reserved_318;
  int extra_model;
  Model *corpse_model;
  int reserved_324[56];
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

struct SplicerObject {
  int reserved_0[205];
  int unknown_334;
  int reserved_338[25];
  unsigned char role;
  char reserved_39d[3];
};

struct Splicer3 {
  int reserved_0[138];
  AnimatedModel *animated_model;
};

struct Splicer4 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  char reserved_22c[186];
  signed char weapon_type;
  char reserved_2e7[1];
};

struct Splicer5 {
  int reserved_0[32];
  int unknown_80;
  int reserved_84[105];
  AnimatedModel *animated_model;
  int reserved_22c[92];
  int unknown_39c;
};

struct Difference2 {
  int x;
  char pad_4[4];
  int z;
};

struct SectorSlot {
  Sector *sector;
};

struct Splicer6 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[60];
  Model *model;
};

struct Splicer7 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[43];
  Model *model;
};

struct BodySlot {
  AnimatedModel *animated_model;
  int reserved_4[43];
  Attachment *attachment;
};

struct Splicer8 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[51];
  Model *model;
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

struct Splicer9 {
  int reserved_0[30];
  int unknown_78;
  int reserved_7c[155];
  int unknown_2e8;
  int reserved_2ec[45];
  char unknown_3a0[1];
  char reserved_3a1[3];
};

struct Splicer10 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[89];
  short kind;
  char reserved_392[4];
  short unknown_396;
  short unknown_398;
  char reserved_39a[18];
  int duration;
};

struct Splicer11 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[66];
  int unknown_334;
};

struct Splicer12 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  char reserved_22c[187];
  unsigned char unknown_2e7;
  int reserved_2e8[4];
  int unknown_2f8;
};

struct Splicer13 {
  int reserved_0[26];
  Vec3 *offset;
  int reserved_6c[111];
  AnimatedModel *animated_model;
  int reserved_22c[41];
  unsigned char unknown_2d0;
  char reserved_2d1[7];
  Block134 *unknown_2d8;
  int reserved_2dc[14];
  int unknown_314;
  int reserved_318[31];
  short unknown_394;
  char reserved_396[2];
};

struct Splicer14 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[52];
  unsigned char unknown_2fc;
  char reserved_2fd[3];
};

struct Splicer15 {
  int reserved_0[112];
  Vec3 *offset;
  int reserved_1c4[25];
  AnimatedModel *animated_model;
  int reserved_22c[40];
  short unknown_2cc;
  char reserved_2ce[42];
  Vec3 offset_2;
};

struct Scratch5 {
  int unknown_0;
  char pad_4[8];
};

struct Splicer16 {
  int reserved_0[112];
  Vec3 *offset;
  int reserved_1c4[25];
  AnimatedModel *animated_model;
  int reserved_22c[40];
  short unknown_2cc;
  char reserved_2ce[42];
  Vec3 offset_2;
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

struct StateFifteenHandlers {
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

struct StateThirteenHandlers {
  int update;
  int exit;
};

struct StateSixteenHandlers {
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

struct StateFourHandlers {
  int update;
  int exit;
};

struct StateZeroHandlers {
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

struct Splicer17 {
  int reserved_0[200];
  Model3 *model;
};

struct Model3 {
  int reserved_0[23];
  int unknown_5c;
  int unknown_60;
  int unknown_64;
};

struct SplicerObject2 {
  int reserved_0[26];
  int unknown_68;
  int unknown_6c;
  int unknown_70;
  int reserved_74[109];
  AnimatedModel *animated_model;
  int reserved_22c[45];
  int unknown_2e0;
  int reserved_2e4[13];
  Model *model;
  int reserved_31c[29];
  short kind;
  unsigned char variant;
  char reserved_393[1];
};

struct Splicer18 {
  int reserved_0[26];
  int unknown_68;
  int unknown_6c;
  int unknown_70;
  int reserved_74[109];
  AnimatedModel *animated_model;
  int reserved_22c[42];
  Model *model;
  char reserved_2d8[14];
  unsigned char unknown_2e6;
  unsigned char variant;
  int reserved_2e8[12];
  short unknown_318;
  char reserved_31a[2];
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

struct Splicer21 {
  int reserved_0[26];
  Vec3 *offset;
  int reserved_6c[155];
  Block58 *unknown_2d8;
  int reserved_2dc[4];
  long long distance;
};

struct PlayerView24 {
  int reserved_0[26];
  int position;
  int reserved_6c[151];
  NitroSplicer *nitro_splicer;
  int reserved_2cc[79];
  NitroSplicer *last_hit_target;
};

struct Block58 {
  int reserved_0[26];
  int unknown_68;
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

struct Block134 {
  int reserved_0[26];
  Vec3 *offset;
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

struct Node3 {
  int reserved_0[27];
  Vec3 *facing;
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

NitroSplicer *NitroSplicer_Create(NitroSplicer *, char *);
int NitroSplicer_ArriveAtWaypoint(NitroSplicer *);
void NitroSplicer_CheckStillTargeted(NitroSplicer *);
int NitroSplicer_ChooseAttackByDistance(NitroSplicer *);
int NitroSplicer_ChooseRunDirection(Enemy *);
int NitroSplicer_ChooseState(Entity *);
int NitroSplicer_Die(NitroSplicer *);
Enemy *NitroSplicer_Electrocute(Splicer11 *);
int NitroSplicer_EnterAimState(Splicer13 *);
int NitroSplicer_EnterFlee(NitroSplicer *);
int NitroSplicer_EnterReactState(Enemy *);
Enemy *NitroSplicer_EnterReaction(Enemy *);
int NitroSplicer_EnterRunToGoal(NitroSplicer *);
int NitroSplicer_EnterWalkToGoal(NitroSplicer *);
int NitroSplicer_EnterWalkWaypoints(NitroSplicer *);
int NitroSplicer_FindThrowSpot(Entity *);
int NitroSplicer_GoToThirdPoint(Splicer16 *);
int NitroSplicer_HandleMessage(NitroSplicer *, EntityMessage *);
int NitroSplicer_HasNoticedPlayer(SightEnemy *);
int NitroSplicer_IsAnimationDone(Enemy *);
int NitroSplicer_IsOutOfRange(Enemy *);
int NitroSplicer_IsPlayerClose(Splicer21 *);
int NitroSplicer_JumpToFirstWaypoint(NitroSplicer *);
void NitroSplicer_Load(SplicerObject2 *, int, AnyData *);
void NitroSplicer_LoadAnimations(Splicer3 *);
Enemy *NitroSplicer_PlayDeathCry(Enemy *);
int NitroSplicer_Render(NitroSplicer *);
int NitroSplicer_Reset(NitroSplicer *);
NitroSplicer *NitroSplicer_SetState(NitroSplicer *, int);
int NitroSplicer_ShowBurnedBody(Enemy *);
int NitroSplicer_StopElectrified(Enemy *);
int NitroSplicer_Update(NitroSplicer *, Engine *);
int NitroSplicer_UpdateAim(Entity *);
int NitroSplicer_UpdateEntrance(NitroSplicer *);
void NitroSplicer_UpdateFloorHeight(NitroSplicer *);
int NitroSplicer_UpdateRun(Enemy *);
int NitroSplicer_UpdateThrow(Enemy *);
Quad *NitroSplicer_Destroy(NitroSplicer *, int);
LeadheadSplicer *LeadheadSplicer_Create(LeadheadSplicer *, char *);
int LeadheadSplicer_BackAway(Entity *);
void LeadheadSplicer_CheckStillTargeted(LeadheadSplicer *);
int LeadheadSplicer_ChooseRetreat(Entity *);
int LeadheadSplicer_DistanceFromTarget(LeadheadSplicer *, Vec3 *);
int LeadheadSplicer_EnterFlee(LeadheadSplicer *);
int LeadheadSplicer_EnterIdleState(Splicer14 *);
int LeadheadSplicer_EnterShootOnce(Enemy *);
int LeadheadSplicer_HandleMessage(BigDaddy *, EntityMessage *);
Enemy *LeadheadSplicer_HoldShootAnimation(Enemy *);
int LeadheadSplicer_IsOnLastFrame(Enemy *);
void LeadheadSplicer_Load(Splicer18 *, int, AnyData *);
void LeadheadSplicer_LoadAnimations(Splicer4 *, int);
int LeadheadSplicer_Render(LeadheadSplicer *);
int LeadheadSplicer_Reset(LeadheadSplicer *);
LeadheadSplicer *LeadheadSplicer_SetState(LeadheadSplicer *, int);
void LeadheadSplicer_StepAroundObstacle(LeadheadSplicer *);
int LeadheadSplicer_Update(BigDaddy *);
int LeadheadSplicer_UpdateAim(Enemy *);
int LeadheadSplicer_UpdateBackAway(Enemy *);
int LeadheadSplicer_UpdateBurning(LeadheadSplicer *);
int LeadheadSplicer_UpdateChase(LeadheadSplicer *);
int LeadheadSplicer_UpdateFlee(Enemy *);
void LeadheadSplicer_UpdateFloorHeight(LeadheadSplicer *);
int LeadheadSplicer_UpdateKeepDistance(LeadheadSplicer *);
int LeadheadSplicer_UpdateNothing(LeadheadSplicer *);
int LeadheadSplicer_UpdateScript(LeadheadSplicer *);
int LeadheadSplicer_UpdateShootOnce(Enemy *);
int LeadheadSplicer_UpdateSidestep(LeadheadSplicer *);
int LeadheadSplicer_UpdateStrafeShoot(LeadheadSplicer *);
int LeadheadSplicer_UpdateWait(LeadheadSplicer *);
void LeadheadSplicer_WalkBackward(LeadheadSplicer *, int);
void LeadheadSplicer_WalkForward(LeadheadSplicer *, int);
Quad *LeadheadSplicer_Destroy(LeadheadSplicer *, int);
ThuggishSplicer *ThuggishSplicer_Create(ThuggishSplicer *, char *, int);
int ThuggishSplicer_CreateStateMachine(BigDaddy *);
void ThuggishSplicer_CheckStillTargeted(ThuggishSplicer *);
int ThuggishSplicer_EnterDeadState(Splicer9 *);
int ThuggishSplicer_EnterDeath(Enemy *);
int ThuggishSplicer_EnterPatrol(Enemy *);
int ThuggishSplicer_HandleMessage(BigDaddy *, Event *);
int ThuggishSplicer_Render(ThuggishSplicer *);
int ThuggishSplicer_Reset(ThuggishSplicer *);
BigDaddy *ThuggishSplicer_SetState(BigDaddy *, int);
int ThuggishSplicer_SlideAgainstEntity(ThuggishSplicer *, Entity *);
int ThuggishSplicer_TryStandUp(BigDaddy *);
int ThuggishSplicer_Update(BigDaddy *, Engine *);
int ThuggishSplicer_UpdateAttack(Enemy *);
int ThuggishSplicer_UpdateBackStep(Enemy *);
int ThuggishSplicer_UpdateBurning(BigDaddy *);
int ThuggishSplicer_UpdateChase(Enemy *);
int ThuggishSplicer_UpdateCutsceneAction(BigDaddy *);
void ThuggishSplicer_UpdateFloorHeight(ThuggishSplicer *);
int ThuggishSplicer_UpdateLookout(Enemy *);
int ThuggishSplicer_UpdateNothing(ThuggishSplicer *);
int ThuggishSplicer_UpdatePatrol(Enemy *);
int ThuggishSplicer_UpdateScript(ThuggishSplicer *);
int ThuggishSplicer_UpdateScriptedAction(BigDaddy *);
int ThuggishSplicer_UpdateSearch(Enemy *);
int ThuggishSplicer_UpdateSidestep(Enemy *);
int ThuggishSplicer_UpdateStrafe(Enemy *);
Quad *ThuggishSplicer_Destroy(ThuggishSplicer *, int);
void Splicer_AttachMask(Splicer6 *, unsigned int);
void Splicer_AttachMask2(Splicer7 *, unsigned int);
void Splicer_AttachMask3(Splicer8 *, unsigned int);
int Splicer_CheckSight(SightEnemy *);
void Splicer_DropLoot(Enemy *);
void Splicer_DropLoot2(Enemy *);
void Splicer_DropLoot3(Enemy *);
Enemy *Splicer_Electrocute(Splicer10 *);
int Splicer_EnterElectrified(Enemy *);
int Splicer_FaceWaypoint(Splicer15 *);
void Splicer_LoadAnimations(Splicer5 *);
int Splicer_LoadModels(Enemy *, int, int);
void Splicer_LoadShineModel(Splicer17 *);
int Splicer_PlayDeathCry(Enemy *);
int Splicer_PlayScriptedAnimation(Enemy *);
int Splicer_PlayStateAnimation(Enemy *);
int Splicer_PlayThrowAnimation(Enemy *);
void Splicer_SetScriptedRole(SplicerObject *, char *, char *, char *);
int Splicer_ShowBurntBody(Splicer12 *);
int Splicer_StartCharging(Enemy *);
int Splicer_StartRunning(Enemy *);
int Splicer_StopElectrified(Enemy *);
void Splicer_Strafe(Enemy *, char *);

#endif
