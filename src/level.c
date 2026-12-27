// A level while it's played: loading it step by step, updating it and drawing it.

#include "bioshock.h"

LevelView *Level_Create(LevelView *level) {
  if (level == NULL) {
    level = (LevelView *)operator_new(732);
    if (level == NULL) {
      level = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    Array_Construct((int)&level->unknown_90, (int)&level->tip_zone_min_x, 12, (int)Vec3_Create);
    PtrList_Create((List20 *)&level->pending_sector_list);
    level->unknown_254 = (int)List14_methods;
    level->unknown_264 = 16;
    level->capacity = 0;
    level->pending_sectors = MALLOC(0);
    level->pending_sector_count = 0;
    PtrList_Create((List20 *)&level->props);
    level->is_part_finished = 0;
    Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
    level->load_step = 0;
    level->engine = GetApp()->game->engine;
    level->renderer = GetApp()->game->engine->renderer;
    level->coming_back = 0;
    level->hints = HintText_Create(NULL);
    level->unknown_154 = 0;
    level->unknown_1f4 = 1;
    level->unknown_158 = 0;
    level->unknown_16b = 0;
    level->countdown_icon = 0;
    level->frame = 0;
    level->trail_timer = -1;
    level->trail_source = NULL;
    if (level->unknown_26c != NULL) {
      VCALL(level->unknown_26c, OBJECT_DESTROY)(level->unknown_26c, 1);
      level->unknown_26c = NULL;
    }
    if (level->unknown_270 != NULL) {
      VCALL(level->unknown_270, OBJECT_DESTROY)(level->unknown_270, 1);
      level->unknown_270 = NULL;
    }
    level->unknown_26c = NULL;
    level->unknown_48 = 1;
    level->unknown_3c = 0;
    level->unknown_128 = 0;
    Level_CreateFadeQuad(level);
    level->is_download_debug_shown = 0;
    level->unknown_130 = 0;
    GetApp()->game->unknown_2e4 = 0;
  }
  return level;
}

void Level_CreateFadeQuad(LevelView *level) {
  Vec3 corner_top_left;
  Vec3 corner_bottom_left;
  Vec3 corner_top_right;
  Vec3 corner_bottom_right;
  int visible;
  App *app;
  int height;
  App *app2;

  level->fade_quad = Quad_Create(NULL, GetApp()->game->engine);
  corner_top_left.x = 0;
  corner_top_left.y = 0;
  corner_top_left.z = 0;
  corner_bottom_left.x = 0;
  corner_bottom_left.y = 0x1900000;
  corner_bottom_left.z = 0;
  corner_bottom_right.x = 0x1900000;
  corner_top_right.x = 0x1900000;
  corner_bottom_right.y = 0x1900000;
  corner_top_right.y = 0;
  corner_top_right.z = 0;
  corner_bottom_right.z = 0;
  level->fade_delta = 0;
  level->fade_step = 0;
  visible = 1;
  level->fade_alpha = 1;
  level->fade_position = Color_Create(NULL, 0, 0, 0, 0);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  Quad_SetScale(level->fade_quad,
                VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) * 0x10000,
                height * 0x10000, 0x10000);
  Quad_SetColour(level->fade_quad, 14268, 34374, 10377, 0x4f2c0 * level->fade_alpha / 1000);
  Quad_SetTranslation(level->fade_quad, 0, 0, 0);
  Quad_SetCorners(level->fade_quad, &corner_top_left, &corner_bottom_left, &corner_top_right, &corner_bottom_right);
  level->fade_quad->blend_mode = 1;
  level->fade_quad->is_blended = visible;
}

void Level_AddActiveEntity(LevelView *level, Entity *entity) {
  unsigned int count;
  unsigned int i;
  int *slot;

  count = level->props.count;
  for (i = 0; count > i; i++) {
    slot = (int *)&level->props.items[i];
    if (*slot == (int)entity) {
      return;
    }
  }
  entity->is_stunned = 1;
  EntityList_Append(&level->props, entity);
}

int Level_ApplySectorChanges(LevelView *level) {
  unsigned int i;
  UsedEntry *entry;
  UsedEntry *used_entry;
  int *slot;

  for (i = 0; *(unsigned int *)&level->pending_sector_count > i; i++) {
    level->is_sector_change_pending = 1;
    entry = (UsedEntry *)&level->pending_sectors[i];
    level->new_sector = entry->new_sector;
    level->unknown_148 = 1;
    used_entry = (UsedEntry *)&level->pending_sectors[i];
    used_entry->new_sector = NULL;
    slot = (int *)&level->pending_sector_list.items[i];
    *slot = 0;
  }
  level->pending_sector_list.count = 0;
  level->pending_sector_count = 0;
  return 0;
}

// Switches on whatever a tonic does, on the player, a plasmid or the wrench.
BrewHelpers *Level_ApplyTonic(LevelView2 *level, unsigned int tonic) {
  BrewHelpers *helpers;
  BrewHelpers *twenty_second_player;
  BrewHelpers *plasmid;
  BrewHelpers *twelfth_player;
  App *app;
  BrewHelpers *tenth_player;
  BrewHelpers *ninth_player;
  BrewHelpers *eighth_player;
  BrewHelpers *seventh_player;
  BrewHelpers *sixth_player;
  BrewHelpers *fifth_player;
  BrewHelpers *fourth_player;
  App *app2;
  BrewHelpers *second_player;

  helpers = GET_HELPER();
  switch (tonic) {
  default:
    return helpers;
  case 17:
    plasmid = helpers->GetAppInstance()->game->level->player->electrobolt;
    break;
  case 18:
    plasmid = helpers->GetAppInstance()->game->level->player->incinerate;
    break;
  case 19:
    plasmid = helpers->GetAppInstance()->game->level->player->telekinesis;
    break;
  case 2:
    second_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    second_player->lockmem = (Function)1;
    return second_player;
  case 3:
    app2 = helpers->GetAppInstance();
    return (BrewHelpers *)VCALL(app2->game->level->player->wrench, WEAPON_USE_AMMO)(app2->game->level->player->wrench,
                                                                                    3);
  case 4:
    fourth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    fourth_player->getlasterror = (Function)1;
    return fourth_player;
  case 22:
    twenty_second_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    twenty_second_player->wgs84_to_degrees = (Function)1;
    return twenty_second_player;
  case 5:
    fifth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    fifth_player->aee_IsBadPtr = (Function)1;
    return fifth_player;
  case 6:
    sixth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    sixth_player->strtod = (Function)1;
    return sixth_player;
  case 7:
    seventh_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    seventh_player->dumpheap = (Function)1;
    return seventh_player;
  case 8:
    eighth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    eighth_player->unlockmem = (Function)1;
    return eighth_player;
  case 9:
    ninth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    ninth_player->dbgevent = (Function)1;
    return ninth_player;
  case 10:
    tenth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    tenth_player->sleep = (Function)1;
    return tenth_player;
  case 11:
    app = helpers->GetAppInstance();
    return (BrewHelpers *)VCALL(app->game->level->player->wrench, WEAPON_USE_AMMO)(app->game->level->player->wrench,
                                                                                   11);
  case 12:
    twelfth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    twelfth_player->f_calc = (Function)1;
    return twelfth_player;
  case 0:
  case 1:
  case 13:
  case 14:
  case 15:
  case 16:
  case 20:
  case 21:
    return helpers;
  }
  AT(unsigned char, plasmid, 86) = 1;
  return plasmid;
}

void Level_ChangeState(LevelView *level, int state, int timer) {
  BrewHelpers *helpers;
  Function handler;

  GetApp();
  if (level->state == 18) {
    if (level->previous_state != 34 && level->previous_state != 16 && state != 5 && state != 19) {
      if (level->previous_state == 30) {
        if (state != 30) {
          if (GetApp()->game->state != 0) {
            return;
          }
        } else {
          goto finish_fade;
        }
      }
      if (level->previous_state == 17 && state != 17) {
        return;
      }
    } else {
      return;
    }
  }
finish_fade:;
  Level_FinishFade(level, state);
  helpers = (BrewHelpers *)level->player;
  if (helpers != NULL) {
    handler = helpers->wwritelongex;
    if (handler != NULL) {
      switch (state) {
      case 10:
      case 14:
      case 15:
      case 18:
      case 21:
        goto apply;
      default:
        return;
      }
    }
  }
apply:;
  if (level->state != state) {
    if (level->state == 5 || level->state == 19) {
      level->state = 35;
    }
    *(signed char *)&level->previous_state = *(signed char *)&level->state;
    level->saved_state_timer = level->state_timer;
  }
  if ((level->previous_state == 5 || level->previous_state == 19) && AT(int, helpers, 712) != 0) {
    Player_SetUseTarget((PlayerView20 *)helpers, 0, (UseTarget *)AT(int, helpers, 712));
  }
  level->state = (signed char)state;
  level->state_timer = timer;
}

// Probes around an entity's feet for ground and tells it whether to stand or fall.
void Level_CheckEntityFloor(LevelView *level, EntityView2 *entity) {
  Vec3 facing;
  Vec3 facing_copy;
  Vec3 bottom;
  Vec3 top;
  Vec3 bottom_start;
  Vec3 top_start;
  Vec3 *facing_vector;
  char *hit;
  int ahead_x;
  int ahead_z;
  int back_x;
  int back_z;
  int facing_z;
  int dispatcher;
  int message;
  EntityView2 *located_entity;

  facing_vector = entity->facing_vector;
  bottom.x = facing_vector->x;
  bottom.y = facing_vector->y;
  bottom.z = facing_vector->z;
  Vec3_Copy(&facing, &bottom);
  Entity_GetFacing(&bottom, (Entity *)entity);
  Vec3_Copy(&facing_copy, &bottom);
  located_entity = entity;
  VCALL(located_entity, ENTITY_GET_POSITION)(&bottom, located_entity);
  top.x = bottom.x;
  top.y = bottom.y;
  top.z = bottom.z;
  top.y += entity->unknown_90;
  if (entity->unknown_4 == 0 && *(unsigned int *)&GetApp()->game->water_sectors.count >= 1) {
    if (GetApp()->game->level_number == 0) {
      if (STRCMP((*GetApp()->game->water_sectors.items)->name, "01_welcome_to_rapture_a_sector05") != 0 &&
          entity->unknown_90 == 0x30000) {
        top.y += 0x80000;
      }
    } else if (entity->unknown_90 == 0x30000) {
      top.y += 0x80000;
    }
  }
  bottom.y = entity->unknown_9c - 0x50000;
  Vec3_Copy(&bottom_start, &bottom);
  Vec3_Copy(&top_start, &top);
  hit = CollisionWorld_TraceGround(level->collision, &top, &bottom, entity);
  if (*hit == 0) {
    ahead_x = (facing.x >> 6) * 2048 >> 10;
    top.x += ahead_x * 64;
    ahead_z = (facing.z >> 6) * 2048 >> 10;
    top.z += ahead_z * 64;
    bottom.x += ahead_x * 64;
    bottom.z += ahead_z * 64;
    hit = CollisionWorld_TraceGround(level->collision, &top, &bottom, entity);
    if (*hit == 0) {
      back_x = (-facing.x >> 6) * 4096 >> 10;
      top.x += back_x * 64;
      back_z = (-facing.z >> 6) * 4096 >> 10;
      top.z += back_z * 64;
      bottom.x += back_x * 64;
      bottom.z += back_z * 64;
      hit = CollisionWorld_TraceGround(level->collision, &top, &bottom, entity);
      if (*hit == 0) {
        Vec3_Copy(&top, &top_start);
        top.x += ((facing_copy.x >> 6) * 2048 >> 10) * 64;
        top.z += ((facing_copy.z >> 6) * 2048 >> 10) * 64;
        Vec3_Copy(&bottom, &bottom_start);
        facing_z = facing_copy.z;
        bottom.x += ((facing_copy.x >> 6) * 2048 >> 10) * 64;
        bottom.z += ((facing_z >> 6) * 2048 >> 10) * 64;
        hit = CollisionWorld_TraceGround(level->collision, &top, &bottom, entity);
        if (*hit == 0) {
          hit = NULL;
          message = 3;
          dispatcher = GetApp()->game->dispatcher;
        } else {
          dispatcher = GetApp()->game->dispatcher;
          message = 1;
        }
      } else {
        dispatcher = GetApp()->game->dispatcher;
        message = 1;
      }
    } else {
      dispatcher = GetApp()->game->dispatcher;
      message = 1;
    }
  } else {
    dispatcher = GetApp()->game->dispatcher;
    message = 1;
  }
  SendEntityEvent(dispatcher, (Entity *)entity, (Entity *)entity, 0, message, hit);
}

// Casts rays along an entity's step and reports what it bumps into.
void Level_CheckEntityMove(LevelView *level, Entity *entity) {
  Vec3 from;
  Vec3 to;
  Vec3 facing;
  Vec3 movement;
  int side_x;
  int side_z;
  TraceHit *hit;
  int angle;
  int from_z;
  int back_x;
  int back_z;
  int to_z;
  int right_x;
  int old_z;
  int right_z;
  int other_z;
  int ahead_x;
  int ahead_z;
  int far_z;
  int left_x;
  int left_z;
  int dispatcher;
  Entity *receiver;
  Entity *located_entity;

  level->unknown_3c = 0;
  level->unknown_44 = 0;
  from.x = entity->previous_position;
  from.y = entity->unknown_4c;
  from.z = entity->unknown_50;
  located_entity = entity;
  VCALL(located_entity, ENTITY_GET_POSITION)(&to, located_entity);
  Entity_GetFacing(&facing, entity);
  side_x = entity->right->x;
  side_z = entity->right->z;
  Vec3_Subtract(&movement, &to, &from);
  Vec3_Normalize(&movement);
  to.x += ((to.x - from.x) * 16 >> 10) * 64;
  to.z += ((to.z - from.z) * 16 >> 10) * 64;
  level->unknown_40 = 0;
  hit = CollisionWorld_TraceMovement(level->collision, &from, &to, entity, NULL);
  if (hit->kind == 0 || hit->kind == 3) {
    from.y = (int)entity->height / 3 + from.y;
    to.y = (int)entity->height / 3 + to.y;
    level->unknown_40 = 1;
    hit = CollisionWorld_TraceMovement(level->collision, &from, &to, entity, NULL);
    if (hit->kind == 0 || hit->kind == 3) {
      angle = (int)Vec3_Dot(&facing, &movement);
      if (angle > 64 || angle < -64) {
        right_x = (side_x >> 6) * 512 >> 10;
        old_z = from.z;
        from.x += right_x * 64;
        right_z = (side_z >> 6) * 512 >> 10;
        from.z = old_z + right_z * 64;
        to.x += right_x * 64;
        to_z = to.z + right_z * 64;
      } else {
        from_z = from.z;
        back_x = (facing.x >> 6) * 512 >> 10;
        from.x -= back_x * 64;
        back_z = (facing.z >> 6) * 512 >> 10;
        from.z = from_z - back_z * 64;
        to.x -= back_x * 64;
        to_z = to.z - back_z * 64;
      }
      to.z = to_z;
      from.y = (int)entity->height / 3 + from.y;
      to.y = (int)entity->height / 3 + to.y;
      level->unknown_40 = 2;
      hit = CollisionWorld_TraceMovement(level->collision, &from, &to, entity, NULL);
      if (hit->kind == 0 || hit->kind == 3) {
        if (angle > 64 || angle < -64) {
          left_x = (side_x >> 6) * 1024 >> 10;
          from.x -= left_x * 64;
          left_z = (side_z >> 6) * 1024 >> 10;
          from.z -= left_z * 64;
          to.x -= left_x * 64;
          far_z = to.z - left_z * 64;
        } else {
          other_z = from.z;
          ahead_x = (facing.x >> 6) * 1024 >> 10;
          from.x += ahead_x * 64;
          ahead_z = (facing.z >> 6) * 1024 >> 10;
          from.z = other_z + ahead_z * 64;
          to.x += ahead_x * 64;
          far_z = to.z + ahead_z * 64;
        }
        to.z = far_z;
        from.y = (int)entity->height / 3 + from.y;
        to.y = (int)entity->height / 3 + to.y;
        level->unknown_40 = 3;
        hit = CollisionWorld_TraceMovement(level->collision, &from, &to, entity, NULL);
      }
    }
  }
  if (entity->type == 0) {
    Camera_SetForward(entity->camera, facing.x, facing.y, facing.z);
    Camera_UpdateAxes(entity->camera, 1);
  }
  if (hit->kind == 1) {
    dispatcher = GetApp()->game->dispatcher;
    receiver = entity;
  } else {
    if (hit->kind != 2) {
      return;
    }
    dispatcher = GetApp()->game->dispatcher;
    receiver = hit->entity;
    hit = NULL;
  }
  SendEntityEvent(dispatcher, receiver, entity, 0, 2, (char *)hit);
}

int Level_DeactivateByName(LevelView *level, String *name) {
  int name_copy;
  int count;
  int index;
  int missed_data;
  int result;
  FoundEntry *entry;
  FoundEntry *found_entry;
  int found_data;

  String_CopyConstruct((String *)&name_copy, name);
  count = level->count;
  index = 0;
  while (index < count) {
    entry = (FoundEntry *)&level->threat[index];
    if (String_Equals((String *)((int)entry->threat + 40), (String *)&name_copy) == 0) {
      index++;
      continue;
    }
  next_step:;
    found_entry = (FoundEntry *)&level->threat[index];
    result = 1;
    AT(int, found_entry->threat, 20) = 0;
    found_data = name_copy;
    FREE(found_data);
    return result;
  }
  if (!1) {
    goto next_step;
  }
  missed_data = name_copy;
  result = 0;
  FREE(missed_data);
  return result;
}

// Draws the world, skipping whatever is outside the view.
int Level_Draw(LevelView *level) {
  LateIndices late_indices;
  int sphere[5];
  int position[3];
  BrewHelpers *helpers;
  unsigned int late_count;
  int i;
  unsigned int j;
  unsigned int k;
  int plasmid_index;
  unsigned int m;
  unsigned char late_index;
  EntityEntry *late_entry;
  ObjectSlot *object_slot;
  ObjectMethods *object_methods;
  int draw_offset;
  Group *sector;
  EntityEntry *entry;
  Entity *entity;
  unsigned char type;
  int y;
  int z;
  Planes *frustum;
  int plane;
  int distance;
  int radius;
  int visibility;
  int is_at_origin;
  Entity *located_entity;
  Entity *drawn_entity;

  switch (*(signed char *)&level->state) {
  default:
    helpers = (BrewHelpers *)level->player;
    if (helpers == NULL || Level_IsWorldVisible(level) == 0) {
      return 0;
    }
    if (level->pause_menu->shown_page != 0) {
      return 1;
    }
    switch (level->player->active_hand) {
    case 2:
      if (level->player->plasmid_index == 0) {
        break;
      }
    case 1:
      Renderer_SetEffectMode(7);
      VCALL(level->player, ENTITY_RENDER)(level->player);
      Renderer_SetEffectMode(0);
      break;
    }
    late_count = 0;
    sphere[4] = GetApp()->game->pending_sector_list.count & 255;
    Renderer_SetEffectMode(4);
    for (i = 0; (unsigned int)i < (unsigned int)sphere[4]; i = (unsigned int)i + 1 & 255) {
      entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[(unsigned int)i];
      entity = entry->entity;
      if (entity->is_solid != 0) {
        located_entity = entity;
        VCALL(located_entity, ENTITY_GET_POSITION)(position, located_entity);
        Vec3_Copy((Vec3 *)sphere, (Vec3 *)position);
        sphere[3] = entity->radius;
        type = *(signed char *)&entity->type;
        if (entity->is_defeated == 0) {
          is_at_origin = 0;
          if (entity->position->x == 0) {
            y = entity->position->y;
            if (y == 0) {
              z = entity->position->z;
              if (z != 0) {
                goto check_visibility;
              }
            } else {
              goto check_visibility;
            }
          } else {
            goto check_visibility;
          }
        }
        is_at_origin = 1;
      check_visibility:;
        if (entity->is_active != 0 && (level->draw_mode == 0 || level->draw_mode == 2)) {
          plane = 0;
          frustum = GetApp()->game->engine->camera->planes;
          do {
            distance = Plane_DistanceToPoint((Plane *)&frustum->unknown_0[plane + 2], (Point8 *)sphere);
            if (-sphere[3] > distance) {
              visibility = 0;
            draw_if_visible:;
              if (visibility != 0) {
                visibility = 1;
              }
              if ((visibility | is_at_origin) != 0) {
                if (type == 5) {
                  *(unsigned char *)((int)&late_indices + late_count) = (signed char)(unsigned int)i;
                  late_count = (late_count + 1) & 255;
                  drawn_entity = entity;
                  VCALL(drawn_entity, ENTITY_RENDER)(drawn_entity);
                } else if (type != 0 && type != 20) {
                  drawn_entity = entity;
                  VCALL(drawn_entity, ENTITY_RENDER)(drawn_entity);
                }
              }
              goto next_entity;
            }
            radius = sphere[3];
            if (distance < 0) {
              distance = -distance;
            }
            if (distance >= radius) {
              plane++;
              continue;
            }
            visibility = 1;
            goto draw_if_visible;
          } while (plane < 6);
          visibility = 2;
          goto draw_if_visible;
        }
      }
    next_entity:;
    }
    Renderer_SetEffectMode(0);
    VCALL(level->renderer, RENDERER_DRAW_NODE)(level->renderer);
    Renderer_SetEffectMode(0);
    for (j = 0; *(unsigned int *)&GetApp()->game->water_sectors.count > j; j = (j + 1) & 255) {
      sector = (Group *)&GetApp()->game->water_sectors.items[j];
      Area_UpdateVisibleEntities(sector->area);
    }
    for (k = 0; *(unsigned int *)&level->props.count > k; k = (k + 1) & 255) {
      object_slot = (ObjectSlot *)&level->props.items[k];
      if (object_slot->unknown_0->unknown_74 != 0) {
        object_methods = object_slot->unknown_0->object_methods;
        draw_offset = object_methods->draw_offset;
        ((Function)(draw_offset + (int)object_methods))(object_slot->unknown_0);
      }
    }
    Renderer_SetEffectMode(0);
    if (level->player->active_hand == 2) {
      plasmid_index = level->player->plasmid_index;
      if (plasmid_index == 0) {
        Renderer_SetEffectMode(7);
        VCALL(level->player, ENTITY_RENDER)(level->player);
        Renderer_SetEffectMode(0);
      }
    }
    Hud_Render((BrewHelpers *)level->player);
    Effects_UpdateAndRender(level->effects);
    if (late_count != 0) {
      for (m = 0; m < late_count; m = (m + 1) & 255) {
        late_index = *(signed char *)((int)&late_indices + m);
        late_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[late_index];
        Screen_DrawBackground((Screen3 *)late_entry->entity, late_index);
      }
    }
    Checkpoints_Render(level->checkpoints, 0);
  case 21:
  case 25:
  case 26:
  case 27:
  case 28:
  case 29:
    break;
  }
  return 0;
}

