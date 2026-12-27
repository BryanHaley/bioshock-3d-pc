// What all enemies share: seeing, hearing, chasing, patrolling and getting hurt.

#include "bioshock.h"

void Enemy_AddPatrolPoint(Enemy16 *enemy, Vec3 *point) {
  Vec3 point_copy;

  point_copy.x = point->x;
  point_copy.y = point->y;
  point_copy.z = point->z;
  Vec3List_Append((Vec3List *)((int)enemy + 444), &point_copy);
  enemy->unknown_1ba = enemy->unknown_1c4;
}

int Enemy_AdvancePatrolPoint(Enemy15 *enemy) {
  int is_there;
  unsigned short index;

  is_there = Vec3_IsWithinCircles(&enemy->offset[enemy->index_2], (Other *)(enemy->unknown_218 + 68), 0x20000, 0x20000);
  if (is_there == 0) {
    return 0;
  }
  index = enemy->index_2;
  enemy->index = index;
  enemy->index_2 = index + 1;
  enemy->unknown_80 = 0;
  if ((short)(index + 1) >= enemy->unknown_1b4) {
    enemy->index_2 = 0;
  }
  return 1;
}

Enemy *Enemy_AnnounceOnce(Enemy *enemy, PlayerView2 *player) {
  Enemy *variant;

  if (enemy->has_announced != 0) {
    return enemy;
  }
  enemy->has_announced = 1;
  variant = (Enemy *)enemy->variant;
  switch ((int)variant) {
  default:
    return variant;
  case 4:
    variant = (Enemy *)4;
  case 1:
  case 2:
  case 3:
    break;
  }
  return (Enemy *)PlayAlertSound((Entity *)variant);
}

int Enemy_ArriveAtWaypoint(Enemy *enemy) {
  Vec3 waypoint;
  int has_arrived;

  has_arrived = Vec3_IsWithinCircles(&enemy->waypoints.items[AT(short, enemy, 684)], (Other *)&enemy->model->position,
                                     0x50000, 0x50000);
  if (has_arrived != 0) {
    enemy->current_waypoint = AT(short, enemy, 684);
    Vec3_Copy(&waypoint, &enemy->waypoints.items[enemy->current_waypoint]);
    waypoint.y = (int)enemy->model->position_y;
    VCALL(enemy->model, MODEL_SET_POSITION)(enemy->model, &waypoint);
    Vec3_Copy(enemy->position, &waypoint);
    AT(unsigned char, enemy, 765) = (signed char)(AT(unsigned char, enemy, 765) + 1);
    has_arrived = 1;
  }
  return has_arrived;
}

// Works out a route for an enemy to walk to a spot.
int Enemy_BuildPathTo(Enemy *enemy, Vec3 *destination) {
  Vec3 last_waypoint;
  Vec3 goal;
  Vec3List *path;
  SectorSlot *start_sector_entry;
  Sector *start_sector;
  SectorSlot *end_sector_entry;
  Sector *end_sector;
  AnyData *end_node;
  int is_blocked;

  enemy->path.count = 0;
  path = &enemy->path;
  if (Entity_CanSeePoint((int *)enemy, destination) != 0) {
    Vec3List_Append(path, destination);
  } else {
    if (enemy->sector_index == -1) {
      return 0;
    }
    start_sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[enemy->sector_index];
    start_sector = start_sector_entry->sector;
    enemy->start_node =
        (AnyData *)Pathfinder_FindNearestNodeInArea(GetApp()->game->level->pathfinder, (int *)enemy, start_sector);
    end_sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[enemy->sector_index];
    end_sector = end_sector_entry->sector;
    end_node = (AnyData *)Pathfinder_FindNearestNodeInArea(GetApp()->game->level->pathfinder, (int *)enemy, end_sector);
    Pathfinder_FindPath(GetApp()->game->level->pathfinder, (int)enemy->start_node, (int)end_node);
    Pathfinder_BuildWaypoints(GetApp()->game->level->pathfinder, (Waypoints *)path);
    is_blocked = 0;
    if (enemy->path.count != 0) {
      Vec3_Copy(&last_waypoint, &enemy->path.items[enemy->path.count - 1]);
      goal.x = destination->x;
      goal.y = destination->y;
      goal.z = destination->z;
      if (CollisionWorld_TraceSight(GetApp()->game->level->collision, &last_waypoint, &goal, (Entity *)enemy, 5)
              ->kind != 1) {
        is_blocked = 1;
      }
      if (is_blocked == 0) {
        enemy->path_index = 0;
        goto done;
      }
    }
    Vec3List_Append(path, destination);
    enemy->path_index = 0;
  }
  enemy->path_index = 0;
done:;
  return 0;
}

// True when the target is very close, or in range and in front.
int Enemy_CanNotice(Enemy6 *enemy, Target7 *target, int *range_in_out, int min_angle, int max_angle, int near_range) {
  Vec3 delta;
  Vec3 direction;
  Vec3 facing;
  int near_distance;
  int far_distance;
  int distance_squared;
  Vec3 *facing_source;
  CameraNode *angle;

  Vec3_Subtract(&delta, enemy->offset, target->offset);
  near_distance = near_range >> 16;
  direction.x = delta.x;
  direction.y = delta.y;
  direction.z = delta.z;
  delta.x >>= 16;
  delta.y >>= 16;
  delta.z >>= 16;
  far_distance = *range_in_out >> 16;
  *range_in_out = far_distance;
  distance_squared = delta.z * delta.z + (delta.y * delta.y + delta.x * delta.x);
  if (near_distance * near_distance >= distance_squared) {
    *range_in_out = near_distance;
    return 1;
  }
  if (far_distance * far_distance >= distance_squared) {
    direction.y = 0;
    Vec3_Normalize(&direction);
    facing_source = enemy->facing_source;
    facing.x = facing_source->x;
    facing.y = facing_source->y;
    facing.z = facing_source->z;
    facing.y = 0;
    angle = ArcCos((int)Vec3_Dot(&facing, &direction));
    if ((int)angle >= min_angle && (int)angle <= max_angle) {
      *range_in_out = near_distance;
      return 1;
    }
  }
  return 0;
}

int Enemy_CanReachPathPoint(Entity *enemy) {
  short point_index;
  Vec3 *points;
  TraceHit *hit;

  point_index = AT(short, enemy, 716);
  points = (Vec3 *)enemy->path_points.unknown_4;
  hit = CollisionWorld_TraceSight(GetApp()->game->level->collision, enemy->position, &points[point_index], enemy, 5);
  if (1 < hit->kind) {
    return 0;
  }
  return 1 - hit->kind;
}

int Enemy_CanSeePlayer(Watcher *watcher) {
  Vec3 player_eye;
  Vec3 own_position;
  Vec3 to_player;
  Vec3 facing;
  App *app;
  char *camera_x;
  Vec3 *eye_offset;
  int offset_x;
  int offset_y;
  char *camera_y;
  int facing_dot;
  Watcher *self;

  app = GetApp();
  camera_x = (char *)app->game->level->camera->position.x;
  eye_offset = &app->game->level->camera->eye_offset;
  offset_x = eye_offset->x;
  offset_y = eye_offset->y;
  camera_y = (char *)app->game->level->camera->position.y;
  player_eye.z = app->game->level->camera->position.z + eye_offset->z;
  player_eye.x = (int)&camera_x[offset_x];
  player_eye.y = (int)&camera_y[offset_y];
  self = watcher;
  VCALL(self, 28)(&own_position, self);
  if ((int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &player_eye,
                                    &own_position) < 0x280000) {
    Vec3_Subtract(&to_player, &own_position, &player_eye);
    to_player.x >>= 2;
    to_player.y = 0;
    to_player.z >>= 2;
    Vec3_Normalize(&to_player);
    Entity_GetFacing(&facing, watcher->unknown_144);
    facing.x >>= 2;
    facing.y = 0;
    facing.z >>= 2;
    Vec3_Normalize(&facing);
    facing_dot = (int)Vec3_Dot(&facing, &to_player);
    if (facing_dot > 0 && (int)ArcCos(facing_dot) >> 16 <= 15 &&
        CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree, &player_eye,
                                    (Target3 *)watcher) != 0) {
      return 1;
    }
  }
  return 0;
}

int Enemy_CanSeePlayer2(Enemy *enemy) {
  View3 *view;

  if (Enemy_IsOutOfFiringRange((Enemy12 *)enemy) == 0) {
    view = (View3 *)&enemy->position;
    if (CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, view->offset, view->target) != 0) {
      return 1;
    }
  }
  return 0;
}

