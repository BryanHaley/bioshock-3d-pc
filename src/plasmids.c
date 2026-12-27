// Electro Bolt, Incinerate and Telekinesis.

#include "bioshock.h"

Electrobolt *Electrobolt_Create(Electrobolt *electrobolt) {
  if (electrobolt == NULL) {
    electrobolt = (Electrobolt *)operator_new(100);
    if (electrobolt == NULL) {
      electrobolt = NULL;
      return electrobolt;
    }
  }
  electrobolt->methods = (int)Electrobolt_methods;
  STRLEN("Electrobolt");
  STRCPY(electrobolt->unknown_24, "Electrobolt");
  return electrobolt;
}

// Draws the crosshair and the sparks, one picture per frame.
void Electrobolt_DrawHud(Electrobolt *electrobolt, int unused, int green) {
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

  if (electrobolt->owner->unknown_3d8 != 0) {
    aimed_entity = electrobolt->owner->aimed_entity;
    if (aimed_entity != NULL) {
      aimed_type = *(signed char *)&aimed_entity->type;
      crosshair = electrobolt->owner->hud_images->sprite;
      if (aimed_type <= 22) {
        green = 0;
        red = 0x10000;
        blue = 0;
      } else {
        red = 0;
        green = 0x10000;
        blue = 0x10000;
      }
      Quad_SetColour(crosshair, red, green, blue, 0x10000);
    }
  }
  SpriteSheet_SelectRect(electrobolt->owner->hud_images, electrobolt->owner->hud_images->sprite, 228, 127, 248, 147);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize(electrobolt->owner->hud_images->sprite,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 10 << 16,
                 (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    player = electrobolt->owner;
    images = player->hud_images;
    Sprite_Render(images->sprite, 0);
  }
  Quad_SetColour(electrobolt->owner->hud_images->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
  if (*electrobolt->unknown_14 >= 3) {
    return;
  }
  frame = (*electrobolt->unknown_14 + 1) & 255;
  *electrobolt->unknown_14 = (signed char)(*electrobolt->unknown_14 + 1);
  if (frame == 1) {
    SpriteSheet_SelectRect(electrobolt->owner->hud_images, electrobolt->owner->hud_images->sprite, 56, 1, 112, 55);
    sprite = electrobolt->owner->hud_images->sprite;
    x = 0x1e0000;
    y = 0x960000;
    width = 0x640000;
    height = 0x6e0000;
    Sprite_SetSize(sprite, x, y, width, height);
  } else if (frame == 2 || frame == 3) {
    SpriteSheet_SelectRect(electrobolt->owner->hud_images, electrobolt->owner->hud_images->sprite, 0, 1, 56, 55);
    sprite = electrobolt->owner->hud_images->sprite;
    y = 8192000;
    width = 0x780000;
    height = 0x8c0000;
  place_sprite:;
    x = 0x280000;
    Sprite_SetSize(sprite, x, y, width, height);
  } else if (frame == 13) {
    SpriteSheet_SelectRect(electrobolt->owner->hud_images, electrobolt->owner->hud_images->sprite, 0, 1, 56, 55);
    sprite = electrobolt->owner->hud_images->sprite;
    x = 0xf0000;
    y = 8192000;
    width = 0x820000;
    height = 0x9b0000;
    Sprite_SetSize(sprite, x, y, width, height);
  } else if (frame == 4) {
    SpriteSheet_SelectRect(electrobolt->owner->hud_images, electrobolt->owner->hud_images->sprite, 112, 1, 168, 55);
    sprite = electrobolt->owner->hud_images->sprite;
    x = 0x320000;
    y = 0x5f0000;
    width = 0x820000;
    height = 0x820000;
    Sprite_SetSize(sprite, x, y, width, height);
  } else if (frame == 5) {
    flash_images = electrobolt->owner->hud_images;
    flash_sprite = flash_images->sprite;
    left = 0;
    right = 56;
  draw_frame:;
    SpriteSheet_SelectRect(flash_images, flash_sprite, left, 1, right, 55);
    sprite = electrobolt->owner->hud_images->sprite;
    x = 0x2d0000;
    y = 0x550000;
    width = 0x820000;
    height = 0x820000;
    Sprite_SetSize(sprite, x, y, width, height);
  } else {
    if (frame == 6) {
      flash_images = electrobolt->owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 56;
      right = 112;
      goto draw_frame;
    }
    if (frame == 7) {
      flash_images = electrobolt->owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 112;
      right = 168;
      goto draw_frame;
    }
    if (frame == 8) {
      SpriteSheet_SelectRect(electrobolt->owner->hud_images, electrobolt->owner->hud_images->sprite, 56, 1, 112, 55);
      sprite = electrobolt->owner->hud_images->sprite;
      y = 0x6e0000;
      width = 0x640000;
      height = 0x640000;
      goto place_sprite;
    }
  }
  Sprite_Render(electrobolt->owner->hud_images->sprite, 0);
}

void Electrobolt_Initialise(Electrobolt *electrobolt) {
  electrobolt->unknown_10 = 1;
  if (electrobolt->unknown_18 == NULL) {
    electrobolt->unknown_18 = (unsigned char *)operator_new_array(1);
  }
  if (electrobolt->unknown_14 == NULL) {
    electrobolt->unknown_14 = (unsigned char *)operator_new_array(electrobolt->unknown_10);
  }
  *electrobolt->unknown_18 = 8;
  *electrobolt->unknown_14 = 8;
  electrobolt->owner = (PlayerView7 *)Game_FindEntityByName(GetApp()->game, "player");
}

void Electrobolt_StartFlash(Electrobolt *electrobolt) { *electrobolt->unknown_14 = 0; }

// Fires the bolt: charges water, shocks whatever it hits and uses up EVE.
void Electrobolt_Update(Electrobolt *electrobolt) {
  Muzzle muzzle;
  Vec3 player_position;
  Start start;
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
  App *(*get_app)();
  TraceHit *hit;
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

  if (electrobolt->is_cast_pending != 1) {
    return;
  }
  start.unknown_c = 0;
  VCALL(electrobolt->owner, ENTITY_GET_POSITION)(&start, electrobolt->owner);
  Vec3_Copy(&player_position, (Vec3 *)&start);
  Vec3_Copy((Vec3 *)&muzzle, &player_position);
  Entity_GetFacing((Vec3 *)&start, (Entity *)electrobolt->owner);
  muzzle.unknown_0 = &muzzle.unknown_0[3072 * (start.eye_x >> 6) >> 10];
  Entity_GetFacing((Vec3 *)&start, (Entity *)electrobolt->owner);
  muzzle.unknown_8 = &muzzle.unknown_8[3072 * (start.start_z >> 6) >> 10];
  SceneNode_GetFacing((Vec3 *)&start, (Node3 *)electrobolt->owner);
  muzzle.unknown_0 = &muzzle.unknown_0[(start.eye_x >> 6) * 2048 >> 10];
  SceneNode_GetFacing((Vec3 *)&start, (Node3 *)electrobolt->owner);
  muzzle.unknown_8 = &muzzle.unknown_8[(start.start_z >> 6) * 2048 >> 10];
  muzzle.unknown_4 = GetApp()->game->level->camera->eye_offset.y + muzzle.unknown_4 - 0x40000;
  electrobolt_object = electrobolt;
  VCALL(electrobolt_object, 12)(electrobolt_object, 0, &muzzle);
  app = GetApp();
  camera_offset = &app->game->level->camera->eye_offset;
  eye_x = app->game->level->camera->position.x + camera_offset->x;
  eye_y = app->game->level->camera->position.y + camera_offset->y;
  eye_z = app->game->level->camera->position.z + camera_offset->z;
  start.start_z = eye_z;
  start.eye_x = eye_x;
  start.start_y = eye_y;
  aim_end.z = eye_z;
  aim_end.x = eye_x;
  aim_end.y = eye_y;
  Entity_GetFacing(&probe, (Entity *)electrobolt->owner);
  Vec3_Copy(&facing, &probe);
  camera_direction = &GetApp()->game->level->camera->forward;
  probe.x = camera_direction->x;
  probe.y = camera_direction->y;
  probe.z = camera_direction->z;
  Vec3_Copy(&aim_direction, &probe);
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
  Vec3_Copy(&ray_direction, &probe);
  ray_direction.x >>= 3;
  ray_direction.y >>= 3;
  ray_direction.z >>= 3;
  Vec3_Normalize(&ray_direction);
  for (i = 0; *(unsigned int *)&GetApp()->game->water_sectors.count > i; i = (i + 1) & 255) {
    for (j = 0; (area = (Group *)&GetApp()->game->water_sectors.items[i])->area->entity_count > j; j = (j + 1) & 255) {
      area_again = (Group *)&GetApp()->game->water_sectors.items[i];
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
          if ((int)probe_x >= muzzle.unknown_c && (int)probe_x <= water->unknown_1c4 &&
              (int)probe_y >= *(int *)&water->path_points && (int)probe_y <= water->unknown_1c8 &&
              (int)probe_z >= (int)water->path_points.unknown_4 && (int)probe_z <= water->unknown_1cc) {
            start.unknown_c = 1;
            messages2 = GetApp()->game->dispatcher;
            probe.x = 0;
            SendEntityEvent(messages2, (Entity *)electrobolt->owner, water, 0, 2, (char *)probe.x);
            break;
          }
          distance += probe.z;
        } while (distance <= probe.y);
      }
    }
  }
  if (start.unknown_c == 0) {
    get_app = GET_HELPER()->GetAppInstance;
    if (electrobolt->owner->aimed_entity == NULL || electrobolt->owner->unknown_3d8 == 0) {
      electrobolt->hit = CollisionMap_TraceShot((CollisionMap *)get_app()->game->level->collision->tree, (Vec3 *)&start,
                                                &aim_end, (Entity *)electrobolt->owner, 2);
    } else {
      hit = (TraceHit *)get_app()->game->level->collision->tree->unknown_18;
      electrobolt->hit = hit;
      hit->kind = 2;
      electrobolt->hit->entity = electrobolt->owner->aimed_entity;
    }
    if (electrobolt->hit->kind == 1) {
      Effects_Add(GetApp()->game->level->effects, 29, &electrobolt->hit->point, 15, NULL);
    } else if (electrobolt->hit->kind == 2) {
      if (electrobolt->hit->entity->type == 14) {
        if (electrobolt->hit->entity->is_active_2 != 0) {
          app2 = GetApp();
          messages = app2->game->dispatcher;
          probe.x = 0;
          SendEntityEvent(messages, (Entity *)electrobolt->owner, electrobolt->hit->entity, 0, 18, (char *)probe.x);
        }
      } else {
        app2 = GetApp();
        messages = app2->game->dispatcher;
        probe.x = 0;
        SendEntityEvent(messages, (Entity *)electrobolt->owner, electrobolt->hit->entity, 0, 18, (char *)probe.x);
      }
    }
  }
  electrobolt->is_cast_pending = 0;
  Player_AddEve(&electrobolt->owner->player_view, -GetApp()->game->level->values->plasmid_eve_cost);
}

