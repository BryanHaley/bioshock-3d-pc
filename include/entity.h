#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"
#include "collision.h"
#include "enemy.h"
#include "lists.h"
#include "triggers.h"

struct Entity {
  int *methods;
  unsigned char type;
  char reserved_5[1];
  unsigned short id;
  char name[52];
  int is_active;
  int reserved_40;
  short sector;
  char reserved_46[2];
  int previous_position;
  int unknown_4c;
  int unknown_50;
  int is_moving;
  int reserved_58[4];
  Vec3 *position;
  Vec3 *right;
  Vec3 *facing;
  int is_solid;
  Entity *is_dead;
  int is_active_2;
  int is_defeated;
  int is_stunned;
  int is_triggered;
  int is_dying;
  char *height;
  int reserved_94;
  unsigned char sector_index;
  char reserved_99[7];
  int radius;
  int reserved_a4[5];
  int state_id;
  int reserved_bc[27];
  int is_in_hazard;
  short water_id;
  char reserved_12e[10];
  int start_node;
  int is_hidden;
  int reserved_140;
  Entity *found_target;
  char reserved_148[1];
  unsigned char unknown_149;
  char reserved_14a[2];
  short unknown_14c;
  short first_attack_kind;
  short health;
  short unknown_152;
  char reserved_154[2];
  unsigned short unknown_156;
  signed char prop_kind;
  char unknown_159[5];
  unsigned short unknown_15e;
  int reserved_160;
  int unknown_164;
  int unknown_168;
  int unknown_16c;
  int unknown_170;
  unsigned char unknown_174;
  char reserved_175[3];
  short unknown_178;
  char reserved_17a[2];
  unsigned char unknown_17c;
  char reserved_17d[35];
  int unknown_1a0;
  int unknown_1a4;
  int unknown_1a8;
  int unknown_1ac;
  int unknown_1b0;
  int unknown_1b4;
  short patrol_index;
  short patrol_point_count;
  PathPoints path_points;
  int unknown_1c4;
  int unknown_1c8;
  int unknown_1cc;
  int path_index;
  int reserved_1d4;
  char unknown_1d8[4];
  int path_length;
  int reserved_1e0[6];
  Vec3 offset;
  int reserved_204[2];
  int unknown_20c;
  Block38 *unknown_210;
  unsigned char unknown_214;
  char reserved_215[3];
  int timer;
  int unknown_21c;
  int chosen;
  int reserved_224;
  AnimatedModel *model;
  char reserved_22c[1];
  unsigned char chosen_2;
  char reserved_22e[2];
  unsigned char unknown_230;
  char reserved_231[11];
  SpriteSheet *sprite_sheet;
  int reserved_240[2];
  int unknown_248;
  Entity *unknown_24c;
  StateMachine *state_machine;
  Entity *unknown_254;
  int unknown_258;
  int unknown_25c;
  AnyData *angle_x;
  AnyData *angle_x_2;
  AnyData *angle_x_3;
  int reserved_26c;
  AnimatedModel *animated_model;
  Block162 *unknown_274;
  int reserved_278[3];
  int unknown_284;
  short unknown_288;
  short unknown_28a;
  short unknown_28c;
  char reserved_28e[2];
  short unknown_290;
  char reserved_292[22];
  AnimatedModel *animated_model_2;
  int reserved_2ac[3];
  Camera *camera;
  Block39 *unknown_2bc;
  int reserved_2c0[2];
  BigDaddy *big_daddy;
  unsigned char unknown_2cc;
  char reserved_2cd[4];
  signed char patrol_direction;
  char reserved_2d2[6];
  Target3 *target;
  unsigned int unknown_2dc;
  short unknown_2e0;
  char reserved_2e2[38];
  int unknown_308;
  char reserved_30c[2];
  unsigned char voice;
  char reserved_30f[1];
  int unknown_310;
  int is_alerted;
  int stun_timer;
  int reserved_31c[3];
  unsigned char unknown_328;
  char reserved_329[19];
  SecurityBotStateMachine *security_bot_state_machine;
  int reserved_340[20];
  short splicer_kind;
  unsigned char voice_2;
  char reserved_393[1];
  short unknown_394;
  short attack_cooldown;
  short state_delay;
  unsigned char next_patrol_index;
  unsigned char unknown_39b;
  int zero;
  Vec3 offset_3;
  int reserved_3ac;
  int unknown_3b0;
  int reserved_3b4[9];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *unknown_3f0;
  int reserved_3f4[4];
  unsigned char unknown_404;
  char reserved_405[3];
  BigDaddy *last_hit_target;
  int busy;
  int reserved_410[6];
  unsigned char grab_state;
  char reserved_429[195];
  Sector **sector_2;
  int old_count;
  int new_capacity;
  int unknown_4f8;
};

struct Machine {
  int methods;
  int owner;
  NewState *current_state;
  NewState *previous_state;
  Block124 *unknown_10;
  int reserved_14[75];
  int *cleared;
  Entity *unknown_144;
  unsigned char unknown_148;
  unsigned char unknown_149;
  char reserved_14a[6];
  short unknown_150;
  char reserved_152[6];
  short unknown_158;
  char reserved_15a[48];
  short unknown_18a;
  int reserved_18c[13];
  short *stock;
  int reserved_1c4[4];
  int *is_hack_only;
  int reserved_1d8[6];
  char unknown_1f0[40];
  char unknown_218[40];
  int unknown_240;
  int unknown_244;
  int unknown_248;
  int reserved_24c;
  int unknown_250;
  int unknown_254;
  char reserved_258[74];
  unsigned char hack_state;
  char reserved_2a3[53];
  int unknown_2d8;
  int unknown_2dc;
  int unknown_2e0;
  short unknown_2e4;
  char reserved_2e6[6];
  short unknown_2ec;
  char reserved_2ee[26];
  int unknown_308;
};

