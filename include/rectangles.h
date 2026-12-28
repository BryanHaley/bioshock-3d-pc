#ifndef RECTANGLES_H
#define RECTANGLES_H

#include "common.h"

struct RectData {
  short unknown_0;
  short unknown_2;
  short unknown_4;
  short unknown_6;
};

struct Box {
  int center_x;
  int center_y;
  int half_width;
  int half_height;
  int reserved_10[2];
};

class Rect {
public:
  Rect(ImageSource *source);

  void Copy(Colour *source);

  int min_z;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

void Box_FromCorners(Box *, int, int, int, int);
void Box_Intersect(Box *, int, int, int, int, int, int, int, int);

#endif
