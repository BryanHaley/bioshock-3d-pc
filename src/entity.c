// The base of everything placed in a level.

#include "bioshock.h"

Entity *Entity_Alert(Entity *enemy) {
  Entity *voice;

  if (enemy->is_alerted != 0) {
    return enemy;
  }
  enemy->is_alerted = 1;
  voice = (Entity *)enemy->voice_2;
  switch ((int)voice) {
  default:
    return voice;
  case 4:
    voice = (Entity *)4;
  case 1:
  case 2:
  case 3:
    break;
  }
  return PlayAlertSound(voice);
}

void Entity_ApplyMovement(Entity *entity) {
  Vec3 moved;

  Vec3_Add(&moved, &entity->offset, entity->position);
  Vec3_Copy(entity->position, &moved);
  moved.x = 0;
  moved.y = 0;
  moved.z = 0;
  Vec3_Copy(&entity->offset, &moved);
}

int Entity_CanSeePoint(int *viewer, Vec3 *point) {
  Vec3 target;
  Vec3 eye;
  int is_visible;
  int *viewer_object;

  target.x = point->x;
  target.y = point->y;
  target.z = point->z;
  viewer_object = viewer;
  VCALL(viewer_object, 28)(&eye, viewer_object);
  eye.y += 0x10000;
  is_visible = 0;
  if (CollisionMap_TraceMovement((CollisionMap *)GetApp()->game->level->collision->tree, &eye, &target,
                                 (Mover5 *)viewer, 5)
          ->kind != 1) {
    is_visible = 1;
  }
  if (is_visible != 0) {
    return 1;
  }
  return is_visible;
}

int Entity_CollectVents(Entity *entity) {
  Entity *first_vent;
  Vents *vents;
  Entity *second_vent;

  if (GetApp()->game->level_number == 4) {
    first_vent = Game_FindEntityByName(GetApp()->game, "Prop_Vent_1");
    vents = (Vents *)((int)entity + 664);
    if (first_vent != NULL) {
      EntityList_Add(vents, first_vent);
    }
    second_vent = Game_FindEntityByName(GetApp()->game, "Prop_Vent_2");
    if (second_vent != NULL) {
      EntityList_Add(vents, second_vent);
    }
  }
  return 0;
}

int Entity_CountDownStateTimer(SecurityDevice *entity) {
  if (entity->state_timer <= 0) {
    return 1;
  }
  entity->state_timer--;
  return 0;
}

// Walks straight at the target if it is in sight, otherwise plans a route around.
int Entity_FindPathTo(Entity *entity, Entity *target) {
  Vec3 from;
  Vec3 to;
  int path;
  SectorSlot *sector;
  Sector *sector_data;
  SectorSlot *target_sector;
  Sector *target_sector_data;
  int target_node;
  Vec3 *first_point;
  TraceHit *hit;
  Entity *hit_entity;
  int is_blocked;
  Entity *located_entity;
  Entity *located_target;
  Entity *seen_target;

  entity->path_length = 0;
  if (target == NULL) {
    return 0;
  }
  located_entity = entity;
  VCALL(located_entity, ENTITY_GET_POSITION)(&from, located_entity);
  located_target = target;
  VCALL(located_target, ENTITY_GET_POSITION)(&to, located_target);
  path = (int)entity + 468;
  if (CollisionWorld_TraceSight(GetApp()->game->level->collision, &from, &to, entity, 5)->kind != 1) {
    Vec3List_Append((Vec3List *)path, target->position);
  } else {
    Game_IsEntityInWater(GetApp()->game, (EntityView4 *)entity);
    Game_IsEntityInWater(GetApp()->game, (EntityView4 *)target);
    if (entity->sector_index != -1) {
      sector = (SectorSlot *)&GetApp()->game->sectors.items[entity->sector_index];
      sector_data = sector->sector;
      entity->start_node =
          Pathfinder_FindNearestNodeInArea(GetApp()->game->level->pathfinder, (int *)entity, sector_data);
    }
    if (target->sector_index != -1) {
      target_sector = (SectorSlot *)&GetApp()->game->sectors.items[target->sector_index];
      target_sector_data = target_sector->sector;
      target->start_node =
          Pathfinder_FindNearestNodeInArea(GetApp()->game->level->pathfinder, (int *)target, target_sector_data);
    }
    if (entity->start_node == -1) {
      return 0;
    }
    target_node = target->start_node;
    if (target_node == -1 ||
        Pathfinder_FindPath(GetApp()->game->level->pathfinder, entity->start_node, target->start_node) == 0) {
      return 0;
    }
    Pathfinder_BuildWaypoints(GetApp()->game->level->pathfinder, (Waypoints *)path);
    first_point = (Vec3 *)(AT(int, entity, 472) + (entity->path_length - 1) * 12);
    from.x = first_point->x;
    from.y = first_point->y;
    from.z = first_point->z;
    seen_target = target;
    VCALL(seen_target, ENTITY_GET_POSITION)(&to, seen_target);
    to.y += 0x10000;
    hit = CollisionWorld_TraceSight(GetApp()->game->level->collision, &from, &to, entity, 5);
    switch (*(signed char *)&*hit) {
    case 2:
      hit_entity = hit->entity;
      is_blocked = 0;
      if (hit_entity != target) {
        break;
      }
    default:
      is_blocked = 1;
      break;
    case 1:
      is_blocked = 0;
      break;
    }
    if (is_blocked != 0) {
      Vec3List_Append((Vec3List *)path, target->position);
      entity->path_index = 0;
    }
  }
  entity->path_index = 0;
  return 1;
}

