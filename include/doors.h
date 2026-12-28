#ifndef DOORS_H
#define DOORS_H

#include "common.h"
#include "collision.h"
#include "entity.h"
#include "lists.h"

class Door : public Entity {
public:
  Door(char *name);
  virtual ~Door();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  int HandleVisitor(AnimatedEntity *visitor);
  Level *UpdateMovement();

  Model *model;
  Model *glow_model;
  int reserved_148[4];
  int unknown_158;
  AnimatedEntity *opener;
  int reserved_160;
  Model *second_model;
  int reserved_168;
  Level *is_locked;
  int has_visitor;
  unsigned char open_state;
  unsigned char kind;
  char reserved_176[2];
  BaseEngine *closed_x;
  Level *closed_y;
  Level *closed_z;
  BoundingBox unknown_184;
  int open_timer;
  int reserved_200[7];
  Level *offset;
  int reserved_220[10];
  Vec3 unknown_248;
  Vec3 unknown_254;
  int reserved_260[14];
  Vec3 unknown_298;
  int reserved_2a4[30];
  Vec3 unknown_31c;
  Vec3 unknown_328;
  Vec3 unknown_334;
  int reserved_340[103];
  int slide_x;
  int reserved_4e0;
  int slide_z;
  IntList unknown_4e8;
  int reserved_4fc;
  unsigned char yaw;
  char reserved_501[3];
  Vec3 position_x;
  AnyData *angle_y;
  AnyData *angle_x_3;
  int angle_z;
  int reserved_51c[3];
  int is_sound_pending;
};

class Lock : public Entity {
public:
  Lock(char *name);
  virtual ~Lock();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  Level *UpdateHints();

  Model *model;
  Model *light_model;
  AnimatedModel *animated_model_2;
  Vec3 unknown_14c;
  unsigned char lock_kind;
  char reserved_159[3];
  int reserved_15c[7];
  Vec3 unknown_178;
  BoundingBox unknown_184;
  int reserved_1fc[6];
  Vec3 unknown_214;
  Vec3 unknown_220;
  Vec3 unknown_22c;
  int reserved_238;
  Door *door;
  int *unknown_240;
};

struct Cover {
  int reserved_0[134];
  int unknown_218;
};

struct OpenerPosition {
  char pad_0[4];
  int unknown_4;
  char pad_8[4];
};

struct Position8 {
  int unknown_0;
  char *unknown_4;
  int unknown_8;
};

struct SecondTrigger {
  int reserved_0[29];
  int unknown_74;
};

struct Position11 {
  int reserved_0[16];
};

struct Cover2 {
  int reserved_0[134];
  int unknown_218;
};

struct ThirdTrigger {
  int reserved_0[29];
  int unknown_74;
};

struct PlayerEntity {
  int reserved_0[36];
  int unknown_90;
};

#ifndef PC
extern const char Door_methods[];
extern const char IntList_methods2[];
extern const char Lock_methods[];
#endif

int Door_TurnSecondModel(int, int);
void Lock_Ignore(int, TriggerZone *);

#endif
