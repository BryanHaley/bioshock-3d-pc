// The base of everything placed in a level.

#include "bioshock.h"

NitroSplicer *NitroSplicer::Alert() {
  Entity *voice;

  if (is_alerted != 0) {
    return this;
  }
  is_alerted = 1;
  voice = (Entity *)voice_2;
  switch ((int)voice) {
  default:
    return (NitroSplicer *)voice;
  case 4:
    voice = (Entity *)4;
  case 1:
  case 2:
  case 3:
    break;
  }
  return (NitroSplicer *)voice->PlayAlertSound();
}

void AnimatedEntity::ApplyMovement() {
  Vec3 moved;

  moved.Add(&dodge_direction, position);
  position->Copy2(&moved);
  moved.x = 0;
  moved.y = 0;
  moved.z = 0;
  dodge_direction.Copy2(&moved);
}

int AnimatedEntity::CanSeePoint(Vec3 *point) {
  Vec3 target;
  Vec3 eye;
  int is_visible;
  AnimatedEntity *viewer_object;

  target.x = point->x;
  target.y = point->y;
  target.z = point->z;
  viewer_object = this;
  GET_POSITION(viewer_object, &eye);
  eye.y += 0x10000;
  is_visible = 0;
  if (GetApp()->game->level->collision->tree->TraceMovement(&eye, &target, this, 5)->kind != 1) {
    is_visible = 1;
  }
  if (is_visible != 0) {
    return 1;
  }
  return is_visible;
}

int Entity::CollectVents() {
  Entity *first_vent;
  EntityList *vents;
  Entity *second_vent;

  if (GetApp()->game->level_number == 4) {
    first_vent = GetApp()->game->FindEntityByName("Prop_Vent_1");
    vents = (EntityList *)((int)this + 664);
    if (first_vent != NULL) {
      vents->Add(first_vent);
    }
    second_vent = GetApp()->game->FindEntityByName("Prop_Vent_2");
    if (second_vent != NULL) {
      vents->Add(second_vent);
    }
  }
  return 0;
}

int Entity_CountDownStateTimer(Entity *entity) {
  if (AT(int, entity, 340) <= 0) {
    return 1;
  }
  AT(int, entity, 340)--;
  return 0;
}

// Walks straight at the target if it is in sight, otherwise plans a route around.
int AnimatedEntity::FindPathTo(Entity *target) {
  Vec3 from;
  Vec3 to;
  int path;
  SectorSlot *sector;
  Sector *sector_data;
  SectorSlot *target_sector;
  Sector *target_sector_data;
  int target_node;
  Vec3 *first_point;
  RayHit *hit;
  Entity *hit_entity;
  int is_blocked;
  AnimatedEntity *located_entity;
  Entity *located_target;
  Entity *seen_target;

  list_2.path_length = 0;
  if (target == NULL) {
    return 0;
  }
  located_entity = this;
  GET_POSITION(located_entity, &from);
  located_target = target;
  GET_POSITION(located_target, &to);
  path = (int)this + 468;
  if (GetApp()->game->level->collision->TraceSight(&from, &to, this, 5)->kind != 1) {
    ((PointList *)path)->Append(target->position);
  } else {
    GetApp()->game->IsEntityInWater(this);
    GetApp()->game->IsEntityInWater(target);
    if (sector_index != -1) {
      sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
      sector_data = sector->sector;
      start_node = GetApp()->game->level->pathfinder->FindNearestNodeInArea((AnimatedEntity *)(int *)this, sector_data);
    }
    if (target->sector_index != -1) {
      target_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[target->sector_index];
      target_sector_data = target_sector->sector;
      target->start_node =
          GetApp()->game->level->pathfinder->FindNearestNodeInArea((AnimatedEntity *)(int *)target, target_sector_data);
    }
    if (start_node == -1) {
      return 0;
    }
    target_node = target->start_node;
    if (target_node == -1 || GetApp()->game->level->pathfinder->FindPath(start_node, target->start_node) == 0) {
      return 0;
    }
    GetApp()->game->level->pathfinder->BuildWaypoints((PointList *)path);
    first_point = (Vec3 *)((int)list_2.waypoints + (list_2.path_length - 1) * 12);
    from.x = first_point->x;
    from.y = first_point->y;
    from.z = first_point->z;
    seen_target = target;
    GET_POSITION(seen_target, &to);
    to.y += 0x10000;
    hit = GetApp()->game->level->collision->TraceSight(&from, &to, this, 5);
    switch (*(signed char *)hit) {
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
      ((PointList *)path)->Append(target->position);
      path_index = 0;
    }
  }
  path_index = 0;
  return 1;
}

