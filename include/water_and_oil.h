#ifndef WATER_AND_OIL_H
#define WATER_AND_OIL_H

#include "common.h"
#include "collision.h"
#include "enemy.h"
#include "entity.h"

class OilSlick : public Entity {
public:
  OilSlick(char *name);
  virtual ~OilSlick();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void CreatePatches(int count);
  void SetAreaEnd2(EndPoint *point);
  void SetAreaStart2(Vec3 *point);

  BoundingBox unknown_140;
  TrackEntries *patches;
  PathPoints path_points;
  int unknown_1c4;
  int y;
  int z;
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z_2;
  Vec3 unknown_1dc;
};

class Water : public Entity {
public:
  Water(char *name);
  virtual ~Water();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void AllocateVertices(int count);
  void SetMaxCorner(Corner *corner);
  void SetMinCorner(Vec3 *corner);

  int unknown_140;
  Entity **touching;
  int touching_count;
  int touching_capacity;
  int touching_grow;
  Player *player;
  BoundingBox unknown_158;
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
  Vec3 unknown_1f4;
};

#ifndef PC
extern const char OilSlick_methods[];
extern const char Water_methods[];
#endif

#endif
