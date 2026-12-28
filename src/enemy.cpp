// What all enemies share: seeing, hearing, chasing, patrolling and getting hurt.

#include "bioshock.h"

void Entity::AddPatrolPoint(Vec3 *point) {
  Vec3 point_copy;

  point_copy.x = point->x;
  point_copy.y = point->y;
  point_copy.z = point->z;
  ((PointList *)((int)this + 444))->Append(&point_copy);
  AT(short, this, 442) = AT(short, this, 452);
}

int Enemy_AdvancePatrolPoint(Enemy15 *enemy) {
  int is_there;
  unsigned short index;

  is_there = enemy->offset[enemy->index_2].IsWithinCircles((Vec3 *)(enemy->unknown_218 + 68), 0x20000, 0x20000);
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

LeadheadSplicer *LeadheadSplicer::AnnounceOnce(PlayerView2 *player) {
  Enemy *variant;

  if (has_announced != 0) {
    return this;
  }
  has_announced = 1;
  variant = (Enemy *)this->variant;
  switch ((int)variant) {
  default:
    return (LeadheadSplicer *)variant;
  case 4:
    variant = (Enemy *)4;
  case 1:
  case 2:
  case 3:
    break;
  }
  return (LeadheadSplicer *)((Entity *)variant)->PlayAlertSound();
}

int Enemy_ArriveAtWaypoint(LeadheadSplicer *enemy) {
  Vec3 waypoint;
  int has_arrived;

  has_arrived = enemy->list.waypoints[enemy->vent].IsWithinCircles((Vec3 *)&enemy->model->position, 0x50000, 0x50000);
  if (has_arrived != 0) {
    enemy->current_waypoint = enemy->vent;
    waypoint.Copy2(&enemy->list.waypoints[enemy->current_waypoint]);
    waypoint.y = (int)enemy->model->position_y;
    enemy->model->SetTranslation(&waypoint);
    enemy->position->Copy2(&waypoint);
    enemy->waypoints_passed_2 = (signed char)(enemy->waypoints_passed_2 + 1);
    has_arrived = 1;
  }
  return has_arrived;
}

// Works out a route for an enemy to walk to a spot.
int AnimatedEntity::BuildPathTo(Vec3 *destination) {
  Vec3 last_waypoint;
  Vec3 goal;
  PointList *path;
  SectorSlot *start_sector_entry;
  Sector *start_sector;
  SectorSlot *end_sector_entry;
  Sector *end_sector;
  AnyData *end_node;
  int is_blocked;

  list_2.path_length = 0;
  path = &list_2;
  if (((AnimatedEntity *)(int *)this)->CanSeePoint(destination) != 0) {
    path->Append(destination);
  } else {
    if (sector_index == -1) {
      return 0;
    }
    start_sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
    start_sector = start_sector_entry->sector;
    start_node = (int)(AnyData *)GetApp()->game->level->pathfinder->FindNearestNodeInArea((AnimatedEntity *)(int *)this,
                                                                                          start_sector);
    end_sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
    end_sector = end_sector_entry->sector;
    end_node =
        (AnyData *)GetApp()->game->level->pathfinder->FindNearestNodeInArea((AnimatedEntity *)(int *)this, end_sector);
    GetApp()->game->level->pathfinder->FindPath((int)start_node, (int)end_node);
    GetApp()->game->level->pathfinder->BuildWaypoints(path);
    is_blocked = 0;
    if (list_2.path_length != 0) {
      last_waypoint.Copy2(&list_2.waypoints[list_2.path_length - 1]);
      goal.x = destination->x;
      goal.y = destination->y;
      goal.z = destination->z;
      if (GetApp()->game->level->collision->TraceSight(&last_waypoint, &goal, this, 5)->kind != 1) {
        is_blocked = 1;
      }
      if (is_blocked == 0) {
        path_index = 0;
        goto done;
      }
    }
    path->Append(destination);
    path_index = 0;
  }
  path_index = 0;
done:;
  return 0;
}

// True when the target is very close, or in range and in front.
int AnimatedEntity::CanNotice(Target7 *target, int *range_in_out, int min_angle, int max_angle, int near_range) {
  Vec3 delta;
  Vec3 direction;
  Vec3 facing;
  int near_distance;
  int far_distance;
  int distance_squared;
  Vec3 *facing_source;
  CameraNode *angle;

  delta.Subtract(position, target->offset);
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
    direction.Normalize();
    facing_source = this->facing;
    facing.x = facing_source->x;
    facing.y = facing_source->y;
    facing.z = facing_source->z;
    facing.y = 0;
    angle = ArcCos((int)facing.Dot(&direction));
    if ((int)angle >= min_angle && (int)angle <= max_angle) {
      *range_in_out = near_distance;
      return 1;
    }
  }
  return 0;
}

int Entity::CanReachPathPoint() {
  short point_index;
  Vec3 *points;
  RayHit *hit;

  point_index = AT(short, this, 716);
  points = (Vec3 *)AT(PathPoints, this, 444).unknown_4;
  hit = GetApp()->game->level->collision->TraceSight(position, &points[point_index], (AnimatedEntity *)this, 5);
  if (1 < hit->kind) {
    return 0;
  }
  return 1 - hit->kind;
}

int Machine::CanSeePlayer() {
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
  Machine *self;

  app = GetApp();
  camera_x = (char *)app->game->level->camera->position.x;
  eye_offset = (Vec3 *)((int)app->game->level->camera + 256);
  offset_x = eye_offset->x;
  offset_y = eye_offset->y;
  camera_y = (char *)app->game->level->camera->position.y;
  player_eye.z = app->game->level->camera->position.z + eye_offset->z;
  player_eye.x = (int)&camera_x[offset_x];
  player_eye.y = (int)&camera_y[offset_y];
  self = this;
  GET_POSITION(self, &own_position);
  if ((int)GetApp()->game->level->collision->tree->GetDistance(&player_eye, &own_position) < 0x280000) {
    to_player.Subtract(&own_position, &player_eye);
    to_player.x >>= 2;
    to_player.y = 0;
    to_player.z >>= 2;
    to_player.Normalize();
    Entity_GetFacing(&facing, found_target);
    facing.x >>= 2;
    facing.y = 0;
    facing.z >>= 2;
    facing.Normalize();
    facing_dot = (int)facing.Dot(&to_player);
    if (facing_dot > 0 && (int)ArcCos(facing_dot) >> 16 <= 15 &&
        GetApp()->game->level->collision->tree->HasLineOfSight(&player_eye, (Target3 *)this) != 0) {
      return 1;
    }
  }
  return 0;
}

int Enemy_CanSeePlayer2(LeadheadSplicer *enemy) {
  View3 *view;

  if (enemy->IsOutOfFiringRange() == 0) {
    view = (View3 *)&enemy->position;
    if (GetApp()->game->level->collision->CanSeeEntity(view->offset, view->target) != 0) {
      return 1;
    }
  }
  return 0;
}

