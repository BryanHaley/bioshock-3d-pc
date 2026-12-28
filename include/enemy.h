#ifndef ENEMY_H
#define ENEMY_H

#include "common.h"
#include "collision.h"
#include "lists.h"

struct Enemy {
  MethodOffsets *methods;
  char reserved_4[2];
  unsigned short id;
  char name[52];
  int is_active;
  int reserved_40;
  unsigned short sector;
  char reserved_46[34];
  Vec3 *position;
  Vec3 *right;
  Vec3 *facing;
  int is_solid;
  int is_dead;
  int is_active_2;
  int is_defeated;
  int is_stunned;
  int reserved_88;
  int is_dying;
  int height;
  int reserved_94;
  unsigned char sector_index;
  char reserved_99[7];
  int radius;
  int reserved_a4[33];
  int is_in_hazard;
  int reserved_12c[3];
  AnyData *start_node;
  int is_hidden;
  AnimatedModel *is_visible;
  char reserved_144[5];
  unsigned char unknown_149;
  char reserved_14a[6];
  short unknown_150;
  char reserved_152[2];
  int unknown_154;
  int reserved_158[24];
  short current_waypoint;
  short waypoint_count;
  PointList waypoints;
  int path_index;
  PointList path;
  int move_speed;
  Vec3 move_direction;
  Vec3 velocity;
  int distance_squared_low;
  int distance_squared_high;
  int reserved_20c[3];
  unsigned short patrol_step;
  char reserved_21a[2];
  Entity *target;
  int target_distance_squared;
  char *angle_to_target;
  AnimatedModel *model;
  int animation;
  int is_corpse;
  int reserved_234;
  int *look_target;
  int reserved_23c;
  int moving;
  int reserved_244[2];
  Protector *protector;
  PlayerStateMachine *state_machine;
  int reserved_254;
  int loot_count;
  int reserved_25c[5];
  unsigned char kind;
  char reserved_271[3];
  AnimatedModel *state_machine_2;
  int reserved_278[7];
  int unknown_294;
  int reserved_298[4];
  AnimatedModel *animated_model;
  Entity *vent;
  Vec3 little_sister;
  PlayerView2 *player;
  int sidestep_count;
  int has_announced;
  Entity *player_2;
  int distance_to_target;
  int reserved_2d0;
  char *is_charred;
  Player *player_3;
  int can_see_target;
  short patience;
  char reserved_2e2[4];
  unsigned char gun_type;
  unsigned char variant;
  int health;
  PlayerView2 *aim_target;
  Model *model_2;
  Model *wait_timer;
  unsigned char move_choice;
  char reserved_2f9[3];
  int attack_step;
  unsigned char grab_timer;
  char reserved_301[3];
  Grenade *grenade;
  Grenade *variant_2;
  unsigned short is_angry;
  unsigned char kind_2;
  char reserved_30f[1];
  short distance_to_target_2;
  char reserved_312[2];
  short shot_cooldown;
  short shots_in_burst;
  int harvest_timer;
  int *extra_model;
  Entity *player_4;
  unsigned char unknown_324;
  char reserved_325[3];
  unsigned char back_steps;
  char reserved_329[3];
  int is_provoked;
  int reserved_330;
  unsigned int distance_to_player;
  int reserved_338;
  int distance_to_sister;
  Grenade *projectile;
  int reserved_344[8];
  int unknown_364;
  TurretStateMachine *turret_state_machine;
  int reserved_36c[8];
  int unknown_38c;
  char reserved_390[2];
  unsigned char unknown_392;
  char reserved_393[3];
  short unknown_396;
  short unknown_398;
  char reserved_39a[1];
  unsigned char unknown_39b;
  int unknown_39c;
  Vec3 home_point;
  int reserved_3ac;
  int respawns;
  int reserved_3b4[20];
  unsigned char behaviour;
  char reserved_405[3];
  int has_pending_sound;
  int has_gun_sound;
};

struct PathPoints {
  int reserved_0;
  Block21 *unknown_4;
};

struct Target7 {
  int reserved_0[26];
  Vec3 *offset;
};

struct Viewer2 {
  int reserved_0[26];
  Vec3 *offset;
  int reserved_6c;
  Vec3 *forward;
};

struct Eye {
  int work;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
};

struct Best {
  Vec3 *offset;
  Level *level_view;
  Level *level_view_2;
};

struct Target3 {
  Entity *unknown_0;
  unsigned char unknown_4;
  char reserved_5[99];
  int unknown_68;
  int reserved_6c;
  Block53 *unknown_70;
  int reserved_74[7];
  int target_height;
};

