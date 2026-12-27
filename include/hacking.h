#ifndef HACKING_H
#define HACKING_H

#include "common.h"

struct ColumnTiles {
  int reserved_0[120];
};

struct SpeedTile {
  int reserved_0[6];
  short speed_value;
};

struct TileOffset {
  int unknown_0;
  int unknown_4;
  char pad_8[4];
  ColumnTiles *column_tiles;
  int unknown_10;
};

struct Button {
  CameraNode *camera_node;
  char *unknown_4;
  int reserved_8;
};

struct Buttons {
  Button button[1];
  int unknown_c;
  int unknown_10;
  char pad_14[4];
};

struct TutorialSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int unknown_ec;
};

struct Target9 {
  int reserved_0[30];
  int unknown_78;
  int reserved_7c[2];
  int unknown_84;
  char reserved_88[193];
  unsigned char unknown_149;
  char reserved_14a[270];
  short difficulty_b;
  short difficulty_a;
  short difficulty_c;
  char reserved_25e[2];
};

struct Tiles {
  int reserved_0[120];
};

struct Tile {
  char reserved_0[1];
  unsigned char unknown_1;
  char reserved_2[18];
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int reserved_24[5];
  short unknown_38;
  char reserved_3a[2];
  int unknown_3c;
  int reserved_40[2];
  int unknown_48;
  int unknown_4c;
};

struct HackingGame2 {
  Tiles tiles[3];
  int reserved_5a0[93];
  int is_input_locked;
  int reserved_718[704];
  Tile tile;
  int reserved_1268;
  Quad *assets;
  Quad *quad;
  AdamSprite *cursor_sprite;
  int reserved_1278[2];
  Quad *leak_sprite;
  int reserved_1284[6];
  PanelSprite *panel_sprite;
  int reserved_12a0[3];
  short cursor_column;
  short cursor_row;
  int reserved_12b0;
  short unknown_12b4;
  short exit_column;
  short leak_ticks;
  short leak_frame;
  short flow_row;
  short flow_column;
  int last_move_time;
  int reserved_12c4;
  int left_repeating;
  int right_repeating;
  int up_repeating;
  int down_repeating;
  int can_repeat;
  char reserved_12dc[37];
  unsigned char next_direction;
  unsigned char flow_direction;
  char reserved_1303[1];
  int is_leaking;
  int has_reached_exit;
  unsigned char tutorial_page;
  char reserved_130d[3];
  VendingMachine *device;
  int reserved_1314;
  unsigned char menu_choice;
  char reserved_1319[3];
  int needs_redraw;
  int reserved_1320;
  int unknown_1324;
  int alarm_on_failure;
  int is_waiting_to_start;
  unsigned char result;
  char reserved_1331[5017];
  short unknown_26ca;
  char reserved_26cc[150];
  short buy_out_price;
  int can_buy_out;
  unsigned char menu_size;
  char reserved_2769[3];
  int has_moved;
  int is_menu_open;
  int is_showing_tutorial;
  unsigned char result_stage;
  char reserved_2779[3];
};

struct HackingScratch {
  CameraNode *camera_node;
  char *unknown_4;
  char pad_8[4];
  Tiles *tiles;
};

struct TileSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[35];
  Quad *quad;
};

struct WalletSprite {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int unknown_ec;
  int unknown_f0;
};

struct ResultPanel {
  int reserved_0[29];
  int unknown_74;
  int reserved_78[16];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[47];
  int unknown_ec;
  int unknown_f0;
};

struct SisterPicture {
  int reserved_0[46];
  int unknown_b8;
  unsigned char unknown_bc;
  char reserved_bd[3];
};

struct Hacking2 {
  int reserved_0[1196];
  short unknown_12b0;
  short unknown_12b2;
  int reserved_12b4[2];
  short unknown_12bc;
  short unknown_12be;
  int reserved_12c0[16];
  unsigned char unknown_1300;
  char reserved_1301[1];
};

struct Cell {
  int reserved_0;
  int x;
  int y;
  int unknown_c;
};

struct TileRow {
  int reserved_0[120];
};

struct Hacking3 {
  TileRow tile_row[21];
  short value;
};

struct S3689 {
  int reserved_0[120];
};

struct RowPointer {
  int reserved_0[20];
};

struct Piece {
  char reserved_0[1];
  unsigned char filled;
};

struct Target4 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[127];
  int unknown_84;
  int reserved_88[46];
  AnimatedModel *animated_model;
  int reserved_144[65];
  int is_in_range;
  int reserved_24c[82];
  int unknown_394;
};

struct LineWidth2 {
  char reserved_0[5];
};

struct RightRow {
  char reserved_0[23];
};

