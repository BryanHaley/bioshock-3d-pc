#ifndef WEAPONS_H
#define WEAPONS_H

#include "common.h"
#include "matrices.h"

struct Clip {
  int *methods;
  int unknown_4;
  int reserved_8[3];
  int name_text;
  int unknown_18;
  int reserved_1c;
  S4966 *unknown_20;
  unsigned int unknown_24;
  int reserved_28[4];
  int unknown_38;
  char reserved_3c[42];
  short unknown_66;
  short rounds_slot;
  char reserved_6a[10];
};

struct Weapon {
  int methods;
  int *model;
  short bonus;
  char reserved_a[14];
  int unknown_18;
  int unknown_1c;
  Node3 *node;
  char reserved_24[55];
  unsigned char is_owned;
  int is_attached;
  int reserved_60[3];
  int has_ammo_0;
  int reserved_70[3];
  int has_ammo_1;
  int reserved_80[3];
  int has_ammo_2;
  int reserved_90;
  unsigned char ammo_type;
  signed char unknown_95;
  char reserved_96[182];
  unsigned char unknown_14c;
  char reserved_14d[3];
};

struct Pistol {
  int methods;
  int *model;
  short unknown_8;
  char reserved_a[6];
  unsigned short *texels;
  unsigned char unknown_14;
  char reserved_15[3];
  unsigned char *flash_frame;
  unsigned char *flash_frame_count;
  Player *owner;
  int reserved_24[2];
  int v_shift;
  int u_shift;
  int v_mask;
  int u_mask;
  char reserved_3c[31];
  unsigned char unknown_5b;
  int unknown_5c;
  char reserved_60[6];
  short unknown_66;
  char reserved_68[14];
  short unknown_76;
  char reserved_78[14];
  short unknown_86;
  int reserved_88[3];
  unsigned char unknown_94;
  signed char damage;
  char reserved_96[2];
};

struct Wrench {
  int methods;
  Model4 *model;
  short damage_bonus;
  short damage;
  int reserved_c[2];
  unsigned char unknown_14;
  char reserved_15[3];
  unsigned char *unknown_18;
  unsigned char *unknown_1c;
  Owner4 *owner;
  TraceHit *hit;
  char unknown_28[50];
  unsigned char hit_pending;
  unsigned char unknown_5b;
  int unknown_5c;
  short special_damage_bonus;
  short special_damage;
};

struct Shotgun {
  int methods;
  AnimatedModel *model;
  short unknown_8;
  char reserved_a[10];
  unsigned char unknown_14;
  unsigned char flash_variant;
  char reserved_16[2];
  unsigned char *flash_frame;
  unsigned char *flash_frame_count;
  Player *owner;
  char reserved_24[55];
  unsigned char unknown_5b;
  int unknown_5c;
  char reserved_60[6];
  short unknown_66;
  char reserved_68[14];
  short unknown_76;
  char reserved_78[14];
  short unknown_86;
  int reserved_88[3];
  unsigned char unknown_94;
  signed char damage;
  char reserved_96[2];
};

struct MachineGun {
  int methods;
  int *model;
  short unknown_8;
  char reserved_a[10];
  unsigned char unknown_14;
  unsigned char flash_variant;
  char reserved_16[2];
  unsigned char *flash_frame;
  unsigned char *flash_frame_count;
  Player *owner;
  char reserved_24[55];
  unsigned char unknown_5b;
  int unknown_5c;
  char reserved_60[6];
  short unknown_66;
  char reserved_68[14];
  short unknown_76;
  char reserved_78[14];
  short unknown_86;
  int reserved_88[3];
  unsigned char unknown_94;
  signed char damage;
  char reserved_96[2];
};

struct GrenadeLauncher {
  LauncherMethods *launcher_methods;
  int *model;
  short unknown_8;
  short damage_bonus;
  int reserved_c[2];
  unsigned char unknown_14;
  unsigned char flash_kind;
  char reserved_16[2];
  unsigned char *flash_frame;
  unsigned char *flash_length;
  Entity *owner;
  char reserved_24[55];
  unsigned char is_owned;
  int unknown_5c;
  int reserved_60[2];
  short loaded_ammo;
  char reserved_6a[42];
  unsigned char unknown_94;
  signed char clip_size;
  char reserved_96[2];
  Model *grenade_models;
  Model *grenade_model_2;
  Model *grenade_model_3;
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
};

struct Weapon3 {
  LauncherMethods *launcher_methods;
};

struct WeaponSlot {
  int reserved_0;
  Model *model;
  char reserved_8[83];
  unsigned char is_owned;
  int reserved_5c[3];
  short clip;
  char reserved_6a[14];
  short second_clip;
  char reserved_7a[14];
  short third_clip;
  char reserved_8a[10];
  signed char pistol_ammo_type;
  char reserved_95[3];
};

