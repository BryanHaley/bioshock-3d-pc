// The machine gun: aiming, firing and drawing it.

#include "bioshock.h"

MachineGun::MachineGun() { ((Wrench *)this)->SetName("MachineGun"); }

int MachineGun::DrawHud(int unused, int green) {
  AimedEntity *aimed_entity;
  unsigned char aimed_type;
  Quad *crosshair;
  int red;
  int blue;
  App *app;
  int screen_height;
  App *app2;
  Player *player;
  SpriteSheet *images;
  unsigned char frame_low;
  unsigned char frame_byte;

  if (owner->aim_lock != NULL) {
    aimed_entity = (AimedEntity *)owner->aim_target;
    if (aimed_entity != NULL) {
      aimed_type = aimed_entity->aimed_type;
      crosshair = owner->hud_images->textured_quad;
      if (aimed_type <= 22) {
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
  SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 221, 84, 255, 119);
  app = GetApp();
  screen_height = app->engine->renderer->GetHeight();
  app2 = GetApp();
  owner->hud_images->textured_quad->SetSize((app2->engine->renderer->GetWidth() >> 1) - 15 << 16,
                                            (screen_height >> 1) - 16 << 16, 0x1e0000, 0x1e0000);
  if (GetApp()->game->level->state != 9) {
    player = owner;
    images = (SpriteSheet *)player->hud_images;
    images->sprite->SpriteRender(0);
  }
  owner->hud_images->textured_quad->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
  if (*flash_frame < *flash_frame_count && GetApp()->game->level->frame != 0) {
    SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 57, 176, 100, 218);
    frame_low = *(signed char *)&GetApp()->game->level->frame;
    frame_byte = *(signed char *)&GetApp()->game->level->frame;
    owner->hud_images->textured_quad->SetPosition(GetApp()->game->level->frame * 0x10000,
                                                  (CameraNode *)(frame_byte * 0x10000), (char *)(frame_low * 0x10000));
    owner->hud_images->textured_quad->SetSize(0x760000, 0x910000, 0x320000, 0x320000);
    owner->hud_images->textured_quad->SpriteRender(0);
    *flash_frame = (signed char)(*flash_frame + 2);
  }
}

// Fires a two-round machine gun burst with the loaded ammo.
int MachineGun::Fire() {
  Vec3 eye;
  int owner_position[3];
  Vec3 aim_end;
  Vec3 heading;
  Vec3 aim_direction;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int temp[2];
    TempZ3 *temp_z;
  } together;
  auto &temp = together.temp;
  auto &temp_z = together.temp_z;
#else
  TempZ3 *temp_z;
  int temp[2];
#endif
  Vec3 away;
  Vec3 target_position;
  App *app;
  char *eye_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *eye_y;
  Vec3 *camera_direction;
  App *(*get_app)(...);
  RayHit *hit;
  Entity *target;
  unsigned char target_type;
  App *app2;
  unsigned int big_type;
  int splicer_kind;
  BrewHelpers *helpers;
  App *app3;
  int away_x;
  int away_z;
  App *app4;
  unsigned int big_type2;
  int splicer_kind2;
  BrewHelpers *helpers2;
  App *app5;
  int away_x2;
  int away_z2;
  RecordTable *effects;
  Vec3 *hit_position;
  unsigned int big_type3;
  int splicer_kind3;
  BrewHelpers *helpers3;
  App *app6;
  int away_x3;
  int away_z3;
  Entity *effect_target;
  int effect_kind;
  int effect_count;
  int messages;
  BoneClipBase *clip;
  short *rounds_slot;
  unsigned short rounds;
  BoneClipBase *clip_again;
  short damage;
  short damage2;
  short damage3;
  short damage4;
  short new_rounds;
  MachineGun *gun_object;
  MachineGun *gun_object2;

  *flash_frame_count = 2;
  app = GetApp();
  eye_x = (char *)app->game->level->camera->position.x;
  camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
  offset_x = camera_offset->x;
  offset_y = camera_offset->y;
  eye_y = (char *)app->game->level->camera->position.y;
  eye.z = app->game->level->camera->position.z + camera_offset->z;
  eye.x = (int)&eye_x[offset_x];
  eye.y = (int)&eye_y[offset_y];
  GET_POSITION(owner, (Vec3 *)owner_position);
  aim_end.x = eye.x;
  aim_end.y = eye.y;
  aim_end.z = eye.z;
  Entity_GetFacing((Vec3 *)temp, owner);
  heading.Copy2((Vec3 *)temp);
  camera_direction = &GetApp()->game->level->camera->forward;
  *temp = camera_direction->x;
  temp[1] = camera_direction->y;
  temp_z = (TempZ3 *)camera_direction->z;
  aim_direction.Copy2((Vec3 *)temp);
  aim_end.x += aim_direction.x * 256;
  aim_end.y += aim_direction.y * 256;
  aim_end.z += aim_direction.z * 256;
  ((Vec3 *)temp)->Copy2((Vec3 *)((int)GetApp()->game->level->camera + 244));
  gun_object = this;
  gun_object->StartFiring(2, &aim_end);
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (owner->aim_target == NULL || owner->aim_lock == NULL) {
    this->hit = get_app()->game->level->collision->tree->TraceShot(&eye, &aim_end, owner, 0);
  } else {
    hit = get_app()->game->level->collision->tree->trace_hit;
    this->hit = hit;
    hit->kind = 2;
    this->hit->entity = (Entity *)owner->aim_target;
  }
  if (this->hit->kind == 1) {
    GetApp()->game->level->effects->Add(9, &this->hit->point, 2, NULL);
  } else if (this->hit->kind == 2) {
    target = this->hit->entity;
    target_type = *(signed char *)&target->type;
    switch ((unsigned int)ammo_type) {
    case 2:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          this->damage = GetApp()->game->level->values->unknown_5f;
          this->hit->point.y = eye.y;
          app2 = GetApp();
        spawn_sparks:;
          effects = app2->game->level->effects;
          hit_position = &this->hit->point;
          effect_kind = 9;
          effect_count = 2;
          effect_target = NULL;
          effects->Add(effect_kind, hit_position, effect_count, effect_target);
          break;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_4a;
          this->damage = damage3;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_74;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          this->damage = GetApp()->game->level->values->unknown_89;
          app2 = GetApp();
          goto spawn_sparks;
        }
      } else {
        big_type = target_type - 10;
        if (big_type < 7 && target->is_active_2 != 0) {
          switch (big_type) {
          default:
            break;
          case 0:
            damage = GetApp()->game->level->values->unknown_9e;
          store_damage:;
            this->damage = damage;
            break;
          case 1:
            app3 = GetApp();
            damage = app3->game->level->values->unknown_b3;
            goto store_damage;
          case 4:
            damage = GetApp()->game->level->values->unknown_b;
            goto store_damage;
          case 6:
            damage = GetApp()->game->level->values->unknown_20;
            goto store_damage;
          case 5:
            splicer_kind = AT(short, target, 912);
            helpers = (BrewHelpers *)GET_HELPER();
            if (splicer_kind == 4) {
              app3 = helpers->GetAppInstance();
              damage = app3->game->level->values->unknown_b3;
            } else {
              damage = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 53);
            }
            goto store_damage;
          case 2:
          case 3:
            break;
          }
          GET_POSITION(this->hit->entity, &target_position);
          ((Vec3 *)temp)->Copy2(&target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, owner);
          away.Copy2(&target_position);
          away.x = -away.x;
          away_x = away.x;
          away.z = -away.z;
          away_z = away.z;
          *temp += (away_x * 16 >> 10) * 64;
          temp_z = &temp_z[away_z * 16 >> 10];
          app4 = GetApp();
        spawn_blood:;
          effects = app4->game->level->effects;
          effect_target = this->hit->entity;
          effect_kind = 10;
          hit_position = (Vec3 *)temp;
          effect_count = 3;
          effects->Add(effect_kind, hit_position, effect_count, effect_target);
        }
      }
      break;
    case 0:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          this->damage = GetApp()->game->level->values->unknown_5d;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_48;
          this->damage = damage3;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_72;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          this->damage = GetApp()->game->level->values->unknown_87;
          app2 = GetApp();
          goto spawn_sparks;
        }
      } else {
        big_type3 = target_type - 10;
        if (big_type3 < 7 && target->is_active_2 != 0) {
          switch (big_type3) {
          default:
            break;
          case 0:
            damage4 = GetApp()->game->level->values->unknown_9c;
          store_damage_first:;
            this->damage = damage4;
            break;
          case 1:
            app6 = GetApp();
            damage4 = app6->game->level->values->unknown_b1;
            goto store_damage_first;
          case 4:
            damage4 = GetApp()->game->level->values->unknown_9;
            goto store_damage_first;
          case 6:
            damage4 = GetApp()->game->level->values->unknown_1e;
            goto store_damage_first;
          case 5:
            splicer_kind3 = AT(short, target, 912);
            helpers3 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind3 == 4) {
              app6 = helpers3->GetAppInstance();
              damage4 = app6->game->level->values->unknown_b1;
            } else {
              damage4 = AT(unsigned char, helpers3->GetAppInstance()->game->level->values, 51);
            }
            goto store_damage_first;
          case 2:
          case 3:
            break;
          }
          GET_POSITION(this->hit->entity, &target_position);
          ((Vec3 *)temp)->Copy2(&target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, owner);
          away.Copy2(&target_position);
          away.x = -away.x;
          away_x3 = away.x;
          away.z = -away.z;
          away_z3 = away.z;
          *temp += (away_x3 * 16 >> 10) * 64;
          temp_z = &temp_z[away_z3 * 16 >> 10];
          app4 = GetApp();
          goto spawn_blood;
        }
      }
      break;
    case 1:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          this->damage = GetApp()->game->level->values->unknown_5e;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_49;
          this->damage = damage3;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_73;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          this->damage = GetApp()->game->level->values->unknown_88;
          app2 = GetApp();
          goto spawn_sparks;
        }
      } else {
        big_type2 = target_type - 10;
        if (big_type2 < 7 && target->is_active_2 != 0) {
          switch (big_type2) {
          default:
            break;
          case 0:
            damage2 = GetApp()->game->level->values->unknown_9d;
          store_damage_second:;
            this->damage = damage2;
            break;
          case 1:
            app5 = GetApp();
            damage2 = app5->game->level->values->unknown_b2;
            goto store_damage_second;
          case 4:
            damage2 = GetApp()->game->level->values->unknown_a;
            goto store_damage_second;
          case 6:
            damage2 = GetApp()->game->level->values->unknown_1f;
            goto store_damage_second;
          case 5:
            splicer_kind2 = AT(short, target, 912);
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind2 == 4) {
              app5 = helpers2->GetAppInstance();
              damage2 = app5->game->level->values->unknown_b2;
            } else {
              damage2 = AT(unsigned char, helpers2->GetAppInstance()->game->level->values, 52);
            }
            goto store_damage_second;
          case 2:
          case 3:
            break;
          }
          GET_POSITION(this->hit->entity, &target_position);
          ((Vec3 *)temp)->Copy2(&target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, owner);
          away.Copy2(&target_position);
          away.x = -away.x;
          away_x2 = away.x;
          away.z = -away.z;
          away_z2 = away.z;
          *temp += (away_x2 * 16 >> 10) * 64;
          temp_z = &temp_z[away_z2 * 16 >> 10];
          app4 = GetApp();
          goto spawn_blood;
        }
      }
      break;
    }
    temp_z = (TempZ3 *)((*(unsigned short *)&damage_bonus + *(unsigned short *)&this->damage) * 2);
    messages = (int)GetApp()->game->dispatcher;
    target_position.x = (int)&temp_z;
    SendEntityEvent(messages, owner, this->hit->entity, 0, 17, (char *)target_position.x);
  }
  clip = (BoneClipBase *)((int)this + ammo_type * 16);
  rounds_slot = &clip->rounds_slot;
  rounds = *rounds_slot;
  if (*(unsigned short *)&clip->rounds_slot == 1) {
    new_rounds = (short)(rounds - 1);
  } else {
    new_rounds = (short)(rounds - 2);
  }
  *rounds_slot = new_rounds;
  clip_again = (BoneClipBase *)((int)this + ammo_type * 16);
  if (clip_again->rounds_slot <= 0) {
    if (clip_again->unknown_66 <= 0) {
      clip_again->rounds_slot = 0;
      gun_object2 = this;
      gun_object2->PlaySound();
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

int MachineGun::Load() {
  Model *model;
  MachineGun *gun_object;
  MachineGun *gun_object2;
  MachineGun *gun_object3;

  if (this->model == NULL) {
    model = (Model *)(int *)new Model(GetApp()->game->engine);
    this->model = model;
    Model_Load((ModelView *)model, "machinegun.m3d");
  }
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
  damage_2 = GetApp()->game->level->values->unknown_f5;
  gun_object = this;
  gun_object->LoadAmmo(0);
  gun_object2 = this;
  gun_object2->LoadAmmo(1);
  gun_object3 = this;
  gun_object3->LoadAmmo(2);
  damage_bonus = 0;
  return 0;
}

void MachineGun::StartFiring(int variant, Vec3 *) {
  *flash_frame = 0;
  flash_variant = (signed char)variant;
}

int MachineGun::Update() {
  model->Update(0, 1);
  return Gun_ShowReloadTip((int)this);
}

BrewHelpers *MachineGun::ApplyUpgrade(int tonic) {
  if (tonic != 3 && tonic == 4) {
    damage_bonus = GetApp()->game->level->values->unknown_ce;
  }
}
