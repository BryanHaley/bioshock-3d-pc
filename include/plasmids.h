#ifndef PLASMIDS_H
#define PLASMIDS_H

#include "common.h"

struct Weapon2 {
  int methods;
  int reserved_4[4];
  int result;
  int unknown_18;
};

struct Incinerate {
  int methods;
  int reserved_4[3];
  unsigned char unknown_10;
  char reserved_11[3];
  unsigned char *stage;
  unsigned char *unknown_18;
  Shooter *owner;
  TraceHit *hit;
  char unknown_24[50];
  char reserved_56[1];
  unsigned char is_cast_pending;
};

struct Electrobolt {
  int methods;
  int reserved_4[3];
  unsigned char unknown_10;
  char reserved_11[3];
  unsigned char *unknown_14;
  unsigned char *unknown_18;
  PlayerView7 *owner;
  TraceHit *hit;
  char unknown_24[50];
  char reserved_56[1];
  unsigned char is_cast_pending;
};

struct Telekinesis {
  int methods;
  int reserved_4[6];
  Entity *unknown_1c;
  int reserved_20;
  char unknown_24[50];
  char reserved_56[2];
};

struct PlayerView7 {
  int reserved_0[80];
  PlayerView5 player_view;
  int reserved_174[50];
  SpriteSheet *hud_images;
  int reserved_240[102];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *aimed_entity;
};

struct Muzzle {
  S4876 *unknown_0;
  int unknown_4;
  S4877 *unknown_8;
  int unknown_c;
};

struct CameraDirection {
  char *work;
  char *unknown_4;
  int unknown_8;
};

struct Start {
  int eye_x;
  int start_y;
  int start_z;
  int unknown_c;
};

struct Shooter {
  int reserved_0[26];
  Block52 *unknown_68;
  int reserved_6c[53];
  PlayerView5 player_view;
  int reserved_174[50];
  SpriteSheet *hud_images;
  int reserved_240[102];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *aimed_entity;
};

struct PlasmidEffects {
  short unknown_0;
  char reserved_2[42];
  TexturedQuad *flame_sprite;
  Entity *player;
  int unknown_34;
  unsigned char unknown_38;
  char reserved_39[563];
  ElectroEffect **splicer_effects;
  ElectroEffect **daddy_effects;
  ElectroEffect **camera_effects;
  ElectroEffect **turret_effects;
  ElectroEffect **spark_effects;
  ElectroEffect **bot_effects;
  WaterBolt **water_bolts;
};

struct WaterBolt {
  Model *model;
  int unknown_4;
  int reserved_8;
  int unknown_c;
};

struct Block52 {
  int reserved_0;
  int unknown_4;
};

extern const char Weapon_methods[];
extern const char Incinerate_methods[];
extern const char Electrobolt_methods[];
extern const char Telekinesis_methods[];

Electrobolt *Electrobolt_Create(Electrobolt *);
void Electrobolt_DrawHud(Electrobolt *, int, int);
void Electrobolt_Initialise(Electrobolt *);
void Electrobolt_StartFlash(Electrobolt *);
void Electrobolt_Update(Electrobolt *);
int Electrobolt_Destroy(Weapon2 *, int);
Incinerate *Incinerate_Create(Incinerate *);
void Incinerate_DrawHud(Incinerate *, int, int);
void Incinerate_Initialise(Incinerate *);
void Incinerate_StartFlash(Incinerate *, int);
void Incinerate_Update(Incinerate *);
int Incinerate_Destroy(Weapon2 *, int);
Telekinesis *Telekinesis_Create(Telekinesis *);
void Telekinesis_FindPlayer(Telekinesis *);
void Telekinesis_Use(int);
int Telekinesis_Destroy(Weapon2 *, int);
void PlasmidEffects_Load(PlasmidEffects *);

#endif