struct View3 {
  Vec3 *offset;
  int reserved_4[148];
  Target3 *target;
};

struct SightInfo {
  int unknown_0;
  int reserved_4[3];
  int unknown_10;
};

struct Enemy14 {
  int reserved_0[134];
  AnimatedModel *animated_model;
};

struct Enemy2 {
  char reserved_0[6];
  unsigned short other;
  int reserved_8[25];
  Vec3 *facing_source;
  char reserved_70[217];
  unsigned char unknown_149;
  char reserved_14a[18];
  int unknown_15c;
  int reserved_160[64];
  BoundingBox territory;
  Entity *target;
  int reserved_2dc;
  int unknown_2e0;
  int reserved_2e4;
  int sees_target;
  int reserved_2ec[39];
  Entity *player;
};

struct Enemy15 {
  int reserved_0[32];
  int unknown_80;
  int reserved_84[76];
  short unknown_1b4;
  unsigned short index;
  short index_2;
  char reserved_1ba[18];
  Vec3 *offset;
  int reserved_1d0[18];
  int unknown_218;
};

struct Block160 {
  int reserved_0[2];
  Block204 *unknown_8;
};

struct Block204 {
  int reserved_0[46];
  unsigned char unknown_b8;
};

struct Match {
  Entity *entity;
};

struct PlayerView2 {
  int reserved_0[26];
  Vec3 *position;
  int reserved_6c[3];
  int is_dead;
  int reserved_7c[5];
  int eye_height;
};

#ifndef PC
extern const long long sight_range;
extern const long long far_distance;
#endif

int Enemy_AdvancePatrolPoint(Enemy15 *);
int Enemy_ArriveAtWaypoint(LeadheadSplicer *);
int Enemy_CanSeePlayer2(LeadheadSplicer *);
int Enemy_CanSeeTarget2(Enemy2 *);
int Enemy_CatchFire(Turret *);
int Enemy_ChargeForward(NitroSplicer *);
int Enemy_ChaseForAWhile(LittleSister *);
int Enemy_ComputeAimDirection(Enemy *);
Enemy *Enemy_Electrocute(LeadheadSplicer *);
int Enemy_FaceAlongModel(SecurityCamera *);
int Enemy_FaceOpenDirection(NitroSplicer *);
int Enemy_FacePathPoint(Steinman *);
int Enemy_FireDeathTrigger(Player *);
int Enemy_FollowPathToTarget(int);
int Enemy_HasLostTarget(Enemy2 *);
int Enemy_HasReachedLastFrame(Enemy *);
int Enemy_HeadToExit(LittleSister *);
int Enemy_HoldSpecialAnimation(NitroSplicer *);
int Enemy_IsAnimationFinished(Enemy *);
int Enemy_IsFacingTarget(Enemy2 *);
int Enemy_IsOnLastFrame(Enemy14 *);
int Enemy_IsTargetInSight(int);
int Enemy_NotifyIfDead(Turret *);
int Enemy_PathToVent(LittleSister *);
Enemy *Enemy_PlayDeath(NitroSplicer *);
int Enemy_PlayMovingSound(Enemy *);
int Enemy_ResumeAfterHit(SecurityCamera *);
void Enemy_ResumeAnimation(Enemy *);
int Enemy_ResumeAnimation2(Enemy *);
int Enemy_ResumeAnimation3(Enemy *);
void Enemy_ResumeAnimationAndClear(Enemy *);
int Enemy_ResumeIfFlagged(BigDaddy *);
int Enemy_ResumeStateAfterAnimation(Player *);
int Enemy_RunUntilAnimationEnds(SecurityBot *);
int Enemy_SetFastAnimation(NitroSplicer *);
int Enemy_StartIdle(SecurityBot *);
int Enemy_StartIdleIfFree(SecurityCamera *);
int Enemy_StartSpecialAnimation(BigDaddy *);
int Enemy_StartWaiting(ThuggishSplicer *);
void Enemy_StartWalking(Enemy *, char *);
int Enemy_UpdateFacingPose(ThuggishSplicer *);
int Enemy_UpdateHurtTimer(NitroSplicer *);
int Enemy_UpdatePatrol(NitroSplicer *);
int Enemy_UpdateRun(NitroSplicer *);
int Enemy_UpdateStun(BigDaddy *);
int IsTargetInViewCone(Viewer2 *, Entity *, int, int, int);

#endif