int Entity_FinishAnimation(Entity *entity) {
  int is_done;

  is_done = AnimatedModel_IsAnimationFinished(entity->model, 1, 0);
  if (is_done != 0) {
    AnimatedModel_GetFrameCount(entity->model, 1, 0);
    AnimatedModel_GetCurrentFrame(entity->model, 1, 0);
    AnimatedModel_GetAnimationSlot(entity->model);
    return 1;
  }
  return 0;
}

int Entity_GetDistanceTo(Entity *entity, Vec3 *point) {
  Vec3 target;
  Offset2 offset;
  Vec3 position;
  int length_squared;
  int shift;
  int second_shift;
  unsigned int third_shift;
  int root;
  int step;
  long long z_squared;
  long long x_squared;

  target.x = point->x;
  target.y = point->y;
  target.z = point->z;
  VCALL(entity->target, ENTITY_GET_POSITION)(&position, entity->target);
  Vec3_Subtract((Vec3 *)&offset, &position, &target);
  x_squared = ((long long)offset.unknown_0 >> 1) * ((long long)offset.unknown_0 >> 1) >> 14;
  z_squared = ((long long)offset.unknown_8 >> 1) * ((long long)offset.unknown_8 >> 1) >> 14;
  length_squared = (int)z_squared + (int)x_squared;
  if (*(long long *)table_21 < z_squared + x_squared) {
    length_squared = *(int *)table_21;
  }
  if (length_squared >> 16 != 0) {
    shift = 24;
  } else {
    shift = 8;
  }
  if (length_squared >> shift != 0) {
    second_shift = shift + 4;
  } else {
    second_shift = shift - 4;
  }
  if (length_squared >> second_shift != 0) {
    third_shift = second_shift + 2;
  } else {
    third_shift = second_shift - 2;
  }
  if (length_squared >> third_shift != 0) {
    third_shift += 2;
  }
  root = 1 << ((int)(third_shift + (third_shift >> 31)) >> 1);
  for (;;) {
    step = (length_squared - root * root) / (root * 2);
    if (step == 0) {
      break;
    }
    root += step;
  }
  return (root - 1) << 8 >> 16;
}

void Entity_GetFacing(Vec3 *facing, Entity *entity) {
  Vec3 *source;

  source = entity->facing;
  facing->x = source->x;
  facing->y = source->y;
  facing->z = source->z;
}

int Entity_GetHorizontalDistance(Entity *entity, Vec3 *point) {
  Vec3 target;
  Offset3 offset;
  Vec3 position;
  int squared_distance;
  long long z_squared;
  long long x_squared;

  target.x = point->x;
  target.y = point->y;
  target.z = point->z;
  VCALL(entity->unknown_2bc, ENTITY_GET_POSITION)(&position, entity->unknown_2bc);
  Vec3_Subtract((Vec3 *)&offset, &position, &target);
  x_squared = ((long long)offset.unknown_0 >> 1) * ((long long)offset.unknown_0 >> 1) >> 14;
  z_squared = ((long long)offset.unknown_8 >> 1) * ((long long)offset.unknown_8 >> 1) >> 14;
  squared_distance = (int)z_squared + (int)x_squared;
  if (*(long long *)table_22 < z_squared + x_squared) {
    squared_distance = *(int *)table_22;
  }
  return Fixed_Sqrt(squared_distance) >> 16;
}

char *Entity_GetName(Entity *entity) { return entity->name; }

void Entity_GetPosition(Vec3 *result, Entity *entity) {
  Vec3 *position;

  position = entity->position;
  result->x = position->x;
  result->y = position->y;
  result->z = position->z;
}

void Entity_GetPreviousPosition(Vec3 *out, Entity *entity) {
  Vec3 *previous_position;

  previous_position = (Vec3 *)&entity->previous_position;
  out->x = previous_position->x;
  out->y = previous_position->y;
  out->z = previous_position->z;
}

