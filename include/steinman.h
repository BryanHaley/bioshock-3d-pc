#ifndef STEINMAN_H
#define STEINMAN_H

#include "common.h"

struct Steinman {
  int methods;
  signed char type;
  char reserved_5[55];
  int is_active;
  int reserved_40;
  unsigned short sector;
  char reserved_46[2];
  Vec3 previous_position;
  int is_moving;
  int reserved_58[4];
  Vec3 *position;
  int right;
  int facing;
  int is_solid;
  int is_dead;
  int is_active_2;
  int is_defeated;
  int is_stunned;
  int reserved_88;
  int is_dying;
  int height;
  int reserved_94[2];
  int floor_height;
  int radius;
  int reserved_a4[38];
  int is_hidden;
  int reserved_140;
  Steinman *is_playing;
  AnimatedModel *scene_model;
  int reserved_14c[6];
  int is_glowing;
  int reserved_168[4];
  short unknown_178;
  char reserved_17a[2];
  SteinmanStateMachine *state_machine;
  List *list;
  List *list_2;
  List *list_3;
  StateThree *state_three;
  List *list_4;
  List *list_5;
  StateSix *state_six;
  List *list_6;
  StateEight *state_eight;
  List *list_7;
  StateTen *state_ten;
  List *list_8;
  StateTwelve *state_twelve;
  short unknown_1b4;
  char reserved_1b6[6];
  Vec3 direction;
  int spawn_list_methods;
  Vec3 *spawn_point;
  int path_index;
  int spawn_capacity;
  int path_points;
  short path_length;
  char reserved_1de[2];
  Target12 *target;
  int is_alerted;
  int move_speed;
  int stun_timer;
  int is_loot_shown;
  Model *gun_model;
  unsigned short dodge_direction;
  char reserved_1fa[2];
  long long distance_to_player;
  short distance_squared_low;
  short dodge_timer;
  short distance_squared_high;
  short burst_size;
  short move_timer;
  short should_return;
  unsigned char light_hit_count;
  char reserved_211[3];
  int is_charred;
  AnimatedModel *patrol_step;
  int target_2;
  int target_distance_squared;
  Model *angle_to_target;
  AnimatedModel *model;
  int reserved_22c[2];
  unsigned char unknown_234;
  char reserved_235[27];
  StateMachine *state_machine_2;
  int reserved_254[8];
  AnimatedModel *state_machine_3;
  int reserved_278[6];
  unsigned short unknown_290;
  char reserved_292[54];
  int player;
  unsigned char distance_to_target;
  char reserved_2cd[67];
  short distance_to_target_2;
  char reserved_312[10];
  short extra_model;
  char reserved_31e[10];
  int unknown_328;
  int reserved_32c[28];
  int unknown_39c;
};

struct NameString {
  NameData *name_data;
  char *name;
};

struct NameData {
  NameBuffer *max_length;
};

struct Difference {
  int x;
  char pad_4[4];
  int z;
};

struct Steinman3 {
  int reserved_0[30];
  int unknown_78;
};

struct Steinman4 {
  int reserved_0[33];
  int unknown_84;
  int reserved_88[100];
  AnimatedModel *animated_model;
  int reserved_21c;
  int unknown_220;
};

struct Slot25 {
  int reserved_0[96];
  DoomedState *doomed_state;
};

struct Target12 {
  int reserved_0[26];
  Vec3 *position;
  int reserved_6c;
  Vec3 *facing;
  int reserved_74[149];
  Steinman *last_killed;
  int reserved_2cc[79];
  Steinman *last_hit_target;
};

extern const char table_4[];
extern const char table_12[];
extern const char Steinman_methods[];
extern const char table_23[];
extern const long long steinman_too_close_distance;
extern const long long steinman_far_distance;
extern const long long steinman_dodge_min_range;
extern const long long steinman_dodge_max_range;
extern const char table_60[];

Steinman *Steinman_Create(Steinman *, char *, int);
void Steinman_CreateModels(Steinman *);
int Steinman_CheckPlayerVisible(Steinman *);
void Steinman_CheckStillTargeted(Steinman *);
void Steinman_ChooseDodge(Steinman *);
int Steinman_DistanceFromTarget(Steinman *, Vec3 *);
Enemy *Steinman_Electrocute(Steinman4 *);
Enemy *Steinman_EnterDeathState(Steinman *);
int Steinman_EnterDodge(Steinman *);
Enemy *Steinman_EnterKeepDistance(Steinman *);
Enemy *Steinman_EnterStandShoot(Steinman *);
void Steinman_FindPlayer(Steinman *);
void Steinman_FireGun(Enemy *, int);
int Steinman_HandleMessage(Steinman *, EntityMessage *);
int Steinman_IsAlerted(Steinman *, int, long long *);
int Steinman_IsAnimationDone(Steinman *);
int Steinman_IsOutsideDodgeRange(Steinman *);
void Steinman_LoadAnimations(Steinman *, char *, char *, char *);
int Steinman_Render(Steinman *);
int Steinman_Reset(Steinman *);
int Steinman_ReturnToIdle(Steinman *);
void Steinman_SetPreviousPosition(Steinman *, Vec3 *);
Steinman *Steinman_SetState(Steinman *, int);
Enemy *Steinman_StartThrow(Steinman *);
int Steinman_Trigger(Steinman3 *);
int Steinman_Update(Steinman *);
void Steinman_UpdateAlerted(Steinman *);
int Steinman_UpdateAnimation(Steinman *);
int Steinman_UpdateDodgeShoot(Steinman *);
int Steinman_UpdateElectrocuted(Steinman *);
void Steinman_UpdateFloorHeight(Steinman *);
int Steinman_UpdateKeepDistance(Steinman *);
int Steinman_UpdateReturnToStart(Steinman *);
int Steinman_UpdateStandShoot(Steinman *);
Quad *Steinman_Destroy(Steinman *, int);

#endif
