#ifndef COLLISION_H
#define COLLISION_H

#include "common.h"

class BoundingBox {
public:
  BoundingBox *Assign(BoundingBox *source);
  void BuildCorners();
  void Set(AnyData *min_x, AnyData *min_y, AnyData *min_z, AnyData *max_x, AnyData *max_y, AnyData *max_z);
  void Destroy(int should_free);
  int GetCumulativeFrequency(unsigned int total_frequency);
  void Update(unsigned int total_frequency, int cumulative_frequency, int frequency);
  void Encode(unsigned int total_frequency, int cumulative_frequency, int frequency);
  void Start(int byte_count);
  BoundingBox *StringAssign(int *source);

  Model *low;
  int range;
  int range_step;
  Vec3 link;
  Vec3 offset;
  Vec3 offset_2;
  Vec3 offset_3;
  Vec3 offset_4;
  Vec3 offset_5;
  Vec3 offset_6;
  int min_x;
  AnyData *min_y;
  AnyData *min_z;
  AnyData *max_x;
  AnyData *max_y;
  Model *max_z;
};

struct SumLow {
  int reserved_0[83];
};

struct NegatedY {
  int reserved_0;
};

struct ToStart {
  int methods;
  NegatedY *negated_y;
  SumLow *sum_low;
  TwoZSign *two_zsign;
  MethodOwner *direction_x;
  int unknown_14;
  int along_x;
  int unknown_1c;
  int normal_z;
  int unknown_24;
  int normal_y_copy;
};

struct Scratch {
  int sum_high;
  NegatedY *negated_y;
  SumLow *sum_low;
};

struct Hit {
  int methods;
  NegatedY *negated_y;
  SumLow *sum_low;
};

class Octree {
public:
  Octree(AnyData *node_count, AnyData *vertex_count, AnyData *triangle_count);

  void Destroy(int free_memory);
  void AddEntityToSector(int sector_index, Entity *entity);
  int EntitiesOverlap(Entity *mover, Destination *destination, Entity *other);
  int FindSector(Vec3 *point, int start_sector);
  int GetAbsolute(int value);
  char *GetDistance(Vec3 *from, Vec3 *to);
  int GetSign(int value);
  int HasLineOfSight(Vec3 *from, Target3 *target);
  int IsPointInSector(Vec3 *point, int sector_index);
  int IsPointInTriangle(Triangle *triangle, Point6 *point);
  int SegmentHitsCylinder(Vec3 *start, Vec3 *end, Vec3 *center, int mover_radius, int target_radius, int mode);
  RayHit *TraceGround(Vec3 *start, Vec3 *end, Mover *mover);
  RayHit *TraceMovement(Vec3 *from, Vec3 *to, AnimatedEntity *mover, int mode);
  RayHit *TraceMovementRay(Vec3 *start, Vec3 *end, Entity *mover, int mode);
  RayHit *TraceProps(Vec3 *start, Vec3 *end, int mode, char *radius);
  RayHit *TraceShot(Vec3 *start, Vec3 *end, Entity *shooter, int mode);
  RayHit *TraceSlideRay(Vec3 *start, Vec3 *end, Entity *mover, int mode);
  void SetBranchNode(int node_index, Corner *corner, Vec3 *opposite_corner);
  void SetLeafNode(int node_index, int triangle_count, Corner *corner, Vec3 *opposite_corner);
  void SetLeafTriangle(int node_index, int slot, int triangle_index);
  void SetNodeChildren(int node_index, AnyData *first_child);
  void SetTriangle(int triangle_index, int first_vertex, int second_vertex, int third_vertex);
  char *SetTriangleNormal(int triangle_index, Vec3 *normal);
  void SetVertex(int vertex_index, AnyData *x, AnyData *y, int z);

  AnyData *node_count;
  AnyData *vertex_count;
  AnyData *triangle_count;
  TrackEntries *vertices;
  TrackEntries *triangles;
  Sectors2 *sectors;
  RayHit *trace_hit;
  RayHit *slide_hit;
};

struct OctreeTriangle {
  int first_vertex;
  int second_vertex;
  int third_vertex;
  Vec3 normal;
};