// Decides whether an enemy can see whoever it is after.
int ThuggishSplicer::CanSeeTarget() {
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
  RayHit *trace;
  Entity *seen_entity;
  Entity *wanted_target;
  ThuggishSplicer *object;
  ThuggishSplicer *viewer;

  sight_range = 0x10000000;
  behaviour = *(signed char *)&this->behaviour;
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
  waypoint_count = this->waypoint_count;
  hearing_range = 0xfa00000;
  if (is_short_sighted) {
    hearing_range = 0x320000;
  }
  if (waypoint_count <= 1) {
    sight_range = 0x320000;
    hearing_range = 0x320000;
    if (behaviour == 10) {
      exact_waypoint_count = this->waypoint_count;
      if (exact_waypoint_count == 1) {
        sight_range = 0x640000;
        hearing_range = 0x640000;
      }
    }
  }
  target = this->target;
  if (behaviour == 8) {
    sight_range = 0x140000;
    hearing_range = 0x140000;
  }
  if (target == NULL) {
    this->target = player_2_2;
  }
  object = this;
  GET_POSITION(object, &eye_position);
  GET_POSITION(this->target, &target_position);
  from.Subtract(&eye_position, &target_position);
  if (from.y > 0xc0000) {
    is_too_high = 1;
  } else {
    is_too_high = 0;
  }
  if (AbsInt(is_too_high) != 0) {
    sight_info = (SightInfo *)&distance_to_target;
    sight_info->unknown_0 = 0x10000000;
    sight_info->unknown_10 = 0;
    return 0;
  }
  target_position.x = hearing_range;
  if (CanNotice((Target7 *)this->target, &sight_range, 0xa00000, 0xf00000, target_position.x) == 0) {
    can_see_target = 0;
    distance_to_target = 0x10000000;
  } else {
    viewer = this;
    GET_POSITION(viewer, &from);
    from.y += 0x60000;
    GET_POSITION(this->target, &eye_position);
    eye_position.y += 0x60000;
    trace = GetApp()->game->level->collision->TraceSight(&from, &eye_position, this, 5);
    can_see_target = 0;
    switch (trace->kind) {
    case 2:
      seen_entity = trace->entity;
      wanted_target = this->target;
      if (seen_entity != wanted_target) {
        break;
      }
    case 0:
      can_see_target = 1;
      break;
    }
    UpdateTargetDistance();
  }
  return can_see_target;
}

int Enemy_CanSeeTarget2(Enemy2 *enemy) {
  Vec3 own_position;
  Vec3 target_position;
  Vec3 temp;
  int is_inside;
  Enemy2 *enemy_object;

  enemy_object = enemy;
  GET_POSITION(enemy_object, &own_position);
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
  GET_POSITION(enemy->target, &temp);
  target_position.Copy2(&temp);
  if ((enemy->unknown_15c != 0 && enemy->target->is_active == 0) || Enemy_IsFacingTarget(enemy) == 0) {
    return 0;
  }
  if (target_position.x >= enemy->territory.min_x && target_position.x <= (int)enemy->territory.max_x &&
      target_position.y >= (int)enemy->territory.min_y && target_position.y <= (int)enemy->territory.max_y &&
      target_position.z >= (int)enemy->territory.min_z && target_position.z <= (int)enemy->territory.max_z) {
    is_inside = 1;
  } else {
    is_inside = 0;
  }
  if (is_inside != 0) {
    own_position.y += 0x30000;
    enemy->sees_target =
        GetApp()->game->level->collision->tree->HasLineOfSight(&own_position, (Target3 *)enemy->target);
  }
  return enemy->sees_target;
}

int LeadheadSplicer::CanShootPlayer() {
  Vec3 eye_position;
  Vec3 *position;
  int y;

  position = this->position;
  eye_position.x = position->x;
  y = position->y;
  eye_position.y = y;
  eye_position.z = position->z;
  eye_position.y = y + height;
  if (shot_cooldown <= 0 && GetApp()->game->level->collision->CanSeeEntity(&eye_position, (Target3 *)player_2) != 0) {
    return 1;
  }
  return 0;
}

int Enemy_CatchFire(Turret *enemy) {
  Vec3 position;
  Turret *enemy_object;

  enemy->is_stunned = 0;
  if (enemy->blast_model == NULL) {
    enemy->CreateBaseModel();
  }
  enemy_object = enemy;
  GET_POSITION(enemy_object, &position);
  enemy->unknown_38c = 6;
  position.y += 16384;
  GetApp()->game->level->effects->Add(16, &position, 6, NULL);
  return 0;
}

int Enemy_ChargeForward(NitroSplicer *enemy) {
  enemy->model->MoveForward(0x30000);
  return 1;
}

int Enemy_ChaseForAWhile(LittleSister *enemy) {
  if (*(unsigned int *)&enemy->slot >= 1) {
    if (enemy->model->GetAnimationSlot() != 12) {
      enemy->model->PlayAnimationSlot(12, 1);
    }
    enemy->FindPathTo(((Target3 *)enemy->threat)->unknown_0);
  } else {
    enemy->state_machine->ChangeState(1);
    enemy->work_time = (int)(SpriteSheet *)20;
  }
  return 0;
}

// Says whether the enemy can keep moving toward its target, and works out how far to push back if not.
int AnimatedEntity::CheckTargetAhead(Entity *target, int distance_override) {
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
  AnimatedEntity *self_enemy;

  to_target.x = 0;
  to_target.y = 0;
  to_target.z = 0;
  if (target != NULL) {
    difference.Subtract(target->position, position);
    to_target.Copy2(&difference);
    to_target.y = 0;
    target_distance = to_target.Length();
    to_target.Normalize();
    self_enemy = this;
    GET_POSITION(self_enemy, &center);
    facing_origin.x = previous_position.x;
    facing_origin.y = previous_position.y;
    facing_origin.z = previous_position.z;
    difference.Subtract(&center, &facing_origin);
    difference.Normalize();
    angle = (int)ArcCos((int)difference.Dot(&to_target)) >> 16;
    if (angle < 0) {
      angle = -angle;
    }
    if (angle < 45) {
      return 1;
    }
    if (distance_override == -1) {
      enemy_radius = radius;
      target_radius = target->radius;
      overlap = enemy_radius + target_radius - target_distance;
    } else {
      overlap = distance_override - target_distance;
    }
    velocity = right;
    if (overlap < 0) {
      dodge_direction.Copy2(velocity);
      scale = overlap >> 6;
      dodge_direction.x = (scale * (dodge_direction.x >> 6) >> 10) * 64;
      dodge_direction.z = (scale * (dodge_direction.z >> 6) >> 10) * 64;
      return 1;
    }
    dodge_direction.Copy2(velocity);
    push_scale = overlap >> 6;
    dodge_direction.x = (push_scale * (dodge_direction.x >> 6) >> 10) * 64;
    dodge_direction.z = (push_scale * (dodge_direction.z >> 6) >> 10) * 64;
  }
  return 0;
}

