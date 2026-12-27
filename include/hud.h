#ifndef HUD_H
#define HUD_H

#include "common.h"
#include "bone_animation.h"
#include "collision.h"

struct Marker {
  int *model;
  int x;
  int y;
  int z;
  int reserved_10[10];
  unsigned short unknown_38;
  char unknown_3a[54];
  int unknown_70;
  int unknown_74;
  int unknown_78;
  int reserved_7c;
  unsigned short unknown_80;
  unsigned short unknown_82;
  BoundingBox coder;
};

struct LabelRows {
  int reserved_0[4153];
  short label_count;
  char reserved_40e6[13408];
  unsigned char placed_count;
  char reserved_7547[1];
  short placed_rows;
  char reserved_754a[100];
};

struct Sides {
  unsigned char unknown_0;
  unsigned char unknown_1;
  char pad_2[2];
  char *height_fixed;
};

struct PopupMethods {
  int reserved_0[4];
  int draw_offset;
};

struct Popup2Methods {
  int reserved_0[4];
  int draw_offset;
};

struct Popup3Methods {
  int reserved_0[4];
  int draw_offset;
};

struct TypedLine {
  int reserved_0[38];
  int remaining;
  int line_y;
  Block126 *unknown_a0;
};

struct TonicRow {
  char reserved_0[2];
  short slot_count;
  int reserved_4;
  Slots2 *slots;
};

struct DrawnHud {
  int reserved_0[143];
  Sprites *sprites;
  int reserved_240[102];
  int unknown_3d8;
  int reserved_3dc[5];
  Entity *unknown_3f0;
};

struct Sprites {
  Quad *quad;
};

struct Widget {
  int reserved_0[6];
  Block132 *unknown_18;
};

struct Slots2 {
  short unknown_0;
  char reserved_2[6];
  int unknown_8;
};

struct Target10 {
  int reserved_0[65];
  Sphere sphere;
  int unknown_114;
  int reserved_118[2];
  int unknown_120;
  int reserved_124;
  int unknown_128;
  short unknown_12c;
  char reserved_12e[2];
  int unknown_130;
  char reserved_134[29];
  signed char unknown_151;
  char reserved_152[2];
};

struct Source4 {
  int reserved_0[65];
  EmptyList empty_list;
  int unknown_114;
  int reserved_118[2];
  int unknown_120;
  int reserved_124;
  int unknown_128;
  short unknown_12c;
  char reserved_12e[2];
  int unknown_130;
  char reserved_134[29];
  signed char unknown_151;
  char reserved_152[2];
};

struct String4 {
  MessageLength *message_length;
};

struct Entry3 {
  char reserved_0[34034];
  char message_text[700];
  char speaker_name[1];
};

struct PlayerTarget {
  int reserved_0[264];
};

struct RewardDialog {
  int reserved_0[13];
  BrewHelpers *player;
  Quad *left_panel;
  Quad *right_panel;
  Quad *slot_sprite;
  Quad *locked_slot_sprite;
  Quad *popup_background;
  Quad *button_sprite;
  Quad *background;
  Quad *item_icon;
  Quad *quad;
  char reserved_5c[2];
  short selected_slot;
  short item_type;
  char reserved_62[2];
  int is_showing_new_item;
  int max_slot_count;
  int tonic_category;
  int is_showing_first_tonic;
  int is_showing_telekinesis_help;
  unsigned char category;
  char reserved_79[3];
};

struct Block126 {
  int reserved_0[316];
  unsigned char unknown_4f0;
};

struct Block132 {
  int reserved_0[8];
  int *unknown_20;
};

