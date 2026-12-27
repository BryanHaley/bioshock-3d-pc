#ifndef COLLISION_H
#define COLLISION_H

#include "common.h"

struct BoundingBox {
  int low;
  int range;
  int range_step;
  Vec3 link;
  Vec3 offset;
  Vec3 offset_2;
  Vec3 offset_3;
  Vec3 offset_4;
  Vec3 offset_5;
  Vec3 offset_6;
  AnyData *min_x;
  AnyData *min_y;
  AnyData *min_z;
  AnyData *max_x;
  AnyData *max_y;
  AnyData *max_z;
  int reserved_78[30];
  int is_active;
  int reserved_f4[549];
  Quad *fade_quad;
  char reserved_98c[5];
  unsigned char box_pair_count;
  char reserved_992[640754];
  int unknown_9d084;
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

struct Collision {
  Octree *octree;
  int reserved_4[12];
  Quad *quad;
};

struct Octree {
  AnyData *node_count;
  AnyData *vertex_count;
  AnyData *triangle_count;
  TrackEntries *vertices;
  TrackEntries *triangles;
  TrackEntries *nodes;
  FirstHit *first_hit;
  FirstHit *second_hit;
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
  EdgePoint *points;
};

struct Markers {
  int *unknown_0;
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
  Bounds2 bounds;
};

struct Mover4 {
  int reserved_0[26];
  Vec3 *offset;
  int reserved_6c[9];
  int mover_height;
  int reserved_94[3];
  int mover_radius;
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

struct FirstHit {
  unsigned char unknown_0;
  char reserved_1[3];
  int unknown_4;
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

struct Mover5 {
  int reserved_0[27];
  Block54 *unknown_6c;
  Vec3 *forward;
  int reserved_74[7];
  int unknown_90;
};

struct Mover2 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[99];
  Vec3 *offset;
  int reserved_6c[13];
  char *mover_radius;
  int reserved_a4[133];
  Camera *camera;
};

struct Ray2 {
  int ray_dir_x;
  int ray_dir_y;
  int ray_z;
  int length;
};

struct SlideHit {
  unsigned char kind;
  char reserved_1[3];
  Entity *entity;
  Vec3 point;
  Vec3 normal;
};

struct Map {
  int reserved_0[5];
  Block178 *unknown_14;
};

struct Mover3 {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[155];
  char *unknown_a0;
};

struct CollisionWorld {
  Tree *tree;
  int reserved_4[12];
  int *unknown_34;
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

struct Block54 {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct CollisionMap {
  int reserved_0[3];
  Vec3 *vertices;
  CollisionTriangle *triangles;
  Sectors2 *sectors;
  TraceHit *trace_hit;
  SlideHit *slide_hit;
};

struct Planes {
  S3797 unknown_0[8];
  int unknown_100;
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

void CollisionMap_AddEntityToSector(CollisionMap *, int, Entity *);
int CollisionMap_EntitiesOverlap(CollisionMap *, Mover4 *, Destination *, Entity *);
int CollisionMap_FindSector(Map *, Point *, int);
int CollisionMap_GetAbsolute(CollisionMap *, int);
char *CollisionMap_GetDistance(CollisionMap *, Vec3 *, Vec3 *);
int CollisionMap_GetSign(CollisionMap *, int);
void CollisionMap_GetTriangleCornerA(Vec3 *, CollisionMap *, int);
void CollisionMap_GetTriangleCornerB(Vec3 *, CollisionMap *, int);
void CollisionMap_GetTriangleCornerC(Vec3 *, CollisionMap *, int);
void CollisionMap_GetTriangleNormal(Vec3 *, CollisionMap *, int);
int CollisionMap_HasLineOfSight(CollisionMap *, Vec3 *, Target3 *);
void CollisionMap_IntersectSegmentTriangle(Vec3 *, CollisionMap *, Triangle *, Vec3 *, Vec3 *, Vec3 *);
int CollisionMap_IsPointInSector(Map *, Point *, int);
int CollisionMap_IsPointInTriangle(CollisionMap *, Triangle *, Point6 *);
int CollisionMap_SegmentHitsCylinder(CollisionMap *, Vec3 *, Vec3 *, Vec3 *, int, int, int);
TraceHit *CollisionMap_TraceGround(CollisionMap *, Vec3 *, Vec3 *, Mover *);
TraceHit *CollisionMap_TraceMovement(CollisionMap *, Vec3 *, Vec3 *, Mover5 *, int);
TraceHit *CollisionMap_TraceMovementRay(CollisionMap *, Vec3 *, Vec3 *, Mover2 *, int);
TraceHit *CollisionMap_TraceProps(CollisionMap *, Vec3 *, Vec3 *, int, char *);
TraceHit *CollisionMap_TraceShot(CollisionMap *, Vec3 *, Vec3 *, Entity *, int);
SlideHit *CollisionMap_TraceSlideRay(CollisionMap *, Vec3 *, Vec3 *, Mover3 *, int);
Collision *CollisionWorld_Create(Collision *);
int CollisionWorld_CanSeeEntity(CollisionWorld *, Vec3 *, Target3 *);
void CollisionWorld_DrawDebugLine(CollisionWorld *, EdgePoint *, EdgePoint *, int);
void CollisionWorld_DrawDebugShape(CollisionWorld *, Vec3 *, Vec3 *);
int CollisionWorld_DrawMarkers(Markers *);
LevelView *CollisionWorld_GetDistance(CollisionWorld *, Vec3 *, Vec3 *);
void CollisionWorld_LoadBinary(Mesh *, int *, int);
void CollisionWorld_LoadText(Collision *, TextFile *);
int CollisionWorld_RemoveFromSector(CollisionWorld *, EntityView7 *);
int CollisionWorld_TouchesCylinder(int, Vec3 *, Vec3 *, Vec3 *, int, int, int, int);
char *CollisionWorld_TraceGround(CollisionWorld *, Vec3 *, Vec3 *, EntityView2 *);
TraceHit *CollisionWorld_TraceMovement(CollisionWorld *, Vec3 *, Vec3 *, Entity *, char *);
TraceHit *CollisionWorld_TraceShot(CollisionWorld *, Vec3 *, Vec3 *, Shooter *, char *);
TraceHit *CollisionWorld_TraceSight(CollisionWorld *, Vec3 *, Vec3 *, Entity *, int);
void CollisionWorld_UpdateEntitySector(CollisionWorld *, Entity *);
Octree *Octree_Create(Octree *, AnyData *, AnyData *, AnyData *);
void Octree_SetBranchNode(Octree *, int, Corner *, Vec3 *);
void Octree_SetLeafNode(Octree *, int, int, Corner *, Vec3 *);
void Octree_SetLeafTriangle(Octree *, int, int, int);
void Octree_SetNodeChildren(Octree *, int, AnyData *);
void Octree_SetTriangle(Octree *, int, int, int, int);
char *Octree_SetTriangleNormal(Octree *, int, Vec3 *);
void Octree_SetVertex(Octree *, int, AnyData *, AnyData *, int);
BoundingBox *BoundingBox_Create(BoundingBox *, AnyData *, AnyData *, AnyData *, AnyData *, AnyData *, AnyData *);
BoundingBox *BoundingBox_Assign(BoundingBox *, BoundingBox *);
void BoundingBox_BuildCorners(BoundingBox *);
void BoundingBox_Set(BoundingBox *, AnyData *, AnyData *, AnyData *, AnyData *, AnyData *, AnyData *);
Quad *BoundingBox_Destroy(BoundingBox *, int);
void Area_AddCollisionEdges(Area2 *);
int Area_UpdateVisibleEntities(Area *);
BoundingBox *BoxPair_Create(BoundingBox *);
Quad *BoxPair_Destroy(BoundingBox *, int);
int Bounds_ContainsPoint(Bounds2 *, Vec3 *);
int Boxes_Overlap(int, int, int, int, int, int, int, int);
int Circles_Overlap(int, Vec3 *, Vec3 *, int, int);
void Collision_UpdateEntityBox(int);
void HitTrace_FireAt(Trace *, int, int);
FirstHit *RayHit_Create(FirstHit *);
BoundingBox *Segment_Create(BoundingBox *, Vec3 *, Vec3 *);

#endif
