#ifndef PLASMIDS_H
#define PLASMIDS_H

#include "common.h"
#include "weapons.h"

class Incinerate : public Plasmid {
public:
  Incinerate();
  virtual void Load();
  virtual int Update();
  virtual int StartFiring(int stage, int argument2);
  virtual void DrawHud(int unused0, int green);

  int reserved_58[4];
};

class Electrobolt : public Plasmid {
public:
  Electrobolt();
  virtual void Load();
  virtual int Update();
  virtual int StartFiring(int stage, int argument2);
  virtual void DrawHud(int unused0, int green);

  int reserved_58[3];
};

class Telekinesis : public Plasmid {
public:
  Telekinesis();
  virtual void Load();
  virtual int Update();
  virtual int StartFiring(int stage, int argument2);
  virtual void DrawHud(int unused0, int green);
};

struct PlayerView7 {
  int reserved_0[80];
  int player_view[13];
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

struct StartData {
  int eye_x;
  int start_y;
  int start_z;
  int unknown_c;
};

struct Shooter {
  int reserved_0[26];
  Block52 *unknown_68;
  int reserved_6c[53];
  int player_view[13];
  int reserved_174[50];
  SpriteSheet *hud_images;
  int reserved_240[102];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *aimed_entity;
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

struct Start {
  int eye_x;
  int start_y;
  int start_z;
  int unknown_c;
};

#ifndef PC
extern const char Weapon_methods[];
extern const char Incinerate_methods[];
extern const char Electrobolt_methods[];
extern const char Telekinesis_methods[];
#endif

void Telekinesis_Use(int);

#endif
