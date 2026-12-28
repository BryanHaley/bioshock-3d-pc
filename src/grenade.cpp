// Thrown grenades and what they hit.

#include "bioshock.h"

Grenade::Grenade() : Entity("Granide") {
  Model *model;

  position = (Vec3 *)(int)&offset;
  model = new Model(GetApp()->game->engine);
  this->model = model;
  Model_Load((ModelView *)model, "grenade_nitrosplicer.m3d");
  unknown_1b8 = 0;
  unknown_160 = 1;
  SetType(32);
  radius = 0x40000;
  is_solid = 1;
  holder = (Holder4 *)GetApp()->game->FindEntityByName("player");
}

// Hurts everyone near the blast, knocks loose hanging objects, sets off trigger zones and removes the grenade.
void Grenade::Explode(Vec3 *position) {
  Vec3 blast_position;
  Vec3 target_position;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int throw_x;
    int forward_x;
    int object_position[2];
    int damage;
  } together;
  auto &throw_x = together.throw_x;
  auto &forward_x = together.forward_x;
  auto &object_position = together.object_position;
  auto &damage = together.damage;
#else
  int damage;
  int object_position[2];
  int forward_x;
  int throw_x;
#endif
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
  Octree *map;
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
  entity_total = (*(PendingSectorList *)&GetApp()->game->list_2).count;
  for (; index < (unsigned int)(entity_total & 255); index = (index + 1) & 255) {
    entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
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
    GET_POSITION(self_victim, &target_position);
    if ((int)collision->GetDistance(&target_position, (Vec3 *)&model->position) <= radius + 0xf0000) {
      is_in_range = 1;
    } else {
      is_in_range = 0;
    }
    if (is_in_range != 0) {
      thrower_type = *(signed char *)&thrower->type;
      if (thrower_type == 0 && victim_type != 0) {
        new_damage = 70;
        damage = new_damage;
      } else if (thrower_type == 15) {
        damage = GetApp()->game->level->values->unknown_3f;
        thrower_kind = AT(short, thrower, 912);
        if (thrower_kind == 4) {
          new_damage = GetApp()->game->level->values->unknown_bd;
          damage = new_damage;
        }
      } else if (thrower_type == 2) {
        new_damage = GetApp()->game->level->values->big_daddy_projectile_damage;
        damage = new_damage;
      }
      SendEntityEvent((int)GetApp()->game->dispatcher, this, victim, 0, 17, (char *)&damage);
      if (victim_type == 0) {
        blast_position.Copy2(victim->position);
        Entity_GetFacing((Vec3 *)&forward_x, victim);
        blast_position.x += ((forward_x >> 6) * 2048 >> 10) * 64;
        Entity_GetFacing((Vec3 *)&forward_x, victim);
        blast_position.z += ((object_position[1] >> 6) * 2048 >> 10) * 64;
        blast_position.y += (int)victim->height >> 1;
      }
    }
  next_victim:;
  }
  if (thrower->type == 0) {
    for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > i; i = (i + 1) & 255) {
      for (j = 0; (group = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i])->area->entity_count > j;
           j = (j + 1) & 255) {
        current_group = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i];
        group_entry = (GroupEntry *)&current_group->area->entities[j];
        object = group_entry->entity;
        if (object->type == 30) {
          is_prop_active = object->is_solid;
          if (is_prop_active == 0) {
            prop_kind = AT(signed char, object, 344);
            if (prop_kind == 6) {
              if (AT(SpriteSheet *, object, 572)->unknown_74 != 0) {
                object->is_solid = 1;
              }
              object->is_hidden = 1;
            }
          }
        }
        if (object->type == 30 && object->is_solid != 0 && *(unsigned char *)(signed char *)((int)object + 344) == 6 &&
            AT(SpriteSheet *, object, 572)->unknown_74 != 0) {
          prop_collision = GetApp()->game->level->collision;
          blast_prop = object;
          GET_POSITION(blast_prop, &target_position);
          if ((int)prop_collision->GetDistance(&target_position, (Vec3 *)&model->position) <= radius + 0x1e0000) {
            is_prop_in_range = 1;
          } else {
            is_prop_in_range = 0;
          }
          if (is_prop_in_range != 0) {
            thrown_prop = object;
            GET_POSITION(thrown_prop, &grenade_location);
            ((Vec3 *)object_position)->Copy2(&grenade_location);
            GET_POSITION(holder, &grenade_location);
            object_y = object_position[1];
            grenade_y = grenade_location.y;
            object_z = damage;
            grenade_z = grenade_location.z;
            to_object.x = grenade_location.x - *object_position;
            to_object.y = grenade_y - object_y;
            to_object.z = grenade_z - object_z;
            ((Vec3 *)&throw_x)->Copy2(&to_object);
            ((Vec3 *)&throw_x)->Normalize();
            throw_z = forward_x;
            *object_position += (40960 * (throw_x >> 6) >> 10) * 64;
            damage += (40960 * (throw_z >> 6) >> 10) * 64;
            object_position[1] = blast_position.y;
            AT(SpriteSheet *, object, 572)->unknown_74 = 0;
            object->is_hidden = 0;
            splicer = (Enemy *)GetApp()->game->FindEntityByName("Splicer_Bread_3");
            if (splicer != NULL) {
              splicer->is_solid = 0;
            }
            GetApp()->game->level->player->StopVoiceLine();
            app = GetApp();
            app->game->sound->Play(9);
            GetApp()->game->level->effects->Add(16, (Vec3 *)object_position, 6, object);
            STRCPY(target_name, ((char *)((int)object + 345)));
            linked_target = GetApp()->game->FindEntityByName(target_name);
            if (linked_target != NULL) {
              helpers = (BrewHelpers *)GetApp()->game->level->player;
              SendEntityEvent((int)GetApp()->game->dispatcher, (Entity *)helpers, linked_target, 0, 38, NULL);
            }
          }
        }
        if (object->type == 28) {
          grenade_position = this->position;
          if (grenade_position->x >= AT(int, object, 416) && grenade_position->x <= AT(int, object, 428) &&
              grenade_position->y >= AT(int, object, 420) && grenade_position->y <= AT(int, object, 432) &&
              grenade_position->z >= AT(int, object, 424) && grenade_position->z <= AT(int, object, 436)) {
            target_position.Copy2(this->position);
            GetApp()->game->level->trail_timer = 50;
            GetApp()->game->level->trail_source = (OilSlick *)object;
            target_position.y = holder->unknown_68->unknown_4 + 0x20000;
            (&GetApp()->game->level->trail_position)->Copy2(&target_position);
          }
        }
      }
    }
  }
  app2 = GetApp();
  app2->game->sound->Play(9);
  GetApp()->game->level->effects->Add(16, &blast_position, 6, NULL);
  map = GetApp()->game->level->collision->tree;
  if (*(short *)&this->sector != -1) {
    sector = (Sector *)((int)map->sectors + *(short *)&this->sector * 40);
    sector_entity_count = sector->entity_count;
    slot = 0;
    while (sector_entity_count > slot) {
      if ((int)sector->entities[slot] != (int)this) {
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
      this->sector = 65535;
      is_solid = 0;
      return;
    }
    slot = -1;
    goto remove_from_sector;
  }
  this->sector = 65535;
  is_solid = 0;
}

