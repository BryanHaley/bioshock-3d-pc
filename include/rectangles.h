#ifndef RECTANGLES_H
#define RECTANGLES_H

#include "common.h"

struct Rect {
  short unknown_0;
  short unknown_2;
  short unknown_4;
  short unknown_6;
};

struct Rect2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct Box {
  int center_x;
  int center_y;
  int half_width;
  int half_height;
  int reserved_10[2];
};

void Box_FromCorners(Box *, int, int, int, int);
void Box_Intersect(Box *, int, int, int, int, int, int, int, int);
void Rect_CreateCopy(Rect2 *, ImageSource *);
void Rect_Copy(Destination *, Colour *);

#endif
