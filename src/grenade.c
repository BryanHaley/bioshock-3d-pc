// Thrown grenades and what they hit.

#include "bioshock.h"

Grenade *Grenade_Create(Grenade *grenade) {
  Model *model;

  if (grenade == NULL) {
    grenade = (Grenade *)operator_new(456);
    if (grenade == NULL) {
      grenade = NULL;
      return grenade;
    }
  }
  EntityBase_Create((EntityBase *)grenade, "Granide");
  grenade->methods = (int)Grenade_methods;
  grenade->position = (int)&grenade->offset;
  model = Model_Create(NULL, GetApp()->game->engine);
  grenade->model = model;
  Model_Load((ModelView *)model, "grenade_nitrosplicer.m3d");
  grenade->unknown_1b8 = 0;
  grenade->unknown_160 = 1;
  Entity_SetType((EntityView5 *)grenade, 32);
  grenade->radius = 0x40000;
  grenade->is_solid = 1;
  grenade->holder = (Holder4 *)Game_FindEntityByName(GetApp()->game, "player");
  return grenade;
}

// Hurts everyone near the blast, knocks loose hanging objects, sets off trigger zones and removes the grenade.
void Grenade_Explode(Grenade *grenade, Vec3 *position) {
  Vec3 blast_position;
  Vec3 target_position;
  int damage;
  int object_position[2];
  int forward_x;
  int throw_x;
  Vec3 grenade_location;
  Vec3 to_object;
  char target_name[76];
  int entity_total;
  unsigned int index;
  unsigned int i;
  Group *group;
  unsigned int j;
  Group *current_group;
  GroupEntry *group_entry;
  Entity *object;
  int is_prop_active;
  unsigned char prop_kind;
  CollisionWorld *prop_collision;
  int is_prop_in_range;
  int object_y;
  int grenade_y;
  int object_z;
  int grenade_z;
  int throw_z;
  Enemy *splicer;
  App *app;
  Entity *linked_target;
  BrewHelpers *helpers;
  Vec3 *grenade_position;
  App *app2;
  CollisionMap *map;
  Sector *sector;
  unsigned int sector_entity_count;
  unsigned int slot;
  Entity **entities;
  EntityEntry *entry;
  Entity *victim;
  unsigned char victim_type;
  CollisionWorld *collision;
  int is_in_range;
  unsigned char thrower_type;
  int thrower_kind;
  int new_damage;
  Entity *blast_prop;
  Entity *thrown_prop;
  Entity *self_victim;

  blast_position.x = position->x;
  blast_position.y = position->y;
  blast_position.z = position->z;
  index = 0;
  entity_total = GetApp()->game->pending_sector_list.count;
  for (; index < (unsigned int)(entity_total & 255); index = (index + 1) & 255) {
    entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
    victim = entry->entity;
    victim_type = *(signed char *)&victim->type;
    if ((victim->is_solid == 0 || (unsigned int)(victim_type - 14) >= 3) && victim_type != 0 &&
        (unsigned int)(victim_type - 10) >= 2) {
      if ((unsigned int)(victim_type - 2) >= 5) {
        goto next_victim;
      }
    }
    collision = GetApp()->game->level->collision;
    self_victim = victim;
    VCALL(self_victim, ENTITY_GET_POSITION)(&target_position, self_victim);
    if ((int)CollisionWorld_GetDistance(collision, &target_position, (Vec3 *)&grenade->model->position) <=
        grenade->radius + 0xf0000) {
      is_in_range = 1;
    } else {
      is_in_range = 0;
    }
    if (is_in_range != 0) {
      thrower_type = *(signed char *)&grenade->thrower->type;
      if (thrower_type == 0 && victim_type != 0) {
        new_damage = 70;
        damage = new_damage;
      } else if (thrower_type == 15) {
        damage = GetApp()->game->level->values->unknown_3f;
        thrower_kind = grenade->thrower->splicer_kind;
        if (thrower_kind == 4) {
          new_damage = GetApp()->game->level->values->unknown_bd;
          damage = new_damage;
        }
      } else if (thrower_type == 2) {
        new_damage = GetApp()->game->level->values->big_daddy_projectile_damage;
        damage = new_damage;
      }
      SendEntityEvent(GetApp()->game->dispatcher, (Entity *)grenade, victim, 0, 17, (char *)&damage);
      if (victim_type == 0) {
        Vec3_Copy(&blast_position, victim->position);
        Entity_GetFacing((Vec3 *)&forward_x, victim);
        blast_position.x += ((forward_x >> 6) * 2048 >> 10) * 64;
        Entity_GetFacing((Vec3 *)&forward_x, victim);
        blast_position.z += ((object_position[1] >> 6) * 2048 >> 10) * 64;
        blast_position.y += (int)victim->height >> 1;
      }
    }
  next_victim:;
  }
  if (grenade->thrower->type == 0) {
    for (i = 0; *(unsigned int *)&GetApp()->game->water_sectors.count > i; i = (i + 1) & 255) {
      for (j = 0; (group = (Group *)&GetApp()->game->water_sectors.items[i])->area->entity_count > j;
           j = (j + 1) & 255) {
        current_group = (Group *)&GetApp()->game->water_sectors.items[i];
        group_entry = (GroupEntry *)&current_group->area->entities[j];
        object = group_entry->entity;
        if (object->type == 30) {
          is_prop_active = object->is_solid;
          if (is_prop_active == 0) {
            prop_kind = object->prop_kind;
            if (prop_kind == 6) {
              if (object->sprite_sheet->unknown_74 != 0) {
                object->is_solid = 1;
              }
              object->is_hidden = 1;
            }
          }
        }
        if (object->type == 30 && object->is_solid != 0 && *(unsigned char *)&object->prop_kind == 6 &&
            object->sprite_sheet->unknown_74 != 0) {
          prop_collision = GetApp()->game->level->collision;
          blast_prop = object;
          VCALL(blast_prop, ENTITY_GET_POSITION)(&target_position, blast_prop);
          if ((int)CollisionWorld_GetDistance(prop_collision, &target_position, (Vec3 *)&grenade->model->position) <=
              grenade->radius + 0x1e0000) {
            is_prop_in_range = 1;
          } else {
            is_prop_in_range = 0;
          }
          if (is_prop_in_range != 0) {
            thrown_prop = object;
            VCALL(thrown_prop, ENTITY_GET_POSITION)(&grenade_location, thrown_prop);
            Vec3_Copy((Vec3 *)object_position, &grenade_location);
            VCALL(grenade->holder, 28)(&grenade_location, grenade->holder);
            object_y = object_position[1];
            grenade_y = grenade_location.y;
            object_z = damage;
            grenade_z = grenade_location.z;
            to_object.x = grenade_location.x - *object_position;
            to_object.y = grenade_y - object_y;
            to_object.z = grenade_z - object_z;
            Vec3_Copy((Vec3 *)&throw_x, &to_object);
            Vec3_Normalize((Vec3 *)&throw_x);
            throw_z = forward_x;
            *object_position += (40960 * (throw_x >> 6) >> 10) * 64;
            damage += (40960 * (throw_z >> 6) >> 10) * 64;
            object_position[1] = blast_position.y;
            object->sprite_sheet->unknown_74 = 0;
            object->is_hidden = 0;
            splicer = (Enemy *)Game_FindEntityByName(GetApp()->game, "Splicer_Bread_3");
            if (splicer != NULL) {
              splicer->is_solid = 0;
            }
            Player_StopVoiceLine((PlayerView8 *)GetApp()->game->level->player);
            app = GetApp();
            VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 9);
            Effects_Add(GetApp()->game->level->effects, 16, (Vec3 *)object_position, 6, (OwnerObject *)object);
            STRCPY(target_name, object->unknown_159);
            linked_target = Game_FindEntityByName(GetApp()->game, target_name);
            if (linked_target != NULL) {
              helpers = (BrewHelpers *)GetApp()->game->level->player;
              SendEntityEvent(GetApp()->game->dispatcher, (Entity *)helpers, linked_target, 0, 38, NULL);
            }
          }
        }
        if (object->type == 28) {
          grenade_position = (Vec3 *)grenade->position;
          if (grenade_position->x >= object->unknown_1a0 && grenade_position->x <= object->unknown_1ac &&
              grenade_position->y >= object->unknown_1a4 && grenade_position->y <= object->unknown_1b0 &&
              grenade_position->z >= object->unknown_1a8 && grenade_position->z <= object->unknown_1b4) {
            Vec3_Copy(&target_position, (Vec3 *)grenade->position);
            GetApp()->game->level->trail_timer = 50;
            GetApp()->game->level->trail_source = object;
            target_position.y = grenade->holder->unknown_68->unknown_4 + 0x20000;
            Vec3_Copy(&GetApp()->game->level->trail_position, &target_position);
          }
        }
      }
    }
  }
  app2 = GetApp();
  VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 9);
  Effects_Add(GetApp()->game->level->effects, 16, &blast_position, 6, NULL);
  map = (CollisionMap *)GetApp()->game->level->collision->tree;
  if (*(short *)&grenade->sector != -1) {
    sector = (Sector *)((int)map->sectors + *(short *)&grenade->sector * 40);
    sector_entity_count = sector->entity_count;
    slot = 0;
    while (sector_entity_count > slot) {
      if ((int)sector->entities[slot] != (int)grenade) {
        slot++;
        continue;
      }
    remove_from_sector:;
      if (slot != -1) {
        for (;;) {
          slot++;
          if (*(unsigned int *)&sector->entity_count <= slot) {
            break;
          }
          entities = sector->entities;
          *(int *)((int)&entities[slot] - 4) = (int)entities[slot];
        }
        sector->entity_count--;
      }
      grenade->sector = 65535;
      grenade->is_solid = 0;
      return;
    }
    slot = -1;
    goto remove_from_sector;
  }
  grenade->sector = 65535;
  grenade->is_solid = 0;
}

