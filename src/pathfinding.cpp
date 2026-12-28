// Finds the way through a level, for enemies and for the guide arrow.

#include "bioshock.h"

Pathfinder::Pathfinder(BoundingBox *graph) {
  int zero;

  IntList_Create((IntList *)((int)this + 4));
  IntList_Create((IntList *)((int)this + 24));
  PointerList_Create3(&came_from);
  PointerList_Create3(&node_links);
  IntList_Create(&node_path);
  this->graph = (Block176 *)graph;
  unknown_4.nav_node_count = 0;
  ((IntList *)((int)this + 4))->Reserve((unsigned int)graph->low);
  zero = 0;
  ((IntList *)((int)this + 4))->Fill(*(int *)this->graph, (Value *)&zero);
  unknown_18.nav_node_count = 0;
  ((IntList *)((int)this + 24))->Reserve(*(int *)this->graph);
  ((IntList *)((int)this + 24))->Fill(*(int *)this->graph, (Value *)&zero);
  came_from.count = 0;
  came_from.Reserve(*(int *)this->graph);
  came_from.Fill(*(int *)this->graph, &zero);
  node_links.count = 0;
  node_links.Reserve(*(int *)this->graph);
  node_links.Fill(*(int *)this->graph, &zero);
  start_node = -1;
  goal_node = -1;
}

void Pathfinder::BuildNodePath(IntList *path) {
  int zero;
  int node;
  ParentEntry *parent_entry;
  int *parent;
  int count;

  AT(PointerList, path, 4).items = 0;
  path->Reserve(*(int *)graph);
  zero = 0;
  path->Fill(*(int *)graph, (Value *)&zero);
  node = goal_node;
  if (node >= 0) {
    path->Insert((AnyData *)node, 0);
    count = 0;
    do {
      if (start_node == node) {
        break;
      }
      parent_entry = (ParentEntry *)&came_from.items[node];
      parent = parent_entry->parent;
      if (parent == NULL) {
        break;
      }
      node = *parent;
      path->Insert((AnyData *)node, 0);
      count++;
    } while (*(int *)graph - 2 > count);
  }
}

void Pathfinder::BuildWaypoints(PointList *waypoints) {
  int zero;
  int node;
  ParentEntry *parent_entry;
  AnyData *parent;
  int count;
  unsigned int index;
  int *node_id;
  Node *graph_node;
  int x;
  int y;
  int z;
  unsigned int needed;
  unsigned int new_capacity;
  int slot;
  Vec3 *waypoint;

  AT(PointerList, &node_path, 4).items = 0;
  node_path.Reserve(*(int *)graph);
  zero = 0;
  node_path.Fill(*(int *)graph, (Value *)&zero);
  node = goal_node;
  if (node >= 0) {
    node_path.Insert((AnyData *)node, 0);
    count = 0;
    do {
      if (start_node == node) {
        break;
      }
      parent_entry = (ParentEntry *)&came_from.items[node];
      parent = (AnyData *)parent_entry->parent;
      if (parent == NULL) {
        break;
      }
      node = *(int *)parent;
      node_path.Insert((AnyData *)node, 0);
      count++;
    } while (*(int *)graph - 2 > count);
    waypoints->path_length = 0;
    index = 0;
    while (*(unsigned int *)&AT(PointerList, &node_path, 4).items > index) {
      node_id = (int *)(AT(PointerList, &node_path, 4).unknown_0 + index * 4);
      graph_node = (Node *)((int)graph + *node_id * 16);
      x = (int)graph_node->one_child;
      y = graph_node->symbol;
      z = graph_node->z;
      needed = waypoints->path_length + 1;
      if (*(unsigned int *)&waypoints->capacity < needed) {
        new_capacity = waypoints->capacity + waypoints->growth;
        waypoints->capacity = new_capacity;
        if (new_capacity < needed) {
          waypoints->capacity = needed;
        }
        waypoints->waypoints = (Vec3 *)REALLOC(waypoints->waypoints, 12 * waypoints->capacity);
      }
      slot = waypoints->path_length;
      index++;
      waypoints->path_length = slot + 1;
      waypoint = &waypoints->waypoints[slot];
      waypoint->x = x;
      waypoint->y = y;
      waypoint->z = z;
    }
  }
}

