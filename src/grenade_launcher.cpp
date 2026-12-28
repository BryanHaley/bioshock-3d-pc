// The grenade launcher: firing, bouncing and exploding its grenades.

#include "bioshock.h"

GrenadeLauncher::GrenadeLauncher() {
  Array_Construct((int)this + 168, (int)this + 216, 12, (int)Vec3_Create);
  Array_Construct((int)this + 216, (int)this + 264, 12, (int)Vec3_Create);
  Array_Construct((int)this + 264, (int)&zero, 12, (int)Vec3_Create);
  ((Wrench *)this)->SetName("GrenadeLauncher");
}

// Hurts everything living close enough to a grenade when it goes off.
void GrenadeLauncher::DamageNearby(int grenade_index) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char *position_pointer;
    int damage;
    Vec3 target_position;
  } together;
  auto &position_pointer = together.position_pointer;
  auto &damage = together.damage;
  auto &target_position = together.target_position;
#else
  Vec3 target_position;
  int damage;
  char *position_pointer;
#endif
  Slot2 *grenade;
  unsigned int i;
  EntityEntry *entry;
  Entity *entity;
  int is_alive;
  unsigned char entity_type;
  unsigned int type_offset;
  int splicer_kind;
  BrewHelpers *helpers;
  App *app;
  int events;
  short damage_bonus;
  Entity *entity_object;

  grenade = (Slot2 *)((int)this + grenade_index * 4);
  for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_2).count > i; i = (i + 1) & 255) {
    entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[i];
    entity = entry->entity;
    if ((zero == 0 || entity->type != 0) && entity->is_active != 0) {
      is_alive = entity->is_active_2;
      if (is_alive != 0 && entity->is_dead == NULL) {
        entity_object = entity;
        GET_POSITION(entity_object, (Vec3 *)&position_pointer);
        target_position.Copy2((Vec3 *)&position_pointer);
        if (AbsInt(target_position.y - (*(Vec3 *)&grenade->model_2->position).y) < 0xf0000 &&
            (int)GetApp()->game->level->collision->tree->GetDistance((Vec3 *)&grenade->model_2->position,
                                                                     &target_position) < 0x190000) {
          this->damage = 20;
          entity_type = *(signed char *)&entity->type;
          if ((unsigned int)(entity_type - 2) < 5) {
            switch (entity_type) {
            case 6:
              damage_bonus = AT(unsigned char, GetApp()->game->level->values, 99);
            set_bonus:;
              this->damage = damage_bonus;
              break;
            case 2:
              damage_bonus = AT(unsigned char, GetApp()->game->level->values, 78);
              goto set_bonus;
            case 4:
              damage_bonus = AT(unsigned char, GetApp()->game->level->values, 120);
              goto set_bonus;
            case 5:
              damage_bonus = AT(unsigned char, GetApp()->game->level->values, 141);
              goto set_bonus;
            }
          } else {
            type_offset = entity_type - 10;
            if (type_offset < 7) {
              switch (type_offset) {
              default:
                break;
              case 0:
                damage_bonus = AT(unsigned char, GetApp()->game->level->values, 162);
                goto set_bonus;
              case 1:
                app = GetApp();
                damage_bonus = AT(unsigned char, app->game->level->values, 183);
                goto set_bonus;
              case 4:
                damage_bonus = AT(unsigned char, GetApp()->game->level->values, 15);
                goto set_bonus;
              case 6:
                damage_bonus = AT(unsigned char, GetApp()->game->level->values, 36);
                goto set_bonus;
              case 5:
                splicer_kind = AT(short, entity, 912);
                helpers = (BrewHelpers *)GET_HELPER();
                if (splicer_kind == 4) {
                  app = helpers->GetAppInstance();
                  damage_bonus = AT(unsigned char, app->game->level->values, 183);
                } else {
                  damage_bonus = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 57);
                }
                goto set_bonus;
              case 2:
              case 3:
                break;
              }
            }
          }
          damage = *(unsigned short *)&this->damage_bonus + *(unsigned short *)&this->damage;
          events = (int)GetApp()->game->dispatcher;
          position_pointer = (char *)&damage;
          SendEntityEvent(events, owner, entity, 0, 17, position_pointer);
        }
      }
    }
  }
}