// Moves a thrown grenade, bounces it off walls and blows it up on a floor or an enemy.
int Grenade_Fly(Grenade *grenade) {
  Vec3 position;
  Vec3 impact_position;
  Vec3 surface_normal;
  Vec3 reflected;
  Vec3 cross;
  unsigned char speed;
  int direction_x;
  int step_z;
  int step_length;
  int fall_y;
  Model *model;
  CollisionWorld *collision;
  Entity *thrower;
  TraceHit *hit;
  int abs_y;
  int abs_y_again;
  int normal_x;
  int new_z;
  int target_y;
  int target_height;

  speed = *(signed char *)&grenade->speed;
  Vec3_Copy(&grenade->previous_position, (Vec3 *)&grenade->model->position);
  Vec3_Copy(&position, (Vec3 *)&grenade->model->position);
  direction_x = grenade->direction.x >> 6;
  if (grenade->has_bounced != 0) {
    position.x += (10240 * direction_x >> 10) * 64;
    position.y += (10240 * (grenade->direction.y >> 6) >> 10) * 64;
    step_z = 10240 * (grenade->direction.z >> 6);
  } else {
    step_length = (unsigned int)(speed * 0x10000) >> 6;
    position.x += (direction_x * step_length >> 10) * 64;
    position.y += ((grenade->direction.y >> 6) * step_length >> 10) * 64;
    step_z = (grenade->direction.z >> 6) * step_length;
  }
  position.z += (step_z >> 10) * 64;
  if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, &position, &grenade->origin) >= 0x410000 ||
      grenade->has_bounced != 0) {
    position.y -= 0x30000;
    if (grenade->has_bounced != 0) {
      fall_y = position.y;
      position.y = fall_y - 0x50000;
    }
    grenade->speed = 15;
  }
  VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &position);
  Entity_SetPosition((EntityPosition *)grenade, &position);
  CollisionWorld_UpdateEntitySector(GetApp()->game->level->collision, (Entity *)grenade);
  model = grenade->model;
  collision = GetApp()->game->level->collision;
  thrower = grenade->thrower;
  cross.x = 0;
  hit = CollisionMap_TraceShot((CollisionMap *)collision->tree, &grenade->previous_position, (Vec3 *)&model->position,
                               thrower, cross.x);
  if (hit->kind == 1) {
    abs_y = AbsInt(hit->normal.y);
    if (abs_y > AbsInt(hit->normal.x)) {
      abs_y_again = AbsInt(hit->normal.y);
      if (abs_y_again > AbsInt(hit->normal.z)) {
        grenade->is_thrown = 0;
        Vec3_Copy(&impact_position, &hit->point);
        impact_position.y += 0x90000;
        Grenade_Explode(grenade, &impact_position);
      } else {
        goto bounce;
      }
    } else {
    bounce:;
      grenade->has_bounced = 1;
      VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &grenade->previous_position);
      normal_x = hit->normal.x;
      if ((int)Vec3_Dot(&grenade->direction, &hit->normal) > 0) {
        surface_normal.x = -normal_x;
        surface_normal.y = -hit->normal.y;
        surface_normal.z = -hit->normal.z;
        Vec3_Cross(&cross, &grenade->direction, &surface_normal);
        Vec3_Copy(&impact_position, &cross);
        Vec3_Cross(&cross, &impact_position, &grenade->direction);
        Vec3_Copy(&reflected, &cross);
        if ((int)Vec3_Dot(&grenade->direction, &reflected) > 0) {
        flip_direction:;
          grenade->direction.x = -reflected.x;
          grenade->direction.y = -reflected.y;
          new_z = -reflected.z;
        } else {
        keep_direction:;
          grenade->direction.x = reflected.x;
          grenade->direction.y = reflected.y;
          new_z = reflected.z;
        }
      } else {
        surface_normal.x = normal_x;
        surface_normal.y = hit->normal.y;
        surface_normal.z = hit->normal.z;
        Vec3_Cross(&cross, &grenade->direction, &surface_normal);
        Vec3_Copy(&impact_position, &cross);
        Vec3_Cross(&cross, &impact_position, &grenade->direction);
        Vec3_Copy(&reflected, &cross);
        if ((int)Vec3_Dot(&grenade->direction, &reflected) > 0) {
          goto flip_direction;
        }
        goto keep_direction;
      }
      grenade->direction.z = new_z;
      Vec3_Copy(&position, (Vec3 *)&grenade->model->position);
      position.x += (10240 * (grenade->direction.x >> 6) >> 10) * 64;
      position.y += (10240 * (grenade->direction.y >> 6) >> 10) * 64;
      position.z += (10240 * (grenade->direction.z >> 6) >> 10) * 64;
      position.y -= 0x30000;
    }
    VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &grenade->previous_position);
  } else if (hit->kind == 2) {
    grenade->is_thrown = 0;
    VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &grenade->previous_position);
    VCALL(hit->entity, ENTITY_GET_POSITION)(&reflected, hit->entity);
    Vec3_Copy(&impact_position, &reflected);
    Vec3_Copy(&surface_normal, &grenade->previous_position);
    surface_normal.y = impact_position.y;
    if ((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, &impact_position, &surface_normal) >=
        0xa0000) {
      target_y = impact_position.y;
      target_height = (int)hit->entity->height;
      impact_position.y = target_y + (target_height >> 1);
    } else {
      Vec3_Copy(&impact_position, &grenade->previous_position);
    }
    Grenade_Explode(grenade, &impact_position);
  }
  return grenade->is_thrown;
}