int Level_DrawDownloadDebug(LevelView *level, int unused) {
  char name[16];
  char number[8];
  int path_parts[2];
  int style[3];
  TextDrawer *required_title_drawer;
  int required_index;
  TextDrawer *available_title_drawer;
  int available_index;
  TextDrawer *loaded_title_drawer;
  int loaded_index;
  ResourceManager *resources;
  int is_loaded;
  int old_path;
  int loaded_count;
  int is_shown;
  TextDrawer *loaded_drawer;
  int available_count;
  TextDrawer *available_drawer;
  int required_count;
  TextDrawer *required_drawer;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  if (level->is_download_debug_shown != 0) {
    required_title_drawer = GetApp()->game->text;
    *style = 14;
    style[1] = 1;
    TextDrawer_DrawText(required_title_drawer, "Dat Required", 0, 20, *style, style[1]);
  }
  required_index = 1;
  required_count = 0;
  for (;;) {
    GetApp();
    if (required_index >= 8) {
      break;
    }
    GetApp();
    if (*(unsigned char *)((int)GetApp()->game->downloads + required_index + 60) == 2) {
      required_count = (required_count + 1) & 255;
      SPRINTF(number, "%d", required_index);
      STRCPY(name, "bio");
      STRCAT(name, number);
      if (level->is_download_debug_shown != 0) {
        required_drawer = GetApp()->game->text;
        *style = 10;
        style[1] = 1;
        TextDrawer_DrawText(required_drawer, name, 0, required_count * 10 + 40, *style, style[1]);
      }
    }
    required_index = (short)(required_index + 1);
  }
  if (level->is_download_debug_shown != 0) {
    available_title_drawer = GetApp()->game->text;
    *style = 14;
    style[1] = 1;
    TextDrawer_DrawText(available_title_drawer, "Dat Available", 0, 100, *style, style[1]);
  }
  available_index = 1;
  available_count = 0;
  for (;;) {
    GetApp();
    if (available_index >= 8) {
      break;
    }
    GetApp();
    if (*(unsigned char *)((int)GetApp()->game->downloads + available_index + 60) == 1) {
      available_count = (available_count + 1) & 255;
      SPRINTF(number, "%d", available_index);
      STRCPY(name, "bio");
      STRCAT(name, number);
      if (level->is_download_debug_shown != 0) {
        available_drawer = GetApp()->game->text;
        *style = 10;
        style[1] = 1;
        TextDrawer_DrawText(available_drawer, name, 0, available_count * 10 + 110, *style, style[1]);
      }
    }
    available_index = (short)(available_index + 1);
  }
  if (level->is_download_debug_shown != 0) {
    loaded_title_drawer = GetApp()->game->text;
    *style = 14;
    style[1] = 1;
    TextDrawer_DrawText(loaded_title_drawer, "Dat Loaded", 0, 180, *style, style[1]);
  }
  loaded_index = 1;
  loaded_count = 0;
  for (;;) {
    GetApp();
    if (loaded_index >= 8) {
      break;
    }
    SPRINTF(number, "%d.dat", loaded_index);
    STRCPY(name, "bio");
    STRCAT(name, number);
    resources = GetApp()->game->resources;
    path_parts[1] = (int)name;
    *path_parts = 0;
    style[1] = (int)name;
    style[2] = 0;
    *style = (int)name;
    String_AssignLimited((String *)path_parts, (ImageSource *)style, 0);
    if (style[2] != 0) {
      operator_delete_array(style[1]);
    }
    is_loaded = ResourceManager_IsArchiveOpen(resources, (BoundingBox *)path_parts);
    old_path = *path_parts;
    FREE(old_path);
    if (is_loaded != 0) {
      loaded_count = (loaded_count + 1) & 255;
      is_shown = level->is_download_debug_shown;
      if (is_shown != 0) {
        loaded_drawer = GetApp()->game->text;
        *style = 10;
        style[1] = 1;
        TextDrawer_DrawText(loaded_drawer, name, 0, loaded_count * 10 + 190, *style, style[1]);
      }
    }
    loaded_index = (short)(loaded_index + 1);
  }
  DownloadManager_Draw(GetApp()->game->downloads);
  return 1;
}

int Level_DrawDownloadFailed(LevelView *level, int unused) {
  App *app;
  int height;
  App *app2;
  int title_x;
  App *app3;
  int retry_y;
  App *app4;
  int retry_x;
  App *app5;
  int ok_height;
  App *app6;
  int ok_x;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  title_x = (VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Download Failed!", title_x, height >> 1, 14, 1);
  if (GetApp()->game->downloads->had_bad_file == 1) {
    app3 = GetApp();
    retry_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) + 40;
    app4 = GetApp();
    retry_x = (VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1) + 125;
    TextDrawer_DrawText(GetApp()->game->text, "Re Try Later!", retry_x, retry_y, 14, 1);
  }
  app5 = GetApp();
  ok_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  ok_x = (VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1) + 125;
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", ok_x, ok_height - 20, 10, 1);
  return 1;
}

int Level_DrawDownloadPrompt(LevelView *level, int unused) {
  char text[100];
  App *app;
  int height;
  App *app2;
  int width;
  int y1;
  App *app3;
  int width1;
  int y2;
  App *app4;
  int width2;
  int y3;
  App *app5;
  App *app6;
  int width3;
  int y4;
  App *app7;
  int width4;
  int y5;
  App *app8;
  int width5;
  int y6;
  App *app9;
  int width6;
  int download_y;
  BrewHelpers *helpers;
  App *app10;
  int download_x;
  TextDrawer *download_drawer;
  App *app11;
  int download_colour;
  int cancel_y;
  BrewHelpers *helpers2;
  App *app12;
  int cancel_x;
  TextDrawer *cancel_drawer;
  App *app13;
  int cancel_colour;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Level Download", width >> 1, height - 250, 14, 1);
  y1 = 75;
  app3 = GetApp();
  width1 = VCALL(app3->game->engine->renderer, RENDERER_GET_WIDTH)(app3->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "This game requires you to download", width1 >> 1, y1, 10, 1);
  y2 = 90;
  app4 = GetApp();
  width2 = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "the next level Over-The-Air.", width2 >> 1, y2, 10, 1);
  y3 = 105;
  DownloadManager_CountMissingBytes(GetApp()->game->downloads);
  app5 = GetApp();
  SPRINTF(
      text, "Data size is %d KB.",
      (int)(app5->game->downloads->bytes_needed + ((unsigned int)(app5->game->downloads->bytes_needed >> 31) >> 22)) >>
          10);
  app6 = GetApp();
  width3 = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, text, width3 >> 1, y3, 10, 1);
  y4 = 120;
  app7 = GetApp();
  width4 = VCALL(app7->game->engine->renderer, RENDERER_GET_WIDTH)(app7->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Please note: Standard airtime charges,", width4 >> 1, y4, 10, 1);
  y5 = 135;
  app8 = GetApp();
  width5 = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "as per pricedata plan, are applicable for", width5 >> 1, y5, 10, 1);
  y6 = 150;
  app9 = GetApp();
  width6 = VCALL(app9->game->engine->renderer, RENDERER_GET_WIDTH)(app9->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "data thus transferred.", width6 >> 1, y6, 10, 1);
  download_y = 180;
  helpers = GET_HELPER();
  if (level->is_first_choice == 1) {
    app10 = helpers->GetAppInstance();
    download_x = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer) >> 1;
    download_colour = 13;
    download_drawer = GetApp()->game->text;
  } else {
    app11 = helpers->GetAppInstance();
    download_x = VCALL(app11->game->engine->renderer, RENDERER_GET_WIDTH)(app11->game->engine->renderer) >> 1;
    download_drawer = GetApp()->game->text;
    download_colour = 14;
  }
  TextDrawer_DrawText(download_drawer, "Download", download_x, download_y, download_colour, 1);
  cancel_y = 210;
  helpers2 = GET_HELPER();
  if (level->is_second_choice == 1) {
    app12 = helpers2->GetAppInstance();
    cancel_x = VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer) >> 1;
    cancel_colour = 13;
    cancel_drawer = GetApp()->game->text;
  } else {
    app13 = helpers2->GetAppInstance();
    cancel_x = VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer) >> 1;
    cancel_drawer = GetApp()->game->text;
    cancel_colour = 14;
  }
  TextDrawer_DrawText(cancel_drawer, "Cancel", cancel_x, cancel_y, cancel_colour, 1);
  return 1;
}

int Level_DrawFreeSpaceScreen(LevelView *level, int unused) {
  App *app;
  int height;
  App *app2;
  int width;
  BrewHelpers *helpers;
  App *app3;
  int delete_y;
  App *app4;
  int delete_x;
  TextDrawer *delete_drawer;
  App *app5;
  App *app6;
  int delete_colour;
  BrewHelpers *helpers2;
  App *app7;
  int exit_y;
  App *app8;
  int exit_width;
  App *app9;
  int create_y;
  App *app10;
  int create_x;
  App *app11;
  App *app12;
  int exit_y_off;
  App *app13;
  int exit_width_off;
  App *app14;
  App *app15;
  TextDrawer *create_drawer;
  App *app16;
  int only_exit_y;
  App *app17;
  int only_exit_width;
  App *app18;
  App *app19;
  int create_colour;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  height = VCALL(app->game->engine->renderer, RENDERER_GET_HEIGHT)(app->game->engine->renderer);
  app2 = GetApp();
  width = VCALL(app2->game->engine->renderer, RENDERER_GET_WIDTH)(app2->game->engine->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Level Download", width >> 1, height - 250, 14, 1);
  if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
    helpers = GET_HELPER();
    if (level->is_first_choice == 1) {
      app3 = helpers->GetAppInstance();
      delete_y = (VCALL(app3->game->engine->renderer, RENDERER_GET_HEIGHT)(app3->game->engine->renderer) >> 1) - 15;
      app4 = GetApp();
      delete_x = VCALL(app4->game->engine->renderer, RENDERER_GET_WIDTH)(app4->game->engine->renderer) >> 1;
      delete_colour = 13;
      delete_drawer = GetApp()->game->text;
    } else {
      app5 = helpers->GetAppInstance();
      delete_y = (VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer) >> 1) - 15;
      app6 = GetApp();
      delete_x = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer) >> 1;
      delete_drawer = GetApp()->game->text;
      delete_colour = 14;
    }
    TextDrawer_DrawText(delete_drawer, "Delete previous level and download", delete_x, delete_y, delete_colour, 1);
    helpers2 = GET_HELPER();
    if (level->is_second_choice == 1) {
      app7 = helpers2->GetAppInstance();
      exit_y = (VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer) >> 1) + 15;
      app8 = GetApp();
      exit_width = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "Exit game and manually", exit_width >> 1, exit_y, 13, 1);
      app9 = GetApp();
      create_y = (VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer) >> 1) + 30;
      app10 = GetApp();
      create_x = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer) >> 1;
      app11 = GetApp();
      create_drawer = app11->game->text;
      create_colour = 13;
    } else {
      app12 = helpers2->GetAppInstance();
      exit_y_off = (VCALL(app12->game->engine->renderer, RENDERER_GET_HEIGHT)(app12->game->engine->renderer) >> 1) + 15;
      app13 = GetApp();
      exit_width_off = VCALL(app13->game->engine->renderer, RENDERER_GET_WIDTH)(app13->game->engine->renderer);
      TextDrawer_DrawText(GetApp()->game->text, "Exit game and manually", exit_width_off >> 1, exit_y_off, 14, 1);
      app14 = GetApp();
      create_y = (VCALL(app14->game->engine->renderer, RENDERER_GET_HEIGHT)(app14->game->engine->renderer) >> 1) + 30;
      app15 = GetApp();
      create_x = VCALL(app15->game->engine->renderer, RENDERER_GET_WIDTH)(app15->game->engine->renderer) >> 1;
      create_colour = 14;
      create_drawer = GetApp()->game->text;
    }
  } else {
    app16 = GetApp();
    only_exit_y = (VCALL(app16->game->engine->renderer, RENDERER_GET_HEIGHT)(app16->game->engine->renderer) >> 1) + 15;
    app17 = GetApp();
    only_exit_width = VCALL(app17->game->engine->renderer, RENDERER_GET_WIDTH)(app17->game->engine->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Exit game and manually", only_exit_width >> 1, only_exit_y, 13, 1);
    app18 = GetApp();
    create_y = (VCALL(app18->game->engine->renderer, RENDERER_GET_HEIGHT)(app18->game->engine->renderer) >> 1) + 30;
    app19 = GetApp();
    create_x = VCALL(app19->game->engine->renderer, RENDERER_GET_WIDTH)(app19->game->engine->renderer) >> 1;
    app11 = GetApp();
    create_drawer = app11->game->text;
    create_colour = 13;
  }
  TextDrawer_DrawText(create_drawer, "create space on phone", create_x, create_y, create_colour, 1);
  return 1;
}

int Level_DrawNoWeaponScreen(LevelView *level) {
  App *app;
  int height;
  App *app2;
  int second_y;
  App *app3;
  int ok_height;

  Sprite_Render(level->overlay, 0);
  app = GetApp();
  height = VCALL(app->game->renderer, RENDERER_GET_HEIGHT)(app->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "You do not have any weapons", 10, height >> 1, 10, 1);
  app2 = GetApp();
  second_y = (VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer) >> 1) + 15;
  TextDrawer_DrawText(GetApp()->game->text, "equipped currently.", 10, second_y, 10, 1);
  app3 = GetApp();
  ok_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, ok_height - 20, 10, 1);
  return 1;
}

int Level_DrawOverlay(LevelView *level) {
  int entity_count;
  unsigned int index;
  EntityEntry *active_entry;
  EntityEntry *visible_entry;
  EntityEntry *type_entry;
  EntityEntry *draw_entry;

  if (Level_DrawState(level) != 0) {
    return 0;
  }
  Level_UpdatePhotograph((LevelView3 *)level);
  LootWindow_DrawStatusPanel(level->loot_window);
  LootWindow_DrawDollarCounter(level->loot_window);
  LootWindow_DrawAdamCounter(level->loot_window);
  PickupMessages_Draw(level->messages);
  AmmoPanel_Draw(level->player->ammo_panel);
  TutorialBox_DrawOverlay(level->tutorial);
  HintText_Draw(level->hints);
  index = 0;
  entity_count = GetApp()->game->pending_sector_list.count;
  for (; index < (unsigned int)(entity_count & 255); index = (index + 1) & 255) {
    active_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
    if (active_entry->entity->is_solid != 0) {
      visible_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
      if (visible_entry->entity->is_active != 0) {
        type_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
        if (type_entry->entity->type == 20) {
          draw_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
          VCALL(draw_entry->entity, ENTITY_RENDER)(draw_entry->entity);
        }
      }
    }
  }
  Checkpoints_Render(level->checkpoints, 1);
  return 0;
}

int Level_DrawReviveScreen(LevelView *level) {
  App *app;
  App *app2;
  int height;
  App *app3;
  int second_y;
  App *app4;
  int ok_height;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  Sprite_Render(level->overlay, 0);
  app2 = GetApp();
  height = VCALL(app2->game->renderer, RENDERER_GET_HEIGHT)(app2->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "You are being REVIVED at a", 10, height >> 1, 10, 1);
  app3 = GetApp();
  second_y = (VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer) >> 1) + 15;
  TextDrawer_DrawText(GetApp()->game->text, "Vita-Chamber", 10, second_y, 10, 1);
  app4 = GetApp();
  ok_height = VCALL(app4->game->renderer, RENDERER_GET_HEIGHT)(app4->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, ok_height - 20, 10, 1);
  return 0;
}

// Says how much room the next level needs and lets the player delete older ones to make it.
int Level_DrawSpaceRequired(LevelView *level, int unused) {
  Request request;
  int sizes[2];
  int name_list_end;
  int last_name;
  int names[1];
  int name_list;
  char text[84];
  char line[12];
  int scratch;
  App *app;
  int free_space;
  int found_size;
  unsigned int name_index;
  int old_name;
  int pair;
  unsigned int name_count;
  int old_first;
  int old_second;
  int old_bounty;
  int old_medical;
  int old_welcome;
  unsigned int i;
  Request *choice;
  App *app2;
  unsigned int j;
  BoundingBox *file_name;
  App *app3;
  App *app4;
  int space_left;
  int space_short;
  App *app5;
  int required_height;
  App *app6;
  int required_width;
  TextDrawer *required_drawer;
  App *app7;
  int more_height;
  App *app8;
  int more_width;
  TextDrawer *more_drawer;
  BrewHelpers *helpers;
  App *app9;
  int menu_y;
  App *app10;
  int menu_x;
  TextDrawer *menu_drawer;
  App *app11;
  App *app12;
  int menu_colour;
  BrewHelpers *helpers2;
  App *app13;
  int exit_y;
  App *app14;
  int exit_width;
  TextDrawer *exit_drawer;
  App *app15;
  int create_y;
  App *app16;
  int create_x;
  TextDrawer *create_drawer;
  App *app17;
  int other_exit_y;
  App *app18;
  int other_exit_width;
  TextDrawer *other_exit_drawer;
  App *app19;
  App *app20;
  int create_colour;
  App *app21;
  int file;
  App *app22;
  App *app23;
  unsigned short key_number;

  Sprite_Render(GetApp()->game->screens->pause_background, 0);
  app = GetApp();
  free_space = VCALL(app->game->engine->files, FILE_GET_POSITION)(app->game->engine->files);
  key_number = 1;
  GetApp()->game->downloads->free_space = free_space;
  memcpy(&request, download_request_defaults, 14);
  sizes[1] = GetApp()->game->level_number & 255;
  *sizes = Level_GetDownloadSize(level);
  request.position = (Position9 *)sizes;
  request.coder = (BoundingBox *)&last_name;
  request.name_list_end = (int)&name_list_end;
  request.name_list = (int)&name_list;
  pair = 0;
  do {
    Array_Construct((int)names, (int)request.position, 4, (int)Pointer_Create);
    memcpy(line, download_title_defaults, 100);
    found_size = 0;
    name_index = 0;
    do {
      String_Create2((String *)&scratch, (char *)download_name_format, NULL);
      String_Assign((BoundingBox *)&names[name_index], &scratch);
      old_name = scratch;
      FREE(old_name);
      name_index = (name_index + 1) & 255;
    } while (name_index < 3);
    name_count = 0;
    if (sizes[1] != pair) {
      switch (pair) {
      default:
        name_count = 0;
        break;
      case 0:
      case 1:
        name_count = 1;
        String_CreateFromTextCopy((String *)&scratch, "bio2.dat", NULL);
        String_Assign((BoundingBox *)names, &scratch);
        old_welcome = scratch;
        FREE(old_welcome);
        SPRINTF(line, "WELCOME TO RAPTURE");
        break;
      case 2:
      case 3:
        name_count = 1;
        String_CreateFromTextCopy((String *)&scratch, "bio4.dat", NULL);
        String_Assign((BoundingBox *)names, &scratch);
        old_medical = scratch;
        FREE(old_medical);
        SPRINTF(line, "MEDICAL PAVILION");
        break;
      case 4:
      case 5:
        name_count = 1;
        String_CreateFromTextCopy((String *)&scratch, "bio6.dat", NULL);
        String_Assign((BoundingBox *)names, &scratch);
        old_bounty = scratch;
        FREE(old_bounty);
        SPRINTF(line, "NEPTUNE'S BOUNTY");
        break;
      case 6:
        name_count = 2;
        String_Create2((String *)&scratch, (char *)download_name_format, NULL);
        String_Assign((BoundingBox *)names, &scratch);
        old_first = scratch;
        FREE(old_first);
        String_CreateFromTextCopy((String *)&scratch, "bio7.dat", NULL);
        String_Assign(request.coder, &scratch);
        old_second = scratch;
        FREE(old_second);
        SPRINTF(line, "SMUGGLER'S HIDEOUT");
        break;
      }
    }
    for (i = 0; i < name_count; i = (i + 1) & 255) {
      app21 = GetApp();
      file = VCALL(app21->game->engine->files, FILE_OPEN)(app21->game->engine->files, &names[i], 1);
      if (file != 0) {
        app22 = GetApp();
        found_size = VCALL(app22->game->engine->files, FILE_GET_SIZE)(app22->game->engine->files, file) + found_size;
        app23 = GetApp();
        VCALL(app23->game->engine->files, FILE_CLOSE)(app23->game->engine->files, file);
      }
    }
    if (found_size != 0) {
      choice = (Request *)((int)&request + pair * 2);
      choice->key_number = key_number;
      if (choice->key_number - 65280 != 255) {
        app2 = GetApp();
        VCALL(app2->game->input, INPUT_CLEAR_KEY)(app2->game->input,
                                                  (unsigned int)((choice->key_number + KEY_0) << 16) >> 16);
        for (j = 0; j < name_count; j = (j + 1) & 255) {
          file_name = (BoundingBox *)&names[j];
          if (ResourceManager_IsArchiveOpen(GetApp()->game->resources, file_name) != 0) {
            ResourceManager_CloseArchive(GetApp()->game->resources, file_name);
          }
          app3 = GetApp();
          VCALL(app3->game->engine->files, FILE_REMOVE)(app3->game->engine->files, file_name);
        }
        if (SaveGame_HasFreeSpace((Game6 *)GetApp()->game, *sizes) != 0) {
          Level_ChangeState(level, 26, 10);
        }
      }
      if (sizes[1] != pair) {
        key_number = (short)(key_number + 1) & 255;
      }
    }
    Array_Destruct(request.name_list_end, request.name_list, -4, (int)String_Destroy);
    pair += 2;
  } while (pair < 7);
  memcpy(text, download_text_defaults, 100);
  app4 = GetApp();
  space_left = VCALL(app4->game->engine->files, FILE_GET_POSITION)(app4->game->engine->files);
  GetApp()->game->downloads->free_space = space_left;
  space_short = *sizes - GetApp()->game->downloads->free_space;
  if ((space_short == 0 || space_short < 0) && SaveGame_HasFreeSpace((Game6 *)GetApp()->game, *sizes) != 0) {
    Level_ChangeState(level, 26, 10);
  }
  SPRINTF(text, "Space Required : %d", *sizes);
  app5 = GetApp();
  required_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  required_width = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  required_drawer = GetApp()->game->text;
  scratch = 14;
  *(int *)line = 1;
  TextDrawer_DrawText(required_drawer, text, required_width >> 1, required_height - 230, scratch, *(int *)line);
  app7 = GetApp();
  more_height = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
  app8 = GetApp();
  more_width = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
  more_drawer = GetApp()->game->text;
  *(int *)line = 1;
  TextDrawer_DrawText(more_drawer, "No More Level Data", more_width >> 1, more_height - 250, scratch, *(int *)line);
  helpers = GET_HELPER();
  if (level->is_first_choice == 1) {
    app9 = helpers->GetAppInstance();
    menu_y = (VCALL(app9->game->engine->renderer, RENDERER_GET_HEIGHT)(app9->game->engine->renderer) >> 1) - 15;
    app10 = GetApp();
    menu_x = VCALL(app10->game->engine->renderer, RENDERER_GET_WIDTH)(app10->game->engine->renderer) >> 1;
    menu_colour = 13;
    menu_drawer = GetApp()->game->text;
  } else {
    app11 = helpers->GetAppInstance();
    menu_y = (VCALL(app11->game->engine->renderer, RENDERER_GET_HEIGHT)(app11->game->engine->renderer) >> 1) - 15;
    app12 = GetApp();
    menu_x = VCALL(app12->game->engine->renderer, RENDERER_GET_WIDTH)(app12->game->engine->renderer) >> 1;
    menu_drawer = GetApp()->game->text;
    menu_colour = 14;
  }
  scratch = menu_colour;
  *(int *)line = 1;
  TextDrawer_DrawText(menu_drawer, "Go to Main Menu", menu_x, menu_y, scratch, *(int *)line);
  helpers2 = GET_HELPER();
  if (level->is_second_choice == 1) {
    app13 = helpers2->GetAppInstance();
    exit_y = (VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer) >> 1) + 15;
    app14 = GetApp();
    exit_width = VCALL(app14->game->engine->renderer, RENDERER_GET_WIDTH)(app14->game->engine->renderer);
    exit_drawer = GetApp()->game->text;
    scratch = 13;
    *(int *)line = 1;
    TextDrawer_DrawText(exit_drawer, "Exit game and manually", exit_width >> 1, exit_y, scratch, *(int *)line);
    app15 = GetApp();
    create_y = (VCALL(app15->game->engine->renderer, RENDERER_GET_HEIGHT)(app15->game->engine->renderer) >> 1) + 30;
    app16 = GetApp();
    create_x = VCALL(app16->game->engine->renderer, RENDERER_GET_WIDTH)(app16->game->engine->renderer) >> 1;
    create_colour = 13;
    create_drawer = GetApp()->game->text;
  } else {
    app17 = helpers2->GetAppInstance();
    other_exit_y = (VCALL(app17->game->engine->renderer, RENDERER_GET_HEIGHT)(app17->game->engine->renderer) >> 1) + 15;
    app18 = GetApp();
    other_exit_width = VCALL(app18->game->engine->renderer, RENDERER_GET_WIDTH)(app18->game->engine->renderer);
    other_exit_drawer = GetApp()->game->text;
    scratch = 14;
    *(int *)line = 1;
    TextDrawer_DrawText(other_exit_drawer, "Exit game and manually", other_exit_width >> 1, other_exit_y, scratch,
                        *(int *)line);
    app19 = GetApp();
    create_y = (VCALL(app19->game->engine->renderer, RENDERER_GET_HEIGHT)(app19->game->engine->renderer) >> 1) + 30;
    app20 = GetApp();
    create_x = VCALL(app20->game->engine->renderer, RENDERER_GET_WIDTH)(app20->game->engine->renderer) >> 1;
    create_drawer = GetApp()->game->text;
    create_colour = 14;
  }
  scratch = create_colour;
  *(int *)line = 1;
  TextDrawer_DrawText(create_drawer, "create space on phone", create_x, create_y, scratch, *(int *)line);
  return 1;
}

