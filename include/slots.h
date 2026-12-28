#ifndef SLOTS_H
#define SLOTS_H

#include "common.h"

struct SlotTrack {
  char reserved_0[2];
  short slot_count;
  short owned_count;
  char reserved_6[2];
  short *items;
};

struct Pending {
  int reserved_0[2];
  Items *items;
};

struct Items {
  short item;
  short next_item;
  int reserved_4[12];
  int *unknown_34;
};

struct RequestedState {
  int reserved_0[2];
  Function callback;
  int reserved_c[2];
};

class SlotList {
public:
  SlotList(int count);

  short count;
  char reserved_2[2];
  short selected;
  char reserved_6[2];
  TrackEntries *items;
};

struct Lists {
  int reserved_0[2];
  int unknown_8;
};

struct Slot {
  Track *track;
};

struct ItemList {
  int reserved_0;
  short count;
  char reserved_6[2];
  Items *items;
};

class GeneBankScreen {
public:
  GeneBankScreen(Player *player);

  int AddItem(int track_index, int item);
  int ApplyItemEffect(unsigned int item);
  void CloseGap(int track_index);
  int GetFirstSlotItem(int track_index);
  Sprite *GetItemIcon(unsigned int item);
  char *GetItemName(Quad *item);
  int RemoveItemEffect(unsigned int item, int slot, ItemList *list);
  int Render(int unused_value);
  void RenderReplaceList(int unused_bottom, int unused_x, int unused_y);
  void RenderSlotPicker();
  void Reset();
  int Update(int unused_value);
  int UpdateReplaceList();
  int UpdateSlotPicker();
  void Destroy(int free_memory);
  void LoadTexts();

  int reserved_0[17];
  char description[472];
  int reserved_21c[4282];
};

#ifndef PC
extern const char GeneSlots_methods[];
extern const char empty_item_name[];
#endif

char *SlotScreen_GetItemTrack(char *, unsigned int);
void ItemList_Destroy(ItemList *, int);
void Slot_Clear(unsigned short *);

#endif