int Enemy_ComputeAimDirection(Enemy *enemy) {
  Vec3 bone_position;
  Vec3 target_position;
  Vec3 direction;
  Vec3 scaled;
  int difference[3];

  bone_position.x = enemy->model->GetBone(10)->world_x;
  bone_position.y = enemy->model->GetBone(10)->world_y;
  bone_position.z = enemy->model->GetBone(10)->world_z;
  GET_POSITION(enemy->player_4, (Vec3 *)difference);
  target_position.Copy2((Vec3 *)difference);
  ((Vec3 *)difference)->Subtract(&target_position, &bone_position);
  direction.Copy2((Vec3 *)difference);
  scaled.Copy2(&direction);
  scaled.x = (int)(scaled.x + ((unsigned int)(scaled.x >> 31) >> 29)) >> 3;
  scaled.y = (int)(scaled.y + ((unsigned int)(scaled.y >> 31) >> 29)) >> 3;
  scaled.z = (int)(scaled.z + ((unsigned int)(scaled.z >> 31) >> 29)) >> 3;
  direction.Normalize();
  return 0;
}

Enemy *Enemy_Electrocute(LeadheadSplicer *enemy) {
  Vec3 origin;
  App *app;
  RecordTable *effects;

  app = GetApp();
  app->game->sound->Play(11);
  effects = GetApp()->game->level->effects;
  origin.x = 0;
  origin.y = 0;
  origin.z = 0;
  effects->Add(17, &origin, 1, enemy);
  return enemy->model->PlayAnimationSlot(2, 0);
}

int Enemy_FaceAlongModel(SecurityCamera *enemy) {
  Vec3 bone_position;
  Vec3 position;
  int direction[3];
  SecurityCamera *located_enemy;

  bone_position.x = enemy->model->GetBone(0)->world_x;
  bone_position.y = enemy->model->GetBone(0)->world_y;
  bone_position.z = enemy->model->GetBone(0)->world_z;
  located_enemy = enemy;
  GET_POSITION(located_enemy, &position);
  ((Vec3 *)direction)->Subtract(&bone_position, &position);
  enemy->facing->Copy2((Vec3 *)direction);
  enemy->facing->Normalize();
  return 0;
}

// Turns an enemy until it finds a clear way that still leads toward its target.
int Enemy_FaceOpenDirection(NitroSplicer *enemy) {
  Vec3 to_target;
  Vec3 position;
  Vec3 direction;
  Vec3 facing;
  int zero;
  CameraNode *start_angle;
  int turn;
  int is_toward;

  position.Subtract((Vec3 *)enemy->player_3->bone_id, enemy->position);
  to_target.Copy2(&position);
  zero = 0;
  to_target.Normalize();
  if (GetApp()->game->level->collision->TraceSight(enemy->position, (Vec3 *)enemy->player_3->bone_id, enemy, 5)->kind !=
      0) {
    start_angle = enemy->model->yaw;
    position.Copy2(enemy->position);
    turn = 0;
    do {
      position.Copy2(enemy->position);
      enemy->model->SetYaw2((CameraNode *)((int)start_angle + turn * 65536));
      AnimatedModel_GetForward(&direction, enemy->model);
      if ((int)direction.Dot(&to_target) > 0) {
        is_toward = 1;
      } else {
        is_toward = 0;
      }
      if (is_toward != 0) {
        Entity_GetFacing(&facing, enemy);
        position.x += (15360 * (facing.x >> 6) >> 10) * 64;
        Entity_GetFacing(&facing, enemy);
        position.z += (15360 * (facing.z >> 6) >> 10) * 64;
        if (GetApp()->game->level->collision->TraceSight(enemy->position, &position, enemy, 5)->kind == 0) {
          AnimatedModel_GetForward(&facing, enemy->model);
          to_target.Copy2(&facing);
          break;
        }
      }
      turn += 20;
    } while (turn <= 360);
  }
  enemy->model->FaceDirection(&to_target);
  if (AT(int, enemy->model, 1264) != 3) {
    enemy->model->PlayAnimationSlot(3, 1);
  }
  enemy->zero = zero;
  return 1;
}

int Enemy_FacePathPoint(Steinman *enemy) {
  int difference[3];
  Vec3 *direction;
  Vec3 *target_point;
  short point_index;
  unsigned short old_index;

  enemy->is_solid = 1;
  if (enemy->patrol_step->GetAnimationSlot() != 8) {
    enemy->patrol_step->PlayAnimationSlot(8, 1);
  }
  direction = &enemy->direction;
  do {
    target_point = enemy->spawn_point;
    if (enemy->point_index < enemy->unknown_1b4) {
      point_index = enemy->point_index;
      target_point = &target_point[point_index];
    }
    ((Vec3 *)difference)->Subtract(target_point, (Vec3 *)&enemy->patrol_step->position);
    direction->Copy2((Vec3 *)difference);
    if (direction->GetLengthSquared() != 0) {
      continue;
    }
    old_index = enemy->point_index;
    enemy->point_index = old_index + 1;
  } while (direction->GetLengthSquared() == 0);
  enemy->patrol_step->FaceDirection(direction);
  return 1;
}

int NitroSplicer::FindFleePoint() {
  int i;
  Vec3 *points;
  Vec3 *far_points;
  signed char direction;

  if (waypoint_count > 3) {
    for (i = 0; waypoint_count - 1 > i && current_waypoint != i; i = (i + 1) & 255) {
      points = (Vec3 *)AT(PathPoints, this, 444).unknown_4;
      if (GetApp()->game->level->collision->TraceSight(position, &points[i], this, 5)->kind == 0) {
        far_points = (Vec3 *)AT(PathPoints, this, 444).unknown_4;
        if ((int)GetApp()->game->level->collision->GetDistance((Vec3 *)player_3->bone_id, &far_points[i]) > 0x280000) {
          goal_waypoint = (signed char)i;
          if (i >= current_waypoint) {
            direction = 0;
          } else {
            direction = 1;
          }
          *(signed char *)&patrol_reverse = direction;
          return 1;
        }
      }
    }
  }
  return 0;
}

int NitroSplicer::FindHiddenPathPoint() {
  int i;
  Vec3 *points;
  signed char direction;

  if (waypoint_count > 3) {
    for (i = 0; waypoint_count - 1 > i && current_waypoint != i; i = (i + 1) & 255) {
      points = (Vec3 *)AT(PathPoints, this, 444).unknown_4;
      if (GetApp()->game->level->collision->CanSeeEntity(&points[i], (Target3 *)player_3) == 0) {
        goal_waypoint = (signed char)i;
        if (i >= current_waypoint) {
          direction = 0;
        } else {
          direction = 1;
        }
        *(signed char *)&patrol_reverse = direction;
        return 1;
      }
    }
  }
  return 0;
}

