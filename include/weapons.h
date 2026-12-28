#ifndef WEAPONS_H
#define WEAPONS_H

#include "common.h"

class Plasmid {
public:
  virtual ~Plasmid() {
    if (unknown_18 != NULL) {
      operator delete[](unknown_18);
      unknown_18 = NULL;
    }
    if (result != NULL) {
      operator delete[](result);
      result = NULL;
    }
  }

  virtual void Load() = 0;
  virtual int Update() = 0;
  virtual int StartFiring(int stage, int argument2) = 0;
  virtual void DrawHud(int unused0, int green) = 0;

  int reserved_4[3];
  unsigned char unknown_10;
  char reserved_11[3];
  unsigned char *result;
  unsigned char *unknown_18;
  PlayerView7 *owner;
  RayHit *hit;
  char unknown_24[50];
  unsigned char is_owned;
  unsigned char is_cast_pending;
};

class Weapon {
public:
  Weapon() {
    model = NULL;
    is_owned = 0;
    is_attached = 0;
  }
  virtual ~Weapon();
  virtual int Load() = 0;
  virtual int Update() = 0;
  virtual void StartFiring(int variant, Vec3 *argument2) = 0;
  virtual int DrawHud(int unused0, int green);
  virtual RenderState *RenderIcon();
  virtual int UseAmmo(int tonic);
  virtual int IsReady(int tonic);
  virtual BrewHelpers *ApplyUpgrade(int tonic);
  virtual void Method9();
  virtual int Stop();

  void AttachToHand(Player *player);
  int SetName(char *name);

  Model *model;
  short damage_bonus;
  short damage;
  int reserved_c;
  unsigned short *texels;
  unsigned char unknown_14;
  unsigned char flash_variant;
  char reserved_16[2];
  unsigned char *flash_frame;
  unsigned char *flash_frame_count;
  Player *owner;
  RayHit *hit;
  int reserved_28;
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  int reserved_3c[7];
  char reserved_58[2];
  unsigned char hit_pending;
  unsigned char is_owned;
  int is_attached;
};

class Gun : public Weapon {
public:
  Gun() { ammo_type = 0; }
  virtual ~Gun() {}
  virtual int Fire() = 0;
  virtual int Reload() = 0;
  virtual int PlaySound();
  virtual int LoadAmmo(int argument1);
#ifdef PC
  virtual int GetAmmo(int empty_only) = 0;
#else
  virtual int GetAmmo() = 0;
#endif
  virtual int SetAmmo() = 0;

  int reserved_60;
  char reserved_64[2];
  short unknown_66;
  short clip;
  char reserved_6a[2];
  int reserved_6c[2];
  char reserved_74[2];
  short unknown_76;
  short second_clip;
  char reserved_7a[2];
  int reserved_7c[2];
  char reserved_84[2];
  short unknown_86;
  short third_clip;
  char reserved_8a[2];
  int reserved_8c[2];
  unsigned char ammo_type;
  signed char damage_2;
  char reserved_96[2];
  Model *grenade_models;
  Model *grenade_model_2;
  Model *grenade_model_3;
};

class Pistol : public Gun {
public:
  Pistol();
  virtual int Load();
  virtual int Update();
  virtual void StartFiring(int variant, Vec3 *argument2);
  virtual int DrawHud(int unused0, int green);
  virtual BrewHelpers *ApplyUpgrade(int tonic);
  virtual int Stop();
  virtual int Fire();
  virtual int Reload();
  virtual int PlaySound();
  virtual int LoadAmmo(int argument1);
#ifdef PC
  virtual int GetAmmo(int empty_only);
#else
  virtual int GetAmmo();
#endif
  virtual int SetAmmo();
};

class Wrench : public Weapon {
public:
  Wrench();
  virtual ~Wrench();
  virtual int Load();
  virtual int Update();
  virtual void StartFiring(int variant, Vec3 *argument2);
  virtual int DrawHud(int unused0, int green);
  virtual int UseAmmo(int tonic);
  virtual int IsReady(int tonic);

  short special_damage_bonus;
  short special_damage;
};

class Shotgun : public Gun {
public:
  Shotgun();
  virtual int Load();
  virtual int Update();
  virtual void StartFiring(int variant, Vec3 *argument2);
  virtual int DrawHud(int unused0, int green);
  virtual BrewHelpers *ApplyUpgrade(int tonic);
  virtual int Stop();
  virtual int Fire();
  virtual int Reload();
  virtual int PlaySound();
  virtual int LoadAmmo(int argument1);
#ifdef PC
  virtual int GetAmmo(int empty_only);
#else
  virtual int GetAmmo();
#endif
  virtual int SetAmmo();

  void LoadAnimations(int unused, int unused2, int unused3);
  RenderState *Draw();
};

