#ifndef EFFECTS_H
#define EFFECTS_H

#include "common.h"
#include "entity.h"

class Flame : public Entity {
public:
  Flame(Vec3 *position);
  virtual ~Flame();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  Vec3 own_position_4;
  int *player;
};

struct Records {
  int reserved_0[35];
  Block119 *unknown_8c;
  int reserved_90;
  Block120 *unknown_94;
  int reserved_98[2];
  int png_image[23];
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
  Model *model_2;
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

class EffectSprites {
public:
  EffectSprites();
  ~EffectSprites();

  Sprite *textured_quad;
};

class ElectroEffect {
public:
  ElectroEffect(unsigned int target_kind);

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

#ifndef PC
extern const char Flame_methods[];
#endif

void Effects_SetFadeAmount(int, unsigned int, int);
void Effects_SetFadeColor(int, int, int, int);
void Effect_Reset(Effect *, int);
void EffectModel_Destroy(EffectModel *, int);
EffectSlot *EffectSlot_Copy(EffectSlot *, EffectSlot *);
void Projectile_Launch(Projectile *, Vec3 *, Vec3 *, int, int);
void SpawnFlame(int, Vec3 *, int);

#endif
