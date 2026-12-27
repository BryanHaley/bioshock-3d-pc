// One tile of the hacking puzzle, and how water fills it.

#include "bioshock.h"

int PipeTile_FillBendA(PipeTile *tile, int direction, int unused, int unused_too) {
  int delay;
  int filling;
  short fill;
  int is_fast;
  int ticks;
  int next_ticks;
  int step;
  Quad *sprite;
  int left;
  int right;
  int left_fixed;
  Quad *shown_sprite;
  int is_fast_2;
  int ticks_2;
  int next_ticks_2;
  int step_2;
  Quad *sprite_2;
  int left_2;
  int top;
  int bottom;

  delay = PipeTile_GetFlowDelay(tile, direction, direction, unused_too);
  filling = 1;
  fill = tile->fill;
  if (direction == 1) {
    if (fill >= 8) {
      return 1;
    }
    is_fast = tile->is_fast;
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks = ticks + 1;
    tile->ticks = next_ticks;
    if (next_ticks % delay == 0) {
      step = tile->fill_step;
      tile->fill = fill + step;
    }
    sprite = tile->sprite;
    if (sprite == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite, 0, 0, 0x190000, 0x190000);
    left = 25 * *(unsigned short *)&tile->fill;
    right = (left + 25) << 16;
    left_fixed = left * 0x10000;
    shown_sprite = tile->sprite;
    top = 8192000;
    bottom = 0x960000;
  } else {
    if (fill >= 8) {
      return 1;
    }
    is_fast_2 = tile->is_fast;
    if (is_fast_2 != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks_2 = tile->ticks;
    if (is_fast_2 != 0) {
      delay = 1;
    }
    next_ticks_2 = ticks_2 + 1;
    tile->ticks = next_ticks_2;
    if (next_ticks_2 % delay == 0) {
      step_2 = tile->fill_step;
      tile->fill = fill + step_2;
    }
    sprite_2 = tile->sprite;
    if (sprite_2 == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite_2, 0, 0, 0x190000, 0x190000);
    left_2 = 25 * *(unsigned short *)&tile->fill;
    right = (left_2 + 25) << 16;
    left_fixed = left_2 * 0x10000;
    shown_sprite = tile->sprite;
    top = 0xcd0000;
    bottom = 0xe60000;
  }
  Sprite_SetTextureRect(shown_sprite, left_fixed, top, right, bottom);
  tile->is_filling = filling;
  return 0;
}

int PipeTile_FillBendB(PipeTile *tile, int direction, int unused, int unused_too) {
  int delay;
  int filling;
  short fill;
  int is_fast;
  int ticks;
  int next_ticks;
  int step;
  Quad *sprite;
  int left;
  int right;
  int left_fixed;
  Quad *shown_sprite;
  int is_fast_2;
  int ticks_2;
  int next_ticks_2;
  int step_2;
  Quad *sprite_2;
  int left_2;
  int top;
  int bottom;

  delay = PipeTile_GetFlowDelay(tile, direction, direction, unused_too);
  filling = 1;
  fill = tile->fill;
  if (direction == 1) {
    if (fill >= 8) {
      return 1;
    }
    is_fast = tile->is_fast;
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks = ticks + 1;
    tile->ticks = next_ticks;
    if (next_ticks % delay == 0) {
      step = tile->fill_step;
      tile->fill = fill + step;
    }
    sprite = tile->sprite;
    if (sprite == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite, 0, 0, 0x190000, 0x190000);
    left = 25 * *(unsigned short *)&tile->fill;
    right = (left + 25) << 16;
    left_fixed = left * 0x10000;
    shown_sprite = tile->sprite;
    top = 0xaf0000;
    bottom = 0xc80000;
  } else {
    if (fill >= 8) {
      return 1;
    }
    is_fast_2 = tile->is_fast;
    if (is_fast_2 != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks_2 = tile->ticks;
    if (is_fast_2 != 0) {
      delay = 1;
    }
    next_ticks_2 = ticks_2 + 1;
    tile->ticks = next_ticks_2;
    if (next_ticks_2 % delay == 0) {
      step_2 = tile->fill_step;
      tile->fill = fill + step_2;
    }
    sprite_2 = tile->sprite;
    if (sprite_2 == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite_2, 0, 0, 0x190000, 0x190000);
    left_2 = 25 * *(unsigned short *)&tile->fill;
    right = (left_2 + 25) << 16;
    left_fixed = left_2 * 0x10000;
    shown_sprite = tile->sprite;
    top = 0xe10000;
    bottom = 0xfa0000;
  }
  Sprite_SetTextureRect(shown_sprite, left_fixed, top, right, bottom);
  tile->is_filling = filling;
  return 0;
}

int PipeTile_FillBendC(PipeTile *tile, int direction, int unused, int unused_too) {
  int delay;
  int filling;
  short fill;
  int is_fast;
  int ticks;
  int next_ticks;
  int step;
  Quad *sprite;
  int left;
  int right;
  int left_fixed;
  Quad *shown_sprite;
  int is_fast_again;
  int ticks_again;
  int next_ticks_again;
  int step_again;
  Quad *sprite_again;
  int left_again;
  int top;
  int bottom;

  delay = PipeTile_GetFlowDelay(tile, direction, direction, unused_too);
  filling = 1;
  fill = tile->fill;
  if (direction == 1) {
    if (fill >= 8) {
      return 1;
    }
    is_fast = tile->is_fast;
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks = ticks + 1;
    tile->ticks = next_ticks;
    if (next_ticks % delay == 0) {
      step = tile->fill_step;
      tile->fill = fill + step;
    }
    sprite = tile->sprite;
    if (sprite == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite, 0, 0, 0x190000, 0x190000);
    left = 25 * *(unsigned short *)&tile->fill;
    right = (left + 25) << 16;
    left_fixed = left * 0x10000;
    shown_sprite = tile->sprite;
    top = 0xe60000;
    bottom = 0xff0000;
  } else {
    if (fill >= 8) {
      return 1;
    }
    is_fast_again = tile->is_fast;
    if (is_fast_again != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks_again = tile->ticks;
    if (is_fast_again != 0) {
      delay = 1;
    }
    next_ticks_again = ticks_again + 1;
    tile->ticks = next_ticks_again;
    if (next_ticks_again % delay == 0) {
      step_again = tile->fill_step;
      tile->fill = fill + step_again;
    }
    sprite_again = tile->sprite;
    if (sprite_again == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite_again, 0, 0, 0x190000, 0x190000);
    left_again = 25 * *(unsigned short *)&tile->fill;
    right = (left_again + 25) << 16;
    left_fixed = left_again * 0x10000;
    shown_sprite = tile->sprite;
    top = 0x960000;
    bottom = 0xaf0000;
  }
  Sprite_SetTextureRect(shown_sprite, left_fixed, top, right, bottom);
  tile->is_filling = filling;
  return 0;
}

int PipeTile_FillBendD(PipeTile *tile, int direction, int unused, int unused_too) {
  int delay;
  int filling;
  short fill;
  int is_fast;
  int ticks;
  int next_ticks;
  int step;
  Quad *sprite;
  int left;
  int right;
  int left_fixed;
  Quad *shown_sprite;
  int is_fast_again;
  int ticks_again;
  int next_ticks_again;
  int step_again;
  Quad *sprite_again;
  int left_again;
  int top;
  int bottom;

  delay = PipeTile_GetFlowDelay(tile, direction, direction, unused_too);
  filling = 1;
  fill = tile->fill;
  if (direction == 1) {
    if (fill >= 8) {
      return 1;
    }
    is_fast = tile->is_fast;
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks = ticks + 1;
    tile->ticks = next_ticks;
    if (next_ticks % delay == 0) {
      step = tile->fill_step;
      tile->fill = fill + step;
    }
    sprite = tile->sprite;
    if (sprite == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite, 0, 0, 0x190000, 0x190000);
    left = 25 * *(unsigned short *)&tile->fill;
    right = (left + 25) << 16;
    left_fixed = left * 0x10000;
    shown_sprite = tile->sprite;
    top = 0xb40000;
    bottom = 0xcd0000;
  } else {
    if (fill >= 8) {
      return 1;
    }
    is_fast_again = tile->is_fast;
    if (is_fast_again != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 4;
    }
    ticks_again = tile->ticks;
    if (is_fast_again != 0) {
      delay = 1;
    }
    next_ticks_again = ticks_again + 1;
    tile->ticks = next_ticks_again;
    if (next_ticks_again % delay == 0) {
      step_again = tile->fill_step;
      tile->fill = fill + step_again;
    }
    sprite_again = tile->sprite;
    if (sprite_again == NULL) {
      return 0;
    }
    if (tile->fill >= 8) {
      tile->fill = 9;
    }
    Sprite_SetSize(sprite_again, 0, 0, 0x190000, 0x190000);
    left_again = 25 * *(unsigned short *)&tile->fill;
    right = (left_again + 25) << 16;
    left_fixed = left_again * 0x10000;
    shown_sprite = tile->sprite;
    top = 0xc80000;
    bottom = 0xe10000;
  }
  Sprite_SetTextureRect(shown_sprite, left_fixed, top, right, bottom);
  tile->is_filling = filling;
  return 0;
}

int PipeTile_FillStraightAcross(PipeTile *tile, int direction) {
  unsigned char speed_kind;
  int delay_direction;
  int delay;
  int filling;
  short fill;
  int is_fast;
  int ticks;
  int next_ticks;
  int step;
  Quad *sprite;
  int right;
  Quad *shown_sprite;
  int is_fast_2;
  int ticks_2;
  int next_ticks_2;
  int step_2;
  Quad *sprite_2;
  int bottom_right;

  if (tile->is_fast == 0) {
    tile->fill_step = 4;
  } else {
    tile->fill_step = 8;
  }
  speed_kind = *(signed char *)&tile->speed_kind;
  delay_direction = direction;
  if (speed_kind == 2) {
    tile->fill_step = 2;
    delay_direction = 2;
  }
  if (speed_kind == 1) {
    tile->fill_step = 8;
  }
  delay = PipeTile_GetFlowDelay(tile, delay_direction, 8, direction);
  filling = 1;
  fill = tile->fill;
  if (direction == 3) {
    if (fill > 20) {
      return 1;
    }
    is_fast = tile->is_fast;
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 8;
    }
    ticks = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks = ticks + 1;
    tile->ticks = next_ticks;
    if (next_ticks % delay == 0) {
      step = tile->fill_step;
      tile->fill = fill + step;
    }
    sprite = tile->sprite;
    if (sprite == NULL) {
      return 0;
    }
    if (tile->fill >= 20) {
      tile->fill = 22;
    }
    Sprite_SetSize(sprite, 0, 0, *(unsigned short *)&tile->fill * 0x10000, 0x170000);
    right = (*(unsigned short *)&tile->fill + 25) << 16;
    shown_sprite = tile->sprite;
    bottom_right = right;
  } else {
    if (fill > 20) {
      return 1;
    }
    is_fast_2 = tile->is_fast;
    if (is_fast_2 != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 8;
    }
    ticks_2 = tile->ticks;
    if (is_fast_2 != 0) {
      delay = 1;
    }
    next_ticks_2 = ticks_2 + 1;
    tile->ticks = next_ticks_2;
    if (next_ticks_2 % delay == 0) {
      step_2 = tile->fill_step;
      tile->fill = fill + step_2;
    }
    sprite_2 = tile->sprite;
    if (sprite_2 == NULL) {
      return 0;
    }
    if (tile->fill >= 20) {
      tile->fill = 22;
    }
    Sprite_SetSize(sprite_2, 0, 0, (*(unsigned short *)&tile->fill + 5) << 16, 0x170000);
    right = (50 - tile->fill) << 16;
    shown_sprite = tile->sprite;
    bottom_right = 0x320000;
  }
  Sprite_SetTextureRect(shown_sprite, right, 0x640000, bottom_right, 8192000);
  tile->is_filling = filling;
  return 0;
}

int PipeTile_FillStraightDown(PipeTile *tile, int direction, int unused, int unused_too) {
  int delay;
  int is_fast;
  int filling;
  short fill;
  int ticks;
  int next_ticks;
  int step;
  Quad *sprite;
  int bottom;
  int ticks_2;
  int next_ticks_2;
  int step_2;
  Quad *sprite_2;

  delay = PipeTile_GetFlowDelay(tile, direction, direction, unused_too);
  is_fast = tile->is_fast;
  if (is_fast == 0) {
    tile->fill_step = 4;
  } else {
    tile->fill_step = 8;
  }
  if (tile->speed_kind == 2) {
    tile->fill_step = tile->speed_kind;
  } else if (tile->speed_kind == 1) {
    tile->fill_step = 8;
  }
  filling = 1;
  fill = tile->fill;
  if (direction == 1) {
    if (fill >= 20) {
      return 1;
    }
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 8;
    }
    ticks = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks = ticks + 1;
    tile->ticks = next_ticks;
    if (next_ticks % delay == 0) {
      step = tile->fill_step;
      tile->fill = fill + step;
    }
    sprite = tile->sprite;
    if (sprite == NULL) {
      return 0;
    }
    if (tile->fill > 20) {
      tile->fill = 20;
    }
    Sprite_SetSize(sprite, 0, 0, 0x190000, (*(unsigned short *)&tile->fill + 3) << 16);
    bottom = *(unsigned short *)&tile->fill + 100;
  } else {
    if (fill >= 18) {
      return 1;
    }
    if (is_fast != 0) {
      delay = tile->ticks + 9;
      tile->ticks = delay;
      tile->fill_step = 8;
    }
    ticks_2 = tile->ticks;
    if (is_fast != 0) {
      delay = 1;
    }
    next_ticks_2 = ticks_2 + 1;
    tile->ticks = next_ticks_2;
    if (next_ticks_2 % delay == 0) {
      step_2 = tile->fill_step;
      tile->fill = fill + step_2;
    }
    sprite_2 = tile->sprite;
    if (sprite_2 == NULL) {
      return 0;
    }
    if (tile->fill > 20) {
      tile->fill = 20;
    }
    Sprite_SetSize(sprite_2, 0, 0, 0x190000, (*(unsigned short *)&tile->fill + 2) << 16);
    bottom = 125 - tile->fill;
  }
  Sprite_SetTextureRect(tile->sprite, 0x190000, 0x640000, 0x320000, bottom * 0x10000);
  tile->is_filling = filling;
  return 0;
}

int PipeTile_GetFlowDelay(PipeTile *tile, int direction, int unused, int unused_too) {
  tile->flow_delay = 64;
  return (short)(64 - tile->speed);
}

void PipeTile_GetPosition(Position *position, int tile) {
  TilePosition *source;

  source = (TilePosition *)(tile + 4);
  position->x = source->unknown_0;
  position->y = source->unknown_4;
  position->z = source->unknown_8;
}

int PipeTile_GetShape(unsigned char *tile) { return *tile; }

int PipeTile_GetVariant(Tile *tile) { return tile->unknown_1; }

void PipeTile_SetShape(unsigned char *tile, int shape) { *tile = (signed char)shape; }

void GridCell_SetPosition(Cell *cell, int x, int y) {
  cell->x = x;
  cell->y = y;
  cell->unknown_c = 0;
}

int HackingGame_HasReachedExit(HackingGame2 *hacking) {
  unsigned short column;
  unsigned short exit_column;

  if (*(unsigned short *)&hacking->flow_row == *(unsigned short *)&hacking->unknown_12b4) {
    column = hacking->flow_column;
    exit_column = hacking->exit_column;
    if (column == exit_column &&
        HackingGame_IsAtExit(hacking, exit_column, column, *(unsigned short *)&hacking->unknown_12b4) != NULL) {
      return 1;
    }
  }
  return 0;
}

void HackingPiece_SetFilled(Piece *piece, int filled) { piece->filled = (signed char)filled; }

void HackingTile_Initialise(Tile *tile) {
  if (tile == NULL) {
    tile = (Tile *)operator_new(80);
  }
  if (tile != NULL) {
    tile->unknown_4c = 0;
    tile->unknown_38 = 60;
    tile->unknown_3c = 0;
    tile->unknown_48 = 2;
    tile->unknown_18 = 0;
    tile->unknown_20 = 0;
    tile->unknown_14 = 0;
    tile->unknown_1c = 0;
  }
}
