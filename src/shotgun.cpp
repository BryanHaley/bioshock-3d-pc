// The shotgun: aiming, firing and drawing it.

#include "bioshock.h"

Shotgun::Shotgun() { ((Wrench *)this)->SetName("ShotGun"); }

int Shotgun::DrawHud(int unused, int green) {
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
  Quad *sprite;
  CameraNode *x;
  int y;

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
  SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 228, 127, 248, 147);
  app = GetApp();
  screen_height = app->engine->renderer->GetHeight();
  app2 = GetApp();
  owner->hud_images->textured_quad->SetSize((app2->engine->renderer->GetWidth() >> 1) - 10 << 16,
                                            (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    player = owner;
    images = (SpriteSheet *)player->hud_images;
    images->sprite->SpriteRender(0);
  }
  owner->hud_images->textured_quad->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
  if (*flash_frame >= *flash_frame_count) {
    RETURN_NOTHING;
  }
  switch ((unsigned int)ammo_type) {
  case 2:
    SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 1, 114, 40, 153);
    sprite = owner->hud_images->textured_quad;
    x = (CameraNode *)0xaf0000;
    y = 0x410000;
    sprite->SetSize((int)x, y, 0x4b0000, 0x4b0000);
    break;
  case 0:
    SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 1, 114, 40, 153);
    sprite = owner->hud_images->textured_quad;
    x = (CameraNode *)0x710000;
    y = 0x460000;
    sprite->SetSize((int)x, y, 0x4b0000, 0x4b0000);
    break;
  case 1:
    SpriteSheet_SelectRect((SpriteSheet *)owner->hud_images, owner->hud_images->textured_quad, 177, 157, 255, 255);
    switch (*flash_frame) {
    default:
      break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      sprite = owner->hud_images->textured_quad;
      x = (CameraNode *)0x820000;
      y = 0x5f0000;
      sprite->SetSize((int)x, y, 0x4b0000, 0x4b0000);
      break;
    }
    break;
  }
  owner->hud_images->textured_quad->SpriteRender(0);
  *flash_frame = (signed char)(*flash_frame + 1);
}

// Fires the shotgun: buck, electric or exploding shells, each with its own damage.
int Shotgun::Fire() {
  Vec3 eye;
  int owner_position[3];
  Vec3 aim_end;
  Vec3 heading;
  Vec3 aim_direction;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int temp[2];
    TempZ2 *temp_z;
  } together;
  auto &temp = together.temp;
  auto &temp_z = together.temp_z;
