#ifndef PROPS_H
#define PROPS_H

#include "common.h"
#include "player.h"

struct PointMarker {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[10];
  Vec3 *position;
  int right;
  int facing;
  int reserved_74[10];
  int floor_height;
  int radius;
  int reserved_a4[39];
  int x;
  int height;
  int z;
};

struct Prop {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[5];
  int is_moving;
  int reserved_58[4];
  Vec3 *position;
  int right;
  int facing;
  int is_solid;
  int reserved_78;
  int is_active_2;
  int reserved_80[8];
  int radius;
  int reserved_a4[38];
  int is_hidden;
  int reserved_140;
  Prop *prop;
  int unknown_148;
  int reserved_14c[6];
  int unknown_164;
  int reserved_168[4];
  short unknown_178;
  char reserved_17a[2];
  unsigned char prop_kind;
  char reserved_17d[15];
  int unknown_18c;
  int reserved_190;
  PlayerView18 *player_view;
  int unknown_198;
  int unknown_19c;
  int unknown_1a0;
  char trigger_name[100];
  int unknown_208;
  int unknown_20c;
  int hit_damage;
  unsigned char unknown_214;
  char reserved_215[3];
  int unknown_218;
  int use_state;
  int unknown_220;
  Vec3 throw_start;
  Vec3 previous_position;
  Vec3 flight_direction;
  int reserved_248;
  int floor_height;
  int reserved_250[7];
  int has_bounced;
  Model *model;
  AnimatedModel *animated_model;
  Model *effect_model;
  unsigned char unknown_27c;
  char reserved_27d[3];
  int has_glow;
  int is_usable;
  short unknown_288;
  char reserved_28a[10];
  short spin_frame;
  char reserved_296[2];
  int is_in_reach;
  int unknown_29c;
  int unknown_2a0;
  int reserved_2a4;
  int swing_state;
  int is_flying;
  int unknown_2b0;
  Vec3 offset;
  int reserved_2c0[25];
  char hint_text[1];
  char reserved_325[3];
};

struct MedicalLever {
  int reserved_0[15];
  int unknown_3c;
  int reserved_40[10];
  int position;
  int reserved_6c[3];
  int unknown_78;
  int reserved_7c[64];
  signed char prop_type;
  char reserved_17d[243];
  AnimatedModel *animated_model;
  AnimatedModel *animated_model_2;
  int *glow_model;
  unsigned char unknown_27c;
  char reserved_27d[3];
  int unknown_280;
  int unknown_284;
  int reserved_288[2];
  int unknown_290;
  int reserved_294[2];
  int unknown_29c;
  int reserved_2a0[8];
  char unknown_2c0[100];
  char unknown_324[1];
  char reserved_325[3];
};

struct ModelView {
  int reserved_0[37];
  Block100 *unknown_94;
};

struct Lever {
  int reserved_0[79];
  int unknown_13c;
};

struct Up {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Prop2 {
  int reserved_0;
  AnimatedModel *animated_model;
};

struct PlayerView18 {
  int reserved_0[26];
  PlayerPosition *player_position;
  int reserved_6c[53];
  Inventory inventory;
};

struct PlayerPosition {
  int reserved_0;
  int unknown_4;
  int reserved_8[2];
};

struct SwingState {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Prop4 {
  int reserved_0[158];
  AnimatedModel *animated_model;
};

extern const char PointMarker_methods[];
extern const char Prop_methods[];
extern const char empty_text2[];
extern const char table_56[];

Prop *Prop_Create(Prop *, char *, int);
void Prop_BounceOffSurface(Prop *, TraceHit *, Vec3 *, int);
void Prop_Fly(Prop *);
int Prop_HandleMessage(Prop *, EntityMessage *);
void Prop_LoadGlowModel(Prop4 *, char *, int);
int Prop_LoadModel(MedicalLever *);
int Prop_Render(int);
int Prop_Reset(void);
int Prop_StartAnimation(Prop2 *);
int Prop_Update(Prop *);
void Prop_UpdateFloorHeight(void);
Quad *Prop_Destroy(Prop *, int);
PointMarker *PointMarker_Create(PointMarker *, Vec3 *);
int PointMarker_HandleMessage(PointMarker *, EntityMessage *);
int PointMarker_Render(PointMarker *);
int PointMarker_Reset(void);
int PointMarker_Update(PointMarker *);
void PointMarker_UpdateFloorHeight(PointMarker *);
Quad *PointMarker_Destroy(PointMarker *, int);
void ScriptedModel_FollowFallPath(Entity *);
void ScriptedModel_SetOffset(Entity *, int, int, int);

#endif
