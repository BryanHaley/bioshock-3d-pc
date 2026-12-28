// The pistol: aiming, firing and drawing it.

#include "bioshock.h"

Pistol::Pistol() { ((Wrench *)this)->SetName("Pistol"); }

// Draws the crosshair, red or cyan by what is aimed at, and the muzzle flash.
int Pistol::DrawHud(int unused, int green) {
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
  unsigned char frame;
  SpriteSheet *flash_images;
  Quad *flash_sprite;
  Quad *sprite;
  int left;
  int top;
  int right;
  int bottom;
  CameraNode *x;
  int y;
  int size;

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
  frame = *(signed char *)flash_frame;
  if (frame >= 10) {
    RETURN_NOTHING;
  }
  if (frame == 0 || frame == 1) {
    SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 1, 114, 40, 153);
    sprite = owner->hud_images->textured_quad;
    x = (CameraNode *)0x780000;
    y = 0x550000;
    size = 0x4b0000;
    sprite->SetSize((int)x, y, size, size);
  } else if (frame == 2 || frame == 3) {
    flash_images = (SpriteSheet *)owner->hud_images;
    flash_sprite = flash_images->sprite;
    left = 56;
    top = 123;
    right = 79;
    bottom = 147;
  draw_frame:;
    SpriteSheet_SelectRect(flash_images, flash_sprite, left, top, right, bottom);
    sprite = owner->hud_images->textured_quad;
    y = 0x410000;
  place_frame:;
    x = (CameraNode *)0x820000;
    size = 0x320000;
    sprite->SetSize((int)x, y, size, size);
  } else {
    if (frame == 4 || frame == 5) {
      SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 107, 117, 121, 144);
      sprite = owner->hud_images->textured_quad;
      y = 0x4b0000;
      goto place_frame;
    }
    if (frame == 6 || frame == 7) {
      flash_images = (SpriteSheet *)owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 156;
      top = 114;
      right = 164;
      bottom = 131;
      goto draw_frame;
    }
    if (frame == 8 || frame == 9) {
      flash_images = (SpriteSheet *)owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 107;
      top = 117;
      right = 121;
      bottom = 144;
      goto draw_frame;
    }
  }
  *flash_frame = (signed char)(*flash_frame + 1);
  owner->hud_images->textured_quad->SpriteRender(0);
}

// Fires one pistol shot: damage depends on the ammo loaded and what it hits.
int Pistol::Fire() {
  Vec3 eye;
  int owner_position[3];
  Vec3 aim_end;
  Vec3 heading;
  Vec3 aim_direction;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int temp[2];
    TempZ *temp_z;
  } together;
  auto &temp = together.temp;
  auto &temp_z = together.temp_z;