int Grenade_HandleMessage(Grenade *grenade, EntityMessage *message) {
  Vec3 direction;
  FlightState *flight_state;
  UseState *use_state;

  switch (*(unsigned char *)&message->kind) {
  case 22:
    flight_state = (FlightState *)&grenade->is_held;
    flight_state->unknown_0 = 0;
    flight_state->unknown_8 = 1;
  default:
    break;
  case 21:
    Entity_GetFacing(&direction, message->sender);
    Grenade_Throw(grenade, (Vec3 *)grenade->position, &direction, message->sender, 15);
    break;
  case 20:
    if (grenade->is_thrown == 0) {
      break;
    }
    use_state = (UseState *)&grenade->is_thrown;
    use_state->unknown_0 = 0;
    use_state->unknown_4 = 1;
    break;
  }
  return 1;
}

int Grenade_Render(Grenade *grenade) {
  BrewHelpers *helpers;
  App *app;
  App *app2;

  helpers = GET_HELPER();
  if (grenade->is_thrown != 0) {
    app = helpers->GetAppInstance();
    VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, grenade->model, 1);
  } else if (grenade->is_held != 0) {
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, grenade->model, 1);
  }
  return 1;
}

int Grenade_Reset(void) { return 0; }

int Grenade_Throw(Grenade *grenade, Vec3 *start, Vec3 *direction, Entity *thrower, int speed) {
  Vec3 direction_copy;
  Vec3 start_copy;

  start_copy.x = start->x;
  start_copy.y = start->y;
  start_copy.z = start->z;
  direction_copy.x = direction->x;
  direction_copy.y = direction->y;
  direction_copy.z = direction->z;
  if (grenade->is_thrown != 0) {
    return 0;
  }
  VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &start_copy);
  Entity_SetPosition((EntityPosition *)grenade, &start_copy);
  Vec3_Copy(&grenade->origin, &start_copy);
  Vec3_Copy(&grenade->previous_position, &start_copy);
  Vec3_Copy(&grenade->direction, &direction_copy);
  grenade->is_thrown = 1;
  grenade->thrower = thrower;
  grenade->unknown_16c = 0;
  grenade->is_held = 0;
  CollisionWorld_UpdateEntitySector(GetApp()->game->level->collision, (Entity *)grenade);
  grenade->speed = (signed char)speed;
  grenade->has_bounced = 0;
  return 1;
}

