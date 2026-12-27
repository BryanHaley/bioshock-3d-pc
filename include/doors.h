#ifndef DOORS_H
#define DOORS_H

#include "common.h"

struct Door {
  int methods;
  int reserved_4;
  char name[52];
  int is_active;
  int reserved_40[5];
  int is_moving;
  int reserved_58[4];
  int position;
  int reserved_6c[2];
  int is_solid;
  int reserved_78[10];
  int radius;
  int reserved_a4[39];
  Model *model;
  Model *glow_model;
  int reserved_148[4];
  int unknown_158;
  Opener *opener;
  int reserved_160;
  Model *second_model;
  int reserved_168;
  LevelView *is_locked;
  int has_visitor;
  unsigned char open_state;
  unsigned char kind;
  char reserved_176[2];
  Engine *closed_x;
  LevelView *closed_y;
  LevelView *closed_z;
  int reserved_184[30];
  int open_timer;
  int unknown_200;
  int y;
  int z;
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z_2;
  unsigned char extra_file_count;
  char reserved_219[3];
  LevelView *offset;
  int reserved_220[175];
  int slide_x;
  int normal_z;
  int slide_z;
  int unknown_4e8;
  int list_items;
  int list_count;
  int list_capacity;
  int list_growth;
  int reserved_4fc;
  unsigned char yaw;
  char reserved_501[3];
  int position_x;
  int position_y;
  int position_z;
  AnyData *angle_y;
  AnyData *angle_x_3;
  int angle_z;
  int reserved_51c[3];
  int is_sound_pending;
};

struct Lock {
  int methods;
  int reserved_4[14];
  int is_active;
  int reserved_40[10];
  Vec3 *position;
  int reserved_6c[2];
  int is_solid;
  int is_dead;
  int is_active_2;
  int reserved_80[4];
  int height;
  int reserved_94[3];
  int radius;
  int reserved_a4[15];
  AnimatedModel *animated_model;
  int reserved_e4[22];
  int is_hidden;
  Model *model;
  Model *light_model;
  AnimatedModel *animated_model_2;
  int reserved_14c[3];
  unsigned char lock_kind;
  char trigger_name[103];
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z;
  AnyData *angle_x_3;
  AnyData *angle_x_4;
  int z_2;
  char door_name[100];
  Door *door;
  int *unknown_240;
};

struct Visitor {
  int reserved_0;
  signed char visitor_type;
  char reserved_5[3];
};

struct Cover {
  int reserved_0[134];
  int unknown_218;
};

struct Opener {
  int reserved_0[142];
  Block122 *unknown_238;
};

struct OpenerPosition {
  char pad_0[4];
  int unknown_4;
  char pad_8[4];
};

struct PlayerView8 {
  int reserved_0[153];
  int voice_length;
  int voice_timer;
  int is_voice_playing;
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

struct Block122 {
  int reserved_0[29];
  int unknown_74;
};

struct HelpText3 {
  char pad_0[25114];
  short unknown_621a;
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

extern const char Door_methods[];
extern const char IntList_methods2[];
extern const char Lock_methods[];

Door *Door_Create(Door *, char *);
int Door_HandleMessage(Door *, EntityMessage *);
int Door_HandleVisitor(Door *, Visitor *);
void Door_LoadGlowModel(Door *, char *, int);
Model *Door_LoadModel(Door *);
int Door_Render(Door *);
int Door_Reset(void);
void Door_SetAreaEnd(Door *, SecondPoint *);
void Door_SetAreaStart(Door *, Vec3 *);
int Door_TurnSecondModel(int, int);
int Door_Update(Door *);
void Door_UpdateFloorHeight(void);
LevelView *Door_UpdateMovement(Door *);
Quad *Door_Destroy(Door *, int);
Lock *Lock_Create(Lock *, char *);
int Lock_HandleMessage(Lock *, EntityMessage *);
void Lock_Ignore(int, TriggerZone *);
void Lock_LoadGlowModel(Lock *, char *, int);
Position11 **Lock_LoadModels(Lock *);
int Lock_Render(Lock *);
int Lock_Reset(void);
void Lock_SetFirstVector(Lock *, Vector *);
void Lock_SetSecondVector(Lock *, Vector *);
int Lock_Update(Lock *);
void Lock_UpdateFloorHeight(void);
LevelView *Lock_UpdateHints(Lock *);
Quad *Lock_Destroy(Lock *, int);

#endif