#else
  TempZ2 *temp_z;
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
  Vec3 *hit_x;
  int *hit_z;
  RecordTable *effects;
  Vec3 *hit_position;
  App *(*get_app2)(...);
  int effect_kind;
  int effect_count;
  Entity *target;
  unsigned char target_type;
  unsigned int big_type;
  int splicer_kind;
  BrewHelpers *helpers;
  App *app2;
  int away_x;
  int away_z;
  RecordTable *smoke_effects;
  RecordTable *last_effects;
  unsigned int big_type2;
  int splicer_kind2;
  BrewHelpers *helpers2;
  App *app3;
  int away_x2;
  int away_z2;
  App *app4;
  App *app5;
  Vec3 *effect_position;
  unsigned int big_type3;
  int splicer_kind3;
  BrewHelpers *helpers3;
  App *app6;
  int away_x3;
  int away_z3;
  Entity *effect_target;
  int last_effect_kind;
  int last_effect_count;
  int messages;
  int messages2;
  short *rounds;
  BoneClipBase *clip;
  short damage;
  short damage2;
  short damage3;
  short damage4;
  short damage5;
  Shotgun *shotgun_object;
  Shotgun *shotgun_object2;
  Shotgun *shotgun_object3;
  Shotgun *shotgun_object4;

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
  temp_z = (TempZ2 *)camera_direction->z;
  aim_direction.Copy2((Vec3 *)temp);
  aim_end.x += aim_direction.x * 256;
  aim_end.y += aim_direction.y * 256;
  aim_end.z += aim_direction.z * 256;
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (owner->aim_target == NULL || owner->aim_lock == NULL) {
    this->hit = get_app()->game->level->collision->tree->TraceShot(&eye, &aim_end, owner, 0);
  } else {
    hit = get_app()->game->level->collision->tree->trace_hit;
    this->hit = hit;
    hit->kind = 2;
    this->hit->entity = (Entity *)owner->aim_target;
  }
  switch ((unsigned int)ammo_type) {
  case 2:
    shotgun_object = this;
    shotgun_object->StartFiring(0, &aim_end);
    break;
  case 0:
    shotgun_object3 = this;
    shotgun_object3->StartFiring(0, &aim_end);
    break;
  case 1:
    shotgun_object2 = this;
    shotgun_object2->StartFiring(0, &aim_end);
    break;
  }
  if (this->hit->kind == 1) {
    hit_x = (Vec3 *)(int *)&this->hit->point;
    *(int *)hit_x -= ((aim_direction.x >> 6) * 2048 >> 10) * 64;
    hit_z = &this->hit->point.z;
    *hit_z -= ((aim_direction.z >> 6) * 2048 >> 10) * 64;
    if (ammo_type == 0) {
      effects = GetApp()->game->level->effects;
      hit_position = &this->hit->point;
      effect_kind = 9;
      effect_count = 2;
    } else {
      get_app2 = (App * (*)(...)) GET_HELPER()->GetAppInstance;
      if (ammo_type == 2) {
        effects = get_app2()->game->level->effects;
        hit_position = &this->hit->point;
        effect_kind = 15;
        effect_count = 3;
      } else {
        effects = get_app2()->game->level->effects;
        hit_position = &this->hit->point;
        effect_kind = 29;
        effect_count = 15;
      }
    }
    effects->Add(effect_kind, hit_position, effect_count, NULL);
  } else if (this->hit->kind == 2) {
    target = this->hit->entity;
    target_type = *(signed char *)&target->type;
    switch ((unsigned int)ammo_type) {
    case 2:
      if ((unsigned int)(target_type - 2) < 5 && this->hit->entity->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          damage = GetApp()->game->level->values->unknown_62;
          this->damage = damage;
          break;
        case 2:
          damage = GetApp()->game->level->values->unknown_4d;
          this->damage = damage;
          break;
        case 4:
          damage = GetApp()->game->level->values->unknown_77;
          this->damage = damage;
          break;
        case 5:
          damage = GetApp()->game->level->values->unknown_8c;
          this->damage = damage;
          break;
        }
      } else {
        big_type = target_type - 10;
        if (big_type < 7 && this->hit->entity->is_active_2 != 0) {
          switch (big_type) {
          default:
            break;
          case 0:
            damage2 = GetApp()->game->level->values->unknown_a1;
          store_damage_third:;
            this->damage = damage2;
            break;
          case 1:
            app2 = GetApp();
            damage2 = app2->game->level->values->unknown_b6;
            goto store_damage_third;
          case 4:
            damage2 = GetApp()->game->level->values->unknown_e;
            goto store_damage_third;
          case 6:
            damage2 = GetApp()->game->level->values->unknown_23;
            goto store_damage_third;
          case 5:
            splicer_kind = AT(short, this->hit->entity, 912);
            helpers = (BrewHelpers *)GET_HELPER();
            if (splicer_kind == 4) {
              app2 = helpers->GetAppInstance();
              damage2 = app2->game->level->values->unknown_b6;
            } else {
              damage2 = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 56);
            }
            goto store_damage_third;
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
          GetApp()->game->level->effects->Add(10, (Vec3 *)temp, 3, this->hit->entity);
        }
      }
      if ((GetApp()->game->level->frame & 1) == 0) {
        smoke_effects = GetApp()->game->level->effects;
        target_position.x = 0;
        target_position.y = 0;
        target_position.z = 0;
        smoke_effects->Add(19, &target_position, 84, this->hit->entity);
      }
      effect_target = NULL;
      last_effects = GetApp()->game->level->effects;
      last_effect_kind = 15;
      effect_position = (Vec3 *)temp;
      last_effect_count = 3;
      last_effects->Add(last_effect_kind, effect_position, last_effect_count, effect_target);
      break;
    case 0:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          this->damage = GetApp()->game->level->values->unknown_60;
          this->hit->point.y = eye.y;
          app5 = GetApp();
        spawn_sparks:;
          last_effects = app5->game->level->effects;
          effect_position = &this->hit->point;
          last_effect_kind = 9;
          last_effect_count = 2;
          effect_target = NULL;
          last_effects->Add(last_effect_kind, effect_position, last_effect_count, effect_target);
          break;
        case 2:
          damage4 = GetApp()->game->level->values->unknown_4b;
          this->damage = damage4;
          break;
        case 4:
          this->damage = GetApp()->game->level->values->unknown_75;
          this->hit->point.y = eye.y;
          app5 = GetApp();
          goto spawn_sparks;
        case 5:
          this->damage = GetApp()->game->level->values->unknown_8a;
          app5 = GetApp();
          goto spawn_sparks;
        }
      } else {
        big_type3 = target_type - 10;
        if (big_type3 < 7 && target->is_active_2 != 0) {
          switch (big_type3) {
          default:
            break;
          case 0:
            damage5 = GetApp()->game->level->values->unknown_9f;
          store_damage_first:;
            this->damage = damage5;
            break;
          case 1:
            app6 = GetApp();
            damage5 = app6->game->level->values->unknown_b4;
            goto store_damage_first;
          case 4:
            damage5 = GetApp()->game->level->values->unknown_c;
            goto store_damage_first;
          case 6:
            damage5 = GetApp()->game->level->values->unknown_21;
            goto store_damage_first;
          case 5:
            splicer_kind3 = AT(short, target, 912);
            helpers3 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind3 == 4) {
              app6 = helpers3->GetAppInstance();
              damage5 = app6->game->level->values->unknown_b4;
            } else {
              damage5 = AT(unsigned char, helpers3->GetAppInstance()->game->level->values, 54);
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
        spawn_blood:;
          last_effects = app4->game->level->effects;
          effect_target = this->hit->entity;
          last_effect_kind = 10;
          effect_position = (Vec3 *)temp;
          last_effect_count = 3;
          last_effects->Add(last_effect_kind, effect_position, last_effect_count, effect_target);
        }
      }
      break;
    case 1:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          damage4 = GetApp()->game->level->values->unknown_61;
          this->damage = damage4;
          break;
        case 2:
          damage4 = GetApp()->game->level->values->unknown_4c;
          this->damage = damage4;
          break;
        case 4:
          damage4 = GetApp()->game->level->values->unknown_76;
          this->damage = damage4;
          break;
        case 5:
          damage4 = GetApp()->game->level->values->unknown_8b;
          this->damage = damage4;
          break;
        }
      } else {
        big_type2 = target_type - 10;
        if (big_type2 < 7 && target->is_active_2 != 0) {
          switch (big_type2) {
          default:
            break;
          case 0:
            damage3 = GetApp()->game->level->values->unknown_a0;
          store_damage_second:;
            this->damage = damage3;
            break;
          case 1:
            app3 = GetApp();
            damage3 = app3->game->level->values->unknown_b5;
            goto store_damage_second;
          case 4:
            damage3 = GetApp()->game->level->values->unknown_d;
            goto store_damage_second;
          case 6:
            damage3 = GetApp()->game->level->values->unknown_22;
            goto store_damage_second;
          case 5:
            splicer_kind2 = AT(short, target, 912);
            helpers2 = (BrewHelpers *)GET_HELPER();
            if (splicer_kind2 == 4) {
              app3 = helpers2->GetAppInstance();
              damage3 = app3->game->level->values->unknown_b5;
            } else {
              damage3 = AT(unsigned char, helpers2->GetAppInstance()->game->level->values, 55);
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
    temp_z = (TempZ2 *)(*(unsigned short *)&damage_bonus + *(unsigned short *)&this->damage);
    messages = (int)GetApp()->game->dispatcher;
    target_position.x = (int)&temp_z;
    SendEntityEvent(messages, owner, this->hit->entity, 0, 17, (char *)target_position.x);
    if (ammo_type == 1 && (GetApp()->game->level->frame & 1) == 0) {
      messages2 = (int)GetApp()->game->dispatcher;
      target_position.x = 0;
      SendEntityEvent(messages2, owner, this->hit->entity, 0, 18, (char *)target_position.x);
    }
  }
  rounds = (short *)((int)this + ammo_type * 16 + 104);
  *rounds = *(unsigned short *)rounds - 1;
  clip = (BoneClipBase *)((int)this + ammo_type * 16);
  if (clip->rounds_slot <= 0) {
    if (clip->unknown_66 <= 0) {
      shotgun_object4 = this;
      shotgun_object4->PlaySound();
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

int Shotgun::Load() {
  Vec3 axis;
  AnimatedModel *new_model;
  Model *model;
  Model *model2;
  Model *model3;
  Shotgun *shotgun_object;
  Shotgun *shotgun_object2;
  Shotgun *shotgun_object3;

  if (this->model == NULL) {
    new_model = new AnimatedModel(GetApp()->game->engine);
    this->model = new_model;
    Model_Load((ModelView *)new_model, "shotgun_puppet.m3d");
  }
  model = this->model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  ((Vec3 *)((int)model + 212))->Copy2(&axis);
  model2 = this->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  ((Vec3 *)((int)model2 + 200))->Copy2(&axis);
  model3 = this->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  ((Vec3 *)((int)model3 + 224))->Copy2(&axis);
  this->model->SetRotation(0, 0, 0);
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
  damage_2 = GetApp()->game->level->values->unknown_fa;
  shotgun_object = this;
  shotgun_object->LoadAmmo(0);
  shotgun_object2 = this;
  shotgun_object2->LoadAmmo(1);
  shotgun_object3 = this;
  shotgun_object3->LoadAmmo(2);
  damage_bonus = 0;
  LoadAnimations(axis.x, axis.y, axis.z);
}

void Shotgun::LoadAnimations(int unused, int unused2, int unused3) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Name *name;
    char files[60];
    char shoot_file[60];
    char reload_file[60];
  } together;
  auto &name = together.name;
  auto &files = together.files;
  auto &shoot_file = together.shoot_file;
  auto &reload_file = together.reload_file;
#else
  char reload_file[60];
  char shoot_file[60];
  char files[60];
  Name *name;
#endif
  unsigned int slot;
  unsigned int index;
  char *file_name;
  NameBuffer *copy;
  Name *buffer;

  slot = 0;
  do {
    STRCPY((int)files + slot * 60, text_hem);
    slot = (slot + 1) & 255;
  } while (slot < 3);
  STRCPY(files, "shotgun.a3d");
  STRCPY(shoot_file, "shotgun_shoot.a3d");
  STRCPY(reload_file, "shotgun_reload.a3d");
  index = 0;
  do {
    file_name = (char *)((int)files + index * 60);
    if (file_name != NULL && STRCMP(file_name, text_hem) != 0) {
      name = NULL;
      copy = ((String *)&name)->TextLength(file_name);
      if (((String *)&name)->Allocate((int)copy) != NULL) {
        name->length = (Buffer *)copy;
        ((String *)&name)->CopyChars(file_name);
      }
      if (!1) {
        operator delete[]((void *)(int)file_name);
      }
      ((AnimatedModel *)model)->AddAnimationName((String *)&name);
      buffer = name;
      FREE(buffer);
    }
    index = (index + 1) & 255;
  } while (index < 3);
  ((AnimatedModel *)model)->PlayAnimationSlot(0, 1);
}

void Shotgun::StartFiring(int variant, Vec3 *) {
  *flash_frame = 0;
  flash_variant = (signed char)variant;
}

int Shotgun::Update() {
  model->animation_speed = 1;
  if (((AnimatedModel *)model)->IsAnimationFinished(1, 0) != 0) {
    ((AnimatedModel *)model)->PlayAnimationSlot(0, 1);
  }
  model->Update(0, 0);
  model->GetCurrentFrame(1, 0);
  return Gun_ShowReloadTip((int)this);
}

RenderState *Shotgun::Draw() {
  App *app;

  app = GetApp();
  app->game->renderer->DrawModel(model, 1);
}