int Grenade_Update(Grenade *grenade) {
  Vec3 position;
  Vec3 temp_vector;
  int zero;
  int *rotation_x;
  int *rotation_z;
  App *app;
  char *base_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *base_y;
  int *held_rotation_x;
  int *held_rotation_z;

  grenade->is_solid = 1;
  zero = 0;
  if (grenade->is_exploding != 0) {
    Vec3_Copy(&position, (Vec3 *)grenade->position);
    position.y = grenade->holder->unknown_68->unknown_4;
    VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &position);
    grenade->is_exploding = zero;
    Grenade_Explode(grenade, &position);
  } else if (grenade->is_thrown != 0) {
    Grenade_Fly(grenade);
    grenade->model->angle_y = 0x280000;
    rotation_x = (int *)&grenade->model->angle_x;
    *rotation_x += 0xa0000;
    rotation_z = (int *)&grenade->model->angle_z;
    *rotation_z += 0x140000;
  } else if (grenade->is_held != 0) {
    app = GetApp();
    base_x = (char *)app->game->level->camera->position.x;
    camera_offset = &app->game->level->camera->eye_offset;
    offset_x = camera_offset->x;
    offset_y = camera_offset->y;
    base_y = (char *)app->game->level->camera->position.y;
    temp_vector.z = app->game->level->camera->position.z + camera_offset->z;
    temp_vector.x = (int)&base_x[offset_x];
    temp_vector.y = (int)&base_y[offset_y];
    Vec3_Copy(&position, &temp_vector);
    Entity_GetFacing(&temp_vector, (Entity *)grenade->holder);
    position.x += (9216 * (temp_vector.x >> 6) >> 10) * 64;
    Entity_GetFacing(&temp_vector, (Entity *)grenade->holder);
    position.y += (9216 * (temp_vector.y >> 6) >> 10) * 64;
    Entity_GetFacing(&temp_vector, (Entity *)grenade->holder);
    position.z += (9216 * (temp_vector.z >> 6) >> 10) * 64;
    Entity_SetPosition((EntityPosition *)grenade, &position);
    grenade->model->angle_y = 0x280000;
    held_rotation_x = (int *)&grenade->model->angle_x;
    *held_rotation_x += 0xa0000;
    held_rotation_z = (int *)&grenade->model->angle_z;
    *held_rotation_z += 0x140000;
    VCALL(grenade->model, MODEL_SET_POSITION)(grenade->model, &position);
  }
  VCALL(grenade->model, MODEL_UPDATE)(grenade->model, 0, 1);
  return 1;
}