int Entity_HandleTrailMessage(Entity *entity, Message5 *message) {
  int is_triggered;
  Vec3 *point;
  Vec3 *trail_position;

  if (message->id == 54) {
    is_triggered = entity->is_triggered;
    if (is_triggered == 0) {
      entity->is_triggered = 1;
      entity->path_points.unknown_4 = (Block21 *)50;
      GetApp()->game->level->trail_timer = 50;
      GetApp()->game->level->trail_source = entity;
      point = message->data;
      trail_position = &GetApp()->game->level->trail_position;
      trail_position->x = point->x;
      trail_position->y = point->y;
      trail_position->z = point->z;
    }
  }
  return 1;
}

int Entity_IsHackFinished(SecurityDevice *entity) {
  unsigned char status;
  int finished;

  if (entity->is_disabled != 0) {
    return 1;
  }
  if (entity->hack_status == 1) {
    finished = 0;
    if (GetApp()->game->level->state == 6) {
      entity->unknown_84 = 1 - finished;
      return finished;
    }
  }
  status = *(signed char *)&entity->hack_status;
  if (status == 2 || status == 3) {
    finished = 1;
    if (status == 3) {
    reset_status:;
      entity->hack_status = 0;
      finished = 1;
      entity->unknown_84 = 1 - finished;
      return finished;
    }
    entity->unknown_84 = 1 - finished;
    return finished;
  }
  if (status != 0) {
    entity->state_timer = 0;
    goto reset_status;
  }
  finished = 0;
  Entity_CountDownStateTimer(entity);
  if (entity->state_timer == 1) {
    finished = 1;
    entity->unknown_84 = 1 - finished;
    return finished;
  }
  entity->unknown_84 = 1 - finished;
  return finished;
}

// True when the player is close to the object and facing it.
int Entity_IsPlayerFacing(EntityObject *entity) {
  Vec3 camera_position;
  Vec3 own_position;
  Vec3 player_heading;
  Vec3 to_entity;
  Vec3 temp;
  Vec3 player_position;
  Vec3 entity_position;
  unsigned char type;
  App *(*get_app)();
  EntityObject *entity_object;
  EntityObject *entity_object2;
  EntityObject *entity_object3;

  Camera_GetViewPosition(&temp, GetApp()->game->level->camera);
  Vec3_Copy(&camera_position, &temp);
  entity_object = entity;
  VCALL(entity_object, ENTITY_GET_POSITION)(&temp, entity_object);
  Vec3_Copy(&own_position, &temp);
  Vec3_Subtract(&temp, &own_position, &camera_position);
  Vec3_Copy(&to_entity, &temp);
  Vec3_Normalize(&to_entity);
  Entity_GetFacing(&temp, (Entity *)entity->unknown_194);
  Vec3_Copy(&player_heading, &temp);
  type = entity->type;
  get_app = GET_HELPER()->GetAppInstance;
  if (type == 40 || (type == 30 || type == 19)) {
    if ((int)CollisionMap_GetDistance((CollisionMap *)get_app()->game->level->collision->tree, &camera_position,
                                      &own_position) < 0x190000 &&
        (int)Vec3_Dot(&player_heading, &to_entity) > 0) {
      VCALL(entity->unknown_194, 28)(&player_position, entity->unknown_194);
      entity_object2 = entity;
      VCALL(entity_object2, ENTITY_GET_POSITION)(&entity_position, entity_object2);
      Vec3_Subtract(&temp, &player_position, &entity_position);
      Entity_GetFacing(&player_position, (Entity *)entity->unknown_194);
      temp.y = 0;
      player_position.y = 0;
      Vec3_Normalize(&temp);
      Vec3_Normalize(&player_position);
      if ((unsigned int)(((int)ArcCos((int)Vec3_Dot(&temp, &player_position)) >> 16) - 161) < 39) {
        return 1;
      }
    }
  } else if ((int)CollisionMap_GetDistance((CollisionMap *)get_app()->game->level->collision->tree, &camera_position,
                                           &own_position) < 0x1e0000) {
    VCALL(entity->unknown_194, 28)(&player_position, entity->unknown_194);
    entity_object3 = entity;
    VCALL(entity_object3, ENTITY_GET_POSITION)(&entity_position, entity_object3);
    Vec3_Subtract(&temp, &player_position, &entity_position);
    if (AbsInt(temp.y) <= 0x100000) {
      Entity_GetFacing(&player_position, (Entity *)entity->unknown_194);
      temp.y = 0;
      player_position.y = 0;
      Vec3_Normalize(&temp);
      Vec3_Normalize(&player_position);
      if ((unsigned int)(((int)ArcCos((int)Vec3_Dot(&temp, &player_position)) >> 16) - 161) < 39) {
        return 1;
      }
    }
  }
  return 0;
}

