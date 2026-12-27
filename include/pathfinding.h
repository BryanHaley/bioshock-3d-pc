#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "common.h"
#include "collision.h"
#include "lists.h"

struct GuideArrow {
  Model *model;
  int reserved_4[12];
  int visible;
  int reserved_38[13];
  int heading;
  int showing;
  int hiding;
  int scale;
  int tilt_height;
  short route;
  short point;
  int reserved_84[2];
  int route_count;
  int reserved_90[24];
  short stop_point;
  char reserved_f2[274];
  BoundingBox coder;
};

struct Route {
  int reserved_0[38];
  Entity *target;
  int reserved_9c;
};

struct NavGraph {
  BoundingBox *coder;
};

struct PriorityQueue {
  Costs *costs;
  int reserved_4;
  int *items;
  int reserved_c[4];
  int *positions;
  int reserved_20[3];
  int count;
};

struct Path {
  Block19 *unknown_0;
  int reserved_4[9];
  Vec3 offset;
  int reserved_34[9];
  EdgePoint *points;
  int unknown_5c;
  int *unknown_60;
  int unknown_64;
  int reserved_68[8];
  Vec3 *offset_2;
};

struct Block19 {
  int reserved_0;
  int unknown_4;
  int reserved_8[2];
};

struct NodeLink {
  AnyData *angle_x;
};

struct Edge2 {
  int reserved_0[802];
  int neighbour;
  int edge_cost;
  int edge_type;
};

struct CostSlot {
  AnyData *angle_x;
};

struct PositionEntry {
  AnyData *angle_x;
  int reserved_4;
};

struct Node2 {
  int reserved_0[3];
  int unknown_c;
  unsigned char unknown_10;
  char reserved_11[3];
};

struct Pathfinder {
  Block176 *graph;
  int reserved_4;
  AnyData *angle_x;
  int unknown_c;
  int reserved_10[3];
  int *total_costs;
  int unknown_20;
  int reserved_24[2];
  PointerList2 came_from;
  PointerList2 node_links;
  int start_node;
  int goal_node;
  List node_path;
};

struct Scratch6 {
  int x_high;
  int entity_y;
  int unknown_8;
  int found_id;
  int unknown_10;
  int dz;
};

struct Nodes {
  int reserved_0;
  Vec3 offset;
};

struct Costs {
  int reserved_0;
  int *unknown_4;
};

struct Block176 {
  int reserved_0[800];
};

struct Path2 {
  int reserved_0[109];
  short unknown_1b4;
  char reserved_1b6[22];
  Vec3 *points;
  int point_count;
  int point_capacity;
  int point_growth;
};

struct Waypoints {
  int reserved_0;
  Vec3 *offset;
  int slot;
  int new_capacity;
  int unknown_10;
};

struct ParentEntry {
  int *parent;
};

struct Path3 {
  int reserved_0[37];
  int unknown_94;
};

struct Value {
  AnyData *angle_x;
  int reserved_4;
  char *magnitude;
};

extern const long long table_25;

Pathfinder *Pathfinder_Create(Pathfinder *, BoundingBox *);
void Pathfinder_BuildNodePath(Pathfinder *, List *);
void Pathfinder_BuildWaypoints(Pathfinder *, Waypoints *);
int Pathfinder_FindNearestNodeInArea(Pathfinder *, int *, Sector *);
int Pathfinder_FindPath(Pathfinder *, int, int);
int Pathfinder_FindVisibleNodeAt(Nodes **, int *, Area *, Vec3 *);
void Pathfinder_RebuildNodePath(Pathfinder *);
Items4 *Pathfinder_Destroy(Pathfinder *, int);
int GuideArrow_Render(GuideArrow *, int);
int GuideArrow_SelectRoute(GuideArrow *, int);
int GuideArrow_Update(GuideArrow *, Vec3 *);
void GuideArrow_UpdateScale(GuideArrow *);
Quad *GuideArrow_Destroy(GuideArrow *, int);
void Path_AddPoint(Path2 *, Vec3 *);
void Path_CheckSegments(Path *);
void Path_DrawDebug(Path *);
int Path_GetLength(Path3 *);
int Path_StripDirectory(char *);
int PriorityQueue_Pop(PriorityQueue *, int, AnyData *, AnyData *);
void PriorityQueue_Push(PriorityQueue *, int);
void PriorityQueue_SiftUp(PriorityQueue *, int, AnyData *, int *);
NavGraph *NavGraph_Create(NavGraph *);
int NavGraph_Load(NavGraph *, char *);
void PathNode_Reset(Node2 *);

#endif
