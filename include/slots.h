#ifndef SLOTS_H
#define SLOTS_H

#include "common.h"

struct GeneSlots {
  int methods;
  short unknown_4;
  short unknown_6;
  short unknown_8;
  short unknown_a;
  short second_limit;
  short first_limit;
  char reserved_10[2];
  short unknown_12;
  short unknown_14;
  short unknown_16;
  short unknown_18;
  short unknown_1a;
  short unknown_1c;
  short unknown_1e;
  short unknown_20;
  short unknown_22;
  short unknown_24;
  short unknown_26;
  short unknown_28;
  char reserved_2a[6];
  int unknown_30;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  int reserved_40[14];
  Lists **lists;
  unsigned short none_id;
  char reserved_7e[2];
};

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

struct SlotScreen {
  int reserved_0[17];
  char description[472];
};

struct RequestedState {
  int reserved_0[2];
  Function callback;
  int reserved_c[2];
};

struct SlotList {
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

extern const char GeneSlots_methods[];
extern const char empty_item_name[];

int SlotScreen_AddItem(SlotScreen *, int, int);
int SlotScreen_ApplyItemEffect(SlotScreen *, unsigned int);
void SlotScreen_CloseGap(SlotScreen *, int);
int SlotScreen_GetFirstSlotItem(SlotScreen *, int);
Quad *SlotScreen_GetItemIcon(SlotScreen *, unsigned int);
char *SlotScreen_GetItemName(SlotScreen *, Quad *);
char *SlotScreen_GetItemTrack(char *, unsigned int);
int SlotScreen_RemoveItemEffect(SlotScreen *, unsigned int, int, ItemList *);
int SlotScreen_Render(SlotScreen *, int);
void SlotScreen_RenderReplaceList(SlotScreen *, int, int, int);
void SlotScreen_RenderSlotPicker(SlotScreen *);
void SlotScreen_Reset(SlotScreen *);
int SlotScreen_Update(SlotScreen *, int);
int SlotScreen_UpdateReplaceList(SlotScreen *);
int SlotScreen_UpdateSlotPicker(SlotScreen *);
Quad *SlotScreen_Destroy(SlotScreen *, int);
GeneSlots *GeneSlots_Create(GeneSlots *);
Lists **GeneSlots_Destroy(GeneSlots *, int);
Items *ItemList_Destroy(ItemList *, int);
void Slot_Clear(unsigned short *);
SlotList *SlotList_Create(SlotList *, int);

#endif