// Draws and runs whichever screen is sitting over the game: tips, looting, hacking, shop and so on.
int Level_DrawState(LevelView *level) {
  unsigned int state;
  int shop_delay;
  BrewHelpers *helpers;
  App *app;
  App *app2;
  int ahead_y1;
  int ahead_y2;
  int ahead_y3;
  int ahead_y4;
  int ahead_y5;
  App *app3;
  int ahead_height;
  BrewHelpers *helpers2;
  WeaponWheel *panel;
  BrewHelpers *helpers3;
  EventSender *target;
  unsigned char target_type;
  App *app4;
  int choice_y1;
  int choice_y2;
  int choice_y3;
  int choice_y4;
  int choice_y5;
  int choice_y6;
  int choice_y7;
  App *app5;
  int choice_height;

  if (level->state_timer <= 0) {
    return 0;
  }
  state = level->state;
  shop_delay = 100;
  helpers = GET_HELPER();
  switch (state) {
  default:
    break;
  case 2:
    app4 = helpers->GetAppInstance();
    VCALL(app4->game->sound, SOUND_STOP)(app4->game->sound);
    if (level->overlay != NULL) {
      Sprite_Render(level->overlay, 0);
    }
    choice_y1 = 100;
    TextDrawer_DrawText(GetApp()->game->text, "CHOOSE to RESCUE or HARVEST", 10, choice_y1, 10, 1);
    choice_y2 = 125;
    TextDrawer_DrawText(GetApp()->game->text, "If you harvest, you get MORE", 10, choice_y2, 10, 1);
    choice_y3 = 140;
    TextDrawer_DrawText(GetApp()->game->text, "ADAM to spend on plasmids, but she", 10, choice_y3, 10, 1);
    choice_y4 = 155;
    TextDrawer_DrawText(GetApp()->game->text, "will NOT SURVIVE the process.", 10, choice_y4, 10, 1);
    choice_y5 = 173;
    TextDrawer_DrawText(GetApp()->game->text, "If you rescue, you get LESS ADAM,", 10, choice_y5, 10, 1);
    choice_y6 = 188;
    TextDrawer_DrawText(GetApp()->game->text, "but Tenenbaum has promised to", 10, choice_y6, 10, 1);
    choice_y7 = 203;
    TextDrawer_DrawText(GetApp()->game->text, "make it WORTH YOUR WHILE.", 10, choice_y7, 10, 1);
    app5 = GetApp();
    choice_height = VCALL(app5->game->renderer, RENDERER_GET_HEIGHT)(app5->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, choice_height - 20, 10, 1);
    GetApp()->game->level->is_choice_tip_shown = 1;
    break;
  case 31:
    app2 = helpers->GetAppInstance();
    VCALL(app2->game->sound, SOUND_STOP)(app2->game->sound);
    if (level->overlay != NULL) {
      Sprite_Render(level->overlay, 0);
    }
    ahead_y1 = 115;
    TextDrawer_DrawText(GetApp()->game->text, "There is another LITTLE SISTER", 30, ahead_y1, 10, 1);
    ahead_y2 = 130;
    TextDrawer_DrawText(GetApp()->game->text, "ahead.", 30, ahead_y2, 10, 1);
    ahead_y3 = 155;
    TextDrawer_DrawText(GetApp()->game->text, "To get the ADAM from her, you", 30, ahead_y3, 10, 1);
    ahead_y4 = 170;
    TextDrawer_DrawText(GetApp()->game->text, "must deal with her BIG DADDY", 30, ahead_y4, 10, 1);
    ahead_y5 = 185;
    TextDrawer_DrawText(GetApp()->game->text, "first.", 30, ahead_y5, 10, 1);
    app3 = GetApp();
    ahead_height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
    TextDrawer_DrawText(GetApp()->game->text, "Press OK", 10, ahead_height - 20, 10, 1);
    break;
  case 5:
    helpers3 = (BrewHelpers *)level->player;
    target = (EventSender *)AT(int, helpers3, 712);
    if (target == NULL) {
      return 0;
    }
    target_type = target->sender_type;
    if (target_type != 14) {
      if (target_type <= 14) {
        if (target_type != 2) {
          if (target_type != 6) {
            if (target_type != 10) {
              return 0;
            }
            if (LootContainer_Update(&target->loot_container) == 0) {
              Player_SetUseTarget((PlayerView20 *)level->player, 0, (UseTarget *)level->player->loot_target);
              level->player->loot_target->loot_container.is_open = 0;
              Level_ReturnToPreviousState(level);
            } else {
            loot_pressed:;
              Player_SetUseTarget((PlayerView20 *)level->player, 1, (UseTarget *)level->player->loot_target);
            }
          } else if (LootContainer_Update(&target->loot_container_3) == 0) {
            helpers3 = (BrewHelpers *)level->player;
            target = (EventSender *)AT(int, helpers3, 712);
            Player_SetUseTarget((PlayerView20 *)helpers3, 0, (UseTarget *)target);
            level->player->loot_target->loot_container_3.is_open = 0;
            Level_ReturnToPreviousState(level);
          } else {
            goto loot_pressed;
          }
        } else if (LootContainer_Update(&target->loot_container_2) == 0) {
        close_loot:;
          Player_SetUseTarget((PlayerView20 *)level->player, 0, (UseTarget *)level->player->loot_target);
          level->player->loot_target->loot_container_2.is_open = 0;
          Level_ReturnToPreviousState(level);
        } else {
          goto loot_pressed;
        }
      } else {
        switch (target_type) {
        case 16:
          if (LootContainer_Update(&target->loot_container_2) != 0) {
            goto loot_pressed;
          }
          goto close_loot;
        case 15:
          if (LootContainer_Update(&target->loot_container_2) == 0) {
            goto close_loot;
          }
          goto loot_pressed;
        }
      }
    } else {
      if (LootContainer_Update(&target->loot_container_2) == 0) {
        goto close_loot;
      }
      goto loot_pressed;
    }
    return 0;
  case 20:
    LootContainer_Update(&level->player->loot_target->loot_container);
    return 0;
  case 19:
    if (*(unsigned char *)&level->player->loot_target->sender_type != 25 ||
        level->player->loot_target->unknown_298 == 0 ||
        LootContainer_Update(&level->player->loot_target->loot_container) == 0) {
      Level_ReturnToPreviousState(level);
    }
    return 0;
  case 7:
    Shop_Draw(level->shop, state);
    level->state_timer = shop_delay;
    break;
  case 6:
    if (level->hacking != NULL) {
      HackingGame_Render(level->hacking, state);
    }
    break;
  case 24:
    if (level->pause_menu != NULL) {
      PauseMenu_DrawSpecialAmmoHint(level->pause_menu, state);
    }
    break;
  case 12:
    helpers2 = (BrewHelpers *)level->player;
    state = AT(unsigned char, AT(int, helpers2, 648), 256);
    if (state != 0) {
      level->state_timer = 10;
      panel = (WeaponWheel *)AT(int, helpers2, 648);
      panel->animation_state = 3;
      state = 3;
    }
  case 9:
    WeaponWheel_Draw(level->player->weapon_wheel, state);
    break;
  case 8:
    RewardDialog_Draw(level->reward_dialog, state);
    break;
  case 10:
    PauseMenu_Render(level->pause_menu, state);
    break;
  case 11:
    SlotScreen_Render(level->slot_screen, state);
    break;
  case 14:
    Quad_SetColour(level->fade_quad, 0, 0, 0, 0x14305);
    VCALL(level->fade_quad, QUAD_RENDER)(level->fade_quad);
    if (level->overlay != NULL) {
      Level_DrawReviveScreen(level);
    }
    break;
  case 13:
    if (level->dialog->is_finished == 0) {
      Cinematic_Render((Cinematic *)level->dialog, (AnyData *)level->dialog->is_finished);
    }
    break;
  case 17:
    PauseMenu_DrawLevelComplete(level->pause_menu);
    if (GetApp()->game->level_number > 6) {
      Hud_DrawMessages(level->hud);
    }
    break;
  case 25:
    Level_DrawDownloadDebug(level, state);
    break;
  case 26:
    Level_DrawDownloadPrompt(level, state);
    break;
  case 27:
    Level_DrawFreeSpaceScreen(level, state);
    break;
  case 28:
    Level_DrawSpaceRequired(level, state);
    break;
  case 29:
    Level_DrawDownloadFailed(level, state);
    break;
  case 23:
    PauseMenu_DrawPhotograph(level->pause_menu);
    return 0;
  case 15:
  case 16:
  case 18:
  case 21:
    if (level->previous_state == 30 && level->fade_delta < 0 && level->fade_mode == 0 &&
        helpers->GetAppInstance()->game->screens->current_screen == 8) {
      LoadingScreen_Draw(ScreenManager_GetLoadingScreen(GetApp()->game->screens));
      TextDrawer_Flush(GetApp()->game->text, 0);
    }
    Level_UpdateFade(level);
    break;
  case 33:
    app = helpers->GetAppInstance();
    VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
    Level_DrawNoWeaponScreen(level);
  case 0:
  case 3:
  case 4:
  case 22:
  case 30:
  case 32:
  case 34:
  case 35:
    break;
  case 1:
    return 0;
  }
  return 1;
}

void Level_FadeToColour(LevelView *level, Color *colour, unsigned int duration) {
  level->fade_quad->blend_mode = 1;
  level->fade_quad->is_blended = 1;
  level->fade_position->red = colour->red;
  level->fade_position->green = colour->green;
  level->fade_position->blue = colour->blue;
  level->fade_alpha = 255;
  level->fade_delta = 10;
  level->fade_mode = 2;
  Level_ChangeState(level, 18, duration);
  level->fade_step = 255 / duration;
}

void Level_FinishFade(LevelView *level, int unused) {
  unsigned char next_state;

  if (level->state == 18) {
    next_state = *(signed char *)&level->previous_state;
    if (next_state == 14) {
      level->fade_mode = 1;
      level->fade_alpha = 241;
      level->state = 14;
      level->state_timer = 10;
    }
    if (next_state == 3) {
      level->fade_mode = 1;
      level->fade_alpha = 241;
      level->state = 3;
      level->state_timer = 10;
    }
    if (next_state == 4) {
      level->fade_mode = 1;
      level->fade_alpha = 241;
      level->state = 4;
      level->state_timer = 10;
    }
    if (next_state == 13) {
      level->fade_mode = 2;
      level->fade_alpha = 0;
      level->state = 13;
      level->state_timer = 10;
    }
  }
}

int Level_GetCutsceneNumber(LevelView *level, char *file_name) {
  if (STRCMP(file_name, "steinmancutscene.lvl") == 0) {
    return 1;
  }
  if (STRCMP(file_name, "jonnycutscene.lvl") == 0) {
    return 2;
  }
  if (STRCMP(file_name, "theatercutscene.lvl") == 0) {
    return 3;
  }
  if (STRCMP(file_name, "tenenbaumcutscene.lvl") == 0) {
    return 4;
  }
  return 0;
}

int Level_GetDownloadSize(LevelView *level) {
  int level_number;
  int names[3];
  int table[25];
  int text;
  unsigned int index;
  int old_text;
  int pair;
  int base_size;
  int shared_size;
  int extra_size;
  int first_size;
  int total;

  pair = 0;
  level_number = GetApp()->game->level_number & 255;
  do {
    Array_Construct((int)names, (int)&names[3], 4, (int)Pointer_Create);
    memcpy(table, download_size_defaults, 100);
    index = 0;
    do {
      String_Create2((String *)&text, (char *)download_name_format, NULL);
      String_Assign((BoundingBox *)&names[index], &text);
      old_text = text;
      FREE(old_text);
      index = (index + 1) & 255;
    } while (index < 3);
    if (level_number != pair || GetApp()->game->downloads == NULL) {
      goto next_pair;
    }
    switch (pair) {
    default:
      goto next_pair;
    case 0:
    case 1:
      total = GetApp()->game->downloads->unknown_24;
      Array_Destruct((int)&names[2], (int)names - 4, -4, (int)String_Destroy);
      return total;
    case 2:
    case 3:
      shared_size = GetApp()->game->downloads->unknown_28;
      extra_size = GetApp()->game->downloads->unknown_2c;
      total = shared_size + extra_size;
      Array_Destruct((int)&names[2], (int)names - 4, -4, (int)String_Destroy);
      return total;
    case 4:
    case 5:
      first_size = GetApp()->game->downloads->unknown_28;
      shared_size = first_size + GetApp()->game->downloads->unknown_30;
      extra_size = GetApp()->game->downloads->unknown_34;
      total = shared_size + extra_size;
      Array_Destruct((int)&names[2], (int)names - 4, -4, (int)String_Destroy);
      return total;
    case 6:
      base_size = GetApp()->game->downloads->unknown_28;
      shared_size = base_size + GetApp()->game->downloads->unknown_30;
      extra_size = GetApp()->game->downloads->unknown_38;
      total = shared_size + extra_size;
      Array_Destruct((int)&names[2], (int)names - 4, -4, (int)String_Destroy);
      return total;
    }
  next_pair:;
    Array_Destruct((int)&names[2], (int)names - 4, -4, (int)String_Destroy);
    pair += 2;
  } while (pair < 7);
  return 1;
}

Quad *Level_GetIconSprite(LevelIcons *level, int icon, int size) {
  int file_name;
  int name_text[3];
  char *fixed_size;
  BrewHelpers *helpers;
  Quad *new_icon_sheet;
  int old_name;
  Quad *icon_sprite;
  int row_y;
  int bottom;
  int column_x;
  int right;
  int top;
  int left;
  Quad *new_currency_sheet;
  int old_currency_name;

  fixed_size = (char *)(size * 0x10000);
  helpers = GET_HELPER();
  if (icon != 49) {
    if (level->quad == NULL) {
      new_icon_sheet = (Quad *)Sprite_Create(NULL, helpers->GetAppInstance()->game->engine);
      level->quad = new_icon_sheet;
      file_name = 0;
      name_text[1] = (int)"all_icons_35x35.png";
      name_text[2] = 0;
      *name_text = (int)"all_icons_35x35.png";
      String_AssignLimited((String *)&file_name, (ImageSource *)name_text, 0);
      if (name_text[2] != 0) {
        operator_delete_array(name_text[1]);
      }
      VCALL(new_icon_sheet, QUAD_LOAD_TEXTURE)(new_icon_sheet, &file_name, 1);
      old_name = file_name;
      FREE(old_name);
      level->quad->is_blended = 1;
      level->quad->blend_mode = 1;
    }
    Sprite_SetSize(level->quad, 0, 0, (int)fixed_size, (int)fixed_size);
    if (icon > 49) {
      icon_sprite = level->quad;
      left = 0x230000;
      top = 0x230000;
      right = 0x460000;
      bottom = 0x460000;
    } else {
      row_y = 35 * (icon / 7);
      bottom = (row_y + 35) << 16;
      column_x = 35 * (icon % 7);
      right = (column_x + 35) << 16;
      top = row_y * 0x10000;
      icon_sprite = level->quad;
      left = column_x * 0x10000;
    }
    Sprite_SetTextureRect(icon_sprite, left, top, right, bottom);
    level->quad->is_blended = 1;
    level->quad->blend_mode = 1;
    return level->quad;
  }
  if (level->quad_2 == NULL) {
    new_currency_sheet = (Quad *)Sprite_Create(NULL, helpers->GetAppInstance()->game->engine);
    level->quad_2 = new_currency_sheet;
    String_CreateFromTextC((String *)&file_name, "dollers_adams_gb.png", NULL);
    VCALL(new_currency_sheet, QUAD_LOAD_TEXTURE)(new_currency_sheet, &file_name, 1);
    old_currency_name = file_name;
    FREE(old_currency_name);
    level->quad_2->is_blended = 1;
    level->quad_2->blend_mode = 1;
  }
  Sprite_SetSize(level->quad_2, 0, 0, (int)fixed_size, (int)fixed_size);
  Sprite_SetTextureRect(level->quad_2, 0xb50000, 0xb70000, 0xd50000, 0xd70000);
  level->quad_2->is_blended = 1;
  level->quad_2->blend_mode = 1;
  return level->quad_2;
}

int Level_IsWorldVisible(LevelView *level) {
  switch (*(signed char *)&level->state) {
  default:
    return 1;
  case 2:
  case 6:
  case 7:
  case 8:
  case 10:
  case 11:
  case 13:
  case 16:
  case 24:
  case 31:
  case 33:
  case 34:
    return 0;
  }
}

int Level_LeaveGame(LevelView *level) {
  Game_SetState((GameState *)GetApp()->game, 0);
  GetApp()->game->is_loading_save = 1;
  return 0;
}

// Makes sure the rooms around the player are loaded.
int Level_LoadNearbySectors(LevelView *level) {
  int sector_ids;
  Vec3 player_position;
  unsigned int byte_index;
  unsigned int sector_index;
  unsigned int found_count;
  unsigned int i;
  unsigned char sector_id;
  SectorSlot *found_sector;
  SectorSlot *sector_to_load;
  SectorSlot *counted_sector;
  unsigned int j;
  SectorSlot *neighbour_sector;
  NeighbourEntry *neighbour_entry;
  SectorSlot *checked_sector;
  SectorSlot *containing_sector;

  byte_index = 0;
  do {
    *(unsigned char *)((int)&sector_ids + byte_index) = 255;
    byte_index = (byte_index + 1) & 255;
  } while (byte_index < 4);
  sector_index = 0;
  found_count = 0;
  for (; *(unsigned int *)&GetApp()->game->sectors.count > sector_index; sector_index = (sector_index + 1) & 255) {
    checked_sector = (SectorSlot *)&GetApp()->game->sectors.items[sector_index];
    Sector_Deactivate(checked_sector->sector);
    VCALL(level->player, ENTITY_GET_POSITION)(&player_position, level->player);
    player_position.y += 0x30000;
    containing_sector = (SectorSlot *)&GetApp()->game->sectors.items[sector_index];
    if (Bounds_ContainsPoint((Bounds2 *)((int)containing_sector->sector + 624), &player_position) != 0) {
      if (found_count < 4) {
        *(unsigned char *)((int)&sector_ids + found_count) = (signed char)sector_index;
      }
      found_count = (found_count + 1) & 255;
    }
  }
  for (i = 0; i < found_count; i = (i + 1) & 255) {
    sector_id = *(signed char *)((int)&sector_ids + i);
    found_sector = (SectorSlot *)&GetApp()->game->sectors.items[sector_id];
    if (found_sector->sector->is_active == 0) {
      sector_to_load = (SectorSlot *)&GetApp()->game->sectors.items[sector_id];
      Sector_Activate(sector_to_load->sector);
    }
    for (j = 0; *(unsigned int *)&(counted_sector = (SectorSlot *)&GetApp()->game->sectors.items[sector_id])
                     ->sector->neighbors.count > j;
         j = (j + 1) & 255) {
      neighbour_sector = (SectorSlot *)&GetApp()->game->sectors.items[sector_id];
      neighbour_entry = (NeighbourEntry *)&neighbour_sector->sector->neighbors.items[j];
      if (neighbour_entry->sector->is_active == 0) {
        Sector_Activate(neighbour_entry->sector);
      }
    }
  }
  return 0;
}