void LittleSister::FindVent() {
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

  vent = NULL;
  found = 0;
  if (this->sector_index != -1) {
    own_sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[this->sector_index];
    own_sector = own_sector_entry->sector;
    own_count = (*(PendingSectorList *)&own_sector->entities_2).count;
    for (i = 0; own_count > i; i++) {
      item = (Match *)&(*(PendingSectorList *)&own_sector->entities_2).items[i];
      if (item->entity->type == 25) {
        marker_kind = *(signed char *)(unsigned char *)((int)item->entity + 380);
        if (marker_kind == 43) {
          match = (Match *)&(*(PendingSectorList *)&own_sector->entities_2).items[i];
          vent = (Vent3 *)match->entity;
          match_again = (Match *)&(*(PendingSectorList *)&own_sector->entities_2).items[i];
          GET_POSITION(match_again->entity, (Vec3 *)position_values);
          marker_position.Copy2((Vec3 *)position_values);
          SetVentApproach();
          return;
        }
      }
    }
    if (0) {
      SetVentApproach();
      goto done;
    }
  }
  level_index = 0;
  while (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > level_index) {
    level_entry = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[level_index];
    level_sector = level_entry->area;
    if (found == 0) {
      level_count = *(int *)&level_sector->entity_count;
      for (j = 0; level_count > j; j++) {
        level_item = (GroupEntry *)&level_sector->entities[j];
        if (level_item->entity->type == 25) {
          level_kind_item = (GroupEntry *)&level_sector->entities[j];
          level_marker_kind = *(signed char *)(unsigned char *)((int)level_kind_item->entity + 380);
          if (level_marker_kind == 43) {
            level_match = (GroupEntry *)&level_sector->entities[j];
            vent = (Vent3 *)level_match->entity;
            level_match_again = (GroupEntry *)&level_sector->entities[j];
            GET_POSITION(level_match_again->entity, (Vec3 *)position_values);
            marker_position.Copy2((Vec3 *)position_values);
            found = 1;
            break;
          }
        }
      }
      level_index++;
      continue;
    }
    SetVentApproach();
  done:;
    return;
  }
  if (found == 0) {
    sector_index = 0;
    while (*(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index) {
      sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
      sector = sector_entry->sector;
      if (found == 0) {
        count = (*(PendingSectorList *)&sector->entities_2).count;
        for (k = 0; count > k; k++) {
          other_item = (Match *)&(*(PendingSectorList *)&sector->entities_2).items[k];
          if (other_item->entity->type == 25) {
            other_kind_item = (Match *)&(*(PendingSectorList *)&sector->entities_2).items[k];
            other_marker_kind = *(signed char *)(unsigned char *)((int)other_kind_item->entity + 380);
            if (other_marker_kind == 43) {
              other_match = (Match *)&(*(PendingSectorList *)&sector->entities_2).items[k];
              vent = (Vent3 *)other_match->entity;
              other_match_again = (Match *)&(*(PendingSectorList *)&sector->entities_2).items[k];
              GET_POSITION(other_match_again->entity, (Vec3 *)position_values);
              marker_position.Copy2((Vec3 *)position_values);
              found = 1;
              break;
            }
          }
        }
        sector_index++;
        continue;
      }
      SetVentApproach();
      return;
    }
    if (found == 0) {
      return;
    }
  }
  SetVentApproach();
}

int Enemy_FireDeathTrigger(Player *enemy) {
  BrewHelpers *helpers;
  Game *game;
  char *trigger_name;
  Entity *trigger;

  helpers = (BrewHelpers *)GET_HELPER();
  if (GetApp()->game->level->difficulty_step >= 3) {
    helpers->GetAppInstance()->game->SetPauseOverride();
    game = GetApp()->game;
    trigger_name = "zTRIGGER_28";
  } else {
    game = helpers->GetAppInstance()->game;
    trigger_name = "zTRIGGER_27";
  }
  trigger = game->FindEntityByName(trigger_name);
  if (trigger != NULL) {
    SendEntityEvent((int)GetApp()->game->dispatcher, enemy, trigger, 0, 38, NULL);
  }
  return 0;
}

// A splicer shoots at its target and then waits before the next shot.
int LeadheadSplicer::FireGun() {
  Vec3 muzzle;
  Vec3 aim_point;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int effect_size[2];
    char damage[4];
  } together;
  auto &effect_size = together.effect_size;
  auto &damage = together.damage;
#else
  char damage[4];
  int effect_size[2];
#endif
  PlayerView2 *player;
  BrewHelpers *helpers;
  App *app;
  App *app2;
  RayHit *trace;
  RecordTable *effects;
  unsigned short shots;
  BrewHelpers *helpers2;
  int dispatcher;
  short gun_damage;

  muzzle.x = model->GetBone(16)->world_x;
  muzzle.y = model->GetBone(16)->world_y;
  muzzle.z = model->GetBone(16)->world_z;
  if (aim_target == NULL || aim_target->is_dead != 0) {
    player = (PlayerView2 *)player_2;
    aim_target = (Entity *)player;
    if (player->is_dead != 0) {
      return player->is_dead;
    }
  }
  aim_point.Copy2(aim_target->position);
  aim_point.y += aim_target->height;
  if (AT(int, model, 1264) == 5) {
    model->PlayAnimationSlot(1, 0);
  }
  if (aim_target == player_2) {
    AnnounceOnce((PlayerView2 *)player_2);
  }
  helpers = (BrewHelpers *)GET_HELPER();
  if (gun_type == 0) {
    app = helpers->GetAppInstance();
    app->game->sound->Play(51);
  } else {
    app2 = helpers->GetAppInstance();
    app2->game->sound->Play(55);
  }
  trace = GetApp()->game->level->collision->tree->TraceShot(&muzzle, &aim_point, this, 0);
  effects = GetApp()->game->level->effects;
  *effect_size = 16;
  effect_size[1] = 16;
  *(int *)damage = 16;
  effects->Add(11, (Vec3 *)effect_size, 2, this);
  shots = shots_in_burst;
  shots_in_burst = shots + 1;
  if (trace->kind == 2) {
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (gun_type == 0) {
      gun_damage = AT(unsigned char, helpers2->GetAppInstance()->game->level->values, 42);
    } else {
      gun_damage = AT(unsigned char, helpers2->GetAppInstance()->game->level->values, 43);
    }
    *(short *)damage = gun_damage;
    if ((int)trace->entity == (int)aim_target) {
      dispatcher = (int)GetApp()->game->dispatcher;
      *effect_size = (int)damage;
      SendEntityEvent(dispatcher, this, trace->entity, 0, 17, (char *)*effect_size);
    }
    if (shots_in_burst <= AT(short, this, 792) - 1) {
      shot_cooldown = 10;
    } else {
      shot_cooldown = 15;
      shots_in_burst = 0;
    }
  } else if ((short)(shots + 1) <= AT(short, this, 792) - 1) {
    shot_cooldown = 10;
  } else {
    shot_cooldown = 15;
    shots_in_burst = 0;
  }
  patience = *(unsigned short *)&patience - 5;
  return (int)&dodge_direction.z;
}