int Entity_FinishAnimation(Entity *entity) {
  int is_done;

  is_done = AT(AnimatedModel *, entity, 552)->IsAnimationFinished(1, 0);
  if (is_done != 0) {
    AT(AnimatedModel *, entity, 552)->GetFrameCount(1, 0);
    AT(AnimatedModel *, entity, 552)->GetCurrentFrame(1, 0);
    AT(AnimatedModel *, entity, 552)->GetAnimationSlot();
    return 1;
  }
  return 0;
}

int Entity::GetDistanceTo(Vec3 *point) {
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
  GET_POSITION(AT(Target3 *, this, 728), &position);
  ((Vec3 *)&offset)->Subtract(&position, &target);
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

int Entity::GetHorizontalDistance(Vec3 *point) {
  Vec3 target;
  Offset3 offset;
  Vec3 position;
  int squared_distance;
  long long z_squared;
  long long x_squared;

  target.x = point->x;
  target.y = point->y;
  target.z = point->z;
  GET_POSITION(AT(Block39 *, this, 700), &position);
  ((Vec3 *)&offset)->Subtract(&position, &target);
  x_squared = ((long long)offset.unknown_0 >> 1) * ((long long)offset.unknown_0 >> 1) >> 14;
  z_squared = ((long long)offset.unknown_8 >> 1) * ((long long)offset.unknown_8 >> 1) >> 14;
  squared_distance = (int)z_squared + (int)x_squared;
  if (*(long long *)table_22 < z_squared + x_squared) {
    squared_distance = *(int *)table_22;
  }
  return Fixed_Sqrt(squared_distance) >> 16;
}

char *Entity::GetName() { return ((char *)((int)this + 8)); }

PointValue Entity::GetPosition() { return *position; }

void Entity_GetPreviousPosition(Vec3 *out, Entity *entity) {
  Vec3 *previous_position;

  previous_position = &entity->previous_position;
  out->x = previous_position->x;
  out->y = previous_position->y;
  out->z = previous_position->z;
}

int OilSlick::HandleMessage(EntityMessage *message, int) {
  int is_triggered;
  Vec3 *point;
  Vec3 *trail_position;

  if (((Message5 *)message)->id == 54) {
    is_triggered = this->is_triggered;
    if (is_triggered == 0) {
      this->is_triggered = 1;
      path_points.unknown_4 = (Block21 *)50;
      GetApp()->game->level->trail_timer = 50;
      GetApp()->game->level->trail_source = this;
      point = ((Message5 *)message)->data;
      trail_position = &GetApp()->game->level->trail_position;
      trail_position->x = point->x;
      trail_position->y = point->y;
      trail_position->z = point->z;
    }
  }
  return 1;
}

int Entity_IsHackFinished(Entity *entity) {
  unsigned char status;
  int finished;

  if (entity->is_dead != 0) {
    return 1;
  }
  if (AT(unsigned char, entity, 329) == 1) {
    finished = 0;
    if (GetApp()->game->level->state == 6) {
      entity->is_stunned = 1 - finished;
      return finished;
    }
  }
  status = *(signed char *)(unsigned char *)((int)entity + 329);
  if (status == 2 || status == 3) {
    finished = 1;
    if (status == 3) {
    reset_status:;
      AT(unsigned char, entity, 329) = 0;
      finished = 1;
      entity->is_stunned = 1 - finished;
      return finished;
    }
    entity->is_stunned = 1 - finished;
    return finished;
  }
  if (status != 0) {
    AT(int, entity, 340) = 0;
    goto reset_status;
  }
  finished = 0;
  Entity_CountDownStateTimer(entity);
  if (AT(int, entity, 340) == 1) {
    finished = 1;
    entity->is_stunned = 1 - finished;
    return finished;
  }
  entity->is_stunned = 1 - finished;
  return finished;
}

// True when the player is close to the object and facing it.
int Prop::IsPlayerFacing() {
  Vec3 camera_position;
  Vec3 own_position;
  Vec3 player_heading;
  Vec3 to_entity;
  Vec3 temp;
  Vec3 player_position;
  Vec3 entity_position;
  unsigned char type;
  App *(*get_app)(...);
  Prop *entity_object;
  Prop *entity_object2;
  Prop *entity_object3;

  Camera_GetViewPosition(&temp, GetApp()->game->level->camera);
  camera_position.Copy2(&temp);
  entity_object = this;
  GET_POSITION(entity_object, &temp);
  own_position.Copy2(&temp);
  temp.Subtract(&own_position, &camera_position);
  to_entity.Copy2(&temp);
  to_entity.Normalize();
  Entity_GetFacing(&temp, player);
  player_heading.Copy2(&temp);
  type = *(signed char *)&prop_kind;
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (type == 40 || (type == 30 || type == 19)) {
    if ((int)get_app()->game->level->collision->tree->GetDistance(&camera_position, &own_position) < 0x190000 &&
        (int)player_heading.Dot(&to_entity) > 0) {
      GET_POSITION(player, &player_position);
      entity_object2 = this;
      GET_POSITION(entity_object2, &entity_position);
      temp.Subtract(&player_position, &entity_position);
      Entity_GetFacing(&player_position, player);
      temp.y = 0;
      player_position.y = 0;
      temp.Normalize();
      player_position.Normalize();
      if ((unsigned int)(((int)ArcCos((int)temp.Dot(&player_position)) >> 16) - 161) < 39) {
        return 1;
      }
    }
  } else if ((int)get_app()->game->level->collision->tree->GetDistance(&camera_position, &own_position) < 0x1e0000) {
    GET_POSITION(player, &player_position);
    entity_object3 = this;
    GET_POSITION(entity_object3, &entity_position);
    temp.Subtract(&player_position, &entity_position);
    if (AbsInt(temp.y) <= 0x100000) {
      Entity_GetFacing(&player_position, player);
      temp.y = 0;
      player_position.y = 0;
      temp.Normalize();
      player_position.Normalize();
      if ((unsigned int)(((int)ArcCos((int)temp.Dot(&player_position)) >> 16) - 161) < 39) {
        return 1;
      }
    }
  }
  return 0;
}

int LittleSister::IsWithinRange(Threat *other, int range_squared) {
  Vec3 delta;

  delta.Subtract(position, other->offset);
  delta.x >>= 16;
  delta.y >>= 16;
  delta.z >>= 16;
  if (delta.z * delta.z + (delta.y * delta.y + delta.x * delta.x) > range_squared) {
    return 0;
  }
  return 1;
}

// Steps toward a target, or toward where it was last seen; true once close enough.
int Entity::MoveToward(int *target, Vec3 *direction, int speed, int range_squared) {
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
  GET_POSITION(located_target, &target_position);
  located_entity = this;
  GET_POSITION(located_entity, &position);
  ((Vec3 *)&difference)->Subtract(&target_position, &position);
  direction->Copy2((Vec3 *)&difference);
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
  trace_entity = this;
  GET_POSITION(trace_entity, &target_position);
  trace_target = target;
  GET_POSITION(trace_target, &position);
  difference.unknown_0 = NULL;
  destination = (Vec3 *)((int)this + 164);
  step = speed >> 6;
  if (collision->TraceMovement(&target_position, &position, this, difference.unknown_0)->kind != 1) {
    seen_target = target;
    GET_POSITION(seen_target, &target_position);
    new_destination = &target_position;
  } else {
    blocked_entity = this;
    GET_POSITION(blocked_entity, &target_position);
    position.Subtract(destination, &target_position);
    destination = direction;
    new_destination = &position;
  }
  destination->Copy2(new_destination);
  direction->Normalize();
  this->position->x += ((direction->x >> 6) * step >> 10) * 64;
  z_slot = (ZSlot **)&this->position->z;
  *z_slot = &(*z_slot)[(direction->z >> 6) * step >> 10];
  return 0;
}

BrewHelpers *GrenadeLauncher::ApplyUpgrade(int message) {
  if (message == 5) {
    zero = 1;
  } else if (message == 6) {
    damage_bonus = GetApp()->game->level->values->unknown_d0;
  }
}

int Entity_RaiseSlightly(SecurityBot *entity) {
  Vec3 position;
  SecurityBot *self_entity;

  self_entity = entity;
  GET_POSITION(self_entity, &position);
  position.y += 16384;
  entity->SetPosition(&position);
  entity->state_timer = 50;
  return 0;
}

void Entity::RenderPlayerBox() {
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
  Entity *entity_one;
  Entity *entity_two;
  Entity *entity_three;
  Entity *entity_four;
  Entity *entity_five;
  Entity *entity_six;
  int *player_one;
  Entity *entity_seven;
  int *player_two;
  int *player_three;
  Entity *entity_eight;
  int *player_four;
  Quad *drawn_quad;
  Quad *doomed_quad;

  player = (int *)GetApp()->game->FindEntityByName("player");
  quad = new Quad(GetApp()->game->engine);
  entity_one = this;
  GET_POSITION(entity_one, &back_right);
  entity_x = back_right.x;
  entity_two = this;
  GET_POSITION(entity_two, &front_right);
  entity_y = front_right.y;
  entity_three = this;
  GET_POSITION(entity_three, &front_left);
  zero = 0;
  back_left.z = front_left.z - 45454;
  back_left.x = entity_x - 45454;
  back_left.y = entity_y;
  entity_four = this;
  GET_POSITION(entity_four, &front_right);
  right_x = front_right.x + 45454;
  entity_five = this;
  GET_POSITION(entity_five, &front_left);
  right_y = front_left.y;
  entity_six = this;
  GET_POSITION(entity_six, &far_position);
  back_right.z = far_position.z - 45454;
  back_right.x = right_x;
  back_right.y = right_y;
  player_one = player;
  GET_POSITION(player_one, &front_left);
  player_right_x = front_left.x + 45454;
  entity_seven = this;
  GET_POSITION(entity_seven, &far_position);
  player_right_y = far_position.y;
  player_two = player;
  GET_POSITION(player_two, (Vec3 *)&near_position);
  front_right.z = near_position.unknown_8 + 45454;
  front_right.x = player_right_x;
  front_right.y = player_right_y;
  player_three = player;
  GET_POSITION(player_three, &far_position);
  player_left_x = far_position.x;
  entity_eight = this;
  GET_POSITION(entity_eight, (Vec3 *)&near_position);
  left_y = near_position.left_y;
  player_four = player;
  GET_POSITION(player_four, (Vec3 *)&position);
  player_left_z = position.player_left_z;
  front_left.y = left_y;
  front_left.z = player_left_z + 45454;
  front_left.x = player_left_x - 45454;
  quad->SetScale(0x10000, 0x10000, 0x10000);
  quad->SetTranslation(0, 0, 0);
  position.front_right = NULL;
  quad->SetColour(0x10000, 0, 0, (int)position.front_right);
  position.front_right = &front_right;
  quad->SetCorners(&back_left, &back_right, &front_left, position.front_right);
  quad->is_blended = zero;
  drawn_quad = quad;
  drawn_quad->Render();
  if (quad != NULL) {
    doomed_quad = quad;
    delete doomed_quad;
  }
}

void Entity::SetHealth(int health) {
  AT(short, this, 336) = health;
  if (*(unsigned short *)(short *)((int)this + 336) == 0) {
    is_dying = 1;
  }
}

int Entity::SetName(char *name) {
  STRLEN(name);
  return STRCPY(((char *)((int)this + 8)), name);
}

Vec3 *Entity::SetPosition(Vec3 *point) {
  Vec3 *position;

  this->position->x = point->x;
  this->position->y = point->y;
  position = this->position;
  position->z = point->z;
  return position;
}

int Entity::SetType(unsigned int type) {
  unsigned char old_type;
  Entity *this_entity;

  old_type = *(signed char *)&this->type;
  if (old_type != 33) {
    this->type = 33;
    return 33;
  }
  this->type = (signed char)type;
  if (type < 22) {
    EntityList_Append((PendingSectorList *)&GetApp()->game->list_2, this);
    this_entity = this;
    return (int)this_entity->GetName();
  }
  return old_type;
}

Level *Entity::SetupTutorialLoot(int unused_first, int unused_second, int unused_third) {
  App *app;
  unsigned char kind;
  unsigned int index;
  PropSlot *slot;

  app = GetApp();
  if (app->game->level_number == 0) {
    kind = *(signed char *)(unsigned char *)((int)this + 380);
    if (kind == 9) {
      index = 0;
      do {
        slot = (PropSlot *)((int)this + index * 8);
        slot->unknown_14c = index + 1;
        slot->unknown_14e = 0;
        slot->unknown_150 = 0;
        slot->unknown_152 = 0;
        index = (index + 1) & 255;
      } while (index < 3);
      AT(short, this, 332) = 1;
      AT(short, this, 334) = 4;
      AT(short, this, 336) = 2;
      AT(short, this, 338) = 1;
      AT(int, this, 356) = 1;
      AT(int, this, 360) = 0;
      AT(int, this, 364) = 1;
      AT(int, this, 368) = 1;
      AT(short, this, 376) = 0;
      return (Level *)((int)this + 256);
    }
    return (Level *)kind;
  }
  return (Level *)app->game->level_number;
}

// Switches the model off when it is off screen and not moving.
void AnimatedEntity::UpdateModelVisibility() {
  int bounds[4];
  int position[3];
  int motion_y;
  int motion_z;
  int has_model;
  MatrixGroup *planes;
  int plane;
  int distance;
  int radius;
  int inside_kind;
  int is_inside;
  int is_moving;
  AnimatedModel *model;
  int is_visible;
  AnimatedEntity *entity_object;

  entity_object = this;
  GET_POSITION(entity_object, (Vec3 *)position);
  ((Vec3 *)bounds)->Copy2((Vec3 *)position);
  bounds[3] = this->radius;
  if (is_defeated == 0) {
    is_moving = 0;
    if (this->position->x == 0) {
      motion_y = this->position->y;
      if (motion_y == 0) {
        motion_z = this->position->z;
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
  if (is_active != 0) {
    has_model = is_active_2;
    if (has_model != 0) {
      plane = 0;
      planes = GetApp()->game->engine->camera->projection;
      do {
        distance = Plane_DistanceToPoint((Plane *)&((S3797 *)((int)planes + 0))[plane + 2], (Point8 *)bounds);
        if (-bounds[3] > distance) {
          inside_kind = 0;
        apply_result:;
          is_inside = 0;
          if (inside_kind != 0) {
            is_inside = 1;
          }
          if ((is_inside | is_moving) != 0) {
            model = this->model;
            is_visible = 1;
            model->SetAnimationSpeed(is_visible);
            return;
          }
          model = this->model;
          is_visible = 0;
          model->SetAnimationSpeed(is_visible);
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
  model = this->model;
  is_visible = 0;
  model->SetAnimationSpeed(is_visible);
}

// Raises an object step by step and fires a trigger at the top, or lowers it again.
void Prop::UpdateRisingObject() {
  PositionX position_x;
  int position_y[3];
  PositionZ position_z;
  int timer;
  Model *object;
  int z;
  int y;
  BrewHelpers *helpers;
  Game *game;
  char *trigger_name;
  Entity *trigger;
  int dispatcher;
  Model *lowered_object;
  int lowered_z;
  int lowered_y;
  int lower_timer;
  int end_dispatcher;
  Prop *self_up_z;
  Prop *self_up_y;
  Prop *self_up_x;
  Prop *self_down_z;
  Prop *self_down_y;
  Prop *self_down_x;

  trigger = NULL;
  if (use_state != 0) {
    timer = this->timer + 1;
    this->timer = timer;
    if (unknown_214 < 8) {
      if (timer > 25) {
        unknown_214 = (signed char)(unknown_214 + 1);
        object = model;
        self_up_z = this;
        GET_POSITION(self_up_z, (Vec3 *)&position_z);
        z = position_z.z;
        self_up_y = this;
        GET_POSITION(self_up_y, (Vec3 *)position_y);
        y = position_y[1] + 0x40000;
        self_up_x = this;
        GET_POSITION(self_up_x, (Vec3 *)&position_x);
        VCALL(object, MODEL_SET_SCALE)(object, position_x.unknown_0, y, z);
      }
    } else {
      this->timer = 0;
      helpers = (BrewHelpers *)GET_HELPER();
      if (GetApp()->game->level->difficulty_step >= 3) {
        game = helpers->GetAppInstance()->game;
        trigger_name = "zTRIGGER_10";
      } else {
        game = helpers->GetAppInstance()->game;
        trigger_name = "zTRIGGER_4";
      }
      trigger = game->FindEntityByName(trigger_name);
      if (trigger != NULL) {
        dispatcher = (int)GetApp()->game->dispatcher;
        position_z.unknown_0 = NULL;
        SendEntityEvent(dispatcher, this, trigger, 0, 38, position_z.unknown_0);
      }
    }
  }
  if (chosen == 0) {
    return;
  }
  if (unknown_214 != 0) {
    unknown_214 = (signed char)(unknown_214 - 1);
    lowered_object = model;
    self_down_z = this;
    GET_POSITION(self_down_z, (Vec3 *)&position_z);
    lowered_z = position_z.z;
    self_down_y = this;
    GET_POSITION(self_down_y, (Vec3 *)position_y);
    lowered_y = position_y[1];
    self_down_x = this;
    GET_POSITION(self_down_x, (Vec3 *)&position_x);
    VCALL(lowered_object, MODEL_SET_SCALE)(lowered_object, position_x.unknown_0, lowered_y - 0x40000, lowered_z);
  } else {
    lower_timer = this->timer + 1;
    this->timer = lower_timer;
    if (lower_timer <= 50) {
      return;
    }
    chosen = 0;
    this->timer = 0;
    if (GetApp()->game->level->difficulty_step >= 3) {
      trigger = GetApp()->game->FindEntityByName("zTRIGGER_13");
    }
    if (trigger == NULL) {
      return;
    }
    end_dispatcher = (int)GetApp()->game->dispatcher;
    position_z.unknown_0 = NULL;
    SendEntityEvent(end_dispatcher, this, trigger, 0, 38, position_z.unknown_0);
  }
}

AnimatedEntity::AnimatedEntity(char *name) : Character(name) {}

AnimatedEntity::~AnimatedEntity() {
  if (model != NULL) {
    delete model;
    model = NULL;
  }
}

Character::Character(char *name) : Entity(name) {
  Vec3 zero;
  Vec3 *velocity;
  Vec3 *step;

  Array_Construct((int)this + 320, (int)this + 416, 12, (int)Vec3_Create);
  PointList_Create(&list);
  PointList_Create(&list_2);
  move_speed = 0x10000;
  velocity = &this->velocity;
  zero.x = 0;
  zero.y = 0;
  zero.z = 0;
  step = &this->step;
  velocity->Copy2(&zero);
  zero.Scale(velocity, move_speed);
  step->Copy2(&zero);
  current_waypoint = 0;
  *(short *)&patrol_step = 1;
}

Character::~Character() {
  ((PointerList *)&list_2)->DestroyItems(0);
  ((PointerList *)&list)->DestroyItems(0);
  Array_Destruct((int)this + 404, (int)this + 308, -12, (int)PointSlot_Destroy);
}

Entity::Entity(char *name) {
  App *app;
  unsigned short next_id;

  is_moving = 0;
  Array_Construct((int)&(*(BoundingBox *)&unknown_a4.y).range_step, (int)&(*(BoundingBox *)&unknown_a4.y).min_z, 12,
                  (int)Vec3_Create);
  app = GetApp();
  next_id = app->game->unknown_90;
  app->game->unknown_90 = next_id + 1;
  *(short *)&id = next_id + 1;
  Entity::SetName(name);
  EntityList_Append((PendingSectorList *)((int)GetApp()->game + 4), this);
  unknown_58 = 0;
  unknown_5c = 0;
  is_solid = 1;
  min_x = 0;
  type = 33;
  is_awake = 1;
  is_dead = 0;
  sector_index = 255;
  start_node = -1;
  is_dying = 0;
  is_hidden = 0;
  is_triggered = 0;
  is_stunned = 0;
}

Entity::~Entity() {
  int list_index;
  EntityEntry *list_slot;
  Game *game;
  unsigned int i;
  Entity **entries;
  Entity *next;
  int table_index;
  EntitySlot *table_slot;

  if (type < 22) {
    list_index = ((IntList *)&GetApp()->game->list_2)->IndexOf(this);
    list_slot = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[list_index];
    list_slot->entity = NULL;
    game = GetApp()->game;
    for (i = list_index + 1; *(unsigned int *)&(*(PendingSectorList *)&game->list_2).count > i; i++) {
      entries = (*(PendingSectorList *)&game->list_2).items;
      next = entries[i];
      *(int *)((int)&entries[i] - 4) = (int)next;
    }
    (*(PendingSectorList *)&game->list_2).count = (*(PendingSectorList *)&game->list_2).count - 1;
  }
  table_index = ((IntList *)((int)GetApp()->game + 4))->IndexOf(this);
  table_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[table_index];
  table_slot->entity = NULL;
  (Quad *)Array_Destruct((int)&(*(BoundingBox *)&unknown_a4.y).offset_6.z, (int)this + 164, -12,
                         (int)PointSlot_Destroy);
}

Machine::Machine(char *name) : Entity(name) {
  App *app;
  App *app2;

  Array_Construct((int)this + 608, (int)this + 704, 12, (int)Vec3_Create);
  found_target = GetApp()->game->FindEntityByName("player");
  health = 100;
  hack_status = 0;
  *(unsigned char *)&hover_direction = 1;
  hover_steps = 0;
  pending_damage = 15;
  unknown_2dc = 0;
  target = NULL;
  unknown_2e0 = 0;
  STRCPY(((char *)((int)this + 496)), table_57);
  STRCPY(((char *)((int)this + 536)), table_57);
  is_in_reach = 0;
  has_action_text = 0;
  has_label_text = 0;
  app = GetApp();
  *(int *)&hint_x = app->game->renderer->GetWidth() >> 1;
  app2 = GetApp();
  *(int *)&hint_y = app2->game->renderer->GetHeight() >> 1;
  spread_step = 0;
  was_hit = 0;
  unknown_2e4 = 50;
}

Machine::~Machine() {
  int *cleared;

  cleared = NULL;
  if (model != NULL) {
    delete model;
    model = (AnimatedModel *)cleared;
  }
  ((BoundingBox *)((int)this + 608))->Destroy(0);
}

void Timer::CacheHandle() {
  Timer *self;

  self = this;
  unknown_4 = self->Method4();
}

void OrientedNode::MoveAlongDirection(char *distance) {
  Vec3 step;
  Vec3 new_position;

  ((Vec3 *)((int)this + 184))->Normalize();
  step.Scale((Vec3 *)((int)this + 184), (int)distance);
  new_position.Add((Vec3 *)((int)this + 172), &step);
  ((Vec3 *)((int)this + 172))->Copy2(&new_position);
}

int TriggerZone::HandleMessage(EntityMessage *message, int) {
  int found_index;
  int is_done;
  int i;
  Entry *entry;

  if (((Message7 *)message)->unknown_8 == 38) {
    is_done = is_entered;
    if (is_done == 0) {
      for (i = 0; action_total > i; i = (short)(i + 1)) {
        entry = (Entry *)((int)actions + i * 4);
        TriggerZone_GetActionHandler((int)level_events, AT(short, entry->message, 4), 0, &found_index);
        if (*(unsigned int *)&action_handlers.index < (unsigned int)action_total) {
          IntList_Add(&action_handlers, found_index);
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