// Moves a thrown grenade, bounces it off walls and blows it up on a floor or an enemy.
int Grenade::Fly() {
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
  AnimatedEntity *thrower;
  RayHit *hit;
  int abs_y;
  int abs_y_again;
  int normal_x;
  int new_z;
  int target_y;
  int target_height;

  speed = *(signed char *)&this->speed;
  previous_position_2.Copy2((Vec3 *)&this->model->position);
  position.Copy2((Vec3 *)&this->model->position);
  direction_x = direction.x >> 6;
  if (has_bounced != 0) {
    position.x += (10240 * direction_x >> 10) * 64;
    position.y += (10240 * (direction.y >> 6) >> 10) * 64;
    step_z = 10240 * (direction.z >> 6);
  } else {
    step_length = (unsigned int)(speed * 0x10000) >> 6;
    position.x += (direction_x * step_length >> 10) * 64;
    position.y += ((direction.y >> 6) * step_length >> 10) * 64;
    step_z = (direction.z >> 6) * step_length;
  }
  position.z += (step_z >> 10) * 64;
  if ((int)GetApp()->game->level->collision->GetDistance(&position, &origin) >= 0x410000 || has_bounced != 0) {
    position.y -= 0x30000;
    if (has_bounced != 0) {
      fall_y = position.y;
      position.y = fall_y - 0x50000;
    }
    this->speed = 15;
  }
  this->model->SetTranslation(&position);
  SetPosition(&position);
  GetApp()->game->level->collision->UpdateEntitySector(this);
  model = this->model;
  collision = GetApp()->game->level->collision;
  thrower = this->thrower;
  cross.x = 0;
  hit = collision->tree->TraceShot(&previous_position_2, (Vec3 *)&model->position, thrower, cross.x);
  if (hit->kind == 1) {
    abs_y = AbsInt(hit->normal.y);
    if (abs_y > AbsInt(hit->normal.x)) {
      abs_y_again = AbsInt(hit->normal.y);
      if (abs_y_again > AbsInt(hit->normal.z)) {
        is_thrown = 0;
        impact_position.Copy2(&hit->point);
        impact_position.y += 0x90000;
        Explode(&impact_position);
      } else {
        goto bounce;
      }
    } else {
    bounce:;
      has_bounced = 1;
      this->model->SetTranslation(&previous_position_2);
      normal_x = hit->normal.x;
      if ((int)direction.Dot(&hit->normal) > 0) {
        surface_normal.x = -normal_x;
        surface_normal.y = -hit->normal.y;
        surface_normal.z = -hit->normal.z;
        cross.Cross(&direction, &surface_normal);
        impact_position.Copy2(&cross);
        cross.Cross(&impact_position, &direction);
        reflected.Copy2(&cross);
        if ((int)direction.Dot(&reflected) > 0) {
        flip_direction:;
          direction.x = -reflected.x;
          direction.y = -reflected.y;
          new_z = -reflected.z;
        } else {
        keep_direction:;
          direction.x = reflected.x;
          direction.y = reflected.y;
          new_z = reflected.z;
        }
      } else {
        surface_normal.x = normal_x;
        surface_normal.y = hit->normal.y;
        surface_normal.z = hit->normal.z;
        cross.Cross(&direction, &surface_normal);
        impact_position.Copy2(&cross);
        cross.Cross(&impact_position, &direction);
        reflected.Copy2(&cross);
        if ((int)direction.Dot(&reflected) > 0) {
          goto flip_direction;
        }
        goto keep_direction;
      }
      direction.z = new_z;
      position.Copy2((Vec3 *)&this->model->position);
      position.x += (10240 * (direction.x >> 6) >> 10) * 64;
      position.y += (10240 * (direction.y >> 6) >> 10) * 64;
      position.z += (10240 * (direction.z >> 6) >> 10) * 64;
      position.y -= 0x30000;
    }
    this->model->SetTranslation(&previous_position_2);
  } else if (hit->kind == 2) {
    is_thrown = 0;
    this->model->SetTranslation(&previous_position_2);
    GET_POSITION(hit->entity, &reflected);
    impact_position.Copy2(&reflected);
    surface_normal.Copy2(&previous_position_2);
    surface_normal.y = impact_position.y;
    if ((int)GetApp()->game->level->collision->GetDistance(&impact_position, &surface_normal) >= 0xa0000) {
      target_y = impact_position.y;
      target_height = (int)hit->entity->height;
      impact_position.y = target_y + (target_height >> 1);
    } else {
      impact_position.Copy2(&previous_position_2);
    }
    Explode(&impact_position);
  }
  return is_thrown;
}