struct Hud {
  int reserved_0[7];
  DrawnHud *drawn_hud;
  int reserved_20[8493];
  Quad *radio_sprite;
  Quad *portrait_sprite;
  Quad *bar_sprite;
  Quad *hint_box;
  Quad *mouth_sprite;
  Quad *second_mouth_sprite;
  Quad *dialogue_panel;
  unsigned char line_count;
  unsigned char hint_line_count;
  char reserved_84f2[36060];
  unsigned char unknown_111ce;
  unsigned char shown_line;
  unsigned char pending_dialogue_count;
  unsigned char pending_dialogue_index;
  short dialogue_id;
  short message_id;
  unsigned char shown_number;
  char reserved_111d7[1];
  int portrait_rise;
  short portrait_target_rise;
  short portrait_slide;
  short portrait_offset;
  char reserved_111e2[2];
  int is_radio_open;
  short talk_frame;
  short speaker_name_width;
  int reserved_111ec[50];
  short portrait_growth;
  char reserved_112b6[10];
  short queued_diary_count;
  char reserved_112c2[2];
  int has_waiting_diary;
  unsigned short radio_x;
  unsigned short radio_y;
  short bar_x;
  char reserved_112ce[2];
  int unknown_112d0;
  int hint_timer;
  MessageLength *message_length;
  short hint_y;
  short diary_key_hold;
  short frames_per_page;
  char reserved_112e2[2];
  int is_radio_shown;
  int is_diary_shown;
  int is_hint_shown;
  int is_wrapping_hint;
  int is_wrapping_dialogue;
  int is_hint_sliding_in;
  int is_hint_sliding_out;
  int page_timer;
  int diary_prompt_timer;
  Trigger *hint_trigger;
  int typed_count;
  int character_count;
  int first_typed_line;
  int end_typed_line;
};

struct TextWrapState {
  unsigned short text_length;
  char pad_2[2];
  int word_length;
};

struct ClearedLine {
  char reserved_0[1];
  unsigned char text;
  char reserved_2[13999];
  unsigned char hint_text;
};

struct HintLine {
  char reserved_0[14001];
  char hint_text[1];
};

extern const char empty_typed_line[];
extern const char empty_line[];
extern const char one_dot[];
extern const int text_splicer_hit_option_3;

Hud *Hud_Create(Hud *);
int Hud_AnimateRadioBox(Hud *);
int Hud_DrawMessages(Hud *);
int Hud_DrawTypedText(Hud *, int, int, int, char *);
void Hud_LoadRadioMessages(Hud *);
int Hud_PopQueuedDiary(Hud *);
void Hud_QueueDiary(Hud *, int);
int Hud_ReadNextWord(Hud *, char *, char *, TextWrapState *, unsigned short *);
int Hud_Render(BrewHelpers *);
void Hud_RenderCrosshair(Hud *, int, int);
int Hud_SetPageDuration(Hud *);
void Hud_ShowDiary(Hud *);
void Hud_ShowHint(Hud *);
void Hud_ShowRadioMessage(Hud *, int);
void Hud_StartTyping(Hud *, int, int);
int Hud_Update(Hud *);
int Hud_UpdateDiary(Hud *);
Vec3 *Hud_UpdateHint(Hud *);
int Hud_UpdateRadio(Hud *);
int Hud_WrapText(Hud *, char *);
Quad *Hud_Destroy(Hud *, int);
RewardDialog *RewardDialog_Create(RewardDialog *, int, int);
int RewardDialog_Draw(RewardDialog *, int);
int RewardDialog_DrawSlotContents(RewardDialog *);
int RewardDialog_DrawFirstTonic(RewardDialog *);
int RewardDialog_DrawNewItem(RewardDialog *);
int RewardDialog_DrawSlotsFull(RewardDialog *);
int RewardDialog_DrawTelekinesisHelp(RewardDialog *);
int RewardDialog_EquipTonic(int, unsigned int);
RewardDialog *RewardDialog_GetSlotX(RewardDialog *, int, int);
RewardDialog *RewardDialog_GetSlotY(RewardDialog *, int);
int RewardDialog_UnequipTonic(RewardDialog *, unsigned int);
int RewardDialog_Update(RewardDialog *, int);
int RewardDialog_UpdateFirstTonic(RewardDialog *);
int RewardDialog_UpdateNewItem(RewardDialog *);
int RewardDialog_UpdateSlotsFull(RewardDialog *);
int RewardDialog_UpdateTelekinesisHelp(RewardDialog *);
Quad *RewardDialog_Destroy(RewardDialog *, int);
Marker *GoalMarker_Create(Marker *, char *);
int GoalMarker_LoadArrow(Marker *);
int GoalMarker_SetName(Marker *, char *);
Target10 *Widget_Assign(Target10 *, Source4 *);
void Widget_DrawCircle(Widget *);
int LabelRows_PickRow(LabelRows *, int, int);

#endif