int Electrobolt_Destroy(Weapon2 *electrobolt, int should_free) {
  int result;

  electrobolt->methods = (int)Weapon_methods;
  if (electrobolt->unknown_18 != 0) {
    operator_delete_array(electrobolt->unknown_18);
    electrobolt->unknown_18 = 0;
  }
  result = electrobolt->result;
  if (result != 0) {
    result = operator_delete_array(result);
    electrobolt->result = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)electrobolt);
  }
  return result;
}

Incinerate *Incinerate_Create(Incinerate *incinerate) {
  if (incinerate == NULL) {
    incinerate = (Incinerate *)operator_new(104);
    if (incinerate == NULL) {
      incinerate = NULL;
      return incinerate;
    }
  }
  incinerate->methods = (int)Incinerate_methods;
  STRLEN("Incinerate");
  STRCPY(incinerate->unknown_24, "Incinerate");
  return incinerate;
}

void Incinerate_DrawHud(Incinerate *incinerate, int unused, int green) {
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

  if (incinerate->owner->unknown_3d8 != 0) {
    aimed_entity = incinerate->owner->aimed_entity;
    if (aimed_entity != NULL) {
      aimed_type = *(signed char *)&aimed_entity->type;
      crosshair = incinerate->owner->hud_images->sprite;
      if (aimed_type <= 22) {
        green = 0;
        red = 0x10000;
        blue = 0;
      } else {
        red = 0;
        green = 0x10000;
        blue = 0x10000;
      }
      Quad_SetColour(crosshair, red, green, blue, 0x10000);
    }
  }
  SpriteSheet_SelectRect(incinerate->owner->hud_images, incinerate->owner->hud_images->sprite, 228, 127, 248, 147);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize(incinerate->owner->hud_images->sprite,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 10 << 16,
                 (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    player = incinerate->owner;
    images = player->hud_images;
    Sprite_Render(images->sprite, 0);
  }
  Quad_SetColour(incinerate->owner->hud_images->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
  if (*incinerate->stage >= *incinerate->unknown_18) {
    return;
  }
  if (*incinerate->stage == 0) {
    flash_images = incinerate->owner->hud_images;
    sprite = flash_images->sprite;
    left = 0;
    right = 56;
    SpriteSheet_SelectRect(flash_images, sprite, left, 53, right, 111);
    Sprite_SetSize(incinerate->owner->hud_images->sprite, 0x1e0000, 0x640000, 0x550000, 0x550000);
    Sprite_Render(incinerate->owner->hud_images->sprite, 0);
  } else if (*incinerate->stage == 1) {
    flash_images = incinerate->owner->hud_images;
    sprite = flash_images->sprite;
    left = 57;
    right = 112;
    SpriteSheet_SelectRect(flash_images, sprite, left, 53, right, 111);
    Sprite_SetSize(incinerate->owner->hud_images->sprite, 0x1e0000, 0x640000, 0x550000, 0x550000);
    Sprite_Render(incinerate->owner->hud_images->sprite, 0);
  }
  *incinerate->stage = (signed char)(*incinerate->stage + 1);
}

void Incinerate_Initialise(Incinerate *incinerate) {
  incinerate->unknown_10 = 1;
  if (incinerate->unknown_18 == NULL) {
    incinerate->unknown_18 = (unsigned char *)operator_new_array(1);
  }
  if (incinerate->stage == NULL) {
    incinerate->stage = (unsigned char *)operator_new_array(incinerate->unknown_10);
  }
  *incinerate->unknown_18 = 2;
  *incinerate->stage = 2;
  incinerate->owner = (Shooter *)Game_FindEntityByName(GetApp()->game, "player");
}

void Incinerate_StartFlash(Incinerate *incinerate, int stage) {
  if (stage == 0) {
    *incinerate->stage = (signed char)stage;
  }
}

// Fires the flame: lights oil, burns whatever it hits and uses up EVE.
void Incinerate_Update(Incinerate *incinerate) {
  Vec3 muzzle;
  Vec3 player_position;
  Vec3 ray_direction;
  Vec3 temp;
  Vec3 aim_end;
  Vec3 facing;
  Vec3 aim_direction;
  Vec3 probe;
  int probe_x;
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
  App *(*get_app)();
  TraceHit *hit;
  int *hit_x;
  int *hit_z;
  Incinerate *incinerate_object;
  Entity *oil_object;
  Entity *oil_object2;
  Entity *oil_object3;

  if (incinerate->is_cast_pending != 1) {
    return;
  }
  VCALL(incinerate->owner, 28)(&temp, incinerate->owner);
  Vec3_Copy(&player_position, &temp);
  Vec3_Copy(&muzzle, &player_position);
  Entity_GetFacing(&temp, (Entity *)incinerate->owner);
  muzzle.x += (3072 * (temp.x >> 6) >> 10) * 64;
  Entity_GetFacing(&temp, (Entity *)incinerate->owner);
  muzzle.z += (3072 * (temp.z >> 6) >> 10) * 64;
  SceneNode_GetFacing(&temp, (Node3 *)incinerate->owner);
  muzzle.x += ((temp.x >> 6) * 2048 >> 10) * 64;
  SceneNode_GetFacing(&temp, (Node3 *)incinerate->owner);
  muzzle.z += ((temp.z >> 6) * 2048 >> 10) * 64;
  muzzle.y = GetApp()->game->level->camera->eye_offset.y + muzzle.y - 0x40000;
  incinerate_object = incinerate;
  VCALL(incinerate_object, 12)(incinerate_object, 0, &muzzle);
  app = GetApp();
  camera_offset = &app->game->level->camera->eye_offset;
  eye_x = app->game->level->camera->position.x + camera_offset->x;
  eye_y = app->game->level->camera->position.y + camera_offset->y;
  eye_z = app->game->level->camera->position.z + camera_offset->z;
  temp.z = eye_z;
  temp.x = eye_x;
  temp.y = eye_y;
  aim_end.z = eye_z;
  aim_end.x = eye_x;
  aim_end.y = eye_y;
  Entity_GetFacing(&probe, (Entity *)incinerate->owner);
  Vec3_Copy(&facing, &probe);
  camera_direction = &GetApp()->game->level->camera->forward;
  probe.x = camera_direction->x;
  probe.y = camera_direction->y;
  probe.z = camera_direction->z;
  Vec3_Copy(&aim_direction, &probe);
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
  Vec3_Copy(&ray_direction, &probe);
  ray_direction.x >>= 3;
  ray_direction.y >>= 3;
  ray_direction.z >>= 3;
  Vec3_Normalize(&ray_direction);
  probe.z = 0;
  for (i = 0; *(unsigned int *)&GetApp()->game->water_sectors.count > i; i = (i + 1) & 255) {
    item = 0;
    while ((area = (Group *)&GetApp()->game->water_sectors.items[i])->area->entity_count > item) {
      area_again = (Group *)&GetApp()->game->water_sectors.items[i];
      item_slot = (GroupEntry *)&area_again->area->entities[item];
      oil = item_slot->entity;
      if (oil->type == 28) {
        if (GetApp()->game->level_number == 3) {
          oil_object = oil;
          if (STRCMP(VCALL(oil_object, ENTITY_GET_NAME)(oil_object), "oil_1") == 0) {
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
          if (probe_x >= oil->unknown_1a0 && probe_x <= oil->unknown_1ac && probe.x >= oil->unknown_1a4 &&
              probe.x <= oil->unknown_1b0 && probe.y >= oil->unknown_1a8 && probe.y <= oil->unknown_1b4 &&
              CollisionWorld_TraceShot(GetApp()->game->level->collision, &temp, (Vec3 *)&probe_x, incinerate->owner,
                                       NULL)
                      ->kind == 0) {
            GetApp()->game->level->trail_source = oil;
            if (GetApp()->game->level_number == 3) {
              oil_object2 = oil;
              if (STRCMP(VCALL(oil_object2, ENTITY_GET_NAME)(oil_object2), "oil_3") != 0) {
                oil_object3 = oil;
                if (STRCMP(VCALL(oil_object3, ENTITY_GET_NAME)(oil_object3), "oil_4") != 0) {
                  goto ignite;
                }
              }
              main_oil = Game_FindEntityByName(GetApp()->game, "oil_1");
              GetApp()->game->level->trail_source = main_oil;
            }
          ignite:;
            GetApp()->game->level->trail_timer = 50;
            probe.x = incinerate->owner->unknown_68->unknown_4 + 0x20000;
            Vec3_Copy(&GetApp()->game->level->trail_position, (Vec3 *)&probe_x);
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
  get_app = GET_HELPER()->GetAppInstance;
  if (incinerate->owner->aimed_entity == NULL || incinerate->owner->unknown_3d8 == 0) {
    incinerate->hit =
        CollisionWorld_TraceShot(get_app()->game->level->collision, &temp, &aim_end, incinerate->owner, NULL);
  } else {
    hit = (TraceHit *)get_app()->game->level->collision->tree->unknown_18;
    incinerate->hit = hit;
    hit->kind = 2;
    incinerate->hit->entity = incinerate->owner->aimed_entity;
  }
  if (incinerate->hit->kind == 1) {
    hit_x = (int *)&incinerate->hit->point;
    *hit_x -= ((aim_direction.x >> 6) * 2048 >> 10) * 64;
    hit_z = &incinerate->hit->point.z;
    *hit_z -= ((aim_direction.z >> 6) * 2048 >> 10) * 64;
    Effects_Add(GetApp()->game->level->effects, 5, &incinerate->hit->point, 3, NULL);
  }
  if (incinerate->hit->kind == 2) {
    if ((unsigned int)(incinerate->hit->entity->type - 14) >= 3) {
      if ((unsigned int)(incinerate->hit->entity->type - 10) >= 2) {
        if ((unsigned int)(incinerate->hit->entity->type - 2) >= 5) {
          goto finish;
        }
      }
    }
    Effects_Add(GetApp()->game->level->effects, 5, &incinerate->hit->point, 3, (OwnerObject *)incinerate->hit->entity);
  }
finish:;
  incinerate->is_cast_pending = 0;
  Player_AddEve(&incinerate->owner->player_view, -GetApp()->game->level->values->plasmid_eve_cost);
}

int Incinerate_Destroy(Weapon2 *incinerate, int should_free) {
  int result;

  incinerate->methods = (int)Weapon_methods;
  if (incinerate->unknown_18 != 0) {
    operator_delete_array(incinerate->unknown_18);
    incinerate->unknown_18 = 0;
  }
  result = incinerate->result;
  if (result != 0) {
    result = operator_delete_array(result);
    incinerate->result = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)incinerate);
  }
  return result;
}

Telekinesis *Telekinesis_Create(Telekinesis *telekinesis) {
  if (telekinesis == NULL) {
    telekinesis = (Telekinesis *)operator_new(88);
    if (telekinesis == NULL) {
      telekinesis = NULL;
      return telekinesis;
    }
  }
  telekinesis->methods = (int)Telekinesis_methods;
  STRLEN("Telekinesis");
  STRCPY(telekinesis->unknown_24, "Telekinesis");
  return telekinesis;
}

void Telekinesis_FindPlayer(Telekinesis *telekinesis) {
  telekinesis->unknown_1c = Game_FindEntityByName(GetApp()->game, "player");
}

// Grabs the enemy or object the player is aiming at, or throws the one already held.
void Telekinesis_Use(int telekinesis) {
  Vec3 eye_position;
  int hit_position[3];
  Vec3 reach_position;
  Vec3 camera_position;
  Vec3 direction;
  int work[3];
  Entity *no_entity;
  BrewHelpers *helpers;
  App *app;
  char *camera_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *camera_y;
  Eye *eye;
  CameraDirection *camera_direction;
  CollisionWorld *collision;
  FormatFunction *hit;
  App *app2;
  CollisionWorld *second_collision;
  FormatFunction *second_hit;
  int game_events;
  int release_events;

  no_entity = NULL;
  helpers = GET_HELPER();
  if (AT(unsigned char, telekinesis, 87) == 1) {
    app = helpers->GetAppInstance();
    camera_x = (char *)app->game->level->camera->position.x;
    camera_offset = &app->game->level->camera->eye_offset;
    offset_x = camera_offset->x;
    offset_y = camera_offset->y;
    camera_y = (char *)app->game->level->camera->position.y;
    eye_position.z = app->game->level->camera->position.z + camera_offset->z;
    eye_position.x = (int)&camera_x[offset_x];
    eye_position.y = (int)&camera_y[offset_y];
    VCALL(AT(int, telekinesis, 28), 28)(hit_position, AT(int, telekinesis, 28));
    reach_position.x = eye_position.x;
    reach_position.y = eye_position.y;
    reach_position.z = eye_position.z;
    eye = (Eye *)AT(int, AT(int, telekinesis, 28), 112);
    *work = eye->work;
    work[1] = eye->unknown_4;
    work[2] = eye->unknown_8;
    Vec3_Copy(&camera_position, (Vec3 *)work);
    camera_direction = (CameraDirection *)&GetApp()->game->level->camera->forward;
    *work = (int)camera_direction->work;
    work[1] = (int)camera_direction->unknown_4;
    work[2] = camera_direction->unknown_8;
    Vec3_Copy(&direction, (Vec3 *)work);
    reach_position.x += direction.x * 256;
    reach_position.y += direction.y * 256;
    reach_position.z += direction.z * 256;
    collision = GetApp()->game->level->collision;
    *work = 1;
    hit = (FormatFunction *)CollisionWorld_TraceShot(collision, &eye_position, &reach_position,
                                                     (Shooter *)AT(int, telekinesis, 28), (char *)*work);
    AT(int, telekinesis, 32) = (int)hit;
    if (hit->unknown_0 != 1) {
      if (hit->unknown_0 == 2) {
        Level_AddActiveEntity(GetApp()->game->level, (Entity *)AT(int, AT(int, telekinesis, 32), 4));
        app2 = GetApp();
      grab_entity:;
        game_events = app2->game->dispatcher;
        *work = 20;
        work[1] = 0;
        SendEntityEvent(game_events, (Entity *)AT(int, telekinesis, 28), (Entity *)AT(int, AT(int, telekinesis, 32), 4),
                        0, *work, (char *)work[1]);
        AT(int, AT(int, telekinesis, 28), 564) = AT(int, AT(int, telekinesis, 32), 4);
      } else if (hit->unknown_0 == 0) {
        eye_position.y += 0x20000;
        Vec3_Copy(&reach_position, &eye_position);
        reach_position.x += direction.x * 256;
        reach_position.y += direction.y * 256;
        reach_position.z += direction.z * 256;
        second_collision = GetApp()->game->level->collision;
        *work = 1;
        second_hit = (FormatFunction *)CollisionWorld_TraceShot(second_collision, &eye_position, &reach_position,
                                                                (Shooter *)AT(int, telekinesis, 28), (char *)*work);
        AT(int, telekinesis, 32) = (int)second_hit;
        if (second_hit->unknown_0 != 1 && second_hit->unknown_0 == 2) {
          Level_AddActiveEntity(GetApp()->game->level, (Entity *)AT(int, AT(int, telekinesis, 32), 4));
          app2 = GetApp();
          goto grab_entity;
        }
      }
    }
    AT(unsigned char, telekinesis, 87) = 0;
  } else {
    if (AT(unsigned char, telekinesis, 87) != 2) {
      return;
    }
    release_events = helpers->GetAppInstance()->game->dispatcher;
    *work = 21;
    work[1] = 0;
    SendEntityEvent(release_events, (Entity *)AT(int, telekinesis, 28),
                    (Entity *)AT(int, AT(int, telekinesis, 28), 564), 0, *work, (char *)work[1]);
    AT(unsigned char, telekinesis, 87) = 0;
    AT(int, AT(int, telekinesis, 28), 564) = (int)no_entity;
    Player_AddEve((PlayerView5 *)(AT(int, telekinesis, 28) + 320), -GetApp()->game->level->values->plasmid_eve_cost);
  }
}

int Telekinesis_Destroy(Weapon2 *telekinesis, int should_free) {
  int result;

  telekinesis->methods = (int)Weapon_methods;
  if (telekinesis->unknown_18 != 0) {
    operator_delete_array(telekinesis->unknown_18);
    telekinesis->unknown_18 = 0;
  }
  result = telekinesis->result;
  if (result != 0) {
    result = operator_delete_array(result);
    telekinesis->result = 0;
  }
  if (should_free != 0) {
    return operator_delete((int)telekinesis);
  }
  return result;
}

// Loads the sprites, sparks and water bolt that the player's powers draw.
void PlasmidEffects_Load(PlasmidEffects *effects) {
  int sprite_name;
  int name_parts[3];
  int slot;
  TexturedQuad *flame_sprite;
  int old_name;
  ElectroEffect *splicer_effect;
  int splicer_slot;
  ElectroEffect *bot_effect;
  int bot_slot;
  ElectroEffect *daddy_effect;
  int daddy_slot;
  ElectroEffect *camera_effect;
  int camera_slot;
  ElectroEffect *turret_effect;
  int turret_slot;
  ElectroEffect *spark_effect;
  int spark_slot;
  WaterBolt *bolt;
  Model *model;
  int bolt_slot;

  effects->unknown_0 = 0;
  slot = 0;
  do {
    *(short *)((int)effects + slot * 2 + 2) = 0;
    slot++;
    effects->daddy_effects = NULL;
  } while (slot < 20);
  flame_sprite = TexturedQuad_Create(NULL, GetApp()->game->engine);
  effects->flame_sprite = flame_sprite;
  sprite_name = 0;
  name_parts[1] = (int)"sprite_encinerat.png";
  name_parts[2] = 0;
  *name_parts = (int)"sprite_encinerat.png";
  String_AssignLimited((String *)&sprite_name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  VCALL(flame_sprite, QUAD_LOAD_TEXTURE)(flame_sprite, &sprite_name, 1);
  old_name = sprite_name;
  FREE(old_name);
  effects->flame_sprite->unknown_b4 = 1;
  effects->flame_sprite->unknown_b8 = 1;
  splicer_slot = 0;
  effects->splicer_effects = (ElectroEffect **)operator_new_array(12);
  do {
    splicer_effect = ElectroEffect_Create(NULL, 1);
    effects->splicer_effects[splicer_slot] = splicer_effect;
    splicer_effect->unknown_8 = 1;
    splicer_slot = (short)(splicer_slot + 1);
  } while (splicer_slot < 3);
  bot_slot = 0;
  effects->bot_effects = (ElectroEffect **)operator_new_array(4);
  do {
    bot_effect = ElectroEffect_Create(NULL, 3);
    effects->bot_effects[bot_slot] = bot_effect;
    bot_effect->unknown_8 = 1;
    bot_slot = (short)(bot_slot + 1);
  } while (bot_slot < 1);
  if (GetApp()->game->level_number > 2) {
    daddy_slot = 0;
    effects->daddy_effects = (ElectroEffect **)operator_new_array(8);
    do {
      daddy_effect = ElectroEffect_Create(NULL, 2);
      effects->daddy_effects[daddy_slot] = daddy_effect;
      daddy_effect->unknown_8 = 1;
      daddy_slot = (short)(daddy_slot + 1);
    } while (daddy_slot < 2);
    camera_slot = 0;
    effects->camera_effects = (ElectroEffect **)operator_new_array(4);
    do {
      camera_effect = ElectroEffect_Create(NULL, 4);
      effects->camera_effects[camera_slot] = camera_effect;
      camera_effect->unknown_8 = 1;
      camera_slot = (short)(camera_slot + 1);
    } while (camera_slot < 1);
    turret_slot = 0;
    effects->turret_effects = (ElectroEffect **)operator_new_array(4);
    do {
      turret_effect = ElectroEffect_Create(NULL, 5);
      effects->turret_effects[turret_slot] = turret_effect;
      turret_effect->unknown_8 = 1;
      turret_slot = (short)(turret_slot + 1);
    } while (turret_slot < 1);
    spark_slot = 0;
    effects->spark_effects = (ElectroEffect **)operator_new_array(4);
    do {
      spark_effect = ElectroEffect_Create(NULL, 6);
      effects->spark_effects[spark_slot] = spark_effect;
      spark_effect->unknown_8 = 1;
      spark_slot = (short)(spark_slot + 1);
    } while (spark_slot < 1);
  }
  bolt_slot = 0;
  effects->water_bolts = (WaterBolt **)operator_new_array(4);
  do {
    bolt = (WaterBolt *)operator_new(16);
    if (bolt != NULL) {
      model = Model_Create(NULL, GetApp()->game->engine);
      bolt->model = model;
      Model_Load((ModelView *)model, "water_bolt.m3d");
      bolt->unknown_c = 60;
    }
    effects->water_bolts[bolt_slot] = bolt;
    bolt_slot = (short)(bolt_slot + 1);
    bolt->unknown_4 = 1;
  } while (bolt_slot < 1);
  effects->unknown_34 = (int)operator_new_array(80);
  effects->player = Game_FindEntityByName(GetApp()->game, "player");
  effects->unknown_38 = 0;
}
