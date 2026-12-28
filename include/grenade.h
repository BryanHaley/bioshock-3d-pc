#ifndef GRENADE_H
#define GRENADE_H

#include "common.h"
#include "enemy.h"
#include "entity.h"

class Grenade : public Entity {
public:
  Grenade();
  virtual ~Grenade();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void Explode(Vec3 *position);
  int Fly();
  int Throw(Vec3 *start, Vec3 *direction, AnimatedEntity *thrower, int speed);

  int reserved_140;
  AnimatedEntity *thrower;
  int reserved_148[6];
  int unknown_160;
  Model *model;
  int reserved_168;
  int unknown_16c;
  int is_thrown;
  int is_held;
  int has_bounced;
  int is_exploding;
  Vec3 origin;
  Vec3 previous_position_2;
  Vec3 direction;
  Vec3 offset;
  unsigned char speed;
  char reserved_1b1[3];
  Holder4 *holder;
  int unknown_1b8;
  int reserved_1bc[3];
};

struct Trajectory {
  int reserved_0;
  int start_x;
  int start_y;
  int start_z;
  Vec3 target;
  int position_x;
  int position_y;
  int position_z;
  int end_x;
  int end_y;
  int end_z;
  int is_finished;
  int arc_angle;
  int leg_length;
  int leg_count;
  int leg;
  short sample_index;
  char reserved_4a[2];
  Entity *thrower;
  int has_arc;
  PathPoints samples;
  int sample_count;
  int sample_capacity;
  int sample_growth;
  int scale_x;
  int scale_y;
  int scale_z;
};

struct Holder4 {
  int reserved_0[26];
  Block174 *unknown_68;
};

struct Block174 {
  int reserved_0;
  int unknown_4;
};

struct FlightState {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct UseState {
  int unknown_0;
  int unknown_4;
};

#ifndef PC
extern const char Grenade_methods[];
#endif

void Trajectory_CalculateSamples(Trajectory *, Vec3 *, Vec3 *);
void Trajectory_Launch(Trajectory *, Vec3 *, Vec3 *, Entity *, int, int);
void Trajectory_SetupLeg(Trajectory *, Vec3 *, int, UnusedValue *);
void Trajectory_StartNextLeg(Trajectory *, Vec3 *);

#endif