// Decides whether an enemy can see whoever it is after.
int Enemy_CanSeeTarget(Enemy *enemy) {
  int sight_range;
  Vec3 from;
  Vec3 eye_position;
  Vec3 target_position;
  unsigned char behaviour;
  signed char is_short_sighted;
  short waypoint_count;
  unsigned short exact_waypoint_count;
  Entity *target;
  int is_too_high;
  SightInfo *sight_info;
  int hearing_range;
  TraceHit *trace;
  Entity *seen_entity;
  Entity *wanted_target;
  Enemy *object;
  Enemy *viewer;

  sight_range = 0x10000000;
  behaviour = *(signed char *)&enemy->behaviour;
  is_short_sighted = behaviour == 5;
  if (behaviour != 5) {
    is_short_sighted = behaviour == 9;
    if (behaviour != 9) {
      is_short_sighted = behaviour == 10;
      if (behaviour != 10) {
        goto ranges_chosen;
      }
    }
  }
  sight_range = 0x320000;
ranges_chosen:;
  waypoint_count = enemy->waypoint_count;
  hearing_range = 0xfa00000;
  if (is_short_sighted) {
    hearing_range = 0x320000;
  }
  if (waypoint_count <= 1) {
    sight_range = 0x320000;
    hearing_range = 0x320000;
    if (behaviour == 10) {
      exact_waypoint_count = enemy->waypoint_count;
      if (exact_waypoint_count == 1) {
        sight_range = 0x640000;
        hearing_range = 0x640000;
      }
    }
  }
  target = enemy->target;
  if (behaviour == 8) {
    sight_range = 0x140000;
    hearing_range = 0x140000;
  }
  if (target == NULL) {
    enemy->target = enemy->player_2;
  }
  object = enemy;
  VCALL(object, ENTITY_GET_POSITION)(&eye_position, object);
  VCALL(enemy->target, ENTITY_GET_POSITION)(&target_position, enemy->target);
  Vec3_Subtract(&from, &eye_position, &target_position);
  if (from.y > 0xc0000) {
    is_too_high = 1;
  } else {
    is_too_high = 0;
  }
  if (AbsInt(is_too_high) != 0) {
    sight_info = (SightInfo *)&enemy->distance_to_target;
    sight_info->unknown_0 = 0x10000000;
    sight_info->unknown_10 = 0;
    return 0;
  }
  target_position.x = hearing_range;
  if (Enemy_CanNotice((Enemy6 *)enemy, (Target7 *)enemy->target, &sight_range, 0xa00000, 0xf00000, target_position.x) ==
      0) {
    enemy->can_see_target = 0;
    enemy->distance_to_target = 0x10000000;
  } else {
    viewer = enemy;
    VCALL(viewer, ENTITY_GET_POSITION)(&from, viewer);
    from.y += 0x60000;
    VCALL(enemy->target, ENTITY_GET_POSITION)(&eye_position, enemy->target);
    eye_position.y += 0x60000;
    trace = CollisionWorld_TraceSight(GetApp()->game->level->collision, &from, &eye_position, (Entity *)enemy, 5);
    enemy->can_see_target = 0;
    switch (trace->kind) {
    case 2:
      seen_entity = trace->entity;
      wanted_target = enemy->target;
      if (seen_entity != wanted_target) {
        break;
      }
    case 0:
      enemy->can_see_target = 1;
      break;
    }
    Enemy_UpdateTargetDistance(enemy);
  }
  return enemy->can_see_target;
}

int Enemy_CanSeeTarget2(Enemy2 *enemy) {
  Vec3 own_position;
  Vec3 target_position;
  Vec3 temp;
  int is_inside;
  Enemy2 *enemy_object;

  enemy_object = enemy;
  VCALL(enemy_object, ENTITY_GET_POSITION)(&own_position, enemy_object);
  target_position.x = 0;
  target_position.y = 0;
  target_position.z = 0;
  if (enemy->unknown_149 != 2) {
    enemy->target = enemy->player;
  } else {
    SecurityDevice_ChooseTarget(enemy);
    if (enemy->target == NULL) {
      enemy->sees_target = 0;
      return 0;
    }
  }
  VCALL(enemy->target, ENTITY_GET_POSITION)(&temp, enemy->target);
  Vec3_Copy(&target_position, &temp);
  if ((enemy->unknown_15c != 0 && enemy->target->is_active == 0) || Enemy_IsFacingTarget(enemy) == 0) {
    return 0;
  }
  if (target_position.x >= enemy->territory.bounds && target_position.x <= enemy->territory.unknown_6c &&
      target_position.y >= enemy->territory.unknown_64 && target_position.y <= enemy->territory.unknown_70 &&
      target_position.z >= enemy->territory.unknown_68 && target_position.z <= enemy->territory.unknown_74) {
    is_inside = 1;
  } else {
    is_inside = 0;
  }
  if (is_inside != 0) {
    own_position.y += 0x30000;
    enemy->sees_target = CollisionMap_HasLineOfSight((CollisionMap *)GetApp()->game->level->collision->tree,
                                                     &own_position, (Target3 *)enemy->target);
  }
  return enemy->sees_target;
}

int Enemy_CanShootPlayer(Enemy *enemy) {
  Vec3 eye_position;
  Vec3 *position;
  int y;

  position = enemy->position;
  eye_position.x = position->x;
  y = position->y;
  eye_position.y = y;
  eye_position.z = position->z;
  eye_position.y = y + enemy->height;
  if (enemy->shot_cooldown <= 0 &&
      CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, &eye_position, (Target3 *)enemy->player) != 0) {
    return 1;
  }
  return 0;
}

int Enemy_CatchFire(Enemy *enemy) {
  Vec3 position;
  MethodOffsets *methods;
  int method_offset;
  Enemy *enemy_object;

  enemy->is_stunned = 0;
  if (enemy->unknown_364 == 0) {
    methods = enemy->methods;
    method_offset = methods->method_offset_3;
    ((Function)(method_offset + (int)methods))(enemy);
  }
  enemy_object = enemy;
  VCALL(enemy_object, ENTITY_GET_POSITION)(&position, enemy_object);
  enemy->unknown_38c = 6;
  position.y += 16384;
  Effects_Add(GetApp()->game->level->effects, 16, &position, 6, NULL);
  return 0;
}

int Enemy_ChargeForward(Enemy *enemy) {
  AnimatedModel_MoveForward(enemy->model, 0x30000);
  return 1;
}

int Enemy_ChaseForAWhile(Entity *enemy) {
  if (enemy->unknown_2dc >= 1) {
    if (AnimatedModel_GetAnimationSlot(enemy->model) != 12) {
      AnimatedModel_PlayAnimationSlot(enemy->model, 12, 1);
    }
    Entity_FindPathTo(enemy, enemy->target->unknown_0);
  } else {
    StateMachine_ChangeState(enemy->state_machine, 1);
    enemy->sprite_sheet = (SpriteSheet *)20;
  }
  return 0;
}

// Says whether the enemy can keep moving toward its target, and works out how far to push back if not.
int Enemy_CheckTargetAhead(Enemy4 *enemy, Entity *target, int distance_override) {
  Vec3 to_target;
  Vec3 difference;
  Vec3 center;
  Vec3 facing_origin;
  int target_distance;
  int angle;
  int enemy_radius;
  int target_radius;
  int overlap;
  Vec3 *velocity;
  int scale;
  int push_scale;
  Enemy4 *self_enemy;

  to_target.x = 0;
  to_target.y = 0;
  to_target.z = 0;
  if (target != NULL) {
    Vec3_Subtract(&difference, target->position, enemy->offset);
    Vec3_Copy(&to_target, &difference);
    to_target.y = 0;
    target_distance = Vec3_Length(&to_target);
    Vec3_Normalize(&to_target);
    self_enemy = enemy;
    VCALL(self_enemy, ENTITY_GET_POSITION)(&center, self_enemy);
    facing_origin.x = enemy->unknown_48;
    facing_origin.y = enemy->unknown_4c;
    facing_origin.z = enemy->unknown_50;
    Vec3_Subtract(&difference, &center, &facing_origin);
    Vec3_Normalize(&difference);
    angle = (int)ArcCos((int)Vec3_Dot(&difference, &to_target)) >> 16;
    if (angle < 0) {
      angle = -angle;
    }
    if (angle < 45) {
      return 1;
    }
    if (distance_override == -1) {
      enemy_radius = enemy->enemy_radius;
      target_radius = target->radius;
      overlap = enemy_radius + target_radius - target_distance;
    } else {
      overlap = distance_override - target_distance;
    }
    velocity = enemy->velocity;
    if (overlap < 0) {
      Vec3_Copy(&enemy->offset_2, velocity);
      scale = overlap >> 6;
      enemy->offset_2.x = (scale * (enemy->offset_2.x >> 6) >> 10) * 64;
      enemy->offset_2.z = (scale * (enemy->offset_2.z >> 6) >> 10) * 64;
      return 1;
    }
    Vec3_Copy(&enemy->offset_2, velocity);
    push_scale = overlap >> 6;
    enemy->offset_2.x = (push_scale * (enemy->offset_2.x >> 6) >> 10) * 64;
    enemy->offset_2.z = (push_scale * (enemy->offset_2.z >> 6) >> 10) * 64;
  }
  return 0;
}