int Entity_IsWithinRange(Sister *entity, Threat *other, int range_squared) {
  Vec3 delta;

  Vec3_Subtract(&delta, (Vec3 *)entity->position, other->offset);
  delta.x >>= 16;
  delta.y >>= 16;
  delta.z >>= 16;
  if (delta.z * delta.z + (delta.y * delta.y + delta.x * delta.x) > range_squared) {
    return 0;
  }
  return 1;
}

// Steps toward a target, or toward where it was last seen; true once close enough.
int Entity_MoveToward(Entity *entity, int *target, Vec3 *direction, int speed, int range_squared) {
  Vec3 target_position;
  Vec3 position;
  Difference4 difference;
  long long x_squared;
  long long z_squared;
  int distance_high;
  int range_high;
  unsigned char borrow;
  CollisionWorld *collision;
  Vec3 *destination;
  int step;
  Vec3 *new_destination;
  ZSlot **z_slot;
  long long z_low;
  long long x_low;
  int *located_target;
  Entity *located_entity;
  Entity *trace_entity;
  int *trace_target;
  int *seen_target;
  Entity *blocked_entity;

  located_target = target;
  VCALL(located_target, ENTITY_GET_POSITION)(&target_position, located_target);
  located_entity = entity;
  VCALL(located_entity, ENTITY_GET_POSITION)(&position, located_entity);
  Vec3_Subtract((Vec3 *)&difference, &target_position, &position);
  Vec3_Copy(direction, (Vec3 *)&difference);
  x_squared = ((long long)direction->x >> 1) * ((long long)direction->x >> 1);
  x_low = x_squared >> 14;
  target_position.z = (int)(x_squared >> 32) >> 14;
  z_squared = ((long long)direction->z >> 1) * ((long long)direction->z >> 1);
  z_low = z_squared >> 14;
  distance_high = target_position.z + ((int)(z_squared >> 32) >> 14) +
                  ((unsigned int)((int)z_low + (int)x_low) < (unsigned int)z_low);
  range_high = range_squared >> 31;
  borrow = (unsigned int)((int)z_low + (int)x_low) < (unsigned int)range_squared;
  if (distance_high - (range_high + borrow) < 0 !=
      (distance_high < range_high != distance_high - range_high < 0 !=
       (distance_high - range_high < borrow != distance_high - range_high - borrow < 0))) {
    return 1;
  }
  collision = GetApp()->game->level->collision;
  trace_entity = entity;
  VCALL(trace_entity, ENTITY_GET_POSITION)(&target_position, trace_entity);
  trace_target = target;
  VCALL(trace_target, ENTITY_GET_POSITION)(&position, trace_target);
  difference.unknown_0 = NULL;
  destination = (Vec3 *)((int)entity + 164);
  step = speed >> 6;
  if (CollisionWorld_TraceMovement(collision, &target_position, &position, entity, difference.unknown_0)->kind != 1) {
    seen_target = target;
    VCALL(seen_target, ENTITY_GET_POSITION)(&target_position, seen_target);
    new_destination = &target_position;
  } else {
    blocked_entity = entity;
    VCALL(blocked_entity, ENTITY_GET_POSITION)(&target_position, blocked_entity);
    Vec3_Subtract(&position, destination, &target_position);
    destination = direction;
    new_destination = &position;
  }
  Vec3_Copy(destination, new_destination);
  Vec3_Normalize(direction);
  entity->position->x += ((direction->x >> 6) * step >> 10) * 64;
  z_slot = (ZSlot **)&entity->position->z;
  *z_slot = &(*z_slot)[(direction->z >> 6) * step >> 10];
  return 0;
}

void Entity_OnMessage(EntityView9 *entity, int message) {
  if (message == 5) {
    entity->unknown_138 = 1;
  } else if (message == 6) {
    entity->unknown_8 = GetApp()->game->level->values->unknown_d0;
  }
}

int Entity_RaiseSlightly(EntityView6 *entity) {
  Vec3 position;
  EntityView6 *self_entity;

  self_entity = entity;
  VCALL(self_entity, ENTITY_GET_POSITION)(&position, self_entity);
  position.y += 16384;
  Entity_SetPosition((EntityPosition *)entity, &position);
  entity->unknown_154 = 50;
  return 0;
}

