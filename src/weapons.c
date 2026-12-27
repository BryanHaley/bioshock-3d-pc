// The wrench, pistol, shotgun, machine gun and grenade launcher.

#include "bioshock.h"

GrenadeLauncher *GrenadeLauncher_Create(GrenadeLauncher *launcher) {
  if (launcher == NULL) {
    launcher = (GrenadeLauncher *)operator_new(340);
    if (launcher == NULL) {
      launcher = NULL;
      return launcher;
    }
  }
  launcher->model = NULL;
  launcher->is_owned = 0;
  launcher->unknown_5c = 0;
  launcher->unknown_94 = 0;
  launcher->launcher_methods = (LauncherMethods *)GrenadeLauncher_methods;
  Array_Construct((int)launcher + 168, (int)launcher + 216, 12, (int)Vec3_Create);
  Array_Construct((int)launcher + 216, (int)launcher + 264, 12, (int)Vec3_Create);
  Array_Construct((int)launcher + 264, (int)&launcher->zero, 12, (int)Vec3_Create);
  Weapon_SetName((Wrench *)launcher, "GrenadeLauncher");
  return launcher;
}

// Hurts everything living close enough to a grenade when it goes off.
void GrenadeLauncher_DamageNearby(GrenadeLauncher *launcher, int grenade_index) {
  Vec3 target_position;
  int damage;
  char *position_pointer;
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

  grenade = (Slot2 *)((int)launcher + grenade_index * 4);
  for (i = 0; *(unsigned int *)&GetApp()->game->pending_sector_list.count > i; i = (i + 1) & 255) {
    entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[i];
    entity = entry->entity;
    if ((launcher->zero == 0 || entity->type != 0) && entity->is_active != 0) {
      is_alive = entity->is_active_2;
      if (is_alive != 0 && entity->is_dead == NULL) {
        entity_object = entity;
        VCALL(entity_object, ENTITY_GET_POSITION)(&position_pointer, entity_object);
        Vec3_Copy(&target_position, (Vec3 *)&position_pointer);
        if (AbsInt(target_position.y - grenade->model_2->offset.y) < 0xf0000 &&
            (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree,
                                          &grenade->model_2->offset, &target_position) < 0x190000) {
          launcher->damage_bonus = 20;
          entity_type = *(signed char *)&entity->type;
          if ((unsigned int)(entity_type - 2) < 5) {
            switch (entity_type) {
            case 6:
              damage_bonus = AT(unsigned char, GetApp()->game->level->values, 99);
            set_bonus:;
              launcher->damage_bonus = damage_bonus;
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
                splicer_kind = entity->splicer_kind;
                helpers = GET_HELPER();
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
          damage = *(unsigned short *)&launcher->unknown_8 + *(unsigned short *)&launcher->damage_bonus;
          events = GetApp()->game->dispatcher;
          position_pointer = (char *)&damage;
          SendEntityEvent(events, launcher->owner, entity, 0, 17, position_pointer);
        }
      }
    }
  }
}

void GrenadeLauncher_DrawHud(GrenadeLauncher *launcher, int unused_value, int green) {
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

  if (launcher->owner->unknown_3d8 != 0) {
    target = launcher->owner->unknown_3f0;
    if (target != NULL) {
      target_type = *(signed char *)&target->type;
      crosshair = launcher->owner->sprite_sheet->sprite;
      if (target_type <= 22) {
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
  SpriteSheet_SelectRect(launcher->owner->sprite_sheet, launcher->owner->sprite_sheet->sprite, 221, 56, 255, 81);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize(launcher->owner->sprite_sheet->sprite,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 7 << 16,
                 (screen_height >> 1) - 6 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    owner = launcher->owner;
    hud = owner->sprite_sheet;
    Sprite_Render(hud->sprite, 0);
  }
  Quad_SetColour(launcher->owner->sprite_sheet->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
  if (*launcher->flash_frame < *launcher->flash_length) {
    SpriteSheet_SelectRect(launcher->owner->sprite_sheet, launcher->owner->sprite_sheet->sprite, 0, 77, 26, 107);
    Sprite_SetSize(launcher->owner->sprite_sheet->sprite, 0x730000, 8192000, 0x320000, 0x320000);
    Sprite_Render(launcher->owner->sprite_sheet->sprite, 0);
    *launcher->flash_frame = (signed char)(*launcher->flash_frame + 1);
  }
}

void GrenadeLauncher_Initialise(GrenadeLauncher *launcher) {
  int *model;
  int zero;
  unsigned int index;
  Slot2 *slot;
  Model2 *grenade_model;
  GrenadeLauncher *grenade_slot;
  GrenadeLauncher *launcher_for_standard;
  GrenadeLauncher *launcher_for_second;
  GrenadeLauncher *launcher_for_third;

  if (launcher->model == NULL) {
    model = (int *)Model_Create(NULL, GetApp()->game->engine);
    launcher->model = model;
    Model_Load((ModelView *)model, "grenadelauncher.m3d");
  }
  zero = 0;
  index = 0;
  do {
    slot = (Slot2 *)((int)launcher + index * 4);
    if (slot->model_2 == NULL) {
      grenade_model = (Model2 *)Model_Create(NULL, GetApp()->game->engine);
      slot->model_2 = grenade_model;
      Model_Load((ModelView *)grenade_model, "grenade_nitrosplicer.m3d");
    }
    grenade_slot = (GrenadeLauncher *)((int)launcher + index);
    grenade_slot->is_grenade_active = 0;
    grenade_slot->unknown_14d = 0;
    index = (index + 1) & 255;
  } while (index < 4);
  launcher->unknown_14 = 1;
  if (launcher->flash_length == NULL) {
    launcher->flash_length = (unsigned char *)operator_new_array(1);
  }
  if (launcher->flash_frame == NULL) {
    launcher->flash_frame = (unsigned char *)operator_new_array(launcher->unknown_14);
  }
  launcher->owner = Game_FindEntityByName(GetApp()->game, "player");
  *launcher->flash_length = 1;
  *launcher->flash_frame = 1;
  launcher->clip_size = GetApp()->game->level->values->grenade_clip_size;
  launcher_for_standard = launcher;
  VCALL(launcher_for_standard, WEAPON_LOAD_AMMO)(launcher_for_standard, 0);
  launcher_for_second = launcher;
  VCALL(launcher_for_second, WEAPON_LOAD_AMMO)(launcher_for_second, 1);
  launcher_for_third = launcher;
  VCALL(launcher_for_third, WEAPON_LOAD_AMMO)(launcher_for_third, 2);
  launcher->unknown_8 = 0;
  launcher->zero = zero;
  launcher->unknown_14c = 0;
}

// Flies a thrown grenade: bounces it off walls and blows it up on the floor or on someone.
void GrenadeLauncher_MoveGrenade(GrenadeLauncher *launcher, int grenade_index) {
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
  Model2 *model;
  Model2 *model_2;
  CollisionWorld *collision;
  Entity *owner;
  TraceHit *hit;
  App *app;
  Effects *effects;
  Model2 *model_3;
  Vec3 *velocity;
  int normal_x;
  int bounce_z;
  Model2 *model_4;
  Effects *effects_2;
  int *spin_x;
  int *spin_z;
  Model2 *model_5;
  Model2 *model_object;
  Model2 *model_object_3;
  Model2 *model_object_4;
  Model2 *model_object_5;

  grenade = (Slot2 *)((int)launcher + grenade_index * 4);
  motion = (Motion *)((int)launcher + grenade_index * 12);
  last_position = &motion->last_position;
  Vec3_Copy(last_position, &grenade->model_2->offset);
  Vec3_Copy(&next_position, &grenade->model_2->offset);
  flags = (GrenadeLauncher *)((int)launcher + grenade_index);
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
  if ((int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree, &next_position,
                                    &motion->offset_2) >= 0x690000 ||
      flags->unknown_14d != 0) {
    next_position.y -= 0x30000;
  }
  model = grenade->model_2;
  model_object = model;
  VCALL(model_object, MODEL_SET_POSITION)(model_object, &next_position);
  model_2 = grenade->model_2;
  collision = GetApp()->game->level->collision;
  owner = launcher->owner;
  cross.x = 0;
  hit = CollisionMap_TraceShot((CollisionMap *)collision->tree, last_position, &model_2->offset, owner, cross.x);
  if (hit->kind == 1) {
    abs_normal.z = AbsInt(hit->normal.y);
    if (abs_normal.z > AbsInt(hit->normal.x)) {
      abs_normal.z = AbsInt(hit->normal.y);
      if (abs_normal.z > AbsInt(hit->normal.z)) {
        app = GetApp();
        VCALL(app->game->sound, SOUND_PLAY)(app->game->sound, 9);
        flags->is_grenade_active = 0;
        hit->point.y += 0x40000;
        effects = GetApp()->game->level->effects;
        cross.x = 0;
        Effects_Add(effects, 16, &hit->point, 6, (OwnerObject *)cross.x);
        GrenadeLauncher_DamageNearby(launcher, grenade_index);
      } else {
        goto bounce_off;
      }
    } else {
    bounce_off:;
      flags->unknown_14d = 1;
      model_3 = grenade->model_2;
      model_object_3 = model_3;
      VCALL(model_object_3, MODEL_SET_POSITION)(model_object_3, last_position);
      velocity = &motion->velocity;
      normal_x = hit->normal.x;
      if ((int)Vec3_Dot(velocity, &hit->normal) > 0) {
        flipped_normal.x = -normal_x;
        flipped_normal.y = -hit->normal.y;
        flipped_normal.z = -hit->normal.z;
        Vec3_Cross(&cross, velocity, &flipped_normal);
        Vec3_Copy(&abs_normal, &cross);
        Vec3_Cross(&cross, &abs_normal, velocity);
        Vec3_Copy(&bounce, &cross);
        if ((int)Vec3_Dot(velocity, &bounce) > 0) {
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
        Vec3_Cross(&cross, velocity, &flipped_normal);
        Vec3_Copy(&abs_normal, &cross);
        Vec3_Cross(&cross, &abs_normal, velocity);
        Vec3_Copy(&bounce, &cross);
        if ((int)Vec3_Dot(velocity, &bounce) > 0) {
          goto reverse_bounce;
        }
        goto keep_bounce;
      }
      motion->velocity.z = bounce_z;
      Vec3_Copy(&next_position, &grenade->model_2->offset);
      next_position.x += (3072 * (motion->velocity.x >> 6) >> 10) * 64;
      next_position.y += (3072 * (motion->velocity.y >> 6) >> 10) * 64;
      next_position.z += (3072 * (motion->velocity.z >> 6) >> 10) * 64;
      next_position.y -= 0x30000;
    }
    model_4 = grenade->model_2;
    model_object_4 = model_4;
    VCALL(model_object_4, MODEL_SET_POSITION)(model_object_4, last_position);
  } else if (hit->kind == 2) {
    flags->is_grenade_active = 0;
    effects_2 = GetApp()->game->level->effects;
    cross.x = 0;
    Effects_Add(effects_2, 16, &hit->point, 6, (OwnerObject *)cross.x);
    GrenadeLauncher_DamageNearby(launcher, grenade_index);
  }
  grenade->model_2->unknown_b0 = 0x280000;
  spin_x = (int *)((int)grenade->model_2 + 172);
  *spin_x += 0xa0000;
  spin_z = (int *)((int)grenade->model_2 + 180);
  *spin_z += 0x140000;
  model_5 = grenade->model_2;
  model_object_5 = model_5;
  VCALL(model_object_5, MODEL_UPDATE)(model_object_5, 0, 1);
}

RenderContext *GrenadeLauncher_RenderGrenades(GrenadeLauncher *launcher) {
  Model *model_1;
  App *app;
  Model *model_2;
  App *app2;
  Model *model_3;
  App *app3;
  Model *model_4;
  App *app4;

  if (launcher->is_grenade_active != 0) {
    model_1 = launcher->grenade_models;
    model_1->scale_x = 32768;
    model_1->scale_y = 32768;
    model_1->scale_z = 32768;
    app = GetApp();
    VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, launcher->grenade_models, 1);
  }
  if (launcher->unknown_149 != 0) {
    model_2 = launcher->grenade_models;
    model_2->scale_x = 32768;
    model_2->scale_y = 32768;
    model_2->scale_z = 32768;
    app2 = GetApp();
    VCALL(app2->game->renderer, RENDERER_DRAW_MODEL)(app2->game->renderer, launcher->grenade_model_2, 1);
  }
  if (launcher->unknown_14a != 0) {
    model_3 = launcher->grenade_models;
    model_3->scale_x = 32768;
    model_3->scale_y = 32768;
    model_3->scale_z = 32768;
    app3 = GetApp();
    VCALL(app3->game->renderer, RENDERER_DRAW_MODEL)(app3->game->renderer, launcher->grenade_model_3, 1);
  }
  if (launcher->unknown_14b != 0) {
    model_4 = launcher->grenade_models;
    model_4->scale_x = 32768;
    model_4->scale_y = 32768;
    model_4->scale_z = 32768;
    app4 = GetApp();
    return (RenderContext *)VCALL(app4->game->renderer, RENDERER_DRAW_MODEL)(app4->game->renderer,
                                                                             launcher->grenade_model_4, 1);
  }
  return (RenderContext *)launcher->unknown_14b;
}

void GrenadeLauncher_StartFlash(GrenadeLauncher *launcher, int kind) {
  *launcher->flash_frame = 0;
  launcher->flash_kind = (signed char)kind;
}

int GrenadeLauncher_Update(GrenadeLauncher *launcher) {
  if (launcher->is_grenade_active != 0) {
    GrenadeLauncher_MoveGrenade(launcher, 0);
  }
  if (launcher->unknown_149 != 0) {
    GrenadeLauncher_MoveGrenade(launcher, 1);
  }
  if (launcher->unknown_14a != 0) {
    GrenadeLauncher_MoveGrenade(launcher, 2);
  }
  if (launcher->unknown_14b != 0) {
    GrenadeLauncher_MoveGrenade(launcher, 3);
  }
  VCALL(launcher->model, MODEL_UPDATE)(launcher->model, 0, 1);
  return Gun_ShowReloadTip((int)launcher);
}

int GrenadeLauncher_Destroy(GrenadeLauncher *launcher, int should_free) {
  unsigned int index;
  Slot2 *slot;
  Model2 *model;
  int result;
  Model2 *model_object;

  launcher->launcher_methods = (LauncherMethods *)GrenadeLauncher_methods;
  index = 0;
  do {
    slot = (Slot2 *)((int)launcher + index * 4);
    model = slot->model_2;
    if (model != NULL) {
      model_object = model;
      VCALL(model_object, MODEL_DESTROY)(model_object, 1);
      slot->model_2 = NULL;
    }
    index = (index + 1) & 255;
  } while (index < 4);
  Array_Destruct((int)launcher + 300, (int)launcher + 252, -12, (int)PointSlot_Destroy);
  Array_Destruct((int)launcher + 252, (int)launcher + 204, -12, (int)PointSlot_Destroy);
  Array_Destruct((int)launcher + 204, (int)&launcher->grenade_model_2, -12, (int)PointSlot_Destroy);
  launcher->launcher_methods = (LauncherMethods *)Weapon3_methods;
  result = Weapon_Destroy((Weapon *)launcher, 0);
  if (should_free != 0) {
    return operator_delete((int)launcher);
  }
  return result;
}

Shotgun *Shotgun_Create(Shotgun *shotgun) {
  if (shotgun == NULL) {
    shotgun = (Shotgun *)operator_new(164);
    if (shotgun == NULL) {
      shotgun = NULL;
      return shotgun;
    }
  }
  shotgun->model = NULL;
  shotgun->unknown_5b = 0;
  shotgun->unknown_5c = 0;
  shotgun->unknown_94 = 0;
  shotgun->methods = (int)Shotgun_methods;
  Weapon_SetName((Wrench *)shotgun, "ShotGun");
  return shotgun;
}

void Shotgun_DrawHud(Shotgun *shotgun, int unused, int green) {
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

  if (shotgun->owner->aim_lock != NULL) {
    aimed_entity = (AimedEntity *)shotgun->owner->aim_target;
    if (aimed_entity != NULL) {
      aimed_type = aimed_entity->aimed_type;
      crosshair = (Quad *)shotgun->owner->hud_images->textured_quad;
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
  SpriteSheet_SelectRect((SpriteSheet *)shotgun->owner->hud_images, (Quad *)shotgun->owner->hud_images->textured_quad,
                         228, 127, 248, 147);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize((Quad *)shotgun->owner->hud_images->textured_quad,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 10 << 16,
                 (screen_height >> 1) - 10 << 16, 0x140000, 0x140000);
  if (GetApp()->game->level->state != 9) {
    player = shotgun->owner;
    images = (SpriteSheet *)player->hud_images;
    Sprite_Render(images->sprite, 0);
  }
  Quad_SetColour((Quad *)shotgun->owner->hud_images->textured_quad, 0x10000, 0x10000, 0x10000, 0x10000);
  if (*shotgun->flash_frame >= *shotgun->flash_frame_count) {
    return;
  }
  switch ((unsigned int)shotgun->unknown_94) {
  case 2:
    SpriteSheet_SelectRect((SpriteSheet *)shotgun->owner->hud_images, (Quad *)shotgun->owner->hud_images->textured_quad,
                           1, 114, 40, 153);
    sprite = (Quad *)shotgun->owner->hud_images->textured_quad;
    x = (CameraNode *)0xaf0000;
    y = 0x410000;
    Sprite_SetSize(sprite, (int)x, y, 0x4b0000, 0x4b0000);
    break;
  case 0:
    SpriteSheet_SelectRect((SpriteSheet *)shotgun->owner->hud_images, (Quad *)shotgun->owner->hud_images->textured_quad,
                           1, 114, 40, 153);
    sprite = (Quad *)shotgun->owner->hud_images->textured_quad;
    x = (CameraNode *)0x710000;
    y = 0x460000;
    Sprite_SetSize(sprite, (int)x, y, 0x4b0000, 0x4b0000);
    break;
  case 1:
    SpriteSheet_SelectRect((SpriteSheet *)shotgun->owner->hud_images, (Quad *)shotgun->owner->hud_images->textured_quad,
                           177, 157, 255, 255);
    switch (*shotgun->flash_frame) {
    default:
      break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      sprite = (Quad *)shotgun->owner->hud_images->textured_quad;
      x = (CameraNode *)0x820000;
      y = 0x5f0000;
      Sprite_SetSize(sprite, (int)x, y, 0x4b0000, 0x4b0000);
      break;
    }
    break;
  }
  Sprite_Render((Quad *)shotgun->owner->hud_images->textured_quad, 0);
  *shotgun->flash_frame = (signed char)(*shotgun->flash_frame + 1);
}

// Fires the shotgun: buck, electric or exploding shells, each with its own damage.
int Shotgun_Fire(ShotgunObject *shotgun) {
  Vec3 eye;
  int owner_position[3];
  Vec3 aim_end;
  Vec3 heading;
  Vec3 aim_direction;
  TempZ2 *temp_z;
  int temp[2];
  Vec3 away;
  Vec3 target_position;
  App *app;
  char *eye_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *eye_y;
  Vec3 *camera_direction;
  App *(*get_app)();
  TraceHit *hit;
  int *hit_x;
  int *hit_z;
  Effects *effects;
  Vec3 *hit_position;
  App *(*get_app2)();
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
  Effects *smoke_effects;
  Effects *last_effects;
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
  Clip *clip;
  short damage;
  short damage2;
  short damage3;
  short damage4;
  short damage5;
  ShotgunObject *shotgun_object;
  ShotgunObject *shotgun_object2;
  ShotgunObject *shotgun_object3;
  ShotgunObject *shotgun_object4;

  *shotgun->unknown_1c = 2;
  app = GetApp();
  eye_x = (char *)app->game->level->camera->position.x;
  camera_offset = &app->game->level->camera->eye_offset;
  offset_x = camera_offset->x;
  offset_y = camera_offset->y;
  eye_y = (char *)app->game->level->camera->position.y;
  eye.z = app->game->level->camera->position.z + camera_offset->z;
  eye.x = (int)&eye_x[offset_x];
  eye.y = (int)&eye_y[offset_y];
  VCALL(shotgun->owner, 28)(owner_position, shotgun->owner);
  aim_end.x = eye.x;
  aim_end.y = eye.y;
  aim_end.z = eye.z;
  Entity_GetFacing((Vec3 *)temp, (Entity *)shotgun->owner);
  Vec3_Copy(&heading, (Vec3 *)temp);
  camera_direction = &GetApp()->game->level->camera->forward;
  *temp = camera_direction->x;
  temp[1] = camera_direction->y;
  temp_z = (TempZ2 *)camera_direction->z;
  Vec3_Copy(&aim_direction, (Vec3 *)temp);
  aim_end.x += aim_direction.x * 256;
  aim_end.y += aim_direction.y * 256;
  aim_end.z += aim_direction.z * 256;
  get_app = GET_HELPER()->GetAppInstance;
  if (shotgun->owner->unknown_3f0 == NULL || shotgun->owner->unknown_3d8 == 0) {
    shotgun->hit = CollisionMap_TraceShot((CollisionMap *)get_app()->game->level->collision->tree, &eye, &aim_end,
                                          (Entity *)shotgun->owner, 0);
  } else {
    hit = (TraceHit *)get_app()->game->level->collision->tree->unknown_18;
    shotgun->hit = hit;
    hit->kind = 2;
    shotgun->hit->entity = shotgun->owner->unknown_3f0;
  }
  switch ((unsigned int)shotgun->ammo_type) {
  case 2:
    shotgun_object = shotgun;
    VCALL(shotgun_object, WEAPON_START_FIRING)(shotgun_object, 0, &aim_end);
    break;
  case 0:
    shotgun_object3 = shotgun;
    VCALL(shotgun_object3, WEAPON_START_FIRING)(shotgun_object3, 0, &aim_end);
    break;
  case 1:
    shotgun_object2 = shotgun;
    VCALL(shotgun_object2, WEAPON_START_FIRING)(shotgun_object2, 0, &aim_end);
    break;
  }
  if (shotgun->hit->kind == 1) {
    hit_x = (int *)&shotgun->hit->point;
    *hit_x -= ((aim_direction.x >> 6) * 2048 >> 10) * 64;
    hit_z = &shotgun->hit->point.z;
    *hit_z -= ((aim_direction.z >> 6) * 2048 >> 10) * 64;
    if (shotgun->ammo_type == 0) {
      effects = GetApp()->game->level->effects;
      hit_position = &shotgun->hit->point;
      effect_kind = 9;
      effect_count = 2;
    } else {
      get_app2 = GET_HELPER()->GetAppInstance;
      if (shotgun->ammo_type == 2) {
        effects = get_app2()->game->level->effects;
        hit_position = &shotgun->hit->point;
        effect_kind = 15;
        effect_count = 3;
      } else {
        effects = get_app2()->game->level->effects;
        hit_position = &shotgun->hit->point;
        effect_kind = 29;
        effect_count = 15;
      }
    }
    Effects_Add(effects, effect_kind, hit_position, effect_count, NULL);
  } else if (shotgun->hit->kind == 2) {
    target = shotgun->hit->entity;
    target_type = *(signed char *)&target->type;
    switch ((unsigned int)shotgun->ammo_type) {
    case 2:
      if ((unsigned int)(target_type - 2) < 5 && shotgun->hit->entity->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          damage = GetApp()->game->level->values->unknown_62;
          shotgun->damage = damage;
          break;
        case 2:
          damage = GetApp()->game->level->values->unknown_4d;
          shotgun->damage = damage;
          break;
        case 4:
          damage = GetApp()->game->level->values->unknown_77;
          shotgun->damage = damage;
          break;
        case 5:
          damage = GetApp()->game->level->values->unknown_8c;
          shotgun->damage = damage;
          break;
        }
      } else {
        big_type = target_type - 10;
        if (big_type < 7 && shotgun->hit->entity->is_active_2 != 0) {
          switch (big_type) {
          default:
            break;
          case 0:
            damage2 = GetApp()->game->level->values->unknown_a1;
          store_damage_third:;
            shotgun->damage = damage2;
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
            splicer_kind = shotgun->hit->entity->splicer_kind;
            helpers = GET_HELPER();
            if (splicer_kind == 4) {
              app2 = helpers->GetAppInstance();
              damage2 = app2->game->level->values->unknown_b6;
            } else {
              damage2 = helpers->GetAppInstance()->game->level->values->unknown_38;
            }
            goto store_damage_third;
          case 2:
          case 3:
            break;
          }
          VCALL(shotgun->hit->entity, ENTITY_GET_POSITION)(&target_position, shotgun->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, (Entity *)shotgun->owner);
          Vec3_Copy(&away, &target_position);
          away.x = -away.x;
          away_x = away.x;
          away.z = -away.z;
          away_z = away.z;
          *temp += (away_x * 16 >> 10) * 64;
          temp_z = &temp_z[away_z * 16 >> 10];
          Effects_Add(GetApp()->game->level->effects, 10, (Vec3 *)temp, 3, (OwnerObject *)shotgun->hit->entity);
        }
      }
      if ((GetApp()->game->level->frame & 1) == 0) {
        smoke_effects = GetApp()->game->level->effects;
        target_position.x = 0;
        target_position.y = 0;
        target_position.z = 0;
        Effects_Add(smoke_effects, 19, &target_position, 84, (OwnerObject *)shotgun->hit->entity);
      }
      effect_target = NULL;
      last_effects = GetApp()->game->level->effects;
      last_effect_kind = 15;
      effect_position = (Vec3 *)temp;
      last_effect_count = 3;
      Effects_Add(last_effects, last_effect_kind, effect_position, last_effect_count, (OwnerObject *)effect_target);
      break;
    case 0:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          shotgun->damage = GetApp()->game->level->values->unknown_60;
          shotgun->hit->point.y = eye.y;
          app5 = GetApp();
        spawn_sparks:;
          last_effects = app5->game->level->effects;
          effect_position = &shotgun->hit->point;
          last_effect_kind = 9;
          last_effect_count = 2;
          effect_target = NULL;
          Effects_Add(last_effects, last_effect_kind, effect_position, last_effect_count, (OwnerObject *)effect_target);
          break;
        case 2:
          damage4 = GetApp()->game->level->values->unknown_4b;
          shotgun->damage = damage4;
          break;
        case 4:
          shotgun->damage = GetApp()->game->level->values->unknown_75;
          shotgun->hit->point.y = eye.y;
          app5 = GetApp();
          goto spawn_sparks;
        case 5:
          shotgun->damage = GetApp()->game->level->values->unknown_8a;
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
            shotgun->damage = damage5;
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
            splicer_kind3 = target->splicer_kind;
            helpers3 = GET_HELPER();
            if (splicer_kind3 == 4) {
              app6 = helpers3->GetAppInstance();
              damage5 = app6->game->level->values->unknown_b4;
            } else {
              damage5 = helpers3->GetAppInstance()->game->level->values->unknown_36;
            }
            goto store_damage_first;
          case 2:
          case 3:
            break;
          }
          VCALL(shotgun->hit->entity, ENTITY_GET_POSITION)(&target_position, shotgun->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, (Entity *)shotgun->owner);
          Vec3_Copy(&away, &target_position);
          away.x = -away.x;
          away_x3 = away.x;
          away.z = -away.z;
          away_z3 = away.z;
          *temp += (away_x3 * 16 >> 10) * 64;
          temp_z = &temp_z[away_z3 * 16 >> 10];
          app4 = GetApp();
        spawn_blood:;
          last_effects = app4->game->level->effects;
          effect_target = shotgun->hit->entity;
          last_effect_kind = 10;
          effect_position = (Vec3 *)temp;
          last_effect_count = 3;
          Effects_Add(last_effects, last_effect_kind, effect_position, last_effect_count, (OwnerObject *)effect_target);
        }
      }
      break;
    case 1:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          damage4 = GetApp()->game->level->values->unknown_61;
          shotgun->damage = damage4;
          break;
        case 2:
          damage4 = GetApp()->game->level->values->unknown_4c;
          shotgun->damage = damage4;
          break;
        case 4:
          damage4 = GetApp()->game->level->values->unknown_76;
          shotgun->damage = damage4;
          break;
        case 5:
          damage4 = GetApp()->game->level->values->unknown_8b;
          shotgun->damage = damage4;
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
            shotgun->damage = damage3;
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
            splicer_kind2 = target->splicer_kind;
            helpers2 = GET_HELPER();
            if (splicer_kind2 == 4) {
              app3 = helpers2->GetAppInstance();
              damage3 = app3->game->level->values->unknown_b5;
            } else {
              damage3 = helpers2->GetAppInstance()->game->level->values->unknown_37;
            }
            goto store_damage_second;
          case 2:
          case 3:
            break;
          }
          VCALL(shotgun->hit->entity, ENTITY_GET_POSITION)(&target_position, shotgun->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, (Entity *)shotgun->owner);
          Vec3_Copy(&away, &target_position);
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
    temp_z = (TempZ2 *)(shotgun->base_damage + *(unsigned short *)&shotgun->damage);
    messages = GetApp()->game->dispatcher;
    target_position.x = (int)&temp_z;
    SendEntityEvent(messages, (Entity *)shotgun->owner, shotgun->hit->entity, 0, 17, (char *)target_position.x);
    if (shotgun->ammo_type == 1 && (GetApp()->game->level->frame & 1) == 0) {
      messages2 = GetApp()->game->dispatcher;
      target_position.x = 0;
      SendEntityEvent(messages2, (Entity *)shotgun->owner, shotgun->hit->entity, 0, 18, (char *)target_position.x);
    }
  }
  rounds = (short *)((int)shotgun + shotgun->ammo_type * 16 + 104);
  *rounds = *(unsigned short *)&*rounds - 1;
  clip = (Clip *)((int)shotgun + shotgun->ammo_type * 16);
  if (clip->rounds_slot <= 0) {
    if (clip->unknown_66 <= 0) {
      shotgun_object4 = shotgun;
      VCALL(shotgun_object4, WEAPON_PLAY_SOUND)(shotgun_object4);
      if (*(short *)((int)shotgun + shotgun->ammo_type * 16 + 104) > 0) {
        return 0;
      }
    }
    if (*(int *)((int)shotgun + shotgun->ammo_type * 16 + 112) == 0) {
      return 1;
    }
  }
  return 0;
}

void Shotgun_Initialise(Shotgun *shotgun) {
  Vec3 axis;
  AnimatedModel *new_model;
  AnimatedModel *model;
  AnimatedModel *model2;
  AnimatedModel *model3;
  Shotgun *shotgun_object;
  Shotgun *shotgun_object2;
  Shotgun *shotgun_object3;

  if (shotgun->model == NULL) {
    new_model = AnimatedModel_Create(NULL, GetApp()->game->engine);
    shotgun->model = new_model;
    Model_Load((ModelView *)new_model, "shotgun_puppet.m3d");
  }
  model = shotgun->model;
  axis.x = 0x10000;
  axis.y = 0;
  axis.z = 0;
  Vec3_Copy(&model->right, &axis);
  model2 = shotgun->model;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  Vec3_Copy(&model2->forward, &axis);
  model3 = shotgun->model;
  axis.x = 0;
  axis.y = 0x10000;
  axis.z = 0;
  Vec3_Copy(&model3->up, &axis);
  VCALL(shotgun->model, MODEL_SET_ROTATION)(shotgun->model, 0, 0, 0);
  shotgun->unknown_14 = 1;
  if (shotgun->flash_frame_count == NULL) {
    shotgun->flash_frame_count = (unsigned char *)operator_new_array(1);
  }
  if (shotgun->flash_frame == NULL) {
    shotgun->flash_frame = (unsigned char *)operator_new_array(shotgun->unknown_14);
  }
  shotgun->owner = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  *shotgun->flash_frame_count = 1;
  *shotgun->flash_frame = 1;
  shotgun->damage = GetApp()->game->level->values->unknown_fa;
  shotgun_object = shotgun;
  VCALL(shotgun_object, WEAPON_LOAD_AMMO)(shotgun_object, 0);
  shotgun_object2 = shotgun;
  VCALL(shotgun_object2, WEAPON_LOAD_AMMO)(shotgun_object2, 1);
  shotgun_object3 = shotgun;
  VCALL(shotgun_object3, WEAPON_LOAD_AMMO)(shotgun_object3, 2);
  shotgun->unknown_8 = 0;
  Shotgun_LoadAnimations(shotgun, axis.x, axis.y, axis.z);
}

void Shotgun_LoadAnimations(Shotgun *shotgun, int unused, int unused2, int unused3) {
  char reload_file[60];
  char shoot_file[60];
  char files[60];
  Name *name;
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
      copy = String_TextLength((String *)&name, file_name);
      if (String_Allocate((String *)&name, (int)copy) != NULL) {
        name->length = (Buffer *)copy;
        String_CopyChars((String *)&name, file_name);
      }
      if (!1) {
        operator_delete_array((int)file_name);
      }
      AnimatedModel_AddAnimationName(shotgun->model, (String *)&name);
      buffer = name;
      FREE(buffer);
    }
    index = (index + 1) & 255;
  } while (index < 3);
  AnimatedModel_PlayAnimationSlot(shotgun->model, 0, 1);
}

void Shotgun_StartMuzzleFlash(Shotgun *shotgun, int variant) {
  *shotgun->flash_frame = 0;
  shotgun->flash_variant = (signed char)variant;
}

int Shotgun_Update(Shotgun *shotgun) {
  shotgun->model->animation_speed = 1;
  if (AnimatedModel_IsAnimationFinished(shotgun->model, 1, 0) != 0) {
    AnimatedModel_PlayAnimationSlot(shotgun->model, 0, 1);
  }
  VCALL(shotgun->model, MODEL_UPDATE)(shotgun->model, 0, 0);
  AnimatedModel_GetCurrentFrame(shotgun->model, 1, 0);
  return Gun_ShowReloadTip((int)shotgun);
}

int Shotgun_Destroy(Weapon3 *weapon, int should_free) {
  int result;

  weapon->launcher_methods = (LauncherMethods *)Weapon3_methods;
  result = Weapon_Destroy((Weapon *)weapon, 0);
  if (should_free != 0) {
    return operator_delete((int)weapon);
  }
  return result;
}

Wrench *Wrench_Create(Wrench *wrench) {
  if (wrench == NULL) {
    wrench = (Wrench *)operator_new(100);
    if (wrench == NULL) {
      return wrench;
    }
  }
  wrench->model = NULL;
  wrench->unknown_5b = 0;
  wrench->unknown_5c = 0;
  wrench->methods = (int)Wrench_methods;
  return wrench;
}

void Wrench_ApplyTonic(Wrench *wrench, int tonic) {
  BrewHelpers *helpers;

  helpers = GET_HELPER();
  switch (tonic) {
  case 11:
    wrench->special_damage_bonus = helpers->GetAppInstance()->game->level->values->unknown_d3;
    break;
  case 3:
    wrench->damage_bonus = helpers->GetAppInstance()->game->level->values->unknown_d2;
    break;
  }
}

void Wrench_ClearAmmo(Wrench *wrench) { *wrench->unknown_18 = 0; }

int Wrench_Initialise(Wrench *wrench) {
  Model4 *model;

  Weapon_SetName(wrench, "Wrench");
  if (wrench->model == NULL) {
    model = (Model4 *)Model_Create(NULL, GetApp()->game->engine);
    wrench->model = model;
    Model_Load((ModelView *)model, "wrench.m3d");
  }
  wrench->unknown_14 = 1;
  if (wrench->unknown_1c == NULL) {
    wrench->unknown_1c = (unsigned char *)operator_new_array(1);
  }
  if (wrench->unknown_18 == NULL) {
    wrench->unknown_18 = (unsigned char *)operator_new_array(wrench->unknown_14);
  }
  *wrench->unknown_1c = 2;
  *wrench->unknown_18 = 2;
  wrench->owner = (Owner4 *)Game_FindEntityByName(GetApp()->game, "player");
  wrench->damage_bonus = 0;
  wrench->special_damage_bonus = 0;
  wrench->damage = 0;
  wrench->special_damage = 0;
  return 0;
}

void Wrench_RemoveTonic(Wrench *wrench, int tonic) {
  if (tonic == 3) {
    wrench->damage_bonus = 0;
    return;
  }
  if (tonic == 11) {
    wrench->special_damage_bonus = 0;
  }
}

void Wrench_RenderCrosshair(Wrench *wrench, int unused, int green) {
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

  if (wrench->owner->unknown_3d8 != 0) {
    target = wrench->owner->unknown_3f0;
    if (target != NULL) {
      target_type = *(signed char *)&target->type;
      crosshair = wrench->owner->sprite_sheet->sprite;
      if (target_type <= 22) {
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
  sprite = wrench->owner->sprite_sheet->sprite;
  Sprite_SetSize(sprite, 0, 0, 0x50000, 0x60000);
  Sprite_SetTextureRect(sprite, 0xec0000, 0x780000, 0xf10000, 0x7e0000);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize(wrench->owner->sprite_sheet->sprite,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 7 << 16,
                 (screen_height >> 1) - 6 << 16, 0x80000, 0x80000);
  if (GetApp()->game->level->state != 9) {
    owner = wrench->owner;
    owner_hud = owner->sprite_sheet;
    Sprite_Render(owner_hud->sprite, 0);
  }
  Quad_SetColour(wrench->owner->sprite_sheet->sprite, 0x10000, 0x10000, 0x10000, 0x10000);
}

// Lands a wrench swing: finds what it hit, hurts it and plays sparks and sounds.
Model4 *Wrench_Update(Wrench *wrench) {
  Vec3 eye_position;
  TotalDamage *total_damage;
  int spark_position[2];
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
  TraceHit *locked_hit;
  CameraDirection *camera_direction;
  TraceHit *hit;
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
  ModelMethods *model_methods;
  int draw_offset;
  short hit_damage;
  short other_damage;

  if (wrench->hit_pending == 1) {
    app = GetApp();
    camera_x = (char *)app->game->level->camera->position.x;
    camera_offset = &app->game->level->camera->eye_offset;
    offset_x = camera_offset->x;
    offset_y = camera_offset->y;
    camera_y = (char *)app->game->level->camera->position.y;
    eye_position.z = app->game->level->camera->position.z + camera_offset->z;
    eye_position.x = (int)&camera_x[offset_x];
    eye_position.y = (int)&camera_y[offset_y];
    if (wrench->owner->unknown_3f0 != NULL) {
      has_target = wrench->owner->unknown_3d8;
      if (has_target != 0) {
        target_distance = (int)CollisionMap_GetDistance((CollisionMap *)GetApp()->game->level->collision->tree,
                                                        wrench->owner->unknown_3f0->position, wrench->owner->offset);
        if (wrench->owner->unknown_3f0 != NULL) {
          still_has_target = wrench->owner->unknown_3d8;
          if (still_has_target != 0 && target_distance <= 0x130000) {
            locked_hit = (TraceHit *)GetApp()->game->level->collision->tree->unknown_18;
            wrench->hit = locked_hit;
            locked_hit->kind = 2;
            wrench->hit->entity = wrench->owner->unknown_3f0;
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
      Matrix_GetTranslation((Vec3 *)spark_position, &wrench->model->matrix, 0);
      Entity_GetFacing(&feet_position, (Entity *)wrench->owner);
      VCALL(wrench->owner, 28)(work, wrench->owner);
      Vec3_Copy(&chest_position, (Vec3 *)work);
      chest_position.y += wrench->owner->unknown_90 >> 1;
      chest_position.y = wrench->owner->unknown_90 / 3 + chest_position.y;
      Vec3_Copy(&reach_position, &chest_position);
      camera_direction = (CameraDirection *)&GetApp()->game->level->camera->forward;
      *work = (int)camera_direction->work;
      work[1] = (int)camera_direction->unknown_4;
      work[2] = camera_direction->unknown_8;
      Vec3_Copy(&direction, (Vec3 *)work);
      reach_position.x += direction.x * 24;
      reach_position.y += direction.y * 24;
      reach_position.z += direction.z * 24;
      wrench->hit = CollisionMap_TraceShot((CollisionMap *)GetApp()->game->level->collision->tree, &eye_position,
                                           &reach_position, (Entity *)wrench->owner, 0);
    }
    hit = wrench->hit;
    if (hit->kind == 1 || hit->kind == 3) {
      app7 = GetApp();
      VCALL(app7->game->sound, SOUND_PLAY)(app7->game->sound, 49);
      wrench->hit->point.y = eye_position.y;
      Effects_Add(GetApp()->game->level->effects, 9, &wrench->hit->point, 2, NULL);
    } else if (hit->kind == 2) {
      target = hit->entity;
      target_type = *(signed char *)&target->type;
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          wrench->damage = GetApp()->game->level->values->unknown_59;
          wrench->special_damage = GetApp()->game->level->values->unknown_59;
          wrench->hit->point.y = eye_position.y;
          app2 = GetApp();
          Effects_Add(app2->game->level->effects, 9, &wrench->hit->point, 2, NULL);
          break;
        case 2:
          wrench->damage = GetApp()->game->level->values->unknown_44;
          hit_damage = GetApp()->game->level->values->unknown_44;
          wrench->special_damage = hit_damage;
          break;
        case 4:
          wrench->damage = GetApp()->game->level->values->unknown_6e;
          wrench->special_damage = GetApp()->game->level->values->unknown_6e;
          wrench->hit->point.y = eye_position.y;
          app2 = GetApp();
          Effects_Add(app2->game->level->effects, 9, &wrench->hit->point, 2, NULL);
          break;
        case 5:
          wrench->damage = GetApp()->game->level->values->unknown_83;
          hit_damage = GetApp()->game->level->values->unknown_83;
          wrench->special_damage = hit_damage;
          break;
        }
        app3 = GetApp();
        VCALL(app3->game->sound, SOUND_PLAY)(app3->game->sound, 49);
      } else {
        type_offset = target_type - 10;
        if (type_offset < 7 && target->is_active_2 != 0) {
          switch (type_offset) {
          default:
            break;
          case 0:
            wrench->damage = GetApp()->game->level->values->unknown_98;
            other_damage = GetApp()->game->level->values->unknown_98;
          set_special_damage:;
            wrench->special_damage = other_damage;
            break;
          case 1:
            wrench->damage = GetApp()->game->level->values->unknown_ad;
            app4 = GetApp();
            other_damage = app4->game->level->values->unknown_ad;
            goto set_special_damage;
          case 4:
            wrench->damage = GetApp()->game->level->values->unknown_5;
            other_damage = GetApp()->game->level->values->unknown_5;
            goto set_special_damage;
          case 6:
            wrench->damage = GetApp()->game->level->values->unknown_1a;
            other_damage = GetApp()->game->level->values->unknown_1a;
            goto set_special_damage;
          case 5:
            splicer_kind = target->splicer_kind;
            helpers = GET_HELPER();
            if (splicer_kind == 4) {
              wrench->damage = helpers->GetAppInstance()->game->level->values->unknown_ad;
              app4 = GetApp();
              other_damage = app4->game->level->values->unknown_ad;
            } else {
              wrench->damage = helpers->GetAppInstance()->game->level->values->unknown_2f;
              other_damage = GetApp()->game->level->values->unknown_2f;
            }
            goto set_special_damage;
          case 2:
          case 3:
            break;
          }
          VCALL(wrench->hit->entity, ENTITY_GET_POSITION)(&reach_position, wrench->hit->entity);
          Vec3_Copy((Vec3 *)spark_position, &reach_position);
          spark_position[1] += 0x90000;
          Entity_GetFacing(&reach_position, (Entity *)wrench->owner);
          Vec3_Copy(&feet_position, &reach_position);
          spark_x = *spark_position;
          feet_position.x = -feet_position.x;
          feet_position.z = -feet_position.z;
          spark_z = feet_position.z;
          *spark_position = spark_x + (3072 * (feet_position.x >> 6) >> 10) * 64;
          total_damage = &total_damage[3072 * (spark_z >> 6) >> 10];
          Effects_Add(GetApp()->game->level->effects, 8, (Vec3 *)spark_position, 3, (OwnerObject *)wrench->hit->entity);
          app5 = GetApp();
          VCALL(app5->game->sound, SOUND_PLAY)(app5->game->sound, 48);
        } else if (target_type == 30 || target_type == 26) {
          hit->point.y = eye_position.y;
          Effects_Add(GetApp()->game->level->effects, 9, &wrench->hit->point, 2, NULL);
          app6 = GetApp();
          VCALL(app6->game->sound, SOUND_PLAY)(app6->game->sound, 49);
        }
      }
      if (wrench->hit->entity->is_stunned == 0) {
        base_damage = (TotalDamage *)*(unsigned short *)&wrench->damage_bonus;
        bonus_damage = *(unsigned short *)&wrench->damage;
      } else {
        base_damage = (TotalDamage *)*(unsigned short *)&wrench->special_damage_bonus;
        bonus_damage = *(unsigned short *)&wrench->special_damage;
      }
      total_damage = (TotalDamage *)((int)base_damage + bonus_damage);
      game_events = GetApp()->game->dispatcher;
      *work = (int)&total_damage;
      SendEntityEvent(game_events, (Entity *)wrench->owner, wrench->hit->entity, 0, 17, (char *)*work);
    }
    wrench->hit_pending = 0;
  }
  if (wrench->model != NULL) {
    model_methods = wrench->model->model_methods;
    draw_offset = model_methods->draw_offset;
    return (Model4 *)((Function)(draw_offset + (int)model_methods))(wrench->model, 0, 1);
  }
  return wrench->model;
}

int Wrench_Destroy(Wrench *wrench, int free_memory) {
  int result;

  wrench->methods = (int)Wrench_methods;
  result = Weapon_Destroy((Weapon *)wrench, 0);
  if (free_memory != 0) {
    return operator_delete((int)wrench);
  }
  return result;
}

MachineGun *MachineGun_Create(MachineGun *machine_gun) {
  if (machine_gun == NULL) {
    machine_gun = (MachineGun *)operator_new(164);
    if (machine_gun == NULL) {
      machine_gun = NULL;
      return machine_gun;
    }
  }
  machine_gun->model = NULL;
  machine_gun->unknown_5b = 0;
  machine_gun->unknown_5c = 0;
  machine_gun->unknown_94 = 0;
  machine_gun->methods = (int)MachineGun_methods;
  Weapon_SetName((Wrench *)machine_gun, "MachineGun");
  return machine_gun;
}

void MachineGun_DrawHud(MachineGun *machine_gun, int unused, int green) {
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

  if (machine_gun->owner->aim_lock != NULL) {
    aimed_entity = (AimedEntity *)machine_gun->owner->aim_target;
    if (aimed_entity != NULL) {
      aimed_type = aimed_entity->aimed_type;
      crosshair = (Quad *)machine_gun->owner->hud_images->textured_quad;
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
  SpriteSheet_SelectRect((SpriteSheet *)machine_gun->owner->hud_images,
                         (Quad *)machine_gun->owner->hud_images->textured_quad, 221, 84, 255, 119);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize((Quad *)machine_gun->owner->hud_images->textured_quad,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 15 << 16,
                 (screen_height >> 1) - 16 << 16, 0x1e0000, 0x1e0000);
  if (GetApp()->game->level->state != 9) {
    player = machine_gun->owner;
    images = (SpriteSheet *)player->hud_images;
    Sprite_Render(images->sprite, 0);
  }
  Quad_SetColour((Quad *)machine_gun->owner->hud_images->textured_quad, 0x10000, 0x10000, 0x10000, 0x10000);
  if (*machine_gun->flash_frame < *machine_gun->flash_frame_count && GetApp()->game->level->frame != 0) {
    SpriteSheet_SelectRect((SpriteSheet *)machine_gun->owner->hud_images,
                           (Quad *)machine_gun->owner->hud_images->textured_quad, 57, 176, 100, 218);
    frame_low = *(signed char *)&GetApp()->game->level->frame;
    frame_byte = *(signed char *)&GetApp()->game->level->frame;
    AnimatedSprite_SetPosition((Sprite *)machine_gun->owner->hud_images->textured_quad,
                               GetApp()->game->level->frame * 0x10000, (CameraNode *)(frame_byte * 0x10000),
                               (char *)(frame_low * 0x10000));
    Sprite_SetSize((Quad *)machine_gun->owner->hud_images->textured_quad, 0x760000, 0x910000, 0x320000, 0x320000);
    Sprite_Render((Quad *)machine_gun->owner->hud_images->textured_quad, 0);
    *machine_gun->flash_frame = (signed char)(*machine_gun->flash_frame + 2);
  }
}

// Fires a two-round machine gun burst with the loaded ammo.
int MachineGun_Fire(GunObject *machine_gun) {
  Vec3 eye;
  int owner_position[3];
  Vec3 aim_end;
  Vec3 heading;
  Vec3 aim_direction;
  TempZ3 *temp_z;
  int temp[2];
  Vec3 away;
  Vec3 target_position;
  App *app;
  char *eye_x;
  Vec3 *camera_offset;
  int offset_x;
  int offset_y;
  char *eye_y;
  Vec3 *camera_direction;
  App *(*get_app)();
  TraceHit *hit;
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
  Effects *effects;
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
  Clip *clip;
  short *rounds_slot;
  unsigned short rounds;
  Clip *clip_again;
  short damage;
  short damage2;
  short damage3;
  short damage4;
  short new_rounds;
  GunObject *gun_object;
  GunObject *gun_object2;

  *machine_gun->unknown_1c = 2;
  app = GetApp();
  eye_x = (char *)app->game->level->camera->position.x;
  camera_offset = &app->game->level->camera->eye_offset;
  offset_x = camera_offset->x;
  offset_y = camera_offset->y;
  eye_y = (char *)app->game->level->camera->position.y;
  eye.z = app->game->level->camera->position.z + camera_offset->z;
  eye.x = (int)&eye_x[offset_x];
  eye.y = (int)&eye_y[offset_y];
  VCALL(machine_gun->owner, 28)(owner_position, machine_gun->owner);
  aim_end.x = eye.x;
  aim_end.y = eye.y;
  aim_end.z = eye.z;
  Entity_GetFacing((Vec3 *)temp, (Entity *)machine_gun->owner);
  Vec3_Copy(&heading, (Vec3 *)temp);
  camera_direction = &GetApp()->game->level->camera->forward;
  *temp = camera_direction->x;
  temp[1] = camera_direction->y;
  temp_z = (TempZ3 *)camera_direction->z;
  Vec3_Copy(&aim_direction, (Vec3 *)temp);
  aim_end.x += aim_direction.x * 256;
  aim_end.y += aim_direction.y * 256;
  aim_end.z += aim_direction.z * 256;
  Vec3_Copy((Vec3 *)temp, (Vec3 *)((int)GetApp()->game->level->camera + 244));
  gun_object = machine_gun;
  VCALL(gun_object, 12)(gun_object, 2, &aim_end);
  get_app = GET_HELPER()->GetAppInstance;
  if (machine_gun->owner->unknown_3f0 == NULL || machine_gun->owner->unknown_3d8 == 0) {
    machine_gun->hit = CollisionMap_TraceShot((CollisionMap *)get_app()->game->level->collision->tree, &eye, &aim_end,
                                              (Entity *)machine_gun->owner, 0);
  } else {
    hit = (TraceHit *)get_app()->game->level->collision->tree->unknown_18;
    machine_gun->hit = hit;
    hit->kind = 2;
    machine_gun->hit->entity = machine_gun->owner->unknown_3f0;
  }
  if (machine_gun->hit->kind == 1) {
    Effects_Add(GetApp()->game->level->effects, 9, &machine_gun->hit->point, 2, NULL);
  } else if (machine_gun->hit->kind == 2) {
    target = machine_gun->hit->entity;
    target_type = *(signed char *)&target->type;
    switch ((unsigned int)machine_gun->ammo_type) {
    case 2:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          machine_gun->damage = GetApp()->game->level->values->unknown_5f;
          machine_gun->hit->point.y = eye.y;
          app2 = GetApp();
        spawn_sparks:;
          effects = app2->game->level->effects;
          hit_position = &machine_gun->hit->point;
          effect_kind = 9;
          effect_count = 2;
          effect_target = NULL;
          Effects_Add(effects, effect_kind, hit_position, effect_count, (OwnerObject *)effect_target);
          break;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_4a;
          machine_gun->damage = damage3;
          break;
        case 4:
          machine_gun->damage = GetApp()->game->level->values->unknown_74;
          machine_gun->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          machine_gun->damage = GetApp()->game->level->values->unknown_89;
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
            machine_gun->damage = damage;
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
            splicer_kind = target->splicer_kind;
            helpers = GET_HELPER();
            if (splicer_kind == 4) {
              app3 = helpers->GetAppInstance();
              damage = app3->game->level->values->unknown_b3;
            } else {
              damage = helpers->GetAppInstance()->game->level->values->unknown_35;
            }
            goto store_damage;
          case 2:
          case 3:
            break;
          }
          VCALL(machine_gun->hit->entity, ENTITY_GET_POSITION)(&target_position, machine_gun->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, (Entity *)machine_gun->owner);
          Vec3_Copy(&away, &target_position);
          away.x = -away.x;
          away_x = away.x;
          away.z = -away.z;
          away_z = away.z;
          *temp += (away_x * 16 >> 10) * 64;
          temp_z = &temp_z[away_z * 16 >> 10];
          app4 = GetApp();
        spawn_blood:;
          effects = app4->game->level->effects;
          effect_target = machine_gun->hit->entity;
          effect_kind = 10;
          hit_position = (Vec3 *)temp;
          effect_count = 3;
          Effects_Add(effects, effect_kind, hit_position, effect_count, (OwnerObject *)effect_target);
        }
      }
      break;
    case 0:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          machine_gun->damage = GetApp()->game->level->values->unknown_5d;
          machine_gun->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_48;
          machine_gun->damage = damage3;
          break;
        case 4:
          machine_gun->damage = GetApp()->game->level->values->unknown_72;
          machine_gun->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          machine_gun->damage = GetApp()->game->level->values->unknown_87;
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
            machine_gun->damage = damage4;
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
            splicer_kind3 = target->splicer_kind;
            helpers3 = GET_HELPER();
            if (splicer_kind3 == 4) {
              app6 = helpers3->GetAppInstance();
              damage4 = app6->game->level->values->unknown_b1;
            } else {
              damage4 = helpers3->GetAppInstance()->game->level->values->unknown_33;
            }
            goto store_damage_first;
          case 2:
          case 3:
            break;
          }
          VCALL(machine_gun->hit->entity, ENTITY_GET_POSITION)(&target_position, machine_gun->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, (Entity *)machine_gun->owner);
          Vec3_Copy(&away, &target_position);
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
          machine_gun->damage = GetApp()->game->level->values->unknown_5e;
          machine_gun->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_49;
          machine_gun->damage = damage3;
          break;
        case 4:
          machine_gun->damage = GetApp()->game->level->values->unknown_73;
          machine_gun->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          machine_gun->damage = GetApp()->game->level->values->unknown_88;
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
            machine_gun->damage = damage2;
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
            splicer_kind2 = target->splicer_kind;
            helpers2 = GET_HELPER();
            if (splicer_kind2 == 4) {
              app5 = helpers2->GetAppInstance();
              damage2 = app5->game->level->values->unknown_b2;
            } else {
              damage2 = helpers2->GetAppInstance()->game->level->values->unknown_34;
            }
            goto store_damage_second;
          case 2:
          case 3:
            break;
          }
          VCALL(machine_gun->hit->entity, ENTITY_GET_POSITION)(&target_position, machine_gun->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, (Entity *)machine_gun->owner);
          Vec3_Copy(&away, &target_position);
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
    temp_z = (TempZ3 *)((machine_gun->base_damage + *(unsigned short *)&machine_gun->damage) * 2);
    messages = GetApp()->game->dispatcher;
    target_position.x = (int)&temp_z;
    SendEntityEvent(messages, (Entity *)machine_gun->owner, machine_gun->hit->entity, 0, 17, (char *)target_position.x);
  }
  clip = (Clip *)((int)machine_gun + machine_gun->ammo_type * 16);
  rounds_slot = &clip->rounds_slot;
  rounds = *rounds_slot;
  if (*(unsigned short *)&clip->rounds_slot == 1) {
    new_rounds = (short)(rounds - 1);
  } else {
    new_rounds = (short)(rounds - 2);
  }
  *rounds_slot = new_rounds;
  clip_again = (Clip *)((int)machine_gun + machine_gun->ammo_type * 16);
  if (clip_again->rounds_slot <= 0) {
    if (clip_again->unknown_66 <= 0) {
      clip_again->rounds_slot = 0;
      gun_object2 = machine_gun;
      VCALL(gun_object2, 52)(gun_object2);
      if (*(short *)((int)machine_gun + machine_gun->ammo_type * 16 + 104) > 0) {
        return 0;
      }
    }
    if (*(int *)((int)machine_gun + machine_gun->ammo_type * 16 + 112) == 0) {
      return 1;
    }
  }
  return 0;
}

int MachineGun_Initialise(MachineGun *machine_gun) {
  int *model;
  MachineGun *gun_object;
  MachineGun *gun_object2;
  MachineGun *gun_object3;

  if (machine_gun->model == NULL) {
    model = (int *)Model_Create(NULL, GetApp()->game->engine);
    machine_gun->model = model;
    Model_Load((ModelView *)model, "machinegun.m3d");
  }
  machine_gun->unknown_14 = 1;
  if (machine_gun->flash_frame_count == NULL) {
    machine_gun->flash_frame_count = (unsigned char *)operator_new_array(1);
  }
  if (machine_gun->flash_frame == NULL) {
    machine_gun->flash_frame = (unsigned char *)operator_new_array(machine_gun->unknown_14);
  }
  machine_gun->owner = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  *machine_gun->flash_frame_count = 1;
  *machine_gun->flash_frame = 1;
  machine_gun->damage = GetApp()->game->level->values->unknown_f5;
  gun_object = machine_gun;
  VCALL(gun_object, WEAPON_LOAD_AMMO)(gun_object, 0);
  gun_object2 = machine_gun;
  VCALL(gun_object2, WEAPON_LOAD_AMMO)(gun_object2, 1);
  gun_object3 = machine_gun;
  VCALL(gun_object3, WEAPON_LOAD_AMMO)(gun_object3, 2);
  machine_gun->unknown_8 = 0;
  return 0;
}

void MachineGun_StartMuzzleFlash(MachineGun *machine_gun, int variant) {
  *machine_gun->flash_frame = 0;
  machine_gun->flash_variant = (signed char)variant;
}

int MachineGun_Update(MachineGun *machine_gun) {
  VCALL(machine_gun->model, MODEL_UPDATE)(machine_gun->model, 0, 1);
  return Gun_ShowReloadTip((int)machine_gun);
}

int MachineGun_Destroy(Weapon3 *weapon, int should_free) {
  int result;

  weapon->launcher_methods = (LauncherMethods *)Weapon3_methods;
  result = Weapon_Destroy((Weapon *)weapon, 0);
  if (should_free != 0) {
    return operator_delete((int)weapon);
  }
  return result;
}

Pistol *Pistol_Create(Pistol *pistol) {
  if (pistol == NULL) {
    pistol = (Pistol *)operator_new(164);
    if (pistol == NULL) {
      pistol = NULL;
      return pistol;
    }
  }
  pistol->model = NULL;
  pistol->unknown_5b = 0;
  pistol->unknown_5c = 0;
  pistol->unknown_94 = 0;
  pistol->methods = (int)Pistol_methods;
  Weapon_SetName((Wrench *)pistol, "Pistol");
  return pistol;
}

// Draws the crosshair, red or cyan by what is aimed at, and the muzzle flash.
void Pistol_DrawHud(Pistol *pistol, int unused, int green) {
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

  if (pistol->owner->aim_lock != NULL) {
    aimed_entity = (AimedEntity *)pistol->owner->aim_target;
    if (aimed_entity != NULL) {
      aimed_type = aimed_entity->aimed_type;
      crosshair = (Quad *)pistol->owner->hud_images->textured_quad;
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
  SpriteSheet_SelectRect((SpriteSheet *)pistol->owner->hud_images, (Quad *)pistol->owner->hud_images->textured_quad,
                         221, 84, 255, 119);
  app = GetApp();
  screen_height = VCALL(app->engine->renderer, RENDERER_GET_HEIGHT)(app->engine->renderer);
  app2 = GetApp();
  Sprite_SetSize((Quad *)pistol->owner->hud_images->textured_quad,
                 (VCALL(app2->engine->renderer, RENDERER_GET_WIDTH)(app2->engine->renderer) >> 1) - 15 << 16,
                 (screen_height >> 1) - 16 << 16, 0x1e0000, 0x1e0000);
  if (GetApp()->game->level->state != 9) {
    player = pistol->owner;
    images = (SpriteSheet *)player->hud_images;
    Sprite_Render(images->sprite, 0);
  }
  Quad_SetColour((Quad *)pistol->owner->hud_images->textured_quad, 0x10000, 0x10000, 0x10000, 0x10000);
  frame = *(signed char *)&*pistol->flash_frame;
  if (frame >= 10) {
    return;
  }
  if (frame == 0 || frame == 1) {
    SpriteSheet_SelectRect((SpriteSheet *)pistol->owner->hud_images, (Quad *)pistol->owner->hud_images->textured_quad,
                           1, 114, 40, 153);
    sprite = (Quad *)pistol->owner->hud_images->textured_quad;
    x = (CameraNode *)0x780000;
    y = 0x550000;
    size = 0x4b0000;
    Sprite_SetSize(sprite, (int)x, y, size, size);
  } else if (frame == 2 || frame == 3) {
    flash_images = (SpriteSheet *)pistol->owner->hud_images;
    flash_sprite = flash_images->sprite;
    left = 56;
    top = 123;
    right = 79;
    bottom = 147;
  draw_frame:;
    SpriteSheet_SelectRect(flash_images, flash_sprite, left, top, right, bottom);
    sprite = (Quad *)pistol->owner->hud_images->textured_quad;
    y = 0x410000;
  place_frame:;
    x = (CameraNode *)0x820000;
    size = 0x320000;
    Sprite_SetSize(sprite, (int)x, y, size, size);
  } else {
    if (frame == 4 || frame == 5) {
      SpriteSheet_SelectRect((SpriteSheet *)pistol->owner->hud_images, (Quad *)pistol->owner->hud_images->textured_quad,
                             107, 117, 121, 144);
      sprite = (Quad *)pistol->owner->hud_images->textured_quad;
      y = 0x4b0000;
      goto place_frame;
    }
    if (frame == 6 || frame == 7) {
      flash_images = (SpriteSheet *)pistol->owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 156;
      top = 114;
      right = 164;
      bottom = 131;
      goto draw_frame;
    }
    if (frame == 8 || frame == 9) {
      flash_images = (SpriteSheet *)pistol->owner->hud_images;
      flash_sprite = flash_images->sprite;
      left = 107;
      top = 117;
      right = 121;
      bottom = 144;
      goto draw_frame;
    }
  }
  *pistol->flash_frame = (signed char)(*pistol->flash_frame + 1);
  Sprite_Render((Quad *)pistol->owner->hud_images->textured_quad, 0);
}

// Fires one pistol shot: damage depends on the ammo loaded and what it hits.
int Pistol_Fire(PistolObject *pistol) {
  Vec3 eye;
  int owner_position[3];
  Vec3 aim_end;
  Vec3 heading;
  Vec3 aim_direction;
  TempZ *temp_z;
  int temp[2];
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
  App *(*get_app)();
  TraceHit *hit;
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
  Effects *effects;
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
  Clip *clip;
  short damage;
  short damage2;
  short damage3;
  short damage4;
  PistolObject *pistol_object;
  PistolObject *pistol_object2;

  app = GetApp();
  eye_x = (char *)app->game->level->camera->position.x;
  camera_offset = &app->game->level->camera->eye_offset;
  offset_x = camera_offset->x;
  offset_y = camera_offset->y;
  eye_y = (char *)app->game->level->camera->position.y;
  eye.z = app->game->level->camera->position.z + camera_offset->z;
  eye.x = (int)&eye_x[offset_x];
  eye.y = (int)&eye_y[offset_y];
  VCALL(pistol->owner, ENTITY_GET_POSITION)(owner_position, pistol->owner);
  aim_end.x = eye.x;
  aim_end.y = eye.y;
  aim_end.z = eye.z;
  Entity_GetFacing((Vec3 *)temp, pistol->owner);
  Vec3_Copy(&heading, (Vec3 *)temp);
  camera_direction = &GetApp()->game->level->camera->forward;
  *temp = camera_direction->x;
  temp[1] = camera_direction->y;
  temp_z = (TempZ *)camera_direction->z;
  Vec3_Copy(&aim_direction, (Vec3 *)temp);
  step_y = aim_direction.y;
  aim_end.x += ((aim_direction.x >> 6) * 0x40000 >> 10) * 64;
  step_z = aim_direction.z;
  aim_end.y += ((step_y >> 6) * 0x40000 >> 10) * 64;
  aim_end.z += ((step_z >> 6) * 0x40000 >> 10) * 64;
  pistol_object = pistol;
  VCALL(pistol_object, WEAPON_START_FIRING)(pistol_object, 0, &aim_end);
  get_app = GET_HELPER()->GetAppInstance;
  if (pistol->owner->unknown_3f0 == NULL || pistol->owner->unknown_3d8 == 0) {
    pistol->hit = CollisionMap_TraceShot((CollisionMap *)get_app()->game->level->collision->tree, &eye, &aim_end,
                                         pistol->owner, 0);
  } else {
    hit = (TraceHit *)get_app()->game->level->collision->tree->unknown_18;
    pistol->hit = hit;
    hit->kind = 2;
    pistol->hit->entity = pistol->owner->unknown_3f0;
  }
  Vec3_Copy((Vec3 *)temp, (Vec3 *)((int)GetApp()->game->level->camera + 244));
  if (pistol->hit->kind == 1) {
    Effects_Add(GetApp()->game->level->effects, 9, &pistol->hit->point, 2, NULL);
  } else if (pistol->hit->kind == 2) {
    target = pistol->hit->entity;
    target_type = *(signed char *)&target->type;
    switch ((unsigned int)pistol->ammo_type) {
    case 2:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          pistol->damage = GetApp()->game->level->values->unknown_5c;
          pistol->hit->point.y = eye.y;
          app2 = GetApp();
        spawn_sparks:;
          effects = app2->game->level->effects;
          hit_position = &pistol->hit->point;
          effect_kind = 9;
          effect_count = 2;
          effect_target = NULL;
          Effects_Add(effects, effect_kind, hit_position, effect_count, (OwnerObject *)effect_target);
          break;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_47;
          pistol->damage = damage3;
          break;
        case 4:
          pistol->damage = GetApp()->game->level->values->unknown_71;
          pistol->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          pistol->damage = GetApp()->game->level->values->unknown_86;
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
            pistol->damage = damage;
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
            splicer_kind = target->splicer_kind;
            helpers = GET_HELPER();
            if (splicer_kind == 4) {
              app3 = helpers->GetAppInstance();
              damage = app3->game->level->values->unknown_b0;
            } else {
              damage = helpers->GetAppInstance()->game->level->values->unknown_32;
            }
            goto store_damage;
          case 2:
          case 3:
            break;
          }
          VCALL(pistol->hit->entity, ENTITY_GET_POSITION)(&target_position, pistol->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, pistol->owner);
          Vec3_Copy(&away, &target_position);
          away.x = -away.x;
          away_x = away.x;
          away.z = -away.z;
          away_z = away.z;
          *temp += (away_x * 16 >> 10) * 64;
          temp_z = &temp_z[away_z * 16 >> 10];
          app4 = GetApp();
        spawn_blood:;
          effects = app4->game->level->effects;
          effect_target = pistol->hit->entity;
          effect_kind = 10;
          hit_position = (Vec3 *)temp;
          effect_count = 3;
          Effects_Add(effects, effect_kind, hit_position, effect_count, (OwnerObject *)effect_target);
        }
      }
      break;
    case 0:
      if ((unsigned int)(target_type - 2) < 5 && target->is_active_2 != 0) {
        switch (target_type) {
        case 6:
          pistol->damage = GetApp()->game->level->values->unknown_5a;
          pistol->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_45;
          pistol->damage = damage3;
          break;
        case 4:
          pistol->damage = GetApp()->game->level->values->unknown_6f;
          pistol->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          damage3 = GetApp()->game->level->values->unknown_84;
          pistol->damage = damage3;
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
            pistol->damage = damage4;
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
            splicer_kind3 = target->splicer_kind;
            helpers3 = GET_HELPER();
            if (splicer_kind3 == 4) {
              app6 = helpers3->GetAppInstance();
              damage4 = app6->game->level->values->unknown_ae;
            } else {
              damage4 = helpers3->GetAppInstance()->game->level->values->unknown_30;
            }
            goto store_damage_first;
          case 2:
          case 3:
            break;
          }
          VCALL(pistol->hit->entity, ENTITY_GET_POSITION)(&target_position, pistol->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, pistol->owner);
          Vec3_Copy(&away, &target_position);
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
          pistol->damage = GetApp()->game->level->values->unknown_5b;
          pistol->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 2:
          damage3 = GetApp()->game->level->values->unknown_46;
          pistol->damage = damage3;
          break;
        case 4:
          pistol->damage = GetApp()->game->level->values->unknown_70;
          pistol->hit->point.y = eye.y;
          app2 = GetApp();
          goto spawn_sparks;
        case 5:
          pistol->damage = GetApp()->game->level->values->unknown_85;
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
            pistol->damage = damage2;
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
            splicer_kind2 = target->splicer_kind;
            helpers2 = GET_HELPER();
            if (splicer_kind2 == 4) {
              app5 = helpers2->GetAppInstance();
              damage2 = app5->game->level->values->unknown_af;
            } else {
              damage2 = helpers2->GetAppInstance()->game->level->values->unknown_31;
            }
            goto store_damage_second;
          case 2:
          case 3:
            break;
          }
          VCALL(pistol->hit->entity, ENTITY_GET_POSITION)(&target_position, pistol->hit->entity);
          Vec3_Copy((Vec3 *)temp, &target_position);
          temp[1] += 0x90000;
          Entity_GetFacing(&target_position, pistol->owner);
          Vec3_Copy(&away, &target_position);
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
    temp_z = (TempZ *)(pistol->base_damage + *(unsigned short *)&pistol->damage);
    messages = GetApp()->game->dispatcher;
    target_position.x = (int)&temp_z;
    SendEntityEvent(messages, pistol->owner, pistol->hit->entity, 0, 17, (char *)target_position.x);
  }
  rounds = (short *)((int)pistol + pistol->ammo_type * 16 + 104);
  *rounds = *(unsigned short *)&*rounds - 1;
  clip = (Clip *)((int)pistol + pistol->ammo_type * 16);
  if (clip->rounds_slot <= 0) {
    if (clip->unknown_66 <= 0) {
      pistol_object2 = pistol;
      VCALL(pistol_object2, WEAPON_PLAY_SOUND)(pistol_object2);
      if (*(short *)((int)pistol + pistol->ammo_type * 16 + 104) > 0) {
        return 0;
      }
    }
    if (*(int *)((int)pistol + pistol->ammo_type * 16 + 112) == 0) {
      return 1;
    }
  }
  return 0;
}

int Pistol_Initialise(Pistol *pistol) {
  int *model;
  Pistol *pistol_object;
  Pistol *pistol_object2;
  Pistol *pistol_object3;

  if (pistol->model == NULL) {
    model = (int *)Model_Create(NULL, GetApp()->game->engine);
    pistol->model = model;
    Model_Load((ModelView *)model, "revolver.m3d");
  }
  pistol->unknown_14 = 1;
  if (pistol->flash_frame_count == NULL) {
    pistol->flash_frame_count = (unsigned char *)operator_new_array(1);
  }
  if (pistol->flash_frame == NULL) {
    pistol->flash_frame = (unsigned char *)operator_new_array(pistol->unknown_14);
  }
  pistol->owner = (Player *)Game_FindEntityByName(GetApp()->game, "player");
  *pistol->flash_frame_count = 12;
  *pistol->flash_frame = 12;
  pistol->damage = GetApp()->game->level->values->unknown_f0;
  pistol_object = pistol;
  VCALL(pistol_object, WEAPON_LOAD_AMMO)(pistol_object, 0);
  pistol_object2 = pistol;
  VCALL(pistol_object2, WEAPON_LOAD_AMMO)(pistol_object2, 1);
  pistol_object3 = pistol;
  VCALL(pistol_object3, WEAPON_LOAD_AMMO)(pistol_object3, 2);
  pistol->unknown_8 = 0;
  return 0;
}

void Pistol_StartMuzzleFlash(Pistol *pistol) { *pistol->flash_frame = 0; }

int Pistol_Update(Pistol *pistol) {
  VCALL(pistol->model, MODEL_UPDATE)(pistol->model, 0, 1);
  return Gun_ShowReloadTip((int)pistol);
}

int Pistol_Destroy(Weapon3 *weapon, int should_free) {
  int result;

  weapon->launcher_methods = (LauncherMethods *)Weapon3_methods;
  result = Weapon_Destroy((Weapon *)weapon, 0);
  if (should_free != 0) {
    return operator_delete((int)weapon);
  }
  return result;
}

BrewHelpers *Weapon_ApplyTonicBonus(Weapon *weapon, int tonic) {
  BrewHelpers *helpers;
  unsigned char bonus;
  Weapon *self_weapon;

  helpers = GET_HELPER();
  switch (tonic) {
  case 7:
    bonus = helpers->GetAppInstance()->game->level->values->unknown_cd;
    weapon->bonus = bonus;
    return (BrewHelpers *)bonus;
  case 2:
    weapon->unknown_95 = helpers->GetAppInstance()->game->level->values->unknown_cc;
    self_weapon = weapon;
    return (BrewHelpers *)VCALL(self_weapon, WEAPON_RELOAD)(self_weapon);
  default:
    return helpers;
  }
}

void Weapon_ApplyTonicRange(Weapon *weapon, int tonic) {
  if (tonic != 3 && tonic == 4) {
    weapon->bonus = GetApp()->game->level->values->unknown_ce;
  }
}

void Weapon_AttachToHand(Weapon *weapon, PlayerView21 *player) {
  if (weapon->is_attached == 0 && player != NULL) {
    AnimatedModel_AttachToBone(player->animated_model, AnimatedModel_GetBone(player->animated_model, 0),
                               (Attachment *)weapon->model, 32);
    weapon->is_attached = 1;
  }
}

void Weapon_Destruct(Weapon2 *weapon) {
  weapon->methods = (int)Weapon_methods;
  if (weapon->unknown_18 != 0) {
    operator_delete_array(weapon->unknown_18);
    weapon->unknown_18 = 0;
  }
  if (weapon->result != 0) {
    operator_delete_array(weapon->result);
    weapon->result = 0;
  }
}

// Fires one shot from in front of the camera and uses up ammo.
int Weapon_Fire(Weapon *weapon) {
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
  Clip *clip;
  Weapon *self;
  Weapon *self_reload;

  camera_position = &GetApp()->game->level->camera->forward;
  start.x = camera_position->x;
  start.y = camera_position->y;
  start.z = camera_position->z;
  Vec3_Copy(&forward, &start);
  app = GetApp();
  camera_offset = &app->game->level->camera->eye_offset;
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
  SceneNode_GetFacing(&offset, weapon->node);
  start.x -= ((offset.x >> 6) * 2048 >> 10) * 64;
  SceneNode_GetFacing(&offset, weapon->node);
  start.z -= ((offset.z >> 6) * 2048 >> 10) * 64;
  offset.x = start.x;
  offset.y = start.y;
  offset.z = start.z;
  Vec3_Copy((Vec3 *)((int)weapon + weapon->unknown_14c * 12 + 168), &start);
  Vec3_Copy((Vec3 *)((int)weapon + weapon->unknown_14c * 12 + 216), &start);
  *(unsigned char *)(weapon->unknown_14c + (int)weapon + 328) = 1;
  Vec3_Copy((Vec3 *)((int)weapon + weapon->unknown_14c * 12 + 264), &forward);
  Vec3_Copy((Vec3 *)(*(int *)((int)weapon + weapon->unknown_14c * 4 + 152) + 68), &start);
  *(unsigned char *)(weapon->unknown_14c + (int)weapon + 333) = 0;
  shot_slot = *(signed char *)&weapon->unknown_14c;
  weapon->unknown_14c = (signed char)(shot_slot + 1);
  if (((shot_slot + 1) & 255) == 4) {
    weapon->unknown_14c = 0;
  }
  self = weapon;
  VCALL(self, WEAPON_START_FIRING)(self, 0, &offset);
  ammo = (short *)((int)weapon + weapon->ammo_type * 16 + 104);
  *ammo = *(unsigned short *)&*ammo - 1;
  clip = (Clip *)((int)weapon + weapon->ammo_type * 16);
  if (clip->rounds_slot <= 0) {
    if (clip->unknown_66 <= 0) {
      self_reload = weapon;
      VCALL(self_reload, WEAPON_PLAY_SOUND)(self_reload);
      if (*(short *)((int)weapon + weapon->ammo_type * 16 + 104) > 0) {
        return 0;
      }
    }
    if (*(int *)((int)weapon + weapon->ammo_type * 16 + 112) == 0) {
      return 1;
    }
  }
  return 0;
}

int Weapon_SetName(Wrench *weapon, char *name) {
  STRLEN(name);
  return STRCPY(weapon->unknown_28, name);
}

int Weapon_Destroy(Weapon *weapon, int should_free) {
  int *model;
  int result;

  weapon->methods = (int)Weapon_methods_2;
  if (weapon->unknown_1c != 0) {
    operator_delete_array(weapon->unknown_1c);
    weapon->unknown_1c = 0;
  }
  if (weapon->unknown_18 != 0) {
    operator_delete_array(weapon->unknown_18);
    weapon->unknown_18 = 0;
  }
  if (weapon->is_attached == 0) {
    model = weapon->model;
    if (model != NULL) {
      result = VCALL(model, MODEL_DESTROY)(model, 1);
      weapon->model = NULL;
      return result;
    }
    return 0;
  }
  return weapon->is_attached;
}

WeaponWheel *WeaponWheel_Create(WeaponWheel *wheel, Player *player) {
  if (wheel == NULL) {
    wheel = (WeaponWheel *)operator_new(260);
    if (wheel == NULL) {
      wheel = NULL;
      return wheel;
    }
  }
  Array_Construct((int)&wheel->slot0_position, (int)&wheel->slot5_position, 28, (int)SmallRecord_Construct);
  Array_Construct((int)&wheel->slot5_position, (int)&wheel->wheel_sprite, 28, (int)SmallRecord_Construct);
  wheel->player = player;
  WeaponWheel_Init(wheel);
  return wheel;
}

// Draws the weapon or plasmid picker while it slides open and shut.
int WeaponWheel_Draw(WeaponWheel *wheel, int unused) {
  Vec3 inset;
  Vec3 point;
  Player *player;
  App *app;
  App *app2;
  App *app3;
  int bottom_height;
  App *app4;
  int bar_width;
  App *app5;
  App *app6;
  int move_height;
  App *app7;
  int move_width;
  TextDrawer *move_font;
  App *app8;
  int press_height;
  App *app9;
  int press_width;
  TextDrawer *press_font;
  int new_reveal;
  unsigned short old_reveal;
  int i;
  WheelSlot *selected_slot;
  Quad *sprite;
  WheelSlot *slot;
  Weapon *weapon;
  unsigned char is_owned;
  Quad *icon;
  int j;
  WheelSlot *selected_plasmid_slot;
  Quad *plasmid_sprite;
  WheelSlot *plasmid_slot;
  Quad *plasmid_picture;
  short full_reveal;
  short next_reveal;

  player = wheel->player;
  wheel->selected_weapon = &player->weapon_index;
  wheel->mode = &player->active_hand;
  wheel->selected_plasmid = &player->plasmid_index;
  Sprite_SetTextureRect(wheel->cursor_sprite, 0x10000, 0xf30000, 0xf0000, 0x1000000);
  app = GetApp();
  Sprite_SetPosition(wheel->cursor_sprite, 0x370000,
                     (VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer) >> 1) + 60 << 16);
  Sprite_Render(wheel->cursor_sprite, 0);
  Sprite_SetTextureRect(wheel->cursor_sprite, 0x2f0000, 0xf30000, 0x3d0000, 0x1000000);
  app2 = GetApp();
  Sprite_SetPosition(wheel->cursor_sprite, 0xbe0000,
                     (VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) >> 1) + 60 << 16);
  Sprite_Render(wheel->cursor_sprite, 0);
  app3 = GetApp();
  bottom_height = VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer);
  Quad_SetTranslation(GetApp()->game->level->hud->dialogue_panel, 0, (bottom_height - 60) << 16, 1);
  app4 = GetApp();
  bar_width = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  Quad_SetScale(GetApp()->game->level->hud->dialogue_panel, bar_width * 0x10000, 0x230000, 0x10000);
  app5 = GetApp();
  VCALL(app5->game->level->hud->dialogue_panel, QUAD_RENDER)(app5->game->level->hud->dialogue_panel);
  app6 = GetApp();
  move_height = VCALL(app6->game->engine->renderer, RENDERER_GET_HEIGHT)(app6->game->engine->renderer);
  app7 = GetApp();
  move_width = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  move_font = GetApp()->game->text;
  point.x = 1;
  TextDrawer_DrawText(move_font, "Use 4/left and 6/right to move", move_width - 162, move_height - 60, 21, point.x);
  app8 = GetApp();
  press_height = VCALL(app8->game->engine->renderer, RENDERER_GET_HEIGHT)(app8->game->engine->renderer);
  app9 = GetApp();
  press_width = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
  press_font = GetApp()->game->text;
  point.x = 1;
  TextDrawer_DrawText(press_font, "and press 5/OK to confirm selection", press_width - 150, press_height - 45, 21,
                      point.x);
  if (wheel->animation_state == 0) {
    wheel->reveal = 0;
    wheel->animation_state = 1;
  draw_open:;
    if (*wheel->mode == 1) {
    draw_weapons:;
      Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x2f0000, 0x2d0000);
      Sprite_SetTextureRect(wheel->wheel_sprite, 0x810000, 0xc50000, 0xb00000, 0xf20000);
      Sprite_SetPosition(wheel->wheel_sprite, 0x660000, 0x9f0000);
      Sprite_Render(wheel->wheel_sprite, 0);
      Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x270000, 0x270000);
      Sprite_SetTextureRect(wheel->wheel_sprite, 0xb20000, 0xd90000, 0xd90000, 0x1000000);
      Sprite_SetPosition(wheel->wheel_sprite, 0x6a0000, 0xa30000);
      Sprite_Render(wheel->wheel_sprite, 0);
      WeaponWheel_SetIcon(wheel, *wheel->selected_weapon & 255);
      Sprite_SetPosition(wheel->icon_sprite, 0x6a0000, 0xa30000);
      Sprite_Render(wheel->icon_sprite, 0);
      for (i = 0; wheel->reveal / 10 > i; i = (i + 1) & 255) {
        if (*wheel->selected_weapon == i) {
          Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x2f0000, 0x2d0000);
          Sprite_SetTextureRect(wheel->wheel_sprite, 0x810000, 0xc50000, 0xb00000, 0xf20000);
          selected_slot = (WheelSlot *)((int)wheel + i * 28);
          inset.x = 0x20000;
          inset.z = 0;
          inset.y = 0x20000;
          Vec3_Subtract(&point, &selected_slot->position, &inset);
          Quad_MoveTo(wheel->wheel_sprite, &point);
          Sprite_Render(wheel->wheel_sprite, 0);
          Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x270000, 0x270000);
          Sprite_SetTextureRect(wheel->wheel_sprite, 0xb20000, 0xd90000, 0xd90000, 0x1000000);
          inset.x = 0x20000;
          inset.z = 0;
          inset.y = 0x20000;
          Vec3_Add(&point, &selected_slot->position, &inset);
          Quad_MoveTo(wheel->wheel_sprite, &point);
          Sprite_Render(wheel->wheel_sprite, 0);
          WeaponWheel_SetIcon(wheel, i);
          Quad_MoveTo(wheel->icon_sprite, &selected_slot->highlight);
          sprite = wheel->icon_sprite;
        } else {
          Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x270000, 0x270000);
          Sprite_SetTextureRect(wheel->wheel_sprite, 0xb20000, 0xd90000, 0xd90000, 0x1000000);
          slot = (WheelSlot *)((int)wheel + i * 28);
          inset.x = 0x10000;
          inset.z = 0;
          inset.y = 0x10000;
          Vec3_Add(&point, &slot->position, &inset);
          Quad_MoveTo(wheel->wheel_sprite, &point);
          Sprite_Render(wheel->wheel_sprite, 0);
          weapon = (Weapon *)*(int *)((int)wheel->player + i * 4 + 504);
          if (weapon != NULL) {
            is_owned = *(signed char *)&weapon->is_owned;
            if (is_owned != 0) {
              WeaponWheel_SetIcon(wheel, i);
              Quad_MoveTo(wheel->icon_sprite, &slot->highlight);
              icon = wheel->icon_sprite;
            } else {
              goto empty_slot;
            }
          } else {
          empty_slot:;
            Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x200000, 0x200000);
            Sprite_SetTextureRect(wheel->wheel_sprite, 0xde0000, 0x10000, 0xfe0000, 0x210000);
            inset.z = 0;
            inset.y = 0x10000;
            inset.x = 0x20000;
            Vec3_Add(&point, &slot->highlight, &inset);
            Quad_MoveTo(wheel->wheel_sprite, &point);
            icon = wheel->wheel_sprite;
          }
          Sprite_Render(icon, 0);
          Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x240000, 0x240000);
          Sprite_SetTextureRect(wheel->wheel_sprite, 0xdb0000, 0xb40000, 0xff0000, 0xd80000);
          inset.x = 0x40000;
          inset.z = 0;
          inset.y = 0x40000;
          Vec3_Add(&point, &slot->position, &inset);
          Quad_MoveTo(wheel->wheel_sprite, &point);
          sprite = wheel->wheel_sprite;
        }
        Sprite_Render(sprite, 0);
      }
    } else {
    draw_plasmids:;
      if (*wheel->mode == 2) {
        Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x2f0000, 0x2d0000);
        Sprite_SetTextureRect(wheel->wheel_sprite, 0x810000, 0xc50000, 0xb00000, 0xf20000);
        Sprite_SetPosition(wheel->wheel_sprite, 0x660000, 0xac0000);
        Sprite_Render(wheel->wheel_sprite, 0);
        Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x270000, 0x270000);
        Sprite_SetTextureRect(wheel->wheel_sprite, 0xb20000, 0xd90000, 0xd90000, 0x1000000);
        Sprite_SetPosition(wheel->wheel_sprite, 0x6a0000, 0xb10000);
        Sprite_Render(wheel->wheel_sprite, 0);
        WeaponWheel_SetIcon(wheel, *wheel->selected_plasmid & 255);
        Sprite_SetPosition(wheel->icon_sprite, 0x6c0000, 0xb30000);
        Sprite_Render(wheel->icon_sprite, 0);
        for (j = 0; wheel->reveal / 10 > j; j = (j + 1) & 255) {
          if ((unsigned int)j <= 2) {
            if (*wheel->selected_plasmid == j) {
              Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x2f0000, 0x2d0000);
              Sprite_SetTextureRect(wheel->wheel_sprite, 0x810000, 0xc50000, 0xb00000, 0xf20000);
              selected_plasmid_slot = (WheelSlot *)((int)wheel + j * 28);
              inset.x = 0x40000;
              inset.z = 0;
              inset.y = 0x40000;
              Vec3_Subtract(&point, &selected_plasmid_slot->plasmid_position, &inset);
              Quad_MoveTo(wheel->wheel_sprite, &point);
              Sprite_Render(wheel->wheel_sprite, 0);
              Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x270000, 0x270000);
              Sprite_SetTextureRect(wheel->wheel_sprite, 0xb20000, 0xd90000, 0xd90000, 0x1000000);
              inset.x = 0;
              inset.y = 0;
              inset.z = 0;
              Vec3_Add(&point, &selected_plasmid_slot->plasmid_position, &inset);
              Quad_MoveTo(wheel->wheel_sprite, &point);
              Sprite_Render(wheel->wheel_sprite, 0);
              WeaponWheel_SetIcon(wheel, j);
              Sprite_SetPosition(wheel->icon_sprite, selected_plasmid_slot->plasmid_position.x + 0x20000,
                                 selected_plasmid_slot->plasmid_position.y + 0x20000);
              plasmid_sprite = wheel->icon_sprite;
            } else {
              Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x270000, 0x270000);
              Sprite_SetTextureRect(wheel->wheel_sprite, 0xb20000, 0xd90000, 0xd90000, 0x1000000);
              plasmid_slot = (WheelSlot *)((int)wheel + j * 28);
              inset.x = 0;
              inset.y = 0;
              inset.z = 0;
              Vec3_Add(&point, &plasmid_slot->plasmid_position, &inset);
              Quad_MoveTo(wheel->wheel_sprite, &point);
              Sprite_Render(wheel->wheel_sprite, 0);
              if (AT(unsigned char, *(int *)((int)wheel->player + j * 4 + 524), 86) == 0) {
                Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x200000, 0x200000);
                Sprite_SetTextureRect(wheel->wheel_sprite, 0xde0000, 0x10000, 0xfe0000, 0x210000);
                Sprite_SetPosition(wheel->wheel_sprite, plasmid_slot->plasmid_position.x + 0x40000,
                                   plasmid_slot->plasmid_position.y + 0x30000);
                plasmid_picture = wheel->wheel_sprite;
              } else {
                WeaponWheel_SetIcon(wheel, j);
                Sprite_SetPosition(wheel->icon_sprite, plasmid_slot->plasmid_position.x + 0x20000,
                                   plasmid_slot->plasmid_position.y + 0x20000);
                plasmid_picture = wheel->icon_sprite;
              }
              Sprite_Render(plasmid_picture, 0);
              Sprite_SetSize(wheel->wheel_sprite, 0, 0, 0x240000, 0x240000);
              Sprite_SetTextureRect(wheel->wheel_sprite, 0xdb0000, 0xb40000, 0xff0000, 0xd80000);
              inset.x = 0x20000;
              inset.z = 0;
              inset.y = 0x20000;
              Vec3_Add(&point, &plasmid_slot->plasmid_position, &inset);
              Quad_MoveTo(wheel->wheel_sprite, &point);
              plasmid_sprite = wheel->wheel_sprite;
            }
            Sprite_Render(plasmid_sprite, 0);
          }
        }
      }
    }
  } else {
    switch (wheel->animation_state) {
    case 3:
      new_reveal = *(unsigned short *)&wheel->reveal - 5;
      wheel->reveal = new_reveal;
      if ((short)new_reveal <= 0) {
        wheel->reveal = 0;
        wheel->animation_state = 0;
        Level_ChangeState(GetApp()->game->level, 35, 0);
      }
    default:
      goto draw_open;
    case 1:
      old_reveal = wheel->reveal;
      wheel->reveal = old_reveal + 5;
      if (*wheel->mode == 1) {
        if ((short)(old_reveal + 5) >= 50) {
          if ((short)(old_reveal + 5) <= 50) {
            next_reveal = 0;
          } else {
          finish_opening:;
            next_reveal = 1;
          }
          wheel->reveal = next_reveal;
          wheel->animation_state = 2;
          goto draw_open;
        }
        goto draw_weapons;
      }
      if ((short)(old_reveal + 5) <= 30) {
        goto draw_plasmids;
      }
      goto finish_opening;
    case 2:
      if (*wheel->mode == 1) {
        full_reveal = 50;
      } else {
        full_reveal = 30;
      }
      wheel->reveal = full_reveal;
      goto draw_open;
    }
  }
  return 0;
}