int AnimatedEntity::FollowPath() {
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

  if ((unsigned int)list_2.path_length < 1) {
    return 1;
  }
  current = this->position;
  position.x = current->x;
  position.y = current->y;
  position.z = current->z;
  difference.Subtract(list_2.waypoints, &position);
  velocity.Copy2(&difference);
  x_product = ((long long)velocity.x >> 1) * ((long long)velocity.x >> 1);
  x_squared = x_product >> 14;
  y_product = ((long long)velocity.y >> 1) * ((long long)velocity.y >> 1);
  y_squared = y_product >> 14;
  z_product = ((long long)velocity.z >> 1) * ((long long)velocity.z >> 1);
  z_squared = z_product >> 14;
  distance_squared_low = (int)z_squared + ((int)y_squared + (int)x_squared);
  distance_squared_high =
      ((int)(x_product >> 32) >> 14) + ((int)(y_product >> 32) >> 14) +
      ((unsigned int)((int)y_squared + (int)x_squared) < (unsigned int)y_squared) + ((int)(z_product >> 32) >> 14) +
      ((unsigned int)((int)z_squared + ((int)y_squared + (int)x_squared)) < (unsigned int)z_squared);
  if (z_squared + (y_squared + x_squared) >= (long long)(radius + move_speed)) {
    velocity.Normalize();
    velocity.Normalize();
    dodge_direction.Normalize();
    dodge_direction.Normalize();
    difference.Scale(&velocity, move_speed);
    new_position.Add(&difference, this->position);
    this->position->Copy2(&new_position);
    return 0;
  }
  list_2.RemoveAt(0);
  return 1;
}

// Runs straight at the target when it can, otherwise follows the patrol points toward it.
int Enemy_FollowPathToTarget(int enemy) {
  Eye eye;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int offset[2];
    Best best;
  } together;
  auto &offset = together.offset;
  auto &best = together.best;
#else
  Best best;
  int offset[2];
