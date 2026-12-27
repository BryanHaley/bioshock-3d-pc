#ifndef GRENADE_H
#define GRENADE_H

#include "common.h"
#include "enemy.h"

struct Grenade {
  int methods;
  int reserved_4[16];
  unsigned short sector;
  char reserved_46[34];
  int position;
  int reserved_6c[2];
  int is_solid;
  int reserved_78[10];
  int radius;
  int reserved_a4[40];
  Entity *thrower;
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
  Vec3 previous_position;
  Vec3 direction;
  Vec3 offset;
  unsigned char speed;
  char reserved_1b1[3];
  Holder4 *holder;
  int unknown_1b8;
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

extern const char Grenade_methods[];

Grenade *Grenade_Create(Grenade *);
void Grenade_Explode(Grenade *, Vec3 *);
int Grenade_Fly(Grenade *);
int Grenade_HandleMessage(Grenade *, EntityMessage *);
int Grenade_Render(Grenade *);
int Grenade_Reset(void);
int Grenade_Throw(Grenade *, Vec3 *, Vec3 *, Entity *, int);
int Grenade_Update(Grenade *);
void Grenade_UpdateFloorHeight(void);
Quad *Grenade_Destroy(Grenade *, int);
void Trajectory_CalculatePosition(Vec3 *, Trajectory *);
void Trajectory_CalculateSamples(Trajectory *, Vec3 *, Vec3 *);
void Trajectory_Launch(Trajectory *, Vec3 *, Vec3 *, Entity *, int, int);
void Trajectory_SetupLeg(Trajectory *, Vec3 *, int, UnusedValue *);
void Trajectory_StartNextLeg(Trajectory *, Vec3 *);

#endif
