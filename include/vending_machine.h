#ifndef VENDING_MACHINE_H
#define VENDING_MACHINE_H

#include "common.h"
#include "collision.h"
#include "lists.h"

struct VendingMachine {
  Quad *methods;
  unsigned char type;
  char reserved_5[79];
  int is_moving;
  int reserved_58[4];
  int position;
  int right;
  int facing;
  int reserved_74[2];
  int is_active;
  int reserved_80[4];
  int height;
  int reserved_94[3];
  int radius;
  char reserved_a4[165];
  unsigned char unknown_149;
  char reserved_14a[70];
  short name_count;
  char reserved_192[2];
  List2 list;
  int reserved_1a8;
  short *unknown_1ac;
  int unknown_1b0;
  int reserved_1b4[3];
  short *unknown_1c0;
  int unknown_1c4;
  int reserved_1c8[2];
  List2 list_2;
  short unknown_1e4;
  char reserved_1e6[2];
  int unknown_1e8;
  int true_value;
  int distance;
  short machine_kind;
  char reserved_1f6[2];
  int unknown_1f8;
  Model *model;
  int reserved_200[33];
  AnyData *angle_x;
  AnyData *angle_x_2;
  int box_min_z;
  int box_max_x;
  AnyData *angle_x_3;
  int box_max_z;
  short unknown_29c;
  short unknown_29e;
  short unknown_2a0;
  unsigned char unknown_2a2;
  char reserved_2a3[129];
  char unknown_324[1];
  char reserved_325[3];
};

struct ItemInfo {
  int reserved_0[2516];
  char unknown_2750[500];
  char unknown_2944[40];
  short price;
  short price_2;
  char reserved_2970[202];
};

struct Entry5 {
  int reserved_0[80];
  BoundingBox coder;
};

struct GeneBankScreen {
  int reserved_0[135];
};

struct ItemInfo2 {
  int reserved_0[2651];
  short unknown_296c;
  short unknown_296e;
};

struct SupplyStore {
  Shop2 *shop;
};

struct Shop2 {
  int reserved_0[6];
  Quad *arrow_sprite;
  VendingMachine *machine;
  int reserved_20[5];
  PlayerView26 *player;
  int reserved_38[2500];
  short selected_index;
  char reserved_274a[2];
};

struct Background2 {
  int reserved_0[47];
};

struct LootSprite {
  int reserved_0[48];
};

struct SecondSprite {
  int reserved_0[47];
};

struct ThirdSprite2 {
  int reserved_0[47];
};

struct UpgradeStore {
  Shop *shop;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int reserved_24[3];
  int unknown_30;
};

struct Item3 {
  int reserved_0[2516];
  char unknown_2750[540];
  unsigned short unknown_296c;
  short unknown_296e;
};

struct ItemTail {
  char reserved_0[110];
  unsigned short unknown_6e;
};

struct Shop {
  int reserved_0;
  short first_visible_item;
  short cursor_row;
  short scroll_up_timer;
  short scroll_down_timer;
  Quad *background;
  Quad *panel_sprite;
  Quad *item_icon;
  Quad *arrow_sprite;
  VendingMachine *machine;
  short unknown_20;
  short unknown_22;
  UpgradeStore *upgrade_store;
  SupplyStore *supply_store;
  char *gene_store;
  unsigned short mode;
  char reserved_32[2];
  Player *player;
  int reserved_38[2500];
  short selected_index;
  signed char description_lines;
  signed char unknown_274b;
  int reserved_274c[11222];
  int unknown_d6a4;
  int unknown_d6a8;
  int unknown_d6ac;
  int unknown_d6b0;
};

struct ShopItemInfo {
  int reserved_0[2651];
  short price;
  short hacked_price;
};

struct PlayerView26 {
  int reserved_0[81];
  short dollars;
  char reserved_146[2];
  short eve_hypos;
  short first_aid_kits;
  int reserved_14c;
  short auto_hack_tools;
  short pistol_ammo;
  short pistol_ammo_2;
  short pistol_ammo_3;
  short shotgun_ammo;
  short shotgun_ammo_2;
  short shotgun_ammo_3;
  short machine_gun_ammo;
  short machine_gun_ammo_2;
  short machine_gun_ammo_3;
  short grenade_ammo;
};

struct LineWidth3 {
  char reserved_0[5];
};

struct LevelIcons {
  int reserved_0[155];
  Quad *quad;
  Quad *quad_2;
};

struct Shop3 {
  int reserved_0;
  short unknown_4;
  short unknown_6;
  int reserved_8[3];
  Quad *quad;
  int reserved_18;
  VendingMachine *vending_machine;
  short unknown_20;
  char reserved_22[2];
  Camera *camera;
  Camera *camera_2;
  Camera *camera_3;
  unsigned short kind;
  char reserved_32[10006];
  short unknown_2748;
  char reserved_274a[2];
};

extern const char VendingMachine_methods[];

Shop *Shop_Create(Shop *);
int Shop_BuyWeaponUpgrade(Shop *);
void Shop_DisableOwnedItems(char *, VendingMachine *, int, NameBuffer *);
int Shop_Draw(Shop *, int);
void Shop_DrawItemList(Shop *);
void Shop_DrawPurchaseFrame(char *, int);
void Shop_LoadGeneItems(Shop *);
void Shop_LoadItems(Shop3 *);
void Shop_Open(Shop3 *, VendingMachine *);
int Shop_ReadWord(Shop3 *, char *, char *, Lengths *, unsigned short *);
BrewHelpers *Shop_RefreshItems(char *);
BrewHelpers *Shop_ShowItemText(Shop *, int);
char *Shop_TranslateItemCode(Shop *, int);
int Shop_Update(Shop *, int);
int Shop_WrapText(Shop3 *, char *);
UpgradeStore *Shop_Destroy(Shop *, int);
VendingMachine *VendingMachine_Create(VendingMachine *, char *);
void VendingMachine_AddItem(VendingMachine *, int, String *, int, int, int);
int VendingMachine_GetItemStock(VendingMachine *, Quad *);
int VendingMachine_GetItemType(VendingMachine *, Quad *);
Quad *VendingMachine_GetItemVisible(VendingMachine *, Quad *);
int VendingMachine_IsPlayerFacing(VendingMachine *);
int VendingMachine_IsPlayerInReach(VendingMachine *);
void VendingMachine_LoadModel(VendingMachine *, int);
int VendingMachine_RemoveItem(VendingMachine *, Quad *);
int VendingMachine_Render(VendingMachine *);
void VendingMachine_ShowDisabledModel(VendingMachine *);
int VendingMachine_Update(VendingMachine *);
Quad *VendingMachine_Destroy(VendingMachine *, int);
void SupplyStore_BuySelected(SupplyStore *);
void SupplyStore_Draw(SupplyStore *, int);
void SupplyStore_DrawOwnedCount(SupplyStore *);
void SupplyStore_HideFullItems(SupplyStore *, int, VendingMachine *, int);
void SupplyStore_HideUnaffordable(SupplyStore *);
void UpgradeStore_Draw(UpgradeStore *, int);
void UpgradeStore_HideMissingWeapons(UpgradeStore *);
BrewHelpers *UpgradeStore_Refresh(UpgradeStore *);
GeneBankScreen *GeneBankScreen_Create(GeneBankScreen *, Player *);
void GeneBankScreen_LoadTexts(GeneBankScreen *);
Camera *CircusOfValue_Create(Camera *, Shop3 *);
Camera *GatherersGarden_Create(Camera *, Shop3 *);
int GeneStore_BuySelected(char *);
Camera *PowerToThePeople_Create(Camera *, Shop3 *);

#endif