void Grenade_UpdateFloorHeight(void) {}

Quad *Grenade_Destroy(Grenade *grenade, int free_memory) {
  Model *cleared;
  Quad *result;

  cleared = NULL;
  grenade->methods = (int)Grenade_methods;
  if (grenade->model != NULL) {
    VCALL(grenade->model, MODEL_DESTROY)(grenade->model, 1);
    grenade->model = cleared;
  }
  result = EntityBase_Destroy((EntityBase *)grenade, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)grenade);
  }
  return result;
}

// Moves a thrown thing one step along its arc and grows it to full size.
void Trajectory_CalculatePosition(Vec3 *position, Trajectory *trajectory) {
  int work[5];
  Vec3 *current;
  int length;
  int cosine;
  int forward;
  int start_y;
  int target_y;
  int new_y;
  int scale_x;
  int scale_y;
  int scale_z;
  unsigned short old_sample;
  int grown_x;
  int grown_y;
  int grown_z;

  current = (Vec3 *)&trajectory->position_x;
  if (trajectory->leg != 0) {
    *work = 0;
    work[1] = 0;
    work[2] = 0;
    *work = trajectory->target.x * 0x10000 - trajectory->start_x * 0x10000;
    work[1] = trajectory->target.y * 0x10000 - trajectory->start_y * 0x10000;
    work[2] = trajectory->target.z * 0x10000 - trajectory->start_z * 0x10000;
    Vec3_Normalize((Vec3 *)work);
    length = trajectory->leg_length;
    cosine = (int)FixedSin((CameraNode *)(0x5a0000 - trajectory->arc_angle * 0x10000));
    forward = length * (int)FixedSin((CameraNode *)(trajectory->arc_angle * 0x10000));
    FixedSin((CameraNode *)(0x5a0000 - trajectory->arc_angle * 0x10000));
    FixedSin((CameraNode *)(trajectory->arc_angle * 0x10000));
    work[4] = (trajectory->start_x + trajectory->target.x) * 0x10000 >> 1;
    start_y = trajectory->start_y;
    target_y = trajectory->target.y;
    work[3] = target_y;
    trajectory->position_x = FIXED_MUL(forward, *work) + work[4];
    new_y = (int)(32768LL * ((long long)(cosine * length) >> 1) >> 14) + ((start_y + target_y) * 0x10000 >> 1);
    trajectory->position_y = new_y;
    trajectory->position_z =
        FIXED_MUL(forward, work[2]) + ((trajectory->start_z + trajectory->target.z) * 0x10000 >> 1);
    if (work[3] >= new_y >> 16) {
      Trajectory_StartNextLeg(trajectory, current);
    } else {
      trajectory->arc_angle += 10;
      scale_x = trajectory->scale_x + 3800;
      trajectory->scale_x = scale_x;
      scale_y = trajectory->scale_y + 3800;
      trajectory->scale_y = scale_y;
      scale_z = trajectory->scale_z + 3800;
      trajectory->scale_z = scale_z;
      if (scale_x > 0x10000) {
        trajectory->scale_x = 0x10000;
      }
      if (scale_y > 0x10000) {
        trajectory->scale_x = 0x10000;
      }
      if (scale_z > 0x10000) {
        trajectory->scale_x = 0x10000;
      }
    }
  } else {
    trajectory->position_x = *(int *)Vec3List_At(&trajectory->samples, trajectory->sample_index);
    trajectory->position_y = AT(int, Vec3List_At(&trajectory->samples, trajectory->sample_index), 4);
    trajectory->position_z = AT(int, Vec3List_At(&trajectory->samples, trajectory->sample_index), 8);
    old_sample = trajectory->sample_index;
    trajectory->sample_index = old_sample + 1;
    if (*(unsigned int *)&trajectory->sample_count <= (unsigned int)(short)(old_sample + 1)) {
      Trajectory_StartNextLeg(trajectory, current);
    }
    grown_x = trajectory->scale_x + 3800;
    trajectory->scale_x = grown_x;
    grown_y = trajectory->scale_y + 3800;
    trajectory->scale_y = grown_y;
    grown_z = trajectory->scale_z + 3800;
    trajectory->scale_z = grown_z;
    if (grown_x > 0x10000) {
      trajectory->scale_x = 0x10000;
    }
    if (grown_y > 0x10000) {
      trajectory->scale_y = 0x10000;
    }
    if (grown_z > 0x10000) {
      trajectory->scale_z = 0x10000;
    }
  }
  position->x = current->x;
  position->y = trajectory->position_y;
  position->z = trajectory->position_z;
}

