#ifndef BIG_DADDY_H
#define BIG_DADDY_H

#include "common.h"
#include "lists.h"
#include "sprite.h"

struct BigDaddy {
  int methods;
  int reserved_4;
  char name[4];
  Function update;
  int exit;
  int reserved_14[10];
  int is_active;
  int reserved_40;
  unsigned short sector;
  char reserved_46[2];
  Vec3 previous_position;
  int is_moving;
  int reserved_58[4];
  int position;
  int right;
  int facing;
  int is_solid;
  int is_dead;
  int is_active_2;
  int is_defeated;
  int is_stunned;
  int reserved_88[2];
  char *height;
  int reserved_94;
  unsigned char sector_index;
  char reserved_99[3];
  int floor_height;
  int radius;
  int reserved_a4[4];
  int transition_count;
  unsigned char state_id;
  char reserved_b9[111];
  int is_in_hazard;
  int reserved_12c;
  int unknown_130;
  int reserved_134[2];
  int is_hidden;
  int reserved_140[30];
  short current_waypoint;
  short waypoint_count;
  Vec3List waypoints;
  int reserved_1d0[2];
  EdgePoint *path_points;
  int path_length;
  int reserved_1e0[2];
  int move_speed;
  int reserved_1ec[3];
  Vec3 velocity;
  int reserved_204[6];
  Entity *target;
  int reserved_220[2];
  AnimatedModel *model;
  int animation;
  int reserved_230[2];
  BigDaddy *look_target;
  int unknown_23c;
  char reserved_240[2];
  short first_attack_kind;
  char reserved_244[6];
  unsigned short unknown_24a;
  char reserved_24c[6];
  unsigned short unknown_252;
  int reserved_254;
  int loot_count;
  int unknown_25c;
  int unknown_260;
  int unknown_264;
  int reserved_268;
  short unknown_26c;
  char reserved_26e[2];
  unsigned char kind;
  char reserved_271[3];
  AnimatedModel *state_machine;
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
  char sister_name[12];
  int sidestep_count;
  int reserved_2c4[3];
  Vec3 waypoints_passed;
  int reserved_2dc[3];
  int health;
  int reserved_2ec[4];
  int attack_step;
  int reserved_300;
  int grenade;
  int variant;
  unsigned char is_angry;
  char reserved_30d[3];
  short distance_to_target;
  char reserved_312[2];
  int shot_cooldown;
  int harvest_timer;
  short extra_model;
  char reserved_31e[2];
  Entity *player;
  unsigned char unknown_324;
  char reserved_325[3];
  int unknown_328;
  int is_provoked;
  Model *corpse_box;
  int distance_to_player;
  char *angle_to_player;
  int distance_to_sister;
  Effect *effect;
  Quad quad;
};

struct PointZ {
  int name_data;
};

struct Scratch3 {
  int unknown_0;
  int point_z;
  int unknown_8;
};

struct Offset {
  int unknown_0;
  int unknown_4;
  int sound_name;
};

struct Point3 {
  int unknown_0;
  int unknown_4;
};

struct BigDaddy8 {
  int reserved_0[32];
  int unknown_80;
  int reserved_84[105];
  AnimatedModel *animated_model;
};

struct BigDaddy9 {
  int reserved_0[138];
  AnimatedModel *animated_model;
};

struct VelocityYz {
  int unknown_0;
  int unknown_4;
};

struct BigDaddy11 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[17];
  unsigned char unknown_270;
  char reserved_271[191];
  Model *model;
  int reserved_334[3];
  Grenade *grenade;
};

struct Enemy8 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[40];
  int unknown_2cc;
  int reserved_2d0[6];
  int unknown_2e8;
  int reserved_2ec[7];
  int attack_count;
  int reserved_30c[62];
  unsigned char unknown_404;
  char reserved_405[3];
};

struct Message3 {
  int type;
  char *data;
  char pad_8[4];
};

struct Targets {
  int target;
  int reserved_4[64];
  int player;
};

struct BigDaddy3 {
  int reserved_0[135];
  int *unknown_21c;
  int reserved_220[51];
  Vec3 offset;
};

struct Direction {
  char *unknown_0;
  char pad_4[8];
};

struct BigDaddy4 {
  int reserved_0[135];
  int *unknown_21c;
  int unknown_220;
  int reserved_224;
  AnimatedModel *animated_model;
  int reserved_22c[18];
  AnimatedModel *animated_model_2;
  int reserved_278[29];
  Vec3 offset;
  int reserved_2f8[8];
  int unknown_318;
};

struct Scratch4 {
  char *unknown_0;
  char pad_4[8];
};

struct BigDaddy12 {
  int reserved_0[138];
  AnimatedModel *animated_model;
  int reserved_22c[33];
  Entity *unknown_2b0;
};

struct BigDaddy13 {
  int reserved_0[33];
  int unknown_84;
  int reserved_88[104];
  AnimatedModel *animated_model;
  int reserved_22c[59];
  int unknown_318;
  int reserved_31c[2];
  unsigned char unknown_324;
  char reserved_325[7];
  int unknown_32c;
};

struct BigDaddy5 {
  int reserved_0[135];
  int *unknown_21c;
  int reserved_220[2];
  AnimatedModel *animated_model;
  int reserved_22c[48];
  Vec3 offset;
};

struct PreviousState {
  int reserved_0[2];
  Function callback;
  int reserved_c;
  int exit_callback;
};