void Entity_RenderPlayerBox(int *entity) {
  Vec3 back_left;
  Vec3 back_right;
  Vec3 front_right;
  Vec3 front_left;
  Vec3 far_position;
  NearPosition near_position;
  Position10 position;
  int *player;
  Quad *quad;
  int entity_x;
  int entity_y;
  int zero;
  int right_x;
  int right_y;
  int player_right_x;
  int player_right_y;
  int player_left_x;
  int left_y;
  int player_left_z;
  int *entity_one;
  int *entity_two;
  int *entity_three;
  int *entity_four;
  int *entity_five;
  int *entity_six;
  int *player_one;
  int *entity_seven;
  int *player_two;
  int *player_three;
  int *entity_eight;
  int *player_four;
  Quad *drawn_quad;
  Quad *doomed_quad;

  player = (int *)Game_FindEntityByName(GetApp()->game, "player");
  quad = Quad_Create(NULL, GetApp()->game->engine);
  entity_one = entity;
  VCALL(entity_one, ENTITY_GET_POSITION)(&back_right, entity_one);
  entity_x = back_right.x;
  entity_two = entity;
  VCALL(entity_two, ENTITY_GET_POSITION)(&front_right, entity_two);
  entity_y = front_right.y;
  entity_three = entity;
  VCALL(entity_three, ENTITY_GET_POSITION)(&front_left, entity_three);
  zero = 0;
  back_left.z = front_left.z - 45454;
  back_left.x = entity_x - 45454;
  back_left.y = entity_y;
  entity_four = entity;
  VCALL(entity_four, ENTITY_GET_POSITION)(&front_right, entity_four);
  right_x = front_right.x + 45454;
  entity_five = entity;
  VCALL(entity_five, ENTITY_GET_POSITION)(&front_left, entity_five);
  right_y = front_left.y;
  entity_six = entity;
  VCALL(entity_six, ENTITY_GET_POSITION)(&far_position, entity_six);
  back_right.z = far_position.z - 45454;
  back_right.x = right_x;
  back_right.y = right_y;
  player_one = player;
  VCALL(player_one, ENTITY_GET_POSITION)(&front_left, player_one);
  player_right_x = front_left.x + 45454;
  entity_seven = entity;
  VCALL(entity_seven, ENTITY_GET_POSITION)(&far_position, entity_seven);
  player_right_y = far_position.y;
  player_two = player;
  VCALL(player_two, ENTITY_GET_POSITION)(&near_position, player_two);
  front_right.z = near_position.unknown_8 + 45454;
  front_right.x = player_right_x;
  front_right.y = player_right_y;
  player_three = player;
  VCALL(player_three, ENTITY_GET_POSITION)(&far_position, player_three);
  player_left_x = far_position.x;
  entity_eight = entity;
  VCALL(entity_eight, ENTITY_GET_POSITION)(&near_position, entity_eight);
  left_y = near_position.left_y;
  player_four = player;
  VCALL(player_four, ENTITY_GET_POSITION)(&position, player_four);
  player_left_z = position.player_left_z;
  front_left.y = left_y;
  front_left.z = player_left_z + 45454;
  front_left.x = player_left_x - 45454;
  Quad_SetScale(quad, 0x10000, 0x10000, 0x10000);
  Quad_SetTranslation(quad, 0, 0, 0);
  position.front_right = NULL;
  Quad_SetColour(quad, 0x10000, 0, 0, (int)position.front_right);
  position.front_right = &front_right;
  Quad_SetCorners(quad, &back_left, &back_right, &front_left, position.front_right);
  quad->is_blended = zero;
  drawn_quad = quad;
  VCALL(drawn_quad, QUAD_RENDER)(drawn_quad);
  if (quad != NULL) {
    doomed_quad = quad;
    VCALL(doomed_quad, QUAD_DESTROY)(doomed_quad, 1);
  }
}

void Entity_SetHealth(Entity *entity, int health) {
  entity->health = health;
  if (*(unsigned short *)&entity->health == 0) {
    entity->is_dying = 1;
  }
}

int Entity_SetName(Entity *entity, char *name) {
  STRLEN(name);
  return STRCPY(entity->name, name);
}

Vec3 *Entity_SetPosition(EntityPosition *entity, Vec3 *point) {
  Vec3 *position;

  entity->position->x = point->x;
  entity->position->y = point->y;
  position = entity->position;
  position->z = point->z;
  return position;
}

int Entity_SetType(EntityView5 *entity, unsigned int type) {
  unsigned char old_type;
  EntityView5 *this_entity;

  old_type = *(signed char *)&entity->type;
  if (old_type != 33) {
    entity->type = 33;
    return 33;
  }
  entity->type = (signed char)type;
  if (type < 22) {
    EntityList_Append(&GetApp()->game->pending_sector_list, (Entity *)entity);
    this_entity = entity;
    return VCALL(this_entity, ENTITY_GET_NAME)(this_entity);
  }
  return old_type;
}

