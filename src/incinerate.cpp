// Incinerate: the plasmid that sets its target on fire.

#include "bioshock.h"

Incinerate::Incinerate() {
  STRLEN("Incinerate");
  STRCPY(((char *)((int)this + 36)), "Incinerate");
}

void Incinerate::DrawHud(int unused, int green) {
  Entity *aimed_entity;
  unsigned char aimed_type;
  Quad *crosshair;
  int red;
  int blue;
  App *app;
  int screen_height;
  App *app2;
  Shooter *player;
  SpriteSheet *images;
  SpriteSheet *flash_images;
  Quad *sprite;
  int left;
  int right;

  if (((Shooter *)owner)->unknown_3d8 != 0) {
    aimed_entity = ((Shooter *)owner)->aimed_entity;
    if (aimed_entity != NULL) {
      aimed_type = *(signed char *)&aimed_entity->type;
      crosshair = ((Shooter *)owner)->hud_images->sprite;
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
  SpriteSheet_SelectRect(((Shooter *)owner)->hud_images, ((Shooter *)owner)->hud_images->sprite, 228, 127, 248, 147);
  app = GetApp();
  screen_height = app->engine->renderer->GetHeight();
  app2 = GetApp();
  ((Shooter *)owner)
      ->hud_images->sprite->SetSize((app2->engine->renderer->GetWidth() >> 1) - 10 << 16,
                                    (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    player = (Shooter *)owner;
    images = player->hud_images;
    images->sprite->SpriteRender(0);
  }
  ((Shooter *)owner)->hud_images->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
  if (*result >= *unknown_18) {
    return;
  }
  if (*result == 0) {
    flash_images = ((Shooter *)owner)->hud_images;
    sprite = flash_images->sprite;
    left = 0;
    right = 56;
    SpriteSheet_SelectRect(flash_images, sprite, left, 53, right, 111);
    ((Shooter *)owner)->hud_images->sprite->SetSize(0x1e0000, 0x640000, 0x550000, 0x550000);
    ((Shooter *)owner)->hud_images->sprite->SpriteRender(0);
  } else if (*result == 1) {
    flash_images = ((Shooter *)owner)->hud_images;
    sprite = flash_images->sprite;
    left = 57;
    right = 112;
    SpriteSheet_SelectRect(flash_images, sprite, left, 53, right, 111);
    ((Shooter *)owner)->hud_images->sprite->SetSize(0x1e0000, 0x640000, 0x550000, 0x550000);
    ((Shooter *)owner)->hud_images->sprite->SpriteRender(0);
  }
  *result = (signed char)(*result + 1);
}

void Incinerate::Load() {
  unknown_10 = 1;
  if (unknown_18 == NULL) {
    unknown_18 = (unsigned char *)operator new[](1);
  }
  if (result == NULL) {
    result = (unsigned char *)operator new[](unknown_10);
  }
  *unknown_18 = 2;
  *result = 2;
  owner = (PlayerView7 *)GetApp()->game->FindEntityByName("player");
}

int Incinerate::StartFiring(int stage, int) {
  if (stage == 0) {
    *result = (signed char)stage;
  }
}

// Fires the flame: lights oil, burns whatever it hits and uses up EVE.
int Incinerate::Update() {
  Vec3 muzzle;
  Vec3 player_position;
  Vec3 ray_direction;
  Vec3 temp;
  Vec3 aim_end;
  Vec3 facing;
  Vec3 aim_direction;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int probe_x;
    Vec3 probe;
  } together;
  auto &probe_x = together.probe_x;
  auto &probe = together.probe;
#else
  Vec3 probe;
  int probe_x;
#endif
  App *app;
  Vec3 *camera_offset;
  int eye_x;
  int eye_y;
  int eye_z;
  Vec3 *camera_direction;
  int start_y;
  int start_z;
  int end_y;
  int end_z;
  unsigned int i;
  Group *area;
  unsigned int item;
  Group *area_again;
  GroupEntry *item_slot;
  Entity *oil;
  int start_x;
  int distance;
  int scale;
  Entity *main_oil;
  App *(*get_app)(...);
  RayHit *hit;
  Vec3 *hit_x;
  int *hit_z;
  Incinerate *incinerate_object;
  Entity *oil_object;
  Entity *oil_object2;
  Entity *oil_object3;

  if (is_cast_pending != 1) {
    RETURN_NOTHING;
  }
  GET_POSITION(owner, &temp);
  player_position.Copy2(&temp);
  muzzle.Copy2(&player_position);
  Entity_GetFacing(&temp, (Entity *)owner);
  muzzle.x += (3072 * (temp.x >> 6) >> 10) * 64;
  Entity_GetFacing(&temp, (Entity *)owner);
  muzzle.z += (3072 * (temp.z >> 6) >> 10) * 64;
  temp.GetFacing((NitroSplicer *)owner);
  muzzle.x += ((temp.x >> 6) * 2048 >> 10) * 64;
  temp.GetFacing((NitroSplicer *)owner);
  muzzle.z += ((temp.z >> 6) * 2048 >> 10) * 64;
  muzzle.y = AT(Vec3, GetApp()->game->level->camera, 256).y + muzzle.y - 0x40000;
  incinerate_object = this;
  incinerate_object->StartFiring(0, (int)&muzzle);
  app = GetApp();
  camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
  eye_x = app->game->level->camera->position.x + camera_offset->x;
  eye_y = app->game->level->camera->position.y + camera_offset->y;
  eye_z = app->game->level->camera->position.z + camera_offset->z;
  temp.z = eye_z;
  temp.x = eye_x;
  temp.y = eye_y;
  aim_end.z = eye_z;
  aim_end.x = eye_x;
  aim_end.y = eye_y;
  Entity_GetFacing(&probe, (Entity *)owner);
  facing.Copy2(&probe);
  camera_direction = &GetApp()->game->level->camera->forward;
  probe.x = camera_direction->x;
  probe.y = camera_direction->y;
  probe.z = camera_direction->z;
  aim_direction.Copy2(&probe);
  start_y = temp.y;
  aim_end.x += aim_direction.x * 256;
  start_z = temp.z;
  aim_end.y += aim_direction.y * 256;
  aim_end.z += aim_direction.z * 256;
  end_y = aim_end.y;
  end_z = aim_end.z;
  probe.x = aim_end.x - temp.x;
  probe.y = end_y - start_y;
  probe.z = end_z - start_z;
  ray_direction.Copy2(&probe);
  ray_direction.x >>= 3;
  ray_direction.y >>= 3;
  ray_direction.z >>= 3;
  ray_direction.Normalize();
  probe.z = 0;
  for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > i; i = (i + 1) & 255) {
    item = 0;
    while ((area = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i])->area->entity_count > item) {
      area_again = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i];
      item_slot = (GroupEntry *)&area_again->area->entities[item];
      oil = item_slot->entity;
      if (oil->type == 28) {
        if (GetApp()->game->level_number == 3) {
          oil_object = oil;
          if (STRCMP(oil_object->GetName(), "oil_1") == 0) {
            item = (item + 1) & 255;
            continue;
          }
        }
        distance = 0;
        do {
          probe_x = temp.x;
          start_x = probe_x;
          probe.x = temp.y;
          probe.y = temp.z;
          scale = distance * 0x10000 >> 6;
          probe_x = start_x + ((ray_direction.x >> 6) * scale >> 10) * 64;
          probe.x += ((ray_direction.y >> 6) * scale >> 10) * 64;
          probe.y += ((ray_direction.z >> 6) * scale >> 10) * 64;
          if (probe_x >= AT(int, oil, 416) && probe_x <= AT(int, oil, 428) && probe.x >= AT(int, oil, 420) &&
              probe.x <= AT(int, oil, 432) && probe.y >= AT(int, oil, 424) && probe.y <= AT(int, oil, 436) &&
              GetApp()->game->level->collision->TraceShot(&temp, (Vec3 *)&probe_x, (Shooter *)owner, NULL)->kind == 0) {
            GetApp()->game->level->trail_source = (OilSlick *)oil;
            if (GetApp()->game->level_number == 3) {
              oil_object2 = oil;
              if (STRCMP(oil_object2->GetName(), "oil_3") != 0) {
                oil_object3 = oil;
                if (STRCMP(oil_object3->GetName(), "oil_4") != 0) {
                  goto ignite;
                }
              }
              main_oil = GetApp()->game->FindEntityByName("oil_1");
              GetApp()->game->level->trail_source = (OilSlick *)main_oil;
            }
          ignite:;
            GetApp()->game->level->trail_timer = 50;
            probe.x = ((Shooter *)owner)->unknown_68->unknown_4 + 0x20000;
            (&GetApp()->game->level->trail_position)->Copy2((Vec3 *)&probe_x);
            goto cast_ray;
          }
          distance += 12;
        } while (distance <= 256);
      }
      if (probe.z == 0) {
        item = (item + 1) & 255;
        continue;
      }
      goto cast_ray;
    }
    if (probe.z != 0) {
      break;
    }
  }
