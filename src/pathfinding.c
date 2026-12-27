// Finds the way through a level, for enemies and for the guide arrow.

#include "bioshock.h"

Pathfinder *Pathfinder_Create(Pathfinder *pathfinder, BoundingBox *graph) {
  int zero;

  if (pathfinder == NULL) {
    pathfinder = (Pathfinder *)operator_new(112);
  }
  if (pathfinder != NULL) {
    IntList_Create((List *)((int)pathfinder + 4));
    IntList_Create((List *)((int)pathfinder + 24));
    PointerList_Create3((List22 *)&pathfinder->came_from);
    PointerList_Create3((List22 *)&pathfinder->node_links);
    IntList_Create(&pathfinder->node_path);
    pathfinder->graph = (Block176 *)graph;
    pathfinder->unknown_c = 0;
    IntList_Reserve((List *)((int)pathfinder + 4), graph->low);
    zero = 0;
    IntList_Fill((List *)((int)pathfinder + 4), *(int *)&*pathfinder->graph, (Value *)&zero);
    pathfinder->unknown_20 = 0;
    IntList_Reserve((List *)((int)pathfinder + 24), *(int *)&*pathfinder->graph);
    IntList_Fill((List *)((int)pathfinder + 24), *(int *)&*pathfinder->graph, (Value *)&zero);
    pathfinder->came_from.count = 0;
    PointerList_Reserve(&pathfinder->came_from, *(int *)&*pathfinder->graph);
    PointerList_Fill(&pathfinder->came_from, *(int *)&*pathfinder->graph, &zero);
    pathfinder->node_links.count = 0;
    PointerList_Reserve(&pathfinder->node_links, *(int *)&*pathfinder->graph);
    PointerList_Fill(&pathfinder->node_links, *(int *)&*pathfinder->graph, &zero);
    pathfinder->start_node = -1;
    pathfinder->goal_node = -1;
  }
  return pathfinder;
}

void Pathfinder_BuildNodePath(Pathfinder *pathfinder, List *path) {
  int zero;
  int node;
  ParentEntry *parent_entry;
  int *parent;
  int count;

  path->items.items = 0;
  IntList_Reserve(path, *(int *)&*pathfinder->graph);
  zero = 0;
  IntList_Fill(path, *(int *)&*pathfinder->graph, (Value *)&zero);
  node = pathfinder->goal_node;
  if (node >= 0) {
    IntList_Insert(path, (AnyData *)node, 0);
    count = 0;
    do {
      if (pathfinder->start_node == node) {
        break;
      }
      parent_entry = (ParentEntry *)&pathfinder->came_from.items[node];
      parent = parent_entry->parent;
      if (parent == NULL) {
        break;
      }
      node = *parent;
      IntList_Insert(path, (AnyData *)node, 0);
      count++;
    } while (*(int *)&*pathfinder->graph - 2 > count);
  }
}

void Pathfinder_BuildWaypoints(Pathfinder *pathfinder, Waypoints *waypoints) {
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

  pathfinder->node_path.items.items = 0;
  IntList_Reserve(&pathfinder->node_path, *(int *)&*pathfinder->graph);
  zero = 0;
  IntList_Fill(&pathfinder->node_path, *(int *)&*pathfinder->graph, (Value *)&zero);
  node = pathfinder->goal_node;
  if (node >= 0) {
    IntList_Insert(&pathfinder->node_path, (AnyData *)node, 0);
    count = 0;
    do {
      if (pathfinder->start_node == node) {
        break;
      }
      parent_entry = (ParentEntry *)&pathfinder->came_from.items[node];
      parent = (AnyData *)parent_entry->parent;
      if (parent == NULL) {
        break;
      }
      node = *(int *)&*parent;
      IntList_Insert(&pathfinder->node_path, (AnyData *)node, 0);
      count++;
    } while (*(int *)&*pathfinder->graph - 2 > count);
    waypoints->slot = 0;
    index = 0;
    while (*(unsigned int *)&pathfinder->node_path.items.items > index) {
      node_id = (int *)(pathfinder->node_path.items.methods + index * 4);
      graph_node = (Node *)((int)pathfinder->graph + *node_id * 16);
      x = (int)graph_node->one_child;
      y = graph_node->symbol;
      z = graph_node->z;
      needed = waypoints->slot + 1;
      if (*(unsigned int *)&waypoints->new_capacity < needed) {
        new_capacity = waypoints->new_capacity + waypoints->unknown_10;
        waypoints->new_capacity = new_capacity;
        if (new_capacity < needed) {
          waypoints->new_capacity = needed;
        }
        waypoints->offset = REALLOC(waypoints->offset, 12 * waypoints->new_capacity);
      }
      slot = waypoints->slot;
      index++;
      waypoints->slot = slot + 1;
      waypoint = &waypoints->offset[slot];
      waypoint->x = x;
      waypoint->y = y;
      waypoint->z = z;
    }
  }
}