LevelView *Entity_SetupTutorialLoot(Entity *entity, int unused_first, int unused_second, int unused_third) {
  App *app;
  unsigned char kind;
  unsigned int index;
  PropSlot *slot;

  app = GetApp();
  if (app->game->level_number == 0) {
    kind = *(signed char *)&entity->unknown_17c;
    if (kind == 9) {
      index = 0;
      do {
        slot = (PropSlot *)((int)entity + index * 8);
        slot->unknown_14c = index + 1;
        slot->unknown_14e = 0;
        slot->unknown_150 = 0;
        slot->unknown_152 = 0;
        index = (index + 1) & 255;
      } while (index < 3);
      entity->unknown_14c = 1;
      entity->first_attack_kind = 4;
      entity->health = 2;
      entity->unknown_152 = 1;
      entity->unknown_164 = 1;
      entity->unknown_168 = 0;
      entity->unknown_16c = 1;
      entity->unknown_170 = 1;
      entity->unknown_178 = 0;
      return (LevelView *)((int)entity + 256);
    }
    return (LevelView *)kind;
  }
  return (LevelView *)app->game->level_number;
}

// Switches the model off when it is off screen and not moving.
void Entity_UpdateModelVisibility(Entity *entity) {
  int bounds[4];
  int position[3];
  int motion_y;
  int motion_z;
  int has_model;
  Planes *planes;
  int plane;
  int distance;
  int radius;
  int inside_kind;
  int is_inside;
  int is_moving;
  AnimatedModel *model;
  int is_visible;
  Entity *entity_object;

  entity_object = entity;
  VCALL(entity_object, ENTITY_GET_POSITION)(position, entity_object);
  Vec3_Copy((Vec3 *)bounds, (Vec3 *)position);
  bounds[3] = entity->radius;
  if (entity->is_defeated == 0) {
    is_moving = 0;
    if (entity->position->x == 0) {
      motion_y = entity->position->y;
      if (motion_y == 0) {
        motion_z = entity->position->z;
        if (motion_z != 0) {
          goto check_view;
        }
      } else {
        goto check_view;
      }
    } else {
      goto check_view;
    }
  }
  is_moving = 1;
check_view:;
  if (entity->is_active != 0) {
    has_model = entity->is_active_2;
    if (has_model != 0) {
      plane = 0;
      planes = GetApp()->game->engine->camera->planes;
      do {
        distance = Plane_DistanceToPoint((Plane *)&planes->unknown_0[plane + 2], (Point8 *)bounds);
        if (-bounds[3] > distance) {
          inside_kind = 0;
        apply_result:;
          is_inside = 0;
          if (inside_kind != 0) {
            is_inside = 1;
          }
          if ((is_inside | is_moving) != 0) {
            model = entity->model;
            is_visible = 1;
            AnimatedModel_SetAnimationSpeed(model, is_visible);
            return;
          }
          model = entity->model;
          is_visible = 0;
          AnimatedModel_SetAnimationSpeed(model, is_visible);
          return;
        }
        radius = bounds[3];
        if (distance < 0) {
          distance = -distance;
        }
        if (distance >= radius) {
          plane++;
          continue;
        }
        inside_kind = 1;
        goto apply_result;
      } while (plane < 6);
      inside_kind = 2;
      goto apply_result;
    }
  }
  model = entity->model;
  is_visible = 0;
  AnimatedModel_SetAnimationSpeed(model, is_visible);
}

// Raises an object step by step and fires a trigger at the top, or lowers it again.
void Entity_UpdateRisingObject(Entity *controller) {
  PositionX position_x;
  int position_y[3];
  PositionZ position_z;
  int timer;
  AnimatedModel *object;
  int z;
  int y;
  BrewHelpers *helpers;
  Game *game;
  char *trigger_name;
  Entity *trigger;
  int dispatcher;
  AnimatedModel *lowered_object;
  int lowered_z;
  int lowered_y;
  int lower_timer;
  int end_dispatcher;
  Entity *self_up_z;
  Entity *self_up_y;
  Entity *self_up_x;
  Entity *self_down_z;
  Entity *self_down_y;
  Entity *self_down_x;

  trigger = NULL;
  if (controller->unknown_21c != 0) {
    timer = controller->timer + 1;
    controller->timer = timer;
    if (controller->unknown_214 < 8) {
      if (timer > 25) {
        controller->unknown_214 = (signed char)(controller->unknown_214 + 1);
        object = controller->animated_model;
        self_up_z = controller;
        VCALL(self_up_z, ENTITY_GET_POSITION)(&position_z, self_up_z);
        z = position_z.z;
        self_up_y = controller;
        VCALL(self_up_y, ENTITY_GET_POSITION)(position_y, self_up_y);
        y = position_y[1] + 0x40000;
        self_up_x = controller;
        VCALL(self_up_x, ENTITY_GET_POSITION)(&position_x, self_up_x);
        VCALL(object, MODEL_SET_SCALE)(object, position_x.unknown_0, y, z);
      }
    } else {
      controller->timer = 0;
      helpers = GET_HELPER();
      if (GetApp()->game->level->difficulty_step >= 3) {
        game = helpers->GetAppInstance()->game;
        trigger_name = "zTRIGGER_10";
      } else {
        game = helpers->GetAppInstance()->game;
        trigger_name = "zTRIGGER_4";
      }
      trigger = Game_FindEntityByName(game, trigger_name);
      if (trigger != NULL) {
        dispatcher = GetApp()->game->dispatcher;
        position_z.unknown_0 = NULL;
        SendEntityEvent(dispatcher, controller, trigger, 0, 38, position_z.unknown_0);
      }
    }
  }
  if (controller->chosen == 0) {
    return;
  }
  if (controller->unknown_214 != 0) {
    controller->unknown_214 = (signed char)(controller->unknown_214 - 1);
    lowered_object = controller->animated_model;
    self_down_z = controller;
    VCALL(self_down_z, ENTITY_GET_POSITION)(&position_z, self_down_z);
    lowered_z = position_z.z;
    self_down_y = controller;
    VCALL(self_down_y, ENTITY_GET_POSITION)(position_y, self_down_y);
    lowered_y = position_y[1];
    self_down_x = controller;
    VCALL(self_down_x, ENTITY_GET_POSITION)(&position_x, self_down_x);
    VCALL(lowered_object, MODEL_SET_SCALE)(lowered_object, position_x.unknown_0, lowered_y - 0x40000, lowered_z);
  } else {
    lower_timer = controller->timer + 1;
    controller->timer = lower_timer;
    if (lower_timer <= 50) {
      return;
    }
    controller->chosen = 0;
    controller->timer = 0;
    if (GetApp()->game->level->difficulty_step >= 3) {
      trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_13");
    }
    if (trigger == NULL) {
      return;
    }
    end_dispatcher = GetApp()->game->dispatcher;
    position_z.unknown_0 = NULL;
    SendEntityEvent(end_dispatcher, controller, trigger, 0, 38, position_z.unknown_0);
  }
}