int GrenadeLauncher::DrawHud(int unused_value, int green) {
  Entity *target;
  unsigned char target_type;
  Quad *crosshair;
  int red;
  int blue;
  App *app;
  int screen_height;
  App *app2;
  Entity *owner;
  SpriteSheet *hud;

  if (this->owner->aim_lock != NULL) {
    target = (Entity *)this->owner->aim_target;
    if (target != NULL) {
      target_type = *(signed char *)&target->type;
      crosshair = this->owner->hud_images->textured_quad;
      if (target_type <= 22) {
        green = 0;
        red = 0x10000;
        blue = 0;
      } else {
        red = 0;
        green = 0x10000;
        blue = 0x10000;
      }
      crosshair->SetColour(red, green, blue, 0x10000);
    }
  }
  SpriteSheet_SelectRect((SpriteSheet *)this->owner->hud_images, this->owner->hud_images->textured_quad, 221, 56, 255,
                         81);
  app = GetApp();
  screen_height = app->engine->renderer->GetHeight();
  app2 = GetApp();
  this->owner->hud_images->textured_quad->SetSize((app2->engine->renderer->GetWidth() >> 1) - 7 << 16,
                                                  (screen_height >> 1) - 6 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    owner = this->owner;
    hud = AT(SpriteSheet *, owner, 572);
    hud->sprite->SpriteRender(0);
  }
  this->owner->hud_images->textured_quad->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
  if (*flash_frame < *flash_frame_count) {
    SpriteSheet_SelectRect((SpriteSheet *)this->owner->hud_images, this->owner->hud_images->textured_quad, 0, 77, 26,
                           107);
    this->owner->hud_images->textured_quad->SetSize(0x730000, 8192000, 0x320000, 0x320000);
    this->owner->hud_images->textured_quad->SpriteRender(0);
    *flash_frame = (signed char)(*flash_frame + 1);
  }
}

int GrenadeLauncher::Load() {
  Model *model;
  int zero;
  unsigned int index;
  Slot2 *slot;
  Model *grenade_model;
  GrenadeLauncher *grenade_slot;
  GrenadeLauncher *launcher_for_standard;
  GrenadeLauncher *launcher_for_second;
  GrenadeLauncher *launcher_for_third;

  if (this->model == NULL) {
    model = (Model *)(int *)new Model(GetApp()->game->engine);
    this->model = model;
    Model_Load((ModelView *)model, "grenadelauncher.m3d");
  }
  zero = 0;
  index = 0;
  do {
    slot = (Slot2 *)((int)this + index * 4);
    if (slot->model_2 == NULL) {
      grenade_model = new Model(GetApp()->game->engine);
      slot->model_2 = grenade_model;
      Model_Load((ModelView *)grenade_model, "grenade_nitrosplicer.m3d");
    }
    grenade_slot = (GrenadeLauncher *)((int)this + index);
    grenade_slot->is_grenade_active = 0;
    grenade_slot->unknown_14d = 0;
    index = (index + 1) & 255;
  } while (index < 4);
  unknown_14 = 1;
  if (flash_frame_count == NULL) {
    flash_frame_count = (unsigned char *)operator new[](1);
  }
  if (flash_frame == NULL) {
    flash_frame = (unsigned char *)operator new[](unknown_14);
  }
  owner = (Player *)GetApp()->game->FindEntityByName("player");
  *flash_frame_count = 1;
  *flash_frame = 1;
  damage_2 = GetApp()->game->level->values->grenade_clip_size;
  launcher_for_standard = this;
  launcher_for_standard->LoadAmmo(0);
  launcher_for_second = this;
  launcher_for_second->LoadAmmo(1);
  launcher_for_third = this;
  launcher_for_third->LoadAmmo(2);
  damage_bonus = 0;
  this->zero = zero;
  unknown_14c = 0;
}