void Trajectory_CalculateSamples(Trajectory *trajectory, Vec3 *start, Vec3 *end) {
  int start_height;
  int sample_count;
  int height_change;
  int has_arc;
  int arc_height;
  int rise_count;
  int rise_divisor;
  int rise_step;
  int fall_count;
  int fall_divisor;
  int fall_step;
  int total_fixed;
  int divisor;
  int i;
  int lift;
  int step_x;
  int progress;
  int start_x;
  int count_fixed;
  int step_y;
  int base_y;
  int step_z;
  int start_z;
  unsigned int needed;
  unsigned int new_capacity;
  int slot;
  Vec3 *sample;

  trajectory->sample_index = 0;
  start_height = start->y;
  sample_count = (short)(trajectory->leg_length >> 4);
  height_change = start_height - end->y;
  if (sample_count <= 0) {
    sample_count = 1;
  }
  has_arc = trajectory->has_arc;
  arc_height = height_change;
  if (height_change < 0) {
    arc_height = -arc_height;
  }
  if (has_arc == 0) {
    arc_height = start_height;
  }
  rise_count = 60 * sample_count / 100;
  if (rise_count * 0x10000 == 0) {
    rise_step = 0x10000;
  } else {
    if (rise_count * 0x10000 < 4096) {
      rise_divisor = 4096;
    } else {
      rise_divisor = rise_count * 0x10000;
    }
    rise_step = arc_height * 16 / (rise_divisor >> 12);
  }
  fall_count = sample_count - rise_count;
  if (height_change < 0) {
    height_change = -height_change;
  }
  if (fall_count * 0x10000 == 0) {
    fall_step = 0x10000;
  } else {
    if (fall_count * 0x10000 < 4096) {
      fall_divisor = 4096;
    } else {
      fall_divisor = fall_count * 0x10000;
    }
    fall_step = height_change * 16 / (fall_divisor >> 12);
  }
  total_fixed = sample_count * 0x10000;
  if (sample_count * 0x10000 < 4096) {
    total_fixed = 4096;
  }
  divisor = total_fixed >> 12;
  for (i = 0; i < sample_count; i = (short)(i + 1)) {
    if (i > rise_count) {
      lift = fall_step;
    } else if (trajectory->has_arc != 0) {
      lift = ((rise_step >> 6) * (i * 0x10000 >> 6) >> 10) * 64;
    } else {
      lift = 0;
    }
    if (sample_count * 0x10000 == 0) {
      step_x = 0x10000;
    } else {
      step_x = (end->x - start->x) * 16 / divisor;
    }
    progress = i * 0x10000 >> 6;
    start_x = start->x;
    count_fixed = sample_count * 0x10000;
    step_y = count_fixed;
    if (count_fixed == 0) {
      step_y = 0x10000;
    } else {
      step_y = (end->y - start->y) * 16 / divisor;
    }
    base_y = start->y;
    if (sample_count * 0x10000 == 0) {
      step_z = 0x10000;
    } else {
      step_z = (end->z - start->z) * 16 / divisor;
    }
    start_z = start->z;
    needed = trajectory->sample_count + 1;
    if (*(unsigned int *)&trajectory->sample_capacity < needed) {
      new_capacity = trajectory->sample_capacity + trajectory->sample_growth;
      trajectory->sample_capacity = new_capacity;
      if (new_capacity < needed) {
        trajectory->sample_capacity = needed;
      }
      trajectory->samples.unknown_4 = REALLOC(trajectory->samples.unknown_4, 12 * trajectory->sample_capacity);
    }
    slot = trajectory->sample_count;
    trajectory->sample_count = slot + 1;
    sample = (Vec3 *)&trajectory->samples.unknown_4[slot];
    sample->x = start_x + ((step_x >> 6) * progress >> 10) * 64;
    sample->y = base_y + ((step_y >> 6) * progress >> 10) * 64 + lift;
    sample->z = start_z + ((step_z >> 6) * progress >> 10) * 64;
  }
}