struct Area2 {
  char reserved_0[442];
  short count;
  int reserved_1bc;
  Vec3 *points;
};

struct GroupEntry {
  Entity *entity;
};

struct Vertex3 {
  AnyData *angle_x;
  AnyData *angle_x_2;
  int z;
};

struct Area {
  int reserved_0[16];
  Entity **entities;
  unsigned int entity_count;
  int reserved_48[138];
  int bounds[61];
};

struct Trace {
  int reserved_0[11];
  CollisionWorld *collision_world;
  int reserved_30[4];
  int unknown_40;
};

struct Destination {
  char *min_z;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct Point {
  int box_min_z;
  int unknown_4;
  int point_z;
  Entity *shooter;
  int ray_length;
};

struct SectorEntry {
  Entity *entity;
};

struct Ray {
  int dir_x;
  int dir_y;
  int dir_z;
  int length;
};

struct Ray2 {
  int ray_dir_x;
  int ray_dir_y;
  int ray_z;
  int length;
};

class CollisionWorld {
public:
  CollisionWorld();

  void Destroy(int free_memory);
  int CanSeeEntity(Vec3 *from, Target3 *entity);
  void DrawDebugLine(Vec3 *first, Vec3 *second, int flags);
  void DrawDebugShape(Vec3 *from, Vec3 *to);
  int DrawMarkers();
  Level *GetDistance(Vec3 *from, Vec3 *to);
  void LoadBinary(int *reader, int stream);
  void LoadText(TextFile *file);
  int RemoveFromSector(Entity *entity);
  RayHit *TraceGround(Vec3 *from, Vec3 *to, EntityView2 *mover);
  RayHit *TraceMovement(Vec3 *from, Vec3 *to, Entity *mover, char *flags);
  RayHit *TraceShot(Vec3 *from, Vec3 *to, Shooter *shooter, char *flags);
  RayHit *TraceSight(Vec3 *from, Vec3 *to, AnimatedEntity *viewer, int flags);
  void UpdateEntitySector(Entity *entity);

  Octree *tree;
  int reserved_4[12];
  Quad *quad;
};

struct Ray3 {
  int ray_dir_x;
  int ray_dir_y;
  int ray_z;
  int length;
};

struct Point6 {
  int unknown_0;
  int point_y;
  int point_z;
};

struct Corner {
  AnyData *x;
  AnyData *y;
  AnyData *z;
  int reserved_c;
};

struct S3797 {
  int reserved_0[8];
};

struct Block53 {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Block178 {
  int reserved_0[2];
  Vec3 *offset;
  short *unknown_c;
  int reserved_10[6];
};

struct Bounds {
  int unknown_0;
  int unknown_4;
  int reserved_8[10];
  int limit_source;
  int bottom;
};

struct Mover {
  int reserved_0[39];
  int unknown_9c;
};

struct BestHit {
  char pad_0[4];
  int unknown_4;
  char pad_8[4];
  int sector_total;
};

struct CollisionTriangle {
  int vertex_a;
  int vertex_b;
  int vertex_c;
  int normal;
  int reserved_10[2];
};

class RayHit {
public:
  RayHit();

  unsigned char kind;
  char reserved_1[3];
  Entity *entity;
  Vec3 point;
  Vec3 normal;
};

class Segment {
public:
  Segment(Vec3 *start, Vec3 *end);

  int reserved_0[3];
  Vec3 unknown_c;
};

int CollisionWorld_TouchesCylinder(int, Vec3 *, Vec3 *, Vec3 *, int, int, int, int);
BoundingBox *BoundingBox_Create(BoundingBox *, AnyData *, AnyData *, AnyData *, AnyData *, AnyData *, AnyData *);
void Area_AddCollisionEdges(Area2 *);
int Area_UpdateVisibleEntities(Area *);
BoxPair *BoxPair_Create(BoxPair *);
void BoxPair_Destroy(BoundingBox *, int);
int Boxes_Overlap(int, int, int, int, int, int, int, int);
int Circles_Overlap(int, Vec3 *, Vec3 *, int, int);
void Collision_UpdateEntityBox(int);
void HitTrace_FireAt(Trace *, int, int);

#endif