int WeaponWheel_Init(WeaponWheel *wheel) {
  int name;
  int point[2];
  Vec3 highlight;
  Player *player;
  Quad *wheel_sprite;
  int wheel_chars;
  Quad *cursor_sprite;
  int cursor_chars;
  int chars0;
  int chars1;
  int chars2;
  int chars3;
  int chars4;
  int chars5;
  int chars6;
  int chars7;

  wheel->animation_state = 0;
  player = wheel->player;
  wheel->selected_weapon = &player->weapon_index;
  wheel->mode = &player->active_hand;
  wheel->selected_plasmid = &player->plasmid_index;
  wheel_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  wheel->wheel_sprite = wheel_sprite;
  String_CreateFromTextC((String *)&name, "dollers_adams_gb.png", NULL);
  VCALL(wheel_sprite, QUAD_LOAD_TEXTURE)(wheel_sprite, &name, 1);
  wheel_chars = name;
  FREE(wheel_chars);
  wheel->wheel_sprite->is_blended = 1;
  wheel->wheel_sprite->blend_mode = 1;
  cursor_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  wheel->cursor_sprite = cursor_sprite;
  String_CreateFromTextC((String *)&name, "dollers_adams_gb.png", NULL);
  VCALL(cursor_sprite, QUAD_LOAD_TEXTURE)(cursor_sprite, &name, 1);
  cursor_chars = name;
  FREE(cursor_chars);
  Sprite_SetSize(wheel->cursor_sprite, 0, 0, 0xe0000, 0xd0000);
  wheel->cursor_sprite->is_blended = 1;
  *point = 0xa20000;
  point[1] = 0xa10000;
  name = 0;
  Vec3_Copy(&wheel->slot0_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 24), &name);
  chars0 = name;
  FREE(chars0);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot0_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot0_highlight, &highlight);
  *point = 0x940000;
  point[1] = 0x780000;
  Vec3_Copy(&wheel->slot1_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 52), &name);
  chars1 = name;
  FREE(chars1);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot1_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot1_highlight, &highlight);
  *point = 0x6a0000;
  point[1] = 0x6a0000;
  Vec3_Copy(&wheel->slot2_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 80), &name);
  chars2 = name;
  FREE(chars2);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot2_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot2_highlight, &highlight);
  *point = 0x3f0000;
  point[1] = 0x780000;
  Vec3_Copy(&wheel->slot3_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 108), &name);
  chars3 = name;
  FREE(chars3);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot3_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot3_highlight, &highlight);
  *point = 0x310000;
  point[1] = 0xa10000;
  Vec3_Copy(&wheel->slot4_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 136), &name);
  chars4 = name;
  FREE(chars4);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot4_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot4_highlight, &highlight);
  *point = 0x9e0000;
  point[1] = 0x860000;
  Vec3_Copy(&wheel->slot5_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 164), &name);
  chars5 = name;
  FREE(chars5);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot0_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot5_highlight, &highlight);
  *point = 0x6a0000;
  point[1] = 0x6a0000;
  Vec3_Copy(&wheel->slot6_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 192), &name);
  chars6 = name;
  FREE(chars6);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot1_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot6_highlight, &highlight);
  *point = 0x360000;
  point[1] = 0x860000;
  Vec3_Copy(&wheel->slot7_position, (Vec3 *)point);
  String_CreateFromTextD((String *)&name, "Wrench", NULL);
  String_Assign((BoundingBox *)((int)wheel + 220), &name);
  chars7 = name;
  FREE(chars7);
  *point = 0x40000;
  point[1] = 0x40000;
  Vec3_Add(&highlight, &wheel->slot2_position, (Vec3 *)point);
  Vec3_Copy(&wheel->slot7_highlight, &highlight);
  return 0;
}