int Enemy_ComputeAimDirection(Enemy *enemy) {
  Vec3 bone_position;
  Vec3 target_position;
  Vec3 direction;
  Vec3 scaled;
  int difference[3];

  bone_position.x = AnimatedModel_GetBone(enemy->model, 10)->world_x;
  bone_position.y = AnimatedModel_GetBone(enemy->model, 10)->world_y;
  bone_position.z = AnimatedModel_GetBone(enemy->model, 10)->world_z;
  VCALL(enemy->player_4, ENTITY_GET_POSITION)(difference, enemy->player_4);
  Vec3_Copy(&target_position, (Vec3 *)difference);
  Vec3_Subtract((Vec3 *)difference, &target_position, &bone_position);
  Vec3_Copy(&direction, (Vec3 *)difference);
  Vec3_Copy(&scaled, &direction);
  scaled.x = (int)(scaled.x + ((unsigned int)(scaled.x >> 31) >> 29)) >> 3;
  scaled.y = (int)(scaled.y + ((unsigned int)(scaled.y >> 31) >> 29)) >> 3;
  scaled.z = (int)(scaled.z + ((unsigned int)(scaled.z >> 31) >> 29)) >> 3;
  Vec3_Normalize(&direction);
  return 0;
}

Enemy *Enemy_Electrocute(Enemy11 *enemy) {
  Vec3 origin;
  App *app;
  Effects *effects;

  app = GetApp();
  VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 11);
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  Effects_Add(effects, 17, &origin, 1, (OwnerObject *)enemy);
  return AnimatedModel_PlayAnimationSlot(enemy->animated_model, 2, 0);
}

int Enemy_FaceAlongModel(Enemy *enemy) {
  Vec3 bone_position;
  Vec3 position;
  int direction[3];
  Enemy *located_enemy;

  bone_position.x = AnimatedModel_GetBone(enemy->is_visible, 0)->world_x;
  bone_position.y = AnimatedModel_GetBone(enemy->is_visible, 0)->world_y;
  bone_position.z = AnimatedModel_GetBone(enemy->is_visible, 0)->world_z;
  located_enemy = enemy;
  VCALL(located_enemy, ENTITY_GET_POSITION)(&position, located_enemy);
  Vec3_Subtract((Vec3 *)direction, &bone_position, &position);
  Vec3_Copy(enemy->facing, (Vec3 *)direction);
  Vec3_Normalize(enemy->facing);
  return 0;
}

// Turns an enemy until it finds a clear way that still leads toward its target.
int Enemy_FaceOpenDirection(Entity *enemy) {
  Vec3 to_target;
  Vec3 position;
  Vec3 direction;
  Vec3 facing;
  int zero;
  CameraNode *start_angle;
  int turn;
  int is_toward;

  Vec3_Subtract(&position, (Vec3 *)enemy->target->unknown_68, enemy->position);
  Vec3_Copy(&to_target, &position);
  zero = 0;
  Vec3_Normalize(&to_target);
  if (CollisionWorld_TraceSight(GetApp()->game->level->collision, enemy->position, (Vec3 *)enemy->target->unknown_68,
                                enemy, 5)
          ->kind != 0) {
    start_angle = enemy->model->yaw;
    Vec3_Copy(&position, enemy->position);
    turn = 0;
    do {
      Vec3_Copy(&position, enemy->position);
      AnimatedModel_SetYaw2(enemy->model, (CameraNode *)((int)start_angle + turn * 65536));
      AnimatedModel_GetForward(&direction, enemy->model);
      if ((int)Vec3_Dot(&direction, &to_target) > 0) {
        is_toward = 1;
      } else {
        is_toward = 0;
      }
      if (is_toward != 0) {
        Entity_GetFacing(&facing, enemy);
        position.x += (15360 * (facing.x >> 6) >> 10) * 64;
        Entity_GetFacing(&facing, enemy);
        position.z += (15360 * (facing.z >> 6) >> 10) * 64;
        if (CollisionWorld_TraceSight(GetApp()->game->level->collision, enemy->position, &position, enemy, 5)->kind ==
            0) {
          AnimatedModel_GetForward(&facing, enemy->model);
          Vec3_Copy(&to_target, &facing);
          break;
        }
      }
      turn += 20;
    } while (turn <= 360);
  }
  AnimatedModel_FaceDirection(enemy->model, &to_target);
  if (AT(int, enemy->model, 1264) != 3) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 3, 1);
  }
  enemy->zero = zero;
  return 1;
}

int Enemy_FacePathPoint(Enemy10 *enemy) {
  int difference[3];
  Vec3 *direction;
  Vec3 *target_point;
  short point_index;
  unsigned short old_index;

  enemy->unknown_74 = 1;
  if (AnimatedModel_GetAnimationSlot(enemy->animated_model) != 8) {
    AnimatedModel_PlayAnimationSlot(enemy->animated_model, 8, 1);
  }
  direction = &enemy->direction;
  do {
    target_point = enemy->target_point;
    if (enemy->point_index < enemy->unknown_1b4) {
      point_index = enemy->point_index;
      target_point = &target_point[point_index];
    }
    Vec3_Subtract((Vec3 *)difference, target_point, (Vec3 *)&enemy->animated_model->position);
    Vec3_Copy(direction, (Vec3 *)difference);
    if (Vector_GetLengthSquared(direction) != 0) {
      continue;
    }
    old_index = enemy->point_index;
    enemy->point_index = old_index + 1;
  } while (Vector_GetLengthSquared(direction) == 0);
  AnimatedModel_FaceDirection(enemy->animated_model, direction);
  return 1;
}

int Enemy_FindFleePoint(Entity *enemy) {
  int i;
  Vec3 *points;
  Vec3 *far_points;
  signed char direction;

  if (enemy->patrol_point_count > 3) {
    for (i = 0; enemy->patrol_point_count - 1 > i && enemy->patrol_index != i; i = (i + 1) & 255) {
      points = (Vec3 *)enemy->path_points.unknown_4;
      if (CollisionWorld_TraceSight(GetApp()->game->level->collision, enemy->position, &points[i], enemy, 5)->kind ==
          0) {
        far_points = (Vec3 *)enemy->path_points.unknown_4;
        if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, (Vec3 *)enemy->target->unknown_68,
                                            &far_points[i]) > 0x280000) {
          enemy->next_patrol_index = (signed char)i;
          if (i >= enemy->patrol_index) {
            direction = 0;
          } else {
            direction = 1;
          }
          enemy->patrol_direction = direction;
          return 1;
        }
      }
    }
  }
  return 0;
}

int Enemy_FindHiddenPathPoint(Entity *enemy) {
  int i;
  Vec3 *points;
  signed char direction;

  if (enemy->patrol_point_count > 3) {
    for (i = 0; enemy->patrol_point_count - 1 > i && enemy->patrol_index != i; i = (i + 1) & 255) {
      points = (Vec3 *)enemy->path_points.unknown_4;
      if (CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, &points[i], enemy->target) == 0) {
        enemy->next_patrol_index = (signed char)i;
        if (i >= enemy->patrol_index) {
          direction = 0;
        } else {
          direction = 1;
        }
        enemy->patrol_direction = direction;
        return 1;
      }
    }
  }
  return 0;
}