EntityView *AnimatedEntity_Create(EntityView *entity, char *name) {
  Character_Create((Character *)entity, name);
  entity->methods = (int)EntityView_methods;
  return entity;
}

Quad *AnimatedEntity_Destroy(EntityView *entity, int free_memory) {
  entity->methods = (int)EntityView_methods;
  if (entity->unknown_228 != NULL) {
    VCALL(entity->unknown_228, OBJECT_DESTROY)(entity->unknown_228, 1);
    entity->unknown_228 = NULL;
  }
  return Character_Destroy((Character *)entity, 0);
}

Character *Character_Create(Character *character, char *name) {
  Vec3 zero;
  Vec3 *velocity;
  Vec3 *step;

  EntityBase_Create((EntityBase *)character, name);
  character->methods = (int)Character_methods;
  Array_Construct((int)character + 320, (int)character + 416, 12, (int)Vec3_Create);
  PointList_Create(&character->list);
  PointList_Create(&character->list_2);
  character->unknown_1e8 = 0x10000;
  velocity = &character->velocity;
  zero.x = 0;
  zero.y = 0;
  zero.z = 0;
  step = &character->step;
  Vec3_Copy(velocity, &zero);
  Vec3_Scale(&zero, velocity, character->unknown_1e8);
  Vec3_Copy(step, &zero);
  character->unknown_1b8 = 0;
  character->unknown_218 = 1;
  return character;
}

Quad *Character_Destroy(Character *character, int free_memory) {
  character->methods = (int)Character_methods;
  PointerList_DestroyItems((PointerList *)&character->list_2, 0);
  PointerList_DestroyItems((PointerList *)&character->list, 0);
  Array_Destruct((int)character + 404, (int)character + 308, -12, (int)PointSlot_Destroy);
  return EntityBase_Destroy((EntityBase *)character, 0);
}

EntityBase *EntityBase_Create(EntityBase *entity, char *name) {
  App *app;
  unsigned short next_id;

  entity->methods = (int)EntityBase_methods;
  entity->unknown_54 = 0;
  Array_Construct((int)&entity->coder.range_step, (int)&entity->coder.min_z, 12, (int)Vec3_Create);
  app = GetApp();
  next_id = app->game->unknown_90;
  app->game->unknown_90 = next_id + 1;
  entity->unknown_6 = next_id + 1;
  Entity_SetName((Entity *)entity, name);
  EntityList_Append((PendingSectorList *)((int)GetApp()->game + 4), (Entity *)entity);
  entity->unknown_58 = 0;
  entity->unknown_5c = 0;
  entity->unknown_74 = 1;
  entity->unknown_60 = 0;
  entity->unknown_4 = 33;
  entity->unknown_40 = 1;
  entity->unknown_78 = 0;
  entity->unknown_98 = 255;
  AT(int, entity, 312) = -1;
  entity->unknown_8c = 0;
  AT(int, entity, 316) = 0;
  entity->unknown_88 = 0;
  entity->unknown_84 = 0;
  return entity;
}

