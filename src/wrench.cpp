// The wrench: swinging it, its sounds and its crosshair.

#include "bioshock.h"

Wrench::Wrench() {}

int Wrench::UseAmmo(int tonic) {
  BrewHelpers *helpers;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (tonic) {
  case 11:
    special_damage_bonus = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 211);
    break;
  case 3:
    damage_bonus = AT(unsigned char, helpers->GetAppInstance()->game->level->values, 210);
    break;
  }
}

void Wrench::StartFiring(int, Vec3 *) { *flash_frame = 0; }

int Wrench::Load() {
  Model *model;

  SetName("Wrench");
  if (this->model == NULL) {
    model = new Model(GetApp()->game->engine);
    this->model = model;
    Model_Load((ModelView *)model, "wrench.m3d");
  }
  unknown_14 = 1;
  if (flash_frame_count == NULL) {
    flash_frame_count = (unsigned char *)operator new[](1);
  }
  if (flash_frame == NULL) {
    flash_frame = (unsigned char *)operator new[](unknown_14);
  }
  *flash_frame_count = 2;
  *flash_frame = 2;
  owner = (Player *)GetApp()->game->FindEntityByName("player");
  damage_bonus = 0;
  special_damage_bonus = 0;
  damage = 0;
  special_damage = 0;
  return 0;
}

int Wrench::IsReady(int tonic) {
  if (tonic == 3) {
    damage_bonus = 0;
    RETURN_NOTHING;
  }
  if (tonic == 11) {
    special_damage_bonus = 0;
  }
}

int Wrench::DrawHud(int unused, int green) {
  Entity *target;
  unsigned char target_type;
  Quad *crosshair;
  int red;
  int blue;
  Quad *sprite;
  App *app;
  int screen_height;
  App *app2;
  Owner4 *owner;
  SpriteSheet *owner_hud;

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
  sprite = this->owner->hud_images->textured_quad;
  sprite->SetSize(0, 0, 0x50000, 0x60000);
  sprite->SetTextureRect(0xec0000, 0x780000, 0xf10000, 0x7e0000);
  app = GetApp();
  screen_height = app->engine->renderer->GetHeight();
  app2 = GetApp();
  this->owner->hud_images->textured_quad->SetSize((app2->engine->renderer->GetWidth() >> 1) - 7 << 16,
                                                  (screen_height >> 1) - 6 << 16, 0x80000, 0x80000);
  if (GetApp()->game->level->state != 9) {
    owner = (Owner4 *)this->owner;
    owner_hud = owner->sprite_sheet;
    owner_hud->sprite->SpriteRender(0);
  }
  this->owner->hud_images->textured_quad->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
}

// Lands a wrench swing: finds what it hit, hurts it and plays sparks and sounds.
int Wrench::Update() {
  Vec3 eye_position;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int spark_position[2];
    TotalDamage *total_damage;
  } together;
  auto &spark_position = together.spark_position;
  auto &total_damage = together.total_damage;
#else
  TotalDamage *total_damage;
  int spark_position[2];