void WeaponWheel_SetIcon(WeaponWheel *wheel, unsigned int slot) {
  BrewHelpers *helpers;
  LevelView *level;
  int icon_id;

  helpers = GET_HELPER();
  if (*wheel->mode == 1) {
    switch (slot) {
    default:
      break;
    case 0:
      icon_id = 21;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    case 1:
      icon_id = 22;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    case 2:
      icon_id = 23;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    case 3:
      icon_id = 24;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    case 4:
      icon_id = 25;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    }
  } else {
    if (*wheel->mode != 2) {
      return;
    }
    switch ((unsigned int)slot) {
    case 2:
      icon_id = 28;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    case 0:
      icon_id = 26;
      level = helpers->GetAppInstance()->game->level;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    case 1:
      level = helpers->GetAppInstance()->game->level;
      icon_id = 27;
      wheel->icon_sprite = Level_GetIconSprite((LevelIcons *)level, icon_id, 36);
      break;
    }
  }
}

Quad *WeaponWheel_Destroy(WeaponWheel *wheel, int free_memory) {
  Quad *result;

  if (wheel->wheel_sprite != NULL) {
    VCALL(wheel->wheel_sprite, QUAD_DESTROY)(wheel->wheel_sprite, 1);
    wheel->wheel_sprite = NULL;
  }
  if (wheel->icon_sprite != NULL) {
    VCALL(wheel->icon_sprite, QUAD_DESTROY)(wheel->icon_sprite, 1);
    wheel->icon_sprite = NULL;
  }
  if (wheel->cursor_sprite != NULL) {
    VCALL(wheel->cursor_sprite, QUAD_DESTROY)(wheel->cursor_sprite, 1);
    wheel->cursor_sprite = NULL;
  }
  Array_Destruct((int)&wheel->slot7_position, (int)&wheel->slot4_position, -28, (int)WheelSlot_Destroy);
  result = (Quad *)Array_Destruct((int)&wheel->slot4_position, (int)wheel - 16, -28, (int)WheelSlot_Destroy);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)wheel);
  }
  return result;
}