// Picks the closest path point of an area that can be seen from here.
int Pathfinder::FindNearestNodeInArea(AnimatedEntity *entity, Sector *area) {
  Scratch6 scratch;
  unsigned int i;
  int *node_id;
  Node *node;
  int *node_x;
  int dx;
  int node_y;
  int entity_y;
  long long x_squared;
  long long y_squared;
  int x_high;
  int dz;
  int *visible_id;
  int *node_ids;
  int *slot;
  int found_id;
  long long distance_squared;
  long long best_distance;
  long long y_low;
  long long x_low;
  AnimatedEntity *entity_object;

  best_distance = *&table_25;
  scratch.found_id = -1;
  if (area->unknown_30c.nav_node_count != 0) {
    for (i = 0; *(unsigned int *)&area->unknown_30c.nav_node_count > i; i++) {
      node_id = &AT(int *, area, 784)[i];
      node = (Node *)((int)graph + *node_id * 16);
      node_x = (int *)&node->one_child;
      entity_object = entity;
      GET_POSITION(entity_object, (Vec3 *)&scratch);
      dx = *node_x - scratch.x_high;
      node_y = node->symbol;
      entity_y = scratch.entity_y;
      scratch.dz = node->z - scratch.unknown_8;
      scratch.unknown_10 = node_y - entity_y;
      x_squared = ((long long)dx >> 1) * ((long long)dx >> 1);
      x_low = x_squared >> 14;
      scratch.x_high = (int)(x_squared >> 32) >> 14;
      y_squared = ((long long)scratch.unknown_10 >> 1) * ((long long)scratch.unknown_10 >> 1);
      y_low = y_squared >> 14;
      x_high = scratch.x_high;
      scratch.entity_y = (int)y_low + (int)x_low;
      scratch.unknown_8 =
          x_high + ((int)(y_squared >> 32) >> 14) + ((unsigned int)((int)y_low + (int)x_low) < (unsigned int)y_low);
      dz = scratch.dz;
      scratch.x_high = dz >> 31 >> 1;
      distance_squared =
          (((long long)scratch.x_high << 32 | (unsigned int)((long long)dz >> 1)) * ((long long)dz >> 1) >> 14) +
          AT(long long, &scratch, 4);
      if (distance_squared < best_distance) {
        visible_id = &AT(int *, area, 784)[i];
        if (entity->CanSeePoint((Vec3 *)((int)graph + *visible_id * 16 + 4)) != 0) {
          node_ids = AT(int *, area, 784);
          slot = &node_ids[i];
          found_id = *slot;
          scratch.found_id = found_id;
          best_distance = distance_squared;
        }
      }
    }
    return scratch.found_id;
  }
  return -1;
}

// Finds the cheapest route between two path points (A star search).
int Pathfinder::FindPath(int start, int goal) {
  int fill_value;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int zero;
    int queue;
    int open_list[5];
    int queue_values[6];
  } together;
  auto &zero = together.zero;
  auto &queue = together.queue;
  auto &open_list = together.open_list;
  auto &queue_values = together.queue_values;
#else
  int queue_values[6];
  int open_list[5];
  int queue;
  int zero;