int Grenade::HandleMessage(EntityMessage *message, int) {
  Vec3 direction;
  FlightState *flight_state;
  UseState *use_state;

  switch (*(unsigned char *)&message->kind) {
  case 22:
    flight_state = (FlightState *)&is_held;
    flight_state->unknown_0 = 0;
    flight_state->unknown_8 = 1;
  default:
    break;
  case 21:
    Entity_GetFacing(&direction, message->sender);
    Throw(position, &direction, (AnimatedEntity *)message->sender, 15);
    break;
  case 20:
    if (is_thrown == 0) {
      break;
    }
    use_state = (UseState *)&is_thrown;
    use_state->unknown_0 = 0;
    use_state->unknown_4 = 1;
    break;
  }
  return 1;
}

int Grenade::Render() {
  BrewHelpers *helpers;
  App *app;
  App *app2;

  helpers = (BrewHelpers *)GET_HELPER();
  if (is_thrown != 0) {
    app = helpers->GetAppInstance();
    app->game->renderer->DrawModel(model, 1);
  } else if (is_held != 0) {
    app2 = helpers->GetAppInstance();
    app2->game->renderer->DrawModel(model, 1);
  }
  return 1;
}

int Grenade::Reset() { return 0; }

int Grenade::Throw(Vec3 *start, Vec3 *direction, AnimatedEntity *thrower, int speed) {
  Vec3 direction_copy;
  Vec3 start_copy;

  start_copy.x = start->x;
  start_copy.y = start->y;
  start_copy.z = start->z;
  direction_copy.x = direction->x;
  direction_copy.y = direction->y;
  direction_copy.z = direction->z;
  if (is_thrown != 0) {
    return 0;
  }
  model->SetTranslation(&start_copy);
  SetPosition(&start_copy);
  origin.Copy2(&start_copy);
  previous_position_2.Copy2(&start_copy);
  this->direction.Copy2(&direction_copy);
  is_thrown = 1;
  this->thrower = thrower;
  unknown_16c = 0;
  is_held = 0;
  GetApp()->game->level->collision->UpdateEntitySector(this);
  this->speed = (signed char)speed;
  has_bounced = 0;
  return 1;
}

