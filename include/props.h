#ifndef PROPS_H
#define PROPS_H

#include "common.h"
#include "entity.h"
#include "player.h"

class PointMarker : public Entity {
public:
#ifdef PC
  PointMarker(InPlace place) : Entity(place) {}
#endif
  virtual ~PointMarker();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  Vec3 x;
  Vec3 unknown_14c;
  int reserved_158;
};

// What a Prop has before its own part.
class PropBase : public Entity {
public:
  PropBase(char *name) : Entity(name) {
    prop = (Prop *)(void *)this;
    unknown_148 = NULL;
    unknown_178 = 0;
  }

  int reserved_140;
  Prop *prop;
  AnimatedModel *unknown_148;
  char reserved_14c[2];
  short first_attack_kind;
  int reserved_150;
  char reserved_154[2];
  unsigned short unknown_156;
  int reserved_158;
  char reserved_15c[2];
  unsigned short unknown_15e;
  int reserved_160;
  Model *unknown_164;
  int reserved_168[4];
  short unknown_178;
  char reserved_17a[2];
};

class Prop : public PropBase {
public:
  Prop(char *name, int is_static);
  virtual ~Prop();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  int CheckZeroKeyPress();
  int IsPlayerFacing();
  void UpdateRisingObject();
  Prop *GetDiaryTitle(unsigned int entry, unsigned int level_number);
  int Collect(int collect);
  int LootGetName(int kind);
  void BounceOffSurface(RayHit *hit, Vec3 *position, int unused_mode);
  void Fly();
  int StartAnimation();

  unsigned char prop_kind;
  char reserved_17d[3];
  Vec3 unknown_180;
  int unknown_18c;
  int reserved_190;
  Player *player;
  int unknown_198;
  int unknown_19c;
  int unknown_1a0;
  char target_name[100];
  int is_collected;
  int is_in_use;
  int hit_damage;
  unsigned char unknown_214;
  char reserved_215[3];
  int timer;
  int use_state;
  int chosen;
  Vec3 throw_start;
  Vec3 previous_position_2;
  Vec3 flight_direction;
  Vec3 unknown_248;
  Vec3 unknown_254;
  int reserved_260[3];
  int has_bounced;
  Model *model;
  AnimatedModel *animated_model;
  Model *model_2;
  unsigned char unknown_27c;
  char reserved_27d[3];
  int has_glow;
  int is_usable;
  short amount;
  char reserved_28a[2];
  int reserved_28c[2];
  short spin_frame;
  char reserved_296[2];
  Vec3 is_in_reach;
  int reserved_2a4;
  int swing_state;
  int is_flying;
  int unknown_2b0;
  Vec3 offset;
  int reserved_2c0[23];
  Vec3 unknown_31c;
  Vec3 unknown_328;
  Vec3 unknown_334;
  int reserved_340[18];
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

#ifndef PC
extern const char PointMarker_methods[];
extern const char Prop_methods[];
extern const char empty_text2[];
extern const char table_56[];
#endif

PointMarker *PointMarker_Create(PointMarker *, Vec3 *);

#endif