struct BottomStep {
  char reserved_0[27];
};

struct LeftStep {
  char reserved_0[23];
};

struct ExitLeftStep {
  char reserved_0[23];
};

struct PanelSprite {
  int reserved_0[59];
  int unknown_ec;
};

struct Position {
  int x;
  int y;
  char *z;
};

struct HackingGame {
  ColumnTiles column_tiles[9];
  int reserved_10e0[83];
  Quad *held_tile_sprite;
  Quad *held_flow_sprite;
  int reserved_1234[12];
  int unknown_1264;
  Quad *backdrop;
  Quad *quad;
  Quad *quad_2;
  Quad *cursor_sprite;
  Quad *entry_arrow;
  Quad *exit_arrow;
  Quad *flash_sprite;
  Quad *menu_panel;
  Quad *button_sprite;
  Quad *button_highlight;
  Quad *speed_marker;
  TutorialSprite *tutorial_sprite;
  TutorialSprite *last_tutorial_sprite;
  ResultPanel *result_panel;
  SisterPicture *sister_picture;
  WalletSprite *wallet_sprite;
  Quad *result_animation;
  short cursor_column;
  short cursor_row;
  short start_column;
  short start_row;
  short end_column;
  short end_row;
  short unknown_12b8;
  short unknown_12ba;
  char reserved_12bc[2];
  short unknown_12be;
  int unknown_12c0;
  int unknown_12c4;
  int unknown_12c8;
  int unknown_12cc;
  int unknown_12d0;
  int unknown_12d4;
  int reserved_12d8[10];
  unsigned char entry_side;
  char reserved_1301[1];
  unsigned char flow_direction;
  char reserved_1303[1];
  int unknown_1304;
  int unknown_1308;
  unsigned char tutorial_page;
  unsigned char speed_bar_width;
  char reserved_130e[2];
  LootTarget *target;
  int reserved_1314;
  unsigned char menu_selection;
  unsigned char unknown_1319;
  char reserved_131a[1];
  unsigned char speed;
  int flash_on;
  int reserved_1320;
  int is_overloaded;
  int is_alarm_triggered;
  int unknown_132c;
  unsigned char unknown_1330;
  char reserved_1331[2000];
  signed char message_line_count;
  char reserved_1b02[3014];
  short entry_position;
  short exit_position;
  int reserved_26cc[37];
  short board_number;
  short buyout_cost;
  int can_buy_out;
  unsigned char option_count;
  unsigned char unknown_2769;
  char reserved_276a[2];
  int unknown_276c;
  int is_menu_open;
  int is_tutorial_shown;
  unsigned char result;
  char reserved_2779[3];
};

struct Hacking {
  S3689 unknown_0[9];
  int reserved_10e0[115];
  short column;
  short unknown_12ae;
  char reserved_12b0[2129];
  signed char unknown_1b01;
  char reserved_1b02[2008];
  char help_text[1170];
  int unknown_276c;
};

struct WordInfo {
  unsigned short text_length;
  char pad_2[2];
  int word_length;
};

struct FirstSlot {
  char reserved_0[4913];
  char unknown_1331[1];
};

extern const char border_positions[];

HackingGame *HackingGame_Create(HackingGame *);
int HackingGame_AnimateLeak(HackingGame2 *);
void HackingGame_CheckFlowShape(Hacking2 *);
int HackingGame_EnterNextTile(HackingGame2 *);
HackingGame2 *HackingGame_IsAtExit(HackingGame2 *, int, int, int);
void HackingGame_MarkTileFilled(Hacking2 *);
int HackingGame_PickRandom(HackingGame *, int *, unsigned int);
void HackingGame_PlaceEndpoints(HackingGame *);
int HackingGame_Release(int *, int);
int HackingGame_Render(HackingGame *, int);
void HackingGame_SetFlowSpeed(Hacking3 *, int, int);
void HackingGame_SetUpSprites(HackingGame *);
void HackingGame_Shuffle(HackingGame *, int *, int);
void HackingGame_Start(HackingGame *, int, int, LootTarget *, int);
void HackingGame_StartFlow(HackingGame *, int);
Vec3 *HackingGame_SwapTile(HackingGame2 *);
HackingGame2 *HackingGame_TickStartDelay(HackingGame2 *, int);
int HackingGame_Update(HackingGame2 *, int);
void HackingGame_UpdateHelpText(Hacking *);
int HackingGame_WrapHelpText(Hacking *, char *);
Quad *HackingGame_Destroy(HackingGame *, int);
Quad *HackingGame_DestroyParts(int, int);
int Hackable_StartHacking(Target9 *);
int Hackable_Update(Target4 *);
void Hackable_UpdatePrompt(Entity *);

#endif