cast_ray:;
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (((Shooter *)owner)->aimed_entity == NULL || ((Shooter *)owner)->unknown_3d8 == 0) {
    this->hit = get_app()->game->level->collision->TraceShot(&temp, &aim_end, (Shooter *)owner, NULL);
  } else {
    hit = get_app()->game->level->collision->tree->trace_hit;
    this->hit = hit;
    hit->kind = 2;
    this->hit->entity = ((Shooter *)owner)->aimed_entity;
  }
  if (this->hit->kind == 1) {
    hit_x = (Vec3 *)(int *)&this->hit->point;
    *(int *)hit_x -= ((aim_direction.x >> 6) * 2048 >> 10) * 64;
    hit_z = &this->hit->point.z;
    *hit_z -= ((aim_direction.z >> 6) * 2048 >> 10) * 64;
    GetApp()->game->level->effects->Add(5, &this->hit->point, 3, NULL);
  }
  if (this->hit->kind == 2) {
    if ((unsigned int)(this->hit->entity->type - 14) >= 3) {
      if ((unsigned int)(this->hit->entity->type - 10) >= 2) {
        if ((unsigned int)(this->hit->entity->type - 2) >= 5) {
          goto finish;
        }
      }
    }
    GetApp()->game->level->effects->Add(5, &this->hit->point, 3, this->hit->entity);
  }
finish:;
  is_cast_pending = 0;
  ((GeneSlots *)((Shooter *)owner)->player_view)->AddEve(-GetApp()->game->level->values->plasmid_eve_cost);
}