// Flies a thrown grenade: bounces it off walls and blows it up on the floor or on someone.
void GrenadeLauncher::MoveGrenade(int grenade_index) {
  Vec3 next_position;
  Vec3 abs_normal;
  Vec3 flipped_normal;
  Vec3 bounce;
  Vec3 cross;
  Slot2 *grenade;
  Motion *motion;
  Vec3 *last_position;
  GrenadeLauncher *flags;
  int step_z;
  Model *model;
  Model *model_2;
  CollisionWorld *collision;
  Entity *owner;
  RayHit *hit;
  App *app;
  RecordTable *effects;
  Model *model_3;
  Vec3 *velocity;
  int normal_x;
  int bounce_z;
  Model *model_4;
  RecordTable *effects_2;
  int *spin_x;
  int *spin_z;
  Model *model_5;
  Model *model_object;
  Model *model_object_3;
  Model *model_object_4;
  Model *model_object_5;

  grenade = (Slot2 *)((int)this + grenade_index * 4);
  motion = (Motion *)((int)this + grenade_index * 12);
  last_position = &motion->last_position;
  last_position->Copy2((Vec3 *)&grenade->model_2->position);
  next_position.Copy2((Vec3 *)&grenade->model_2->position);
  flags = (GrenadeLauncher *)((int)this + grenade_index);
  if (flags->unknown_14d != 0) {
    next_position.x += (3072 * (motion->velocity.x >> 6) >> 10) * 64;
    next_position.y += (3072 * (motion->velocity.y >> 6) >> 10) * 64;
    step_z = 3072 * (motion->velocity.z >> 6) >> 10;
  } else {
    next_position.x += (15360 * (motion->velocity.x >> 6) >> 10) * 64;
    next_position.y += (15360 * (motion->velocity.y >> 6) >> 10) * 64;
    step_z = 15360 * (motion->velocity.z >> 6) >> 10;
  }
  next_position.z += step_z * 64;
  if ((int)GetApp()->game->level->collision->tree->GetDistance(&next_position, &motion->offset_2) >= 0x690000 ||
      flags->unknown_14d != 0) {
    next_position.y -= 0x30000;
  }
  model = grenade->model_2;
  model_object = model;
  model_object->SetTranslation(&next_position);
  model_2 = grenade->model_2;
  collision = GetApp()->game->level->collision;
  owner = this->owner;
  cross.x = 0;
  hit = collision->tree->TraceShot(last_position, (Vec3 *)&model_2->position, owner, cross.x);
  if (hit->kind == 1) {
    abs_normal.z = AbsInt(hit->normal.y);
    if (abs_normal.z > AbsInt(hit->normal.x)) {
      abs_normal.z = AbsInt(hit->normal.y);
      if (abs_normal.z > AbsInt(hit->normal.z)) {
        app = GetApp();
        app->game->sound->Play(9);
        flags->is_grenade_active = 0;
        hit->point.y += 0x40000;
        effects = GetApp()->game->level->effects;
        cross.x = 0;
        effects->Add(16, &hit->point, 6, (Entity *)(OwnerObject *)cross.x);
        DamageNearby(grenade_index);
      } else {
        goto bounce_off;
      }
    } else {
    bounce_off:;
      flags->unknown_14d = 1;
      model_3 = grenade->model_2;
      model_object_3 = model_3;
      model_object_3->SetTranslation(last_position);
      velocity = &motion->velocity;
      normal_x = hit->normal.x;
      if ((int)velocity->Dot(&hit->normal) > 0) {
        flipped_normal.x = -normal_x;
        flipped_normal.y = -hit->normal.y;
        flipped_normal.z = -hit->normal.z;
        cross.Cross(velocity, &flipped_normal);
        abs_normal.Copy2(&cross);
        cross.Cross(&abs_normal, velocity);
        bounce.Copy2(&cross);
        if ((int)velocity->Dot(&bounce) > 0) {
        reverse_bounce:;
          motion->velocity.x = -bounce.x;
          motion->velocity.y = -bounce.y;
          bounce_z = -bounce.z;
        } else {
        keep_bounce:;
          motion->velocity.x = bounce.x;
          motion->velocity.y = bounce.y;
          bounce_z = bounce.z;
        }
      } else {
        flipped_normal.x = normal_x;
        flipped_normal.y = hit->normal.y;
        flipped_normal.z = hit->normal.z;
        cross.Cross(velocity, &flipped_normal);
        abs_normal.Copy2(&cross);
        cross.Cross(&abs_normal, velocity);
        bounce.Copy2(&cross);
        if ((int)velocity->Dot(&bounce) > 0) {
          goto reverse_bounce;
        }
        goto keep_bounce;
      }
      motion->velocity.z = bounce_z;
      next_position.Copy2((Vec3 *)&grenade->model_2->position);
      next_position.x += (3072 * (motion->velocity.x >> 6) >> 10) * 64;
      next_position.y += (3072 * (motion->velocity.y >> 6) >> 10) * 64;
      next_position.z += (3072 * (motion->velocity.z >> 6) >> 10) * 64;
      next_position.y -= 0x30000;
    }
    model_4 = grenade->model_2;
    model_object_4 = model_4;
    model_object_4->SetTranslation(last_position);
  } else if (hit->kind == 2) {
    flags->is_grenade_active = 0;
    effects_2 = GetApp()->game->level->effects;
    cross.x = 0;
    effects_2->Add(16, &hit->point, 6, (Entity *)(OwnerObject *)cross.x);
    DamageNearby(grenade_index);
  }
  grenade->model_2->pitch = (CameraNode *)0x280000;
  spin_x = (int *)((int)grenade->model_2 + 172);
  *spin_x += 0xa0000;
  spin_z = (int *)((int)grenade->model_2 + 180);
  *spin_z += 0x140000;
  model_5 = grenade->model_2;
  model_object_5 = model_5;
  model_object_5->Update(0, 1);
}

