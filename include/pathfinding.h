#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "common.h"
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
  int coder[160802];
};

struct Route {
  int reserved_0[38];
  Entity *target;
  int reserved_9c;
};

class NavGraph {
public:
  NavGraph();

  int Load(char *file_name);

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
  Vec3 *points;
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

class Pathfinder {
public:
  Pathfinder(BoundingBox *graph);
  ~Pathfinder();

  void BuildNodePath(IntList *path);
  void BuildWaypoints(PointList *waypoints);
  int FindNearestNodeInArea(AnimatedEntity *entity, Sector *area);
  int FindPath(int start, int goal);
  void RebuildNodePath();

  Block176 *graph;
  IntList unknown_4;
  IntList unknown_18;
  LinkList came_from;
  LinkList node_links;
  int start_node;
  int goal_node;
  IntList node_path;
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

#ifndef PC
extern const long long table_25;
#endif

int Pathfinder_FindVisibleNodeAt(Nodes **, int *, Area *, Vec3 *);
int GuideArrow_Render(GuideArrow *, int);
int GuideArrow_SelectRoute(GuideArrow *, int);
int GuideArrow_Update(GuideArrow *, Vec3 *);
void GuideArrow_UpdateScale(GuideArrow *);
void GuideArrow_Destroy(GuideArrow *, int);
void Path_CheckSegments(Path *);
void Path_DrawDebug(Path *);
int Path_GetLength(Path3 *);
int Path_StripDirectory(char *);
int PriorityQueue_Pop(PriorityQueue *, int, AnyData *, AnyData *);
void PriorityQueue_Push(PriorityQueue *, int);
void PriorityQueue_SiftUp(PriorityQueue *, int, AnyData *, int *);

#endif