#endif
  int node_count;
  int pop_unused;
  int neighbour;
  AnyData *old_cost;
  int node;
  NodeLink *node_link;
  ParentEntry *came_from;
  int i;
  Edge2 *edge;
  AnyData *edge_link;
  int heuristic;
  int edge_cost;
  int edge_type;
  AnyData *costs;
  CostSlot *cost_entry;
  AnyData *base_cost;
  AnyData *new_cost;
  NodeLink *neighbour_link;
  int *total_slot;
  CostSlot *cost_slot;
  CostSlot *old_cost_entry;
  ParentEntry *neighbour_came_from;
  int *totals;
  int *total_slot2;
  AnyData *costs2;
  CostSlot *cost_slot2;
  PositionEntry *position_entry;
  NodeLink *link_slot;
  int found;

  if (start == -1 || goal == -1) {
    return 0;
  }
  start_node = start;
  goal_node = goal;
  fill_value = 0;
  this->came_from.Fill(*(int *)graph, &fill_value);
  node_links.Fill(*(int *)graph, &fill_value);
  node_count = *(int *)graph;
  queue = (int)this + 24;
  IntList_Create((IntList *)open_list);
  IntList_Create((IntList *)queue_values);
  queue_values[5] = 0;
  fill_value = node_count;
  zero = 0;
  ((IntList *)open_list)->Fill(node_count + 1, (Value *)&zero);
  ((IntList *)queue_values)->Fill(node_count + 1, (Value *)&zero);
  PriorityQueue_Push((PriorityQueue *)&queue, start_node);
  while (queue_values[5] != 0) {
    node = PriorityQueue_Pop((PriorityQueue *)&queue, pop_unused, (AnyData *)neighbour, old_cost);
    node_link = (NodeLink *)&node_links.items[node];
    came_from = (ParentEntry *)&this->came_from.items[node];
    came_from->parent = (int *)node_link->angle_x;
    if (goal_node != node) {
      for (i = 0; (pop_unused = *(int *)((int)graph + node * 4 + 0x9d084)) > i; i++) {
        edge = (Edge2 *)((int)graph + 25 * node * 128 + i * 16);
        edge_link = (AnyData *)((int)edge + 3204);
        heuristic = ((Vec3 *)((int)graph + goal_node * 16 + 4))
                        ->GetLength((Node **)((int)graph + node * 16 + 4), (AnyData *)goal_node);
        edge_cost = edge->edge_cost;
        edge_type = edge->edge_type;
        costs = AT(AnyData *, this, 8);
        cost_entry = (CostSlot *)((int)costs + node * 4);
        base_cost = cost_entry->angle_x;
        if (edge_type == 10 || (edge_type == 11 || edge_type == 12)) {
          edge_cost = 0x20000000;
        }
        new_cost = (AnyData *)((int)base_cost + edge_cost);
        neighbour = edge->neighbour;
        neighbour_link = (NodeLink *)&node_links.items[neighbour];
        if (neighbour_link->angle_x == NULL) {
          total_slot = &AT(int *, this, 28)[neighbour];
          *total_slot = (int)new_cost + heuristic;
          cost_slot = (CostSlot *)((int)AT(AnyData *, this, 8) + edge->neighbour * 4);
          cost_slot->angle_x = new_cost;
          PriorityQueue_Push((PriorityQueue *)&queue, edge->neighbour);
          link_slot = (NodeLink *)&node_links.items[edge->neighbour];
          link_slot->angle_x = edge_link;
        } else {
          old_cost_entry = (CostSlot *)((int)costs + neighbour * 4);
          old_cost = old_cost_entry->angle_x;
          if ((int)old_cost > (int)new_cost) {
            neighbour_came_from = (ParentEntry *)&this->came_from.items[neighbour];
            old_cost = (AnyData *)neighbour_came_from->parent;
            if (old_cost == NULL) {
              totals = AT(int *, this, 28);
              total_slot2 = &totals[neighbour];
              *total_slot2 = (int)new_cost + heuristic;
              costs2 = AT(AnyData *, this, 8);
              cost_slot2 = (CostSlot *)((int)costs2 + edge->neighbour * 4);
              cost_slot2->angle_x = new_cost;
              position_entry = (PositionEntry *)(queue_values[1] + edge->neighbour * 4);
              PriorityQueue_SiftUp((PriorityQueue *)&queue, (int)position_entry->angle_x, costs2, totals);
              link_slot = (NodeLink *)&node_links.items[edge->neighbour];
              link_slot->angle_x = edge_link;
            }
          }
        }
      }
      continue;
    }
    found = 1;
    ((IntList *)queue_values)->Destroy(0);
    ((IntList *)open_list)->Destroy(0);
    return found;
  }
  found = 0;
  ((IntList *)queue_values)->Destroy(0);
  ((IntList *)open_list)->Destroy(0);
  return found;
}

