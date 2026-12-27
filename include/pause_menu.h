#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include "common.h"

struct PauseMenu {
  int methods[1];
  unsigned char page;
  char reserved_5[1];
  short selection;
  short save_timer;
  char reserved_a[2];
  short volume_level;
  unsigned char option_selection;
  char reserved_f[1];
  short entry_count;
  char reserved_12[2];
  int unknown_14;
  short title_id;
  char reserved_1a[2];
  int is_note_open;
  int is_world_entry_open;
  int is_snack_entry_open;
  int is_weapon_entry_open;
  int is_ammo_entry_open;
  int is_security_entry_open;
  short is_auto_lock_on;
  char reserved_36[33606];
  HighlightBar *highlight_bar;
  int *radio_icon;
  int *slider_sprite;
  int *map_background;
  int *button_icons;
  int *map_popup;
  SisterSprite *sister_sprite;
  int *money_icons;
  Quad *sister_icon;
  int *ammo_hint_box;
  LegendIcons *legend_icons;
  BannerSprite *banner_sprite;
  CharacterSprite *character_sprite;
  QuoteBackdrop *quote_backdrop;
  ResultsBackdrop *results_backdrop;
  int is_confirmed;
  int is_message_shown;
  Vec3 character_position;
  int page_timer;
  unsigned char shown_page;
  unsigned char requested_page;
  char reserved_83d2[2];
  int page_scroll;
  MapScreen *frame;
  short radio_message_order;
  char reserved_83de[60936];
  char unknown_171e6[150];
  unsigned char goal_count;
  char reserved_1727d[3903];
  int is_goal_open;
  short unknown_181c0;
  char reserved_181c2[2];
  int is_save_suspended;
};

struct SisterSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct HighlightBar {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct LegendIcons {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct BannerSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct CharacterSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct QuoteBackdrop {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct ResultsBackdrop {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct Sprite2 {
  int reserved_0[48];
};

struct ModelPosition {
  int unknown_0;
  int unknown_4;
};

struct ResumePrompt {
  char reserved_0[1];
  unsigned char unknown_1;
  short unknown_2;
};

struct Tag {
  int unknown_0;
  int tag_end;
};

struct Popup2 {
  int reserved_0[48];
};

extern const char PauseMenu_methods[];
extern const int goal_tag_template;
extern const int empty_text_4;
extern const char blank_goal_text[];

PauseMenu *PauseMenu_Create(PauseMenu *);
Vec3 *PauseMenu_CreateMapSprites(PauseMenu *);
Vec3 *PauseMenu_CreateSisterSprite(PauseMenu *);
int PauseMenu_DrawAmmoPages(PauseMenu *);
int PauseMenu_DrawAudioDiaries(PauseMenu *);
int PauseMenu_DrawAudioDiaryText(PauseMenu *);
int PauseMenu_DrawControls(PauseMenu *);
int PauseMenu_DrawDownloadStatus(PauseMenu *);
int PauseMenu_DrawGoals(PauseMenu *);
int PauseMenu_DrawHelpIndex(PauseMenu *);
int PauseMenu_DrawLevelComplete(PauseMenu *);
int PauseMenu_DrawLoadConfirm(PauseMenu *);
int PauseMenu_DrawMainMenu(PauseMenu *);
int PauseMenu_DrawMap(PauseMenu *);
int PauseMenu_DrawMapLegend(PauseMenu *);
int PauseMenu_DrawMessagesIndex(PauseMenu *);
int PauseMenu_DrawNotes(PauseMenu *);
int PauseMenu_DrawOptions(PauseMenu *);
int PauseMenu_DrawOverwriteConfirm(PauseMenu *);
int PauseMenu_DrawPhotograph(PauseMenu *);
int PauseMenu_DrawRadioMessageText(PauseMenu *);
int PauseMenu_DrawRadioMessages(PauseMenu *);
void PauseMenu_DrawRowBars(PauseMenu *, int);
int PauseMenu_DrawSaveBeforeExitConfirm(PauseMenu *);
int PauseMenu_DrawSaveBeforeMenuConfirm(PauseMenu *);
int PauseMenu_DrawSaving(PauseMenu *);
int PauseMenu_DrawSecurityPages(PauseMenu *);
int PauseMenu_DrawSnackPages(PauseMenu *);
int PauseMenu_DrawSpecialAmmoHint(PauseMenu *, int);
int PauseMenu_DrawWeaponPages(PauseMenu *);
int PauseMenu_DrawWorldPages(PauseMenu *);
int PauseMenu_HandleInput(Menu *);
int PauseMenu_Initialise(PauseMenu *);
void PauseMenu_LoadAudioDiaries(PauseMenu *);
void PauseMenu_LoadControlsText(PauseMenu *);
void PauseMenu_LoadGoalText(PauseMenu *, unsigned int);
void PauseMenu_LoadHelpPages(PauseMenu *, int);
void PauseMenu_LoadRadioMessages(PauseMenu *);
int PauseMenu_PollClearKey(PauseMenu *, int, int);
int PauseMenu_PollSelectKey(PauseMenu *, int, int);
int PauseMenu_Render(PauseMenu *, int);
int PauseMenu_SetPage(PauseMenu *, int);
int PauseMenu_Update(PauseMenu *);
int PauseMenu_UpdateAmmoPages(PauseMenu *, int, int);
int PauseMenu_UpdateAudioDiaries(PauseMenu *, int, int);
int PauseMenu_UpdateAudioDiaryText(PauseMenu *, int, int);
int PauseMenu_UpdateControls(PauseMenu *, int, int);
int PauseMenu_UpdateGoals(PauseMenu *, int, int);
int PauseMenu_UpdateHelpIndex(PauseMenu *, int, int);
int PauseMenu_UpdateLoadConfirm(PauseMenu *, int, int);
int PauseMenu_UpdateMainMenu(PauseMenu *, int, int);
int PauseMenu_UpdateMap(PauseMenu *, int, int);
int PauseMenu_UpdateMapLegend(PauseMenu *, int, int);
int PauseMenu_UpdateMessagesIndex(PauseMenu *, int, int);
int PauseMenu_UpdateNotes(PauseMenu *, int, int);
int PauseMenu_UpdateOptions(PauseMenu *, int, int);
int PauseMenu_UpdateOverwriteConfirm(PauseMenu *, int, int);
int PauseMenu_UpdateRadioMessageText(PauseMenu *, int, int);
int PauseMenu_UpdateRadioMessages(PauseMenu *, int, int);
int PauseMenu_UpdateResume(PauseMenu *, int);
int PauseMenu_UpdateSaveBeforeExitConfirm(PauseMenu *, int, int);
int PauseMenu_UpdateSaveBeforeMenuConfirm(PauseMenu *, int, int);
int PauseMenu_UpdateSaving(PauseMenu *, int, int);
int PauseMenu_UpdateSecurityPages(PauseMenu *, int, int);
int PauseMenu_UpdateSnackPages(PauseMenu *, int, int);
int PauseMenu_UpdateSpecialAmmoHint(PauseMenu *, int);
int PauseMenu_UpdateTabs(PauseMenu *, int);
int PauseMenu_UpdateWeaponPages(PauseMenu *, int, int);
int PauseMenu_UpdateWorldPages(PauseMenu *, int, int);
int *PauseMenu_Destroy(PauseMenu *, int);
ResumePrompt *ResumePrompt_Create(ResumePrompt *);
int ResumePrompt_Draw(ResumePrompt *);
int ResumePrompt_Update(ResumePrompt *, int);
ResumePrompt *ResumePrompt_Destroy(ResumePrompt *, int);

#endif