void Enemy_FindVent(Enemy *enemy) {
  Vec3 marker_position;
  int position_values[3];
  int found;
  SectorSlot *own_sector_entry;
  Sector *own_sector;
  unsigned int own_count;
  unsigned int i;
  Match *item;
  unsigned char marker_kind;
  Match *match;
  Match *match_again;
  unsigned int level_index;
  unsigned int sector_index;
  SectorSlot *sector_entry;
  Sector *sector;
  unsigned int count;
  unsigned int k;
  Match *other_item;
  Match *other_kind_item;
  unsigned char other_marker_kind;
  Match *other_match;
  Match *other_match_again;
  Group *level_entry;
  Area *level_sector;
  unsigned int level_count;
  unsigned int j;
  GroupEntry *level_item;
  GroupEntry *level_kind_item;
  unsigned char level_marker_kind;
  GroupEntry *level_match;
  GroupEntry *level_match_again;

  enemy->vent = NULL;
  found = 0;
  if (enemy->sector_index != -1) {
    own_sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[enemy->sector_index];
    own_sector = own_sector_entry->sector;
    own_count = own_sector->entities_2.count;
    for (i = 0; own_count > i; i++) {
      item = (Match *)&own_sector->entities_2.items[i];
      if (item->entity->type == 25) {
        marker_kind = *(signed char *)&item->entity->unknown_17c;
        if (marker_kind == 43) {
          match = (Match *)&own_sector->entities_2.items[i];
          enemy->vent = match->entity;
          match_again = (Match *)&own_sector->entities_2.items[i];
          VCALL(match_again->entity, ENTITY_GET_POSITION)(position_values, match_again->entity);
          Vec3_Copy(&marker_position, (Vec3 *)position_values);
          Enemy_SetVentApproach(enemy);
          return;
        }
      }
    }
    if (0) {
      Enemy_SetVentApproach(enemy);
      goto done;
    }
  }
  level_index = 0;
  while (*(unsigned int *)&GetApp()->game->water_sectors.count > level_index) {
    level_entry = (Group *)&GetApp()->game->water_sectors.items[level_index];
    level_sector = level_entry->area;
    if (found == 0) {
      level_count = *(int *)&level_sector->entity_count;
      for (j = 0; level_count > j; j++) {
        level_item = (GroupEntry *)&level_sector->entities[j];
        if (level_item->entity->type == 25) {
          level_kind_item = (GroupEntry *)&level_sector->entities[j];
          level_marker_kind = *(signed char *)&level_kind_item->entity->unknown_17c;
          if (level_marker_kind == 43) {
            level_match = (GroupEntry *)&level_sector->entities[j];
            enemy->vent = level_match->entity;
            level_match_again = (GroupEntry *)&level_sector->entities[j];
            VCALL(level_match_again->entity, ENTITY_GET_POSITION)(position_values, level_match_again->entity);
            Vec3_Copy(&marker_position, (Vec3 *)position_values);
            found = 1;
            break;
          }
        }
      }
      level_index++;
      continue;
    }
    Enemy_SetVentApproach(enemy);
  done:;
    return;
  }
  if (found == 0) {
    sector_index = 0;
    while (*(unsigned int *)&GetApp()->game->sectors.count > sector_index) {
      sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[sector_index];
      sector = sector_entry->sector;
      if (found == 0) {
        count = sector->entities_2.count;
        for (k = 0; count > k; k++) {
          other_item = (Match *)&sector->entities_2.items[k];
          if (other_item->entity->type == 25) {
            other_kind_item = (Match *)&sector->entities_2.items[k];
            other_marker_kind = *(signed char *)&other_kind_item->entity->unknown_17c;
            if (other_marker_kind == 43) {
              other_match = (Match *)&sector->entities_2.items[k];
              enemy->vent = other_match->entity;
              other_match_again = (Match *)&sector->entities_2.items[k];
              VCALL(other_match_again->entity, ENTITY_GET_POSITION)(position_values, other_match_again->entity);
              Vec3_Copy(&marker_position, (Vec3 *)position_values);
              found = 1;
              break;
            }
          }
        }
        sector_index++;
        continue;
      }
      Enemy_SetVentApproach(enemy);
      return;
    }
    if (found == 0) {
      return;
    }
  }
  Enemy_SetVentApproach(enemy);
}

int Enemy_FireDeathTrigger(Entity *enemy) {
  BrewHelpers *helpers;
  Game *game;
  char *trigger_name;
  Entity *trigger;

  helpers = GET_HELPER();
  if (GetApp()->game->level->difficulty_step >= 3) {
    Game_SetPauseOverride(helpers->GetAppInstance()->game);
    game = GetApp()->game;
    trigger_name = "zTRIGGER_28";
  } else {
    game = helpers->GetAppInstance()->game;
    trigger_name = "zTRIGGER_27";
  }
  trigger = Game_FindEntityByName(game, trigger_name);
  if (trigger != NULL) {
    SendEntityEvent(GetApp()->game->dispatcher, enemy, trigger, 0, 38, NULL);
  }
  return 0;
}

// A splicer shoots at its target and then waits before the next shot.
int Enemy_FireGun(Enemy *enemy) {
  Vec3 muzzle;
  Vec3 aim_point;
  char damage[4];
  int effect_size[2];
  PlayerView2 *player;
  BrewHelpers *helpers;
  App *app;
  App *app2;
  TraceHit *trace;
  Effects *effects;
  unsigned short shots;
  BrewHelpers *helpers2;
  int dispatcher;
  short gun_damage;

  muzzle.x = AnimatedModel_GetBone(enemy->model, 16)->world_x;
  muzzle.y = AnimatedModel_GetBone(enemy->model, 16)->world_y;
  muzzle.z = AnimatedModel_GetBone(enemy->model, 16)->world_z;
  if (enemy->aim_target == NULL || enemy->aim_target->is_dead != 0) {
    player = enemy->player;
    enemy->aim_target = player;
    if (player->is_dead != 0) {
      return player->is_dead;
    }
  }
  Vec3_Copy(&aim_point, enemy->aim_target->position);
  aim_point.y += enemy->aim_target->eye_height;
  if (AT(int, enemy->model, 1264) == 5) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 1, 0);
  }
  if (enemy->aim_target == enemy->player) {
    Enemy_AnnounceOnce(enemy, enemy->player);
  }
  helpers = GET_HELPER();
  if (enemy->gun_type == 0) {
    app = helpers->GetAppInstance();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 51);
  } else {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 55);
  }
  trace = CollisionMap_TraceShot((CollisionMap *)GetApp()->game->level->collision->tree, &muzzle, &aim_point,
                                 (Entity *)enemy, 0);
  effects = GetApp()->game->level->effects;
  *effect_size = 16;
  effect_size[1] = 16;
  *(int *)damage = 16;
  Effects_Add(effects, 11, (Vec3 *)effect_size, 2, (OwnerObject *)enemy);
  shots = enemy->shots_in_burst;
  enemy->shots_in_burst = shots + 1;
  if (trace->kind == 2) {
    helpers2 = GET_HELPER();
    if (enemy->gun_type == 0) {
      gun_damage = helpers2->GetAppInstance()->game->level->values->splicer_pistol_damage;
    } else {
      gun_damage = helpers2->GetAppInstance()->game->level->values->splicer_machine_gun_damage;
    }
    *(short *)damage = gun_damage;
    if ((int)trace->entity == (int)enemy->aim_target) {
      dispatcher = GetApp()->game->dispatcher;
      *effect_size = (int)damage;
      SendEntityEvent(dispatcher, (Entity *)enemy, trace->entity, 0, 17, (char *)*effect_size);
    }
    if (enemy->shots_in_burst <= AT(short, enemy, 792) - 1) {
      enemy->shot_cooldown = 10;
    } else {
      enemy->shot_cooldown = 15;
      enemy->shots_in_burst = 0;
    }
  } else if ((short)(shots + 1) <= AT(short, enemy, 792) - 1) {
    enemy->shot_cooldown = 10;
  } else {
    enemy->shot_cooldown = 15;
    enemy->shots_in_burst = 0;
  }
  enemy->patience = *(unsigned short *)&enemy->patience - 5;
  return (int)&enemy->velocity.z;
}

int Enemy_FollowPath(Enemy *enemy) {
  Vec3 position;
  Vec3 difference;
  Vec3 new_position;
  Vec3 *current;
  long long x_product;
  long long y_product;
  long long z_product;
  long long z_squared;
  long long y_squared;
  long long x_squared;

  if ((unsigned int)enemy->path.count < 1) {
    return 1;
  }
  current = enemy->position;
  position.x = current->x;
  position.y = current->y;
  position.z = current->z;
  Vec3_Subtract(&difference, enemy->path.items, &position);
  Vec3_Copy(&enemy->move_direction, &difference);
  x_product = ((long long)enemy->move_direction.x >> 1) * ((long long)enemy->move_direction.x >> 1);
  x_squared = x_product >> 14;
  y_product = ((long long)enemy->move_direction.y >> 1) * ((long long)enemy->move_direction.y >> 1);
  y_squared = y_product >> 14;
  z_product = ((long long)enemy->move_direction.z >> 1) * ((long long)enemy->move_direction.z >> 1);
  z_squared = z_product >> 14;
  enemy->distance_squared_low = (int)z_squared + ((int)y_squared + (int)x_squared);
  enemy->distance_squared_high =
      ((int)(x_product >> 32) >> 14) + ((int)(y_product >> 32) >> 14) +
      ((unsigned int)((int)y_squared + (int)x_squared) < (unsigned int)y_squared) + ((int)(z_product >> 32) >> 14) +
      ((unsigned int)((int)z_squared + ((int)y_squared + (int)x_squared)) < (unsigned int)z_squared);
  if (z_squared + (y_squared + x_squared) >= (long long)(enemy->radius + enemy->move_speed)) {
    Vec3_Normalize(&enemy->move_direction);
    Vec3_Normalize(&enemy->move_direction);
    Vec3_Normalize(&enemy->velocity);
    Vec3_Normalize(&enemy->velocity);
    Vec3_Scale(&difference, &enemy->move_direction, enemy->move_speed);
    Vec3_Add(&new_position, &difference, enemy->position);
    Vec3_Copy(enemy->position, &new_position);
    return 0;
  }
  Vec3List_RemoveAt((Vec3List2 *)&enemy->path, 0);
  return 1;
}

