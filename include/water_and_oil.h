#ifndef WATER_AND_OIL_H
#define WATER_AND_OIL_H

#include "common.h"

struct OilSlick {
  int methods;
  int reserved_4[25];
  int position;
  int reserved_6c[83];
  TrackEntries *patches;
  int patch_count;
  int reserved_1c0;
  int unknown_1c4;
  int y;
  int z;
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z_2;
};

struct Water {
  int methods;
  char reserved_4[2];
  short id;
  int reserved_8[24];
  int position;
  int reserved_6c[6];
  int is_stunned;
  int reserved_88[46];
  int unknown_140;
  Entity **touching;
  int touching_count;
  int touching_capacity;
  int touching_grow;
  Player *player;
  int reserved_158[24];
  int min_x;
  int min_y;
  int min_z;
  int max_x;
  int max_y;
  int max_z;
  int min_x_corner;
  int min_y_corner;
  int min_z_corner;
  AnyData *max_x_corner;
  AnyData *max_y_corner;
  int max_z_corner;
  TrackEntries *vertices;
  int vertex_count;
  unsigned char electrified_time;
  char reserved_1f1[3];
};

extern const char OilSlick_methods[];
extern const char Water_methods[];

Water *Water_Create(Water *, char *);
void Water_AllocateVertices(Water *, int);
int Water_HandleMessage(Water *, EntityMessage *);
int Water_Render(void);
int Water_Reset(void);
void Water_SetMaxCorner(Water *, Corner *);
void Water_SetMinCorner(Water *, Vec3 *);
int Water_Update(Water *);
void Water_UpdateFloorHeight(void);
Quad *Water_Destroy(Water *, int);
OilSlick *OilSlick_Create(OilSlick *, char *);
void OilSlick_CreatePatches(OilSlick *, int);
void OilSlick_SetAreaEnd(OilSlick *, EndPoint *);
void OilSlick_SetAreaStart(OilSlick *, Vec3 *);
Quad *OilSlick_Destroy(OilSlick *, int);

#endif