// Finds a path point visible from a given spot, by briefly moving the entity there.
int Pathfinder_FindVisibleNodeAt(Nodes **nodes, int *entity, Area *area, Vec3 *point) {
  Vec3 position;
  Vec3 old_position;
  unsigned int i;
  Group *entry;
  Group *found_entry;
  unsigned int index;
  int *node_slot;
  int is_visible;
  int *found_slot;
  int node_id;
  int *mover;

  position.x = point->x;
  position.y = point->y;
  position.z = point->z;
  if (((TriggerZone *)area->bounds)->ContainsPoint(&position) == 0) {
    i = 0;
    area = NULL;
    for (; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > i; i++) {
      entry = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i];
      if (((TriggerZone *)entry->area->bounds)->ContainsPoint(&position) != 0) {
        found_entry = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i];
        area = found_entry->area;
      }
    }
    if (area == NULL) {
      return -1;
    }
  }
  index = 0;
  for (;;) {
    node_id = -1;
    if (AT(unsigned int, area, 788) <= index) {
      break;
    }
    mover = entity;
    GET_POSITION(mover, &old_position);
    ((Entity *)entity)->SetPosition(&position);
    node_slot = (int *)(AT(int, area, 784) + index * 4);
    is_visible = ((AnimatedEntity *)entity)->CanSeePoint(&(*nodes)[*node_slot].offset);
    ((Entity *)entity)->SetPosition(&old_position);
    if (is_visible == 0) {
      index++;
      continue;
    }
    found_slot = (int *)(AT(int, area, 784) + index * 4);
    node_id = *found_slot;
    break;
  }
  return node_id;
}

void Pathfinder::RebuildNodePath() {
  int zero;
  int node;
  ParentEntry *parent_entry;
  int *parent;
  int count;

  AT(PointerList, &node_path, 4).items = 0;
  node_path.Reserve(*(int *)graph);
  zero = 0;
  node_path.Fill(*(int *)graph, (Value *)&zero);
  node = goal_node;
  if (node >= 0) {
    node_path.Insert((AnyData *)node, 0);
    count = 0;
    do {
      if (start_node == node) {
        break;
      }
      parent_entry = (ParentEntry *)&came_from.items[node];
      parent = parent_entry->parent;
      if (parent == NULL) {
        break;
      }
      node = *parent;
      node_path.Insert((AnyData *)node, 0);
      count++;
    } while (*(int *)graph - 2 > count);
  }
}

Pathfinder::~Pathfinder() {
  unknown_4.nav_node_count = 0;
  unknown_18.nav_node_count = 0;
  came_from.count = 0;
  node_links.count = 0;
  AT(PointerList, &node_path, 4).items = 0;
  node_path.Destroy(0);
  ((List7 *)&node_links)->Destroy4(0);
  ((List7 *)&came_from)->Destroy4(0);
  ((IntList *)((int)this + 24))->Destroy(0);
  ((IntList *)((int)this + 4))->Destroy(0);
}

int GuideArrow_Render(GuideArrow *arrow, int unused) {
  short route;
  Entity *target;
  Model *model;
  int scale;
  Model *scaled_model;
  App *app;
  Model *placed_model;

  if (arrow->visible != 0) {
    route = arrow->route;
    target = (Entity *)*(int *)((int)arrow + route * 28 + 152);
    if (target != NULL) {
      model = arrow->model;
      if (model != NULL) {
        scale = arrow->scale;
        placed_model = model;
        placed_model->SetScale(0, 0x60000, -851968);
        arrow->model->SetRotation(arrow->heading, arrow->tilt_height - 0x5a0000, 0);
        scaled_model = arrow->model;
        scaled_model->scale_x = scale;
        scaled_model->scale_y = scale;
        scaled_model->scale_z = scale;
        app = GetApp();
        app->game->renderer->DrawModel(arrow->model, 1);
      }
    }
  }
  return 0;
}