// Runs straight at the target when it can, otherwise follows the patrol points toward it.
int Enemy_FollowPathToTarget(int enemy) {
  Eye eye;
  Best best;
  int offset[2];
  Vec3 step;
  CollisionWorld *collision;
  TraceHit *sight;
  int direction;
  AnimatedModel *model;
  short point_count;
  int index;
  int own_point;
  int target_point;
  Vec3 *points;
  Vec3 *heading;
  short next_point;
  Vec3 *route;
  int route_index;
  Vec3 *delta;
  Vec3 *candidates;
  LevelView *own_distance;
  CollisionWorld *point_collision;
  TraceHit *point_sight;
  Vec3 *target_candidates;
  LevelView *target_distance;
  Vec3 *sight_points;
  CollisionWorld *target_collision;
  TraceHit *target_sight;
  short new_point;

  Vec3_Copy((Vec3 *)&eye, (Vec3 *)AT(int, enemy, 104));
  eye.unknown_4 += AT(int, enemy, 144);
  AT(int, enemy, 768) = 0;
  collision = GetApp()->game->level->collision;
  step.x = 5;
  sight = CollisionWorld_TraceSight(collision, (Vec3 *)AT(int, enemy, 104), (Vec3 *)AT(int, AT(int, enemy, 700), 104),
                                    (Entity *)enemy, step.x);
  direction = enemy + 688;
  if (sight->kind != 0) {
    if (sight->kind == 2) {
      if ((int)sight->entity != AT(int, enemy, 700)) {
      use_path:;
        point_count = AT(short, enemy, 442);
        eye.unknown_10 = enemy + 772;
        if (point_count > 4) {
          best.level_view_2 = (LevelView *)0xc80000;
          best.level_view = (LevelView *)0x12c0000;
          index = 0;
          own_point = -1;
          target_point = -1;
          for (; AT(short, enemy, 442) > index; index = (short)(index + 1)) {
            candidates = (Vec3 *)AT(int, enemy, 448);
            own_distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, &candidates[index],
                                                      (Vec3 *)AT(int, enemy, 104));
            best.offset = (Vec3 *)(AT(int, enemy, 448) + index * 12);
            point_collision = GetApp()->game->level->collision;
            step.x = 5;
            point_sight = CollisionWorld_TraceSight(point_collision, (Vec3 *)AT(int, enemy, 104), best.offset,
                                                    (Entity *)enemy, step.x);
            if ((int)own_distance <= (int)best.level_view_2 && (point_sight->kind == 0 || point_sight->kind == 3)) {
              best.level_view_2 = own_distance;
              own_point = index;
            }
            target_candidates = (Vec3 *)AT(int, enemy, 448);
            target_distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, &target_candidates[index],
                                                         (Vec3 *)AT(int, AT(int, enemy, 700), 104));
            sight_points = (Vec3 *)AT(int, enemy, 448);
            target_collision = GetApp()->game->level->collision;
            step.x = 5;
            target_sight =
                CollisionWorld_TraceSight(target_collision, &sight_points[index],
                                          (Vec3 *)AT(int, AT(int, enemy, 700), 104), (Entity *)enemy, step.x);
            if ((int)target_distance <= (int)best.level_view) {
              if (target_sight->kind != 0) {
                if (target_sight->kind == 2) {
                  if ((int)target_sight->entity != AT(int, enemy, 700)) {
                    goto next_point_candidate;
                  }
                } else if (target_sight->kind != 3) {
                  goto next_point_candidate;
                }
              }
              best.level_view = target_distance;
              target_point = index;
            }
          next_point_candidate:;
          }
          if (own_point != -1 && target_point != -1) {
            AT(int, enemy, 768) = 1;
            if (AT(int, AT(int, enemy, 552), 1264) != 4) {
              AnimatedModel_PlayAnimationSlot((AnimatedModel *)AT(int, enemy, 552), 4, 1);
            }
            if (target_point <= own_point) {
              AT(unsigned char, enemy, 766) = 1;
            } else {
              AT(unsigned char, enemy, 766) = 0;
            }
            points = (Vec3 *)AT(int, enemy, 448);
            eye.unknown_c = own_point * 3;
            heading = (Vec3 *)(enemy + 796);
            if (Vec3_IsWithinCircles(&points[own_point], (Other *)(AT(int, enemy, 552) + 68), 0x50000, 0x50000) == 0) {
              AT(short, enemy, 684) = own_point;
              Vec3_Subtract((Vec3 *)offset, (Vec3 *)(AT(int, enemy, 448) + AT(short, enemy, 684) * 12),
                            (Vec3 *)(AT(int, enemy, 552) + 68));
              delta = (Vec3 *)offset;
              Vec3_Copy((Vec3 *)direction, delta);
            } else {
              Vec3_Copy((Vec3 *)offset, (Vec3 *)AT(int, enemy, 104));
              Vec3_Copy((Vec3 *)AT(int, enemy, 104), (Vec3 *)(AT(int, enemy, 448) + eye.unknown_c * 4));
              AT(int, AT(int, enemy, 104), 4) = offset[1];
              AT(short, enemy, 684) = target_point;
              AT(short, enemy, 440) = own_point;
              if (AT(unsigned short, enemy, 684) != AT(unsigned short, enemy, 440)) {
                AT(short, enemy, 684) = own_point;
              }
              if (AT(unsigned char, enemy, 766) == 0) {
                next_point = AT(short, enemy, 684);
                if (next_point >= AT(short, enemy, 442) - 1) {
                  AT(unsigned char, enemy, 766) = 1;
                step_back:;
                  new_point = (short)((unsigned short)next_point - 1);
                } else {
                step_forward:;
                  new_point = (short)((unsigned short)next_point + 1);
                }
                AT(short, enemy, 684) = new_point;
              } else if (AT(unsigned char, enemy, 766) == 1) {
                next_point = AT(short, enemy, 684);
                if (next_point <= 0) {
                  AT(unsigned char, enemy, 766) = 0;
                  goto step_forward;
                }
                goto step_back;
              }
              if (AT(short, enemy, 684) < AT(short, enemy, 442) && AT(short, enemy, 684) >= 0) {
                route = (Vec3 *)AT(int, enemy, 448);
                if (AbsInt(AT(short, enemy, 684) - own_point) != 1) {
                  route_index = AT(short, enemy, 440);
                } else {
                  route_index = AT(short, enemy, 684);
                }
                Vec3_Subtract(&step, &route[route_index], (Vec3 *)(AT(int, enemy, 552) + 68));
                delta = &step;
                Vec3_Copy((Vec3 *)direction, delta);
              }
            }
            Vec3_Normalize((Vec3 *)direction);
            AnimatedModel_FaceDirection((AnimatedModel *)AT(int, enemy, 552), (Vec3 *)direction);
            Vec3_Copy(heading, (Vec3 *)direction);
          animate:;
            if (AT(int, AT(int, enemy, 552), 1264) != 4) {
              AnimatedModel_PlayAnimationSlot((AnimatedModel *)AT(int, enemy, 552), 4, 1);
            }
            return 1;
          }
          if (CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, (Vec3 *)&eye,
                                          (Target3 *)AT(int, enemy, 700)) != 0) {
            Vec3_Copy((Vec3 *)direction, (Vec3 *)eye.unknown_10);
            AnimatedModel_FaceDirection((AnimatedModel *)AT(int, enemy, 552), (Vec3 *)direction);
            model = (AnimatedModel *)AT(int, enemy, 552);
            if (AT(int, model, 1264) != 4) {
              AnimatedModel_PlayAnimationSlot(model, 4, 1);
            } else {
              return 1;
            }
          }
          goto animate;
        }
        if (CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, (Vec3 *)&eye,
                                        (Target3 *)AT(int, enemy, 700)) != 0) {
          Vec3_Copy((Vec3 *)direction, (Vec3 *)eye.unknown_10);
          AnimatedModel_FaceDirection((AnimatedModel *)AT(int, enemy, 552), (Vec3 *)direction);
          model = (AnimatedModel *)AT(int, enemy, 552);
          if (AT(int, model, 1264) != 4) {
            AnimatedModel_PlayAnimationSlot(model, 4, 1);
          } else {
            return 1;
          }
        }
        goto animate;
      }
    } else if (sight->kind != 3) {
      goto use_path;
    }
  }
  if (10 >= AbsInt(AT(int, AT(int, enemy, 104), 4) - AT(int, AT(int, AT(int, enemy, 700), 104), 4)) >> 16) {
    Vec3_Subtract((Vec3 *)&best, (Vec3 *)AT(int, AT(int, enemy, 700), 104), (Vec3 *)AT(int, enemy, 104));
    Vec3_Copy((Vec3 *)direction, (Vec3 *)&best);
    Vec3_Normalize((Vec3 *)direction);
    AnimatedModel_FaceDirection((AnimatedModel *)AT(int, enemy, 552), (Vec3 *)direction);
    model = (AnimatedModel *)AT(int, enemy, 552);
    if (AT(int, model, 1264) != 4) {
      AnimatedModel_PlayAnimationSlot(model, 4, 1);
      goto animate;
    }
    return 1;
  }
  goto use_path;
}