int Level_LoadSoundSetting(LevelView *level) {
  int path;
  int *files;
  int file;
  int old_path;
  int freed;
  short volume;
  int *reader;
  int *closer;

  files = GetApp()->game->engine->files;
  String_CreateLimited((String *)&path, "savedata.dat", NULL);
  file = VCALL(files, FILE_OPEN)(files, &path, 1);
  old_path = path;
  freed = FREE(old_path);
  if (file != 0) {
    reader = files;
    VCALL(reader, 32)(reader, file, 0, 50);
    VCALL(files, FILE_READ)(files, file, &GetApp()->game->save->volume, 2);
    volume = GetApp()->game->save->volume;
    GetApp()->game->sound->volume = volume;
    closer = files;
    return VCALL(closer, 8)(closer, file);
  }
  return freed;
}

// Loads a level a little at a time, one step per call, so the loading screen keeps moving.
int Level_LoadStep(LevelView2 *level) {
  int file_name;
  int buffer[2];
  int text_file[65];
  char level_text_name[32];
  int *files;
  int step;
  int next_step;
  unsigned char value;
  int index;
  unsigned int step_offset;
  unsigned int i;
  unsigned int j;
  int *trigger;
  SectorSlot *sector_slot;
  Sector *sector;
  EntitySlot *door_slot;
  EntitySlot *door_list_slot;
  Entity *door_entity;
  unsigned int line_index;
  Sector *link_sector;
  unsigned int new_count;
  unsigned int new_capacity;
  int old_count;
  EntitySlot *target_type_slot;
  EntitySlot *target_name_slot;
  char *target_name;
  SpriteSheet *target;
  EntitySlot *target_set_slot;
  EntitySlot *active_check_slot;
  EntitySlot *set_check_slot;
  EntitySlot *activate_slot;
  EntitySlot *recheck_slot;
  EntitySlot *deactivate_slot;
  EntitySlot *type_slot;
  EntitySlot *reset_slot;
  Engine *engine;
  Player *player;
  App *app;
  App *app2;
  App *app3;
  int loaded_step;
  App *app4;
  int result;
  unsigned int late_step_offset;
  Spot *spot;
  int file;
  int old_text;
  int files_methods;
  App *app5;
  App *app6;
  LevelLoader *loader;
  char *positions_name;
  NavGraph *nav_graph;
  App *app7;
  AnyData *state_text;
  unsigned char cutscene_shown;
  unsigned char second_cutscene_shown;
  SisterSprite2 *sister_sprite;
  int old_sprite_name;
  App *app8;
  int screen_height;
  int sprite_height;
  App *app9;
  int *first_trigger;
  int *second_trigger;
  int *rewrite_files;
  int *close_files;

  files = GetApp()->game->engine->files;
  step = level->load_step;
  next_step = 2;
  if (step != 42) {
    if (step <= 42) {
      if (step == 24) {
        TextFile_Create((TextFile *)text_file);
        app4 = GetApp();
        switch (app4->game->level_number) {
        default:
          TextFile_Open((TextFile *)text_file, "01_welcome_to_rapture_a.txt");
          STRCPY(level_text_name, "01_welcome_to_rapture_a.txt");
          break;
        case 0:
          TextFile_Open((TextFile *)text_file, "01_welcome_to_rapture_a.txt");
          STRCPY(level_text_name, "01_welcome_to_rapture_a.txt");
          break;
        case 1:
          TextFile_Open((TextFile *)text_file, "01_welcome_to_rapture_b.txt");
          STRCPY(level_text_name, "01_welcome_to_rapture_b.txt");
          break;
        case 2:
          TextFile_Open((TextFile *)text_file, "02_medical_pevilion_a.txt");
          STRCPY(level_text_name, "02_medical_pevilion_a.txt");
          break;
        case 3:
          TextFile_Open((TextFile *)text_file, "02_medical_pevilion_b.txt");
          STRCPY(level_text_name, "02_medical_pevilion_b.txt");
          break;
        case 4:
          TextFile_Open((TextFile *)text_file, "03_neptunes_bounty_a.txt");
          STRCPY(level_text_name, "03_neptunes_bounty_a.txt");
          break;
        case 5:
          TextFile_Open((TextFile *)text_file, "03_neptunes_bounty_b.txt");
          STRCPY(level_text_name, "03_neptunes_bounty_b.txt");
          break;
        case 6:
          TextFile_Open((TextFile *)text_file, "04_smugglers_hideout.txt");
          STRCPY(level_text_name, "04_smugglers_hideout.txt");
          break;
        }
        CollisionWorld_LoadText(level->collision, (TextFile *)text_file);
        TextFile_ReleaseData((TextFile *)text_file, level_text_name);
        level->load_step = 26;
        result = 0;
        TextFile_Destroy((TextFile *)text_file, 0);
        return result;
      }
      if (step <= 24) {
        if (step != 10) {
          if (step <= 10) {
            switch ((unsigned int)step) {
            case 6:
              level->cutscene = Cutscene_Create(NULL);
              level->load_step = 10;
              break;
            case 0:
              if (level->unknown_21c == 18 && level->unknown_10c >= 40) {
                break;
              }
              Level_Unload((LevelView *)level);
              level->load_step = next_step;
              break;
            case 2:
              level->unknown_2cc = 0;
              level->unknown_2c0 = 0;
              level->unknown_2ac = 0;
              if (level->coder != NULL) {
                operator_delete((int)level->coder);
                level->coder = NULL;
              }
              level->coder = TriggerSounds_Load(NULL);
              level->game_values = GameValues_Create(NULL);
              value = GetApp()->game->level->values->dialog_rumble;
              Game_SetStateFlag(GetApp()->game, value);
              Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
              level->unknown_5c = 1;
              level->unknown_5d = 0;
              level->unknown_13c = 0;
              level->unknown_8 = 0;
              index = 0;
              do {
                *(int *)((int)level + index * 4 + 368) = 0;
                index = (short)(index + 1);
              } while (index < 5);
              level->load_step = 4;
              break;
            case 4:
              Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
              level->pause_menu = PauseMenu_Create(NULL);
              level->load_step = 6;
              break;
            default:
              return step;
            }
          } else {
            switch (step) {
            case 20:
              level->collision = CollisionWorld_Create(NULL);
              level->load_step = 24;
              break;
            case 14:
              level->load_step = 16;
              if (GetApp()->game->level_number == 0) {
                Level_StartCutscene((LevelView6 *)level, 0);
              }
              break;
            case 16:
              GetApp()->game->water_sectors.count = 0;
              level->loader = LevelLoader_Create(NULL);
              Renderer_FreeLevel(level->software_renderer);
              level->load_step = 20;
              break;
            default:
              return step;
            }
          }
        } else {
          level->owned_list = OwnedList_Create(NULL);
          level->load_step = 14;
        }
      } else {
        step_offset = step - 26;
        switch (step_offset) {
        default:
          return step_offset;
        case 0:
          Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
          level->unknown_280 = 0;
          app3 = GetApp();
          loaded_step = 28;
          switch (app3->game->level_number) {
          default:
            level->unknown_27d = 0;
            if (LevelLoader_LoadObjects(level->loader, "level1.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 0:
            level->unknown_27d = 0;
            if (LevelLoader_LoadObjects(level->loader, "01_welcome_to_rapture_a.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 1:
            level->unknown_27d = 0;
            if (LevelLoader_LoadObjects(level->loader, "01_welcome_to_rapture_b.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 2:
            level->unknown_288 = 4;
            level->unknown_27d = 2;
            if (LevelLoader_LoadObjects(level->loader, "02_medical_pevilion_a.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 3:
            level->unknown_27d = 2;
            if (LevelLoader_LoadObjects(level->loader, "02_medical_pevilion_b.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 4:
            level->unknown_288 = 3;
            level->unknown_27d = 2;
            if (LevelLoader_LoadObjects(level->loader, "03_neptunes_bounty_a.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 5:
            level->unknown_27d = 2;
            if (LevelLoader_LoadObjects(level->loader, "03_neptunes_bounty_b.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          case 6:
            level->unknown_288 = 0;
            level->unknown_27d = 0;
            if (LevelLoader_LoadObjects(level->loader, "04_smugglers_hideout.lvl") == 0) {
              return 0;
            }
            level->load_step = loaded_step;
            break;
          }
          break;
        case 2:
          Game_FindEntityByName(GetApp()->game, (char *)download_name_format);
          Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
          level->plasmid_effects = (PlasmidEffects *)RecordTable_Create(NULL);
          level->load_step = 30;
          break;
        case 4:
          PlasmidEffects_Load(level->plasmid_effects);
          level->player = (Player *)Game_FindEntityByName(GetApp()->game, "player");
          level->unknown_214 = 0;
          level->unknown_1fc = -1;
          app2 = GetApp();
          switch (app2->game->level_number) {
          default:
            break;
          case 0:
            level->level_view = (LevelView *)1;
            level->unknown_7c = 0;
            level->unknown_78 = 1;
            level->unknown_80 = 0;
            level->unknown_84 = 0;
            level->unknown_88 = 0;
            break;
          case 2:
            level->level_view = NULL;
            break;
          case 3:
            level->unknown_8c = 0;
            break;
          case 6:
            level->unknown_84 = 0;
            level->unknown_88 = 0;
            Cutscene_Load(level->cutscene, "cutscene3_8800.txt");
          case 1:
          case 4:
          case 5:
            break;
          }
          level->load_step = 32;
          break;
        case 6:
          Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
          level->popup = LootPopup_Create(NULL);
          level->load_step = 34;
          break;
        case 8:
          Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
          level->load_step = 36;
          break;
        case 10:
          level->load_step = 38;
          break;
        case 12:
          Log_Print(GetApp()->game->engine->log, (char *)download_name_format, 1);
          if (level->player != NULL) {
            engine = level->engine;
            engine->camera = level->player->camera;
            player = level->player;
            level->unknown_1c = (int *)player->camera;
          }
          app = GetApp();
          VCALL(app->game->renderer, RENDERER_SET_DEPTH_TEST)(app->game->renderer, 4, 7, 6, 0);
          level->load_step = 40;
          break;
        case 14:
          for (i = 0; GetApp()->game->entity_count > i; i = (i + 1) & 255) {
            door_slot = (EntitySlot *)&GetApp()->game->entities[i];
            if (door_slot->entity->type == 26) {
              line_index = 0;
              door_list_slot = (EntitySlot *)&GetApp()->game->entities[i];
              door_entity = door_list_slot->entity;
              for (; AT(unsigned char, door_entity, 536) > line_index; line_index = (line_index + 1) & 255) {
                link_sector =
                    Game_FindSectorByName(GetApp()->game, (char *)((int)door_entity + 25 * line_index * 4 + 544));
                new_count = door_entity->old_count + 1;
                if (*(unsigned int *)&door_entity->new_capacity < new_count) {
                  new_capacity = door_entity->new_capacity + door_entity->unknown_4f8;
                  door_entity->new_capacity = new_capacity;
                  if (new_capacity < new_count) {
                    door_entity->new_capacity = new_count;
                  }
                  door_entity->sector_2 = REALLOC(door_entity->sector_2, door_entity->new_capacity * 4);
                }
                old_count = door_entity->old_count;
                door_entity->old_count = old_count + 1;
                door_entity->sector_2[old_count] = link_sector;
              }
            }
            target_type_slot = (EntitySlot *)&GetApp()->game->entities[i];
            if (target_type_slot->entity->type == 30) {
              target_name_slot = (EntitySlot *)&GetApp()->game->entities[i];
              target_name = target_name_slot->entity->unknown_1d8;
              target = (SpriteSheet *)Game_FindEntityByName(GetApp()->game, target_name);
              target_set_slot = (EntitySlot *)&GetApp()->game->entities[i];
              target_set_slot->entity->sprite_sheet = target;
              active_check_slot = (EntitySlot *)&GetApp()->game->entities[i];
              if (active_check_slot->entity->is_solid != 0) {
                set_check_slot = (EntitySlot *)&GetApp()->game->entities[i];
                if (set_check_slot->entity->sprite_sheet != NULL) {
                  activate_slot = (EntitySlot *)&GetApp()->game->entities[i];
                  activate_slot->entity->sprite_sheet->unknown_16c = 1;
                } else {
                  recheck_slot = (EntitySlot *)&GetApp()->game->entities[i];
                  if (recheck_slot->entity->sprite_sheet != NULL) {
                    deactivate_slot = (EntitySlot *)&GetApp()->game->entities[i];
                    deactivate_slot->entity->sprite_sheet->unknown_16c = 0;
                  }
                }
              }
            }
            type_slot = (EntitySlot *)&GetApp()->game->entities[i];
            if (type_slot->entity->type == 8) {
              reset_slot = (EntitySlot *)&GetApp()->game->entities[i];
              Entity_CollectVents(reset_slot->entity);
            }
          }
          for (j = 0; *(unsigned int *)&GetApp()->game->sectors.count > j; j = (j + 1) & 255) {
            sector_slot = (SectorSlot *)&GetApp()->game->sectors.items[j];
            sector = sector_slot->sector;
            Sector_CollectEntities(sector);
            if (level->player != NULL) {
              VCALL(level->player, ENTITY_GET_POSITION)(buffer, level->player);
              if (Bounds_ContainsPoint((Bounds2 *)((int)sector + 624), (Vec3 *)buffer) != 0) {
                Sector_SetVisible(sector, 1);
              }
            }
          }
          trigger = (int *)Game_FindEntityByName(GetApp()->game, "zTRIGGER_1");
          if (trigger != NULL) {
            first_trigger = trigger;
            VCALL(first_trigger, ENTITY_UPDATE)(first_trigger, 0);
            second_trigger = trigger;
            VCALL(second_trigger, ENTITY_UPDATE)(second_trigger, 0);
          }
          level->load_step = 42;
          break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
          return step_offset;
        }
      }
    } else if (step != 60) {
      if (step <= 60) {
        late_step_offset = step - 44;
        switch (late_step_offset) {
        default:
          return late_step_offset;
        case 0:
          level->unknown_148 = 0;
          level->load_step = 46;
          break;
        case 2:
          level->hacking_game = HackingGame_Create(NULL);
          level->load_step = 48;
          break;
        case 4:
          level->shop = Shop_Create(NULL);
          level->load_step = 50;
          break;
        case 6:
          level->load_step = 52;
          break;
        case 8:
          level->table = EntryTable_Create(NULL);
          level->load_step = 54;
          break;
        case 10:
          level->load_step = 56;
          break;
        case 12:
          level->load_step = 58;
          break;
        case 14:
          if (level->player != NULL) {
            spot = (Spot *)operator_new(148);
            if (spot != NULL) {
              Array_Construct((int)&spot->coder, (int)&spot->coder.min_x, 12, (int)Vec3_Create);
            }
            level->spot_2 = spot;
            VCALL(level->player, ENTITY_GET_POSITION)(buffer, level->player);
            Vec3_Copy((Vec3 *)level->spot_2, (Vec3 *)buffer);
            level->spot_2->offset.x = (int)level->player->heading;
            level->spot = level->spot_2;
          }
          if (GetApp()->game->level_number != 0) {
            Level_ChangeState((LevelView *)level, 16, 10);
          }
          level->load_step = 60;
          break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
          return late_step_offset;
        }
      } else if (step != 69) {
        if (step <= 69) {
          switch (step) {
          case 68:
            Level_RestoreSavedState(level);
            level->load_step = 69;
            break;
          case 62:
            GetApp();
            level->coder_2 = AreaTransitions_Create(NULL);
            app6 = GetApp();
            switch (app6->game->level_number) {
            default:
              break;
            case 4:
              loader = level->loader;
              positions_name = "03_neptunes_bounty_a.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            case 0:
              loader = level->loader;
              positions_name = "01_welcome_to_rapture_a.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            case 1:
              loader = level->loader;
              positions_name = "01_welcome_to_rapture_b.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            case 2:
              loader = level->loader;
              positions_name = "02_medical_pevilion_a.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            case 3:
              loader = level->loader;
              positions_name = "02_medical_pevilion_b.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            case 5:
              loader = level->loader;
              positions_name = "03_neptunes_bounty_b.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            case 6:
              loader = level->loader;
              positions_name = "04_smugglers_hideout.pos";
              LevelLoader_LoadSectorValues(loader, positions_name);
              break;
            }
            nav_graph = NavGraph_Create(NULL);
            level->nav_graph = nav_graph;
            level->pathfinder = Pathfinder_Create(NULL, nav_graph->coder);
            level->load_step = 64;
            break;
          case 64:
            level->unknown_27c = 0;
            level->unknown_27b = 0;
            String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
            file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
            old_text = file_name;
            FREE(old_text);
            files_methods = *files;
            if (file == 0) {
              ((Function)(AT(int, files_methods, 8) + files_methods))(files, file);
              SaveGame_Write(GetApp()->game->save, 0);
              app5 = GetApp();
              SaveGame_WritePlayer(app5->game->save, 0);
            } else {
              ((Function)(AT(int, files_methods, 24) + files_methods))(files, file, buffer, 10);
              if (STRCMP(buffer, "NEW") == 0 || STRCMP(buffer, download_name_format) == 0) {
                GetApp()->game->radio_message_count = 0;
                GetApp()->game->audio_diary_count = 0;
                level->unknown_27b = 0;
                level->unknown_27d = 0;
                rewrite_files = files;
                VCALL(rewrite_files, 8)(rewrite_files, file);
                SaveGame_Write(GetApp()->game->save, 0);
                app5 = GetApp();
                SaveGame_WritePlayer(app5->game->save, 0);
              }
            }
            close_files = files;
            VCALL(close_files, 8)(close_files, file);
            level->load_step = 66;
            break;
          case 66:
            LoadSavedPlayer(level);
            level->load_step = 68;
            break;
          default:
            return step;
          }
        } else {
          switch (step) {
          case 100:
            return 1;
          case 70:
            if (GetApp()->game->unknown_230 == 0) {
              SaveGame_WritePlayer(GetApp()->game->save, 0);
            }
            if (GetApp()->game->unknown_230 == 0) {
              SaveGame_Write(GetApp()->game->save, 0);
            }
            level->load_step = 74;
            break;
          case 74:
            Game_ClearPauseOverride(GetApp()->game);
            app7 = GetApp();
            switch (app7->game->level_number) {
            default:
              break;
            case 0:
            case 1:
              level->unknown_278 = 0;
              level->unknown_27d = 0;
              break;
            case 2:
            case 3:
              level->unknown_278 = 2;
              level->unknown_27d = 2;
              break;
            case 4:
            case 5:
              level->unknown_278 = 4;
              level->unknown_27d = 2;
              break;
            case 6:
              level->unknown_278 = 4;
              level->unknown_27d = 0;
              break;
            }
            STRCPY(level->unknown_184, empty_text_5);
            state_text = Level_ReadAudioDiaryCount(level);
            GetApp()->game->text_diary_total = (int)state_text;
            if (GetApp()->game->level_number == 0) {
              cutscene_shown = level->cutscene_shown;
              if (cutscene_shown == 1) {
                CutsceneData_Free((CutsceneData *)level->cutscene);
                Level_ChangeState((LevelView *)level, 35, 10);
                if (*(unsigned char *)&level->cutscene_shown == 1) {
                  second_cutscene_shown = level->second_cutscene_shown;
                  if (second_cutscene_shown == 0) {
                    Cutscene_Load(level->cutscene, "cutscene2_8800.txt");
                  }
                }
              }
            }
            level->unknown_1ec = 0;
            GetApp()->game->unknown_230 = 0;
            Level_SetupBabyJaneLights(level);
            level->load_step = 100;
            break;
          default:
            return step;
          }
        }
      } else {
        if (GetApp()->game->unknown_230 == 0 && level->unknown_1ec != 0) {
          GetApp()->game->radio_message_count = 0;
          GetApp()->game->audio_diary_count = 0;
          level->unknown_27c = 0;
          level->unknown_27b = 0;
          level->unknown_16c = 0;
          if (level->player->guide_arrow != NULL) {
            *(unsigned short *)&level->player->guide_arrow->route = 65535;
          }
        }
        level->load_step = 70;
      }
    } else {
      sister_sprite = (SisterSprite2 *)Sprite_Create(NULL, GetApp()->game->engine);
      level->sister_sprite = sister_sprite;
      String_CreateFromTextC((String *)&file_name, "vc_lil_sis_pipes.png", NULL);
      VCALL(sister_sprite, QUAD_LOAD_TEXTURE)(sister_sprite, &file_name, 1);
      old_sprite_name = file_name;
      FREE(old_sprite_name);
      Sprite_SetSize((Quad *)level->sister_sprite, 0, 0, 0xf90000, 0xad0000);
      Sprite_SetTextureRect((Quad *)level->sister_sprite, 0, 0, 0xf90000, 0xad0000);
      app8 = GetApp();
      screen_height = VCALL(app8->game->renderer, RENDERER_GET_HEIGHT)(app8->game->renderer);
      sprite_height = level->sister_sprite->unknown_f0;
      app9 = GetApp();
      Sprite_SetPosition((Quad *)level->sister_sprite,
                         (VCALL(app9->game->renderer, RENDERER_GET_WIDTH)(app9->game->renderer) -
                          (level->sister_sprite->unknown_ec >> 16)) *
                                 0x10000 >>
                             1,
                         (screen_height - (sprite_height >> 16)) * 0x10000 >> 1);
      level->sister_sprite->unknown_b8 = 1;
      level->sister_sprite->unknown_bc = 1;
      level->load_step = 62;
    }
  } else {
    level->hud = Hud_Create(NULL);
    level->help_text = HelpText_Create2(NULL);
    HelpText_LoadMessages(level->help_text, GetApp()->game->level_number & 255);
    level->load_step = 44;
  }
  return 0;
}

void Level_NotifyObjectAhead(LevelView *level, Entity *entity) {
  Vec3 facing;
  Vec3 eye_position;
  Vec3 reach_end;
  Vec3 ray;
  Vec3 scratch;
  TraceHit *second_hit;
  int eye_x;
  int facing_y;
  int facing_z;
  short entity_id;
  CollisionWorld *collision;
  TraceHit *hit;
  int event_manager;
  Entity *self_entity;

  second_hit = NULL;
  Entity_GetFacing(&facing, entity);
  self_entity = entity;
  VCALL(self_entity, ENTITY_GET_POSITION)(&eye_position, self_entity);
  eye_x = eye_position.x;
  eye_position.y += 0xe0000;
  facing_y = facing.y;
  reach_end.x = eye_x + (35840 * (facing.x >> 6) >> 10) * 64;
  facing_z = facing.z;
  reach_end.y = eye_position.y + (35840 * (facing_y >> 6) >> 10) * 64;
  reach_end.z = eye_position.z + (35840 * (facing_z >> 6) >> 10) * 64;
  Vec3_Subtract(&ray, &reach_end, &eye_position);
  Entity_GetFacing(&scratch, entity);
  if ((int)Vec3_Dot(&ray, &scratch) > 0) {
    entity_id = *(short *)&entity->id;
    collision = level->collision;
    scratch.x = entity->radius;
    hit = CollisionMap_TraceProps((CollisionMap *)collision->tree, &eye_position, &reach_end, entity_id,
                                  (char *)scratch.x);
    if (hit != NULL) {
      if (hit->kind == 4) {
        scratch.x = 0;
        second_hit =
            CollisionWorld_TraceMovement(level->collision, &eye_position, &hit->point, entity, (char *)scratch.x);
      }
      if (second_hit != NULL && second_hit->kind == 0) {
        event_manager = GetApp()->game->dispatcher;
        scratch.x = 2;
        scratch.y = 0;
        SendEntityEvent(event_manager, entity, hit->entity, 0, scratch.x, (char *)scratch.y);
      }
    }
  }
}

int Level_OpenPrompt(LevelView *level, int first_value, int second_value) {
  AnimatedModel_SetKeyEventValue((AnimatedModel *)level, 2, first_value, second_value);
  return -1;
}

void Level_QueueSectorChange(LevelView *level, Opener *requester, Door *sector) {
  unsigned int needed;
  unsigned int capacity;
  int count;

  EntityList_Append(&level->pending_sector_list, (Entity *)requester);
  needed = level->pending_sector_count + 1;
  if (*(unsigned int *)&level->capacity < needed) {
    capacity = level->capacity + level->unknown_264;
    level->capacity = capacity;
    if (capacity < needed) {
      level->capacity = needed;
    }
    level->pending_sectors = REALLOC(level->pending_sectors, level->capacity * 4);
  }
  count = level->pending_sector_count;
  level->pending_sector_count = count + 1;
  level->pending_sectors[count] = (NewSector *)sector;
}

AnyData *Level_ReadAudioDiaryCount(LevelView2 *level) {
  char file_name[500];
  int file[68];
  App *app;
  AnyData *count;

  TextFile_Create((TextFile *)file);
  app = GetApp();
  switch (app->game->level_number) {
  default:
    break;
  case 0:
  case 1:
    STRCPY(file_name, "audiodiary_level1.txt");
    break;
  case 2:
  case 3:
    STRCPY(file_name, "audiodiary_level2.txt");
    break;
  case 4:
  case 5:
    STRCPY(file_name, "audiodiary_level3.txt");
    break;
  case 6:
    STRCPY(file_name, "audiodiary_level4.txt");
    break;
  }
  if (TextFile_Open((TextFile *)file, file_name) != NULL) {
    count = TextFile_ReadInt((TextFile *)file);
    TextFile_Destroy((TextFile *)file, 0);
    return (AnyData *)(short)(int)count;
  }
  return TextFile_Destroy((TextFile *)file, 0);
}

BrewHelpers *Level_RemoveTonic(LevelView2 *level, unsigned int tonic) {
  BrewHelpers *helpers;
  BrewHelpers *twenty_second_player;
  BrewHelpers *plasmid;
  BrewHelpers *twelfth_player;
  App *app;
  BrewHelpers *tenth_player;
  BrewHelpers *ninth_player;
  BrewHelpers *eighth_player;
  BrewHelpers *seventh_player;
  BrewHelpers *sixth_player;
  BrewHelpers *fifth_player;
  BrewHelpers *fourth_player;
  App *app2;
  BrewHelpers *second_player;

  helpers = GET_HELPER();
  switch (tonic) {
  default:
    return helpers;
  case 17:
    plasmid = helpers->GetAppInstance()->game->level->player->electrobolt;
    break;
  case 18:
    plasmid = helpers->GetAppInstance()->game->level->player->incinerate;
    break;
  case 19:
    plasmid = helpers->GetAppInstance()->game->level->player->telekinesis;
    break;
  case 2:
    second_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    second_player->lockmem = (Function)0;
    return second_player;
  case 3:
    app2 = helpers->GetAppInstance();
    return (BrewHelpers *)VCALL(app2->game->level->player->wrench, WEAPON_IS_READY)(app2->game->level->player->wrench,
                                                                                    3);
  case 4:
    fourth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    fourth_player->getlasterror = (Function)0;
    return fourth_player;
  case 22:
    twenty_second_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    twenty_second_player->wgs84_to_degrees = (Function)0;
    return twenty_second_player;
  case 5:
    fifth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    fifth_player->aee_IsBadPtr = (Function)0;
    return fifth_player;
  case 6:
    sixth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    sixth_player->strtod = (Function)0;
    return sixth_player;
  case 7:
    seventh_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    seventh_player->dumpheap = (Function)0;
    return seventh_player;
  case 8:
    eighth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    eighth_player->unlockmem = (Function)0;
    return eighth_player;
  case 9:
    ninth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    ninth_player->dbgevent = (Function)0;
    return ninth_player;
  case 10:
    tenth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    tenth_player->sleep = (Function)0;
    return tenth_player;
  case 11:
    app = helpers->GetAppInstance();
    return (BrewHelpers *)VCALL(app->game->level->player->wrench, WEAPON_IS_READY)(app->game->level->player->wrench,
                                                                                   11);
  case 12:
    twelfth_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    twelfth_player->f_calc = (Function)0;
    return twelfth_player;
  case 0:
  case 1:
  case 13:
  case 14:
  case 15:
  case 16:
  case 20:
  case 21:
    return helpers;
  }
  AT(unsigned char, plasmid, 86) = 0;
  return plasmid;
}

int Level_Render(LevelView *level) {
  VCALL(level->renderer, RENDERER_BEGIN_FRAME)(level->renderer);
  Level_Draw(level);
  VCALL(level->renderer, RENDERER_BEGIN_2D)(level->renderer);
  Level_DrawOverlay(level);
  VCALL(level->renderer, RENDERER_END_2D)(level->renderer);
  TextDrawer_Flush(GetApp()->game->text, 0);
  VCALL(level->renderer, RENDERER_END_FRAME)(level->renderer);
  return 0;
}

// Puts the enemies and story flags back the way they were in the saved game.
LevelView *Level_RestoreSavedState(LevelView2 *level) {
  char entity_name[100];
  char marker[100];
  int file_name;
  char level_name[24];
  char saved_level_name[28];
  int *files;
  int file;
  int old_name;
  LevelView *result;
  int old_name2;
  App *app;
  int old_name3;
  App *app2;
  int old_name4;
  App *app3;
  unsigned int cutscene_index;
  unsigned int message_index;
  signed char flag;
  char *objective_text;
  int i;
  int j;
  App *app4;
  int k;
  char *sister_name;
  Sister *sister;
  char *daddy_name;
  BigDaddy2 *big_daddy;
  short daddy_health;
  char *splicer_name;
  Enemy *splicer;
  short health;
  char *cutscene_file;
  int animation;
  signed char message_flag;
  signed char cutscene_flag;
  int *files_copy;
  int *files_copy2;
  int *files_copy3;
  int *files_copy4;
  int *files_copy5;
  int *files_copy6;
  int *files_copy7;
  int *files_copy8;
  int *files_copy9;
  int *files_copy10;
  int *files_copy11;
  int *files_copy12;
  int *files_copy13;
  int *files_copy14;
  int *files_copy15;
  int *files_copy16;
  int *files_copy17;
  int *files_copy18;
  BigDaddy2 *daddy_copy;
  Enemy *splicer_copy;

  files = GetApp()->game->engine->files;
  if (GetApp()->game->unknown_230 == 1) {
    String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
    file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    files_copy = files;
    result = (LevelView *)VCALL(files_copy, 32)(files_copy, file, 0, 100);
  load_entities:;
    if (file != 0) {
      VCALL(files, FILE_READ)(files, file, (int)GetApp()->game->save + 3820, 100);
      VCALL(files, FILE_READ)(files, file, &GetApp()->game->save->unknown_c, 2376);
      LevelLoader_CopyLevelName(level->loader, level_name);
      STRCPY(saved_level_name, GetApp()->game->save->unknown_91f);
      if (STRCMP(GetApp()->game->save->unknown_91f, level_name) != 0) {
        files_copy18 = files;
        return (LevelView *)VCALL(files_copy18, 8)(files_copy18, file);
      }
      cutscene_index = 0;
      for (;;) {
        GetApp();
        if (cutscene_index >= 3) {
          break;
        }
        cutscene_flag = *(signed char *)((int)GetApp()->game->save + cutscene_index + 2273);
        *(signed char *)((int)GetApp()->game->level + cutscene_index + 652) = cutscene_flag;
        cutscene_index = (cutscene_index + 1) & 255;
      }
      message_index = 0;
      for (;;) {
        GetApp();
        if (message_index >= 8) {
          break;
        }
        message_flag = *(signed char *)((int)GetApp()->game->save + message_index + 2276);
        *(signed char *)((int)GetApp()->game->level + message_index + 655) = message_flag;
        message_index = (message_index + 1) & 255;
      }
      flag = GetApp()->game->save->unknown_8ec;
      *(signed char *)&GetApp()->game->level->flag = flag;
      objective_text = GetApp()->game->save->unknown_8ed;
      STRCPY(GetApp()->game->level->message_text, objective_text);
      for (i = 0; GetApp()->game->save->splicer_count > i; i = (short)(i + 1)) {
        VCALL(files, FILE_READ)(files, file, GetApp()->game->save->splicer_record, 140);
        STRCPY(entity_name, GetApp()->game->save->splicer_record);
        splicer_name = GetApp()->game->save->splicer_record;
        splicer = (Enemy *)Game_FindEntityByName(GetApp()->game, splicer_name);
        if (splicer != NULL && (level->unknown_297 != 4 || STRCMP(entity_name, "Splicer_tenenbaum_1") != 0)) {
          splicer->is_solid = GetApp()->game->save->unknown_9c;
          splicer->is_active_2 = GetApp()->game->save->unknown_a4;
          Entity_SetPosition((EntityPosition *)splicer, &GetApp()->game->save->offset);
          splicer->loot_count = GetApp()->game->save->unknown_a8;
          health = GetApp()->game->save->unknown_ac;
          splicer->health = health;
          if (health == 0) {
            splicer->is_dying = 1;
          }
          splicer->unknown_39c = GetApp()->game->save->unknown_b0;
          splicer->has_pending_sound = GetApp()->game->save->unknown_b4;
          splicer_copy = splicer;
          VCALL(splicer_copy, ENTITY_UPDATE_FLOOR_HEIGHT)(splicer_copy);
          if (GetApp()->game->save->unknown_a0 != 0) {
            if (splicer->extra_model == NULL) {
              animation = 7;
            } else {
              cutscene_file = (char *)VCALL(splicer->extra_model, MODEL_LOAD_MESHES)(splicer->extra_model);
              splicer->distance_to_target_2 = Level_GetCutsceneNumber(GetApp()->game->level, cutscene_file);
              ThuggishSplicer_SetState((BigDaddy *)splicer, 0);
              animation = 15;
            }
            ThuggishSplicer_SetState((BigDaddy *)splicer, animation);
          }
        }
      }
      for (j = 0; GetApp()->game->save->big_daddy_count > j; j = (short)(j + 1)) {
        VCALL(files, FILE_READ)(files, file, GetApp()->game->save->big_daddy_record, 132);
        STRCPY(entity_name, GetApp()->game->save->big_daddy_record);
        daddy_name = GetApp()->game->save->big_daddy_record;
        big_daddy = (BigDaddy2 *)Game_FindEntityByName(GetApp()->game, daddy_name);
        if (big_daddy != NULL) {
          big_daddy->unknown_74 = GetApp()->game->save->unknown_128;
          big_daddy->unknown_7c = GetApp()->game->save->unknown_130;
          Entity_SetPosition((EntityPosition *)big_daddy, &GetApp()->game->save->offset_2);
          big_daddy->unknown_258 = GetApp()->game->save->unknown_134;
          daddy_health = GetApp()->game->save->unknown_138;
          big_daddy->daddy_health = daddy_health;
          if (daddy_health == 0) {
            big_daddy->unknown_8c = 1;
          }
          daddy_copy = big_daddy;
          VCALL(daddy_copy, ENTITY_UPDATE_FLOOR_HEIGHT)(daddy_copy);
          if (GetApp()->game->save->unknown_12c != 0) {
            BigDaddy_SetState((BigDaddy *)big_daddy, 8);
          }
        }
      }
      for (k = 0; (app4 = GetApp())->game->save->little_sister_count > k; k = (short)(k + 1)) {
        VCALL(files, FILE_READ)(files, file, GetApp()->game->save->sister_record, 128);
        STRCPY(entity_name, GetApp()->game->save->sister_record);
        sister_name = GetApp()->game->save->sister_record;
        sister = (Sister *)Game_FindEntityByName(GetApp()->game, sister_name);
        if (sister != NULL) {
          sister->unknown_74 = GetApp()->game->save->unknown_1ac;
          sister->unknown_7c = GetApp()->game->save->unknown_1b0;
          Entity_SetPosition((EntityPosition *)sister, &GetApp()->game->save->offset_3);
          *(signed char *)&sister->step = GetApp()->game->save->unknown_1b8;
          sister->unknown_80 = GetApp()->game->save->unknown_1b4;
          if (sister->step == 6) {
            LittleSister_ChangeState((LittleSister *)sister, 8);
          }
          if (sister->step == 9 || sister->step == 10) {
            sister->unknown_74 = 0;
          }
        }
      }
      Level_RestoreRemaining(level, files, file);
      return NULL;
    }
    return result;
  }
  if (GetApp()->game->unknown_230 == 2) {
    String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
    file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
    old_name2 = file_name;
    FREE(old_name2);
    files_copy2 = files;
    result = (LevelView *)VCALL(files_copy2, 32)(files_copy2, file, 0, 24000);
    goto load_entities;
  }
  app = GetApp();
  if (app->game->level_number > 1) {
    if ((GetApp()->game->level_number & 1) == 0) {
      String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
      file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
      old_name3 = file_name;
      FREE(old_name3);
      files_copy3 = files;
      VCALL(files_copy3, 24)(files_copy3, file, marker, 10);
      files_copy4 = files;
      VCALL(files_copy4, 24)(files_copy4, file, marker, 10);
      if (STRCMP(marker, "NOT1") == 0 && GetApp()->game->level->level_view == NULL) {
        files_copy5 = files;
        return (LevelView *)VCALL(files_copy5, 8)(files_copy5, file);
      }
      files_copy6 = files;
      VCALL(files_copy6, 32)(files_copy6, file, 0, 40);
      files_copy7 = files;
      VCALL(files_copy7, 24)(files_copy7, file, marker, 10);
      if (GetApp()->game->level->level_view != NULL) {
        result = (LevelView *)STRCMP("SAVED_1", marker);
        if (result == NULL) {
          files_copy8 = files;
          VCALL(files_copy8, 32)(files_copy8, file, 0, 83000);
          app2 = GetApp();
          result = app2->game->level;
          result->level_view = NULL;
        }
      } else {
        files_copy9 = files;
        result = (LevelView *)VCALL(files_copy9, 32)(files_copy9, file, 0, 43000);
      }
      goto load_entities;
    }
    String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
    file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
    old_name4 = file_name;
    FREE(old_name4);
    files_copy10 = files;
    VCALL(files_copy10, 24)(files_copy10, file, marker, 10);
    files_copy11 = files;
    VCALL(files_copy11, 24)(files_copy11, file, marker, 10);
    files_copy12 = files;
    VCALL(files_copy12, 24)(files_copy12, file, marker, 10);
    if (STRCMP(marker, "NOT2") == 0) {
      files_copy13 = files;
      VCALL(files_copy13, 8)(files_copy13, file);
      app3 = GetApp();
      if (app3->game->level->level_view == NULL) {
        return app3->game->level->level_view;
      }
    }
    files_copy14 = files;
    VCALL(files_copy14, 32)(files_copy14, file, 0, 40);
    files_copy15 = files;
    VCALL(files_copy15, 24)(files_copy15, file, marker, 10);
    if (GetApp()->game->level->level_view != NULL) {
      result = (LevelView *)STRCMP("SAVED_1", marker);
      if (result == NULL) {
        files_copy16 = files;
        VCALL(files_copy16, 32)(files_copy16, file, 0, 83000);
        app2 = GetApp();
        result = app2->game->level;
        result->level_view = NULL;
      }
    } else {
      files_copy17 = files;
      result = (LevelView *)VCALL(files_copy17, 32)(files_copy17, file, 0, 63000);
    }
    goto load_entities;
  }
  return (LevelView *)app->game->level_number;
}

void Level_ReturnToPreviousState(LevelView *level) {
  if (level->state == 6 && level->hacking != NULL) {
    HackingGame_Destroy(level->hacking, 1);
    level->hacking = NULL;
  }
  *(signed char *)&level->state = *(signed char *)&level->previous_state;
  level->state_timer = level->saved_state_timer;
}

int Level_SetMeshAnimationValue(LevelView *level, int kind, int value, String *name) {
  int wanted_name;
  unsigned int i;
  int last_name;
  int result;
  int mesh_offset;
  Mesh *mesh;
  unsigned int frame;
  Slot15 *slot;
  int found_name;

  String_CopyConstruct((String *)&wanted_name, name);
  for (i = 0; level->unknown_88 > i; i++) {
    mesh_offset = 123 * i;
    if (String_Equals((String *)((int)level->unknown_90 + mesh_offset * 4 + 128), (String *)&wanted_name) != 0) {
      mesh = (Mesh *)((int)level->unknown_90 + mesh_offset * 4);
      frame = mesh->frame_3;
      if (kind != 1) {
        if (kind == 2) {
          frame = mesh->frame_2;
        } else if (kind == 4) {
          frame = mesh->frame;
        }
      }
      if (mesh->unknown_1a8 < frame || frame == -1) {
        found_name = wanted_name;
        result = 0;
        FREE(found_name);
        return result;
      }
      slot = (Slot15 *)&mesh->unknown_1a4[frame];
      if (slot->unknown_0 != NULL) {
        slot->unknown_0->value = value;
      }
    }
  }
  last_name = wanted_name;
  result = 1;
  FREE(last_name);
  return result;
}

void Level_SetupBabyJaneLights(LevelView2 *level) {
  int name;
  int name_parts[3];
  SplicerBox *splicer_box;
  AnimationManager *animations;
  Animation *animation;
  int old_text;
  int start_animator;
  int old_start_text;
  int stop_animator;
  int old_stop_text;

  if (GetApp()->game->level_number == 0) {
    splicer_box = (SplicerBox *)Game_FindEntityByName(GetApp()->game, "box_splicer_babyjane01");
    animations = GetApp()->game->engine->animations;
    name = 0;
    name_parts[1] = (int)"johny_johny_cut_scene.a3d";
    name_parts[2] = 0;
    *name_parts = (int)"johny_johny_cut_scene.a3d";
    String_AssignLimited((String *)&name, (ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator_delete_array(name_parts[1]);
    }
    animation = AnimationManager_FindByName(animations, (String *)&name);
    old_text = name;
    FREE(old_text);
    if (splicer_box != NULL && animation != NULL) {
      start_animator = splicer_box->start_animator;
      String_CreateFromTextB((String *)&name, "start_light", NULL);
      Animation_AddEvent(animation, start_animator, (int)CutsceneLights_OnAnimationEvent, (String *)&name);
      old_start_text = name;
      FREE(old_start_text);
      stop_animator = splicer_box->start_animator;
      String_CreateFromTextA((String *)&name, "stop_light", NULL);
      Animation_AddEvent(animation, stop_animator, (int)CutsceneLights_OnAnimationEvent, (String *)&name);
      old_stop_text = name;
      FREE(old_stop_text);
    }
  }
}

void Level_StartCutscene(LevelView6 *level, int cutscene_id) {
  unsigned char value;
  Color *colour;

  if (*(unsigned char *)((int)level + cutscene_id + 652) != 1) {
    level->cutscene_id = (signed char)cutscene_id;
    switch ((unsigned int)cutscene_id) {
    case 1:
    case 2:
      Cutscene_Update(level->cutscene, cutscene_id);
    default:
      break;
    case 0:
      Cutscene_Load(level->cutscene, "cutscene1_8800.txt");
      break;
    }
    Level_ChangeState((LevelView *)level, 13, 10);
    value = GetApp()->game->level->values->unknown_100;
    Game_SetStateFlag(GetApp()->game, value);
    if (level->cutscene_id == 1) {
      colour = Color_Create(NULL, 0, 0, 0, 0);
      Level_StartFade((LevelView4 *)level, colour, 25);
      if (colour != NULL) {
        operator_delete((int)colour);
      }
    }
    level->cutscene_active = 1;
  }
}

Step *Level_StartFade(LevelView4 *level, Color *colour, unsigned int frames) {
  Step *step;

  level->unknown_134->unknown_bc = 1;
  level->unknown_134->unknown_b8 = 1;
  level->offset->x = colour->red;
  level->offset->y = colour->green;
  level->offset->z = colour->blue;
  level->unknown_10c = 1;
  level->unknown_10e = 10;
  level->unknown_118 = 1;
  Level_ChangeState((LevelView *)level, 18, frames);
  step = (Step *)(255 / frames);
  level->step = step;
  return step;
}

void Level_Unload(LevelView *level) {
  int block;

  level->load_step = 0;
  if (level->scratch_buffer != 0) {
    operator_delete(level->scratch_buffer);
    level->scratch_buffer = 0;
  }
  if (level->values != NULL) {
    VCALL(level->values, OBJECT_DESTROY)(level->values, 1);
    level->values = NULL;
  }
  if (level->loader != NULL) {
    LevelLoader_Destroy(level->loader, 1);
    level->loader = NULL;
  }
  if (level->loot_window != NULL) {
    LootWindow_Destroy(level->loot_window, 1);
    level->loot_window = NULL;
  }
  if (level->collision != NULL) {
    SkeletonSet_Destroy(level->collision, 1);
    level->collision = NULL;
  }
  if (level->dialog != NULL) {
    Cutscene_Destroy(level->dialog, 1);
    level->dialog = NULL;
  }
  if (level->effects != NULL) {
    Effects_Destroy(level->effects, 1);
    level->effects = NULL;
  }
  if (level->loot_window != NULL) {
    LootWindow_Destroy(level->loot_window, 1);
    level->loot_window = NULL;
  }
  if (level->hud != NULL) {
    Hud_Destroy(level->hud, 1);
    level->hud = NULL;
  }
  if (level->hacking != NULL) {
    HackingGame_Destroy(level->hacking, 1);
    level->hacking = NULL;
  }
  if (level->shop != NULL) {
    Shop_Destroy(level->shop, 1);
    level->shop = NULL;
  }
  if (level->messages != NULL) {
    PickupMessages_Destroy(level->messages, 1);
    level->messages = NULL;
  }
  if (level->pause_menu != NULL) {
    VCALL(level->pause_menu, OBJECT_DESTROY)(level->pause_menu, 1);
    level->pause_menu = NULL;
  }
  if (level->slot_screen != NULL) {
    SlotScreen_Destroy(level->slot_screen, 1);
    level->slot_screen = NULL;
  }
  block = level->block;
  if (block != 0) {
    Array_Destruct(block + 108, block + 12, -12, (int)PointSlot_Destroy);
    operator_delete(block);
    level->block = 0;
  }
  if (level->tutorial != NULL) {
    TutorialBox_Destroy(level->tutorial, 1);
    level->tutorial = NULL;
  }
  if (level->nav_graph != NULL) {
    HackingGame_Release(level->nav_graph, 1);
    level->nav_graph = NULL;
  }
  if (level->pathfinder != NULL) {
    Pathfinder_Destroy(level->pathfinder, 1);
    level->pathfinder = NULL;
  }
  if (level->overlay != NULL) {
    VCALL(level->overlay, QUAD_DESTROY)(level->overlay, 1);
    level->overlay = NULL;
  }
  if (level->owned_list != NULL) {
    OwnedList_DestroyWithItems(level->owned_list, 1);
    level->owned_list = NULL;
  }
  if (level->unknown_26c != NULL) {
    VCALL(level->unknown_26c, OBJECT_DESTROY)(level->unknown_26c, 1);
    level->unknown_26c = NULL;
  }
  if (level->unknown_270 != NULL) {
    VCALL(level->unknown_270, OBJECT_DESTROY)(level->unknown_270, 1);
    level->unknown_270 = NULL;
  }
  if (level->checkpoints != NULL) {
    Checkpoints_Destroy(level->checkpoints, 1);
    level->checkpoints = NULL;
  }
}

// The heart of a level: moves the current state on each tick, from play to menus, fades, cutscenes and downloads.
int Level_Update(LevelView *level, int unused, int elapsed) {
  Vec3 spark_position;
  unsigned char state;
  int timer;
  Color *black;
  App *app;
  Submarine *submarine;
  App *app2;
  SubmarineModel *submarine_model;
  Entity *crash_trigger;
  SubmarineMethods *submarine_methods;
  int destroy_offset;
  unsigned int j;
  Vec3 *trail_origin;
  LevelView *nearest_distance;
  int index;
  LevelView *distance;
  LevelView *best_distance;
  int is_reverse;
  Camera *camera;
  App *app3;
  int height;
  App *app4;
  Color *clear_colour;
  Group *sector;
  App *app5;
  App *app6;
  App *app7;
  App *app8;
  App *app9;
  App *app10;
  App *app11;
  App *app12;
  App *app13;
  App *app14;
  App *app15;
  App *app16;
  App *app17;
  App *app18;
  App *app19;
  App *app20;
  App *app21;
  App *app22;
  App *app23;
  App *app24;
  App *app25;
  App *app26;
  int download_size;
  int next_state;
  App *app27;
  App *app28;
  App *app29;
  Color *quit_colour;
  unsigned char fade_mode;
  short alpha;
  short rising_alpha;
  App *app30;
  App *app31;
  int state_after_fade;
  Color *intro_colour;
  App *app32;
  Color *death_colour;
  App *app33;
  App *app34;
  App *app35;
  unsigned int i;
  AnyData *revive_heading;
  EntityEntry *entity_slot;
  App *app36;
  App *app37;
  unsigned char rumble;
  unsigned char dialog_part;
  unsigned int entity_index;
  EntitySlot *slot;
  EntitySlot *found_slot;
  Entity *found_enemy;
  unsigned short *tonic_count;
  Color *end_colour;
  Color *next_colour;
  int state_after_dialog;
  Entity *escape_trigger;
  SubmarineProp *submarine_prop;
  Rubble *rubble;
  App *app38;
  unsigned char previous;

  state = *(signed char *)&level->state;
  if (level->state_timer <= 0) {
    level->state_timer = 0;
    if (GetApp()->game->level_number != 0 && level->state == 18) {
      previous = *(signed char *)&level->previous_state;
      if (previous == 16) {
        level->player->control_mode = 1;
      }
    }
    level->state = 35;
    return 0;
  }
  timer = level->state_timer - 1;
  level->state_timer = timer;
  switch (state) {
  default:
  update_player:;
    if (level->player != NULL) {
      Player_HandleWindowInput((PlayerView *)level->player);
    }
    break;
  case 1:
    level->state_timer = 10;
    Player_HandleWindowInput((PlayerView *)level->player);
    return 0;
  case 5:
  case 19:
  case 20:
    level->state_timer = 10;
    return 0;
  case 7:
    Shop_Update(level->shop, 0);
    level->state_timer = 100;
    goto update_player;
  case 6:
    HackingGame_Update((HackingGame2 *)level->hacking, 0);
    level->state_timer = 20;
    goto update_player;
  case 24:
    if (level->pause_menu != NULL) {
      PauseMenu_UpdateSpecialAmmoHint(level->pause_menu, timer);
      level->state_timer = 20;
    }
    goto update_player;
  case 8:
    RewardDialog_Update(level->reward_dialog, timer);
  short_delay:;
    level->state_timer = 10;
    goto update_player;
  case 11:
    SlotScreen_Update(level->slot_screen, timer);
    goto short_delay;
  case 10:
    if (GetApp()->game->is_paused == 0) {
      level->pause_menu->page = 1;
    }
    PauseMenu_Update(level->pause_menu);
    goto short_delay;
  case 35:
    level->state_timer = 0;
    goto update_player;
  case 16:
    intro_colour = Color_Create(NULL, 0, 0, 0, 0);
    Level_FadeToColour(level, intro_colour, 25);
    if (intro_colour != NULL) {
      operator_delete((int)intro_colour);
    }
    level->player->control_mode = 2;
    return 0;
  case 34:
    black = Color_Create(NULL, 0, 0, 0, 0);
    Level_FadeToColour(level, black, 25);
    if (black != NULL) {
      operator_delete((int)black);
    }
    return 0;
  case 17:
    level->pause_menu->page = 24;
    level->state_timer = 20;
    goto update_player;
  case 18:
    if (level->previous_state == 32) {
      fade_mode = *(signed char *)&level->fade_mode;
      if (fade_mode == 0 && level->fade_delta < 0) {
        alpha = level->fade_alpha;
        if (alpha < 40) {
          state_after_fade = 35;
          Level_ChangeState(level, state_after_fade, 10);
        } else {
          goto check_fade_out;
        }
      } else {
      check_fade_out:;
        if (fade_mode == 0 && level->fade_delta > 0) {
          rising_alpha = level->fade_alpha;
          if (rising_alpha > 240) {
            return 0;
          }
        }
      }
    wait_for_fade:;
      level->state_timer = 10;
    } else if (level->previous_state == 17) {
      if (level->fade_mode == 0 && level->fade_alpha >= 200) {
        Level_ChangeState(level, 17, 10);
      }
      level->state_timer = 10;
      if (GetApp()->game->level_number >= 7) {
        app30 = GetApp();
        VCALL(app30->game->sound, SOUND_PLAY)(app30->game->sound, 82);
        return 0;
      }
    } else if (level->previous_state == 30) {
      if (level->fade_delta < 0 && level->fade_mode == 0 && level->fade_alpha <= 40) {
        Level_LeaveGame(level);
      }
      level->state_timer = 10;
      if (GetApp()->game->level_number >= 7) {
        app31 = GetApp();
        VCALL(app31->game->sound, SOUND_PLAY)(app31->game->sound, 82);
        return 0;
      }
    } else {
      if (level->previous_state == 14) {
        if (level->fade_mode == 1 && level->fade_alpha >= 240) {
          Level_ChangeState(level, 14, 10);
        }
        level->state_timer = 10;
      }
      if (level->previous_state == 3) {
        if (level->fade_mode == 0 && level->fade_alpha <= 40) {
          state_after_fade = 3;
          Level_ChangeState(level, state_after_fade, 10);
        }
      } else if (level->previous_state == 4) {
        if (level->fade_mode == 0) {
          if (level->fade_alpha <= 40) {
            Level_ChangeState(level, 4, 10);
            if (level->fade_mode != 0) {
              goto check_boss_reset;
            }
          }
          if (level->fade_alpha >= 200) {
            VCALL(level->player->unknown_434, ENTITY_UPDATE)(level->player->unknown_434, 0);
            level->player->unknown_434->unknown_3c = 1;
          }
        }
      check_boss_reset:;
        if (level->fade_delta < 0) {
          VCALL(level->player->unknown_434, ENTITY_UPDATE)(level->player->unknown_434, 0);
          level->player->unknown_434->unknown_3c = 1;
        }
      } else {
        if (level->previous_state != 13) {
          if (level->previous_state == 35) {
            if (level->fade_mode == 1) {
              if (level->fade_alpha >= 240) {
                Level_ChangeState(level, 13, 10);
              } else {
                goto fade_back;
              }
            }
            if (level->fade_mode == 2 && level->fade_alpha <= 40) {
              Level_ChangeState(level, 13, 10);
            }
          fade_back:;
            level->state_timer = 10;
            Level_ChangeState(level, 35, 10);
          }
          return 0;
        }
        if (level->fade_mode == 1) {
          if (level->fade_alpha >= 240) {
            Level_ChangeState(level, 13, 10);
          } else {
            goto wait_for_fade;
          }
        }
        if (level->fade_mode == 2 && level->fade_alpha <= 40) {
          state_after_fade = 13;
          Level_ChangeState(level, state_after_fade, 10);
        }
      }
      goto wait_for_fade;
    }
    break;
  case 15:
    app32 = GetApp();
    VCALL(app32->game->sound, SOUND_STOP)(app32->game->sound);
    level->player->invulnerable_timer = 50;
    death_colour = Color_Create(NULL, 0, 0, 0, 0);
    Level_FadeToColour(level, death_colour, 25);
    if (death_colour != NULL) {
      operator_delete((int)death_colour);
    }
    app33 = GetApp();
    VCALL(app33->game->sound, SOUND_PLAY)(app33->game->sound, 0);
    return 0;
  case 21:
    quit_colour = Color_Create(NULL, 0, 0, 0, 0);
    StartScreenFlash((Flash *)level, quit_colour, 25);
    if (quit_colour != NULL) {
      operator_delete((int)quit_colour);
    }
    Level_LeaveGame(level);
    break;
  case 13:
    level->state_timer = 10;
    app37 = GetApp();
    if (VCALL(app37->game->input, INPUT_IS_KEY_DOWN)(app37->game->input, KEY_SOFT_RIGHT) != 0) {
      level->dialog->is_finished = 1;
    }
    Game_QueueKeyRelease(GetApp()->game, KEY_SOFT_RIGHT);
    if (level->dialog->is_finished != 0) {
      rumble = GetApp()->game->level->values->dialog_rumble;
      Game_SetStateFlag(GetApp()->game, rumble);
      CutsceneData_Free((CutsceneData *)level->dialog);
      if (GetApp()->game->level_number == 0) {
        dialog_part = *(signed char *)&level->dialog_part;
        if (dialog_part == 0) {
          Cutscene_Load(level->dialog, "cutscene2_8800.txt");
        }
      }
      if (level->dialog_part == 1) {
        entity_index = 0;
        for (;;) {
          found_enemy = NULL;
          if (GetApp()->game->entity_count <= entity_index) {
            break;
          }
          slot = (EntitySlot *)&GetApp()->game->entities[entity_index];
          if (slot->entity->type == 31) {
            found_slot = (EntitySlot *)&GetApp()->game->entities[entity_index];
            found_enemy = found_slot->entity;
            break;
          }
          entity_index++;
        }
        if (found_enemy != NULL) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)level->player, found_enemy, 0, 38, NULL);
        }
        AT(unsigned char, level->player->electrobolt, 86) = 1;
        level->player->active_hand = 2;
        Player_SelectPlasmid((Arms *)level->player, 1, 0);
        level->event_sender = NULL;
        tonic_count = (unsigned short *)&(*level->player->tonic_list)->max_value;
        *(short *)&*tonic_count = *tonic_count + 1;
        *(*level->player->tonic_list)->tonic_id = 17;
      }
      if (GetApp()->game->level_number != 0) {
        state_after_dialog = 35;
      } else if (level->dialog_part == 0) {
        end_colour = Color_Create(NULL, 0, 0, 0, 0);
        Level_FadeToColour(level, end_colour, 25);
        if (end_colour != NULL) {
          operator_delete((int)end_colour);
        }
        state_after_dialog = 16;
      } else {
        next_colour = Color_Create(NULL, 0, 0, 0, 0);
        Level_FadeToColour(level, next_colour, 25);
        if (next_colour != NULL) {
          operator_delete((int)next_colour);
        }
        state_after_dialog = 34;
      }
      Level_ChangeState(level, state_after_dialog, 10);
      if (GetApp()->game->level_number == 6) {
        escape_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_23");
        if (escape_trigger != NULL) {
          SendEntityEvent(GetApp()->game->dispatcher, (Entity *)level->player, escape_trigger, 0, 38, NULL);
          submarine_prop = (SubmarineProp *)Game_FindEntityByName(GetApp()->game, "Prop_submarine_1");
          if (submarine_prop != NULL) {
            submarine_prop->unknown_74 = 0;
          }
          rubble = (Rubble *)Game_FindEntityByName(GetApp()->game, "Prop_submarine_rubble_1");
          if (rubble != NULL) {
            rubble->unknown_7c = 1;
          }
        }
      }
      *(unsigned char *)(level->dialog_part + (int)level + 652) = 1;
    } else {
      Cutscene_Update(level->dialog, level->dialog->is_finished);
      goto short_delay;
    }
    goto update_player;
  case 14:
    level->player->is_dead = 1;
    level->state_timer = 10;
    level->sectors_changed = 1;
    level->new_sector = NULL;
    level->is_sector_change_pending = 0;
    level->unknown_148 = 0;
    app34 = GetApp();
    if (VCALL(app34->game->input, INPUT_IS_KEY_DOWN)(app34->game->input, KEY_CLEAR) != 0) {
      Level_ChangeState(level, 10, 10);
    } else {
      app35 = GetApp();
      if (VCALL(app35->game->input, INPUT_IS_KEY_DOWN)(app35->game->input, KEY_SELECT) != 0) {
        if (level->revive_point != NULL) {
          for (i = 0; *(unsigned int *)&GetApp()->game->pending_sector_list.count > i; i = (i + 1) & 255) {
            entity_slot = (EntityEntry *)&GetApp()->game->pending_sector_list.items[i];
            VCALL(entity_slot->entity, ENTITY_RESET)(entity_slot->entity);
          }
          Entity_SetPosition((EntityPosition *)level->player, (Vec3 *)level->revive_point);
          revive_heading = level->revive_point->angle_x;
          level->player->heading = revive_heading;
          VCALL(level->player->camera, CAMERA_SET_YAW)(level->player->camera, revive_heading);
          level->player->is_dead = 0;
        }
        app36 = GetApp();
        VCALL(app36->game->sound, SOUND_STOP)(app36->game->sound);
        Level_ChangeState(level, 15, 10);
        AT(int, level->revive_point, 144) = 0;
        PlayerStats_ApplyUpgrades((Stats *)&level->player->inventory);
        level->player->invulnerable_timer = 50;
      }
    }
    goto update_player;
  case 2:
    app38 = GetApp();
    if (VCALL(app38->game->input, INPUT_IS_KEY_DOWN)(app38->game->input, KEY_SELECT) != 0) {
      app6 = GetApp();
      Level_ChangeState(app6->game->level, 35, 0);
    }
    goto short_delay;
  case 31:
    app5 = GetApp();
    if (VCALL(app5->game->input, INPUT_IS_KEY_DOWN)(app5->game->input, KEY_SELECT) != 0) {
      app6 = GetApp();
      Level_ChangeState(app6->game->level, 35, 0);
    }
  case 3:
  case 4:
  case 9:
    goto short_delay;
  case 0:
  case 12:
  case 22:
  case 30:
    goto update_player;
  case 25:
    app29 = GetApp();
    VCALL(app29->game->sound, SOUND_STOP)(app29->game->sound);
    level->state_timer = 10;
    DownloadManager_RequireLevelFiles(GetApp()->game->downloads, 1);
    break;
  case 26:
    app23 = GetApp();
    VCALL(app23->game->sound, SOUND_STOP)(app23->game->sound);
    level->state_timer = 10;
    app24 = GetApp();
    if (VCALL(app24->game->input, INPUT_IS_KEY_DOWN)(app24->game->input, KEY_DOWN) != 0) {
      if (level->is_first_choice == 1) {
        level->is_second_choice = 1;
        level->is_first_choice = 0;
      } else {
        goto done;
      }
    }
    app25 = GetApp();
    if (VCALL(app25->game->input, INPUT_IS_KEY_DOWN)(app25->game->input, KEY_UP) != 0) {
      if (level->is_second_choice == 1) {
        level->is_first_choice = 1;
        level->is_second_choice = 0;
      } else {
        goto done;
      }
    }
    app26 = GetApp();
    if (VCALL(app26->game->input, INPUT_IS_KEY_DOWN)(app26->game->input, KEY_SELECT) != 0) {
      if (level->is_second_choice == 1) {
        Game_SetState((GameState *)GetApp()->game, 4);
        ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
      } else {
        download_size = Level_GetDownloadSize(level);
        if (SaveGame_HasFreeSpace((Game6 *)GetApp()->game, download_size) != 0) {
          next_state = 25;
        } else {
          next_state = 27;
        }
        level->is_first_choice = 1;
        Level_ChangeState(level, next_state, 10);
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app27 = GetApp();
    if (VCALL(app27->game->input, INPUT_IS_KEY_DOWN)(app27->game->input, KEY_CLEAR) != 0) {
      Game_SetState((GameState *)GetApp()->game, 4);
      ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
    }
    app28 = GetApp();
    VCALL(app28->game->input, INPUT_CLEAR_ALL_KEYS)(app28->game->input);
    break;
  case 27:
    level->state_timer = 10;
    app16 = GetApp();
    VCALL(app16->game->sound, SOUND_STOP)(app16->game->sound);
    if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
      app17 = GetApp();
      if (VCALL(app17->game->input, INPUT_IS_KEY_DOWN)(app17->game->input, KEY_DOWN) != 0) {
        if (level->is_first_choice == 1) {
          level->is_second_choice = 1;
          level->is_first_choice = 0;
        } else {
          goto done;
        }
      }
      app18 = GetApp();
      if (VCALL(app18->game->input, INPUT_IS_KEY_DOWN)(app18->game->input, KEY_UP) != 0) {
        if (level->is_second_choice == 1) {
          level->is_first_choice = 1;
          level->is_second_choice = 0;
        } else {
          goto done;
        }
      }
    }
    app19 = GetApp();
    if (VCALL(app19->game->input, INPUT_IS_KEY_DOWN)(app19->game->input, KEY_SELECT) != 0) {
      if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
        if (level->is_second_choice == 1) {
          Level_Unload(level);
          app20 = GetApp();
          Game_Quit(app20->game);
        } else {
          level->state_timer = 10;
          Level_ChangeState(level, 28, 10);
        }
      } else {
        Level_Unload(level);
        app20 = GetApp();
        Game_Quit(app20->game);
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app21 = GetApp();
    if (VCALL(app21->game->input, INPUT_IS_KEY_DOWN)(app21->game->input, KEY_CLEAR) != 0) {
      Level_ChangeState(level, 26, 10);
      Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
    }
    app22 = GetApp();
    VCALL(app22->game->input, INPUT_CLEAR_ALL_KEYS)(app22->game->input);
    break;
  case 28:
    level->state_timer = 20;
    app11 = GetApp();
    VCALL(app11->game->sound, SOUND_STOP)(app11->game->sound);
    app12 = GetApp();
    if (VCALL(app12->game->input, INPUT_IS_KEY_DOWN)(app12->game->input, KEY_DOWN) != 0) {
      if (level->is_first_choice == 1) {
        level->is_second_choice = 1;
        level->is_first_choice = 0;
      } else {
        goto done;
      }
    }
    app13 = GetApp();
    if (VCALL(app13->game->input, INPUT_IS_KEY_DOWN)(app13->game->input, KEY_UP) != 0) {
      if (level->is_second_choice == 1) {
        level->is_first_choice = 1;
        level->is_second_choice = 0;
      } else {
        goto done;
      }
    }
    app14 = GetApp();
    if (VCALL(app14->game->input, INPUT_IS_KEY_DOWN)(app14->game->input, KEY_SELECT) != 0) {
      if (level->is_first_choice == 1) {
        Level_Unload(level);
        Game_SetState((GameState *)GetApp()->game, 4);
        ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
      } else {
        Level_Unload(level);
        Game_Quit(GetApp()->game);
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    app15 = GetApp();
    if (VCALL(app15->game->input, INPUT_IS_KEY_DOWN)(app15->game->input, KEY_CLEAR) == 0) {
      return 1;
    }
    Level_ChangeState(level, 26, 10);
    app10 = GetApp();
    Game_QueueKeyRelease(app10->game, KEY_CLEAR);
    break;
  case 29:
    app7 = GetApp();
    VCALL(app7->game->sound, SOUND_STOP)(app7->game->sound);
    level->state_timer = 20;
    app8 = GetApp();
    if (VCALL(app8->game->input, INPUT_IS_KEY_DOWN)(app8->game->input, KEY_CLEAR) == 0) {
      app9 = GetApp();
      if (VCALL(app9->game->input, INPUT_IS_KEY_DOWN)(app9->game->input, KEY_SELECT) == 0) {
        goto done;
      }
    }
    Level_ChangeState(level, 26, 10);
    Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    app10 = GetApp();
    Game_QueueKeyRelease(app10->game, KEY_CLEAR);
    break;
  case 23:
    PauseMenu_PollSelectKey(level->pause_menu, timer, elapsed);
    return 0;
  case 32:
    VCALL(level->cutscene_camera, CAMERA_SET_VIEW)(level->cutscene_camera, 10);
    submarine = (Submarine *)Game_FindEntityByName(GetApp()->game, "Prop_submarine_1");
    if (Camera_GetAnimation(level->cutscene_camera) == 35) {
      if (submarine != NULL) {
        app2 = GetApp();
        VCALL(app2->game->sound, SOUND_PLAY)(app2->game->sound, 9);
        spark_position.x = 0xea7211;
        spark_position.y = -5582028;
        spark_position.z = 0x37fae1;
        Effects_Add(GetApp()->game->level->effects, 31, &spark_position, 6, NULL);
        submarine_model = (SubmarineModel *)((int)submarine + 316);
        submarine_model->unknown_0 = 0;
        submarine_model->unknown_144 = 1;
        if (GetApp()->game->level_number == 6) {
          crash_trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_23");
          if (crash_trigger != NULL) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)level->player, crash_trigger, 0, 38, NULL);
          }
        }
      }
    } else if (submarine != NULL) {
      submarine_methods = submarine->submarine_methods;
      destroy_offset = submarine_methods->destroy_offset;
      ((Function)(destroy_offset + (int)submarine_methods))(submarine, 0);
    }
    for (j = 0; *(unsigned int *)&GetApp()->game->water_sectors.count > j; j = (j + 1) & 255) {
      sector = (Group *)&GetApp()->game->water_sectors.items[j];
      Sector_Update((Sector *)sector->area, 0);
    }
    if (level->trail_timer >= 0) {
      trail_origin = &level->trail_position;
      if (level->trail_timer == 50) {
        nearest_distance = (LevelView *)((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, trail_origin,
                                                                         (Vec3 *)AT(int, level->trail_source, 440)) +
                                         0x320000);
        index = 0;
        while (*(int *)&level->trail_source->path_points > index) {
          distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, trail_origin,
                                                (Vec3 *)(AT(int, level->trail_source, 440) + index * 12));
          best_distance = nearest_distance;
          if ((int)distance < (int)nearest_distance) {
            level->trail_index = index;
            level->trail_forward_index = index;
            best_distance = distance;
            level->trail_start_index = index;
          }
          index = (index + 1) & 255;
          nearest_distance = best_distance;
        }
        is_reverse = 1;
        Level_UpdateSparkTrail(level, is_reverse);
      } else if (level->trail_index >= 0 ||
                 level->trail_forward_index < *(int *)&level->trail_source->path_points - 1) {
        is_reverse = 0;
        Level_UpdateSparkTrail(level, is_reverse);
      }
      level->trail_timer--;
    }
    level->state_timer = 20;
    if ((unsigned int)Camera_GetAnimation(level->cutscene_camera) <
        (unsigned int)(level->cutscene_camera->animator->unknown_6c->unknown_0->unknown_a - 4)) {
      break;
    }
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)level->player, (Entity *)level->player, 0, 44, NULL);
    SendEntityEvent(GetApp()->game->dispatcher, (Entity *)level->player, (Entity *)level->player, 0, 41, NULL);
    camera = level->player->camera;
    app3 = GetApp();
    height = VCALL(app3->game->renderer, RENDERER_GET_HEIGHT)(app3->game->renderer);
    app4 = GetApp();
    VCALL(camera, CAMERA_SET_PERSPECTIVE)(
        camera, VCALL(app4->game->renderer, RENDERER_GET_WIDTH)(app4->game->renderer) * 0x10000, height * 0x10000,
        0x3c0000, 32768, 0x3200000);
    GetApp()->game->engine->camera = level->player->camera;
    clear_colour = Color_Create(NULL, 0, 0, 0, 255);
    StartScreenFlash((Flash *)level, clear_colour, 10);
    level->fade_alpha = 0;
    if (clear_colour == NULL) {
      break;
    }
    operator_delete((int)clear_colour);
    break;
  case 33:
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SELECT) != 0) {
      Level_ChangeState(level, 35, 10);
      Game_QueueKeyRelease(GetApp()->game, KEY_SELECT);
    }
    level->state_timer = 20;
    break;
  }
done:;
  return 1;
}

int Level_UpdateFade(LevelView *level) {
  short alpha;
  int step_at_full;
  int step;
  int new_alpha;

  alpha = level->fade_alpha;
  switch ((unsigned int)level->fade_mode) {
  case 2:
    if (alpha >= 254) {
      step_at_full = level->fade_step;
      level->fade_delta = -step_at_full;
    }
    if (alpha <= 2) {
      level->fade_alpha = 1;
    }
    break;
  case 0:
    if (alpha >= 254) {
      step = level->fade_step;
      level->fade_delta = -step;
    }
    if (alpha <= 2) {
      level->fade_delta = AT(short, level, 264);
    }
    break;
  case 1:
    if (alpha <= 2) {
      level->fade_delta = AT(short, level, 264);
    }
    if (alpha < 254) {
      break;
    }
    level->fade_alpha = 255;
    break;
  }
  new_alpha = *(unsigned short *)&level->fade_alpha + *(unsigned short *)&level->fade_delta;
  level->fade_alpha = new_alpha;
  level->fade_position->alpha = (short)new_alpha;
  Quad_SetColour(level->fade_quad, 0x4f2c0 * level->fade_position->red / 1000,
                 0x4f2c0 * level->fade_position->green / 1000, 0x4f2c0 * level->fade_position->blue / 1000,
                 0x4f2c0 * (short)new_alpha / 1000);
  return VCALL(level->fade_quad, QUAD_RENDER)(level->fade_quad);
}

// Shows the photograph for a while, then sets off the next ambush in the last level.
void Level_UpdatePhotograph(LevelView3 *level) {
  int frames_left;
  App *app;
  Entity *trigger;
  App *app2;

  frames_left = level->photograph_timer - 1;
  level->photograph_timer = frames_left;
  if (frames_left <= 0) {
    level->photograph_timer = 0;
  } else {
    PauseMenu_DrawPhotograph(level->pause_menu);
    if (level->photograph_timer != 1) {
      return;
    }
    if (level->pause_menu->sister_sprite != NULL) {
      VCALL(level->pause_menu->sister_sprite, QUAD_DESTROY)(level->pause_menu->sister_sprite, 1);
      level->pause_menu->sister_sprite = NULL;
      if (GetApp()->game->level_number == 5) {
        app = GetApp();
        switch (app->game->level->difficulty_step) {
        case 3:
          trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_12");
          if (trigger == NULL) {
            break;
          }
          app2 = GetApp();
          SendEntityEvent(app2->game->dispatcher, level->unknown_20, trigger, 0, 38, NULL);
          break;
        case 1:
          trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_9");
          if (trigger == NULL) {
            break;
          }
          app2 = GetApp();
          SendEntityEvent(app2->game->dispatcher, level->unknown_20, trigger, 0, 38, NULL);
          break;
        case 2:
          trigger = Game_FindEntityByName(GetApp()->game, "zTRIGGER_11");
          if (trigger == NULL) {
            break;
          }
          app2 = GetApp();
          SendEntityEvent(app2->game->dispatcher, level->unknown_20, trigger, 0, 38, NULL);
          break;
        }
      }
    }
    Game_ClearPauseOverride(GetApp()->game);
  }
}

void Level_UpdateSparkTrail(LevelView *level, int reverse_only) {
  Vec3 point;
  Vec3 next_point;
  Flame *spark;
  Entity *source;
  short trail_index;
  int point_count;
  Flame *next_spark;

  if (reverse_only == 0 && level->trail_index > -1) {
    level->trail_index--;
  }
  if (level->trail_index >= 0) {
    Vec3_Copy(&point, (Vec3 *)(AT(int, level->trail_source, 440) + level->trail_index * 12));
    spark = Flame_Create(NULL, &point);
    Effects_Add(GetApp()->game->level->effects, 7, &point, 50, (OwnerObject *)spark);
  }
  if (reverse_only == 0) {
    source = level->trail_source;
    trail_index = level->trail_forward_index;
    if (trail_index < *(int *)&source->path_points) {
      level->trail_forward_index = trail_index + 1;
      point_count = *(int *)&source->path_points;
      if ((short)(trail_index + 1) < point_count) {
        Vec3_Copy(&next_point, (Vec3 *)(AT(int, source, 440) + (short)(trail_index + 1) * 12));
        next_spark = Flame_Create(NULL, &next_point);
        Effects_Add(GetApp()->game->level->effects, 7, &next_point, 50, (OwnerObject *)next_spark);
      }
    }
  }
}

// Updates everything in the level for one tick: sectors, entities, collisions and effects.
int Level_UpdateWorld(LevelView *level, int elapsed) {
  int player_position[4];
  App *app;
  unsigned char frame_count;
  unsigned int i;
  SectorSlot *first_sector;
  Sector *sector_data;
  int is_rebuild;
  unsigned int j;
  unsigned int k;
  Neighbour *neighbour;
  SectorSlot *reset_sector;
  unsigned char player_sector;
  int is_player_sector_listed;
  unsigned int active_index;
  unsigned int m;
  SectorSlot *own_sector;
  unsigned int entity_count;
  unsigned int index;
  unsigned int n;
  Vec3 *trail_origin;
  LevelView *nearest_distance;
  int point_index;
  LevelView *distance;
  LevelView *best_distance;
  int is_reverse;
  EntityEntry *entry;
  unsigned char type;
  signed char is_skipped;
  Entity **entities;
  EntityEntry *chosen_entry;
  Entity *entity;
  EntityEntry *solid_entry;
  int is_solid_moving;
  int is_solid_standing;
  EntityEntry *update_entry;
  Entity *updated_entity;
  EntityEntry *call_entry;
  int is_targetable;
  ObjectSlot *object_slot;
  ObjectMethods *object_methods;
  int object_offset;
  Group *active_entry;
  Area *active_sector;
  SectorSlot *player_sector_entry;
  Group *update_sector;

  if (GetApp()->game->level->state == 16 || GetApp()->game->level->state == 18) {
    app = GetApp();
    VCALL(app->game->input, INPUT_CLEAR_KEY)(app->game->input, KEY_0);
  }
  GetApp()->game->entities_in_water.count = 0;
  GetApp()->game->pending_sector_list_2.count = 0;
  if (((Function)Level_Update)(level) != 0) {
    return 1;
  }
  frame_count = *(signed char *)&level->frame;
  level->frame = (signed char)(frame_count + 1);
  if ((unsigned int)((frame_count + 1) & 255) > 127) {
    level->frame = 0;
  }
  PickupMessages_Update(level->messages);
  TutorialBox_Update(level->tutorial);
  if (level->player == NULL) {
    return 0;
  }
  Game_IsEntityInWater(GetApp()->game, (EntityView4 *)level->player);
  Level_ApplySectorChanges(level);
  player_position[3] = 0;
  if (GetApp()->game->water_sectors.count == 0) {
    for (i = 0; *(unsigned int *)&GetApp()->game->sectors.count > i; i = (i + 1) & 255) {
      first_sector = (SectorSlot *)&GetApp()->game->sectors.items[i];
      sector_data = first_sector->sector;
      VCALL(level->player, ENTITY_GET_POSITION)(player_position, level->player);
      player_position[1] += 0x30000;
      if (Bounds_ContainsPoint((Bounds2 *)((int)sector_data + 624), (Vec3 *)player_position) != 0) {
        Sector_SetVisible(sector_data, 1);
      }
    }
  }
  Checkpoints_Update(level->checkpoints);
  if (level->is_sector_change_pending != 0) {
    is_rebuild = 0;
    if (level->new_sector != NULL) {
      GetApp()->game->water_sectors.count = 0;
      Renderer_FreeLevel(level->renderer);
      is_rebuild = 1;
      for (j = 0; *(unsigned int *)&GetApp()->game->sectors.count > j; j = (j + 1) & 255) {
        reset_sector = (SectorSlot *)&GetApp()->game->sectors.items[j];
        Sector_Deactivate(reset_sector->sector);
      }
      VCALL(level->player, ENTITY_GET_POSITION)(player_position, level->player);
      player_position[1] += 0x50000;
      if (Bounds_ContainsPoint(&level->new_sector->bounds, (Vec3 *)player_position) == 0) {
        Level_LoadNearbySectors(level);
      }
      for (k = 0; level->new_sector->unknown_4f0 > k; k = (k + 1) & 255) {
        neighbour = (Neighbour *)&level->new_sector->sector[k];
        if (neighbour->sector != NULL && neighbour->sector->is_active == 0) {
          Sector_Activate(neighbour->sector);
        }
      }
      level->new_sector->unknown_4fc = 1;
    }
    level->is_sector_change_pending = 0;
  } else if (level->sectors_changed != 0 && level->unknown_148 == 0) {
    GetApp()->game->water_sectors.count = 0;
    Renderer_FreeLevel(level->renderer);
    is_rebuild = 1;
    Level_LoadNearbySectors(level);
  } else {
    player_sector = AT(signed char, level->player, 152);
    is_player_sector_listed = 0;
    active_index = 0;
    GetApp()->game->unknown_84 = 0;
    for (; *(unsigned int *)&GetApp()->game->water_sectors.count > active_index;
         active_index = (active_index + 1) & 255) {
      active_entry = (Group *)&GetApp()->game->water_sectors.items[active_index];
      active_sector = active_entry->area;
      player_sector_entry = (SectorSlot *)&GetApp()->game->sectors.items[player_sector];
      if ((int)active_sector == (int)player_sector_entry->sector) {
        is_player_sector_listed = 1;
      }
      update_sector = (Group *)&GetApp()->game->water_sectors.items[active_index];
      Sector_Update((Sector *)update_sector->area, elapsed);
    }
    for (m = 0; *(unsigned int *)&level->props.count > m; m = (m + 1) & 255) {
      object_slot = (ObjectSlot *)&level->props.items[m];
      if (object_slot->unknown_0->unknown_74 != 0) {
        object_methods = object_slot->unknown_0->object_methods;
        object_offset = object_methods->object_offset;
        ((Function)(object_offset + (int)object_methods))(object_slot->unknown_0, elapsed);
      }
    }
    is_rebuild = 0;
    if (is_player_sector_listed == 0) {
      own_sector = (SectorSlot *)&GetApp()->game->sectors.items[player_sector];
      Sector_Update(own_sector->sector, elapsed);
    }
  }
  index = 0;
  entity_count = GetApp()->game->pending_sector_list.count & 255;
  for (; index < entity_count; index = (index + 1) & 255) {
    update_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
    updated_entity = update_entry->entity;
    if (updated_entity->is_solid != 0) {
      call_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[index];
      VCALL(call_entry->entity, ENTITY_UPDATE)(call_entry->entity, elapsed);
      if (updated_entity->is_dead == NULL && updated_entity->is_active != 0) {
        is_targetable = updated_entity->is_hidden;
        if (is_targetable != 0 && updated_entity->is_dying == 0) {
          *player_position = 0;
          player_position[1] = 0;
          player_position[2] = 0;
          if (Vec3_Equals(updated_entity->position, (Vec3 *)player_position) == 0) {
            EntityList_Append(&GetApp()->game->pending_sector_list_2, updated_entity);
          }
        }
      }
    }
  }
  for (n = 0; n < entity_count; n = (n + 1) & 255) {
    entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[n];
    type = *(signed char *)&entry->entity->type;
    is_skipped = type == 24;
    entities = GetApp()->game->pending_sector_list.items;
    if (type != 24) {
      is_skipped = type == 20;
    }
    chosen_entry = (EntityEntry *)&entities[n];
    entity = chosen_entry->entity;
    if (!is_skipped && type != 25) {
      if (entity->is_active_2 != 0) {
        solid_entry = (EntityEntry *)&GetApp()->game->pending_sector_list.items[n];
        CollisionWorld_UpdateEntitySector(level->collision, solid_entry->entity);
      }
      if (entity->is_moving != 0) {
        is_solid_moving = entity->is_active_2;
        if (is_solid_moving != 0) {
          Level_CheckEntityMove(level, entity);
        }
      }
      if ((type != 14 || entity->is_defeated == 0) && type < 17 && type != 5 && type != 6) {
        is_solid_standing = entity->is_active_2;
        if (is_solid_standing != 0) {
          Level_CheckEntityFloor(level, (EntityView2 *)entity);
        }
      }
    }
  }
  if (is_rebuild != 0) {
    Renderer_BuildDrawLists(level->renderer);
    if (player_position[3] == 0) {
      level->sectors_changed = player_position[3];
    } else {
      level->sectors_changed = 1;
    }
  }
  LootWindow_UpdateEnemyHealthBar(level->loot_window, elapsed);
  Hud_Update(level->hud);
  HintText_Update(level->hints);
  if (level->trail_timer < 0) {
    return 0;
  }
  trail_origin = &level->trail_position;
  if (level->trail_timer == 50) {
    nearest_distance = (LevelView *)((int)CollisionWorld_GetDistance(GetApp()->game->level->collision, trail_origin,
                                                                     (Vec3 *)AT(int, level->trail_source, 440)) +
                                     0x320000);
    point_index = 0;
    while (*(int *)&level->trail_source->path_points > point_index) {
      distance = CollisionWorld_GetDistance(GetApp()->game->level->collision, trail_origin,
                                            (Vec3 *)(AT(int, level->trail_source, 440) + point_index * 12));
      best_distance = nearest_distance;
      if ((int)distance < (int)nearest_distance) {
        level->trail_index = point_index;
        level->trail_forward_index = point_index;
        best_distance = distance;
        level->trail_start_index = point_index;
      }
      point_index = (point_index + 1) & 255;
      nearest_distance = best_distance;
    }
    is_reverse = 1;
    Level_UpdateSparkTrail(level, is_reverse);
  } else if (level->trail_index >= 0 || level->trail_forward_index < *(int *)&level->trail_source->path_points - 1) {
    is_reverse = 0;
    Level_UpdateSparkTrail(level, is_reverse);
  }
  level->trail_timer--;
  return 0;
}

void Level_Destroy(LevelView *level, int should_free) {
  char time_text[16];
  char count_text[16];
  int index_text;
  int index;

  Level_Unload(level);
  if (level->hints != NULL) {
    HintText_Destroy(level->hints, 1);
    level->hints = NULL;
  }
  if (level->reward_dialog != NULL) {
    RewardDialog_Destroy(level->reward_dialog, 1);
    level->reward_dialog = NULL;
  }
  if (level->countdown_icon != 0) {
    VCALL(level->countdown_icon, QUAD_DESTROY)(level->countdown_icon, 1);
    level->countdown_icon = 0;
  }
  if (level->slot_screen != NULL) {
    SlotScreen_Destroy(level->slot_screen, 1);
    level->slot_screen = NULL;
  }
  if (level->unknown_26c != NULL) {
    VCALL(level->unknown_26c, OBJECT_DESTROY)(level->unknown_26c, 1);
    level->unknown_26c = NULL;
  }
  if (level->unknown_270 != NULL) {
    VCALL(level->unknown_270, OBJECT_DESTROY)(level->unknown_270, 1);
    level->unknown_270 = NULL;
  }
  if (level->fade_quad != NULL) {
    VCALL(level->fade_quad, QUAD_DESTROY)(level->fade_quad, 1);
    level->fade_quad = NULL;
  }
  if (level->fade_position != NULL) {
    operator_delete((int)level->fade_position);
    level->fade_position = NULL;
  }
  if (level->cutscene_camera != NULL) {
    VCALL(level->cutscene_camera, CAMERA_DESTROY)(level->cutscene_camera, 1);
    level->cutscene_camera = NULL;
  }
  Log_Print(GetApp()->game->engine->log, "\n Aadeesh", 0);
  index = 0;
  do {
    SPRINTF(&index_text, "%d", index);
    SPRINTF(time_text, "%d", *(int *)((int)GetApp()->game + index * 12 + 160));
    SPRINTF(count_text, "%d", *(int *)((int)GetApp()->game + index * 12 + 164));
    Log_Print(GetApp()->game->engine->log, "\nindex = ", 0);
    Log_Print(GetApp()->game->engine->log, (char *)&index_text, 0);
    Log_Print(GetApp()->game->engine->log, " Time =", 0);
    Log_Print(GetApp()->game->engine->log, time_text, 0);
    Log_Print(GetApp()->game->engine->log, " No Of Calls =", 0);
    Log_Print(GetApp()->game->engine->log, count_text, 0);
    index++;
  } while (index < 23);
  PtrList_Destroy((List4 *)&level->props, 0);
  level->unknown_254 = (int)List14_methods;
  if (level->pending_sectors != NULL) {
    FREE(level->pending_sectors);
    level->pending_sectors = NULL;
  }
  PtrList_Destroy((List4 *)&level->pending_sector_list, 0);
  Array_Destruct((int)level + 228, (int)&level->unknown_84, -12, (int)PointSlot_Destroy);
  if (should_free != 0) {
    operator_delete((int)level);
    return;
  }
}

Sector *Sector_Create(Sector *sector, char *name) {
  if (sector == NULL) {
    sector = (Sector *)operator_new(804);
    if (sector == NULL) {
      sector = NULL;
      return sector;
    }
  }
  sector->triangle_count = (int *)Sector_methods;
  PtrList_Create((List20 *)&sector->entities_2);
  PtrList_Create((List20 *)&sector->doors);
  *(int *)&sector->neighbors = (int)IntList_methods2;
  sector->neighbors.capacity = 0;
  sector->neighbors.growth = 16;
  sector->neighbors.items = MALLOC(0);
  sector->neighbors.count = 0;
  Array_Construct((int)sector + 624, (int)sector + 720, 12, (int)Vec3_Create);
  sector->unknown_30c = (int)IntList_methods;
  sector->nav_node_capacity = 0;
  sector->nav_node_growth = 16;
  sector->nav_nodes = MALLOC(0);
  sector->nav_node_count = 0;
  Sector_SetName(sector, name);
  sector->model = NULL;
  Log_Print(GetApp()->game->engine->log, (char *)blank_log_text, 1);
  Log_Print(GetApp()->game->engine->log, (char *)blank_log_text, 1);
  sector->player = Game_FindEntityByName(GetApp()->game, "player");
  sector->visible = 0;
  sector->is_active = 0;
  sector->neighbor_count = 0;
  Log_Print(GetApp()->game->engine->log, (char *)blank_log_text, 1);
  sector->vita_chamber = NULL;
  sector->is_current = 0;
  SectorList_Append(&GetApp()->game->sectors, sector);
  sector->mode = 0;
  return sector;
}

void Sector_Activate(Sector *sector) {
  Renderer_AddLevelMeshes(GetApp()->game->renderer, sector->model);
  SectorList_Append(&GetApp()->game->water_sectors, sector);
  sector->is_active = 1;
}

int Sector_AddEntity(Sector *sector, int entity) {
  unsigned int needed;
  unsigned int capacity;
  int count;

  needed = sector->count + 1;
  if (*(unsigned int *)&sector->capacity < needed) {
    capacity = sector->capacity + sector->unknown_d0;
    sector->capacity = capacity;
    if (capacity < needed) {
      sector->capacity = needed;
    }
    sector->entity = REALLOC(sector->entity, sector->capacity * 4);
  }
  count = sector->count;
  sector->count = count + 1;
  sector->entity[count] = entity;
  return 1;
}

// Gathers everything standing inside this part of the level and wakes it up.
int Sector_CollectEntities(Sector *sector) {
  Vec3 position;
  unsigned int i;
  unsigned int j;
  Entity *player;
  EntitySlot *first_slot;
  EntitySlot *second_slot;
  EntitySlot *third_slot;
  EntitySlot *fourth_slot;
  EntitySlot *fifth_slot;
  EntitySlot *sixth_slot;
  EntitySlot *seventh_slot;
  EntitySlot *eighth_slot;
  EntitySlot *ninth_slot;
  EntitySlot *check_slot;
  EntitySlot *awake_slot;
  EntitySlot *position_slot;
  EntitySlot *wake_slot;
  EntitySlot *add_slot;
  EntitySlot *door_check_slot;
  EntitySlot *door_slot;

  sector->nav_node_count = 0;
  for (i = 0; GetApp()->game->entity_count > i; i = (i + 1) & 255) {
    GetApp();
    first_slot = (EntitySlot *)&GetApp()->game->entities[i];
    if (first_slot->entity->type != 24) {
      second_slot = (EntitySlot *)&GetApp()->game->entities[i];
      if (second_slot->entity->type != 25) {
        third_slot = (EntitySlot *)&GetApp()->game->entities[i];
        if (third_slot->entity->type != 26) {
          fourth_slot = (EntitySlot *)&GetApp()->game->entities[i];
          if (fourth_slot->entity->type != 27) {
            fifth_slot = (EntitySlot *)&GetApp()->game->entities[i];
            if (fifth_slot->entity->type != 28) {
              sixth_slot = (EntitySlot *)&GetApp()->game->entities[i];
              if (sixth_slot->entity->type != 29) {
                seventh_slot = (EntitySlot *)&GetApp()->game->entities[i];
                if (seventh_slot->entity->type != 30) {
                  eighth_slot = (EntitySlot *)&GetApp()->game->entities[i];
                  if (eighth_slot->entity->type != 23) {
                    ninth_slot = (EntitySlot *)&GetApp()->game->entities[i];
                    if (ninth_slot->entity->type != 31) {
                      goto next_entity;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    GetApp();
    check_slot = (EntitySlot *)&GetApp()->game->entities[i];
    if (check_slot->entity->type == 25) {
      awake_slot = (EntitySlot *)&GetApp()->game->entities[i];
      if (awake_slot->entity->is_stunned != 0) {
        goto next_entity;
      }
    }
    position_slot = (EntitySlot *)&GetApp()->game->entities[i];
    VCALL(position_slot->entity, ENTITY_GET_POSITION)(&position, position_slot->entity);
    if (Bounds_ContainsPoint((Bounds2 *)((int)sector + 624), &position) != 0) {
      wake_slot = (EntitySlot *)&GetApp()->game->entities[i];
      VCALL(wake_slot->entity, ENTITY_GET_NAME)(wake_slot->entity);
      add_slot = (EntitySlot *)&GetApp()->game->entities[i];
      EntityList_Append(&sector->entities_2, add_slot->entity);
      door_check_slot = (EntitySlot *)&GetApp()->game->entities[i];
      if (door_check_slot->entity->type == 26) {
        door_slot = (EntitySlot *)&GetApp()->game->entities[i];
        EntityList_Append(&sector->doors, door_slot->entity);
      }
    }
  next_entity:;
  }
  for (j = 0; sector->neighbor_count > j; j = (j + 1) & 255) {
    SectorList_Append(&sector->neighbors,
                      Game_FindSectorByName(GetApp()->game, (char *)((int)sector + 25 * j * 4 + 121)));
  }
  player = Game_FindEntityByName(GetApp()->game, "player");
  sector->player = player;
  if (player != NULL) {
    sector->player_position = player->position;
  }
  return 1;
}

void Sector_Deactivate(Sector *sector) {
  sector->visible = 0;
  sector->is_active = 0;
}

LevelView *Sector_LoadModel(Sector *sector, Sector **sectors) {
  char file_name[100];

  if (sector->model != NULL) {
    return NULL;
  }
  sector->model = (LevelView *)Model_Create(NULL, GetApp()->game->engine);
  STRCPY(file_name, sector->name);
  STRCAT(file_name, ".m3d");
  Model_Load((ModelView *)sector->model, file_name);
  Log_Print(GetApp()->game->engine->log, (char *)blank_log_text, 1);
  VCALL(sector->model, MODEL_SET_SCALE)(sector->model, 0, 0, 0);
  VCALL(sector->model, MODEL_SET_ROTATION)(sector->model, 0, 0, 0);
  return Sector_SetupSpecialMeshes(sector);
}

int Sector_OpenDoorsFor(Sector *sector, Visitor *visitor) {
  unsigned int i;
  Slot13 *slot;

  for (i = 0; *(unsigned int *)&sector->doors.count > i; i = (i + 1) & 255) {
    slot = (Slot13 *)&sector->doors.items[i];
    Door_HandleVisitor(slot->door, visitor);
  }
  return 0;
}

int Sector_SetName(Sector *sector, char *name) {
  STRLEN(name);
  return STRCPY(sector->name, name);
}

int Sector_SetVisible(Sector *sector, int visible) {
  int one;
  BrewHelpers *helpers;
  int was_active;
  App *app;

  one = 1;
  helpers = GET_HELPER();
  was_active = sector->is_active;
  if (visible != 0) {
    if (was_active == 0) {
      app = helpers->GetAppInstance();
      app->game->level->sectors_changed = one;
    }
  } else if (was_active != 0) {
    app = helpers->GetAppInstance();
    app->game->level->sectors_changed = one;
  }
  sector->visible = visible;
  return 0;
}

// Hides or changes particular pieces of scenery in the few rooms that have scripted moments.
LevelView *Sector_SetupSpecialMeshes(Sector *sector) {
  LevelView *result;
  char *name;
  unsigned int q;
  unsigned int p;
  LevelView *model;
  unsigned int mesh_index;
  unsigned int k;
  unsigned int m;
  unsigned int n;
  unsigned int i;
  unsigned int j;
  LevelView *sector_mode;
  signed char mode;
  signed char sector13_mode;
  signed char sector16_mode;

  result = (LevelView *)GetApp()->game->level_number;
  name = sector->name;
  switch ((unsigned int)result) {
  default:
    break;
  case 0:
    if (STRCMP(name, "01_welcome_to_rapture_a_sector01") == 0) {
      for (i = 0; sector->model->unknown_88 > i; i++) {
        if (STRCMP(String_GetText((String *)((int)sector->model->unknown_90 + 123 * i * 4 + 128)), "jonycutscene") ==
            0) {
          AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, i);
          AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 4, i);
        }
      }
      sector_mode = (LevelView *)1;
      sector->mode = (signed char)(int)sector_mode;
      return sector_mode;
    }
    result = (LevelView *)STRCMP(name, "01_welcome_to_rapture_a_sector09");
    if ((unsigned int)result != 0) {
      break;
    }
    for (j = 0; sector->model->unknown_88 > j; j++) {
      if (STRCMP(String_GetText((String *)((int)sector->model->unknown_90 + 123 * j * 4 + 128)), "air_lock_area") ==
          0) {
        AnimatedModel_SetKeyEventValue((AnimatedModel *)sector->model, 2, 1, j);
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, j);
      }
    }
    sector_mode = (LevelView *)5;
    sector->mode = (signed char)(int)sector_mode;
    return sector_mode;
  case 1:
    mode = 4;
    sector13_mode = 4;
    sector16_mode = 4;
    if (STRCMP(name, "01_welcome_to_rapture_b_sector14") == 0) {
      for (k = 0; (model = sector->model)->unknown_88 > k; k++) {
        if (STRCMP(String_GetText((String *)((int)model->unknown_90 + 123 * k * 4 + 128)), "waterfalllighting") == 0) {
          AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, k);
        }
      }
      *(signed char *)&sector->mode = mode;
      return model;
    }
    if (STRCMP(name, "01_welcome_to_rapture_b_sector13") == 0) {
      for (m = 0; (model = sector->model)->unknown_88 > m; m++) {
        if (STRCMP(String_GetText((String *)((int)model->unknown_90 + 123 * m * 4 + 128)), "waterfalllighting") == 0) {
          AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, m);
        }
      }
      mode = sector13_mode;
      *(signed char *)&sector->mode = mode;
      return model;
    }
    result = (LevelView *)STRCMP(name, "01_welcome_to_rapture_b_sector16");
    if ((unsigned int)result != 0) {
      break;
    }
    for (n = 0; (model = sector->model)->unknown_88 > n; n++) {
      if (STRCMP(String_GetText((String *)((int)model->unknown_90 + 123 * n * 4 + 128)), "waterfalllighting") == 0) {
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, n);
      }
    }
    mode = sector16_mode;
    *(signed char *)&sector->mode = mode;
    return model;
  case 2:
    result = (LevelView *)STRCMP(name, "02_medical_pevilion_a_sector03");
    if ((unsigned int)result != 0) {
      break;
    }
    mesh_index = 0;
    for (;;) {
      model = sector->model;
      mode = 3;
      if (model->unknown_88 <= mesh_index) {
        break;
      }
      if (STRCMP(String_GetText((String *)((int)model->unknown_90 + 123 * mesh_index * 4 + 128)),
                 "01_leveractivation") == 0) {
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 2, mesh_index);
        AnimatedModel_PauseAnimation((AnimatedModel *)sector->model, 4, mesh_index);
        Level_OpenPrompt(sector->model, 0, mesh_index);
      }
      mesh_index++;
    }
    *(signed char *)&sector->mode = mode;
    return model;
  case 3:
    result = (LevelView *)STRCMP(name, "02_medical_pevilion_b_sector13");
    if ((unsigned int)result == 0) {
      for (p = 0; (result = sector->model)->unknown_88 > p; p++) {
        AnimatedModel_PauseAnimation((AnimatedModel *)result, 2, p);
        Level_OpenPrompt(sector->model, 0, p);
      }
      sector->mode = 3;
    } else {
    clear_mode:;
      sector->mode = 0;
    }
    break;
  case 6:
    if (STRCMP(name, "04_smugglers_hideout_sector10") != 0 && STRCMP(name, "04_smugglers_hideout_sector08") != 0 &&
        STRCMP(name, "04_smugglers_hideout_sector14") != 0) {
      result = (LevelView *)STRCMP(name, "04_smugglers_hideout_sector14");
      if ((unsigned int)result != 0) {
        goto clear_mode;
      }
    }
    for (q = 0; (result = sector->model)->unknown_88 > q; q++) {
      AnimatedModel_PauseAnimation((AnimatedModel *)result, 2, q);
      Level_OpenPrompt(sector->model, 0, q);
    }
    sector->mode = 3;
  case 4:
  case 5:
    break;
  }
  sector->mode = 0;
  return (LevelView *)(unsigned int)result;
}

// Runs everything in a room each frame, wakes the rooms next door and hints at a nearby revival chamber.
int Sector_Update(Sector *sector, int elapsed) {
  Vec3 to_chamber;
  Vec3 work;
  int level_number;
  char *name;
  Entity *first_oil;
  Entity *oil;
  App *app;
  unsigned int i;
  Match *slot;
  Entity *entity;
  unsigned char type;
  unsigned char kind;
  Match *moving_slot;
  Entity *moving_entity;
  Match *update_slot;
  RevivePoint *chamber;
  int delta_x;
  int chamber_y;
  int player_y;
  int chamber_z;
  int player_z;
  long long x_squared;
  int delta_z;
  long long z_squared;
  int distance_high;
  unsigned char borrow;
  Vec3 *player_facing;
  int facing;
  HintText *hints;
  int active_count;
  unsigned int neighbor_index;
  NeighbourEntry *neighbor_slot;
  long long z_low;
  long long x_low;

  level_number = GetApp()->game->level_number & 255;
  if (level_number == 2) {
    if (GetApp()->game->level->unknown_154 != 0) {
      GetApp()->game->level->unknown_16b = 1;
    }
  } else if (level_number == 0) {
    name = sector->name;
    if (STRCMP(name, "01_welcome_to_rapture_a_sector10") == 0 && GetApp()->game->level->unknown_84 == 0) {
      first_oil = Game_FindEntityByName(GetApp()->game, "oil_1");
      if (first_oil != NULL) {
        GetApp()->game->level->trail_source = first_oil;
        GetApp()->game->level->trail_timer = 50;
        GetApp()->game->level->unknown_84 = 1;
        Vec3_Copy(&GetApp()->game->level->trail_position, (Vec3 *)AT(int, first_oil, 440));
      }
    }
    if (STRCMP(name, "01_welcome_to_rapture_a_sector06") == 0 && *(int *)&GetApp()->game->level->unknown_88 == 0) {
      oil = Game_FindEntityByName(GetApp()->game, "oil_2");
      if (oil != NULL) {
        GetApp()->game->level->trail_source = oil;
        GetApp()->game->level->trail_timer = 50;
        *(int *)&GetApp()->game->level->unknown_88 = 1;
        app = GetApp();
        Vec3_Copy(&app->game->level->trail_position, (Vec3 *)AT(int, oil, 440));
      }
    }
  } else if (level_number == 6 && GetApp()->game->level->unknown_84 != 0) {
    oil = Game_FindEntityByName(GetApp()->game, "oil_1");
    GetApp()->game->level->trail_source = oil;
    GetApp()->game->level->trail_timer = 50;
    GetApp()->game->level->unknown_84 = 0;
    app = GetApp();
    Vec3_Copy(&app->game->level->trail_position, (Vec3 *)AT(int, oil, 440));
  }
  VCALL(sector->model, MODEL_UPDATE)(sector->model, 0, 1);
  if (sector->is_active != 0) {
    for (i = 0; *(unsigned int *)&sector->entities_2.count > i; i++) {
      slot = (Match *)&sector->entities_2.items[i];
      entity = slot->entity;
      if (entity->is_solid != 0) {
        type = *(signed char *)&entity->type;
        if (type != 25 || entity->is_stunned == 0) {
          if (entity->is_dead != NULL && type == 25) {
            kind = *(signed char *)&entity->unknown_17c;
            if (kind == 41) {
              EntityList_Append(&GetApp()->game->entities_in_water, entity);
            }
          }
          moving_slot = (Match *)&sector->entities_2.items[i];
          moving_entity = moving_slot->entity;
          if (moving_entity->is_hidden != 0) {
            EntityList_Append(&GetApp()->game->pending_sector_list_2, moving_entity);
          }
          update_slot = (Match *)&sector->entities_2.items[i];
          VCALL(update_slot->entity, ENTITY_UPDATE)(update_slot->entity, 0);
        }
      }
    }
  }
  if (Bounds_ContainsPoint((Bounds2 *)((int)sector + 624), sector->player_position) != 0) {
    if (sector->vita_chamber != NULL) {
      if (GetApp()->game->level->revive_point != sector->vita_chamber) {
        AT(int, sector->vita_chamber, 144) = 0;
      check_chamber:;
        if (Bounds_ContainsPoint(&sector->vita_chamber->bounds, sector->player_position) != 0) {
          GetApp()->game->level->revive_point = sector->vita_chamber;
          AT(int, sector->vita_chamber, 144) = 1;
        }
      } else if (AT(int, sector->vita_chamber, 144) == 0) {
        goto check_chamber;
      }
      chamber = sector->vita_chamber;
      VCALL(sector->player, ENTITY_GET_POSITION)(&work, sector->player);
      delta_x = chamber->unknown_0 - work.x;
      chamber_y = chamber->chamber_y;
      player_y = work.y;
      chamber_z = chamber->chamber_z;
      player_z = work.z;
      to_chamber.x = delta_x;
      to_chamber.y = chamber_y - player_y;
      to_chamber.z = chamber_z - player_z;
      x_squared = ((long long)delta_x >> 1) * ((long long)delta_x >> 1);
      x_low = x_squared >> 14;
      delta_z = to_chamber.z;
      work.z = (int)(x_squared >> 32) >> 14;
      z_squared = ((long long)delta_z >> 1) * ((long long)delta_z >> 1);
      z_low = z_squared >> 14;
      distance_high =
          work.z + ((int)(z_squared >> 32) >> 14) + ((unsigned int)((int)z_low + (int)x_low) < (unsigned int)z_low);
      borrow = (unsigned int)((int)z_low + (int)x_low) < *(const unsigned int *)&table_42;
      if (distance_high - (*(const int *)&table_43 + borrow) < 0 !=
          (distance_high < *(const int *)&table_43 != distance_high - *(const int *)&table_43 < 0 !=
           (distance_high - *(const int *)&table_43 < borrow !=
            distance_high - *(const int *)&table_43 - borrow < 0))) {
        to_chamber.y = 0;
        Vec3_Normalize(&to_chamber);
        player_facing = sector->player->facing;
        work.x = player_facing->x;
        work.y = player_facing->y;
        work.z = player_facing->z;
        facing = GetSignedAngle(&to_chamber, &work);
        if (facing < 0) {
          facing = -facing;
        }
        if (facing < 0xa0000) {
          hints = GetApp()->game->level->hints;
          work.x = 16;
          work.y = 1;
          HintText_Show(hints, "Vita-Chamber", 100, 100, 2, work.x, work.y);
        }
      }
    }
    sector->is_current = 1;
    Sector_SetVisible(sector, 1);
    neighbor_index = 0;
    active_count = GetApp()->game->water_sectors.count;
    for (; sector->neighbor_count > neighbor_index; neighbor_index = (neighbor_index + 1) & 255) {
      neighbor_slot = (NeighbourEntry *)&sector->neighbors.items[neighbor_index];
      Sector_SetVisible(neighbor_slot->sector, 1);
    }
    if (sector->neighbor_count + 1 != (active_count & 255)) {
      GetApp()->game->level->sectors_changed = 1;
    }
  }
  return 0;
}

// Takes a sector out of the game's list and frees everything it holds.
int Sector_Destroy(Sector *sector, int free_memory) {
  Game *game;
  unsigned int sector_count;
  unsigned int index;
  RevivePoint *chamber;
  int result;

  sector->triangle_count = (int *)Sector_methods;
  sector->entities_2.count = 0;
  sector->neighbors.count = 0;
  if (sector->model != NULL) {
    VCALL(sector->model, OBJECT_DESTROY)(sector->model, 1);
    sector->model = NULL;
  }
  game = GetApp()->game;
  sector_count = game->sectors.count;
  index = 0;
  while (sector_count > index) {
    if (game->sectors.items[index] != sector) {
      index++;
      continue;
    }
  next_step:;
    if (index != -1) {
      for (;;) {
        index++;
        if (*(unsigned int *)&game->sectors.count <= index) {
          break;
        }
        *(int *)((int)&game->sectors.items[index] - 4) = (int)game->sectors.items[index];
      }
      game->sectors.count--;
    }
    chamber = sector->vita_chamber;
    if (chamber != NULL) {
      BoundingBox_Destroy((BoundingBox *)&chamber->bounds, 0);
      operator_delete((int)chamber);
      sector->vita_chamber = NULL;
    }
    sector->nav_node_count = 0;
    sector->unknown_30c = (int)IntList_methods;
    if (sector->nav_nodes != NULL) {
      FREE(sector->nav_nodes);
      sector->nav_nodes = NULL;
    }
    BoundingBox_Destroy((BoundingBox *)((int)sector + 624), 0);
    *(int *)&sector->neighbors = (int)IntList_methods2;
    if (sector->neighbors.items != NULL) {
      FREE(sector->neighbors.items);
      sector->neighbors.items = NULL;
    }
    PtrList_Destroy((List4 *)&sector->doors, 0);
    result = PtrList_Destroy((List4 *)&sector->entities_2, 0);
    if (free_memory != 0) {
      return operator_delete((int)sector);
    }
    return result;
  }
  index = -1;
  goto next_step;
}