void GrenadeLauncher::RenderGrenades() {
  Model *model_1;
  App *app;
  Model *model_2;
  App *app2;
  Model *model_3;
  App *app3;
  Model *model_4;
  App *app4;

  if (is_grenade_active != 0) {
    model_1 = grenade_models;
    model_1->scale_x = 32768;
    model_1->scale_y = 32768;
    model_1->scale_z = 32768;
    app = GetApp();
    app->game->renderer->DrawModel(grenade_models, 1);
  }
  if (unknown_149 != 0) {
    model_2 = grenade_models;
    model_2->scale_x = 32768;
    model_2->scale_y = 32768;
    model_2->scale_z = 32768;
    app2 = GetApp();
    app2->game->renderer->DrawModel(grenade_model_2, 1);
  }
  if (unknown_14a != 0) {
    model_3 = grenade_models;
    model_3->scale_x = 32768;
    model_3->scale_y = 32768;
    model_3->scale_z = 32768;
    app3 = GetApp();
    app3->game->renderer->DrawModel(grenade_model_3, 1);
  }
  if (unknown_14b != 0) {
    model_4 = grenade_models;
    model_4->scale_x = 32768;
    model_4->scale_y = 32768;
    model_4->scale_z = 32768;
    app4 = GetApp();
    app4->game->renderer->DrawModel(grenade_model_4, 1);
    return;
  }
  return;
}

void GrenadeLauncher::StartFiring(int kind, Vec3 *) {
  *flash_frame = 0;
  flash_variant = (signed char)kind;
}

int GrenadeLauncher::Update() {
  if (is_grenade_active != 0) {
    MoveGrenade(0);
  }
  if (unknown_149 != 0) {
    MoveGrenade(1);
  }
  if (unknown_14a != 0) {
    MoveGrenade(2);
  }
  if (unknown_14b != 0) {
    MoveGrenade(3);
  }
  model->Update(0, 1);
  return Gun_ShowReloadTip((int)this);
}