int Enemy_HasLineOfSight(SightEnemy *enemy) {
  Vec3 eye;
  int is_visible;
  SightEnemy *self_enemy;

  self_enemy = enemy;
  VCALL(self_enemy, ENTITY_GET_POSITION)(&eye, self_enemy);
  eye.y += enemy->unknown_90;
  is_visible = CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, &eye, enemy->target);
  if (is_visible != 0) {
    return 1;
  }
  return 0;
}

int Enemy_HasLostTarget(Enemy2 *enemy) {
  if (Enemy_CanSeeTarget2(enemy) != 0) {
    return 0;
  }
  return 1;
}

int Enemy_HasReachedLastFrame(Enemy *enemy) {
  int current_frame;

  current_frame = AnimatedModel_GetCurrentFrame(enemy->model, 1, 0);
  if (AnimatedModel_GetFrameCount(enemy->model, 1, 0) == current_frame + 1) {
    return 1;
  }
  return 0;
}

int Enemy_HeadToExit(Entity *enemy) {
  if (enemy->unknown_2cc == 5) {
    enemy->is_solid = 0;
  } else {
    Entity_FindPathTo(enemy, enemy->unknown_24c);
    enemy->unknown_2cc = 6;
    Enemy_PlayAnimation((Enemy *)enemy, 15, 0);
    enemy->radius = 0xf0000;
  }
  return 0;
}

int Enemy_HoldSpecialAnimation(Enemy *enemy) {
  if (AT(int, enemy->model, 1264) != 12) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 12, 1);
  }
  return 1;
}

int Enemy_IsAnimationFinished(Enemy *enemy) {
  int is_finished;

  is_finished = AnimatedModel_IsAnimationFinished(enemy->model, 1, 0);
  if (is_finished != 0) {
    return 1;
  }
  return 0;
}

int Enemy_IsFacingTarget(Enemy2 *enemy) {
  Vec3 facing;
  Vec3 target_position;
  Vec3 own_position;
  Vec3 to_target;
  Vec3 *facing_source;
  int facing_z;
  int own_z;
  int target_z;
  int dz;
  int angle;
  Enemy2 *enemy_object;

  facing_source = enemy->facing_source;
  facing.x = facing_source->x;
  facing.y = facing_source->y;
  facing_z = facing_source->z;
  facing.y = 0;
  facing.z = facing_z;
  Vec3_Normalize(&facing);
  VCALL(enemy->target, ENTITY_GET_POSITION)(&target_position, enemy->target);
  enemy_object = enemy;
  VCALL(enemy_object, ENTITY_GET_POSITION)(&own_position, enemy_object);
  own_z = own_position.z;
  target_z = target_position.z;
  to_target.x = target_position.x - own_position.x;
  to_target.y = 0;
  dz = target_z - own_z;
  to_target.z = dz;
  to_target.z = dz >> 2;
  to_target.x >>= 2;
  Vec3_Normalize(&to_target);
  angle = (int)ArcCos((int)Vec3_Dot(&to_target, &facing)) >> 16;
  if (angle > 15) {
    enemy->unknown_2e0 = 0;
    return 0;
  }
  return 1;
}

int Enemy_IsOnLastFrame(Enemy14 *enemy) {
  int frame;

  frame = AnimatedModel_GetCurrentFrame(enemy->animated_model, 1, 0);
  if (AnimatedModel_GetFrameCount(enemy->animated_model, 1, 0) == frame + 1) {
    return 1;
  }
  return 0;
}

// Says whether the player is too near or too far to be shot at.
int Enemy_IsOutOfFiringRange(Enemy12 *enemy) {
  LevelView *distance;

  distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, enemy->offset,
                                        (Vec3 *)enemy->unknown_2bc->unknown_68);
  enemy->level_view = distance;
  if (((int)distance >= 0x280000 || enemy->unknown_270->unknown_8->unknown_b8 == 2) && (int)distance <= 0x3c0000) {
    return 0;
  }
  return 1;
}

int Enemy_IsTargetInSight(int enemy) {
  Vec3 head_position;
  LevelView *distance;
  int can_see;

  distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, (Vec3 *)AT(int, enemy, 104),
                                        (Vec3 *)AT(int, AT(int, enemy, 728), 104));
  AT(int, enemy, 748) = (int)distance;
  AT(int, enemy, 752) = (int)distance >> 31;
  Vec3_Copy(&head_position, (Vec3 *)AT(int, enemy, 104));
  head_position.y += AT(int, enemy, 144);
  if (AT(long long, enemy, 748) < *(const long long *)&sight_range &&
      CollisionWorld_CanSeeEntity(GetApp()->game->level->collision, &head_position, (Target3 *)AT(int, enemy, 728)) !=
          0) {
    can_see = 1;
  } else {
    can_see = 0;
  }
  return can_see;
}

int Enemy_NotifyIfDead(Enemy *enemy) {
  TurretStateMachine *listener;

  if (enemy->unknown_150 <= 0) {
    listener = enemy->turret_state_machine;
    TurretStateMachine_SetState(listener, 6);
  }
  return 0;
}

int Enemy_PathToVent(Enemy *enemy) {
  Vec3List *path;
  Vec3 *destination;

  Enemy_FindVent(enemy);
  path = &enemy->path;
  destination = &enemy->little_sister;
  if (STRCMP(enemy->name, "box_LittleSister") == 0) {
    if (enemy->vent == NULL) {
      return 0;
    }
    enemy->path.count = 0;
  } else {
    if (enemy->vent != NULL) {
      Enemy_BuildPathTo(enemy, destination);
    }
    if (Vec3_Equals(destination, &enemy->path.items[enemy->path.count - 1]) != 0) {
      return 0;
    }
  }
  Vec3List_Append(path, destination);
  return 0;
}

int Enemy_Patrol(Enemy *enemy, int is_loop) {
  Vec3 position;
  Vec3 difference;
  Vec3 new_position;
  Vec3 *current;
  long long x_product;
  long long z_product;
  unsigned int distance_low;
  int x_high;
  int distance_high;
  int reach;
  int reach_high;
  unsigned char is_below;
  Entity *next_index;
  unsigned short step;
  long long z_squared;
  long long x_squared;

  if (enemy->waypoint_count > 1) {
    current = enemy->position;
    position.x = current->x;
    position.y = current->y;
    position.z = current->z;
    Vec3_Subtract(&difference, &enemy->waypoints.items[enemy->current_waypoint], &position);
    Vec3_Copy(&enemy->move_direction, &difference);
    x_product = ((long long)enemy->move_direction.x >> 1) * ((long long)enemy->move_direction.x >> 1);
    x_squared = x_product >> 14;
    difference.z = (int)(x_product >> 32) >> 14;
    z_product = ((long long)enemy->move_direction.z >> 1) * ((long long)enemy->move_direction.z >> 1);
    z_squared = z_product >> 14;
    distance_low = (int)z_squared + (int)x_squared;
    x_high = difference.z;
    enemy->distance_squared_low = distance_low;
    distance_high = x_high + ((int)(z_product >> 32) >> 14) +
                    ((unsigned int)((int)z_squared + (int)x_squared) < (unsigned int)z_squared);
    enemy->distance_squared_high = distance_high;
    reach = enemy->radius + enemy->move_speed;
    reach_high = reach >> 31;
    is_below = distance_low < (unsigned int)reach;
    if (distance_high - (reach_high + is_below) < 0 !=
        (distance_high < reach_high != distance_high - reach_high < 0 !=
         (distance_high - reach_high < is_below != distance_high - reach_high - is_below < 0))) {
      next_index = (Entity *)(*(unsigned short *)&enemy->current_waypoint + enemy->patrol_step);
      enemy->current_waypoint = (int)next_index;
      if (Math_IsInRange(0, enemy->waypoint_count, (Entity *)(short)(int)next_index, (char *)distance_high) == 0) {
        if (is_loop == 0) {
          step = *(short *)&enemy->patrol_step;
          *(short *)&enemy->patrol_step = -step;
        }
        enemy->current_waypoint =
            (short)(*(unsigned short *)&enemy->current_waypoint + enemy->patrol_step) % enemy->waypoint_count;
      }
      return 1;
    }
    enemy->move_direction.y = 0;
    Vec3_Normalize(&enemy->move_direction);
    Vec3_Normalize(&enemy->move_direction);
    Vec3_Normalize(&enemy->velocity);
    Vec3_Normalize(&enemy->velocity);
    Vec3_Scale(&difference, &enemy->move_direction, enemy->move_speed);
    Vec3_Add(&new_position, &difference, enemy->position);
    Vec3_Copy(enemy->position, &new_position);
  }
  return 0;
}

