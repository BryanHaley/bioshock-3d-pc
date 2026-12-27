#ifndef EFFECTS_H
#define EFFECTS_H

#include "common.h"
#include "image_png.h"

struct Flame {
  int methods;
  int reserved_4[14];
  int is_in_water;
  int reserved_40;
  unsigned short unknown_44;
  char reserved_46[34];
  int own_position;
  int own_position_2;
  int own_position_3;
  int reserved_74[11];
  int radius;
  int reserved_a4[39];
  Vec3 own_position_4;
  int *player;
};

struct Records {
  int reserved_0[35];
  Block119 *unknown_8c;
  int reserved_90;
  Block120 *unknown_94;
  int reserved_98[2];
  PngImage png_image;
};

struct EntityView7 {
  int reserved_0[17];
  unsigned short sector;
};

struct EffectSlot {
  int unknown_0;
  int owner;
  Vec3 offset;
  int unknown_14;
  int sprite;
};

struct Slot2 {
  short value;
  char reserved_2[2];
  Quad *quad;
  int reserved_8[13];
  short kind;
  short time_left;
  OwnerObject *owner;
  Vec3 position;
  int distance;
  EffectModel *model;
  EffectSlot effect_slot;
  int reserved_74[9];
  Model2 *model_2;
};

struct Effect {
  MethodOffsets *methods;
  int reserved_4[15];
  short unknown_40;
  char reserved_42[2];
  unsigned char kind;
  char reserved_45[7];
  int *unknown_4c;
  int reserved_50[9];
  int unknown_74;
};

struct EffectSprites {
  TexturedQuad *textured_quad;
};

struct ElectroEffect {
  AnimatedModel *animation;
  Model *spark_model;
  int unknown_8;
  int reserved_c;
  int time_left;
};

struct EffectModel {
  AnimatedModel *model;
  int *spark;
  int is_free;
  short slot;
  char reserved_e[2];
  int time_left;
};

struct WaterBolts {
  int *unknown_0;
};

struct OwnerObject {
  int reserved_0;
  unsigned char bone_index;
  char reserved_5[55];
  int unknown_3c;
  int reserved_40[14];
  int water_target_gone;
  int reserved_7c[2];
  int unknown_84;
  int one;
  int target_dead;
  int unknown_90;
  int reserved_94[43];
  AnimatedModel *animated_model;
  int reserved_144;
  AnimatedModel *animated_model_2;
  int reserved_14c[39];
  S5430 *unknown_1e8;
  int unknown_1ec;
  int reserved_1f0[10];
  AnimatedModel *animated_model_3;
  int reserved_21c[3];
  AnimatedModel *animated_model_4;
  int reserved_22c[89];
  short splicer_kind;
  char reserved_392[30];
  int unknown_3b0;
};

struct TargetTransform {
  int unknown_0;
  int target_y;
};

struct PlayerView19 {
  int reserved_0[30];
  int player_gone;
};

struct Projectile {
  int reserved_0[26];
  int unknown_68;
  int reserved_6c[13];
  int unknown_a0;
  int reserved_a4[39];
  int owner;
  int damage;
  Vec3 offset;
  Vec3 offset_2;
  int unknown_160;
  char reserved_164[6];
  short unknown_16a;
  int reserved_16c[19];
  int unknown_1b8;
  Vec3 offset_3;
};

struct Block72 {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct Block119 {
  int reserved_0;
};

struct Block120 {
  int reserved_0[9];
  TextureManager *texture_manager;
};

struct Block171 {
  int reserved_0[21];
};

struct Flash {
  int reserved_0[66];
  int unknown_108;
  char reserved_10c[2];
  short unknown_10e;
  Vec3 *offset;
  int reserved_114;
  unsigned char unknown_118;
  char reserved_119[27];
  Block72 *unknown_134;
};

struct Effects {
  short free_slot;
  short saved_frame;
  short saved_frame_2;
  char reserved_6[38];
  Quad *particle_quad;
  PlayerView19 *player;
  Sprites2 *sprites;
  unsigned char active_count;
  char reserved_39[563];
  EffectModel **splicer_shocks;
  EffectModel **turret_shocks;
  EffectModel **bot_shocks;
  EffectModel **camera_shocks;
  EffectModel **big_daddy_shocks;
  EffectModel **water_sparks;
  WaterBolts **water_bolts;
};

extern const char Flame_methods[];

int Effects_Add(Effects *, int, Vec3 *, int, OwnerObject *);
void Effects_FreeSlot(Effects *, int);
void Effects_SetFadeAmount(int, unsigned int, int);
void Effects_SetFadeColor(int, int, int, int);
void Effects_SetQuadTextureRect(Effects *, Quad *, int, int, int, int);
void Effects_SortByDistance(Effects *);
void Effects_UpdateAndRender(Effects *);
Quad *Effects_Destroy(Effects *, int);
Flame *Flame_Create(Flame *, Vec3 *);
int Flame_Update(Flame *, int);
Quad *Flame_Destroy(Flame *, int);
EffectSprites *EffectSprites_Create(EffectSprites *);
TexturedQuad *EffectSprites_Destroy(EffectSprites *, int);
void Effect_Reset(Effect *, int);
int *EffectModel_Destroy(EffectModel *, int);
EffectSlot *EffectSlot_Copy(EffectSlot *, EffectSlot *);
ElectroEffect *ElectroEffect_Create(ElectroEffect *, unsigned int);
void Projectile_Launch(Projectile *, Vec3 *, Vec3 *, int, int);
int ReadTexturedRecordList(Records *, char *);
void SpawnFlame(int, Vec3 *, int);
void StartScreenFlash(Flash *, Color *, unsigned int);

#endif
