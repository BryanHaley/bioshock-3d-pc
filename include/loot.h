#ifndef LOOT_H
#define LOOT_H

#include "common.h"

struct Pickup {
  int reserved_0[26];
  int unknown_68;
  int reserved_6c[129];
  int *model;
  int reserved_274[69];
  unsigned char unknown_388;
  char reserved_389[3];
};

struct LootContainer2 {
  int reserved_0;
  Entity *target;
  int reserved_8[7];
  int has_items;
  int slot0_taken;
  int slot1_taken;
  int slot2_taken;
  int reserved_34;
  short next_slot;
  char reserved_3a[2];
};

struct MachineGunOwner {
  int reserved_0[112];
  Player *player;
  int reserved_1c4[14];
  Block107 *unknown_1fc;
  Block109 *unknown_200;
  Block108 *unknown_204;
  int reserved_208[5];
  int unknown_21c;
  char reserved_220[13];
  unsigned char unknown_22d;
  unsigned char unknown_22e;
  char reserved_22f[1];
  unsigned char unknown_230;
  char reserved_231[423];
  int has_weapon;
  int reserved_3dc[5];
  Enemy5 *enemy;
  int reserved_3f4[5];
  Enemy5 *aimed_enemy;
  int reserved_40c[3];
  Enemy5 *enemy_2;
};

struct Launcher {
  char reserved_0[102];
  short unknown_66;
};

struct Loot {
  int reserved_0[29];
  int unknown_74;
  int reserved_78[65];
  signed char kind;
  char reserved_17d[23];
  Block26 *unknown_194;
  int reserved_198[28];
  int is_collected;
  int is_available;
  int reserved_210[30];
  unsigned short amount;
  char reserved_28a[30];
  int unknown_2a8;
};

struct LootContainer {
  Entity *looter;
  LootTarget *target;
  int is_open;
  short items;
  short item_type;
  short item_kind;
  short amount;
  int reserved_14[4];
  int has_items;
  int slot0_taken;
  int slot1_taken;
  int slot2_taken;
  int has_loot;
};

struct Sum {
  char *unknown_0;
  char *unknown_4;
  char *unknown_8;
};

struct Enemy5 {
  int reserved_0;
  unsigned char type;
  char reserved_5[55];
  int is_alive;
  int reserved_40[13];
  int unknown_74;
  int reserved_78[54];
  short device_health;
  char reserved_152[150];
  short steinman_health;
  char reserved_1ea[222];
  short leadhead_health;
  char reserved_2ca[22];
  short nitro_health;
  char reserved_2e2[6];
  short thuggish_health;
  char reserved_2ea[26];
  short big_daddy_health;
  char reserved_306[138];
  short splicer_kind;
  char reserved_392[2];
};

struct Popup {
  Popup2Methods *popup2_methods;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  ItemIcons *item_icons;
  ItemFrame *item_frame;
  int reserved_28[2];
  int unknown_30;
  int unknown_34;
  int unknown_38;
  char reserved_3c[26];
  unsigned char unknown_56;
  char reserved_57[4];
  signed char is_visible;
  int reserved_5c[69];
  int unknown_170;
};

struct ItemIcons {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct ItemFrame {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct Loot2 {
  int reserved_0[101];
  Block157 *unknown_194;
  int reserved_198[60];
  short unknown_288;
  char reserved_28a[2];
};

struct Block26 {
  int reserved_0[80];
  PlayerView5 player_view;
  int reserved_174[19];
  Machine *machine;
  int reserved_1c4[20];
  Block163 *unknown_214;
  int reserved_218[7];
  int unknown_234;
};

struct Block107 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct Block108 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct Block109 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct Block124 {
  int reserved_0;
  NewState *new_state;
};

struct Block157 {
  int reserved_0[127];
  Block203 *unknown_1fc;
  Block201 *unknown_200;
  Block200 *unknown_204;
  Block202 *unknown_208;
};

struct Block163 {
  char reserved_0[87];
  unsigned char unknown_57;
};

struct Block200 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct Block201 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct Block202 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct Block203 {
  char reserved_0[91];
  unsigned char unknown_5b;
};

struct LootWindow {
  MachineGunOwner *machine_gun_owner;
  int panel_x;
  int panel_y;
  int x;
  int y;
  int bar_x;
  int bar_y;
  int health_blink;
  Quad *panel_sprite;
  Quad *bar_sprite;
  AdamSprite *adam_sprite;
  DollarSprite *dollar_sprite;
  int slot0_visible;
  int slot1_visible;
  int slot2_visible;
  LootContainer *container;
  int items_frames_left;
  char slot0_name[100];
  char slot1_name[100];
  char slot2_name[100];
  int show_bar;
  unsigned short bar_width;
  char reserved_176[2];
  int show_dollars;
  AdamSprite *show_adam;
  unsigned char dollar_count;
  unsigned char adam_count;
  char reserved_182[2];
};

struct AdamSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int width;
};

struct DollarSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int width;
  int height;
};

struct LootTarget {
  int reserved_0;
  signed char type;
  char reserved_5[123];
  int unknown_80;
  int reserved_84[49];
  int unknown_148;
  int reserved_14c[12];
  unsigned char unknown_17c;
  char reserved_17d[179];
  int is_lock_box;
  int reserved_234[2];
  int unknown_23c;
  int reserved_240[12];
  unsigned char unknown_270;
  char reserved_271[19];
  int unknown_284;
  char reserved_288[2];
  short unknown_28a;
  short unknown_28c;
  char reserved_28e[2];
  int unknown_290;
  int reserved_294;
  int unknown_298;
  int unknown_29c;
  int reserved_2a0[32];
  int unknown_320;
  int reserved_324[27];
  short splicer_kind;
  char reserved_392[2];
};

struct First {
  int unknown_0;
  int unknown_4;
};

extern const char table_46[];

void LootWindow_DrawAdamCounter(LootWindow *);
void LootWindow_DrawCountdown(LootWindow *);
void LootWindow_DrawDollarCounter(LootWindow *);
void LootWindow_DrawItems(LootWindow *, LootContainer *);
int LootWindow_DrawStatusPanel(LootWindow *);
Quad *LootWindow_GetItemIcon(LootWindow *, int);
char *LootWindow_GetItemName(LootWindow *, LootContainer2 *);
int LootWindow_Open(LootWindow *, LootContainer *);
void LootWindow_SetProgressBar(LootWindow *, int, int);
int LootWindow_TakeAllItems(LootWindow *, LootContainer2 *);
int LootWindow_TakeNextItem(LootWindow *, LootContainer2 *);
int LootWindow_UpdateEnemyHealthBar(LootWindow *, int);
LevelView *LootWindow_Destroy(LootWindow *, int);
int Loot_Collect(Loot *, int);
int Loot_GetName(Loot2 *, int);
int LootContainer_Update(LootContainer *);
Popup *LootPopup_Create(Popup *);
void TonicPickup_LoadModel(Pickup *, char *);

#endif