void Enemy_PlaceForCutscene(Enemy3 *enemy) {
  Vec3 position;
  App *app;
  AnimatedModel *model;
  Enemy3 *self_named;
  Enemy3 *self_enemy;
  AnimatedModel *self_model;

  app = GetApp();
  if (app->game->level_number != 0 && app->game->level_number == 1) {
    self_named = enemy;
    if (STRCMP(VCALL(self_named, ENTITY_GET_NAME)(self_named), "box_splicer_cutscene_5") == 0) {
      self_enemy = enemy;
      VCALL(self_enemy, ENTITY_GET_POSITION)(&position, self_enemy);
      position.x = -8912896;
      position.z = -4629520;
      position.y = 0x130000;
      model = enemy->animated_model;
      self_model = model;
      VCALL(self_model, MODEL_SET_ROTATION)(self_model, 0x870000, model->pitch, model->roll, position.x, position.y,
                                            position.z);
      Entity_SetPosition((EntityPosition *)enemy, &position);
      VCALL(enemy->animated_model, MODEL_UPDATE)(enemy->animated_model, 0, 1);
    }
  }
}

Enemy *Enemy_PlayAnimation(Enemy *enemy, int animation, int only_if_new) {
  if (only_if_new != 0 && enemy->animation == animation) {
    return enemy;
  }
  enemy->animation = animation;
  return AnimatedModel_PlayAnimationSlot(enemy->model, animation, 1);
}

Enemy *Enemy_PlayDeath(Enemy *enemy) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;

  helpers = GET_HELPER();
  switch (enemy->unknown_392) {
  case 4:
    app = helpers->GetAppInstance();
    VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 40);
    break;
  case 1:
    app4 = helpers->GetAppInstance();
    VCALL(app4->game->sound, SOUND_PLAY)(app4->game->sound, 37);
    break;
  case 2:
    app3 = helpers->GetAppInstance();
    VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 39);
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 38);
    break;
  }
  return AnimatedModel_PlayAnimationSlot(enemy->model, 6, 0);
}

int Enemy_PlayMovingSound(Enemy *enemy) {
  int moving;
  App *app;

  if (enemy->is_active != 0) {
    moving = enemy->moving;
    if (moving != 0 && GetApp()->game->level->frame % 3 == 0) {
      app = GetApp();
      VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 78);
    }
  }
  return 0;
}

int Enemy_ResumeAfterHit(Enemy *enemy) {
  enemy->unknown_154 = 100;
  AnimatedModel_ResumeAnimation(enemy->is_visible, 1, 0);
  return 0;
}

void Enemy_ResumeAnimation(Enemy *enemy) {
  AnimatedModel_ResumeAnimation(enemy->is_visible, 1, 0);
  enemy->variant_2 = NULL;
}

int Enemy_ResumeAnimation2(Enemy *enemy) {
  AnimatedModel_ResumeAnimation(enemy->is_visible, 1, 0);
  if (enemy->unknown_149 == 2) {
    enemy->is_hidden = 0;
  }
  return 0;
}

int Enemy_ResumeAnimation3(Enemy *enemy) {
  if (AnimatedModel_GetAnimationSlot(enemy->model) == 19) {
    AnimatedModel_GetCurrentFrame(enemy->model, 1, 0);
  }
  return 0;
}

void Enemy_ResumeAnimationAndClear(Enemy *enemy) {
  AnimatedModel_ResumeAnimation(enemy->is_visible, 1, 0);
  enemy->variant_2 = NULL;
}

int Enemy_ResumeIfFlagged(Enemy *enemy) {
  AnimatedModel *brain;

  if (enemy->little_sister.x != 0) {
    brain = enemy->state_machine_2;
    BigDaddyStateMachine_ForceState(brain, 4);
  }
  return 0;
}

int Enemy_ResumeStateAfterAnimation(Enemy *enemy) {
  Player *machine;

  if (AnimatedModel_IsAnimationFinished(enemy->animated_model, 1, 0) != 0) {
    machine = (Player *)enemy->waypoints.items;
    StateMachine_SwitchToState(machine, (Player *)machine->update);
  }
  return 1;
}

int Enemy_RunUntilAnimationEnds(Enemy *enemy) {
  MethodOffsets *methods;
  int method_offset;

  if (AnimatedModel_IsAnimationFinished(enemy->is_visible, 1, 0) == 0) {
    methods = enemy->methods;
    method_offset = methods->remove;
    ((Function)(method_offset + (int)methods))(enemy);
  }
  return 0;
}

int Enemy_SetFastAnimation(Enemy *enemy) {
  AnimatedModel_MoveForward(enemy->model, 0x30000);
  return 1;
}

void Enemy_SetVentApproach(Enemy *enemy) {
  Vec3 direction_copy;
  Vec3 direction;
  Vec3 point;
  PlayerView2 **rotation;
  Vec3 *approach_point;
  int yaw;
  int yaw_size;
  int new_yaw;
  int back_yaw;

  rotation = &enemy->player;
  approach_point = &enemy->little_sister;
  yaw = (int)enemy->vent->animated_model->yaw;
  if (yaw <= -11141120 && yaw >= -12451840) {
    direction.z = -65536;
    direction.x = 0;
    direction.y = 0;
    Vec3_Copy(&direction_copy, &direction);
    Vec3_Scale(&direction, &direction_copy, 0xa0000);
    Vec3_Add(&point, enemy->vent->position, &direction);
    Vec3_Copy(approach_point, &point);
    enemy->little_sister.y -= 0xe0000;
    new_yaw = -5898240;
  set_yaw:;
    direction.x = new_yaw;
  } else {
    yaw_size = yaw;
    if (yaw < 0) {
      yaw_size = -yaw_size;
    }
    if (yaw_size <= 0xa0000) {
      direction.z = 0x10000;
      direction.x = 0;
      direction.y = 0;
      Vec3_Copy(&direction_copy, &direction);
      Vec3_Scale(&direction, &direction_copy, 0xa0000);
      Vec3_Add(&point, enemy->vent->position, &direction);
      Vec3_Copy(approach_point, &point);
      enemy->little_sister.y -= 0xe0000;
      new_yaw = 0x5a0000;
      goto set_yaw;
    }
    back_yaw = 0xb40000;
    if ((yaw < 0x500000 || yaw > 0x640000) && (yaw > -5242880 || yaw < -6553600)) {
      return;
    }
    direction.x = 0x10000;
    direction.y = 0;
    direction.z = 0;
    Vec3_Copy(&direction_copy, &direction);
    Vec3_Scale(&direction, &direction_copy, 0xa0000);
    Vec3_Add(&point, enemy->vent->position, &direction);
    Vec3_Copy(approach_point, &point);
    enemy->little_sister.y -= 0xe0000;
    direction.x = back_yaw;
  }
  direction.y = 0;
  direction.z = 0;
  Vec3_Copy((Vec3 *)rotation, &direction);
}

int Enemy_StartIdle(Enemy *enemy) {
  if (enemy->unknown_149 == 2) {
    GetApp()->game->level->show_countdown = 0;
  }
  AnimatedModel_ResumeAnimation(enemy->is_visible, 1, 0);
  return 0;
}