// Picks which guide route the arrow should point along, and remembers it for saving.
int GuideArrow_SelectRoute(GuideArrow *arrow, int route_id) {
  int index;
  Route *route;
  short entry_id;
  Entity *target;
  int target_active;
  App *app;
  Entity *other_target;
  int other_active;
  SaveGame *save;

  index = 0;
  do {
    route = (Route *)((int)arrow + index * 28);
    entry_id = AT(short, route, 158);
    if (entry_id == route_id) {
      target = route->target;
      if (target != NULL) {
        target_active = target->is_solid;
        if (target_active != 0) {
          arrow->route = index;
          GetApp()->game->save->route_id = *(signed char *)((int)arrow + index * 28 + 158);
          app = GetApp();
          save = app->game->save;
          save->route_index = arrow->route;
          return (int)save + 3584;
        }
      }
    } else if (entry_id % 100 == route_id) {
      other_target = route->target;
      if (other_target != NULL) {
        other_active = other_target->is_solid;
        if (other_active != 0) {
          arrow->route = index;
          GetApp()->game->save->route_id = *(signed char *)((int)arrow + index * 28 + 158);
          app = GetApp();
          save = app->game->save;
          save->route_index = arrow->route;
          return (int)save + 3584;
        }
      }
    }
    index++;
  } while (index < 15);
  arrow->scale = 0;
  return 0;
}

// Points the guide arrow at the next spot along the route from where the player stands.
int GuideArrow_Update(GuideArrow *arrow, Vec3 *position) {
  Vec3 player_position;
  Vec3 offset;
  Vec3 delta;
  Vec3 player_now;
  Vec3 to_point;
  Vec3 facing;
  Entity *target;
  int target_active;
  Vec3 *player_vector;
  int index;
  int nearest;
  unsigned short route;
  unsigned short current_route;
  unsigned short current_point;
  unsigned short stop_point;
  Vec3 *point;
  Vec3 *current_vector;
  int tilt;
  Vec3 *player_facing;
  int facing_z;
  int direction_x;
  int turn_sign;
  int height;
  long long distance;
  long long nearest_distance;

  arrow->visible = 1;
  if (arrow->route < 0 || arrow->route >= 15) {
    arrow->visible = 0;
    return 0;
  }
  target = (Entity *)*(int *)((int)arrow + arrow->route * 28 + 152);
  if (target == NULL) {
    arrow->visible = 0;
    return 0;
  }
  target_active = target->is_solid;
  if (target_active == 0) {
    arrow->visible = 0;
    return 0;
  }
  GuideArrow_UpdateScale(arrow);
  nearest_distance = *&far_distance;
  nearest = -1;
  index = 0;
  player_vector = GetApp()->game->level->player->position;
  player_position.x = player_vector->x;
  player_position.y = player_vector->y;
  player_position.z = player_vector->z;
  for (; *(short *)((int)arrow + arrow->route * 28 + 156) > index; index++) {
    delta.Subtract((Vec3 *)(*(int *)((int)arrow + arrow->route * 28 + 136) + index * 12), &player_position);
    offset.Copy2(&delta);
    offset.x >>= 16;
    offset.y >>= 16;
    offset.z >>= 16;
    height = offset.y;
    if (height < 0) {
      height = -height;
    }
    if (height < 25) {
      distance = (long long)(offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x));
      if (distance < nearest_distance && nearest < index) {
        nearest = index;
        nearest_distance = distance;
      }
    }
  }
  if (*(int *)((int)arrow + arrow->route * 28 + 152) == 0) {
    return 1;
  }
  if (nearest != -1) {
    arrow->point = nearest + 1;
  }
  if (GetApp()->game->level_number == 4) {
    if (GetApp()->game->level_number == 4) {
      route = arrow->route;
      if (route != 2) {
        goto aim;
      }
    } else {
      goto aim;
    }
  }
  if (*(unsigned short *)&arrow->point == *(unsigned short *)((int)arrow + arrow->route * 28 + 156)) {
    arrow->visible = 0;
    return 0;
  }