GrenadeLauncher::~GrenadeLauncher() {
  unsigned int index;
  Slot2 *slot;
  Model *model;
  Model *model_object;

  index = 0;
  do {
    slot = (Slot2 *)((int)this + index * 4);
    model = slot->model_2;
    if (model != NULL) {
      model_object = model;
      delete model_object;
      slot->model_2 = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 4);
  Array_Destruct((int)this + 300, (int)this + 252, -12, (int)PointSlot_Destroy);
  Array_Destruct((int)this + 252, (int)this + 204, -12, (int)PointSlot_Destroy);
  Array_Destruct((int)this + 204, (int)&grenade_model_2, -12, (int)PointSlot_Destroy);
}

// Fires one shot from in front of the camera and uses up ammo.
int GrenadeLauncher::Fire() {
  Vec3 forward;
  Vec3 start;
  Vec3 offset;
  Vec3 *camera_position;
  App *app;
  Vec3 *camera_offset;
  int offset_y;
  int start_x;
  char *camera_y;
  char *camera_z;
  int offset_z;
  int forward_z;
  unsigned char shot_slot;
  short *ammo;
  BoneClipBase *clip;
  GrenadeLauncher *self;
  GrenadeLauncher *self_reload;

  camera_position = &GetApp()->game->level->camera->forward;
  start.x = camera_position->x;
  start.y = camera_position->y;
  start.z = camera_position->z;
  forward.Copy2(&start);
  app = GetApp();
  camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
  offset_y = camera_offset->y;
  start_x = app->game->level->camera->position.x + camera_offset->x;
  camera_y = (char *)app->game->level->camera->position.y;
  camera_z = (char *)app->game->level->camera->position.z;
  offset_z = camera_offset->z;
  start.x = start_x;
  start.y = (int)&camera_y[offset_y];
  start.z = (int)&camera_z[offset_z];
  forward_z = forward.z;
  start.x = start_x + (13312 * (forward.x >> 6) >> 10) * 64;
  start.z += (13312 * (forward_z >> 6) >> 10) * 64;
  offset.GetFacing((NitroSplicer *)owner);
  start.x -= ((offset.x >> 6) * 2048 >> 10) * 64;
  offset.GetFacing((NitroSplicer *)owner);
  start.z -= ((offset.z >> 6) * 2048 >> 10) * 64;
  offset.x = start.x;
  offset.y = start.y;
  offset.z = start.z;
  ((Vec3 *)((int)this + unknown_14c * 12 + 168))->Copy2(&start);
  ((Vec3 *)((int)this + unknown_14c * 12 + 216))->Copy2(&start);
  *(unsigned char *)(unknown_14c + (int)this + 328) = 1;
  ((Vec3 *)((int)this + unknown_14c * 12 + 264))->Copy2(&forward);
  ((Vec3 *)(*(int *)((int)this + unknown_14c * 4 + 152) + 68))->Copy2(&start);
  *(unsigned char *)(unknown_14c + (int)this + 333) = 0;
  shot_slot = *(signed char *)&unknown_14c;
  unknown_14c = (signed char)(shot_slot + 1);
  if (((shot_slot + 1) & 255) == 4) {
    unknown_14c = 0;
  }
  self = this;
  self->StartFiring(0, &offset);
  ammo = (short *)((int)this + ammo_type * 16 + 104);
  *ammo = *(unsigned short *)ammo - 1;
  clip = (BoneClipBase *)((int)this + ammo_type * 16);
  if (clip->rounds_slot <= 0) {
    if (clip->unknown_66 <= 0) {
      self_reload = this;
      self_reload->PlaySound();
      if (*(short *)((int)this + ammo_type * 16 + 104) > 0) {
        return 0;
      }
    }
    if (*(int *)((int)this + ammo_type * 16 + 112) == 0) {
      return 1;
    }
  }
  return 0;
}