struct AmmoPanel {
  int reserved_0;
  Player *player;
  int reserved_8;
  Quad *panel_sprite;
  Quad *icon_sprite;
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

struct WeaponWheel {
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
  Quad *wheel_sprite;
  Quad *icon_sprite;
  Quad *cursor_sprite;
  int *selected_weapon;
  int *selected_plasmid;
  unsigned char animation_state;
  char reserved_101[3];
};

struct Model4 {
  ModelMethods *model_methods;
  Matrix9 matrix;
};

struct Model2 {
  int reserved_0[17];
  Vec3 offset;
  int reserved_50[24];
  int unknown_b0;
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

struct TraceHit {
  unsigned char kind;
  char reserved_1[3];
  Entity *entity;
  Vec3 point;
  Vec3 normal;
};

struct TotalDamage {
  int reserved_0[16];
};

struct ModelMethods {
  int reserved_0[5];
  int draw_offset;
};

struct LauncherMethods {
  int reserved_0[2];
  int launcher_offset;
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

struct PlayerView21 {
  int reserved_0[170];
  AnimatedModel *animated_model;
};

struct Owner6 {
  int reserved_0[246];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *unknown_3f0;
};

struct Owner7 {
  int reserved_0[246];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *unknown_3f0;
};

struct PistolObject {
  int reserved_0[2];
  unsigned short base_damage;
  short damage;
  int reserved_c[5];
  Entity *owner;
  TraceHit *hit;
  int reserved_28[27];
  unsigned char ammo_type;
  char reserved_95[3];
};

struct TempZ {
  int reserved_0[16];
};

struct ShotgunObject {
  int reserved_0[2];
  unsigned short base_damage;
  short damage;
  int reserved_c[4];
  unsigned char *unknown_1c;
  Owner6 *owner;
  TraceHit *hit;
  int reserved_28[27];
  unsigned char ammo_type;
  char reserved_95[3];
};

struct TempZ2 {
  int reserved_0[16];
};

struct GunObject {
  int reserved_0[2];
  unsigned short base_damage;
  short damage;
  int reserved_c[4];
  unsigned char *unknown_1c;
  Owner7 *owner;
  TraceHit *hit;
  int reserved_28[27];
  unsigned char ammo_type;
  char reserved_95[3];
};

struct TempZ3 {
  int reserved_0[16];
};

extern const char Weapon_methods_2[];
extern const char Pistol_methods[];
extern const char Wrench_methods[];
extern const char Shotgun_methods[];
extern const char MachineGun_methods[];
extern const char GrenadeLauncher_methods[];
extern const char Weapon3_methods[];
extern const char text_hem[];

GrenadeLauncher *GrenadeLauncher_Create(GrenadeLauncher *);
void GrenadeLauncher_DamageNearby(GrenadeLauncher *, int);
void GrenadeLauncher_DrawHud(GrenadeLauncher *, int, int);
void GrenadeLauncher_Initialise(GrenadeLauncher *);
void GrenadeLauncher_MoveGrenade(GrenadeLauncher *, int);
RenderContext *GrenadeLauncher_RenderGrenades(GrenadeLauncher *);
void GrenadeLauncher_StartFlash(GrenadeLauncher *, int);
int GrenadeLauncher_Update(GrenadeLauncher *);
int GrenadeLauncher_Destroy(GrenadeLauncher *, int);
Shotgun *Shotgun_Create(Shotgun *);
void Shotgun_DrawHud(Shotgun *, int, int);
int Shotgun_Fire(ShotgunObject *);
void Shotgun_Initialise(Shotgun *);
void Shotgun_LoadAnimations(Shotgun *, int, int, int);
void Shotgun_StartMuzzleFlash(Shotgun *, int);
int Shotgun_Update(Shotgun *);
int Shotgun_Destroy(Weapon3 *, int);
Wrench *Wrench_Create(Wrench *);
void Wrench_ApplyTonic(Wrench *, int);
void Wrench_ClearAmmo(Wrench *);
int Wrench_Initialise(Wrench *);
void Wrench_RemoveTonic(Wrench *, int);
void Wrench_RenderCrosshair(Wrench *, int, int);
Model4 *Wrench_Update(Wrench *);
int Wrench_Destroy(Wrench *, int);
MachineGun *MachineGun_Create(MachineGun *);
void MachineGun_DrawHud(MachineGun *, int, int);
int MachineGun_Fire(GunObject *);
int MachineGun_Initialise(MachineGun *);
void MachineGun_StartMuzzleFlash(MachineGun *, int);
int MachineGun_Update(MachineGun *);
int MachineGun_Destroy(Weapon3 *, int);
Pistol *Pistol_Create(Pistol *);
void Pistol_DrawHud(Pistol *, int, int);
int Pistol_Fire(PistolObject *);
int Pistol_Initialise(Pistol *);
void Pistol_StartMuzzleFlash(Pistol *);
int Pistol_Update(Pistol *);
int Pistol_Destroy(Weapon3 *, int);
BrewHelpers *Weapon_ApplyTonicBonus(Weapon *, int);
void Weapon_ApplyTonicRange(Weapon *, int);
void Weapon_AttachToHand(Weapon *, PlayerView21 *);
void Weapon_Destruct(Weapon2 *);
int Weapon_Fire(Weapon *);
int Weapon_SetName(Wrench *, char *);
int Weapon_Destroy(Weapon *, int);
WeaponWheel *WeaponWheel_Create(WeaponWheel *, Player *);
int WeaponWheel_Draw(WeaponWheel *, int);
int WeaponWheel_Init(WeaponWheel *);
void WeaponWheel_SetIcon(WeaponWheel *, unsigned int);
Quad *WeaponWheel_Destroy(WeaponWheel *, int);
AmmoPanel *AmmoPanel_Create(AmmoPanel *, Player *);
int AmmoPanel_Draw(AmmoPanel *);
int AmmoPanel_Init(AmmoPanel *);
Quad *AmmoPanel_Destroy(AmmoPanel *, int);
RenderContext *WeaponSlot_Draw(WeaponSlot *);
int WheelSlot_Destroy(int, int);

#endif
