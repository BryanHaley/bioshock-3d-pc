#ifndef TONICS_H
#define TONICS_H

#include "common.h"

struct GeneMachine {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[5];
  int is_moving;
  int reserved_58[4];
  Vec3 *position;
  int reserved_6c[2];
  int is_solid;
  int reserved_78;
  int is_active_2;
  int reserved_80[8];
  int radius;
  int reserved_a4[58];
  int unknown_18c;
  int reserved_190;
  Player *player;
  int unknown_198;
  int unknown_19c;
  int unknown_1a0;
  char target_name[100];
  int unknown_208;
  int is_in_use;
  int reserved_210[24];
  Model *model;
  int reserved_274;
  Model *model_2;
  int reserved_27c[7];
  int is_open;
  int reserved_29c[9];
  char unknown_2c0[200];
  signed char category;
  unsigned char item;
  char reserved_38a[2];
};

struct Machine3 {
  int reserved_0[176];
  char unknown_2c0[200];
  unsigned char unknown_388;
  unsigned char tonic_id;
};

struct Shelf {
  char reserved_0[2];
  short unknown_2;
  int reserved_4;
  unsigned short *unknown_8;
};

struct Message4 {
  int reserved_0[2];
  unsigned char unknown_8;
};

extern const char GeneMachine_methods[];
extern const char text_onics_improve_your_ability[];

GeneMachine *GeneMachine_Create(GeneMachine *, char *, int);
int GeneMachine_HandleMessage(GeneMachine *, Message4 *);
int GeneMachine_Render(GeneMachine *);
char *GeneMachine_SetTonic(Machine3 *, AnyData *, int);
int GeneMachine_Update(GeneMachine *);
Quad *GeneMachine_Destroy(GeneMachine *, int);
char *TonicType_GetName(int, int);

#endif
