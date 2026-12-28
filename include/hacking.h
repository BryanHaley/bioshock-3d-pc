#ifndef HACKING_H
#define HACKING_H

#include "common.h"
#include "pipe_tile.h"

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

struct Tiles {
  int reserved_0[120];
};

struct HackingScratch {
  CameraNode *camera_node;
  char *unknown_4;
  char pad_8[4];
  Tiles *tiles;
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

struct S3689 {
  int reserved_0[120];
};

struct RowPointer {
  int reserved_0[20];
};

#ifdef PC
struct alignas(4) LineWidth2 {
#else
struct LineWidth2 {
#endif
  char reserved_0[5];
};

#ifdef PC
struct alignas(4) RightRow {
#else
struct RightRow {
#endif
  char reserved_0[23];
};

#ifdef PC
struct alignas(4) BottomStep {
#else
struct BottomStep {
#endif
  char reserved_0[27];
};

#ifdef PC
struct alignas(4) LeftStep {
#else
struct LeftStep {
#endif
  char reserved_0[23];
};

#ifdef PC
struct alignas(4) ExitLeftStep {
#else
struct ExitLeftStep {
#endif
  char reserved_0[23];
};

struct Position {
  int x;
  int y;
  char *z;
};

class HackingGame {
public:
  HackingGame();
  ~HackingGame();

  int AnimateLeak();
  void CheckFlowShape();
  int EnterNextTile();
  HackingGame *IsAtExit(int unused, int unused_too, int unused_also);
  void MarkTileFilled();
  int PickRandom(int *values, unsigned int count);
  void PlaceEndpoints();
  int Render(int unused);
  void SetFlowSpeed(int difficulty, int value);
  void SetUpSprites();
  void Shuffle(int *values, int count);
  void Start(int difficulty, int board_number, Entity *target, int buyout_cost);
  void StartFlow(int offset);
  Vec3 *SwapTile();
  HackingGame *TickStartDelay(int unused);
  int Update(int unused);
  void UpdateHelpText();
  int WrapHelpText(char *text);
  int HasReachedExit();
  int ReadWord(char *text, char *word, WordInfo *length_info, unsigned short *position);

  ColumnTiles column_tiles[9];
  int reserved_10e0[78];
  HackingTile tile;
  Sprite *backdrop;
  Sprite *quad;
  Sprite *quad_2;
  Sprite *cursor_sprite;
  Sprite *entry_arrow;
  Sprite *exit_arrow;
  Sprite *flash_sprite;
  Sprite *menu_panel;
  Sprite *button_sprite;
  Sprite *button_highlight;
  Sprite *speed_marker;
  Sprite *tutorial_sprite;
  Sprite *last_tutorial_sprite;
  Sprite *result_panel;
  Sprite *sister_picture;
  Sprite *wallet_sprite;
  Quad *result_animation;
  short cursor_column;
  short cursor_row;
  short start_column;
  short start_row;
  short end_column;
  short exit_column;
  short leak_ticks;
  short leak_frame;
  short flow_row;
  short flow_column;
  int last_move_time;
  int unknown_12c4;
  int left_repeating;
  int right_repeating;
  int up_repeating;
  int down_repeating;
  int can_repeat;
  int reserved_12dc[9];
  unsigned char entry_side;
  unsigned char next_direction;
  unsigned char flow_direction;
  char reserved_1303[1];
  int is_leaking;
  int has_reached_exit;
  unsigned char tutorial_page;
  unsigned char speed_bar_width;
  char reserved_130e[2];
  Entity *device;
  int reserved_1314;
  unsigned char menu_choice;
  unsigned char unknown_1319;
  char reserved_131a[1];
  unsigned char speed;
  int flash_on;
  int reserved_1320;
  int is_overloaded;
  int is_alarm_triggered;
  int is_waiting_to_start;
  unsigned char result;
  char reserved_1331[3];
  int reserved_1334[499];
  char reserved_1b00[1];
  signed char message_line_count;
  char reserved_1b02[2];
  int reserved_1b04[753];
  short entry_position;
  short exit_position;
  int reserved_26cc[37];
  short board_number;
  short buyout_cost;
  int can_buy_out;
  unsigned char option_count;
  unsigned char unknown_2769;
  char reserved_276a[2];
  int has_moved;
  int is_menu_open;
  int is_showing_tutorial;
  unsigned char result_stage;
  char reserved_2779[3];
};

struct WordInfo {
  unsigned short text_length;
  char pad_2[2];
  int word_length;
};

#ifdef PC
struct alignas(4) FirstSlot {
#else
struct FirstSlot {
#endif
  char reserved_0[4913];
  char unknown_1331[1];
};

#ifndef PC
extern const char border_positions[];
#endif

void HackingGame_Release(int *, int);
void HackingGame_DestroyParts(int, int);

#endif