Quad *EntityBase_Destroy(EntityBase *entity, int free_memory) {
  int list_index;
  EntityEntry *list_slot;
  Game *game;
  unsigned int i;
  Entity **entries;
  Entity *next;
  int table_index;
  EntitySlot *table_slot;

  entity->methods = (int)EntityBase_methods;
  if (entity->unknown_4 < 22) {
    list_index = EntityList_IndexOf((List *)&GetApp()->game->pending_sector_list, entity);
    list_slot = (EntityEntry *)&GetApp()->game->pending_sector_list.items[list_index];
    list_slot->entity = NULL;
    game = GetApp()->game;
    for (i = list_index + 1; *(unsigned int *)&game->pending_sector_list.count > i; i++) {
      entries = game->pending_sector_list.items;
      next = entries[i];
      *(int *)((int)&entries[i] - 4) = (int)next;
    }
    game->pending_sector_list.count--;
  }
  table_index = EntityList_IndexOf((List *)((int)GetApp()->game + 4), entity);
  table_slot = (EntitySlot *)&GetApp()->game->entities[table_index];
  table_slot->entity = NULL;
  return (Quad *)Array_Destruct((int)&entity->coder.offset_6.z, (int)entity + 164, -12, (int)PointSlot_Destroy);
}

Machine *Machine_Create(Machine *machine, char *name) {
  App *app;
  App *app2;

  EntityBase_Create((EntityBase *)machine, name);
  machine->methods = (int)Machine_methods;
  Array_Construct((int)machine + 608, (int)machine + 704, 12, (int)Vec3_Create);
  machine->unknown_144 = Game_FindEntityByName(GetApp()->game, "player");
  machine->unknown_150 = 100;
  machine->unknown_149 = 0;
  machine->unknown_148 = 1;
  machine->unknown_18a = 0;
  machine->unknown_158 = 15;
  machine->unknown_2dc = 0;
  machine->unknown_2d8 = 0;
  machine->unknown_2e0 = 0;
  STRCPY(machine->unknown_1f0, table_57);
  STRCPY(machine->unknown_218, table_57);
  machine->unknown_248 = 0;
  machine->unknown_240 = 0;
  machine->unknown_244 = 0;
  app = GetApp();
  machine->unknown_250 = VCALL(app->game->renderer, RENDERER_GET_WIDTH)(app->game->renderer) >> 1;
  app2 = GetApp();
  machine->unknown_254 = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) >> 1;
  machine->unknown_2ec = 0;
  machine->unknown_308 = 0;
  machine->unknown_2e4 = 50;
  return machine;
}

Quad *Machine_Destroy(Machine *machine, int free_memory) {
  int *cleared;

  machine->methods = (int)Machine_methods;
  cleared = NULL;
  if (machine->cleared != NULL) {
    VCALL(machine->cleared, OBJECT_DESTROY)(machine->cleared, 1);
    machine->cleared = cleared;
  }
  BoundingBox_Destroy((BoundingBox *)((int)machine + 608), 0);
  return EntityBase_Destroy((EntityBase *)machine, 0);
}

void Object_CacheHandle(Object3 *object) {
  Object3 *self;

  self = object;
  object->unknown_4 = VCALL(self, 16)(self);
}

void Object_MoveAlongDirection(int object, char *distance) {
  Vec3 step;
  Vec3 new_position;

  Vec3_Normalize((Vec3 *)(object + 184));
  Vec3_Scale(&step, (Vec3 *)(object + 184), (int)distance);
  Vec3_Add(&new_position, (Vec3 *)(object + 172), &step);
  Vec3_Copy((Vec3 *)(object + 172), &new_position);
}

int CollectLinkedBoneIndexes(Object4 *object, Message7 *message) {
  int found_index;
  int is_done;
  int i;
  Entry *entry;

  if (message->unknown_8 == 38) {
    is_done = object->is_done;
    if (is_done == 0) {
      for (i = 0; object->unknown_168 > i; i = (short)(i + 1)) {
        entry = (Entry *)((int)object->unknown_158 + i * 4);
        TriggerZone_GetActionHandler(object->unknown_140, AT(short, entry->message, 4), 0, &found_index);
        if (*(unsigned int *)&object->action_handlers.index < (unsigned int)object->unknown_168) {
          IntList_Add(&object->action_handlers, found_index);
        }
      }
    }
  }
  return 1;
}

int SendEntityEvent(int dispatcher, Entity *sender, Entity *receiver, int delay, int type, char *data) {
  EntityEvent event;
  Entity *target;

  if (receiver != NULL) {
    event.sender = sender;
    event.receiver = receiver;
    event.unknown_c = 0;
    event.type = (signed char)type;
    event.data = data;
    target = receiver;
    return VCALL(target, ENTITY_HANDLE_MESSAGE)(target, &event);
  }
  return type;
}