void Trajectory_Launch(Trajectory *trajectory, Vec3 *start, Vec3 *target, Entity *thrower, int has_arc,
                       int can_bounce) {
  Vec3 origin;
  int target_x;
  int target_y;
  int target_z;
  int origin_z;
  int end_x;
  int end_y;
  int end_z;
  int dx;
  UnusedValue *dx_squared;
  int dy;
  UnusedValue *partial_square;
  int dz;
  int distance_squared;
  int distance;
  int leg_count;

  origin.x = start->x;
  origin.y = start->y;
  origin.z = start->z;
  target_x = target->x;
  target_y = target->y;
  target_z = target->z;
  trajectory->start_x = origin.x >> 16;
  trajectory->start_y = origin.y >> 16;
  origin_z = origin.z;
  trajectory->end_x = target_x;
  trajectory->end_y = target_y;
  trajectory->end_z = target_z;
  end_x = target_x >> 16;
  trajectory->target.x = end_x;
  trajectory->start_z = origin_z >> 16;
  end_y = trajectory->end_y >> 16;
  end_z = target_z >> 16;
  trajectory->target.z = end_z;
  trajectory->target.y = end_y;
  trajectory->thrower = thrower;
  dx = trajectory->start_x - end_x;
  dx_squared = (UnusedValue *)(dx * dx);
  dy = trajectory->start_y - end_y;
  partial_square = (UnusedValue *)(dy * dy + (int)dx_squared);
  dz = trajectory->start_z - end_z;
  distance_squared = dz * dz + (int)partial_square;
  trajectory->leg_length = distance_squared;
  distance = SquareRoot(distance_squared, (UnusedValue *)distance_squared, partial_square, dx_squared) >> 1;
  trajectory->has_arc = has_arc;
  trajectory->leg_length = distance;
  leg_count = distance;
  if (distance >= 15) {
    leg_count = 2;
  }
  trajectory->sample_count = 0;
  if (distance >= 15) {
    trajectory->leg_count = leg_count;
  } else {
    trajectory->leg_count = 1;
  }
  if (can_bounce == 0) {
    trajectory->leg_count = 1;
  }
  trajectory->leg = 0;
  ((void (*)())Trajectory_SetupLeg)(trajectory, &origin);
  trajectory->scale_x = 20000;
  trajectory->scale_y = 20000;
  trajectory->scale_z = 20000;
  trajectory->sample_index = 0;
  Trajectory_CalculateSamples(trajectory, &origin, &trajectory->target);
  trajectory->is_finished = 0;
}

