#ifndef VENDING_MACHINE_H
#define VENDING_MACHINE_H

#include "common.h"
#include "collision.h"
#include "entity.h"
#include "lists.h"

class VendingMachine : public Entity {
public:
#ifdef PC
  VendingMachine(InPlace place) : Entity(place) {}
#endif
  virtual ~VendingMachine();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void AddItem(int unused_value, String *name, int item_type, int stock, int is_hack_only);
  int IsPlayerFacing();
  int IsPlayerInReach();
  void LoadModel(int unused_value);

  int reserved_140[20];
  short name_count;
  char reserved_192[2];
  ProductList list;
  StockList unknown_1a8;
  StockList unknown_1bc;
  ProductList list_2;
  int reserved_1e4;
  int unknown_1e8;
  int true_value;
  int distance;
  short machine_kind;
  char reserved_1f6[2];
  int unknown_1f8;
  Model *model;
  int reserved_200[3];
  BoundingBox unknown_20c;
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
  char reserved_2a3[1];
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
  int coder[160802];
};

struct ItemInfo2 {
  int reserved_0[2651];
  short unknown_296c;
  short unknown_296e;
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

class Shop {
public:
  Shop();
  ~Shop();

  int BuyWeaponUpgrade();
  int Draw(int unused_value);
  void DrawItemList();
  void LoadGeneItems();
  void LoadItems();
  void Open(Entity *machine);
  int ReadWord(char *text, char *word, Lengths *lengths, unsigned short *position);
  BrewHelpers *ShowItemText(int index);
  char *TranslateItemCode(int code);
  int Update(int unused_value);
  int WrapText(char *text);

  int reserved_0;
  short first_visible_item;
  short cursor_row;
  short scroll_up_timer;
  short scroll_down_timer;
  Sprite *background;
  Sprite *panel_sprite;
  Sprite *item_icon;
  Sprite *arrow_sprite;
  Entity *machine;
  short unknown_20;
  short unknown_22;
  PowerToThePeople *upgrade_store;
  CircusOfValue *supply_store;
  GatherersGarden *gene_store;
  unsigned short mode;
  char reserved_32[2];
  PlayerView26 *player;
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

class CircusOfValue {
public:
  CircusOfValue(Shop *shop);

  void BuySelected();
  void Draw(int unused_value);
  void DrawOwnedCount();
  void HideFullItems(int unused_index, Entity *unused_machine, int unused_value);
  void HideUnaffordable();

  Shop *shop;
};

class GatherersGarden {
public:
  GatherersGarden(Shop *shop);

  int BuySelected();

  Shop *unknown_0;
};

class PowerToThePeople {
public:
  PowerToThePeople(Shop *shop);

  void Draw(int unused_value);
  void HideMissingWeapons();
  BrewHelpers *Refresh();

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

#ifndef PC
extern const char VendingMachine_methods[];
#endif

void Shop_DisableOwnedItems(char *, Entity *, int, Shop *);
void Shop_DrawPurchaseFrame(char *, int);
BrewHelpers *Shop_RefreshItems(char *);
VendingMachine *VendingMachine_Create(VendingMachine *, char *);

#endif