#endif
  Vec3 step;
  CollisionWorld *collision;
  RayHit *sight;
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
  Level *own_distance;
  CollisionWorld *point_collision;
  RayHit *point_sight;
  Vec3 *target_candidates;
  Level *target_distance;
  Vec3 *sight_points;
  CollisionWorld *target_collision;
  RayHit *target_sight;
  short new_point;

  ((Vec3 *)&eye)->Copy2((Vec3 *)AT(int, enemy, 104));
  eye.unknown_4 += AT(int, enemy, 144);
  AT(int, enemy, 768) = 0;
  collision = GetApp()->game->level->collision;
  step.x = 5;
  sight = collision->TraceSight((Vec3 *)AT(int, enemy, 104), (Vec3 *)AT(int, AT(int, enemy, 700), 104),
                                (AnimatedEntity *)(Entity *)enemy, step.x);
  direction = enemy + 688;
  if (sight->kind != 0) {
    if (sight->kind == 2) {
      if ((int)sight->entity != AT(int, enemy, 700)) {
      use_path:;
        point_count = AT(short, enemy, 442);
        eye.unknown_10 = enemy + 772;
        if (point_count > 4) {
          best.level_view_2 = (Level *)0xc80000;
          best.level_view = (Level *)0x12c0000;
          index = 0;
          own_point = -1;
          target_point = -1;
          for (; AT(short, enemy, 442) > index; index = (short)(index + 1)) {
            candidates = (Vec3 *)AT(int, enemy, 448);
            own_distance =
                GetApp()->game->level->collision->GetDistance(&candidates[index], (Vec3 *)AT(int, enemy, 104));
            best.offset = (Vec3 *)(AT(int, enemy, 448) + index * 12);
            point_collision = GetApp()->game->level->collision;
            step.x = 5;
            point_sight = point_collision->TraceSight((Vec3 *)AT(int, enemy, 104), best.offset,
                                                      (AnimatedEntity *)(Entity *)enemy, step.x);
            if ((int)own_distance <= (int)best.level_view_2 && (point_sight->kind == 0 || point_sight->kind == 3)) {
              best.level_view_2 = own_distance;
              own_point = index;
            }
            target_candidates = (Vec3 *)AT(int, enemy, 448);
            target_distance = GetApp()->game->level->collision->GetDistance(&target_candidates[index],
                                                                            (Vec3 *)AT(int, AT(int, enemy, 700), 104));
            sight_points = (Vec3 *)AT(int, enemy, 448);
            target_collision = GetApp()->game->level->collision;
            step.x = 5;
            target_sight = target_collision->TraceSight(&sight_points[index], (Vec3 *)AT(int, AT(int, enemy, 700), 104),
                                                        (AnimatedEntity *)(Entity *)enemy, step.x);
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
              ((AnimatedModel *)AT(int, enemy, 552))->PlayAnimationSlot(4, 1);
            }
            if (target_point <= own_point) {
              AT(unsigned char, enemy, 766) = 1;
            } else {
              AT(unsigned char, enemy, 766) = 0;
            }
            points = (Vec3 *)AT(int, enemy, 448);
            eye.unknown_c = own_point * 3;
            heading = (Vec3 *)(enemy + 796);
            if (points[own_point].IsWithinCircles((Vec3 *)(AT(int, enemy, 552) + 68), 0x50000, 0x50000) == 0) {
              AT(short, enemy, 684) = own_point;
              ((Vec3 *)offset)
                  ->Subtract((Vec3 *)(AT(int, enemy, 448) + AT(short, enemy, 684) * 12),
                             (Vec3 *)(AT(int, enemy, 552) + 68));
              delta = (Vec3 *)offset;
              ((Vec3 *)direction)->Copy2(delta);
            } else {
              ((Vec3 *)offset)->Copy2((Vec3 *)AT(int, enemy, 104));
              ((Vec3 *)AT(int, enemy, 104))->Copy2((Vec3 *)(AT(int, enemy, 448) + eye.unknown_c * 4));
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
                step.Subtract(&route[route_index], (Vec3 *)(AT(int, enemy, 552) + 68));
                delta = &step;
                ((Vec3 *)direction)->Copy2(delta);
              }
            }
            ((Vec3 *)direction)->Normalize();
            ((AnimatedModel *)AT(int, enemy, 552))->FaceDirection((Vec3 *)direction);
            heading->Copy2((Vec3 *)direction);
          animate:;
            if (AT(int, AT(int, enemy, 552), 1264) != 4) {
              ((AnimatedModel *)AT(int, enemy, 552))->PlayAnimationSlot(4, 1);
            }
            return 1;
          }
          if (GetApp()->game->level->collision->CanSeeEntity((Vec3 *)&eye, (Target3 *)AT(int, enemy, 700)) != 0) {
            ((Vec3 *)direction)->Copy2((Vec3 *)eye.unknown_10);
            ((AnimatedModel *)AT(int, enemy, 552))->FaceDirection((Vec3 *)direction);
            model = (AnimatedModel *)AT(int, enemy, 552);
            if (AT(int, model, 1264) != 4) {
              model->PlayAnimationSlot(4, 1);
            } else {
              return 1;
            }
          }
          goto animate;
        }
        if (GetApp()->game->level->collision->CanSeeEntity((Vec3 *)&eye, (Target3 *)AT(int, enemy, 700)) != 0) {
          ((Vec3 *)direction)->Copy2((Vec3 *)eye.unknown_10);
          ((AnimatedModel *)AT(int, enemy, 552))->FaceDirection((Vec3 *)direction);
          model = (AnimatedModel *)AT(int, enemy, 552);
          if (AT(int, model, 1264) != 4) {
            model->PlayAnimationSlot(4, 1);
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
    ((Vec3 *)&best)->Subtract((Vec3 *)AT(int, AT(int, enemy, 700), 104), (Vec3 *)AT(int, enemy, 104));
    ((Vec3 *)direction)->Copy2((Vec3 *)&best);
    ((Vec3 *)direction)->Normalize();
    ((AnimatedModel *)AT(int, enemy, 552))->FaceDirection((Vec3 *)direction);
    model = (AnimatedModel *)AT(int, enemy, 552);
    if (AT(int, model, 1264) != 4) {
      model->PlayAnimationSlot(4, 1);
      goto animate;
    }
    return 1;
  }
  goto use_path;
}

int NitroSplicer::HasLineOfSight() {
  Vec3 eye;
  int is_visible;
  NitroSplicer *self_enemy;

  self_enemy = this;
  GET_POSITION(self_enemy, &eye);
  eye.y += height;
  is_visible = GetApp()->game->level->collision->CanSeeEntity(&eye, (Target3 *)player_3);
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

  current_frame = enemy->model->GetCurrentFrame(1, 0);
  if (enemy->model->GetFrameCount(1, 0) == current_frame + 1) {
    return 1;
  }
  return 0;
}

int Enemy_HeadToExit(LittleSister *enemy) {
  if (enemy->step_2 == 5) {
    enemy->is_solid = 0;
  } else {
    enemy->FindPathTo(enemy->big_daddy);
    enemy->step_2 = 6;
    enemy->PlayAnimation(15, 0);
    enemy->radius = 0xf0000;
  }
  return 0;
}

int Enemy_HoldSpecialAnimation(NitroSplicer *enemy) {
  if (AT(int, enemy->model, 1264) != 12) {
    enemy->model->PlayAnimationSlot(12, 1);
  }
  return 1;
}

int Enemy_IsAnimationFinished(Enemy *enemy) {
  int is_finished;

  is_finished = enemy->model->IsAnimationFinished(1, 0);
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
  facing.Normalize();
  GET_POSITION(enemy->target, &target_position);
  enemy_object = enemy;
  GET_POSITION(enemy_object, &own_position);
  own_z = own_position.z;
  target_z = target_position.z;
  to_target.x = target_position.x - own_position.x;
  to_target.y = 0;
  dz = target_z - own_z;
  to_target.z = dz;
  to_target.z = dz >> 2;
  to_target.x >>= 2;
  to_target.Normalize();
  angle = (int)ArcCos((int)to_target.Dot(&facing)) >> 16;
  if (angle > 15) {
    enemy->unknown_2e0 = 0;
    return 0;
  }
  return 1;
}

int Enemy_IsOnLastFrame(Enemy14 *enemy) {
  int frame;

  frame = enemy->animated_model->GetCurrentFrame(1, 0);
  if (enemy->animated_model->GetFrameCount(1, 0) == frame + 1) {
    return 1;
  }
  return 0;
}

// Says whether the player is too near or too far to be shot at.
int LeadheadSplicer::IsOutOfFiringRange() {
  Level *distance;

  distance = GetApp()->game->level->collision->GetDistance(position, player_2->position);
  distance_to_target_2 = (int)distance;
  if (((int)distance >= 0x280000 || ((Block160 *)kind)->unknown_8->unknown_b8 == 2) && (int)distance <= 0x3c0000) {
    return 0;
  }
  return 1;
}

int Enemy_IsTargetInSight(int enemy) {
  Vec3 head_position;
  Level *distance;
  int can_see;

  distance = GetApp()->game->level->collision->GetDistance((Vec3 *)AT(int, enemy, 104),
                                                           (Vec3 *)AT(int, AT(int, enemy, 728), 104));
  AT(int, enemy, 748) = (int)distance;
  AT(int, enemy, 752) = (int)distance >> 31;
  head_position.Copy2((Vec3 *)AT(int, enemy, 104));
  head_position.y += AT(int, enemy, 144);
  if (AT(long long, enemy, 748) < *&sight_range &&
      GetApp()->game->level->collision->CanSeeEntity(&head_position, (Target3 *)AT(int, enemy, 728)) != 0) {
    can_see = 1;
  } else {
    can_see = 0;
  }
  return can_see;
}

int Enemy_NotifyIfDead(Turret *enemy) {
  TurretStateMachine *listener;

  if (enemy->health <= 0) {
    listener = enemy->state_machine;
    listener->SetState(6);
  }
  return 0;
}

int Enemy_PathToVent(LittleSister *enemy) {
  PointList *path;
  Vec3 *destination;

  enemy->FindVent();
  path = &enemy->list_2;
  destination = &enemy->unknown_2b0;
  if (STRCMP(((char *)((int)enemy + 8)), "box_LittleSister") == 0) {
    if (enemy->vent == NULL) {
      return 0;
    }
    enemy->list_2.path_length = 0;
  } else {
    if (enemy->vent != NULL) {
      enemy->BuildPathTo(destination);
    }
    if (destination->Equals(&enemy->list_2.waypoints[enemy->list_2.path_length - 1]) != 0) {
      return 0;
    }
  }
  path->Append(destination);
  return 0;
}

int AnimatedEntity::Patrol(int is_loop) {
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

  if (waypoint_count > 1) {
    current = this->position;
    position.x = current->x;
    position.y = current->y;
    position.z = current->z;
    difference.Subtract(&list.waypoints[current_waypoint], &position);
    velocity.Copy2(&difference);
    x_product = ((long long)velocity.x >> 1) * ((long long)velocity.x >> 1);
    x_squared = x_product >> 14;
    difference.z = (int)(x_product >> 32) >> 14;
    z_product = ((long long)velocity.z >> 1) * ((long long)velocity.z >> 1);
    z_squared = z_product >> 14;
    distance_low = (int)z_squared + (int)x_squared;
    x_high = difference.z;
    distance_squared_low = distance_low;
    distance_high = x_high + ((int)(z_product >> 32) >> 14) +
                    ((unsigned int)((int)z_squared + (int)x_squared) < (unsigned int)z_squared);
    distance_squared_high = distance_high;
    reach = radius + move_speed;
    reach_high = reach >> 31;
    is_below = distance_low < (unsigned int)reach;
    if (distance_high - (reach_high + is_below) < 0 !=
        (distance_high < reach_high != distance_high - reach_high < 0 !=
         (distance_high - reach_high < is_below != distance_high - reach_high - is_below < 0))) {
      next_index = (Entity *)(*(unsigned short *)&current_waypoint + patrol_step);
      current_waypoint = (int)next_index;
      if (Math_IsInRange(0, waypoint_count, (Entity *)(short)(int)next_index, (char *)distance_high) == 0) {
        if (is_loop == 0) {
          step = *(short *)&patrol_step;
          *(short *)&patrol_step = -step;
        }
        current_waypoint = (short)(*(unsigned short *)&current_waypoint + patrol_step) % waypoint_count;
      }
      return 1;
    }
    velocity.y = 0;
    velocity.Normalize();
    velocity.Normalize();
    dodge_direction.Normalize();
    dodge_direction.Normalize();
    difference.Scale(&velocity, move_speed);
    new_position.Add(&difference, this->position);
    this->position->Copy2(&new_position);
  }
  return 0;
}

void Entity::PlaceForCutscene() {
  Vec3 position;
  App *app;
  AnimatedModel *model;
  Entity *self_named;
  Entity *self_enemy;
  AnimatedModel *self_model;

  app = GetApp();
  if (app->game->level_number != 0 && app->game->level_number == 1) {
    self_named = this;
    if (STRCMP(self_named->GetName(), "box_splicer_cutscene_5") == 0) {
      self_enemy = this;
      GET_POSITION(self_enemy, &position);
      position.x = -8912896;
      position.z = -4629520;
      position.y = 0x130000;
      model = AT(AnimatedModel *, this, 552);
      self_model = model;
      self_model->SetRotation(0x870000, (int)model->pitch, (int)model->roll);
      SetPosition(&position);
      AT(AnimatedModel *, this, 552)->Update(0, 1);
    }
  }
}

AnimatedEntity *AnimatedEntity::PlayAnimation(int animation, int only_if_new) {
  if (only_if_new != 0 && this->animation == animation) {
    return this;
  }
  this->animation = animation;
  return (AnimatedEntity *)model->PlayAnimationSlot(animation, 1);
}

Enemy *Enemy_PlayDeath(NitroSplicer *enemy) {
  BrewHelpers *helpers;
  App *app;
  App *app2;
  App *app3;
  App *app4;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (enemy->voice_2) {
  case 4:
    app = helpers->GetAppInstance();
    app->game->sound->Play(40);
    break;
  case 1:
    app4 = helpers->GetAppInstance();
    app4->game->sound->Play(37);
    break;
  case 2:
    app3 = helpers->GetAppInstance();
    app3->game->sound->Play(39);
    break;
  case 3:
    app2 = helpers->GetAppInstance();
    app2->game->sound->Play(38);
    break;
  }
  return enemy->model->PlayAnimationSlot(6, 0);
}

int Enemy_PlayMovingSound(Enemy *enemy) {
  int moving;
  App *app;

  if (enemy->is_active != 0) {
    moving = enemy->moving;
    if (moving != 0 && GetApp()->game->level->frame % 3 == 0) {
      app = GetApp();
      app->game->sound->Play(78);
    }
  }
  return 0;
}

int Enemy_ResumeAfterHit(SecurityCamera *enemy) {
  enemy->state_timer = 100;
  enemy->model->ResumeAnimation(1, 0);
  return 0;
}

void Enemy_ResumeAnimation(Enemy *enemy) {
  enemy->is_visible->ResumeAnimation(1, 0);
  enemy->variant_2 = NULL;
}

int Enemy_ResumeAnimation2(Enemy *enemy) {
  enemy->is_visible->ResumeAnimation(1, 0);
  if (enemy->unknown_149 == 2) {
    enemy->is_hidden = 0;
  }
  return 0;
}

int Enemy_ResumeAnimation3(Enemy *enemy) {
  if (enemy->model->GetAnimationSlot() == 19) {
    enemy->model->GetCurrentFrame(1, 0);
  }
  return 0;
}

void Enemy_ResumeAnimationAndClear(Enemy *enemy) {
  enemy->is_visible->ResumeAnimation(1, 0);
  enemy->variant_2 = NULL;
}

int Enemy_ResumeIfFlagged(BigDaddy *enemy) {
  AnimatedModel *brain;

  if ((*(Vec3 *)&enemy->little_sister).x != 0) {
    brain = enemy->state_machine_2;
    brain->ForceState(4);
  }
  return 0;
}

int Enemy_ResumeStateAfterAnimation(Player *enemy) {
  PlayerStateMachine *machine;

  if (enemy->hand_model->IsAnimationFinished(1, 0) != 0) {
    machine = (PlayerStateMachine *)(Player *)(*(PointList *)&enemy->inventory.item_type).waypoints;
    machine->SwitchToState((Player *)machine->previous_state);
  }
  return 1;
}

int Enemy_RunUntilAnimationEnds(SecurityBot *enemy) {
  if (enemy->model->IsAnimationFinished(1, 0) == 0) {
    enemy->UpdateFloorHeight();
  }
  return 0;
}

int Enemy_SetFastAnimation(NitroSplicer *enemy) {
  enemy->model->MoveForward(0x30000);
  return 1;
}

void LittleSister::SetVentApproach() {
  Vec3 direction_copy;
  Vec3 direction;
  Vec3 point;
  PlayerView2 **rotation;
  Vec3 *approach_point;
  int yaw;
  int yaw_size;
  int new_yaw;
  int back_yaw;

  rotation = (PlayerView2 **)&unknown_2bc;
  approach_point = &unknown_2b0;
  yaw = (int)AT(AnimatedModel *, (Entity *)vent, 624)->yaw;
  if (yaw <= -11141120 && yaw >= -12451840) {
    direction.z = -65536;
    direction.x = 0;
    direction.y = 0;
    direction_copy.Copy2(&direction);
    direction.Scale(&direction_copy, 0xa0000);
    point.Add(((Entity *)vent)->position, &direction);
    approach_point->Copy2(&point);
    unknown_2b0.y -= 0xe0000;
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
      direction_copy.Copy2(&direction);
      direction.Scale(&direction_copy, 0xa0000);
      point.Add(((Entity *)vent)->position, &direction);
      approach_point->Copy2(&point);
      unknown_2b0.y -= 0xe0000;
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
    direction_copy.Copy2(&direction);
    direction.Scale(&direction_copy, 0xa0000);
    point.Add(((Entity *)vent)->position, &direction);
    approach_point->Copy2(&point);
    unknown_2b0.y -= 0xe0000;
    direction.x = back_yaw;
  }
  direction.y = 0;
  direction.z = 0;
  ((Vec3 *)rotation)->Copy2(&direction);
}

int Enemy_StartIdle(SecurityBot *enemy) {
  if (enemy->hack_status == 2) {
    GetApp()->game->level->show_countdown = 0;
  }
  enemy->model->ResumeAnimation(1, 0);
  return 0;
}

int Enemy_StartIdleIfFree(SecurityCamera *enemy) {
  AnimatedModel *model;

  if (enemy->sees_target == 0) {
    model = enemy->model;
    model->ResumeAnimation(1, 0);
  }
  return 0;
}

int Enemy_StartSpecialAnimation(BigDaddy *enemy) {
  if (enemy->model->GetAnimationSlot() != 13) {
    enemy->model->PlayAnimationSlot(13, 0);
  }
  return 0;
}

int Enemy_StartWaiting(ThuggishSplicer *enemy) {
  if (enemy->model->GetAnimationSlot() != 18) {
    enemy->model->PlayAnimationSlot(18, 1);
  }
  enemy->sidestep_count = 5;
  return 0;
}

void Enemy_StartWalking(Enemy *enemy, char *speed) {
  if (enemy->model->GetAnimationSlot() != 7) {
    enemy->model->PlayAnimationSlot(7, 1);
  }
  enemy->model->MoveRight((int)speed);
}

int Entity::TryStartAttack() {
  int solid;
  int busy;
  SecurityBotStateMachine *brain;
  int is_started;

  is_started = 0;
  if (AT(unsigned char, this, 329) != 2) {
    solid = is_active_2;
    if (solid != 0) {
      if (is_dead == NULL) {
        busy = AT(int, this, 1036);
        if (busy == 0) {
          brain = AT(SecurityBotStateMachine *, this, 828);
          is_started = 1;
          brain->SetState(3);
        }
      }
    }
  }
  return is_started;
}

int Enemy_UpdateFacingPose(ThuggishSplicer *enemy) {
  if (enemy->model->GetAnimationSlot() != 9 && enemy->model->GetAnimationSlot() != 9) {
    enemy->model->PlayAnimationSlot(9, 0);
  }
  enemy->model->FaceDirection((Vec3 *)((int)enemy + 720));
  return 0;
}

int Enemy_UpdateHurtTimer(NitroSplicer *enemy) {
  int time_left;
  NitroStateMachine *brain;
  int next_state;

  time_left = enemy->time_left - 1;
  enemy->time_left = time_left;
  if (time_left <= 0 || (enemy->is_in_hazard != 0 && time_left <= 30)) {
    enemy->time_left = 0;
    brain = enemy->kind;
    if (enemy->respawns == 0) {
      next_state = 9;
    } else {
      next_state = 0;
    }
    NitroStateMachine_ForceState(brain, next_state);
  }
  return 0;
}

int Enemy_UpdatePatrol(NitroSplicer *enemy) {
  if (enemy->is_alerted == 0 && Enemy_IsTargetInSight((int)enemy) != 0 && GetApp()->game->level->frame % 5 == 0) {
    enemy->Alert();
  }
  if (enemy->waypoint_count <= 1) {
    if (enemy->model->GetAnimationSlot() != 0) {
      enemy->model->PlayAnimationSlot(0, 1);
    }
  } else {
    enemy->model->MoveForward(0x18000);
  }
  return 1;
}

void Entity::UpdatePatrolLength() {
  Vec3 start;
  Vec3 end;
  Vec3 direction;
  int difference[3];

  start.x = unknown_110;
  start.y = 0;
  start.z = unknown_118;
  end.x = unknown_11c;
  end.y = 0;
  end.z = unknown_124;
  ((Vec3 *)difference)->Subtract(&end, &start);
  direction.Copy2((Vec3 *)difference);
  direction.Length();
  unknown_94 = GetApp()->game->level->collision->tree->GetDistance(&start, &end);
}

int Enemy_UpdateRun(NitroSplicer *enemy) {
  if (enemy->is_alerted == 0 && Enemy_IsTargetInSight((int)enemy) != 0) {
    enemy->Alert();
  }
  enemy->model->MoveForward(0x30000);
  return 1;
}

int Enemy_UpdateStun(BigDaddy *enemy) {
  if (enemy->harvest_timer > 0) {
    enemy->harvest_timer--;
    if (enemy->model->GetAnimationSlot() != 0 && enemy->model->IsAnimationFinished(1, 0) != 0) {
      enemy->PlayAnimation(0, 0);
    }
  } else {
    enemy->harvest_timer = 0;
    enemy->PlayAnimation(16, 1);
    enemy->FindPathTo(enemy->target);
  }
  return 0;
}

void BigDaddy::UpdateTargetAngle() {
  Vec3 offset;
  Vec3 target_position;
  Vec3 position;
  int x;
  int z;
  char *angle;
  BigDaddy *object;

  GET_POSITION(target, &target_position);
  object = this;
  GET_POSITION(object, &position);
  offset.Subtract(&target_position, &position);
  if (AbsInt(offset.y) >= 0xc0000) {
    target_distance_squared = 0x40000000;
    angle_to_target = NULL;
  } else {
    x = offset.x >> 16;
    z = offset.z >> 16;
    offset.y = 0;
    target_distance_squared = z * z + x * x;
    offset.Normalize();
    angle = (char *)offset.Dot(target->facing);
    angle_to_target = angle;
    angle_to_target = (char *)((int)ArcCos((int)angle) >> 16);
  }
}

int ThuggishSplicer::UpdateTargetDistance() {
  Vec3 from;
  Vec3 to;
  CollisionWorld *collision;
  ThuggishSplicer *object;

  GET_POSITION(target, &from);
  to.Subtract(&from, (Vec3 *)&model->position);
  ((Vec3 *)((int)this + 720))->Copy2(&to);
  collision = GetApp()->game->level->collision;
  object = this;
  GET_POSITION(object, &from);
  GET_POSITION(target, &to);
  distance_to_target = (int)collision->tree->GetDistance(&from, &to);
  if (AbsInt((int)waypoints_passed.y) >= 0xc0000) {
    distance_to_target = 0x10000000;
  }
  return 0;
}

void NitroSplicer::UpdateTargetVisibility(int unused_flag) {
  Vec3 to_target;
  Vec3 target_position;
  Vec3 position;
  int not_seen;
  NitroSplicer *self_enemy;

  GET_POSITION(player_3, &target_position);
  self_enemy = this;
  GET_POSITION(self_enemy, &position);
  to_target.Subtract(&target_position, &position);
  not_seen = 0;
  to_target.Normalize();
  model->FaceDirection(&to_target);
  AnimatedModel_GetForward(&target_position, model);
  if ((int)target_position.Dot(&to_target) < 0) {
    can_see_target_2 = not_seen;
  } else {
    can_see_target_2 = HasLineOfSight();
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

  offset.Subtract(viewer->offset, target->position);
  direction.x = offset.x;
  direction.y = offset.y;
  direction.z = offset.z;
  offset.x >>= 16;
  offset.y >>= 16;
  offset.z >>= 16;
  if (offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x) <= range_squared) {
    direction.y = 0;
    direction.Normalize();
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
    angle = (int)ArcCos((int)facing.Dot(&direction)) * side_sign;
    if (angle >= min_angle && angle <= max_angle) {
      return 1;
    }
  }
  return 0;
}