struct BigDaddy14 {
  int reserved_0[31];
  int unknown_7c;
  int reserved_80[125];
  AnimatedModel *animated_model;
};

struct Target5 {
  int reserved_0[110];
  short unknown_1b8;
  short unknown_1ba;
  int reserved_1bc[2];
};

struct BigDaddy6 {
  int reserved_0[122];
  char *speed;
  int reserved_1ec[12];
  int player;
  int reserved_220[2];
  AnimatedModel *animated_model;
  int unknown_22c;
  int reserved_230[16];
  unsigned char unknown_270;
  char reserved_271[3];
  AnimatedModel *animated_model_2;
  int reserved_278[14];
  Entity *unknown_2b0;
  int reserved_2b4[25];
  int unknown_318;
  int reserved_31c;
  Entity *target;
  int reserved_324[2];
  int unknown_32c;
  int reserved_330;
  unsigned int unknown_334;
};

struct StateOne2 {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateTwo2 {
  int reserved_0[2];
  int enter;
};

struct StateTwoHandlers {
  int update;
  int exit;
};

struct StateThree2 {
  int reserved_0[2];
  int enter;
};

struct StateFour2 {
  int reserved_0[2];
  int enter;
};

struct StateFive {
  int reserved_0[2];
  int enter;
};

struct StateFiveHandlers {
  int update;
  int exit;
};

struct StateSix2 {
  int reserved_0[2];
  int enter;
};

struct StateSixHandlers {
  int update;
  int exit;
};

struct StateSeven2 {
  int reserved_0[2];
  int enter;
};

struct StateSevenHandlers {
  int update;
  int exit;
};

struct StateEight2 {
  int reserved_0[2];
  int enter;
};

struct StateNineHandlers {
  int update;
  int exit;
};

struct StateTen2 {
  int reserved_0[2];
  int enter;
};

struct StateEleven2 {
  int reserved_0[2];
  int enter;
};

struct StateElevenHandlers {
  int update;
  int exit;
};

struct Slots {
  int reserved_0[2];
  int enter;
};

struct StateTwelve2 {
  int reserved_0[2];
  int enter;
};

struct Vent2 {
  int reserved_0[2];
  int enter;
  int update;
  int exit;
};

struct StateThreeHandlers {
  int update;
  int exit;
};

struct StateEightHandlers {
  int update;
  int exit;
};

struct StateTenHandlers {
  int update;
  int exit;
};

struct StateTwelveHandlers {
  int update;
  int exit;
};

struct Slot24 {
  int reserved_0[158];
  DoomedState *doomed_state;
};

extern const char table_3[];
extern const char table_11[];
extern const char BigDaddy_methods[];
extern const char text_splicer_bread_m3d[];

BigDaddy *BigDaddy_Create(BigDaddy *, char *, int);
void BigDaddy_CheckStillTargeted(BigDaddy *);
int BigDaddy_ChooseAttack(Enemy *);
void BigDaddy_DrawDebugPath(BigDaddy *);
int BigDaddy_EndStun(BigDaddy *);
int BigDaddy_EnterElectrified(BigDaddy13 *);
int BigDaddy_EnterFaceState(BigDaddy3 *);
int BigDaddy_EnterFollowState(BigDaddy *);
int BigDaddy_EnterGuardSister(Enemy *);
int BigDaddy_EnterIdleState(BigDaddy14 *);
int BigDaddy_EnterWalk(Enemy *);
int BigDaddy_FaceTarget(BigDaddy5 *);
int BigDaddy_FindTarget(BigDaddy *);
int BigDaddy_HandleMessage(BigDaddy *, EntityMessage *);
int BigDaddy_LaunchProjectile(Enemy *);
void BigDaddy_LoadBouncerAnimations(BigDaddy8 *);
int BigDaddy_LoadModel(BigDaddy11 *, AnyData *);
void BigDaddy_LoadRosieAnimations(BigDaddy9 *);
int BigDaddy_PlayAnimationSounds(BigDaddy *);
int BigDaddy_PlayAttackAnimation(Enemy8 *);
int BigDaddy_PushOutOfContact(BigDaddy *, Vec3 *, Vec3 *);
int BigDaddy_Render(BigDaddy *);
int BigDaddy_Reset(BigDaddy *);
int BigDaddy_ReturnToPreviousState(BigDaddy *);
BigDaddy *BigDaddy_SetState(BigDaddy *, int);
int BigDaddy_ShakeCameraOnStep(Enemy *);
int BigDaddy_StartAttack(BigDaddy12 *);
int BigDaddy_StartWalking(Enemy *);
int BigDaddy_Update(BigDaddy *, Engine *);
int BigDaddy_UpdateApproach(Enemy *);
int BigDaddy_UpdateAttack(Enemy *);
int BigDaddy_UpdateChase(Entity *);
int BigDaddy_UpdateElectrified(BigDaddy *);
void BigDaddy_UpdateFloorHeight(BigDaddy *);
int BigDaddy_UpdateFollowSister(Enemy *);
int BigDaddy_UpdateGuardSister(BigDaddy6 *);
int BigDaddy_UpdateGunAttack(Enemy *);
int BigDaddy_UpdateHitState(BigDaddy *);
int BigDaddy_UpdateSpecialMove(BigDaddy *);
int BigDaddy_UpdateSwipeAttack(BigDaddy4 *);
Quad *BigDaddy_Destroy(BigDaddy *, int);

#endif