// Picks the closest path point of an area that can be seen from here.
int Pathfinder_FindNearestNodeInArea(Pathfinder *pathfinder, int *entity, Sector *area) {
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
  int *entity_object;

  best_distance = *(const long long *)&table_25;
  scratch.found_id = -1;
  if (area->nav_node_count != 0) {
    for (i = 0; *(unsigned int *)&area->nav_node_count > i; i++) {
      node_id = &area->nav_nodes[i];
      node = (Node *)((int)pathfinder->graph + *node_id * 16);
      node_x = (int *)&node->one_child;
      entity_object = entity;
      VCALL(entity_object, ENTITY_GET_POSITION)(&scratch, entity_object);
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
        visible_id = &area->nav_nodes[i];
        if (Entity_CanSeePoint(entity, (Vec3 *)((int)pathfinder->graph + *visible_id * 16 + 4)) != 0) {
          node_ids = area->nav_nodes;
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
int Pathfinder_FindPath(Pathfinder *pathfinder, int start, int goal) {
  int fill_value;
  int queue_values[6];
  int open_list[5];
  int queue;
  int zero;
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
  pathfinder->start_node = start;
  pathfinder->goal_node = goal;
  fill_value = 0;
  PointerList_Fill(&pathfinder->came_from, *(int *)&*pathfinder->graph, &fill_value);
  PointerList_Fill(&pathfinder->node_links, *(int *)&*pathfinder->graph, &fill_value);
  node_count = *(int *)&*pathfinder->graph;
  queue = (int)pathfinder + 24;
  IntList_Create((List *)open_list);
  IntList_Create((List *)queue_values);
  queue_values[5] = 0;
  fill_value = node_count;
  zero = 0;
  IntList_Fill((List *)open_list, node_count + 1, (Value *)&zero);
  IntList_Fill((List *)queue_values, node_count + 1, (Value *)&zero);
  PriorityQueue_Push((PriorityQueue *)&queue, pathfinder->start_node);
  while (queue_values[5] != 0) {
    node = PriorityQueue_Pop((PriorityQueue *)&queue, pop_unused, (AnyData *)neighbour, old_cost);
    node_link = (NodeLink *)&pathfinder->node_links.items[node];
    came_from = (ParentEntry *)&pathfinder->came_from.items[node];
    came_from->parent = (int *)node_link->angle_x;
    if (pathfinder->goal_node != node) {
      for (i = 0; (pop_unused = *(int *)((int)pathfinder->graph + node * 4 + 0x9d084)) > i; i++) {
        edge = (Edge2 *)((int)pathfinder->graph + 25 * node * 128 + i * 16);
        edge_link = (AnyData *)((int)edge + 3204);
        heuristic =
            Vector_GetLength((Vec3 *)((int)pathfinder->graph + pathfinder->goal_node * 16 + 4),
                             (Node **)((int)pathfinder->graph + node * 16 + 4), (AnyData *)pathfinder->goal_node);
        edge_cost = edge->edge_cost;
        edge_type = edge->edge_type;
        costs = pathfinder->angle_x;
        cost_entry = (CostSlot *)((int)costs + node * 4);
        base_cost = cost_entry->angle_x;
        if (edge_type == 10 || (edge_type == 11 || edge_type == 12)) {
          edge_cost = 0x20000000;
        }
        new_cost = (AnyData *)((int)base_cost + edge_cost);
        neighbour = edge->neighbour;
        neighbour_link = (NodeLink *)&pathfinder->node_links.items[neighbour];
        if (neighbour_link->angle_x == NULL) {
          total_slot = &pathfinder->total_costs[neighbour];
          *total_slot = (int)new_cost + heuristic;
          cost_slot = (CostSlot *)((int)pathfinder->angle_x + edge->neighbour * 4);
          cost_slot->angle_x = new_cost;
          PriorityQueue_Push((PriorityQueue *)&queue, edge->neighbour);
          link_slot = (NodeLink *)&pathfinder->node_links.items[edge->neighbour];
          link_slot->angle_x = edge_link;
        } else {
          old_cost_entry = (CostSlot *)((int)costs + neighbour * 4);
          old_cost = old_cost_entry->angle_x;
          if ((int)old_cost > (int)new_cost) {
            neighbour_came_from = (ParentEntry *)&pathfinder->came_from.items[neighbour];
            old_cost = (AnyData *)neighbour_came_from->parent;
            if (old_cost == NULL) {
              totals = pathfinder->total_costs;
              total_slot2 = &totals[neighbour];
              *total_slot2 = (int)new_cost + heuristic;
              costs2 = pathfinder->angle_x;
              cost_slot2 = (CostSlot *)((int)costs2 + edge->neighbour * 4);
              cost_slot2->angle_x = new_cost;
              position_entry = (PositionEntry *)(queue_values[1] + edge->neighbour * 4);
              PriorityQueue_SiftUp((PriorityQueue *)&queue, (int)position_entry->angle_x, costs2, totals);
              link_slot = (NodeLink *)&pathfinder->node_links.items[edge->neighbour];
              link_slot->angle_x = edge_link;
            }
          }
        }
      }
      continue;
    }
    found = 1;
    IntList_Destroy((List *)queue_values, 0);
    IntList_Destroy((List *)open_list, 0);
    return found;
  }
  found = 0;
  IntList_Destroy((List *)queue_values, 0);
  IntList_Destroy((List *)open_list, 0);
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
  if (Bounds_ContainsPoint(&area->bounds, &position) == 0) {
    i = 0;
    area = NULL;
    for (; *(unsigned int *)&GetApp()->game->water_sectors.count > i; i++) {
      entry = (Group *)&GetApp()->game->water_sectors.items[i];
      if (Bounds_ContainsPoint(&entry->area->bounds, &position) != 0) {
        found_entry = (Group *)&GetApp()->game->water_sectors.items[i];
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
    VCALL(mover, 28)(&old_position, mover);
    Entity_SetPosition((EntityPosition *)entity, &position);
    node_slot = (int *)(AT(int, area, 784) + index * 4);
    is_visible = Entity_CanSeePoint(entity, &(*nodes)[*node_slot].offset);
    Entity_SetPosition((EntityPosition *)entity, &old_position);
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

void Pathfinder_RebuildNodePath(Pathfinder *pathfinder) {
  int zero;
  int node;
  ParentEntry *parent_entry;
  int *parent;
  int count;

  pathfinder->node_path.items.items = 0;
  IntList_Reserve(&pathfinder->node_path, *(int *)&*pathfinder->graph);
  zero = 0;
  IntList_Fill(&pathfinder->node_path, *(int *)&*pathfinder->graph, (Value *)&zero);
  node = pathfinder->goal_node;
  if (node >= 0) {
    IntList_Insert(&pathfinder->node_path, (AnyData *)node, 0);
    count = 0;
    do {
      if (pathfinder->start_node == node) {
        break;
      }
      parent_entry = (ParentEntry *)&pathfinder->came_from.items[node];
      parent = parent_entry->parent;
      if (parent == NULL) {
        break;
      }
      node = *parent;
      IntList_Insert(&pathfinder->node_path, (AnyData *)node, 0);
      count++;
    } while (*(int *)&*pathfinder->graph - 2 > count);
  }
}

Items4 *Pathfinder_Destroy(Pathfinder *pathfinder, int free_memory) {
  Items4 *result;

  pathfinder->unknown_c = 0;
  pathfinder->unknown_20 = 0;
  pathfinder->came_from.count = 0;
  pathfinder->node_links.count = 0;
  pathfinder->node_path.items.items = 0;
  IntList_Destroy(&pathfinder->node_path, 0);
  PointerList_Destroy4((List7 *)&pathfinder->node_links, 0);
  PointerList_Destroy4((List7 *)&pathfinder->came_from, 0);
  IntList_Destroy((List *)((int)pathfinder + 24), 0);
  result = IntList_Destroy((List *)((int)pathfinder + 4), 0);
  if (free_memory != 0) {
    return (Items4 *)operator_delete((int)pathfinder);
  }
  return result;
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
        VCALL(placed_model, MODEL_SET_SCALE)(placed_model, 0, 0x60000, -851968);
        VCALL(arrow->model, MODEL_SET_ROTATION)(arrow->model, arrow->heading, arrow->tilt_height - 0x5a0000, 0);
        scaled_model = arrow->model;
        scaled_model->scale_x = scale;
        scaled_model->scale_y = scale;
        scaled_model->scale_z = scale;
        app = GetApp();
        VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, arrow->model, 1);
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
  nearest_distance = *(const long long *)&far_distance;
  nearest = -1;
  index = 0;
  player_vector = GetApp()->game->level->player->position;
  player_position.x = player_vector->x;
  player_position.y = player_vector->y;
  player_position.z = player_vector->z;
  for (; *(short *)((int)arrow + arrow->route * 28 + 156) > index; index++) {
    Vec3_Subtract(&delta, (Vec3 *)(*(int *)((int)arrow + arrow->route * 28 + 136) + index * 12), &player_position);
    Vec3_Copy(&offset, &delta);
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
  Vec3_Subtract(&to_point, &delta, &player_now);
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
  Vec3_Normalize(&to_point);
  Vec3_Normalize(&to_point);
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
  arrow->heading = (int)ArcCos((int)Vec3_Dot(&facing, &to_point)) * turn_sign;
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

Quad *GuideArrow_Destroy(GuideArrow *arrow, int free_memory) {
  Quad *result;

  if (arrow->model != NULL) {
    VCALL(arrow->model, MODEL_DESTROY)(arrow->model, 1);
    arrow->model = NULL;
  }
  arrow->route_count = 0;
  result = (Quad *)Array_Destruct((int)&arrow->coder.range_step, (int)arrow + 104, -28, (int)PointerList_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)arrow);
  }
  return result;
}

void Path_AddPoint(Path2 *path, Vec3 *point) {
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
  needed = path->point_count + 1;
  if (*(unsigned int *)&path->point_capacity < needed) {
    new_capacity = path->point_capacity + path->point_growth;
    path->point_capacity = new_capacity;
    if (new_capacity < needed) {
      path->point_capacity = needed;
    }
    path->points = REALLOC(path->points, 12 * path->point_capacity);
  }
  index = path->point_count;
  path->point_count = index + 1;
  Vec3_Copy(&path->points[index], &copy);
  path->unknown_1b4 = AT(short, path, 464);
}

void Path_CheckSegments(Path *path) {
  unsigned int index;
  int next;
  EdgePoint *points;

  index = 0;
  while ((unsigned int)(path->unknown_5c - 1) > index) {
    next = index + 1;
    points = path->points;
    CollisionWorld_DrawDebugLine(GetApp()->game->level->collision, &points[index], &points[next], 0);
    index = (short)next;
  }
}

void Path_DrawDebug(Path *path) {
  EdgePoint start;
  EdgePoint end;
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
    if (*node_index < *(int *)&*path->unknown_0) {
      next_index = &path->unknown_60[i + 1];
      next_value = *next_index;
      if (next_value < *(int *)&*path->unknown_0 && *node_index >= 0 && next_value >= 0) {
        start_index = &path->unknown_60[i];
        start_point = &path->unknown_0[*start_index].unknown_4;
        start.unknown_0 = *start_point;
        start.top_y = start_point[1];
        start.unknown_8 = start_point[2];
        end_index = &path->unknown_60[i + 1];
        end_point = &path->unknown_0[*end_index].unknown_4;
        end.unknown_0 = *end_point;
        end.top_y = end_point[1];
        end.unknown_8 = end_point[2];
        CollisionWorld_DrawDebugLine(GetApp()->game->level->collision, &start, &end, 1);
      }
    }
  }
}

int Path_GetLength(Path3 *path) {
  if (path->unknown_94 <= 0) {
    Enemy_UpdatePatrolLength((Enemy7 *)path);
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

NavGraph *NavGraph_Create(NavGraph *graph) {
  char file_name[500];
  BoundingBox *data;

  if (graph == NULL) {
    graph = (NavGraph *)operator_new(4);
    if (graph == NULL) {
      graph = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    data = operator_new(0x9d3a4);
    if (data != NULL) {
      Array_Construct((int)&data->range, (int)data + 3204, 16, (int)NavLink_Create);
      Array_Construct((int)data + 3204, (int)&data->unknown_9d084, 16, (int)NavNode_Create);
    }
    graph->coder = data;
    SPRINTF(file_name, "navgraph_%d.lvl", GetApp()->game->level_number);
    NavGraph_Load(graph, file_name);
  }
  return graph;
}

// Reads the waypoints enemies walk along and which of them lie in each room.
int NavGraph_Load(NavGraph *graph, char *file_name) {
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
  if (TextFile_Open((TextFile *)text_file, file_name) != NULL) {
    TextFile_NextLine((TextFile *)text_file);
    node_count = (int)TextFile_ReadInt((TextFile *)text_file);
    graph->coder->low = 0;
    index = 0;
    while (index < node_count) {
      *(int *)((int)graph->coder + graph->coder->low * 16 + 4) = (int)TextFile_ReadInt((TextFile *)text_file);
      *(int *)((int)graph->coder + graph->coder->low * 16 + 8) = (int)TextFile_ReadInt((TextFile *)text_file);
      index++;
      *(int *)((int)graph->coder + graph->coder->low * 16 + 12) = (int)TextFile_ReadInt((TextFile *)text_file);
      *(int *)((int)graph->coder + graph->coder->low * 16 + 16) = 0;
      graph->coder->low++;
    }
    source_count = (int)TextFile_ReadInt((TextFile *)text_file);
    for (i = 0; i < source_count; i++) {
      link_count = (int)TextFile_ReadInt((TextFile *)text_file);
      *(int *)((int)graph->coder + i * 4 + 0x9d084) = 0;
      link_base = 25 * i;
      link_index = 0;
      while (link_index < link_count) {
        *(int *)((int)graph->coder + link_base * 128 + *(int *)((int)graph->coder + i * 4 + 0x9d084) * 16 + 3204) =
            (int)TextFile_ReadInt((TextFile *)text_file);
        *(int *)((int)graph->coder + link_base * 128 + *(int *)((int)graph->coder + i * 4 + 0x9d084) * 16 + 3208) =
            (int)TextFile_ReadInt((TextFile *)text_file);
        link_index++;
        *(int *)((int)graph->coder + link_base * 128 + *(int *)((int)graph->coder + i * 4 + 0x9d084) * 16 + 3212) =
            (int)TextFile_ReadInt((TextFile *)text_file);
        *(int *)((int)graph->coder + link_base * 128 + *(int *)((int)graph->coder + i * 4 + 0x9d084) * 16 + 3216) = 1;
        link_data = (BoundingBox *)((int)graph->coder + i * 4);
        link_data->unknown_9d084++;
      }
    }
    TextFile_ReadInt((TextFile *)text_file);
    for (j = 0; *(unsigned int *)&GetApp()->game->sectors.count > j; j++) {
      sector_node_count = (int)TextFile_ReadInt((TextFile *)text_file);
      for (k = 0; k < sector_node_count; k++) {
        sector_slot = (SectorSlot *)&GetApp()->game->sectors.items[j];
        if (sector_slot->sector != NULL) {
          same_sector_slot = (SectorSlot *)&GetApp()->game->sectors.items[j];
          sector = same_sector_slot->sector;
          node_index = (int)TextFile_ReadInt((TextFile *)text_file);
          new_count = sector->nav_node_count + 1;
          if (*(unsigned int *)&sector->nav_node_capacity < new_count) {
            new_capacity = sector->nav_node_capacity + sector->nav_node_growth;
            sector->nav_node_capacity = new_capacity;
            if (new_capacity < new_count) {
              sector->nav_node_capacity = new_count;
            }
            sector->nav_nodes = REALLOC(sector->nav_nodes, sector->nav_node_capacity * 4);
          }
          slot = sector->nav_node_count;
          sector->nav_node_count = slot + 1;
          sector->nav_nodes[slot] = node_index;
        }
      }
    }
  }
  result = 0;
  TextFile_Destroy((TextFile *)text_file, 0);
  return result;
}

void PathNode_Reset(Node2 *node) {
  node->unknown_10 = 0;
  node->unknown_c = 0;
}