#endif
  Vec3 feet_position;
  Vec3 reach_position;
  Vec3 chest_position;
  Vec3 direction;
  int work[3];
  App *app;
  char *camera_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *camera_y;
  int has_target;
  int target_distance;
  int still_has_target;
  RayHit *locked_hit;
  CameraDirection *camera_direction;
  RayHit *hit;
  Entity *target;
  unsigned char target_type;
  App *app2;
  App *app3;
  unsigned int type_offset;
  int splicer_kind;
  BrewHelpers *helpers;
  App *app4;
  int spark_x;
  int spark_z;
  App *app5;
  App *app6;
  TotalDamage *base_damage;
  int bonus_damage;
  int game_events;
  App *app7;
  short hit_damage;
  short other_damage;

  if (hit_pending == 1) {
    app = GetApp();
    camera_x = (char *)app->game->level->camera->position.x;
    camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
    offset_x = camera_offset->x;
    offset_y = camera_offset->y;
    camera_y = (char *)app->game->level->camera->position.y;
    eye_position.z = app->game->level->camera->position.z + camera_offset->z;
    eye_position.x = (int)&camera_x[offset_x];
    eye_position.y = (int)&camera_y[offset_y];
    if (owner->aim_target != NULL) {
      has_target = (int)owner->aim_lock;
      if (has_target != 0) {
        target_distance = (int)GetApp()->game->level->collision->tree->GetDistance(
            ((Entity *)owner->aim_target)->position, owner->position);
        if (owner->aim_target != NULL) {
          still_has_target = (int)owner->aim_lock;
          if (still_has_target != 0 && target_distance <= 0x130000) {
            locked_hit = GetApp()->game->level->collision->tree->trace_hit;
            this->hit = locked_hit;
            locked_hit->kind = 2;
            this->hit->entity = (Entity *)owner->aim_target;
          } else {
            goto trace_swing;
          }
        } else {
          goto trace_swing;
        }
      } else {
        goto trace_swing;
      }
    } else {
    trace_swing:;
      Matrix_GetTranslation((Vec3 *)spark_position, (Matrix *)&model->owner, 0);
      Entity_GetFacing(&feet_position, owner);
      GET_POSITION(owner, (Vec3 *)work);
      chest_position.Copy2((Vec3 *)work);
      chest_position.y += owner->height >> 1;
      chest_position.y = owner->height / 3 + chest_position.y;
      reach_position.Copy2(&chest_position);
      camera_direction = (CameraDirection *)&GetApp()->game->level->camera->forward;
      *work = (int)camera_direction->work;
      work[1] = (int)camera_direction->unknown_4;
      work[2] = camera_direction->unknown_8;
      direction.Copy2((Vec3 *)work);
      reach_position.x += direction.x * 24;
      reach_position.y += direction.y * 24;
      reach_position.z += direction.z * 24;
      this->hit = GetApp()->game->level->collision->tree->TraceShot(&eye_position, &reach_position, owner, 0);
    }
    hit = this->hit;
    if (hit->kind == 1 || hit->kind == 3) {
      app7 = GetApp();
      app7->game->sound->Play(49);
      this->hit->point.y = eye_position.y;
      GetApp()->game->level->effects->Add(9, &this->hit->point, 2, NULL);
    } else if (hit->kind == 2) {
      target = hit->entity;
      target_type = *(signed char *)&target->type;
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          damage = GetApp()->game->level->values->unknown_59;
          special_damage = GetApp()->game->level->values->unknown_59;
          this->hit->point.y = eye_position.y;
          app2 = GetApp();
          app2->game->level->effects->Add(9, &this->hit->point, 2, NULL);
          break;
        case 2:
          damage = GetApp()->game->level->values->unknown_44;
          hit_damage = GetApp()->game->level->values->unknown_44;
          special_damage = hit_damage;
          break;
        case 4:
          damage = GetApp()->game->level->values->unknown_6e;
          special_damage = GetApp()->game->level->values->unknown_6e;
          this->hit->point.y = eye_position.y;
          app2 = GetApp();
          app2->game->level->effects->Add(9, &this->hit->point, 2, NULL);
          break;
        case 5:
          damage = GetApp()->game->level->values->unknown_83;
          hit_damage = GetApp()->game->level->values->unknown_83;
          special_damage = hit_damage;
          break;
        }
        app3 = GetApp();
        app3->game->sound->Play(49);
      } else {
        type_offset = target_type - 10;
        if (type_offset < 7 && target->is_active_2 != 0) {
          switch (type_offset) {
          default:
            break;
          case 0:
            damage = GetApp()->game->level->values->unknown_98;
            other_damage = GetApp()->game->level->values->unknown_98;
          set_special_damage:;
            special_damage = other_damage;
            break;
          case 1:
            damage = GetApp()->game->level->values->unknown_ad;
            app4 = GetApp();
            other_damage = app4->game->level->values->unknown_ad;
            goto set_special_damage;
          case 4:
            damage = GetApp()->game->level->values->unknown_5;
            other_damage = GetApp()->game->level->values->unknown_5;
            goto set_special_damage;
          case 6:
            damage = GetApp()->game->level->values->unknown_1a;
            other_damage = GetApp()->game->level->values->unknown_1a;
            goto set_special_damage;
          case 5:
            splicer_kind = AT(short, target, 912);
            helpers = (BrewHelpers *)GET_HELPER();
            if (splicer_kind == 4) {
              damage = helpers->GetAppInstance()->game->level->values->unknown_ad;
              app4 = GetApp();
              other_damage = app4->game->level->values->unknown_ad;
            } else {
              damage = helpers->GetAppInstance()->game->level->values->unknown_2f;
              other_damage = GetApp()->game->level->values->unknown_2f;
            }
            goto set_special_damage;
          case 2:
          case 3:
            break;
          }
          GET_POSITION(this->hit->entity, &reach_position);
          ((Vec3 *)spark_position)->Copy2(&reach_position);
          spark_position[1] += 0x90000;
          Entity_GetFacing(&reach_position, owner);
          feet_position.Copy2(&reach_position);
          spark_x = *spark_position;
          feet_position.x = -feet_position.x;
          feet_position.z = -feet_position.z;
          spark_z = feet_position.z;
          *spark_position = spark_x + (3072 * (feet_position.x >> 6) >> 10) * 64;
          total_damage = &total_damage[3072 * (spark_z >> 6) >> 10];
          GetApp()->game->level->effects->Add(8, (Vec3 *)spark_position, 3, this->hit->entity);
          app5 = GetApp();
          app5->game->sound->Play(48);
        } else if (target_type == 30 || target_type == 26) {
          hit->point.y = eye_position.y;
          GetApp()->game->level->effects->Add(9, &this->hit->point, 2, NULL);
          app6 = GetApp();
          app6->game->sound->Play(49);
        }
      }
      if (this->hit->entity->is_stunned == 0) {
        base_damage = (TotalDamage *)*(unsigned short *)&damage_bonus;
        bonus_damage = *(unsigned short *)&damage;
      } else {
        base_damage = (TotalDamage *)*(unsigned short *)&special_damage_bonus;
        bonus_damage = *(unsigned short *)&special_damage;
      }
      total_damage = (TotalDamage *)((int)base_damage + bonus_damage);
      game_events = (int)GetApp()->game->dispatcher;
      *work = (int)&total_damage;
      SendEntityEvent(game_events, owner, this->hit->entity, 0, 17, (char *)*work);
    }
    hit_pending = 0;
  }
  if (model != NULL) {
    return (int)(Model *)model->Update(0, 1);
  }
  return (int)model;
}

Wrench::~Wrench() {}