AmmoPanel *AmmoPanel_Create(AmmoPanel *panel, Player *player) {
  if (panel == NULL) {
    panel = (AmmoPanel *)operator_new(48);
    if (panel == NULL) {
      panel = NULL;
      return panel;
    }
  }
  panel->player = player;
  AmmoPanel_Init(panel);
  return panel;
}

// Draws the box showing which ammo or plasmid is in hand and how many rounds are left.
int AmmoPanel_Draw(AmmoPanel *panel) {
  Player *player;
  Weapon *weapon;
  Quad *grenade_icon;
  unsigned int shotgun_index;
  Quad *shotgun_icon;
  int buck_text_y;
  char *buck_marker_y;
  int buck_marker_x;
  unsigned int machine_gun_index;
  Quad *machine_gun_icon;
  int auto_text_y;
  char *auto_marker_y;
  int auto_marker_x;
  unsigned int pistol_index;
  Quad *pistol_icon;
  int pistol_text_y;
  char *pistol_marker_y;
  int pistol_marker_x;
  WeaponAmmo *ammo;
  Quad *plasmid_icon;
  char *plasmid_icon_y;
  int plasmid_icon_x;
  LevelView *level;
  int icon_id;

  if (GetApp()->game->level->state == 1 || GetApp()->game->level->hud->is_radio_shown != 0 ||
      GetApp()->game->level->hud->is_diary_shown != 0) {
    return 0;
  }
  player = panel->player;
  if (player->active_hand == 1) {
    weapon = (Weapon *)*(int *)((int)player + player->weapon_index * 4 + 504);
    switch (player->weapon_index) {
    default:
      break;
    case 1:
      pistol_icon = NULL;
      Sprite_SetSize(panel->panel_sprite, 0, 0, 0x780000, 0x2c0000);
      Sprite_SetTextureRect(panel->panel_sprite, 0, 0xc20000, 0x780000, 0xee0000);
      Sprite_SetPosition(panel->panel_sprite, panel->x * 0x10000, panel->y * 0x10000);
      Sprite_Render(panel->panel_sprite, 0);
      Sprite_SetSize(panel->panel_sprite, 0, 0, 0x280000, 0x200000);
      Sprite_SetTextureRect(panel->panel_sprite, 0x3f0000, 0xc80000, 0x630000, 0xe80000);
      Sprite_SetPosition(panel->panel_sprite, (panel->x + 110) << 16, (panel->y + 6) << 16);
      Sprite_Render(panel->panel_sprite, 0);
      Sprite_Render(panel->icon_sprite, 0);
      pistol_index = 0;
      do {
        switch ((unsigned int)pistol_index) {
        case 2:
          pistol_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 13, 17);
          Sprite_SetPosition(pistol_icon, (panel->x + 16) << 16, (panel->y + 26) << 16);
          if (weapon->has_ammo_2 != 0) {
            break;
          }
        grey_pistol_icon:;
          Quad_SetColour(pistol_icon, 32768, 32768, 32768, 0x10000);
          break;
        case 0:
          pistol_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 11, 17);
          Sprite_SetPosition(pistol_icon, (panel->x + 2) << 16, (panel->y + 13) << 16);
          if (weapon->has_ammo_0 != 0) {
            break;
          }
          goto grey_pistol_icon;
        case 1:
          pistol_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 12, 17);
          Sprite_SetPosition(pistol_icon, (panel->x + 16) << 16, (panel->y + 1) << 16);
          if (weapon->has_ammo_1 != 0) {
            break;
          }
          goto grey_pistol_icon;
        }
        Sprite_SetSize(panel->icon_sprite, 0, 0, 0x1d0000, 0x1d0000);
        Sprite_SetTextureRect(panel->icon_sprite, 0xe10000, 0xa20000, 0xfe0000, 0xbf0000);
        switch ((unsigned int)weapon->ammo_type) {
        case 2:
          TextDrawer_DrawText(GetApp()->game->text, "Anti-personnel Pistol", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          pistol_text_y = panel->y + 21;
        mark_pistol_ammo:;
          pistol_marker_y = (char *)(pistol_text_y * 0x10000);
          pistol_marker_x = panel->x + 10;
          Sprite_SetPosition(panel->icon_sprite, pistol_marker_x * 0x10000, (int)pistol_marker_y);
          break;
        case 0:
          TextDrawer_DrawText(GetApp()->game->text, "Pistol Rounds", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          pistol_marker_y = (char *)((panel->y + 8) << 16);
          pistol_marker_x = panel->x - 5;
          Sprite_SetPosition(panel->icon_sprite, pistol_marker_x * 0x10000, (int)pistol_marker_y);
          break;
        case 1:
          TextDrawer_DrawText(GetApp()->game->text, "Armor-piercing Pistol", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          pistol_text_y = panel->y - 5;
          goto mark_pistol_ammo;
        }
        Sprite_Render(pistol_icon, 0);
        Quad_SetColour(pistol_icon, 0x10000, 0x10000, 0x10000, 0x10000);
        pistol_index = (pistol_index + 1) & 255;
      } while (pistol_index < 3);
      break;
    case 3:
      shotgun_icon = NULL;
      Sprite_SetSize(panel->panel_sprite, 0, 0, 0x780000, 0x2c0000);
      Sprite_SetTextureRect(panel->panel_sprite, 0, 0xc20000, 0x780000, 0xee0000);
      Sprite_SetPosition(panel->panel_sprite, panel->x * 0x10000, panel->y * 0x10000);
      Sprite_Render(panel->panel_sprite, 0);
      Sprite_SetSize(panel->panel_sprite, 0, 0, 0x280000, 0x200000);
      Sprite_SetTextureRect(panel->panel_sprite, 0x3f0000, 0xc80000, 0x630000, 0xe80000);
      Sprite_SetPosition(panel->panel_sprite, (panel->x + 110) << 16, (panel->y + 6) << 16);
      Sprite_Render(panel->panel_sprite, 0);
      Sprite_Render(panel->icon_sprite, 0);
      shotgun_index = 0;
      do {
        switch ((unsigned int)shotgun_index) {
        case 2:
          shotgun_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 16, 17);
          Sprite_SetPosition(shotgun_icon, (panel->x + 16) << 16, (panel->y + 26) << 16);
          if (weapon->has_ammo_2 != 0) {
            break;
          }
        grey_shotgun_icon:;
          Quad_SetColour(shotgun_icon, 32768, 32768, 32768, 0x10000);
          break;
        case 0:
          shotgun_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 14, 17);
          Sprite_SetPosition(shotgun_icon, (panel->x + 1) << 16, (panel->y + 13) << 16);
          if (weapon->has_ammo_0 != 0) {
            break;
          }
          goto grey_shotgun_icon;
        case 1:
          shotgun_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 15, 17);
          Sprite_SetPosition(shotgun_icon, (panel->x + 16) << 16, (panel->y + 1) << 16);
          if (weapon->has_ammo_1 != 0) {
            break;
          }
          goto grey_shotgun_icon;
        }
        Sprite_SetSize(panel->icon_sprite, 0, 0, 0x1d0000, 0x1d0000);
        Sprite_SetTextureRect(panel->icon_sprite, 0xe10000, 0xa20000, 0xfe0000, 0xbf0000);
        switch ((unsigned int)weapon->ammo_type) {
        case 2:
          TextDrawer_DrawText(GetApp()->game->text, "Exploding Buck", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          buck_text_y = panel->y + 21;
        mark_buck:;
          buck_marker_y = (char *)(buck_text_y * 0x10000);
          buck_marker_x = panel->x + 10;
          Sprite_SetPosition(panel->icon_sprite, buck_marker_x * 0x10000, (int)buck_marker_y);
          break;
        case 0:
          TextDrawer_DrawText(GetApp()->game->text, "00 buck", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          buck_marker_y = (char *)((panel->y + 8) << 16);
          buck_marker_x = panel->x - 5;
          Sprite_SetPosition(panel->icon_sprite, buck_marker_x * 0x10000, (int)buck_marker_y);
          break;
        case 1:
          TextDrawer_DrawText(GetApp()->game->text, "Electric Buck", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          buck_text_y = panel->y - 5;
          goto mark_buck;
        }
        Sprite_Render(shotgun_icon, 0);
        Quad_SetColour(shotgun_icon, 0x10000, 0x10000, 0x10000, 0x10000);
        shotgun_index = (shotgun_index + 1) & 255;
      } while (shotgun_index < 3);
      break;
    case 2:
      machine_gun_icon = NULL;
      Sprite_SetSize(panel->panel_sprite, 0, 0, 0x780000, 0x2c0000);
      Sprite_SetTextureRect(panel->panel_sprite, 0, 0xc20000, 0x780000, 0xee0000);
      Sprite_SetPosition(panel->panel_sprite, panel->x * 0x10000, panel->y * 0x10000);
      Sprite_Render(panel->panel_sprite, 0);
      Sprite_SetSize(panel->panel_sprite, 0, 0, 0x280000, 0x200000);
      Sprite_SetTextureRect(panel->panel_sprite, 0x3f0000, 0xc80000, 0x630000, 0xe80000);
      Sprite_SetPosition(panel->panel_sprite, (panel->x + 110) << 16, (panel->y + 6) << 16);
      Sprite_Render(panel->panel_sprite, 0);
      Sprite_Render(panel->icon_sprite, 0);
      machine_gun_index = 0;
      do {
        switch ((unsigned int)machine_gun_index) {
        case 2:
          machine_gun_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 18, 17);
          Sprite_SetPosition(machine_gun_icon, (panel->x + 16) << 16, (panel->y + 1) << 16);
          if (weapon->has_ammo_2 != 0) {
            break;
          }
          Quad_SetColour(machine_gun_icon, 32768, 32768, 32768, 0x10000);
          break;
        case 0:
          machine_gun_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 17, 17);
          Sprite_SetPosition(machine_gun_icon, (panel->x + 1) << 16, (panel->y + 13) << 16);
          if (weapon->has_ammo_0 != 0) {
            break;
          }
          Quad_SetColour(machine_gun_icon, 32768, 32768, 32768, 0x10000);
          break;
        case 1:
          machine_gun_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 19, 17);
          Sprite_SetPosition(machine_gun_icon, (panel->x + 16) << 16, (panel->y + 26) << 16);
          if (weapon->has_ammo_1 != 0) {
            break;
          }
          Quad_SetColour(machine_gun_icon, 32768, 32768, 32768, 0x10000);
          break;
        }
        Sprite_SetSize(panel->icon_sprite, 0, 0, 0x1d0000, 0x1d0000);
        Sprite_SetTextureRect(panel->icon_sprite, 0xe10000, 0xa20000, 0xfe0000, 0xbf0000);
        switch ((unsigned int)weapon->ammo_type) {
        case 2:
          TextDrawer_DrawText(GetApp()->game->text, "Antipersonnel Auto", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          auto_text_y = panel->y - 5;
        mark_auto:;
          auto_marker_y = (char *)(auto_text_y * 0x10000);
          auto_marker_x = panel->x + 10;
          Sprite_SetPosition(panel->icon_sprite, auto_marker_x * 0x10000, (int)auto_marker_y);
          break;
        case 0:
          TextDrawer_DrawText(GetApp()->game->text, "Machine Gun Rounds", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          auto_marker_y = (char *)((panel->y + 8) << 16);
          auto_marker_x = panel->x - 5;
          Sprite_SetPosition(panel->icon_sprite, auto_marker_x * 0x10000, (int)auto_marker_y);
          break;
        case 1:
          TextDrawer_DrawText(GetApp()->game->text, "Armor-piercing Auto", panel->x + panel->text_offset_x,
                              panel->y + panel->text_offset_y, 10, 0);
          auto_text_y = panel->y + 21;
          goto mark_auto;
        }
        Sprite_Render(machine_gun_icon, 0);
        Quad_SetColour(machine_gun_icon, 0x10000, 0x10000, 0x10000, 0x10000);
        machine_gun_index = (machine_gun_index + 1) & 255;
      } while (machine_gun_index < 3);
      break;
    case 4:
      Sprite_SetSize(panel->icon_sprite, 0, 0, 0x500000, 0x1d0000);
      Sprite_SetTextureRect(panel->icon_sprite, 0x380000, 0xa10000, 0x880000, 0xbe0000);
      Sprite_SetPosition(panel->icon_sprite, panel->x * 0x10000, (panel->y + 7) << 16);
      Sprite_Render(panel->icon_sprite, 0);
      TextDrawer_DrawText(GetApp()->game->text, "Frag Grenade", panel->x + panel->text_offset_x - 7,
                          panel->y + panel->text_offset_y, 10, 0);
      grenade_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 20, 22);
      Sprite_SetPosition(grenade_icon, (panel->x + 2) << 16, (panel->y + 9) << 16);
      Sprite_Render(grenade_icon, 0);
    case 0:
      break;
    }
    if (panel->player->weapon_index != 0) {
      ammo = (WeaponAmmo *)((int)weapon + weapon->ammo_type * 16);
      SPRINTF(panel->count_text, "%2d - %2d", ammo->loaded_rounds, ammo->reserve_rounds);
      TextDrawer_DrawText(GetApp()->game->text, panel->count_text, panel->x + panel->count_offset_x,
                          panel->y + panel->count_offset_y, 10, 0);
    }
  } else {
    if (player->active_hand != 2) {
      return 0;
    }
    Sprite_SetSize(panel->icon_sprite, 0, 0, 0x500000, 0x1d0000);
    Sprite_SetTextureRect(panel->icon_sprite, 0x8d0000, 0xa10000, 0xdd0000, 0xbe0000);
    Sprite_SetPosition(panel->icon_sprite, (panel->plasmid_x + 14) << 16, (panel->plasmid_y + 2) << 16);
    Sprite_Render(panel->icon_sprite, 0);
    switch ((unsigned int)panel->player->plasmid_index) {
    case 2:
      TextDrawer_DrawText(GetApp()->game->text, "Telekinesis", panel->plasmid_x + panel->count_offset_x + 2,
                          panel->plasmid_y + panel->count_offset_y, 10, 0);
      plasmid_icon = Level_GetIconSprite((LevelIcons *)GetApp()->game->level, 28, 21);
      plasmid_icon_y = (char *)((panel->plasmid_y + 5) << 16);
      plasmid_icon_x = panel->plasmid_x + 16;
      Sprite_SetPosition(plasmid_icon, plasmid_icon_x * 0x10000, (int)plasmid_icon_y);
      Sprite_Render(plasmid_icon, 0);
      break;
    case 0:
      TextDrawer_DrawText(GetApp()->game->text, "Electro Bolt", panel->plasmid_x + panel->count_offset_x + 2,
                          panel->plasmid_y + panel->count_offset_y, 10, 0);
      icon_id = 26;
      level = GetApp()->game->level;
    draw_plasmid_icon:;
      plasmid_icon = Level_GetIconSprite((LevelIcons *)level, icon_id, 21);
      plasmid_icon_y = (char *)((panel->plasmid_y + 5) << 16);
      plasmid_icon_x = panel->plasmid_x + 18;
      Sprite_SetPosition(plasmid_icon, plasmid_icon_x * 0x10000, (int)plasmid_icon_y);
      Sprite_Render(plasmid_icon, 0);
      break;
    case 1:
      TextDrawer_DrawText(GetApp()->game->text, " Incinerate!", panel->plasmid_x + panel->count_offset_x + 2,
                          panel->plasmid_y + panel->count_offset_y, 10, 0);
      level = GetApp()->game->level;
      icon_id = 27;
      goto draw_plasmid_icon;
    }
  }
  return 0;
}