aim:;
  GetApp();
  if (GetApp()->game->level_number == 4) {
    current_route = arrow->route;
    if (current_route == 3) {
      current_point = arrow->point;
      stop_point = arrow->stop_point;
      if (current_point == stop_point) {
        arrow->visible = 0;
        return 0;
      }
    }
  }
  arrow->point %= *(short *)((int)arrow + arrow->route * 28 + 156);
  point = (Vec3 *)(*(int *)((int)arrow + arrow->route * 28 + 136) + arrow->point * 12);
  delta.x = point->x;
  delta.y = point->y;
  delta.z = point->z;
  current_vector = GetApp()->game->level->player->position;
  player_now.x = current_vector->x;
  player_now.y = current_vector->y;
  player_now.z = current_vector->z;
  to_point.Subtract(&delta, &player_now);
  if (delta.y - player_now.y > 0x190000) {
    tilt = 0xc0000;
    arrow->tilt_height = tilt;
  } else if (player_now.y - delta.y <= 0x190000) {
    arrow->tilt_height = 0;
  } else {
    tilt = -786432;
    arrow->tilt_height = tilt;
  }
  to_point.y = 0;
  to_point.Normalize();
  to_point.Normalize();
  player_facing = GetApp()->game->level->player->facing;
  facing.x = player_facing->x;
  facing.y = player_facing->y;
  facing_z = player_facing->z;
  direction_x = to_point.x;
  facing.z = facing_z;
  if (((facing_z >> 6) * (direction_x >> 6) >> 10) * 64 - ((facing.x >> 6) * (to_point.z >> 6) >> 10) * 64 >= 0) {
    turn_sign = 1;
  } else {
    turn_sign = -1;
  }
  facing.y = 0;
  arrow->heading = (int)ArcCos((int)facing.Dot(&to_point)) * turn_sign;
  return 1;
}

void GuideArrow_UpdateScale(GuideArrow *arrow) {
  int showing;
  int scale;
  int shrunk_scale;

  showing = 1 - GetApp()->game->level->hud->is_hint_shown;
  arrow->showing = showing;
  if (showing != 0 && GetApp()->game->level->player->is_controls_locked == 0) {
    scale = arrow->scale;
    if (scale < 0x10000) {
      if (scale >= 0) {
        arrow->scale = scale + 16384;
        if (scale + 16384 > 0x10000) {
          arrow->scale = 0x10000;
        }
      } else {
        arrow->scale = 0;
        arrow->showing = 0;
      }
    } else {
      if (scale == 0x10000) {
        return;
      }
      arrow->scale = 0;
      arrow->showing = 0;
    }
  } else {
    if (arrow->hiding == 0 && GetApp()->game->level->player->is_controls_locked == 0) {
      return;
    }
    if (arrow->scale > 0) {
      shrunk_scale = arrow->scale - 16384;
      arrow->scale = shrunk_scale;
      if (shrunk_scale != 0) {
        return;
      }
    stop_hiding:;
      arrow->hiding = 0;
    } else {
      if (arrow->scale < 0) {
        arrow->scale = 0;
      }
      goto stop_hiding;
    }
  }
}

void GuideArrow_Destroy(GuideArrow *arrow, int free_memory) {
  Quad *result;

  if (arrow->model != NULL) {
    delete arrow->model;
    arrow->model = NULL;
  }
  arrow->route_count = 0;
  result = (Quad *)Array_Destruct((int)&(*(BoundingBox *)arrow->coder).range_step, (int)arrow + 104, -28,
                                  (int)PointerList_Destroy);
  if (free_memory != 0) {
    operator delete((void *)(int)arrow);
    return;
  }
  return;
}

void Steinman::AddPoint(Vec3 *point) {
  Vec3 copy;
  int y;
  int z;
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  y = point->y;
  z = point->z;
  copy.x = point->x;
  copy.y = y;
  copy.z = z;
  needed = point_count + 1;
  if (*(unsigned int *)&path < needed) {
    new_capacity = path + point_growth;
    path = new_capacity;
    if (new_capacity < needed) {
      path = needed;
    }
    spawn_point = (Vec3 *)REALLOC(spawn_point, 12 * path);
  }
  index = point_count;
  point_count = index + 1;
  spawn_point[index].Copy2(&copy);
  unknown_1b4 = AT(short, this, 464);
}

void Path_CheckSegments(Path *path) {
  unsigned int index;
  int next;
  Vec3 *points;

  index = 0;
  while ((unsigned int)(path->unknown_5c - 1) > index) {
    next = index + 1;
    points = path->points;
    GetApp()->game->level->collision->DrawDebugLine(&points[index], &points[next], 0);
    index = (short)next;
  }
}

