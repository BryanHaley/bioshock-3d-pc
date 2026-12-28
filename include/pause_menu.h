#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include "common.h"

class PauseMenu {
public:
  PauseMenu();
  virtual ~PauseMenu();

  Vec3 *CreateMapSprites();
  Vec3 *CreateSisterSprite();
  int DrawAmmoPages();
  int DrawAudioDiaries();
  int DrawAudioDiaryText();
  int DrawControls();
  int DrawDownloadStatus();
  int DrawGoals();
  int DrawHelpIndex();
  int DrawLevelComplete();
  int DrawLoadConfirm();
  int DrawMainMenu();
  int DrawMap();
  int DrawMapLegend();
  int DrawMessagesIndex();
  int DrawNotes();
  int DrawOptions();
  int DrawOverwriteConfirm();
  int DrawPhotograph();
  int DrawRadioMessageText();
  int DrawRadioMessages();
  void DrawRowBars(int row_count);
  int DrawSaveBeforeExitConfirm();
  int DrawSaveBeforeMenuConfirm();
  int DrawSaving();
  int DrawSecurityPages();
  int DrawSnackPages();
  int DrawSpecialAmmoHint(int unused_value);
  int DrawWeaponPages();
  int DrawWorldPages();
  int Initialise();
  void LoadAudioDiaries();
  void LoadControlsText();
  void LoadGoalText(unsigned int goal_id);
  void LoadHelpPages(int section);
  void LoadRadioMessages();
  int PollClearKey(int event, int event_data);
  int PollSelectKey(int event, int event_data);
  int Render(int unused_value);
  int SetPage(int page);
  int Update();
  int UpdateAmmoPages(int event, int event_data);
  int UpdateAudioDiaries(int event, int event_data);
  int UpdateAudioDiaryText(int event, int event_data);
  int UpdateControls(int event, int event_data);
  int UpdateGoals(int event, int event_data);
  int UpdateHelpIndex(int event, int event_data);
  int UpdateLoadConfirm(int event, int event_data);
  int UpdateMainMenu(int event, int event_data);
  int UpdateMap(int event, int event_data);
  int UpdateMapLegend(int event, int event_data);
  int UpdateMessagesIndex(int event, int event_data);
  int UpdateNotes(int event, int event_data);
  int UpdateOptions(int event, int event_data);
  int UpdateOverwriteConfirm(int event, int event_data);
  int UpdateRadioMessageText(int event, int event_data);
  int UpdateRadioMessages(int event, int event_data);
  int UpdateResume(int handle_input);
  int UpdateSaveBeforeExitConfirm(int event, int event_data);
  int UpdateSaveBeforeMenuConfirm(int event, int event_data);
  int UpdateSaving(int event, int event_data);
  int UpdateSecurityPages(int event, int event_data);
  int UpdateSnackPages(int event, int event_data);
  int UpdateSpecialAmmoHint(int event);
  int UpdateTabs(int event);
  int UpdateWeaponPages(int event, int event_data);
  int UpdateWorldPages(int event, int event_data);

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
  char reserved_36[2];
  int reserved_38[8401];
  Sprite *highlight_bar;
  Sprite *radio_icon;
  Sprite *slider_sprite;
  Sprite *map_background;
  Sprite *button_icons;
  Sprite *map_popup;
  Sprite *sister_sprite;
  Sprite *money_icons;
  Sprite *sister_icon;
  Sprite *ammo_hint_box;
  Sprite *legend_icons;
  Sprite *banner_sprite;
  Sprite *character_sprite;
  Sprite *quote_backdrop;
  Sprite *results_backdrop;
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
  char reserved_83de[2];
  int reserved_83e0[15233];
  char reserved_171e4[2];
  char unknown_171e6[150];
  unsigned char goal_count;
  char reserved_1727d[3];
  int reserved_17280[975];
  int is_goal_open;
  short unknown_181c0;
  char reserved_181c2[2];
  int is_save_suspended;
  int reserved_181c8;
};

struct ModelPosition {
  int unknown_0;
  int unknown_4;
};

class ResumePrompt {
public:
  ResumePrompt();
  ~ResumePrompt();

  int Draw();
  int Update(int unused_value);

  char reserved_0[1];
  unsigned char unknown_1;
  short unknown_2;
};

struct Tag {
  int unknown_0;
  int tag_end;
};

#ifndef PC
extern const char PauseMenu_methods[];
extern const int goal_tag_template;
extern const int empty_text_4;
extern const char blank_goal_text[];
#endif

#endif
