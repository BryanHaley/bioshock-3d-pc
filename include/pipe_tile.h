#ifndef PIPE_TILE_H
#define PIPE_TILE_H

#include "common.h"

struct PipeTile {
  char reserved_0[1];
  unsigned char speed_kind;
  char reserved_2[30];
  Quad *sprite;
  short fill;
  char reserved_26[18];
  short flow_delay;
  char reserved_3a[2];
  int is_fast;
  short speed;
  char reserved_42[2];
  int ticks;
  int fill_step;
  int is_filling;
  int reserved_50[422];
  int is_fixed;
  Quad *sprite_2;
  Quad *flow_sprite;
  Quad *cover_sprite;
  TileSprite *tile_sprite;
  short unknown_6fc;
  char reserved_6fe[2];
  int has_flow;
  int unknown_704;
  int movable_flag;
  int was_filled_down;
  short unknown_710;
  char reserved_712[2];
  int unknown_714;
  short unknown_718;
  char reserved_71a[6];
  int unknown_720;
};

struct TilePosition {
  int unknown_0;
  int unknown_4;
  char *unknown_8;
};

int PipeTile_FillBendA(PipeTile *, int, int, int);
int PipeTile_FillBendB(PipeTile *, int, int, int);
int PipeTile_FillBendC(PipeTile *, int, int, int);
int PipeTile_FillBendD(PipeTile *, int, int, int);
int PipeTile_FillStraightAcross(PipeTile *, int);
int PipeTile_FillStraightDown(PipeTile *, int, int, int);
int PipeTile_GetFlowDelay(PipeTile *, int, int, int);
void PipeTile_GetPosition(Position *, int);
int PipeTile_GetShape(unsigned char *);
int PipeTile_GetVariant(Tile *);
void PipeTile_SetShape(unsigned char *, int);
void GridCell_SetPosition(Cell *, int, int);
int HackingGame_HasReachedExit(HackingGame2 *);
void HackingPiece_SetFilled(Piece *, int);
void HackingTile_Initialise(Tile *);

#endif