int AmmoPanel_Init(AmmoPanel *panel) {
  int image_name;
  int name_parts[3];
  Quad *panel_sprite;
  int image_chars;
  Quad *icon_sprite;
  int icon_chars;
  App *app;
  App *app2;
  App *app3;

  panel_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  panel->panel_sprite = panel_sprite;
  String_CreateFromTextC((String *)&image_name, "dollers_adams_gb.png", NULL);
  VCALL(panel_sprite, QUAD_LOAD_TEXTURE)(panel_sprite, &image_name, 1);
  image_chars = image_name;
  FREE(image_chars);
  icon_sprite = (Quad *)Sprite_Create(NULL, GetApp()->game->engine);
  panel->icon_sprite = icon_sprite;
  image_name = 0;
  name_parts[1] = (int)"radio_msg_map_menu.png";
  name_parts[2] = 0;
  *name_parts = (int)"radio_msg_map_menu.png";
  String_AssignLimited((String *)&image_name, (ImageSource *)name_parts, 0);
  if (name_parts[2] != 0) {
    operator_delete_array(name_parts[1]);
  }
  VCALL(icon_sprite, QUAD_LOAD_TEXTURE)(icon_sprite, &image_name, 1);
  icon_chars = image_name;
  FREE(icon_chars);
  panel->x = 10;
  app = GetApp();
  panel->y = (signed char)(VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer) - 50);
  app2 = GetApp();
  panel->plasmid_x =
      (signed char)(VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) - 110);
  app3 = GetApp();
  panel->plasmid_y =
      (signed char)(VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) - 50);
  *name_parts = 0x2c0000;
  Sprite_SetSize(panel->panel_sprite, 0, 0, 0x780000, *name_parts);
  *name_parts = 0xee0000;
  Sprite_SetTextureRect(panel->panel_sprite, 0, 0xc20000, 0x780000, *name_parts);
  Sprite_SetPosition(panel->panel_sprite, panel->x * 0x10000, panel->y * 0x10000);
  panel->panel_sprite->is_blended = 1;
  panel->panel_sprite->blend_mode = 1;
  panel->icon_sprite->is_blended = 1;
  panel->icon_sprite->blend_mode = 1;
  panel->count_offset_x = 40;
  panel->count_offset_y = 12;
  panel->text_offset_x = 36;
  panel->text_offset_y = 24;
  return 0;
}

Quad *AmmoPanel_Destroy(AmmoPanel *panel, int free_memory) {
  Quad *result;
  Quad *icon;

  if (panel->panel_sprite != NULL) {
    VCALL(panel->panel_sprite, QUAD_DESTROY)(panel->panel_sprite, 1);
    panel->panel_sprite = NULL;
  }
  result = panel->icon_sprite;
  if (result != NULL) {
    icon = result;
    result = (Quad *)VCALL(icon, QUAD_DESTROY)(icon, 1);
    panel->icon_sprite = NULL;
  }
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)panel);
  }
  return result;
}

RenderContext *WeaponSlot_Draw(WeaponSlot *weapon) {
  App *app;

  app = GetApp();
  return (RenderContext *)VCALL(app->game->renderer, RENDERER_DRAW_MODEL)(app->game->renderer, weapon->model, 1);
}

int WheelSlot_Destroy(int slot, int free_memory) {
  int result;

  result = String_Destroy((String *)(slot + 12), 0);
  if (free_memory != 0) {
    return operator_delete(slot);
  }
  return result;
}