void Trajectory_SetupLeg(Trajectory *trajectory, Vec3 *start, int leg, UnusedValue *unused_value) {
  Vec3 direction;
  int far_z;
  int target_y;
  int dx;
  int dy;
  int partial;
  int dz;
  int distance_squared;
  int end_x;
  int end_y;
  int back_dx;
  int back_dy;
  int back_dz;
  int last_dx;
  int last_dy;
  int end_z;
  int last_dz;
  int last_distance_squared;

  trajectory->start_x = start->x >> 16;
  trajectory->start_y = start->y >> 16;
  trajectory->start_z = start->z >> 16;
  trajectory->target.x = trajectory->end_x;
  trajectory->target.y = trajectory->end_y;
  trajectory->target.z = trajectory->end_z;
  switch (trajectory->leg_count) {
  case 2:
    if (trajectory->leg == 0) {
      trajectory->leg_length = 5;
      Entity_GetFacing(&direction, trajectory->thrower);
      trajectory->target.x += ((direction.x >> 6) * (trajectory->leg_length * 0x10000 >> 6) >> 10) * 64;
      Entity_GetFacing(&direction, trajectory->thrower);
      far_z = trajectory->target.z + ((direction.z >> 6) * (trajectory->leg_length * 0x10000 >> 6) >> 10) * 64;
      trajectory->target.z = far_z;
      target_y = trajectory->target.y;
      dx = trajectory->start_x - (trajectory->target.x >> 16);
      dy = trajectory->start_y - (target_y >> 16);
      partial = dy * dy + dx * dx;
      dz = trajectory->start_z - (far_z >> 16);
      distance_squared = dz * dz + partial;
    } else {
      trajectory->arc_angle = 295;
      end_x = trajectory->end_x >> 16;
      trajectory->target.x = end_x;
      end_y = trajectory->end_y >> 16;
      trajectory->target.y = end_y;
      partial = trajectory->end_z >> 16;
      trajectory->target.z = partial;
      back_dx = trajectory->start_x - end_x;
      target_y = back_dx * back_dx;
      back_dy = trajectory->start_y - end_y;
      back_dz = trajectory->start_z - partial;
      distance_squared = back_dz * back_dz + (back_dy * back_dy + target_y);
    }
    trajectory->leg_length = distance_squared;
    trajectory->leg_length = SquareRoot(distance_squared, (UnusedValue *)distance_squared, (UnusedValue *)partial,
                                        (UnusedValue *)target_y) >>
                             1;
    break;
  case 1:
    last_dx = trajectory->start_x - (trajectory->target.x >> 16);
    last_dy = trajectory->start_y - (trajectory->target.y >> 16);
    end_z = trajectory->target.z;
    last_dz = trajectory->start_z - (end_z >> 16);
    last_distance_squared = last_dz * last_dz + (last_dy * last_dy + last_dx * last_dx);
    trajectory->leg_length = last_distance_squared;
    trajectory->leg_length =
        SquareRoot(last_distance_squared, (UnusedValue *)last_distance_squared, (UnusedValue *)end_z, unused_value) >>
        1;
    trajectory->start_x = start->x;
    trajectory->start_y = start->y;
    trajectory->start_z = start->z;
    break;
  }
}

void Trajectory_StartNextLeg(Trajectory *trajectory, Vec3 *start) {
  int leg;

  leg = trajectory->leg + 1;
  trajectory->leg = leg;
  if (leg >= trajectory->leg_count) {
    trajectory->is_finished = 1;
    return;
  }
  Trajectory_SetupLeg(trajectory, start, leg, (UnusedValue *)trajectory->leg_count);
}
