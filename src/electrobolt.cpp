// Electrobolt: the plasmid that shocks its target.

#include "bioshock.h"

Electrobolt::Electrobolt() {
  STRLEN("Electrobolt");
  STRCPY(((char *)((int)this + 36)), "Electrobolt");
}

// Draws the crosshair and the sparks, one picture per frame.
void Electrobolt::DrawHud(int unused, int green) {
  Entity *aimed_entity;
  unsigned char aimed_type;
  Quad *crosshair;
  int red;
  int blue;
  App *app;
  int screen_height;
  App *app2;
  PlayerView7 *player;
  SpriteSheet *images;
  int frame;
  Quad *sprite;
  SpriteSheet *flash_images;
  Quad *flash_sprite;
  int left;
  int right;
  int x;
  int y;
  int width;
  int height;

  if (owner->unknown_3d8 != 0) {
    aimed_entity = owner->aimed_entity;
    if (aimed_entity != NULL) {
      aimed_type = *(signed char *)&aimed_entity->type;
      crosshair = owner->hud_images->sprite;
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
  SpriteSheet_SelectRect(owner->hud_images, owner->hud_images->sprite, 228, 127, 248, 147);
  app = GetApp();
  screen_height = app->engine->renderer->GetHeight();
  app2 = GetApp();
  owner->hud_images->sprite->SetSize((app2->engine->renderer->GetWidth() >> 1) - 10 << 16,
                                     (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    player = owner;
    images = player->hud_images;
    images->sprite->SpriteRender(0);
  }
  owner->hud_images->sprite->SetColour(0x10000, 0x10000, 0x10000, 0x10000);
  if (*result >= 3) {
    return;
  }
  frame = (*result + 1) & 255;
  *result = (signed char)(*result + 1);
  if (frame == 1) {
    SpriteSheet_SelectRect(owner->hud_images, owner->hud_images->sprite, 56, 1, 112, 55);
    sprite = owner->hud_images->sprite;
    x = 0x1e0000;
    y = 0x960000;
    width = 0x640000;
    height = 0x6e0000;
    sprite->SetSize(x, y, width, height);
  } else if (frame == 2 || frame == 3) {
    SpriteSheet_SelectRect(owner->hud_images, owner->hud_images->sprite, 0, 1, 56, 55);
    sprite = owner->hud_images->sprite;
    y = 8192000;
    width = 0x780000;
    height = 0x8c0000;
  place_sprite:;
    x = 0x280000;
    sprite->SetSize(x, y, width, height);
  } else if (frame == 13) {
    SpriteSheet_SelectRect(owner->hud_images, owner->hud_images->sprite, 0, 1, 56, 55);
    sprite = owner->hud_images->sprite;
    x = 0xf0000;
    y = 8192000;
    width = 0x820000;
    height = 0x9b0000;
    sprite->SetSize(x, y, width, height);
  } else if (frame == 4) {
    SpriteSheet_SelectRect(owner->hud_images, owner->hud_images->sprite, 112, 1, 168, 55);
    sprite = owner->hud_images->sprite;
    x = 0x320000;
    y = 0x5f0000;
    width = 0x820000;
    height = 0x820000;
    sprite->SetSize(x, y, width, height);
  } else if (frame == 5) {
    flash_images = owner->hud_images;
    flash_sprite = flash_images->sprite;
    left = 0;
    right = 56;
  draw_frame:;
    SpriteSheet_SelectRect(flash_images, flash_sprite, left, 1, right, 55);
    sprite = owner->hud_images->sprite;
    x = 0x2d0000;
    y = 0x550000;
    width = 0x820000;
    height = 0x820000;
    sprite->SetSize(x, y, width, height);
  } else {
    if (frame == 6) {
      flash_images = owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 56;
      right = 112;
      goto draw_frame;
    }
    if (frame == 7) {
      flash_images = owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 112;
      right = 168;
      goto draw_frame;
    }
    if (frame == 8) {
      SpriteSheet_SelectRect(owner->hud_images, owner->hud_images->sprite, 56, 1, 112, 55);
      sprite = owner->hud_images->sprite;
      y = 0x6e0000;
      width = 0x640000;
      height = 0x640000;
      goto place_sprite;
    }
  }
  owner->hud_images->sprite->SpriteRender(0);
}

void Electrobolt::Load() {
  unknown_10 = 1;
  if (unknown_18 == NULL) {
    unknown_18 = (unsigned char *)operator new[](1);
  }
  if (result == NULL) {
    result = (unsigned char *)operator new[](unknown_10);
  }
  *unknown_18 = 8;
  *result = 8;
  owner = (PlayerView7 *)GetApp()->game->FindEntityByName("player");
}

int Electrobolt::StartFiring(int, int) { *result = 0; }

// Fires the bolt: charges water, shocks whatever it hits and uses up EVE.
int Electrobolt::Update() {
  Muzzle muzzle;
  Vec3 player_position;
  StartData start;
  Vec3 aim_end;
  Vec3 facing;
  Vec3 aim_direction;
  Vec3 ray_direction;
  Vec3 probe;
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
  App *(*get_app)(...);
  RayHit *hit;
  App *app2;
  int messages;
  Group *area;
  unsigned int j;
  Group *area_again;
  GroupEntry *item_slot;
  Entity *water;
  int step_y;
  int step_z;
  int step_x;
  int distance;
  int scale;
  char *probe_x;
  char *probe_y;
  char *probe_z;
  int messages2;
  Electrobolt *electrobolt_object;

  if (is_cast_pending != 1) {
    RETURN_NOTHING;
  }
  start.unknown_c = 0;
  GET_POSITION(owner, (Vec3 *)&start);
  player_position.Copy2((Vec3 *)&start);
  ((Vec3 *)&muzzle)->Copy2(&player_position);
  Entity_GetFacing((Vec3 *)&start, (Entity *)owner);
  muzzle.unknown_0 = &muzzle.unknown_0[3072 * (start.eye_x >> 6) >> 10];
  Entity_GetFacing((Vec3 *)&start, (Entity *)owner);
  muzzle.unknown_8 = &muzzle.unknown_8[3072 * (start.start_z >> 6) >> 10];
  ((Vec3 *)&start)->GetFacing((NitroSplicer *)owner);
  muzzle.unknown_0 = &muzzle.unknown_0[(start.eye_x >> 6) * 2048 >> 10];
  ((Vec3 *)&start)->GetFacing((NitroSplicer *)owner);
  muzzle.unknown_8 = &muzzle.unknown_8[(start.start_z >> 6) * 2048 >> 10];
  muzzle.unknown_4 = AT(Vec3, GetApp()->game->level->camera, 256).y + muzzle.unknown_4 - 0x40000;
  electrobolt_object = this;
  electrobolt_object->StartFiring(0, (int)&muzzle);
  app = GetApp();
  camera_offset = (Vec3 *)((int)app->game->level->camera + 256);
  eye_x = app->game->level->camera->position.x + camera_offset->x;
  eye_y = app->game->level->camera->position.y + camera_offset->y;
  eye_z = app->game->level->camera->position.z + camera_offset->z;
  start.start_z = eye_z;
  start.eye_x = eye_x;
  start.start_y = eye_y;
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
  start_y = start.start_y;
  aim_end.x += aim_direction.x * 256;
  start_z = start.start_z;
  aim_end.y += aim_direction.y * 256;
  aim_end.z += aim_direction.z * 256;
  end_y = aim_end.y;
  end_z = aim_end.z;
  probe.x = aim_end.x - start.eye_x;
  probe.y = end_y - start_y;
  probe.z = end_z - start_z;
  ray_direction.Copy2(&probe);
  ray_direction.x >>= 3;
  ray_direction.y >>= 3;
  ray_direction.z >>= 3;
  ray_direction.Normalize();
  for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > i; i = (i + 1) & 255) {
    for (j = 0; (area = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i])->area->entity_count > j;
         j = (j + 1) & 255) {
      area_again = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[i];
      item_slot = (GroupEntry *)&area_again->area->entities[j];
      water = item_slot->entity;
      if (water->type == 27) {
        probe.z = 6;
        probe.y = 128;
        step_y = ray_direction.y;
        step_z = ray_direction.z;
        step_x = ray_direction.x;
        muzzle.unknown_c = AT(int, water, 440);
        distance = 0;
        do {
          scale = distance * 0x10000 >> 6;
          probe_x = (char *)(start.eye_x + ((step_x >> 6) * scale >> 10) * 64);
          probe_y = (char *)(start.start_y + ((step_y >> 6) * scale >> 10) * 64);
          probe_z = (char *)(start.start_z + ((step_z >> 6) * scale >> 10) * 64);
          if ((int)probe_x >= muzzle.unknown_c && (int)probe_x <= AT(int, water, 452) &&
              (int)probe_y >= *(int *)(PathPoints *)((int)water + 444) && (int)probe_y <= AT(int, water, 456) &&
              (int)probe_z >= (int)AT(PathPoints, water, 444).unknown_4 && (int)probe_z <= AT(int, water, 460)) {
            start.unknown_c = 1;
            messages2 = (int)GetApp()->game->dispatcher;
            probe.x = 0;
            SendEntityEvent(messages2, (Entity *)owner, water, 0, 2, (char *)probe.x);
            break;
          }
          distance += probe.z;
        } while (distance <= probe.y);
      }
    }
  }
  if (start.unknown_c == 0) {
    get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
    if (owner->aimed_entity == NULL || owner->unknown_3d8 == 0) {
      this->hit = get_app()->game->level->collision->tree->TraceShot((Vec3 *)&start, &aim_end, (Entity *)owner, 2);
    } else {
      hit = get_app()->game->level->collision->tree->trace_hit;
      this->hit = hit;
      hit->kind = 2;
      this->hit->entity = owner->aimed_entity;
    }
    if (this->hit->kind == 1) {
      GetApp()->game->level->effects->Add(29, &this->hit->point, 15, NULL);
    } else if (this->hit->kind == 2) {
      if (this->hit->entity->type == 14) {
        if (this->hit->entity->is_active_2 != 0) {
          app2 = GetApp();
          messages = (int)app2->game->dispatcher;
          probe.x = 0;
          SendEntityEvent(messages, (Entity *)owner, this->hit->entity, 0, 18, (char *)probe.x);
        }
      } else {
        app2 = GetApp();
        messages = (int)app2->game->dispatcher;
        probe.x = 0;
        SendEntityEvent(messages, (Entity *)owner, this->hit->entity, 0, 18, (char *)probe.x);
      }
    }
  }
  is_cast_pending = 0;
  ((GeneSlots *)owner->player_view)->AddEve(-GetApp()->game->level->values->plasmid_eve_cost);
}