struct EntityBase {
  int methods;
  unsigned char unknown_4;
  char reserved_5[1];
  short unknown_6;
  int reserved_8[14];
  int unknown_40;
  int reserved_44[4];
  int unknown_54;
  int unknown_58;
  int unknown_5c;
  int unknown_60;
  int reserved_64[4];
  int unknown_74;
  int unknown_78;
  int reserved_7c[2];
  int unknown_84;
  int unknown_88;
  int unknown_8c;
  int reserved_90[2];
  unsigned char unknown_98;
  char reserved_99[15];
  BoundingBox coder;
};

struct Character {
  int methods;
  int reserved_4[109];
  short unknown_1b8;
  char reserved_1ba[2];
  List19 list;
  int reserved_1d0;
  List19 list_2;
  int unknown_1e8;
  Vec3 velocity;
  int reserved_1f8[5];
  Vec3 step;
  short unknown_218;
  char reserved_21a[2];
};

struct Threat {
  int reserved_0[26];
  Vec3 *offset;
};

struct PositionX {
  int unknown_0;
  char pad_4[8];
};

struct PositionZ {
  char *unknown_0;
  char pad_4[4];
  int z;
};

struct Offset2 {
  int unknown_0;
  char pad_4[4];
  int unknown_8;
};

struct Offset3 {
  int unknown_0;
  char pad_4[4];
  int unknown_8;
};

struct EntityView6 {
  int reserved_0[85];
  int unknown_154;
};

struct Object3 {
  int reserved_0;
  int unknown_4;
};

struct EntityView9 {
  int reserved_0[2];
  short unknown_8;
  char reserved_a[302];
  int unknown_138;
};

struct EntityObject {
  int reserved_0[95];
  signed char type;
  char reserved_17d[23];
  int *unknown_194;
};

struct Block21 {
  int reserved_0[3];
};

struct Block39 {
  int reserved_0[27];
};

struct ZSlot {
  int reserved_0[16];
};

struct EntityEvent {
  Entity *sender;
  Entity *receiver;
  unsigned char type;
  char pad_9[3];
  int unknown_c;
  char *data;
};

struct NearPosition {
  char pad_0[4];
  int left_y;
  int unknown_8;
};

struct Position10 {
  Vec3 *front_right;
  char pad_4[4];
  int player_left_z;
};

struct Difference4 {
  char *unknown_0;
  char pad_4[8];
};

struct Message5 {
  int reserved_0[2];
  unsigned char id;
  char reserved_9[7];
  Vec3 *data;
};

struct Object4 {
  int reserved_0[80];
  int unknown_140;
  int reserved_144[5];
  S4611 *unknown_158;
  int reserved_15c[3];
  short unknown_168;
  char reserved_16a[4014];
  ActionHandlers action_handlers;
  int reserved_112c[8];
  int is_done;
};

struct Message7 {
  int reserved_0[2];
  unsigned char unknown_8;
};

extern const char EntityView_methods[];
extern const char Machine_methods[];
extern const char EntityBase_methods[];
extern const char Character_methods[];
extern const char table_21[];
extern const char table_22[];
extern const char table_57[];

Entity *Entity_Alert(Entity *);
void Entity_ApplyMovement(Entity *);
int Entity_CanSeePoint(int *, Vec3 *);
int Entity_CollectVents(Entity *);
int Entity_CountDownStateTimer(SecurityDevice *);
int Entity_FindPathTo(Entity *, Entity *);
int Entity_FinishAnimation(Entity *);
int Entity_GetDistanceTo(Entity *, Vec3 *);
void Entity_GetFacing(Vec3 *, Entity *);
int Entity_GetHorizontalDistance(Entity *, Vec3 *);
char *Entity_GetName(Entity *);
void Entity_GetPosition(Vec3 *, Entity *);
void Entity_GetPreviousPosition(Vec3 *, Entity *);
int Entity_HandleTrailMessage(Entity *, Message5 *);
int Entity_IsHackFinished(SecurityDevice *);
int Entity_IsPlayerFacing(EntityObject *);
int Entity_IsWithinRange(Sister *, Threat *, int);
int Entity_MoveToward(Entity *, int *, Vec3 *, int, int);
void Entity_OnMessage(EntityView9 *, int);
int Entity_RaiseSlightly(EntityView6 *);
void Entity_RenderPlayerBox(int *);
void Entity_SetHealth(Entity *, int);
int Entity_SetName(Entity *, char *);
Vec3 *Entity_SetPosition(EntityPosition *, Vec3 *);
int Entity_SetType(EntityView5 *, unsigned int);
LevelView *Entity_SetupTutorialLoot(Entity *, int, int, int);
void Entity_UpdateModelVisibility(Entity *);
void Entity_UpdateRisingObject(Entity *);
EntityView *AnimatedEntity_Create(EntityView *, char *);
Quad *AnimatedEntity_Destroy(EntityView *, int);
Character *Character_Create(Character *, char *);
Quad *Character_Destroy(Character *, int);
EntityBase *EntityBase_Create(EntityBase *, char *);
Quad *EntityBase_Destroy(EntityBase *, int);
Machine *Machine_Create(Machine *, char *);
Quad *Machine_Destroy(Machine *, int);
void Object_CacheHandle(Object3 *);
void Object_MoveAlongDirection(int, char *);
int CollectLinkedBoneIndexes(Object4 *, Message7 *);
int SendEntityEvent(int, Entity *, Entity *, int, int, char *);

#endif