#else
  TempZ *temp_z;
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
  int step_y;
  int step_z;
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
  short *rounds;
  BoneClipBase *clip;
  short damage;
  short damage2;
  short damage3;
  short damage4;
  Pistol *pistol_object;
  Pistol *pistol_object2;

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
  temp_z = (TempZ *)camera_direction->z;
  aim_direction.Copy2((Vec3 *)temp);
  step_y = aim_direction.y;
  aim_end.x += ((aim_direction.x >> 6) * 0x40000 >> 10) * 64;
  step_z = aim_direction.z;
  aim_end.y += ((step_y >> 6) * 0x40000 >> 10) * 64;
  aim_end.z += ((step_z >> 6) * 0x40000 >> 10) * 64;
  pistol_object = this;
  pistol_object->StartFiring(0, &aim_end);
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (owner->aim_target == NULL || owner->aim_lock == NULL) {
    this->hit = get_app()->game->level->collision->tree->TraceShot(&eye, &aim_end, owner, 0);
  } else {
    hit = get_app()->game->level->collision->tree->trace_hit;
    this->hit = hit;
    hit->kind = 2;
    this->hit->entity = (Entity *)owner->aim_target;
  }
  ((Vec3 *)temp)->Copy2((Vec3 *)((int)GetApp()->game->level->camera + 244));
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
          this->damage = GetApp()->game->level->values->unknown_5c;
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
          damage3 = GetApp()->game->level->values->unknown_47;
          this->damage = damage3;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_71;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          this->damage = GetApp()->game->level->values->unknown_86;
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
            damage = GetApp()->game->level->values->unknown_9b;
          store_damage:;
            this->damage = damage;
            break;
          case 1:
            app3 = GetApp();
            damage = app3->game->level->values->unknown_b0;
            goto store_damage;
          case 4:
            damage = GetApp()->game->level->values->unknown_8;
            goto store_damage;
          case 6:
            damage = GetApp()->game->level->values->unknown_1d;
            goto store_damage;
          case 5:
            splicer_kind = AT(short, target, 912);
            helpers = (BrewHelpers *)GET_HELPER();
            if (splicer_kind == 4) {
              app3 = helpers->GetAppInstance();
              damage = app3->game->level->values->unknown_b0;
            } else {
              damage = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 50);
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
          this->damage = GetApp()->game->level->values->unknown_5a;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_45;
          this->damage = damage3;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_6f;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          damage3 = GetApp()->game->level->values->unknown_84;
          this->damage = damage3;
          break;
        }
      } else {
        big_type3 = target_type - 10;
        if (big_type3 < 7 && target->is_active_2 != 0) {
          switch (big_type3) {
          default:
            break;
          case 0:
            damage4 = GetApp()->game->level->values->unknown_99;
          store_damage_first:;
            this->damage = damage4;
            break;
          case 1:
            app6 = GetApp();
            damage4 = app6->game->level->values->unknown_ae;
            goto store_damage_first;
          case 4:
            damage4 = GetApp()->game->level->values->unknown_6;
            goto store_damage_first;
          case 6:
            damage4 = GetApp()->game->level->values->unknown_1b;
            goto store_damage_first;
          case 5:
            splicer_kind3 = AT(short, target, 912);
            helpers3 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind3 == 4) {
              app6 = helpers3->GetAppInstance();
              damage4 = app6->game->level->values->unknown_ae;
            } else {
              damage4 = AT(unsigned char, helpers3->GetAppInstance()->game->level->values, 48);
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
          this->damage = GetApp()->game->level->values->unknown_5b;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_46;
          this->damage = damage3;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_70;
          this->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          this->damage = GetApp()->game->level->values->unknown_85;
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
            damage2 = GetApp()->game->level->values->unknown_9a;
          store_damage_second:;
            this->damage = damage2;
            break;
          case 1:
            app5 = GetApp();
            damage2 = app5->game->level->values->unknown_af;
            goto store_damage_second;
          case 4:
            damage2 = GetApp()->game->level->values->unknown_7;
            goto store_damage_second;
          case 6:
            damage2 = GetApp()->game->level->values->unknown_1c;
            goto store_damage_second;
          case 5:
            splicer_kind2 = AT(short, target, 912);
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind2 == 4) {
              app5 = helpers2->GetAppInstance();
              damage2 = app5->game->level->values->unknown_af;
            } else {
              damage2 = AT(unsigned char, helpers2->GetAppInstance()->game->level->values, 49);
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
    temp_z = (TempZ *)(*(unsigned short *)&damage_bonus + *(unsigned short *)&this->damage);
    messages = (int)GetApp()->game->dispatcher;
    target_position.x = (int)&temp_z;
    SendEntityEvent(messages, owner, this->hit->entity, 0, 17, (char *)target_position.x);
  }
  rounds = (short *)((int)this + ammo_type * 16 + 104);
  *rounds = *(unsigned short *)rounds - 1;
  clip = (BoneClipBase *)((int)this + ammo_type * 16);
  if (clip->rounds_slot <= 0) {
    if (clip->unknown_66 <= 0) {
      pistol_object2 = this;
      pistol_object2->PlaySound();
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

int Pistol::Load() {
  Model *model;
  Pistol *pistol_object;
  Pistol *pistol_object2;
  Pistol *pistol_object3;

  if (this->model == NULL) {
    model = (Model *)(int *)new Model(GetApp()->game->engine);
    this->model = model;
    Model_Load((ModelView *)model, "revolver.m3d");
  }
  unknown_14 = 1;
  if (flash_frame_count == NULL) {
    flash_frame_count = (unsigned char *)operator new[](1);
  }
  if (flash_frame == NULL) {
    flash_frame = (unsigned char *)operator new[](unknown_14);
  }
  owner = (Player *)GetApp()->game->FindEntityByName("player");
  *flash_frame_count = 12;
  *flash_frame = 12;
  damage_2 = GetApp()->game->level->values->unknown_f0;
  pistol_object = this;
  pistol_object->LoadAmmo(0);
  pistol_object2 = this;
  pistol_object2->LoadAmmo(1);
  pistol_object3 = this;
  pistol_object3->LoadAmmo(2);
  damage_bonus = 0;
  return 0;
}

void Pistol::StartFiring(int, Vec3 *) { *flash_frame = 0; }

int Pistol::Update() {
  model->Update(0, 1);
  return Gun_ShowReloadTip((int)this);
}

BrewHelpers *Pistol::ApplyUpgrade(int tonic) {
  BrewHelpers *helpers;
  unsigned char bonus;
  Pistol *self_weapon;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (tonic) {
  case 7:
    bonus = AT(signed char, helpers->GetAppInstance()->game->level->values, 205);
    damage_bonus = bonus;
    return (BrewHelpers *)bonus;
  case 2:
    damage_2 = AT(signed char, helpers->GetAppInstance()->game->level->values, 204);
    self_weapon = this;
    return (BrewHelpers *)self_weapon->Reload();
  default:
    return helpers;
  }
}