int Grenade::Update(BaseEngine *) {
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

  is_solid = 1;
  zero = 0;
  if (is_exploding != 0) {
    position.Copy2(this->position);
    position.y = holder->unknown_68->unknown_4;
    model->SetTranslation(&position);
    is_exploding = zero;
    Explode(&position);
  } else if (is_thrown != 0) {
    Fly();
    model->pitch = (CameraNode *)0x280000;
    rotation_x = (int *)&model->yaw;
    *rotation_x += 0xa0000;
    rotation_z = (int *)&model->roll;
    *rotation_z += 0x140000;
  } else if (is_held != 0) {
    app = GetApp();
    base_x = (char *)app->game->level->camera->position.x;
    camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
    offset_x = camera_offset->x;
    offset_y = camera_offset->y;
    base_y = (char *)app->game->level->camera->position.y;
    temp_vector.z = app->game->level->camera->position.z + camera_offset->z;
    temp_vector.x = (int)&base_x[offset_x];
    temp_vector.y = (int)&base_y[offset_y];
    position.Copy2(&temp_vector);
    Entity_GetFacing(&temp_vector, (Entity *)holder);
    position.x += (9216 * (temp_vector.x >> 6) >> 10) * 64;
    Entity_GetFacing(&temp_vector, (Entity *)holder);
    position.y += (9216 * (temp_vector.y >> 6) >> 10) * 64;
    Entity_GetFacing(&temp_vector, (Entity *)holder);
    position.z += (9216 * (temp_vector.z >> 6) >> 10) * 64;
    SetPosition(&position);
    model->pitch = (CameraNode *)0x280000;
    held_rotation_x = (int *)&model->yaw;
    *held_rotation_x += 0xa0000;
    held_rotation_z = (int *)&model->roll;
    *held_rotation_z += 0x140000;
    model->SetTranslation(&position);
  }
  model->Update(0, 1);
  return 1;
}

int Grenade::UpdateFloorHeight() {}

Grenade::~Grenade() {
  Model *cleared;

  cleared = NULL;
  if (model != NULL) {
    delete model;
    model = cleared;
  }
}

// Moves a thrown thing one step along its arc and grows it to full size.
void Vec3::CalculatePosition(Trajectory *trajectory) {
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
    ((Vec3 *)work)->Normalize();
    length = trajectory->leg_length;
    cosine = (int)((CameraNode *)(0x5a0000 - trajectory->arc_angle * 0x10000))->FixedSin();
    forward = length * (int)((CameraNode *)(trajectory->arc_angle * 0x10000))->FixedSin();
    ((CameraNode *)(0x5a0000 - trajectory->arc_angle * 0x10000))->FixedSin();
    ((CameraNode *)(trajectory->arc_angle * 0x10000))->FixedSin();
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
  x = current->x;
  y = trajectory->position_y;
  z = trajectory->position_z;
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
      trajectory->samples.unknown_4 =
          (Block21 *)REALLOC(trajectory->samples.unknown_4, 12 * trajectory->sample_capacity);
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
  ((VoidFunction)Trajectory_SetupLeg)(trajectory, &origin);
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