void Path_DrawDebug(Path *path) {
  Vec3 start;
  Vec3 end;
  int i;
  int *node_index;
  int *next_index;
  int next_value;
  int *start_index;
  int *start_point;
  int *end_index;
  int *end_point;

  for (i = 0; path->unknown_64 - 1 > i; i++) {
    node_index = &path->unknown_60[i];
    if (*node_index < *(int *)path->unknown_0) {
      next_index = &path->unknown_60[i + 1];
      next_value = *next_index;
      if (next_value < *(int *)path->unknown_0 && *node_index >= 0 && next_value >= 0) {
        start_index = &path->unknown_60[i];
        start_point = &path->unknown_0[*start_index].unknown_4;
        start.x = *start_point;
        start.y = start_point[1];
        start.z = start_point[2];
        end_index = &path->unknown_60[i + 1];
        end_point = &path->unknown_0[*end_index].unknown_4;
        end.x = *end_point;
        end.y = end_point[1];
        end.z = end_point[2];
        GetApp()->game->level->collision->DrawDebugLine(&start, &end, 1);
      }
    }
  }
}

int Path_GetLength(Path3 *path) {
  if (path->unknown_94 <= 0) {
    ((Entity *)path)->UpdatePatrolLength();
  }
  return path->unknown_94;
}

int Path_StripDirectory(char *path) {
  int position;

  position = STRLEN(path);
  do {
    position--;
  } while (position > 0 && path[position] != 92);
  return STRCPY(path, &path[position + 1]);
}

int PriorityQueue_Pop(PriorityQueue *queue, int unused, AnyData *unused2, AnyData *unused3) {
  int last;
  int position;
  int child;
  int *child_slot;
  int *child_cost;
  int right;
  int *right_slot;
  int *right_cost;
  int *parent_slot;
  int *smallest_slot;
  int *parent_cost;
  int *smallest_cost;
  int size;
  int *top;

  PriorityQueue_Swap(queue, 1, queue->count, unused3);
  last = queue->count - 1;
  position = 1;
  while (last >= position * 2) {
    child = position * 2;
    if (child < last) {
      child_slot = &queue->items[child];
      child_cost = &queue->costs->unknown_4[*child_slot];
      right = child + 1;
      right_slot = &queue->items[right];
      right_cost = &queue->costs->unknown_4[*right_slot];
      if (*child_cost > *right_cost) {
        child = right;
      }
    }
    parent_slot = &queue->items[position];
    smallest_slot = &queue->items[child];
    parent_cost = &queue->costs->unknown_4[*parent_slot];
    smallest_cost = &queue->costs->unknown_4[*smallest_slot];
    if (*parent_cost <= *smallest_cost) {
      break;
    }
    PriorityQueue_Swap(queue, child, position, (AnyData *)*smallest_slot);
    position = child;
  }
  size = queue->count;
  queue->count = size - 1;
  top = &queue->items[size];
  return *top;
}

void PriorityQueue_Push(PriorityQueue *queue, int item) {
  int count;
  int *items;
  int *slot;
  int *position_slot;
  int position;

  count = queue->count + 1;
  queue->count = count;
  items = queue->items;
  slot = &items[count];
  *slot = item;
  position_slot = &queue->positions[item];
  position = queue->count;
  *position_slot = position;
  PriorityQueue_SiftUp(queue, queue->count, (AnyData *)position, items);
}

void PriorityQueue_SiftUp(PriorityQueue *queue, int position, AnyData *unused, int *unused2) {
  int parent;
  int *parent_slot;
  int *child_slot;
  int *parent_cost;
  int *child_cost;

  while (position > 1) {
    parent = (int)(position + ((unsigned int)position >> 31)) >> 1;
    parent_slot = &queue->items[parent];
    child_slot = &queue->items[position];
    parent_cost = &queue->costs->unknown_4[*parent_slot];
    child_cost = &queue->costs->unknown_4[*child_slot];
    if (*parent_cost <= *child_cost) {
      break;
    }
    PriorityQueue_Swap(queue, parent, position, (AnyData *)*child_slot);
    position = parent;
  }
}

NavGraph::NavGraph() {
  char file_name[500];
  BoundingBox *data;

  data = (BoundingBox *)operator new(0x9d3a4);
  if (data != NULL) {
    Array_Construct((int)&data->range, (int)data + 3204, 16, (int)NavLink_Create);
    Array_Construct((int)data + 3204, (int)(int *)((int)data + 643204), 16, (int)NavNode_Create);
  }
  coder = data;
  SPRINTF(file_name, "navgraph_%d.lvl", GetApp()->game->level_number);
  Load(file_name);
}

