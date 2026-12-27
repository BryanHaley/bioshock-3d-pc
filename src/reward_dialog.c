// The part of the reward dialog that shows what's in each slot, and what a new item does.

#include "bioshock.h"

#define EMPTY_SLOT 0xffff
#define TEXT_LINES 6

// The shop keeps a record for every item it sells: 1496 bytes, with a name and a description.
#define ITEM_NAME(item) ((char *)GetApp()->game->level->shop + (item) * 1496 + 0x2944)
#define ITEM_DESCRIPTION(item) ((char *)GetApp()->game->level->shop + (item) * 1496 + 0x2750)

static const unsigned char item_icons[] = {4,  35, 36, 30, 41, 34, 31, 37, 38, 39, 40, 32,
                                           33, 42, 43, 22, 44, 26, 27, 28, 26, 26, 49};

static TonicRow *GetSlotRow(RewardDialog *dialog) { return AT(TonicRow **, dialog->player, 440)[dialog->category]; }

static unsigned short ItemInSlot(RewardDialog *dialog, int slot) {
  return ((unsigned short *)GetSlotRow(dialog)->slots)[slot];
}

static int GetScreenHeight(void) {
  SoftwareRenderer *renderer;

  renderer = GetApp()->game->engine->renderer;
  return VCALL(renderer, RENDERER_GET_HEIGHT)(renderer);
}

static void DrawSmallText(char *text, int x, int y) { TextDrawer_DrawText(GetApp()->game->text, text, x, y, 10, 0); }

static void DrawSlotIcons(RewardDialog *dialog) {
  int slot;
  int item;
  int x;
  int y;
  Quad *icon;

  for (slot = 0; slot < GetSlotRow(dialog)->slot_count; slot++) {
    item = ItemInSlot(dialog, slot);
    if (item < sizeof(item_icons)) {
      icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, item_icons[item], 35);
      y = (int)RewardDialog_GetSlotY(dialog, slot) + 1;
      x = (int)RewardDialog_GetSlotX(dialog, slot, y << 16) + 42;
      Sprite_SetPosition(icon, x << 16, y << 16);
      Sprite_Render(icon, 0);
    }
  }
}

static void DrawItemName(int item) {
  SoftwareRenderer *renderer;
  int x;
  int y;

  renderer = GetApp()->game->renderer;
  y = (VCALL(renderer, RENDERER_GET_HEIGHT)(renderer) - 157 >> 1) - 11;
  renderer = GetApp()->game->engine->renderer;
  x = VCALL(renderer, RENDERER_GET_WIDTH)(renderer) * 39 / 256;
  TextDrawer_DrawText(GetApp()->game->text, ITEM_NAME(item), x, y, 16, 1);
}

static void DrawItemDescription(int item) {
  TextDrawer *text;
  int line;

  text = GetApp()->game->text;
  TextDrawer_WrapText(text, ITEM_DESCRIPTION(item), 140);
  for (line = 0; line < TEXT_LINES; line++) {
    DrawSmallText((char *)text + 20 + line * 110, 79, 73 + line * 11);
  }
}

static void DrawConfirmLabel(RewardDialog *dialog) {
  char *label;

  label = ItemInSlot(dialog, dialog->selected_slot) == EMPTY_SLOT ? "Place in Slot (LSK)" : "Replace (LSK)";
  DrawSmallText(label, 5, GetScreenHeight() - 15);
}

int RewardDialog_DrawSlotContents(RewardDialog *dialog) {
  int item;
  int is_new_slot;
  int height;

  DrawSlotIcons(dialog);
  item = dialog->item_type;
  is_new_slot = item >= 13 && item <= 16;
  if (is_new_slot) {
    DrawSmallText(TonicType_GetName((int)dialog, (short)ItemInSlot(dialog, dialog->selected_slot)), 74, 169);
    item = (short)SlotScreen_GetFirstSlotItem(GetApp()->game->level->slot_screen, dialog->category);
    if (item == -1) {
      height = GetScreenHeight();
      if (dialog->item_type == 16) {
        DrawSmallText("No plasmids to use in new", 79, height - 220);
        DrawSmallText("slot.", 79, height - 210);
      } else {
        DrawSmallText("No tonics to use in new slot.", 79, height - 220);
      }
      DrawSmallText("Back (LSK)", 5, height - 15);
      return 1;
    }
    DrawItemName(item);
    TextDrawer_SetFontStyle(GetApp()->game->text, 10);
    DrawItemDescription(item);
    DrawConfirmLabel(dialog);
    return 1;
  }
  DrawItemName(item);
  DrawSmallText(TonicType_GetName((int)dialog, (short)ItemInSlot(dialog, dialog->selected_slot)), 74, 169);
  DrawConfirmLabel(dialog);
  if (GetSlotRow(dialog)->slot_count == dialog->max_slot_count) {
    DrawSmallText("Store in Gene Bank (RSK)", 100, GetScreenHeight() - 15);
  }
  DrawItemDescription(item);
  return 1;
}