int Enemy_StartIdleIfFree(Enemy *enemy) {
  AnimatedModel *model;

  if (enemy->health == 0) {
    model = enemy->is_visible;
    AnimatedModel_ResumeAnimation(model, 1, 0);
  }
  return 0;
}

int Enemy_StartSpecialAnimation(Enemy *enemy) {
  if (AnimatedModel_GetAnimationSlot(enemy->model) != 13) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 13, 0);
  }
  return 0;
}

int Enemy_StartWaiting(Enemy *enemy) {
  if (AnimatedModel_GetAnimationSlot(enemy->model) != 18) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 18, 1);
  }
  enemy->sidestep_count = 5;
  return 0;
}

void Enemy_StartWalking(Enemy *enemy, char *speed) {
  if (AnimatedModel_GetAnimationSlot(enemy->model) != 7) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 7, 1);
  }
  AnimatedModel_MoveRight(enemy->model, (int)speed);
}

int Enemy_TryStartAttack(Entity *enemy) {
  int solid;
  int busy;
  SecurityBotStateMachine *brain;
  int is_started;

  is_started = 0;
  if (enemy->unknown_149 != 2) {
    solid = enemy->is_active_2;
    if (solid != 0) {
      if (enemy->is_dead == NULL) {
        busy = enemy->busy;
        if (busy == 0) {
          brain = enemy->security_bot_state_machine;
          is_started = 1;
          SecurityBotStateMachine_SetState(brain, 3);
        }
      }
    }
  }
  return is_started;
}

int Enemy_UpdateFacingPose(Enemy *enemy) {
  if (AnimatedModel_GetAnimationSlot(enemy->model) != 9 && AnimatedModel_GetAnimationSlot(enemy->model) != 9) {
    AnimatedModel_PlayAnimationSlot(enemy->model, 9, 0);
  }
  AnimatedModel_FaceDirection(enemy->model, (Vec3 *)((int)enemy + 720));
  return 0;
}

int Enemy_UpdateHurtTimer(Enemy9 *enemy) {
  int time_left;
  NitroStateMachine *brain;
  int next_state;

  time_left = enemy->time_left - 1;
  enemy->time_left = time_left;
  if (time_left <= 0 || (enemy->unknown_128 != 0 && time_left <= 30)) {
    enemy->time_left = 0;
    brain = enemy->nitro_state_machine;
    if (enemy->unknown_3b0 == 0) {
      next_state = 9;
    } else {
      next_state = 0;
    }
    NitroStateMachine_ForceState(brain, next_state);
  }
  return 0;
}

int Enemy_UpdatePatrol(Entity *enemy) {
  if (enemy->is_alerted == 0 && Enemy_IsTargetInSight((int)enemy) != 0 && GetApp()->game->level->frame % 5 == 0) {
    Entity_Alert(enemy);
  }
  if (enemy->patrol_point_count <= 1) {
    if (AnimatedModel_GetAnimationSlot(enemy->model) != 0) {
      AnimatedModel_PlayAnimationSlot(enemy->model, 0, 1);
    }
  } else {
    AnimatedModel_MoveForward(enemy->model, 0x18000);
  }
  return 1;
}

void Enemy_UpdatePatrolLength(Enemy7 *enemy) {
  Vec3 start;
  Vec3 end;
  Vec3 direction;
  int difference[3];

  start.x = enemy->unknown_110;
  start.y = 0;
  start.z = enemy->unknown_118;
  end.x = enemy->unknown_11c;
  end.y = 0;
  end.z = enemy->unknown_124;
  Vec3_Subtract((Vec3 *)difference, &end, &start);
  Vec3_Copy(&direction, (Vec3 *)difference);
  Vec3_Length(&direction);
  enemy->unknown_94 = CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &start, &end);
}

int Enemy_UpdateRun(Entity *enemy) {
  if (enemy->is_alerted == 0 && Enemy_IsTargetInSight((int)enemy) != 0) {
    Entity_Alert(enemy);
  }
  AnimatedModel_MoveForward(enemy->model, 0x30000);
  return 1;
}

int Enemy_UpdateStun(Entity *enemy) {
  if (enemy->stun_timer > 0) {
    enemy->stun_timer--;
    if (AnimatedModel_GetAnimationSlot(enemy->model) != 0 &&
        AnimatedModel_IsAnimationFinished(enemy->model, 1, 0) != 0) {
      Enemy_PlayAnimation((Enemy *)enemy, 0, 0);
    }
  } else {
    enemy->stun_timer = 0;
    Enemy_PlayAnimation((Enemy *)enemy, 16, 1);
    Entity_FindPathTo(enemy, (Entity *)enemy->unknown_21c);
  }
  return 0;
}

void Enemy_UpdateTargetAngle(Enemy *enemy) {
  Vec3 offset;
  Vec3 target_position;
  Vec3 position;
  int x;
  int z;
  char *angle;
  Enemy *object;

  VCALL(enemy->target, ENTITY_GET_POSITION)(&target_position, enemy->target);
  object = enemy;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  Vec3_Subtract(&offset, &target_position, &position);
  if (AbsInt(offset.y) >= 0xc0000) {
    enemy->target_distance_squared = 0x40000000;
    enemy->angle_to_target = NULL;
  } else {
    x = offset.x >> 16;
    z = offset.z >> 16;
    offset.y = 0;
    enemy->target_distance_squared = z * z + x * x;
    Vec3_Normalize(&offset);
    angle = Vec3_Dot(&offset, enemy->target->facing);
    enemy->angle_to_target = angle;
    enemy->angle_to_target = (char *)((int)ArcCos((int)angle) >> 16);
  }
}

int Enemy_UpdateTargetDistance(Enemy *enemy) {
  Vec3 from;
  Vec3 to;
  CollisionWorld *collision;
  Enemy *object;

  VCALL(enemy->target, ENTITY_GET_POSITION)(&from, enemy->target);
  Vec3_Subtract(&to, &from, (Vec3 *)&enemy->model->position);
  Vec3_Copy((Vec3 *)((int)enemy + 720), &to);
  collision = GetApp()->game->level->collision;
  object = enemy;
  VCALL(object, ENTITY_GET_POSITION)(&from, object);
  VCALL(enemy->target, ENTITY_GET_POSITION)(&to, enemy->target);
  enemy->distance_to_target = (int)CollisionMap_GetDistance((CollisionMap *)collision->tree, &from, &to);
  if (AbsInt((int)enemy->is_charred) >= 0xc0000) {
    enemy->distance_to_target = 0x10000000;
  }
  return 0;
}

void Enemy_UpdateTargetVisibility(SightEnemy *enemy, int unused_flag) {
  Vec3 to_target;
  Vec3 target_position;
  Vec3 position;
  int not_seen;
  SightEnemy *self_enemy;

  VCALL(enemy->target, ENTITY_GET_POSITION)(&target_position, enemy->target);
  self_enemy = enemy;
  VCALL(self_enemy, ENTITY_GET_POSITION)(&position, self_enemy);
  Vec3_Subtract(&to_target, &target_position, &position);
  not_seen = 0;
  Vec3_Normalize(&to_target);
  AnimatedModel_FaceDirection(enemy->animated_model, &to_target);
  AnimatedModel_GetForward(&target_position, enemy->animated_model);
  if ((int)Vec3_Dot(&target_position, &to_target) < 0) {
    enemy->can_see_target = not_seen;
  } else {
    enemy->can_see_target = Enemy_HasLineOfSight(enemy);
  }
}

int IsTargetInViewCone(Viewer2 *viewer, Entity *target, int range_squared, int min_angle, int max_angle) {
  Vec3 offset;
  Vec3 direction;
  Vec3 facing;
  Vec3 *forward;
  int forward_z;
  int direction_x;
  int side_sign;
  int angle;

  Vec3_Subtract(&offset, viewer->offset, target->position);
  direction.x = offset.x;
  direction.y = offset.y;
  direction.z = offset.z;
  offset.x >>= 16;
  offset.y >>= 16;
  offset.z >>= 16;
  if (offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x) <= range_squared) {
    direction.y = 0;
    Vec3_Normalize(&direction);
    forward = viewer->forward;
    facing.x = forward->x;
    facing.y = forward->y;
    forward_z = forward->z;
    direction_x = direction.x;
    facing.z = forward_z;
    if (((forward_z >> 6) * (direction_x >> 6) >> 10) * 64 - ((facing.x >> 6) * (direction.z >> 6) >> 10) * 64 >= 0) {
      side_sign = 1;
    } else {
      side_sign = -1;
    }
    facing.y = 0;
    angle = (int)ArcCos((int)Vec3_Dot(&facing, &direction)) * side_sign;
    if (angle >= min_angle && angle <= max_angle) {
      return 1;
    }
  }
  return 0;
}