// Reads the waypoints enemies walk along and which of them lie in each room.
int NavGraph::Load(char *file_name) {
  int text_file[68];
  int node_count;
  int index;
  int source_count;
  int i;
  unsigned int j;
  int sector_node_count;
  int k;
  SectorSlot *sector_slot;
  SectorSlot *same_sector_slot;
  Sector *sector;
  int node_index;
  unsigned int new_count;
  unsigned int new_capacity;
  int slot;
  int link_count;
  int link_base;
  int link_index;
  BoundingBox *link_data;
  int result;

  TextFile_Create((TextFile *)text_file);
  if (((TextFile *)text_file)->Open(file_name) != NULL) {
    ((TextFile *)text_file)->NextLine();
    node_count = (int)((TextFile *)text_file)->ReadInt();
    coder->low = NULL;
    index = 0;
    while (index < node_count) {
      *(int *)((int)coder + (int)coder->low * 16 + 4) = (int)((TextFile *)text_file)->ReadInt();
      *(int *)((int)coder + (int)coder->low * 16 + 8) = (int)((TextFile *)text_file)->ReadInt();
      index++;
      *(int *)((int)coder + (int)coder->low * 16 + 12) = (int)((TextFile *)text_file)->ReadInt();
      *(int *)((int)coder + (int)coder->low * 16 + 16) = 0;
      *(int *)&coder->low = (int)coder->low + 1;
    }
    source_count = (int)((TextFile *)text_file)->ReadInt();
    for (i = 0; i < source_count; i++) {
      link_count = (int)((TextFile *)text_file)->ReadInt();
      *(int *)((int)coder + i * 4 + 0x9d084) = 0;
      link_base = 25 * i;
      link_index = 0;
      while (link_index < link_count) {
        *(int *)((int)coder + link_base * 128 + *(int *)((int)coder + i * 4 + 0x9d084) * 16 + 3204) =
            (int)((TextFile *)text_file)->ReadInt();
        *(int *)((int)coder + link_base * 128 + *(int *)((int)coder + i * 4 + 0x9d084) * 16 + 3208) =
            (int)((TextFile *)text_file)->ReadInt();
        link_index++;
        *(int *)((int)coder + link_base * 128 + *(int *)((int)coder + i * 4 + 0x9d084) * 16 + 3212) =
            (int)((TextFile *)text_file)->ReadInt();
        *(int *)((int)coder + link_base * 128 + *(int *)((int)coder + i * 4 + 0x9d084) * 16 + 3216) = 1;
        link_data = (BoundingBox *)((int)coder + i * 4);
        AT(int, link_data, 643204)++;
      }
    }
    ((TextFile *)text_file)->ReadInt();
    for (j = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > j; j++) {
      sector_node_count = (int)((TextFile *)text_file)->ReadInt();
      for (k = 0; k < sector_node_count; k++) {
        sector_slot = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[j];
        if (sector_slot->sector != NULL) {
          same_sector_slot = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[j];
          sector = same_sector_slot->sector;
          node_index = (int)((TextFile *)text_file)->ReadInt();
          new_count = sector->unknown_30c.nav_node_count + 1;
          if (*(unsigned int *)&sector->unknown_30c.nav_node_capacity < new_count) {
            new_capacity = sector->unknown_30c.nav_node_capacity + sector->unknown_30c.nav_node_growth;
            sector->unknown_30c.nav_node_capacity = new_capacity;
            if (new_capacity < new_count) {
              sector->unknown_30c.nav_node_capacity = new_count;
            }
            AT(int *, sector, 784) = (int *)REALLOC(AT(int *, sector, 784), sector->unknown_30c.nav_node_capacity * 4);
          }
          slot = sector->unknown_30c.nav_node_count;
          sector->unknown_30c.nav_node_count = slot + 1;
          AT(int *, sector, 784)[slot] = node_index;
        }
      }
    }
  }
  result = 0;
  ((TextFile *)text_file)->Destroy(0);
  return result;
}

void TextFile::Reset() {
  line_length = 0;
  read_position = 0;
}