class MachineGun : public Gun {
public:
  MachineGun();
  virtual int Load();
  virtual int Update();
  virtual void StartFiring(int variant, Vec3 *argument2);
  virtual int DrawHud(int unused0, int green);
  virtual BrewHelpers *ApplyUpgrade(int tonic);
  virtual int Stop();
  virtual int Fire();
  virtual int Reload();
  virtual int PlaySound();
  virtual int LoadAmmo(int argument1);
#ifdef PC
  virtual int GetAmmo(int empty_only);
#else
  virtual int GetAmmo();
#endif
  virtual int SetAmmo();
};

class GrenadeLauncher : public Gun {
public:
  GrenadeLauncher();
  virtual ~GrenadeLauncher();
  virtual int Load();
  virtual int Update();
  virtual void StartFiring(int variant, Vec3 *argument2);
  virtual int DrawHud(int unused0, int green);
  virtual BrewHelpers *ApplyUpgrade(int tonic);
  virtual int Stop();
  virtual int Fire();
  virtual int Reload();
  virtual int PlaySound();
  virtual int LoadAmmo(int argument1);
#ifdef PC
  virtual int GetAmmo(int empty_only);
#else
  virtual int GetAmmo();
#endif
  virtual int SetAmmo();

  void DamageNearby(int grenade_index);
  void MoveGrenade(int grenade_index);
  void RenderGrenades();

  Model *grenade_model_4;
  int reserved_a8[36];
  int zero;
  int reserved_13c[3];
  unsigned char is_grenade_active;
  unsigned char unknown_149;
  unsigned char unknown_14a;
  unsigned char unknown_14b;
  unsigned char unknown_14c;
  unsigned char unknown_14d;
  char reserved_14e[2];
  int reserved_150;
};

class AmmoPanel {
public:
  AmmoPanel(Player *player);
  ~AmmoPanel();

  int Draw();
  int Init();

  int reserved_0;
  Player *player;
  int reserved_8;
  Sprite *panel_sprite;
  Sprite *icon_sprite;
  char count_text[20];
  unsigned char count_offset_x;
  unsigned char count_offset_y;
  unsigned char text_offset_x;
  unsigned char text_offset_y;
  unsigned char x;
  unsigned char y;
  unsigned char plasmid_x;
  unsigned char plasmid_y;
};

class WeaponWheel {
public:
  WeaponWheel(Player *player);
  ~WeaponWheel();

  int Draw(int unused);
  int Init();
  void SetIcon(unsigned int slot);

  char reserved_0[2];
  short reveal;
  unsigned char *mode;
  Player *player;
  Vec3 slot0_position;
  int reserved_18;
  Vec3 slot0_highlight;
  Vec3 slot1_position;
  int reserved_34;
  Vec3 slot1_highlight;
  Vec3 slot2_position;
  int reserved_50;
  Vec3 slot2_highlight;
  Vec3 slot3_position;
  int reserved_6c;
  Vec3 slot3_highlight;
  Vec3 slot4_position;
  int reserved_88;
  Vec3 slot4_highlight;
  Vec3 slot5_position;
  int reserved_a4;
  Vec3 slot5_highlight;
  Vec3 slot6_position;
  int reserved_c0;
  Vec3 slot6_highlight;
  Vec3 slot7_position;
  int reserved_dc;
  Vec3 slot7_highlight;
  Sprite *wheel_sprite;
  Sprite *icon_sprite;
  Sprite *cursor_sprite;
  int *selected_weapon;
  int *selected_plasmid;
  unsigned char animation_state;
  char reserved_101[3];
};

struct Owner4 {
  int reserved_0[26];
  Vec3 *offset;
  int reserved_6c[9];
  int unknown_90;
  int reserved_94[106];
  SpriteSheet *sprite_sheet;
  int reserved_240[102];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *unknown_3f0;
};

struct WeaponAmmo {
  char pad_0[102];
  short reserve_rounds;
  short loaded_rounds;
  char pad_6a[2];
  int unknown_6c;
  int unknown_70;
};

struct AimedEntity {
  int reserved_0;
  signed char aimed_type;
};

struct WheelSlot {
  int reserved_0[3];
  Vec3 position;
  int reserved_18;
  Vec3 highlight;
  int reserved_28[28];
  Vec3 plasmid_position;
};

struct TotalDamage {
  int reserved_0[16];
};

struct Motion {
  Vec3 *offset;
  int reserved_4[41];
  Vec3 offset_2;
  int reserved_b4[9];
  Vec3 last_position;
  int reserved_e4[9];
  Vec3 velocity;
  int reserved_114[45];
  Vec3 offset_3;
};

struct TempZ {
  int reserved_0[16];
};

struct TempZ2 {
  int reserved_0[16];
};

struct TempZ3 {
  int reserved_0[16];
};

#ifndef PC
extern const char Weapon_methods_2[];
extern const char Pistol_methods[];
extern const char Wrench_methods[];
extern const char Shotgun_methods[];
extern const char MachineGun_methods[];
extern const char GrenadeLauncher_methods[];
extern const char Weapon3_methods[];
extern const char text_hem[];
#endif

void WheelSlot_Destroy(int, int);

#endif
