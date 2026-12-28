// A level while it's played: loading it step by step, updating it and drawing it.

#include "bioshock.h"

Level::Level() {
  Array_Construct((int)&unknown_90, (int)&tip_zone_min_x, 12, (int)Vec3_Create);
  PtrList_Create(&pending_sector_list);
  unknown_254 = (int)List14_methods;
  unknown_264 = 16;
  capacity = 0;
  pending_sectors = (NewSector **)MALLOC(0);
  pending_sector_count = 0;
  PtrList_Create(&props);
  is_part_finished = 0;
  GetApp()->game->engine->log->Print((char *)download_name_format, 1);
  unknown_44.z = 0;
  engine = GetApp()->game->engine;
  renderer = GetApp()->game->engine->renderer;
  coming_back = 0;
  hints = new HintText();
  unknown_154 = 0;
  unknown_1f4 = 1;
  unknown_158 = 0;
  unknown_16b = 0;
  countdown_icon = NULL;
  frame = 0;
  trail_timer = -1;
  trail_source = NULL;
  if (quad != NULL) {
    delete quad;
    quad = NULL;
  }
  if (quad_2 != NULL) {
    delete quad_2;
    quad_2 = NULL;
  }
  quad = NULL;
  unknown_44.y = 1;
  unknown_3c = 0;
  unknown_128 = 0;
  CreateFadeQuad();
  is_download_debug_shown = 0;
  unknown_130 = 0;
  GetApp()->game->unknown_2e4 = 0;
}

void Level::CreateFadeQuad() {
  Vec3 corner_top_left;
  Vec3 corner_bottom_left;
  Vec3 corner_top_right;
  Vec3 corner_bottom_right;
  int visible;
  App *app;
  int height;
  App *app2;

  fade_quad = new Quad(GetApp()->game->engine);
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
  fade_delta = 0;
  fade_step = 0;
  visible = 1;
  fade_alpha = 1;
  fade_position = Color_Create(NULL, 0, 0, 0, 0);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  fade_quad->SetScale(app2->game->engine->renderer->GetWidth() * 0x10000, height * 0x10000, 0x10000);
  fade_quad->SetColour(14268, 34374, 10377, 0x4f2c0 * fade_alpha / 1000);
  fade_quad->SetTranslation(0, 0, 0);
  fade_quad->SetCorners(&corner_top_left, &corner_bottom_left, &corner_top_right, &corner_bottom_right);
  fade_quad->blend_mode = 1;
  fade_quad->is_blended = visible;
}

void Level::AddActiveEntity(TriggerZone *entity) {
  unsigned int count;
  unsigned int i;
  int *slot;

  count = (*(PendingSectorList *)&props).count;
  for (i = 0; count > i; i++) {
    slot = (int *)&(*(PendingSectorList *)&props).items[i];
    if (*slot == (int)entity) {
      return;
    }
  }
  entity->is_stunned = 1;
  EntityList_Append((PendingSectorList *)&props, entity);
}

int Level::ApplySectorChanges() {
  unsigned int i;
  UsedEntry *entry;
  UsedEntry *used_entry;
  int *slot;

  for (i = 0; *(unsigned int *)&pending_sector_count > i; i++) {
    is_sector_change_pending = 1;
    entry = (UsedEntry *)&pending_sectors[i];
    new_sector = entry->new_sector;
    unknown_148 = 1;
    used_entry = (UsedEntry *)&pending_sectors[i];
    used_entry->new_sector = NULL;
    slot = (int *)&(*(PendingSectorList *)&pending_sector_list).items[i];
    *slot = 0;
  }
  (*(PendingSectorList *)&pending_sector_list).count = 0;
  pending_sector_count = 0;
  return 0;
}

// Switches on whatever a tonic does, on the player, a plasmid or the wrench.
BrewHelpers *Level::ApplyTonic(unsigned int tonic) {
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

  helpers = (BrewHelpers *)GET_HELPER();
  switch (tonic) {
  default:
    return helpers;
  case 17:
    plasmid = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->electrobolt;
    break;
  case 18:
    plasmid = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->incinerate;
    break;
  case 19:
    plasmid = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->telekinesis;
    break;
  case 2:
    second_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    second_player->lockmem = (Function)1;
    return second_player;
  case 3:
    app2 = helpers->GetAppInstance();
    return (BrewHelpers *)app2->game->level->player->wrench->UseAmmo(3);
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
    return (BrewHelpers *)app->game->level->player->wrench->UseAmmo(11);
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

void Level::ChangeState(int state, int timer) {
  BrewHelpers *helpers;
  Function handler;

  GetApp();
  if (this->state == 18) {
    if (previous_state != 34 && previous_state != 16 && state != 5 && state != 19) {
      if (previous_state == 30) {
        if (state != 30) {
          if (GetApp()->game->state != 0) {
            return;
          }
        } else {
          goto finish_fade;
        }
      }
      if (previous_state == 17 && state != 17) {
        return;
      }
    } else {
      return;
    }
  }
finish_fade:;
  FinishFade(state);
  helpers = (BrewHelpers *)player;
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
  if (this->state != state) {
    if (this->state == 5 || this->state == 19) {
      this->state = 35;
    }
    *(signed char *)&previous_state = *(signed char *)&this->state;
    saved_state_timer = state_timer;
  }
  if ((previous_state == 5 || previous_state == 19) && AT(int, helpers, 712) != 0) {
    ((Player *)helpers)->SetUseTarget(0, (Entity *)AT(int, helpers, 712));
  }
  this->state = (signed char)state;
  state_timer = timer;
}

// Probes around an entity's feet for ground and tells it whether to stand or fall.
void Level::CheckEntityFloor(EntityView2 *entity) {
  Vec3 facing;
  Vec3 facing_copy;
  Vec3 bottom;
  Vec3 top;
  Vec3 bottom_start;
  Vec3 top_start;
  Vec3 *facing_vector;
  RayHit *hit;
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
  facing.Copy2(&bottom);
  Entity_GetFacing(&bottom, (Entity *)entity);
  facing_copy.Copy2(&bottom);
  located_entity = entity;
  GET_POSITION(located_entity, &bottom);
  top.x = bottom.x;
  top.y = bottom.y;
  top.z = bottom.z;
  top.y += entity->unknown_90;
  if (entity->unknown_4 == 0 && *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count >= 1) {
    if (GetApp()->game->level_number == 0) {
      if (STRCMP(((char *)((int)(*(*(Sectors *)&GetApp()->game->list_4).items) + 4)),
                 "01_welcome_to_rapture_a_sector05") != 0 &&
          entity->unknown_90 == 0x30000) {
        top.y += 0x80000;
      }
    } else if (entity->unknown_90 == 0x30000) {
      top.y += 0x80000;
    }
  }
  bottom.y = entity->unknown_9c - 0x50000;
  bottom_start.Copy2(&bottom);
  top_start.Copy2(&top);
  hit = collision->TraceGround(&top, &bottom, entity);
  if (*(char *)hit == 0) {
    ahead_x = (facing.x >> 6) * 2048 >> 10;
    top.x += ahead_x * 64;
    ahead_z = (facing.z >> 6) * 2048 >> 10;
    top.z += ahead_z * 64;
    bottom.x += ahead_x * 64;
    bottom.z += ahead_z * 64;
    hit = collision->TraceGround(&top, &bottom, entity);
    if (*(char *)hit == 0) {
      back_x = (-facing.x >> 6) * 4096 >> 10;
      top.x += back_x * 64;
      back_z = (-facing.z >> 6) * 4096 >> 10;
      top.z += back_z * 64;
      bottom.x += back_x * 64;
      bottom.z += back_z * 64;
      hit = collision->TraceGround(&top, &bottom, entity);
      if (*(char *)hit == 0) {
        top.Copy2(&top_start);
        top.x += ((facing_copy.x >> 6) * 2048 >> 10) * 64;
        top.z += ((facing_copy.z >> 6) * 2048 >> 10) * 64;
        bottom.Copy2(&bottom_start);
        facing_z = facing_copy.z;
        bottom.x += ((facing_copy.x >> 6) * 2048 >> 10) * 64;
        bottom.z += ((facing_z >> 6) * 2048 >> 10) * 64;
        hit = collision->TraceGround(&top, &bottom, entity);
        if (*(char *)hit == 0) {
          hit = NULL;
          message = 3;
          dispatcher = (int)GetApp()->game->dispatcher;
        } else {
          dispatcher = (int)GetApp()->game->dispatcher;
          message = 1;
        }
      } else {
        dispatcher = (int)GetApp()->game->dispatcher;
        message = 1;
      }
    } else {
      dispatcher = (int)GetApp()->game->dispatcher;
      message = 1;
    }
  } else {
    dispatcher = (int)GetApp()->game->dispatcher;
    message = 1;
  }
  SendEntityEvent(dispatcher, (Entity *)entity, (Entity *)entity, 0, message, (char *)hit);
}

// Casts rays along an entity's step and reports what it bumps into.
void Level::CheckEntityMove(Entity *entity) {
  Vec3 from;
  Vec3 to;
  Vec3 facing;
  Vec3 movement;
  int side_x;
  int side_z;
  RayHit *hit;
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

  unknown_3c = 0;
  unknown_44.x = 0;
  from.x = entity->previous_position.x;
  from.y = entity->previous_position.y;
  from.z = entity->previous_position.z;
  located_entity = entity;
  GET_POSITION(located_entity, &to);
  Entity_GetFacing(&facing, entity);
  side_x = entity->right->x;
  side_z = entity->right->z;
  movement.Subtract(&to, &from);
  movement.Normalize();
  to.x += ((to.x - from.x) * 16 >> 10) * 64;
  to.z += ((to.z - from.z) * 16 >> 10) * 64;
  unknown_40 = 0;
  hit = collision->TraceMovement(&from, &to, entity, NULL);
  if (hit->kind == 0 || hit->kind == 3) {
    from.y = (int)entity->height / 3 + from.y;
    to.y = (int)entity->height / 3 + to.y;
    unknown_40 = 1;
    hit = collision->TraceMovement(&from, &to, entity, NULL);
    if (hit->kind == 0 || hit->kind == 3) {
      angle = (int)facing.Dot(&movement);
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
      unknown_40 = 2;
      hit = collision->TraceMovement(&from, &to, entity, NULL);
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
        unknown_40 = 3;
        hit = collision->TraceMovement(&from, &to, entity, NULL);
      }
    }
  }
  if (entity->type == 0) {
    AT(Camera *, entity, 696)->SetForward(facing.x, facing.y, facing.z);
    AT(Camera *, entity, 696)->UpdateAxes(1);
  }
  if (hit->kind == 1) {
    dispatcher = (int)GetApp()->game->dispatcher;
    receiver = entity;
  } else {
    if (hit->kind != 2) {
      return;
    }
    dispatcher = (int)GetApp()->game->dispatcher;
    receiver = hit->entity;
    hit = NULL;
  }
  SendEntityEvent(dispatcher, receiver, entity, 0, 2, (char *)hit);
}

int Level::DeactivateByName(String *name) {
  int name_copy;
  int count;
  int index;
  int missed_data;
  int result;
  FoundEntry *entry;
  FoundEntry *found_entry;
  int found_data;

  String_CopyConstruct((String *)&name_copy, name);
  count = this->count;
  index = 0;
  while (index < count) {
    entry = (FoundEntry *)&threat[index];
    if (((String *)((int)entry->threat + 40))->Equals((String *)&name_copy) == 0) {
      index++;
      continue;
    }
  next_step:;
    found_entry = (FoundEntry *)&threat[index];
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
int Level::Draw() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int position[3];
    int sphere[5];
    LateIndices late_indices;
  } together;
  auto &position = together.position;
  auto &sphere = together.sphere;
  auto &late_indices = together.late_indices;
#else
  LateIndices late_indices;
  int sphere[5];
  int position[3];
#endif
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
  MatrixGroup *frustum;
  int plane;
  int distance;
  int radius;
  int visibility;
  int is_at_origin;
  Entity *located_entity;
  Entity *drawn_entity;

  switch (*(signed char *)&state) {
  default:
    helpers = (BrewHelpers *)player;
    if (helpers == NULL || IsWorldVisible() == 0) {
      return 0;
    }
    if (pause_menu->shown_page != 0) {
      return 1;
    }
    switch (player->active_hand) {
    case 2:
      if (player->plasmid_index == 0) {
        break;
      }
    case 1:
      Renderer_SetEffectMode(7);
      player->Render();
      Renderer_SetEffectMode(0);
      break;
    }
    late_count = 0;
    sphere[4] = (*(PendingSectorList *)&GetApp()->game->list_2).count & 255;
    Renderer_SetEffectMode(4);
    for (i = 0; (unsigned int)i < (unsigned int)sphere[4]; i = (unsigned int)i + 1 & 255) {
      entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[(unsigned int)i];
      entity = entry->entity;
      if (entity->is_solid != 0) {
        located_entity = entity;
        GET_POSITION(located_entity, (Vec3 *)position);
        ((Vec3 *)sphere)->Copy2((Vec3 *)position);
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
        if (entity->is_active != 0 && (draw_mode == 0 || draw_mode == 2)) {
          plane = 0;
          frustum = GetApp()->game->engine->camera->projection;
          do {
            distance = Plane_DistanceToPoint((Plane *)&((S3797 *)((int)frustum + 0))[plane + 2], (Point8 *)sphere);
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
                  drawn_entity->Render();
                } else if (type != 0 && type != 20) {
                  drawn_entity = entity;
                  drawn_entity->Render();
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
    renderer->RenderNode();
    Renderer_SetEffectMode(0);
    for (j = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > j; j = (j + 1) & 255) {
      sector = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[j];
      Area_UpdateVisibleEntities(sector->area);
    }
    for (k = 0; *(unsigned int *)&(*(PendingSectorList *)&props).count > k; k = (k + 1) & 255) {
      object_slot = (ObjectSlot *)&(*(PendingSectorList *)&props).items[k];
      if (object_slot->unknown_0->unknown_74 != 0) {
        object_methods = object_slot->unknown_0->object_methods;
        draw_offset = object_methods->draw_offset;
        METHOD(METHOD_ADDRESS(draw_offset, object_methods))(object_slot->unknown_0);
      }
    }
    Renderer_SetEffectMode(0);
    if (player->active_hand == 2) {
      plasmid_index = player->plasmid_index;
      if (plasmid_index == 0) {
        Renderer_SetEffectMode(7);
        player->Render();
        Renderer_SetEffectMode(0);
      }
    }
    Hud_Render((BrewHelpers *)player);
    effects->UpdateAndRender();
    if (late_count != 0) {
      for (m = 0; m < late_count; m = (m + 1) & 255) {
        late_index = *(signed char *)((int)&late_indices + m);
        late_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[late_index];
        ((Screen *)late_entry->entity)->DrawBackground(late_index);
      }
    }
    Checkpoints_Render(checkpoints, 0);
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

int Level::DrawDownloadDebug(int unused) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int style[3];
    int path_parts[2];
    char number[8];
    char name[16];
  } together;
  auto &style = together.style;
  auto &path_parts = together.path_parts;
  auto &number = together.number;
  auto &name = together.name;
#else
  char name[16];
  char number[8];
  int path_parts[2];
  int style[3];
#endif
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  if (is_download_debug_shown != 0) {
    required_title_drawer = GetApp()->game->text;
    *style = 14;
    style[1] = 1;
    required_title_drawer->DrawText("Dat Required", 0, 20, *style, style[1]);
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
      if (is_download_debug_shown != 0) {
        required_drawer = GetApp()->game->text;
        *style = 10;
        style[1] = 1;
        required_drawer->DrawText(name, 0, required_count * 10 + 40, *style, style[1]);
      }
    }
    required_index = (short)(required_index + 1);
  }
  if (is_download_debug_shown != 0) {
    available_title_drawer = GetApp()->game->text;
    *style = 14;
    style[1] = 1;
    available_title_drawer->DrawText("Dat Available", 0, 100, *style, style[1]);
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
      if (is_download_debug_shown != 0) {
        available_drawer = GetApp()->game->text;
        *style = 10;
        style[1] = 1;
        available_drawer->DrawText(name, 0, available_count * 10 + 110, *style, style[1]);
      }
    }
    available_index = (short)(available_index + 1);
  }
  if (is_download_debug_shown != 0) {
    loaded_title_drawer = GetApp()->game->text;
    *style = 14;
    style[1] = 1;
    loaded_title_drawer->DrawText("Dat Loaded", 0, 180, *style, style[1]);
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
    ((String *)path_parts)->AssignLimited((ImageSource *)style, 0);
    if (style[2] != 0) {
      operator delete[]((void *)style[1]);
    }
    is_loaded = resources->IsArchiveOpen((BoundingBox *)path_parts);
    old_path = *path_parts;
    FREE(old_path);
    if (is_loaded != 0) {
      loaded_count = (loaded_count + 1) & 255;
      is_shown = is_download_debug_shown;
      if (is_shown != 0) {
        loaded_drawer = GetApp()->game->text;
        *style = 10;
        style[1] = 1;
        loaded_drawer->DrawText(name, 0, loaded_count * 10 + 190, *style, style[1]);
      }
    }
    loaded_index = (short)(loaded_index + 1);
  }
  GetApp()->game->downloads->Draw();
  return 1;
}

int Level::DrawDownloadFailed(int unused) {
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  title_x = (app2->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("Download Failed!", title_x, height >> 1, 14, 1);
  if (GetApp()->game->downloads->had_bad_file == 1) {
    app3 = GetApp();
    retry_y = (app3->game->engine->renderer->GetHeight() >> 1) + 40;
    app4 = GetApp();
    retry_x = (app4->game->engine->renderer->GetWidth() >> 1) + 125;
    GetApp()->game->text->DrawText("Re Try Later!", retry_x, retry_y, 14, 1);
  }
  app5 = GetApp();
  ok_height = app5->game->engine->renderer->GetHeight();
  app6 = GetApp();
  ok_x = (app6->game->engine->renderer->GetWidth() >> 1) + 125;
  GetApp()->game->text->DrawText("Press OK", ok_x, ok_height - 20, 10, 1);
  return 1;
}

int Level::DrawDownloadPrompt(int unused) {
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  width = app2->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Level Download", width >> 1, height - 250, 14, 1);
  y1 = 75;
  app3 = GetApp();
  width1 = app3->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("This game requires you to download", width1 >> 1, y1, 10, 1);
  y2 = 90;
  app4 = GetApp();
  width2 = app4->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("the next level Over-The-Air.", width2 >> 1, y2, 10, 1);
  y3 = 105;
  GetApp()->game->downloads->CountMissingBytes();
  app5 = GetApp();
  SPRINTF(
      text, "Data size is %d KB.",
      (int)(app5->game->downloads->bytes_needed + ((unsigned int)(app5->game->downloads->bytes_needed >> 31) >> 22)) >>
          10);
  app6 = GetApp();
  width3 = app6->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText(text, width3 >> 1, y3, 10, 1);
  y4 = 120;
  app7 = GetApp();
  width4 = app7->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Please note: Standard airtime charges,", width4 >> 1, y4, 10, 1);
  y5 = 135;
  app8 = GetApp();
  width5 = app8->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("as per pricedata plan, are applicable for", width5 >> 1, y5, 10, 1);
  y6 = 150;
  app9 = GetApp();
  width6 = app9->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("data thus transferred.", width6 >> 1, y6, 10, 1);
  download_y = 180;
  helpers = (BrewHelpers *)GET_HELPER();
  if (is_first_choice == 1) {
    app10 = helpers->GetAppInstance();
    download_x = app10->game->engine->renderer->GetWidth() >> 1;
    download_colour = 13;
    download_drawer = GetApp()->game->text;
  } else {
    app11 = helpers->GetAppInstance();
    download_x = app11->game->engine->renderer->GetWidth() >> 1;
    download_drawer = GetApp()->game->text;
    download_colour = 14;
  }
  download_drawer->DrawText("Download", download_x, download_y, download_colour, 1);
  cancel_y = 210;
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (is_second_choice == 1) {
    app12 = helpers2->GetAppInstance();
    cancel_x = app12->game->engine->renderer->GetWidth() >> 1;
    cancel_colour = 13;
    cancel_drawer = GetApp()->game->text;
  } else {
    app13 = helpers2->GetAppInstance();
    cancel_x = app13->game->engine->renderer->GetWidth() >> 1;
    cancel_drawer = GetApp()->game->text;
    cancel_colour = 14;
  }
  cancel_drawer->DrawText("Cancel", cancel_x, cancel_y, cancel_colour, 1);
  return 1;
}

int Level::DrawFreeSpaceScreen(int unused) {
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  height = app->game->engine->renderer->GetHeight();
  app2 = GetApp();
  width = app2->game->engine->renderer->GetWidth();
  GetApp()->game->text->DrawText("Level Download", width >> 1, height - 250, 14, 1);
  if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
    helpers = (BrewHelpers *)GET_HELPER();
    if (is_first_choice == 1) {
      app3 = helpers->GetAppInstance();
      delete_y = (app3->game->engine->renderer->GetHeight() >> 1) - 15;
      app4 = GetApp();
      delete_x = app4->game->engine->renderer->GetWidth() >> 1;
      delete_colour = 13;
      delete_drawer = GetApp()->game->text;
    } else {
      app5 = helpers->GetAppInstance();
      delete_y = (app5->game->engine->renderer->GetHeight() >> 1) - 15;
      app6 = GetApp();
      delete_x = app6->game->engine->renderer->GetWidth() >> 1;
      delete_drawer = GetApp()->game->text;
      delete_colour = 14;
    }
    delete_drawer->DrawText("Delete previous level and download", delete_x, delete_y, delete_colour, 1);
    helpers2 = (BrewHelpers *)GET_HELPER();
    if (is_second_choice == 1) {
      app7 = helpers2->GetAppInstance();
      exit_y = (app7->game->engine->renderer->GetHeight() >> 1) + 15;
      app8 = GetApp();
      exit_width = app8->game->engine->renderer->GetWidth();
      GetApp()->game->text->DrawText("Exit game and manually", exit_width >> 1, exit_y, 13, 1);
      app9 = GetApp();
      create_y = (app9->game->engine->renderer->GetHeight() >> 1) + 30;
      app10 = GetApp();
      create_x = app10->game->engine->renderer->GetWidth() >> 1;
      app11 = GetApp();
      create_drawer = app11->game->text;
      create_colour = 13;
    } else {
      app12 = helpers2->GetAppInstance();
      exit_y_off = (app12->game->engine->renderer->GetHeight() >> 1) + 15;
      app13 = GetApp();
      exit_width_off = app13->game->engine->renderer->GetWidth();
      GetApp()->game->text->DrawText("Exit game and manually", exit_width_off >> 1, exit_y_off, 14, 1);
      app14 = GetApp();
      create_y = (app14->game->engine->renderer->GetHeight() >> 1) + 30;
      app15 = GetApp();
      create_x = app15->game->engine->renderer->GetWidth() >> 1;
      create_colour = 14;
      create_drawer = GetApp()->game->text;
    }
  } else {
    app16 = GetApp();
    only_exit_y = (app16->game->engine->renderer->GetHeight() >> 1) + 15;
    app17 = GetApp();
    only_exit_width = app17->game->engine->renderer->GetWidth();
    GetApp()->game->text->DrawText("Exit game and manually", only_exit_width >> 1, only_exit_y, 13, 1);
    app18 = GetApp();
    create_y = (app18->game->engine->renderer->GetHeight() >> 1) + 30;
    app19 = GetApp();
    create_x = app19->game->engine->renderer->GetWidth() >> 1;
    app11 = GetApp();
    create_drawer = app11->game->text;
    create_colour = 13;
  }
  create_drawer->DrawText("create space on phone", create_x, create_y, create_colour, 1);
  return 1;
}

int Level::DrawNoWeaponScreen() {
  App *app;
  int height;
  App *app2;
  int second_y;
  App *app3;
  int ok_height;

  overlay->SpriteRender(0);
  app = GetApp();
  height = app->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("You do not have any weapons", 10, height >> 1, 10, 1);
  app2 = GetApp();
  second_y = (app2->game->renderer->GetHeight() >> 1) + 15;
  GetApp()->game->text->DrawText("equipped currently.", 10, second_y, 10, 1);
  app3 = GetApp();
  ok_height = app3->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Press OK", 10, ok_height - 20, 10, 1);
  return 1;
}

int Level::DrawOverlay() {
  int entity_count;
  unsigned int index;
  EntityEntry *active_entry;
  EntityEntry *visible_entry;
  EntityEntry *type_entry;
  EntityEntry *draw_entry;

  if (DrawState() != 0) {
    return 0;
  }
  UpdatePhotograph();
  loot_window->DrawStatusPanel();
  loot_window->DrawDollarCounter();
  loot_window->DrawAdamCounter();
  messages->Draw();
  player->ammo_panel->Draw();
  tutorial->DrawOverlay();
  hints->Draw();
  index = 0;
  entity_count = (*(PendingSectorList *)&GetApp()->game->list_2).count;
  for (; index < (unsigned int)(entity_count & 255); index = (index + 1) & 255) {
    active_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
    if (active_entry->entity->is_solid != 0) {
      visible_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
      if (visible_entry->entity->is_active != 0) {
        type_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
        if (type_entry->entity->type == 20) {
          draw_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
          draw_entry->entity->Render();
        }
      }
    }
  }
  Checkpoints_Render(checkpoints, 1);
  return 0;
}

int Level::DrawReviveScreen() {
  App *app;
  App *app2;
  int height;
  App *app3;
  int second_y;
  App *app4;
  int ok_height;

  app = GetApp();
  app->game->sound->Stop();
  overlay->SpriteRender(0);
  app2 = GetApp();
  height = app2->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("You are being REVIVED at a", 10, height >> 1, 10, 1);
  app3 = GetApp();
  second_y = (app3->game->renderer->GetHeight() >> 1) + 15;
  GetApp()->game->text->DrawText("Vita-Chamber", 10, second_y, 10, 1);
  app4 = GetApp();
  ok_height = app4->game->renderer->GetHeight();
  GetApp()->game->text->DrawText("Press OK", 10, ok_height - 20, 10, 1);
  return 0;
}

// Says how much room the next level needs and lets the player delete older ones to make it.
int Level::DrawSpaceRequired(int unused) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int scratch;
    char line[12];
    char text[84];
    int name_list;
    int names[1];
    int last_name;
    int name_list_end;
    int sizes[2];
    Request request;
  } together;
  auto &scratch = together.scratch;
  auto &line = together.line;
  auto &text = together.text;
  auto &name_list = together.name_list;
  auto &names = together.names;
  auto &last_name = together.last_name;
  auto &name_list_end = together.name_list_end;
  auto &sizes = together.sizes;
  auto &request = together.request;
#else
  Request request;
  int sizes[2];
  int name_list_end;
  int last_name;
  int names[1];
  int name_list;
  char text[84];
  char line[12];
  int scratch;
#endif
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

  GetApp()->game->screens->pause_background->SpriteRender(0);
  app = GetApp();
  free_space = VCALL(app->game->engine->files, FILE_GET_POSITION)(app->game->engine->files);
  key_number = 1;
  GetApp()->game->downloads->free_space = free_space;
  memcpy(&request, (void *)download_request_defaults, 14);
  sizes[1] = GetApp()->game->level_number & 255;
  *sizes = GetDownloadSize();
  request.position = (Position9 *)sizes;
  request.coder = (BoundingBox *)&last_name;
  request.name_list_end = (int)&name_list_end;
  request.name_list = (int)&name_list;
  pair = 0;
  do {
    Array_Construct((int)names, (int)request.position, 4, (int)Pointer_Create);
    memcpy(line, (void *)download_title_defaults, 100);
    found_size = 0;
    name_index = 0;
    do {
      String_Create2((String *)&scratch, (char *)download_name_format, NULL);
      ((BoundingBox *)&names[name_index])->StringAssign(&scratch);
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
        ((BoundingBox *)names)->StringAssign(&scratch);
        old_welcome = scratch;
        FREE(old_welcome);
        SPRINTF(line, "WELCOME TO RAPTURE");
        break;
      case 2:
      case 3:
        name_count = 1;
        String_CreateFromTextCopy((String *)&scratch, "bio4.dat", NULL);
        ((BoundingBox *)names)->StringAssign(&scratch);
        old_medical = scratch;
        FREE(old_medical);
        SPRINTF(line, "MEDICAL PAVILION");
        break;
      case 4:
      case 5:
        name_count = 1;
        String_CreateFromTextCopy((String *)&scratch, "bio6.dat", NULL);
        ((BoundingBox *)names)->StringAssign(&scratch);
        old_bounty = scratch;
        FREE(old_bounty);
        SPRINTF(line, "NEPTUNE'S BOUNTY");
        break;
      case 6:
        name_count = 2;
        String_Create2((String *)&scratch, (char *)download_name_format, NULL);
        ((BoundingBox *)names)->StringAssign(&scratch);
        old_first = scratch;
        FREE(old_first);
        String_CreateFromTextCopy((String *)&scratch, "bio7.dat", NULL);
        request.coder->StringAssign(&scratch);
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
          if (GetApp()->game->resources->IsArchiveOpen(file_name) != 0) {
            GetApp()->game->resources->CloseArchive(file_name);
          }
          app3 = GetApp();
          VCALL(app3->game->engine->files, FILE_REMOVE)(app3->game->engine->files, file_name);
        }
        if (GetApp()->game->HasFreeSpace(*sizes) != 0) {
          ChangeState(26, 10);
        }
      }
      if (sizes[1] != pair) {
        key_number = (short)(key_number + 1) & 255;
      }
    }
    Array_Destruct(request.name_list_end, request.name_list, -4, (int)String_Destroy);
    pair += 2;
  } while (pair < 7);
  memcpy(text, (void *)download_text_defaults, 100);
  app4 = GetApp();
  space_left = VCALL(app4->game->engine->files, FILE_GET_POSITION)(app4->game->engine->files);
  GetApp()->game->downloads->free_space = space_left;
  space_short = *sizes - GetApp()->game->downloads->free_space;
  if ((space_short == 0 || space_short < 0) && GetApp()->game->HasFreeSpace(*sizes) != 0) {
    ChangeState(26, 10);
  }
  SPRINTF(text, "Space Required : %d", *sizes);
  app5 = GetApp();
  required_height = VCALL(app5->game->engine->renderer, RENDERER_GET_HEIGHT)(app5->game->engine->renderer);
  app6 = GetApp();
  required_width = VCALL(app6->game->engine->renderer, RENDERER_GET_WIDTH)(app6->game->engine->renderer);
  required_drawer = GetApp()->game->text;
  scratch = 14;
  *(int *)line = 1;
  required_drawer->DrawText(text, required_width >> 1, required_height - 230, scratch, *(int *)line);
  app7 = GetApp();
  more_height = VCALL(app7->game->engine->renderer, RENDERER_GET_HEIGHT)(app7->game->engine->renderer);
  app8 = GetApp();
  more_width = VCALL(app8->game->engine->renderer, RENDERER_GET_WIDTH)(app8->game->engine->renderer);
  more_drawer = GetApp()->game->text;
  *(int *)line = 1;
  more_drawer->DrawText("No More Level Data", more_width >> 1, more_height - 250, scratch, *(int *)line);
  helpers = (BrewHelpers *)GET_HELPER();
  if (is_first_choice == 1) {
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
  menu_drawer->DrawText("Go to Main Menu", menu_x, menu_y, scratch, *(int *)line);
  helpers2 = (BrewHelpers *)GET_HELPER();
  if (is_second_choice == 1) {
    app13 = helpers2->GetAppInstance();
    exit_y = (VCALL(app13->game->engine->renderer, RENDERER_GET_HEIGHT)(app13->game->engine->renderer) >> 1) + 15;
    app14 = GetApp();
    exit_width = VCALL(app14->game->engine->renderer, RENDERER_GET_WIDTH)(app14->game->engine->renderer);
    exit_drawer = GetApp()->game->text;
    scratch = 13;
    *(int *)line = 1;
    exit_drawer->DrawText("Exit game and manually", exit_width >> 1, exit_y, scratch, *(int *)line);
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
    other_exit_drawer->DrawText("Exit game and manually", other_exit_width >> 1, other_exit_y, scratch, *(int *)line);
    app19 = GetApp();
    create_y = (VCALL(app19->game->engine->renderer, RENDERER_GET_HEIGHT)(app19->game->engine->renderer) >> 1) + 30;
    app20 = GetApp();
    create_x = VCALL(app20->game->engine->renderer, RENDERER_GET_WIDTH)(app20->game->engine->renderer) >> 1;
    create_drawer = GetApp()->game->text;
    create_colour = 14;
  }
  scratch = create_colour;
  *(int *)line = 1;
  create_drawer->DrawText("create space on phone", create_x, create_y, scratch, *(int *)line);
  return 1;
}

// Draws and runs whichever screen is sitting over the game: tips, looting, hacking, shop and so on.
int Level::DrawState() {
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

  if (state_timer <= 0) {
    return 0;
  }
  state = this->state;
  shop_delay = 100;
  helpers = (BrewHelpers *)GET_HELPER();
  switch (state) {
  default:
    break;
  case 2:
    app4 = helpers->GetAppInstance();
    app4->game->sound->Stop();
    if (overlay != NULL) {
      overlay->SpriteRender(0);
    }
    choice_y1 = 100;
    GetApp()->game->text->DrawText("CHOOSE to RESCUE or HARVEST", 10, choice_y1, 10, 1);
    choice_y2 = 125;
    GetApp()->game->text->DrawText("If you harvest, you get MORE", 10, choice_y2, 10, 1);
    choice_y3 = 140;
    GetApp()->game->text->DrawText("ADAM to spend on plasmids, but she", 10, choice_y3, 10, 1);
    choice_y4 = 155;
    GetApp()->game->text->DrawText("will NOT SURVIVE the process.", 10, choice_y4, 10, 1);
    choice_y5 = 173;
    GetApp()->game->text->DrawText("If you rescue, you get LESS ADAM,", 10, choice_y5, 10, 1);
    choice_y6 = 188;
    GetApp()->game->text->DrawText("but Tenenbaum has promised to", 10, choice_y6, 10, 1);
    choice_y7 = 203;
    GetApp()->game->text->DrawText("make it WORTH YOUR WHILE.", 10, choice_y7, 10, 1);
    app5 = GetApp();
    choice_height = app5->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("Press OK", 10, choice_height - 20, 10, 1);
    GetApp()->game->level->is_choice_tip_shown = 1;
    break;
  case 31:
    app2 = helpers->GetAppInstance();
    app2->game->sound->Stop();
    if (overlay != NULL) {
      overlay->SpriteRender(0);
    }
    ahead_y1 = 115;
    GetApp()->game->text->DrawText("There is another LITTLE SISTER", 30, ahead_y1, 10, 1);
    ahead_y2 = 130;
    GetApp()->game->text->DrawText("ahead.", 30, ahead_y2, 10, 1);
    ahead_y3 = 155;
    GetApp()->game->text->DrawText("To get the ADAM from her, you", 30, ahead_y3, 10, 1);
    ahead_y4 = 170;
    GetApp()->game->text->DrawText("must deal with her BIG DADDY", 30, ahead_y4, 10, 1);
    ahead_y5 = 185;
    GetApp()->game->text->DrawText("first.", 30, ahead_y5, 10, 1);
    app3 = GetApp();
    ahead_height = app3->game->renderer->GetHeight();
    GetApp()->game->text->DrawText("Press OK", 10, ahead_height - 20, 10, 1);
    break;
  case 5:
    helpers3 = (BrewHelpers *)player;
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
              player->SetUseTarget(0, (Entity *)player->loot_target);
              player->loot_target->loot_container.is_open = 0;
              ReturnToPreviousState();
            } else {
            loot_pressed:;
              player->SetUseTarget(1, (Entity *)player->loot_target);
            }
          } else if (LootContainer_Update(&target->loot_container_3) == 0) {
            helpers3 = (BrewHelpers *)player;
            target = (EventSender *)AT(int, helpers3, 712);
            ((Player *)helpers3)->SetUseTarget(0, (Entity *)target);
            player->loot_target->loot_container_3.is_open = 0;
            ReturnToPreviousState();
          } else {
            goto loot_pressed;
          }
        } else if (LootContainer_Update(&target->loot_container_2) == 0) {
        close_loot:;
          player->SetUseTarget(0, (Entity *)player->loot_target);
          player->loot_target->loot_container_2.is_open = 0;
          ReturnToPreviousState();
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
    LootContainer_Update(&player->loot_target->loot_container);
    return 0;
  case 19:
    if (*(unsigned char *)&player->loot_target->sender_type != 25 || player->loot_target->unknown_298 == 0 ||
        LootContainer_Update(&player->loot_target->loot_container) == 0) {
      ReturnToPreviousState();
    }
    return 0;
  case 7:
    shop->Draw(state);
    state_timer = shop_delay;
    break;
  case 6:
    if (hacking != NULL) {
      hacking->Render(state);
    }
    break;
  case 24:
    if (pause_menu != NULL) {
      pause_menu->DrawSpecialAmmoHint(state);
    }
    break;
  case 12:
    helpers2 = (BrewHelpers *)player;
    state = AT(unsigned char, AT(int, helpers2, 648), 256);
    if (state != 0) {
      state_timer = 10;
      panel = (WeaponWheel *)AT(int, helpers2, 648);
      panel->animation_state = 3;
      state = 3;
    }
  case 9:
    player->weapon_wheel->Draw(state);
    break;
  case 8:
    reward_dialog->Draw(state);
    break;
  case 10:
    pause_menu->Render(state);
    break;
  case 11:
    slot_screen->Render(state);
    break;
  case 14:
    fade_quad->SetColour(0, 0, 0, 0x14305);
    fade_quad->Render();
    if (overlay != NULL) {
      DrawReviveScreen();
    }
    break;
  case 13:
    if (dialog->is_finished == 0) {
      dialog->Render((AnyData *)dialog->is_finished);
    }
    break;
  case 17:
    pause_menu->DrawLevelComplete();
    if (GetApp()->game->level_number > 6) {
      hud->DrawMessages();
    }
    break;
  case 25:
    DrawDownloadDebug(state);
    break;
  case 26:
    DrawDownloadPrompt(state);
    break;
  case 27:
    DrawFreeSpaceScreen(state);
    break;
  case 28:
    DrawSpaceRequired(state);
    break;
  case 29:
    DrawDownloadFailed(state);
    break;
  case 23:
    pause_menu->DrawPhotograph();
    return 0;
  case 15:
  case 16:
  case 18:
  case 21:
    if (previous_state == 30 && fade_delta < 0 && fade_mode == 0 &&
        helpers->GetAppInstance()->game->screens->current_screen == 8) {
      GetApp()->game->screens->GetLoadingScreen()->Draw();
      GetApp()->game->text->Flush(0);
    }
    UpdateFade();
    break;
  case 33:
    app = helpers->GetAppInstance();
    app->game->sound->Stop();
    DrawNoWeaponScreen();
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

void Level::FadeToColour(Color *colour, unsigned int duration) {
  fade_quad->blend_mode = 1;
  fade_quad->is_blended = 1;
  fade_position->red = colour->red;
  fade_position->green = colour->green;
  fade_position->blue = colour->blue;
  fade_alpha = 255;
  fade_delta = 10;
  fade_mode = 2;
  ChangeState(18, duration);
  fade_step = 255 / duration;
}

void Level::FinishFade(int unused) {
  unsigned char next_state;

  if (state == 18) {
    next_state = *(signed char *)&previous_state;
    if (next_state == 14) {
      fade_mode = 1;
      fade_alpha = 241;
      state = 14;
      state_timer = 10;
    }
    if (next_state == 3) {
      fade_mode = 1;
      fade_alpha = 241;
      state = 3;
      state_timer = 10;
    }
    if (next_state == 4) {
      fade_mode = 1;
      fade_alpha = 241;
      state = 4;
      state_timer = 10;
    }
    if (next_state == 13) {
      fade_mode = 2;
      fade_alpha = 0;
      state = 13;
      state_timer = 10;
    }
  }
}

int Level::GetCutsceneNumber(char *file_name) {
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

int Level::GetDownloadSize() {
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
    memcpy((void *)table, (void *)download_size_defaults, 100);
    index = 0;
    do {
      String_Create2((String *)&text, (char *)download_name_format, NULL);
      ((BoundingBox *)&names[index])->StringAssign(&text);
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

Sprite *Level::GetIconSprite(int icon, int size) {
  int file_name;
  int name_text[3];
  char *fixed_size;
  BrewHelpers *helpers;
  Sprite *new_icon_sheet;
  int old_name;
  Sprite *icon_sprite;
  int row_y;
  int bottom;
  int column_x;
  int right;
  int top;
  int left;
  Sprite *new_currency_sheet;
  int old_currency_name;

  fixed_size = (char *)(size * 0x10000);
  helpers = (BrewHelpers *)GET_HELPER();
  if (icon != 49) {
    if (quad == NULL) {
      new_icon_sheet = new Sprite(helpers->GetAppInstance()->game->engine);
      quad = new_icon_sheet;
      file_name = 0;
      name_text[1] = (int)"all_icons_35x35.png";
      name_text[2] = 0;
      *name_text = (int)"all_icons_35x35.png";
      ((String *)&file_name)->AssignLimited((ImageSource *)name_text, 0);
      if (name_text[2] != 0) {
        operator delete[]((void *)name_text[1]);
      }
      VCALL(new_icon_sheet, QUAD_LOAD_TEXTURE)(new_icon_sheet, &file_name, 1);
      old_name = file_name;
      FREE(old_name);
      quad->is_blended = 1;
      quad->blend_mode = 1;
    }
    quad->SetSize(0, 0, (int)fixed_size, (int)fixed_size);
    if (icon > 49) {
      icon_sprite = quad;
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
      icon_sprite = quad;
      left = column_x * 0x10000;
    }
    icon_sprite->SetTextureRect(left, top, right, bottom);
    quad->is_blended = 1;
    quad->blend_mode = 1;
    return quad;
  }
  if (quad_2 == NULL) {
    new_currency_sheet = new Sprite(helpers->GetAppInstance()->game->engine);
    quad_2 = new_currency_sheet;
    String_CreateFromTextC((String *)&file_name, "dollers_adams_gb.png", NULL);
    VCALL(new_currency_sheet, QUAD_LOAD_TEXTURE)(new_currency_sheet, &file_name, 1);
    old_currency_name = file_name;
    FREE(old_currency_name);
    quad_2->is_blended = 1;
    quad_2->blend_mode = 1;
  }
  quad_2->SetSize(0, 0, (int)fixed_size, (int)fixed_size);
  quad_2->SetTextureRect(0xb50000, 0xb70000, 0xd50000, 0xd70000);
  quad_2->is_blended = 1;
  quad_2->blend_mode = 1;
  return quad_2;
}

int Level::IsWorldVisible() {
  switch (*(signed char *)&state) {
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

int Level::LeaveGame() {
  GetApp()->game->SetState(0);
  GetApp()->game->needs_cleanup = 1;
  return 0;
}

// Makes sure the rooms around the player are loaded.
int Level::LoadNearbySectors() {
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
  for (; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > sector_index;
       sector_index = (sector_index + 1) & 255) {
    checked_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
    checked_sector->sector->Deactivate();
    GET_POSITION(player, &player_position);
    player_position.y += 0x30000;
    containing_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_index];
    if (((TriggerZone *)((int)containing_sector->sector + 624))->ContainsPoint(&player_position) != 0) {
      if (found_count < 4) {
        *(unsigned char *)((int)&sector_ids + found_count) = (signed char)sector_index;
      }
      found_count = (found_count + 1) & 255;
    }
  }
  for (i = 0; i < found_count; i = (i + 1) & 255) {
    sector_id = *(signed char *)((int)&sector_ids + i);
    found_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_id];
    if (found_sector->sector->is_active == 0) {
      sector_to_load = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_id];
      sector_to_load->sector->Activate();
    }
    for (j = 0;
         *(unsigned int *)&(
              *(Sectors *)&(counted_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_id])
                   ->sector->neighbors)
              .count > j;
         j = (j + 1) & 255) {
      neighbour_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[sector_id];
      neighbour_entry = (NeighbourEntry *)&(*(Sectors *)&neighbour_sector->sector->neighbors).items[j];
      if (neighbour_entry->sector->is_active == 0) {
        neighbour_entry->sector->Activate();
      }
    }
  }
  return 0;
}

int Level::LoadSoundSetting() {
  int path;
  FileManager *files;
  int file;
  int old_path;
  int freed;
  short volume;
  FileManager *reader;
  FileManager *closer;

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
int Level::LoadStep() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int text_file[65];
    int buffer[2];
    int file_name;
  } together;
  auto &text_file = together.text_file;
  auto &buffer = together.buffer;
  auto &file_name = together.file_name;
#else
  int file_name;
  int buffer[2];
  int text_file[65];
#endif
  char level_text_name[32];
  FileManager *files;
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
  GameEngine *engine;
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
  App *app5;
  App *app6;
  LevelLoader *loader;
  char *positions_name;
  NavGraph *nav_graph;
  App *app7;
  AnyData *state_text;
  unsigned char cutscene_shown;
  unsigned char second_cutscene_shown;
  Sprite *sister_sprite;
  int old_sprite_name;
  App *app8;
  int screen_height;
  int sprite_height;
  App *app9;
  int *first_trigger;
  int *second_trigger;
  FileManager *rewrite_files;
  FileManager *close_files;

  files = GetApp()->game->engine->files;
  step = unknown_44.z;
  next_step = 2;
  if (step != 42) {
    if (step <= 42) {
      if (step == 24) {
        TextFile_Create((TextFile *)text_file);
        app4 = GetApp();
        switch (app4->game->level_number) {
        default:
          ((TextFile *)text_file)->Open("01_welcome_to_rapture_a.txt");
          STRCPY(level_text_name, "01_welcome_to_rapture_a.txt");
          break;
        case 0:
          ((TextFile *)text_file)->Open("01_welcome_to_rapture_a.txt");
          STRCPY(level_text_name, "01_welcome_to_rapture_a.txt");
          break;
        case 1:
          ((TextFile *)text_file)->Open("01_welcome_to_rapture_b.txt");
          STRCPY(level_text_name, "01_welcome_to_rapture_b.txt");
          break;
        case 2:
          ((TextFile *)text_file)->Open("02_medical_pevilion_a.txt");
          STRCPY(level_text_name, "02_medical_pevilion_a.txt");
          break;
        case 3:
          ((TextFile *)text_file)->Open("02_medical_pevilion_b.txt");
          STRCPY(level_text_name, "02_medical_pevilion_b.txt");
          break;
        case 4:
          ((TextFile *)text_file)->Open("03_neptunes_bounty_a.txt");
          STRCPY(level_text_name, "03_neptunes_bounty_a.txt");
          break;
        case 5:
          ((TextFile *)text_file)->Open("03_neptunes_bounty_b.txt");
          STRCPY(level_text_name, "03_neptunes_bounty_b.txt");
          break;
        case 6:
          ((TextFile *)text_file)->Open("04_smugglers_hideout.txt");
          STRCPY(level_text_name, "04_smugglers_hideout.txt");
          break;
        }
        collision->LoadText((TextFile *)text_file);
        ((TextFile *)text_file)->ReleaseData(level_text_name);
        unknown_44.z = 26;
        result = 0;
        ((TextFile *)text_file)->Destroy(0);
        return result;
      }
      if (step <= 24) {
        if (step != 10) {
          if (step <= 10) {
            switch ((unsigned int)step) {
            case 6:
              dialog = new Cutscene();
              unknown_44.z = 10;
              break;
            case 0:
              if (state == 18 && fade_alpha >= 40) {
                break;
              }
              Unload();
              unknown_44.z = next_step;
              break;
            case 2:
              unknown_2cc = 0;
              event_sender = NULL;
              props.entities_2.count = 0;
              if (coder != NULL) {
                operator delete((void *)(int)coder);
                coder = NULL;
              }
              coder = TriggerSounds_Load(NULL);
              values = new GameValues();
              value = GetApp()->game->level->values->dialog_rumble;
              GetApp()->game->SetStateFlag(value);
              GetApp()->game->engine->log->Print((char *)download_name_format, 1);
              unknown_5c = 1;
              unknown_5d = 0;
              sectors_changed = 0;
              *(unsigned char *)&closing_new_z = 0;
              index = 0;
              do {
                *(int *)((int)this + index * 4 + 368) = 0;
                index = (short)(index + 1);
              } while (index < 5);
              unknown_44.z = 4;
              break;
            case 4:
              GetApp()->game->engine->log->Print((char *)download_name_format, 1);
              pause_menu = new PauseMenu();
              unknown_44.z = 6;
              break;
            default:
              return step;
            }
          } else {
            switch (step) {
            case 20:
              collision = new CollisionWorld();
              unknown_44.z = 24;
              break;
            case 14:
              unknown_44.z = 16;
              if (GetApp()->game->level_number == 0) {
                StartCutscene(0);
              }
              break;
            case 16:
              (*(Sectors *)&GetApp()->game->list_4).count = 0;
              this->loader = new LevelLoader();
              renderer->FreeLevel();
              unknown_44.z = 20;
              break;
            default:
              return step;
            }
          }
        } else {
          owned_list = new OwnedList();
          unknown_44.z = 14;
        }
      } else {
        step_offset = step - 26;
        switch (step_offset) {
        default:
          return step_offset;
        case 0:
          GetApp()->game->engine->log->Print((char *)download_name_format, 1);
          is_choice_tip_shown = 0;
          app3 = GetApp();
          loaded_step = 28;
          switch (app3->game->level_number) {
          default:
            little_sister_count = 0;
            if (this->loader->LoadObjects("level1.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 0:
            little_sister_count = 0;
            if (this->loader->LoadObjects("01_welcome_to_rapture_a.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 1:
            little_sister_count = 0;
            if (this->loader->LoadObjects("01_welcome_to_rapture_b.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 2:
            tonic_total = 4;
            little_sister_count = 2;
            if (this->loader->LoadObjects("02_medical_pevilion_a.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 3:
            little_sister_count = 2;
            if (this->loader->LoadObjects("02_medical_pevilion_b.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 4:
            tonic_total = 3;
            little_sister_count = 2;
            if (this->loader->LoadObjects("03_neptunes_bounty_a.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 5:
            little_sister_count = 2;
            if (this->loader->LoadObjects("03_neptunes_bounty_b.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          case 6:
            tonic_total = 0;
            little_sister_count = 0;
            if (this->loader->LoadObjects("04_smugglers_hideout.lvl") == 0) {
              return 0;
            }
            unknown_44.z = loaded_step;
            break;
          }
          break;
        case 2:
          GetApp()->game->FindEntityByName((char *)download_name_format);
          GetApp()->game->engine->log->Print((char *)download_name_format, 1);
          effects = new RecordTable();
          unknown_44.z = 30;
          break;
        case 4:
          effects->Load();
          this->player = (Player *)GetApp()->game->FindEntityByName("player");
          trail_source = NULL;
          trail_timer = -1;
          app2 = GetApp();
          switch (app2->game->level_number) {
          default:
            break;
          case 0:
            level_view = (int)(Level *)1;
            is_door_tip_ready = 0;
            unknown_78 = 1;
            unknown_80 = 0;
            unknown_84 = 0;
            *(int *)&unknown_88 = 0;
            break;
          case 2:
            level_view = 0;
            break;
          case 3:
            unknown_8c = NULL;
            break;
          case 6:
            unknown_84 = 0;
            *(int *)&unknown_88 = 0;
            dialog->Load("cutscene3_8800.txt");
          case 1:
          case 4:
          case 5:
            break;
          }
          unknown_44.z = 32;
          break;
        case 6:
          GetApp()->game->engine->log->Print((char *)download_name_format, 1);
          loot_window = new LootPopup();
          unknown_44.z = 34;
          break;
        case 8:
          GetApp()->game->engine->log->Print((char *)download_name_format, 1);
          unknown_44.z = 36;
          break;
        case 10:
          unknown_44.z = 38;
          break;
        case 12:
          GetApp()->game->engine->log->Print((char *)download_name_format, 1);
          if (this->player != NULL) {
            engine = this->engine;
            engine->camera = (Camera *)this->player->camera;
            player = this->player;
            camera = (Camera *)(int *)player->camera;
          }
          app = GetApp();
          app->game->renderer->SetDepthTest(4, 7, 6, 0);
          unknown_44.z = 40;
          break;
        case 14:
          for (i = 0; *(unsigned int *)&GetApp()->game->list.entities_2.count > i; i = (i + 1) & 255) {
            door_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
            if (door_slot->entity->type == 26) {
              line_index = 0;
              door_list_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
              door_entity = door_list_slot->entity;
              for (; AT(unsigned char, door_entity, 536) > line_index; line_index = (line_index + 1) & 255) {
                link_sector = GetApp()->game->FindSectorByName((char *)((int)door_entity + 25 * line_index * 4 + 544));
                new_count = AT(int, door_entity, 1264) + 1;
                if (*(unsigned int *)(int *)((int)door_entity + 1268) < new_count) {
                  new_capacity = AT(int, door_entity, 1268) + AT(int, door_entity, 1272);
                  AT(int, door_entity, 1268) = new_capacity;
                  if (new_capacity < new_count) {
                    AT(int, door_entity, 1268) = new_count;
                  }
                  AT(Sector **, door_entity, 1260) =
                      (Sector **)REALLOC(AT(Sector **, door_entity, 1260), AT(int, door_entity, 1268) * 4);
                }
                old_count = AT(int, door_entity, 1264);
                AT(int, door_entity, 1264) = old_count + 1;
                AT(Sector **, door_entity, 1260)[old_count] = link_sector;
              }
            }
            target_type_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
            if (target_type_slot->entity->type == 30) {
              target_name_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
              target_name = ((char *)((int)target_name_slot->entity + 472));
              target = (SpriteSheet *)GetApp()->game->FindEntityByName(target_name);
              target_set_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
              AT(SpriteSheet *, target_set_slot->entity, 572) = target;
              active_check_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
              if (active_check_slot->entity->is_solid != 0) {
                set_check_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
                if (AT(SpriteSheet *, set_check_slot->entity, 572) != NULL) {
                  activate_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
                  AT(SpriteSheet *, activate_slot->entity, 572)->unknown_16c = 1;
                } else {
                  recheck_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
                  if (AT(SpriteSheet *, recheck_slot->entity, 572) != NULL) {
                    deactivate_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
                    AT(SpriteSheet *, deactivate_slot->entity, 572)->unknown_16c = 0;
                  }
                }
              }
            }
            type_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
            if (type_slot->entity->type == 8) {
              reset_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
              reset_slot->entity->CollectVents();
            }
          }
          for (j = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > j; j = (j + 1) & 255) {
            sector_slot = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[j];
            sector = sector_slot->sector;
            sector->CollectEntities();
            if (this->player != NULL) {
              GET_POSITION(this->player, (Vec3 *)buffer);
              if (((TriggerZone *)((int)sector + 624))->ContainsPoint((Vec3 *)buffer) != 0) {
                sector->SetVisible(1);
              }
            }
          }
          trigger = (int *)GetApp()->game->FindEntityByName("zTRIGGER_1");
          if (trigger != NULL) {
            first_trigger = trigger;
            VCALL(first_trigger, ENTITY_UPDATE)(first_trigger, 0);
            second_trigger = trigger;
            VCALL(second_trigger, ENTITY_UPDATE)(second_trigger, 0);
          }
          unknown_44.z = 42;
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
          unknown_148 = 0;
          unknown_44.z = 46;
          break;
        case 2:
          hacking = new HackingGame();
          unknown_44.z = 48;
          break;
        case 4:
          shop = new Shop();
          unknown_44.z = 50;
          break;
        case 6:
          unknown_44.z = 52;
          break;
        case 8:
          messages = new EntryTable();
          unknown_44.z = 54;
          break;
        case 10:
          unknown_44.z = 56;
          break;
        case 12:
          unknown_44.z = 58;
          break;
        case 14:
          if (this->player != NULL) {
            spot = (Spot *)operator new(148);
            if (spot != NULL) {
              Array_Construct((int)(BoundingBox *)spot->coder, (int)&(*(BoundingBox *)spot->coder).min_x, 12,
                              (int)Vec3_Create);
            }
            spot_2 = spot;
            GET_POSITION(this->player, (Vec3 *)buffer);
            ((Vec3 *)spot_2)->Copy2((Vec3 *)buffer);
            spot_2->offset.x = (int)this->player->heading;
            revive_point = (RevivePoint *)spot_2;
          }
          if (GetApp()->game->level_number != 0) {
            ChangeState(16, 10);
          }
          unknown_44.z = 60;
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
            RestoreSavedState();
            unknown_44.z = 69;
            break;
          case 62:
            GetApp();
            checkpoints = (Checkpoints *)new AreaTransitions();
            app6 = GetApp();
            switch (app6->game->level_number) {
            default:
              break;
            case 4:
              loader = this->loader;
              positions_name = "03_neptunes_bounty_a.pos";
              loader->LoadSectorValues(positions_name);
              break;
            case 0:
              loader = this->loader;
              positions_name = "01_welcome_to_rapture_a.pos";
              loader->LoadSectorValues(positions_name);
              break;
            case 1:
              loader = this->loader;
              positions_name = "01_welcome_to_rapture_b.pos";
              loader->LoadSectorValues(positions_name);
              break;
            case 2:
              loader = this->loader;
              positions_name = "02_medical_pevilion_a.pos";
              loader->LoadSectorValues(positions_name);
              break;
            case 3:
              loader = this->loader;
              positions_name = "02_medical_pevilion_b.pos";
              loader->LoadSectorValues(positions_name);
              break;
            case 5:
              loader = this->loader;
              positions_name = "03_neptunes_bounty_b.pos";
              loader->LoadSectorValues(positions_name);
              break;
            case 6:
              loader = this->loader;
              positions_name = "04_smugglers_hideout.pos";
              loader->LoadSectorValues(positions_name);
              break;
            }
            nav_graph = new NavGraph();
            this->nav_graph = nav_graph;
            pathfinder = new Pathfinder(nav_graph->coder);
            unknown_44.z = 64;
            break;
          case 64:
            total_harvested = 0;
            *(unsigned char *)&total_rescued = 0;
            String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
            file = files->Open(&file_name, 1);
            old_text = file_name;
            FREE(old_text);
            if (file == 0) {
              files->Close((File *)file);
              GetApp()->game->save->Write(0);
              app5 = GetApp();
              app5->game->save->WritePlayer(0);
            } else {
              files->Read(file, (int)buffer, 10);
              if (STRCMP(buffer, "NEW") == 0 || STRCMP(buffer, download_name_format) == 0) {
                GetApp()->game->radio_message_count = 0;
                GetApp()->game->audio_diary_count = 0;
                *(unsigned char *)&total_rescued = 0;
                little_sister_count = 0;
                rewrite_files = files;
                rewrite_files->Close((File *)file);
                GetApp()->game->save->Write(0);
                app5 = GetApp();
                app5->game->save->WritePlayer(0);
              }
            }
            close_files = files;
            close_files->Close((File *)file);
            unknown_44.z = 66;
            break;
          case 66:
            LoadSavedPlayer();
            unknown_44.z = 68;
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
              GetApp()->game->save->WritePlayer(0);
            }
            if (GetApp()->game->unknown_230 == 0) {
              GetApp()->game->save->Write(0);
            }
            unknown_44.z = 74;
            break;
          case 74:
            GetApp()->game->ClearPauseOverride();
            app7 = GetApp();
            switch (app7->game->level_number) {
            default:
              break;
            case 0:
            case 1:
              unknown_278 = 0;
              little_sister_count = 0;
              break;
            case 2:
            case 3:
              unknown_278 = 2;
              little_sister_count = 2;
              break;
            case 4:
            case 5:
              unknown_278 = 4;
              little_sister_count = 2;
              break;
            case 6:
              unknown_278 = 4;
              little_sister_count = 0;
              break;
            }
            STRCPY(((char *)((int)this + 388)), empty_text_5);
            state_text = ReadAudioDiaryCount();
            GetApp()->game->text_diary_total = (int)state_text;
            if (GetApp()->game->level_number == 0) {
              cutscene_shown = this->cutscene_shown;
              if (cutscene_shown == 1) {
                dialog->Free();
                ChangeState(35, 10);
                if (*(unsigned char *)&this->cutscene_shown == 1) {
                  second_cutscene_shown = this->second_cutscene_shown;
                  if (second_cutscene_shown == 0) {
                    dialog->Load("cutscene2_8800.txt");
                  }
                }
              }
            }
            unknown_1ec = 0;
            GetApp()->game->unknown_230 = 0;
            SetupBabyJaneLights();
            unknown_44.z = 100;
            break;
          default:
            return step;
          }
        }
      } else {
        if (GetApp()->game->unknown_230 == 0 && unknown_1ec != 0) {
          GetApp()->game->radio_message_count = 0;
          GetApp()->game->audio_diary_count = 0;
          total_harvested = 0;
          *(unsigned char *)&total_rescued = 0;
          tonics_collected = 0;
          if (this->player->guide_arrow != NULL) {
            *(unsigned short *)&this->player->guide_arrow->route = 65535;
          }
        }
        unknown_44.z = 70;
      }
    } else {
      sister_sprite = new Sprite(GetApp()->game->engine);
      overlay = sister_sprite;
      String_CreateFromTextC((String *)&file_name, "vc_lil_sis_pipes.png", NULL);
      sister_sprite->LoadTexture((String *)&file_name, 1);
      old_sprite_name = file_name;
      FREE(old_sprite_name);
      overlay->SetSize(0, 0, 0xf90000, 0xad0000);
      overlay->SetTextureRect(0, 0, 0xf90000, 0xad0000);
      app8 = GetApp();
      screen_height = app8->game->renderer->GetHeight();
      sprite_height = overlay->height;
      app9 = GetApp();
      Sprite_SetPosition(overlay, (app9->game->renderer->GetWidth() - (overlay->width >> 16)) * 0x10000 >> 1,
                         (screen_height - (sprite_height >> 16)) * 0x10000 >> 1);
      overlay->is_blended = 1;
      overlay->blend_mode = 1;
      unknown_44.z = 62;
    }
  } else {
    hud = new Hud();
    tutorial = new HelpText();
    tutorial->LoadMessages(GetApp()->game->level_number & 255);
    unknown_44.z = 44;
  }
  return 0;
}

void Level::NotifyObjectAhead(Entity *entity) {
  Vec3 facing;
  Vec3 eye_position;
  Vec3 reach_end;
  Vec3 ray;
  Vec3 scratch;
  RayHit *second_hit;
  int eye_x;
  int facing_y;
  int facing_z;
  short entity_id;
  CollisionWorld *collision;
  RayHit *hit;
  int event_manager;
  Entity *self_entity;

  second_hit = NULL;
  Entity_GetFacing(&facing, entity);
  self_entity = entity;
  GET_POSITION(self_entity, &eye_position);
  eye_x = eye_position.x;
  eye_position.y += 0xe0000;
  facing_y = facing.y;
  reach_end.x = eye_x + (35840 * (facing.x >> 6) >> 10) * 64;
  facing_z = facing.z;
  reach_end.y = eye_position.y + (35840 * (facing_y >> 6) >> 10) * 64;
  reach_end.z = eye_position.z + (35840 * (facing_z >> 6) >> 10) * 64;
  ray.Subtract(&reach_end, &eye_position);
  Entity_GetFacing(&scratch, entity);
  if ((int)ray.Dot(&scratch) > 0) {
    entity_id = *(short *)&entity->id;
    collision = this->collision;
    scratch.x = entity->radius;
    hit = collision->tree->TraceProps(&eye_position, &reach_end, entity_id, (char *)scratch.x);
    if (hit != NULL) {
      if (hit->kind == 4) {
        scratch.x = 0;
        second_hit = this->collision->TraceMovement(&eye_position, &hit->point, entity, (char *)scratch.x);
      }
      if (second_hit != NULL && second_hit->kind == 0) {
        event_manager = (int)GetApp()->game->dispatcher;
        scratch.x = 2;
        scratch.y = 0;
        SendEntityEvent(event_manager, entity, hit->entity, 0, scratch.x, (char *)scratch.y);
      }
    }
  }
}

int Model::OpenPrompt(int first_value, int second_value) {
  ((AnimatedModel *)this)->SetKeyEventValue(2, first_value, second_value);
  return -1;
}

void Level::QueueSectorChange(AnimatedEntity *requester, Door *sector) {
  unsigned int needed;
  unsigned int capacity;
  int count;

  EntityList_Append((PendingSectorList *)&pending_sector_list, requester);
  needed = pending_sector_count + 1;
  if (*(unsigned int *)&this->capacity < needed) {
    capacity = this->capacity + unknown_264;
    this->capacity = capacity;
    if (capacity < needed) {
      this->capacity = needed;
    }
    pending_sectors = (NewSector **)REALLOC(pending_sectors, this->capacity * 4);
  }
  count = pending_sector_count;
  pending_sector_count = count + 1;
  pending_sectors[count] = (NewSector *)sector;
}

AnyData *Level::ReadAudioDiaryCount() {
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
  if (((TextFile *)file)->Open(file_name) != NULL) {
    count = ((TextFile *)file)->ReadInt();
    ((TextFile *)file)->Destroy(0);
    return (AnyData *)(short)(int)count;
  }
  ((TextFile *)file)->Destroy(0);
}

BrewHelpers *Level::RemoveTonic(unsigned int tonic) {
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

  helpers = (BrewHelpers *)GET_HELPER();
  switch (tonic) {
  default:
    return helpers;
  case 17:
    plasmid = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->electrobolt;
    break;
  case 18:
    plasmid = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->incinerate;
    break;
  case 19:
    plasmid = (BrewHelpers *)helpers->GetAppInstance()->game->level->player->telekinesis;
    break;
  case 2:
    second_player = (BrewHelpers *)helpers->GetAppInstance()->game->level->player;
    second_player->lockmem = (Function)0;
    return second_player;
  case 3:
    app2 = helpers->GetAppInstance();
    return (BrewHelpers *)app2->game->level->player->wrench->IsReady(3);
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
    return (BrewHelpers *)app->game->level->player->wrench->IsReady(11);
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

int Level::Render() {
  renderer->BeginFrame();
  Draw();
  renderer->Begin2D();
  DrawOverlay();
  renderer->End2D();
  GetApp()->game->text->Flush(0);
  renderer->EndFrame();
  return 0;
}

// Puts the enemies and story flags back the way they were in the saved game.
Level *Level::RestoreSavedState() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char saved_level_name[28];
    char level_name[24];
    int file_name;
    char marker[100];
    char entity_name[100];
  } together;
  auto &saved_level_name = together.saved_level_name;
  auto &level_name = together.level_name;
  auto &file_name = together.file_name;
  auto &marker = together.marker;
  auto &entity_name = together.entity_name;
#else
  char entity_name[100];
  char marker[100];
  int file_name;
  char level_name[24];
  char saved_level_name[28];
#endif
  FileManager *files;
  int file;
  int old_name;
  Level *result;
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
  FileManager *files_copy;
  FileManager *files_copy2;
  FileManager *files_copy3;
  FileManager *files_copy4;
  FileManager *files_copy5;
  FileManager *files_copy6;
  FileManager *files_copy7;
  FileManager *files_copy8;
  FileManager *files_copy9;
  FileManager *files_copy10;
  FileManager *files_copy11;
  FileManager *files_copy12;
  FileManager *files_copy13;
  FileManager *files_copy14;
  FileManager *files_copy15;
  FileManager *files_copy16;
  FileManager *files_copy17;
  FileManager *files_copy18;
  BigDaddy2 *daddy_copy;
  Enemy *splicer_copy;

  files = GetApp()->game->engine->files;
  if (GetApp()->game->unknown_230 == 1) {
    String_CreateLimited((String *)&file_name, "savedata.dat", NULL);
    file = VCALL(files, FILE_OPEN)(files, &file_name, 1);
    old_name = file_name;
    FREE(old_name);
    files_copy = files;
    result = (Level *)VCALL(files_copy, 32)(files_copy, file, 0, 100);
  load_entities:;
    if (file != 0) {
      VCALL(files, FILE_READ)(files, file, (int)GetApp()->game->save + 3820, 100);
      VCALL(files, FILE_READ)(files, file, &GetApp()->game->save->unknown_c, 2376);
      loader->CopyLevelName(level_name);
      STRCPY(saved_level_name, ((char *)((int)GetApp()->game->save + 2335)));
      if (STRCMP(((char *)((int)GetApp()->game->save + 2335)), level_name) != 0) {
        files_copy18 = files;
        return (Level *)VCALL(files_copy18, 8)(files_copy18, file);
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
      objective_text = ((char *)((int)GetApp()->game->save + 2285));
      STRCPY(((char *)((int)GetApp()->game->level + 388)), objective_text);
      for (i = 0; GetApp()->game->save->splicer_count > i; i = (short)(i + 1)) {
        VCALL(files, FILE_READ)(files, file, ((char *)((int)GetApp()->game->save + 44)), 140);
        STRCPY(entity_name, ((char *)((int)GetApp()->game->save + 44)));
        splicer_name = ((char *)((int)GetApp()->game->save + 44));
        splicer = (Enemy *)GetApp()->game->FindEntityByName(splicer_name);
        if (splicer != NULL && (this->flag != 4 || STRCMP(entity_name, "Splicer_tenenbaum_1") != 0)) {
          splicer->is_solid = GetApp()->game->save->unknown_9c;
          splicer->is_active_2 = GetApp()->game->save->unknown_a4;
          ((Entity *)splicer)->SetPosition(&GetApp()->game->save->offset);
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
              splicer->distance_to_target_2 = GetApp()->game->level->GetCutsceneNumber(cutscene_file);
              ((BigDaddy *)splicer)->ThuggishSplicerSetState(0);
              animation = 15;
            }
            ((BigDaddy *)splicer)->ThuggishSplicerSetState(animation);
          }
        }
      }
      for (j = 0; GetApp()->game->save->big_daddy_count > j; j = (short)(j + 1)) {
        VCALL(files, FILE_READ)(files, file, ((char *)((int)GetApp()->game->save + 184)), 132);
        STRCPY(entity_name, ((char *)((int)GetApp()->game->save + 184)));
        daddy_name = ((char *)((int)GetApp()->game->save + 184));
        big_daddy = (BigDaddy2 *)GetApp()->game->FindEntityByName(daddy_name);
        if (big_daddy != NULL) {
          big_daddy->unknown_74 = GetApp()->game->save->unknown_128;
          big_daddy->unknown_7c = GetApp()->game->save->unknown_130;
          ((Entity *)big_daddy)->SetPosition(&GetApp()->game->save->offset_2);
          big_daddy->unknown_258 = GetApp()->game->save->unknown_134;
          daddy_health = GetApp()->game->save->unknown_138;
          big_daddy->daddy_health = daddy_health;
          if (daddy_health == 0) {
            big_daddy->unknown_8c = 1;
          }
          daddy_copy = big_daddy;
          VCALL(daddy_copy, ENTITY_UPDATE_FLOOR_HEIGHT)(daddy_copy);
          if (GetApp()->game->save->unknown_12c != 0) {
            ((BigDaddy *)big_daddy)->SetState(8);
          }
        }
      }
      for (k = 0; (app4 = GetApp())->game->save->little_sister_count > k; k = (short)(k + 1)) {
        VCALL(files, FILE_READ)(files, file, ((char *)((int)GetApp()->game->save + 316)), 128);
        STRCPY(entity_name, ((char *)((int)GetApp()->game->save + 316)));
        sister_name = ((char *)((int)GetApp()->game->save + 316));
        sister = (Sister *)GetApp()->game->FindEntityByName(sister_name);
        if (sister != NULL) {
          sister->unknown_74 = GetApp()->game->save->unknown_1ac;
          sister->unknown_7c = GetApp()->game->save->unknown_1b0;
          ((Entity *)sister)->SetPosition(&GetApp()->game->save->offset_3);
          *(signed char *)&sister->step = GetApp()->game->save->unknown_1b8;
          sister->unknown_80 = GetApp()->game->save->unknown_1b4;
          if (sister->step == 6) {
            ((LittleSister *)sister)->ChangeState(8);
          }
          if (sister->step == 9 || sister->step == 10) {
            sister->unknown_74 = 0;
          }
        }
      }
      RestoreRemaining(files, file);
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
    result = (Level *)VCALL(files_copy2, 32)(files_copy2, file, 0, 24000);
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
      if (STRCMP(marker, "NOT1") == 0 && GetApp()->game->level->level_view_2 == NULL) {
        files_copy5 = files;
        return (Level *)VCALL(files_copy5, 8)(files_copy5, file);
      }
      files_copy6 = files;
      VCALL(files_copy6, 32)(files_copy6, file, 0, 40);
      files_copy7 = files;
      VCALL(files_copy7, 24)(files_copy7, file, marker, 10);
      if (GetApp()->game->level->level_view_2 != NULL) {
        result = (Level *)STRCMP("SAVED_1", marker);
        if (result == NULL) {
          files_copy8 = files;
          VCALL(files_copy8, 32)(files_copy8, file, 0, 83000);
          app2 = GetApp();
          result = app2->game->level;
          result->level_view_2 = NULL;
        }
      } else {
        files_copy9 = files;
        result = (Level *)VCALL(files_copy9, 32)(files_copy9, file, 0, 43000);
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
      if (app3->game->level->level_view_2 == NULL) {
        return app3->game->level->level_view_2;
      }
    }
    files_copy14 = files;
    VCALL(files_copy14, 32)(files_copy14, file, 0, 40);
    files_copy15 = files;
    VCALL(files_copy15, 24)(files_copy15, file, marker, 10);
    if (GetApp()->game->level->level_view_2 != NULL) {
      result = (Level *)STRCMP("SAVED_1", marker);
      if (result == NULL) {
        files_copy16 = files;
        VCALL(files_copy16, 32)(files_copy16, file, 0, 83000);
        app2 = GetApp();
        result = app2->game->level;
        result->level_view_2 = NULL;
      }
    } else {
      files_copy17 = files;
      result = (Level *)VCALL(files_copy17, 32)(files_copy17, file, 0, 63000);
    }
    goto load_entities;
  }
  return (Level *)app->game->level_number;
}

void Level::ReturnToPreviousState() {
  if (state == 6 && hacking != NULL) {
    delete hacking;
    hacking = NULL;
  }
  *(signed char *)&state = *(signed char *)&previous_state;
  state_timer = saved_state_timer;
}

int Level::SetMeshAnimationValue(int kind, int value, String *name) {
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
  for (i = 0; unknown_88 > i; i++) {
    mesh_offset = 123 * i;
    if (((String *)((int)unknown_90 + mesh_offset * 4 + 128))->Equals((String *)&wanted_name) != 0) {
      mesh = (Mesh *)((int)unknown_90 + mesh_offset * 4);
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

void Level::SetupBabyJaneLights() {
  int name;
  int name_parts[3];
  SplicerBox *splicer_box;
  AnimationManager *animations;
  BoneAnimator *animation;
  int old_text;
  int start_animator;
  int old_start_text;
  int stop_animator;
  int old_stop_text;

  if (GetApp()->game->level_number == 0) {
    splicer_box = (SplicerBox *)GetApp()->game->FindEntityByName("box_splicer_babyjane01");
    animations = GetApp()->game->engine->animations;
    name = 0;
    name_parts[1] = (int)"johny_johny_cut_scene.a3d";
    name_parts[2] = 0;
    *name_parts = (int)"johny_johny_cut_scene.a3d";
    ((String *)&name)->AssignLimited((ImageSource *)name_parts, 0);
    if (name_parts[2] != 0) {
      operator delete[]((void *)name_parts[1]);
    }
    animation = animations->FindByName((String *)&name);
    old_text = name;
    FREE(old_text);
    if (splicer_box != NULL && animation != NULL) {
      start_animator = splicer_box->start_animator;
      String_CreateFromTextB((String *)&name, "start_light", NULL);
      animation->AddEvent(start_animator, (int)CutsceneLights_OnAnimationEvent, (String *)&name);
      old_start_text = name;
      FREE(old_start_text);
      stop_animator = splicer_box->start_animator;
      String_CreateFromTextA((String *)&name, "stop_light", NULL);
      animation->AddEvent(stop_animator, (int)CutsceneLights_OnAnimationEvent, (String *)&name);
      old_stop_text = name;
      FREE(old_stop_text);
    }
  }
}

void Level::StartCutscene(int cutscene_id) {
  unsigned char value;
  Color *colour;

  if (*(unsigned char *)((int)this + cutscene_id + 652) != 1) {
    dialog_part = (signed char)cutscene_id;
    switch ((unsigned int)cutscene_id) {
    case 1:
    case 2:
      dialog->Update(cutscene_id);
    default:
      break;
    case 0:
      dialog->Load("cutscene1_8800.txt");
      break;
    }
    ChangeState(13, 10);
    value = GetApp()->game->level->values->unknown_100;
    GetApp()->game->SetStateFlag(value);
    if (dialog_part == 1) {
      colour = Color_Create(NULL, 0, 0, 0, 0);
      StartFade(colour, 25);
      if (colour != NULL) {
        operator delete((void *)(int)colour);
      }
    }
    cutscene_active = 1;
  }
}

StepData *Level::StartFade(Color *colour, unsigned int frames) {
  StepData *step;

  fade_quad->blend_mode = 1;
  fade_quad->is_blended = 1;
  fade_position->red = colour->red;
  fade_position->green = colour->green;
  fade_position->blue = colour->blue;
  fade_alpha = 1;
  fade_delta = 10;
  fade_mode = 1;
  ChangeState(18, frames);
  step = (StepData *)(255 / frames);
  fade_step = (int)step;
  return step;
}

void Level::Unload() {
  int block;

  unknown_44.z = 0;
  if (coder != NULL) {
    operator delete(coder);
    coder = NULL;
  }
  if (values != NULL) {
    delete values;
    values = NULL;
  }
  if (loader != NULL) {
    delete loader;
    loader = NULL;
  }
  if (loot_window != NULL) {
    loot_window->Destroy(1);
    loot_window = NULL;
  }
  if (collision != NULL) {
    collision->Destroy(1);
    collision = NULL;
  }
  if (dialog != NULL) {
    dialog->Destroy(1);
    dialog = NULL;
  }
  if (effects != NULL) {
    effects->Destroy(1);
    effects = NULL;
  }
  if (loot_window != NULL) {
    loot_window->Destroy(1);
    loot_window = NULL;
  }
  if (hud != NULL) {
    delete hud;
    hud = NULL;
  }
  if (hacking != NULL) {
    delete hacking;
    hacking = NULL;
  }
  if (shop != NULL) {
    delete shop;
    shop = NULL;
  }
  if (messages != NULL) {
    messages->Destroy(1);
    messages = NULL;
  }
  if (pause_menu != NULL) {
    delete pause_menu;
    pause_menu = NULL;
  }
  if (slot_screen != NULL) {
    slot_screen->Destroy(1);
    slot_screen = NULL;
  }
  block = (int)spot_2;
  if (block != 0) {
    Array_Destruct(block + 108, block + 12, -12, (int)PointSlot_Destroy);
    operator delete((void *)block);
    spot_2 = NULL;
  }
  if (tutorial != NULL) {
    tutorial->Destroy(1);
    tutorial = NULL;
  }
  if (nav_graph != NULL) {
    HackingGame_Release((int *)nav_graph, 1);
    nav_graph = NULL;
  }
  if (pathfinder != NULL) {
    delete pathfinder;
    pathfinder = NULL;
  }
  if (overlay != NULL) {
    delete overlay;
    overlay = NULL;
  }
  if (owned_list != NULL) {
    owned_list->DestroyWithItems(1);
    owned_list = NULL;
  }
  if (quad != NULL) {
    delete quad;
    quad = NULL;
  }
  if (quad_2 != NULL) {
    delete quad_2;
    quad_2 = NULL;
  }
  if (checkpoints != NULL) {
    Checkpoints_Destroy(checkpoints, 1);
    checkpoints = NULL;
  }
}

// The heart of a level: moves the current state on each tick, from play to menus, fades, cutscenes and downloads.
int Level_Update(Level *level, int unused, int elapsed) {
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
  Level *nearest_distance;
  int index;
  Level *distance;
  Level *best_distance;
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
      level->player->HandleWindowInput();
    }
    break;
  case 1:
    level->state_timer = 10;
    level->player->HandleWindowInput();
    return 0;
  case 5:
  case 19:
  case 20:
    level->state_timer = 10;
    return 0;
  case 7:
    level->shop->Update(0);
    level->state_timer = 100;
    goto update_player;
  case 6:
    level->hacking->Update(0);
    level->state_timer = 20;
    goto update_player;
  case 24:
    if (level->pause_menu != NULL) {
      level->pause_menu->UpdateSpecialAmmoHint(timer);
      level->state_timer = 20;
    }
    goto update_player;
  case 8:
    level->reward_dialog->Update(timer);
  short_delay:;
    level->state_timer = 10;
    goto update_player;
  case 11:
    level->slot_screen->Update(timer);
    goto short_delay;
  case 10:
    if (GetApp()->game->is_paused == 0) {
      level->pause_menu->page = 1;
    }
    level->pause_menu->Update();
    goto short_delay;
  case 35:
    level->state_timer = 0;
    goto update_player;
  case 16:
    intro_colour = Color_Create(NULL, 0, 0, 0, 0);
    level->FadeToColour(intro_colour, 25);
    if (intro_colour != NULL) {
      operator delete((void *)(int)intro_colour);
    }
    level->player->control_mode = 2;
    return 0;
  case 34:
    black = Color_Create(NULL, 0, 0, 0, 0);
    level->FadeToColour(black, 25);
    if (black != NULL) {
      operator delete((void *)(int)black);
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
          level->ChangeState(state_after_fade, 10);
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
        level->ChangeState(17, 10);
      }
      level->state_timer = 10;
      if (GetApp()->game->level_number >= 7) {
        app30 = GetApp();
        app30->game->sound->Play(82);
        return 0;
      }
    } else if (level->previous_state == 30) {
      if (level->fade_delta < 0 && level->fade_mode == 0 && level->fade_alpha <= 40) {
        level->LeaveGame();
      }
      level->state_timer = 10;
      if (GetApp()->game->level_number >= 7) {
        app31 = GetApp();
        app31->game->sound->Play(82);
        return 0;
      }
    } else {
      if (level->previous_state == 14) {
        if (level->fade_mode == 1 && level->fade_alpha >= 240) {
          level->ChangeState(14, 10);
        }
        level->state_timer = 10;
      }
      if (level->previous_state == 3) {
        if (level->fade_mode == 0 && level->fade_alpha <= 40) {
          state_after_fade = 3;
          level->ChangeState(state_after_fade, 10);
        }
      } else if (level->previous_state == 4) {
        if (level->fade_mode == 0) {
          if (level->fade_alpha <= 40) {
            level->ChangeState(4, 10);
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
                level->ChangeState(13, 10);
              } else {
                goto fade_back;
              }
            }
            if (level->fade_mode == 2 && level->fade_alpha <= 40) {
              level->ChangeState(13, 10);
            }
          fade_back:;
            level->state_timer = 10;
            level->ChangeState(35, 10);
          }
          return 0;
        }
        if (level->fade_mode == 1) {
          if (level->fade_alpha >= 240) {
            level->ChangeState(13, 10);
          } else {
            goto wait_for_fade;
          }
        }
        if (level->fade_mode == 2 && level->fade_alpha <= 40) {
          state_after_fade = 13;
          level->ChangeState(state_after_fade, 10);
        }
      }
      goto wait_for_fade;
    }
    break;
  case 15:
    app32 = GetApp();
    app32->game->sound->Stop();
    level->player->invulnerable_timer = 50;
    death_colour = Color_Create(NULL, 0, 0, 0, 0);
    level->FadeToColour(death_colour, 25);
    if (death_colour != NULL) {
      operator delete((void *)(int)death_colour);
    }
    app33 = GetApp();
    app33->game->sound->Play(0);
    return 0;
  case 21:
    quit_colour = Color_Create(NULL, 0, 0, 0, 0);
    level->StartScreenFlash(quit_colour, 25);
    if (quit_colour != NULL) {
      operator delete((void *)(int)quit_colour);
    }
    level->LeaveGame();
    break;
  case 13:
    level->state_timer = 10;
    app37 = GetApp();
    if (app37->game->input->IsKeyDown(KEY_SOFT_RIGHT) != 0) {
      level->dialog->is_finished = 1;
    }
    GetApp()->game->QueueKeyRelease(KEY_SOFT_RIGHT);
    if (level->dialog->is_finished != 0) {
      rumble = GetApp()->game->level->values->dialog_rumble;
      GetApp()->game->SetStateFlag(rumble);
      level->dialog->Free();
      if (GetApp()->game->level_number == 0) {
        dialog_part = *(signed char *)&level->dialog_part;
        if (dialog_part == 0) {
          level->dialog->Load("cutscene2_8800.txt");
        }
      }
      if (level->dialog_part == 1) {
        entity_index = 0;
        for (;;) {
          found_enemy = NULL;
          if (*(unsigned int *)&GetApp()->game->list.entities_2.count <= entity_index) {
            break;
          }
          slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[entity_index];
          if (slot->entity->type == 31) {
            found_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[entity_index];
            found_enemy = found_slot->entity;
            break;
          }
          entity_index++;
        }
        if (found_enemy != NULL) {
          SendEntityEvent((int)GetApp()->game->dispatcher, level->player, found_enemy, 0, 38, NULL);
        }
        level->player->electrobolt->is_owned = 1;
        level->player->active_hand = 2;
        level->player->SelectPlasmid(1, 0);
        level->event_sender = NULL;
        tonic_count = (unsigned short *)&(*level->player->inventory.tonic_list)->max_value;
        *(short *)tonic_count = *tonic_count + 1;
        *(*level->player->inventory.tonic_list)->tonic_id = 17;
      }
      if (GetApp()->game->level_number != 0) {
        state_after_dialog = 35;
      } else if (level->dialog_part == 0) {
        end_colour = Color_Create(NULL, 0, 0, 0, 0);
        level->FadeToColour(end_colour, 25);
        if (end_colour != NULL) {
          operator delete((void *)(int)end_colour);
        }
        state_after_dialog = 16;
      } else {
        next_colour = Color_Create(NULL, 0, 0, 0, 0);
        level->FadeToColour(next_colour, 25);
        if (next_colour != NULL) {
          operator delete((void *)(int)next_colour);
        }
        state_after_dialog = 34;
      }
      level->ChangeState(state_after_dialog, 10);
      if (GetApp()->game->level_number == 6) {
        escape_trigger = GetApp()->game->FindEntityByName("zTRIGGER_23");
        if (escape_trigger != NULL) {
          SendEntityEvent((int)GetApp()->game->dispatcher, level->player, escape_trigger, 0, 38, NULL);
          submarine_prop = (SubmarineProp *)GetApp()->game->FindEntityByName("Prop_submarine_1");
          if (submarine_prop != NULL) {
            submarine_prop->unknown_74 = 0;
          }
          rubble = (Rubble *)GetApp()->game->FindEntityByName("Prop_submarine_rubble_1");
          if (rubble != NULL) {
            rubble->unknown_7c = 1;
          }
        }
      }
      *(unsigned char *)(level->dialog_part + (int)level + 652) = 1;
    } else {
      level->dialog->Update(level->dialog->is_finished);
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
    if (app34->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      level->ChangeState(10, 10);
    } else {
      app35 = GetApp();
      if (app35->game->input->IsKeyDown(KEY_SELECT) != 0) {
        if (level->revive_point != NULL) {
          for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_2).count > i; i = (i + 1) & 255) {
            entity_slot = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[i];
            entity_slot->entity->Reset();
          }
          level->player->SetPosition((Vec3 *)level->revive_point);
          revive_heading = level->revive_point->angle_x;
          level->player->heading = revive_heading;
          level->player->camera->SetYaw((CameraNode *)revive_heading);
          level->player->is_dead = 0;
        }
        app36 = GetApp();
        app36->game->sound->Stop();
        level->ChangeState(15, 10);
        AT(int, level->revive_point, 144) = 0;
        PlayerStats_ApplyUpgrades((Stats *)&level->player->inventory);
        level->player->invulnerable_timer = 50;
      }
    }
    goto update_player;
  case 2:
    app38 = GetApp();
    if (app38->game->input->IsKeyDown(KEY_SELECT) != 0) {
      app6 = GetApp();
      app6->game->level->ChangeState(35, 0);
    }
    goto short_delay;
  case 31:
    app5 = GetApp();
    if (app5->game->input->IsKeyDown(KEY_SELECT) != 0) {
      app6 = GetApp();
      app6->game->level->ChangeState(35, 0);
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
    app29->game->sound->Stop();
    level->state_timer = 10;
    GetApp()->game->downloads->RequireLevelFiles(1);
    break;
  case 26:
    app23 = GetApp();
    app23->game->sound->Stop();
    level->state_timer = 10;
    app24 = GetApp();
    if (app24->game->input->IsKeyDown(KEY_DOWN) != 0) {
      if (level->is_first_choice == 1) {
        level->is_second_choice = 1;
        level->is_first_choice = 0;
      } else {
        goto done;
      }
    }
    app25 = GetApp();
    if (app25->game->input->IsKeyDown(KEY_UP) != 0) {
      if (level->is_second_choice == 1) {
        level->is_first_choice = 1;
        level->is_second_choice = 0;
      } else {
        goto done;
      }
    }
    app26 = GetApp();
    if (app26->game->input->IsKeyDown(KEY_SELECT) != 0) {
      if (level->is_second_choice == 1) {
        GetApp()->game->SetState(4);
        GetApp()->game->screens->ChangeScreen(4);
      } else {
        download_size = level->GetDownloadSize();
        if (GetApp()->game->HasFreeSpace(download_size) != 0) {
          next_state = 25;
        } else {
          next_state = 27;
        }
        level->is_first_choice = 1;
        level->ChangeState(next_state, 10);
      }
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app27 = GetApp();
    if (app27->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      GetApp()->game->SetState(4);
      GetApp()->game->screens->ChangeScreen(4);
    }
    app28 = GetApp();
    app28->game->input->ClearAllKeys();
    break;
  case 27:
    level->state_timer = 10;
    app16 = GetApp();
    app16->game->sound->Stop();
    if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
      app17 = GetApp();
      if (app17->game->input->IsKeyDown(KEY_DOWN) != 0) {
        if (level->is_first_choice == 1) {
          level->is_second_choice = 1;
          level->is_first_choice = 0;
        } else {
          goto done;
        }
      }
      app18 = GetApp();
      if (app18->game->input->IsKeyDown(KEY_UP) != 0) {
        if (level->is_second_choice == 1) {
          level->is_first_choice = 1;
          level->is_second_choice = 0;
        } else {
          goto done;
        }
      }
    }
    app19 = GetApp();
    if (app19->game->input->IsKeyDown(KEY_SELECT) != 0) {
      if (GetApp()->game->level_number != 0 && GetApp()->game->level_number != 1) {
        if (level->is_second_choice == 1) {
          level->Unload();
          app20 = GetApp();
          app20->game->Quit();
        } else {
          level->state_timer = 10;
          level->ChangeState(28, 10);
        }
      } else {
        level->Unload();
        app20 = GetApp();
        app20->game->Quit();
      }
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app21 = GetApp();
    if (app21->game->input->IsKeyDown(KEY_CLEAR) != 0) {
      level->ChangeState(26, 10);
      GetApp()->game->QueueKeyRelease(KEY_CLEAR);
    }
    app22 = GetApp();
    app22->game->input->ClearAllKeys();
    break;
  case 28:
    level->state_timer = 20;
    app11 = GetApp();
    app11->game->sound->Stop();
    app12 = GetApp();
    if (app12->game->input->IsKeyDown(KEY_DOWN) != 0) {
      if (level->is_first_choice == 1) {
        level->is_second_choice = 1;
        level->is_first_choice = 0;
      } else {
        goto done;
      }
    }
    app13 = GetApp();
    if (app13->game->input->IsKeyDown(KEY_UP) != 0) {
      if (level->is_second_choice == 1) {
        level->is_first_choice = 1;
        level->is_second_choice = 0;
      } else {
        goto done;
      }
    }
    app14 = GetApp();
    if (app14->game->input->IsKeyDown(KEY_SELECT) != 0) {
      if (level->is_first_choice == 1) {
        level->Unload();
        GetApp()->game->SetState(4);
        GetApp()->game->screens->ChangeScreen(4);
      } else {
        level->Unload();
        GetApp()->game->Quit();
      }
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    app15 = GetApp();
    if (app15->game->input->IsKeyDown(KEY_CLEAR) == 0) {
      return 1;
    }
    level->ChangeState(26, 10);
    app10 = GetApp();
    app10->game->QueueKeyRelease(KEY_CLEAR);
    break;
  case 29:
    app7 = GetApp();
    app7->game->sound->Stop();
    level->state_timer = 20;
    app8 = GetApp();
    if (app8->game->input->IsKeyDown(KEY_CLEAR) == 0) {
      app9 = GetApp();
      if (app9->game->input->IsKeyDown(KEY_SELECT) == 0) {
        goto done;
      }
    }
    level->ChangeState(26, 10);
    GetApp()->game->QueueKeyRelease(KEY_SELECT);
    app10 = GetApp();
    app10->game->QueueKeyRelease(KEY_CLEAR);
    break;
  case 23:
    level->pause_menu->PollSelectKey(timer, elapsed);
    return 0;
  case 32:
    level->cutscene_camera->SetView(10);
    submarine = (Submarine *)GetApp()->game->FindEntityByName("Prop_submarine_1");
    if (level->cutscene_camera->GetAnimation() == 35) {
      if (submarine != NULL) {
        app2 = GetApp();
        app2->game->sound->Play(9);
        spark_position.x = 0xea7211;
        spark_position.y = -5582028;
        spark_position.z = 0x37fae1;
        GetApp()->game->level->effects->Add(31, &spark_position, 6, NULL);
        submarine_model = (SubmarineModel *)((int)submarine + 316);
        submarine_model->unknown_0 = 0;
        submarine_model->unknown_144 = 1;
        if (GetApp()->game->level_number == 6) {
          crash_trigger = GetApp()->game->FindEntityByName("zTRIGGER_23");
          if (crash_trigger != NULL) {
            SendEntityEvent((int)GetApp()->game->dispatcher, level->player, crash_trigger, 0, 38, NULL);
          }
        }
      }
    } else if (submarine != NULL) {
      submarine_methods = submarine->submarine_methods;
      destroy_offset = submarine_methods->destroy_offset;
      METHOD(METHOD_ADDRESS(destroy_offset, submarine_methods))(submarine, 0);
    }
    for (j = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > j; j = (j + 1) & 255) {
      sector = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[j];
      ((Sector *)sector->area)->Update(0);
    }
    if (level->trail_timer >= 0) {
      trail_origin = &level->trail_position;
      if (level->trail_timer == 50) {
        nearest_distance = (Level *)((int)GetApp()->game->level->collision->GetDistance(
                                         trail_origin, (Vec3 *)level->trail_source->patches) +
                                     0x320000);
        index = 0;
        while (*(int *)&level->trail_source->path_points > index) {
          distance = GetApp()->game->level->collision->GetDistance(
              trail_origin, (Vec3 *)((int)level->trail_source->patches + index * 12));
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
        level->UpdateSparkTrail(is_reverse);
      } else if (level->trail_index >= 0 ||
                 level->trail_forward_index < *(int *)&level->trail_source->path_points - 1) {
        is_reverse = 0;
        level->UpdateSparkTrail(is_reverse);
      }
      level->trail_timer--;
    }
    level->state_timer = 20;
    if ((unsigned int)level->cutscene_camera->GetAnimation() <
        (unsigned int)(level->cutscene_camera->animator->unknown_6c->unknown_0->unknown_a - 4)) {
      break;
    }
    SendEntityEvent((int)GetApp()->game->dispatcher, level->player, level->player, 0, 44, NULL);
    SendEntityEvent((int)GetApp()->game->dispatcher, level->player, level->player, 0, 41, NULL);
    camera = (Camera *)level->player->camera;
    app3 = GetApp();
    height = app3->game->renderer->GetHeight();
    app4 = GetApp();
    camera->SetPerspective(app4->game->renderer->GetWidth() * 0x10000, height * 0x10000, 0x3c0000, 32768, 0x3200000);
    GetApp()->game->engine->camera = (Camera *)level->player->camera;
    clear_colour = Color_Create(NULL, 0, 0, 0, 255);
    level->StartScreenFlash(clear_colour, 10);
    level->fade_alpha = 0;
    if (clear_colour == NULL) {
      break;
    }
    operator delete((void *)(int)clear_colour);
    break;
  case 33:
    app = GetApp();
    if (app->game->input->IsKeyDown(KEY_SELECT) != 0) {
      level->ChangeState(35, 10);
      GetApp()->game->QueueKeyRelease(KEY_SELECT);
    }
    level->state_timer = 20;
    break;
  }
done:;
  return 1;
}

void Level::UpdateFade() {
  short alpha;
  int step_at_full;
  int step;
  int new_alpha;

  alpha = fade_alpha;
  switch ((unsigned int)fade_mode) {
  case 2:
    if (alpha >= 254) {
      step_at_full = fade_step;
      fade_delta = -step_at_full;
    }
    if (alpha <= 2) {
      fade_alpha = 1;
    }
    break;
  case 0:
    if (alpha >= 254) {
      step = fade_step;
      fade_delta = -step;
    }
    if (alpha <= 2) {
      fade_delta = AT(short, this, 264);
    }
    break;
  case 1:
    if (alpha <= 2) {
      fade_delta = AT(short, this, 264);
    }
    if (alpha < 254) {
      break;
    }
    fade_alpha = 255;
    break;
  }
  new_alpha = *(unsigned short *)&fade_alpha + *(unsigned short *)&fade_delta;
  fade_alpha = new_alpha;
  fade_position->alpha = (short)new_alpha;
  fade_quad->SetColour(0x4f2c0 * fade_position->red / 1000, 0x4f2c0 * fade_position->green / 1000,
                       0x4f2c0 * fade_position->blue / 1000, 0x4f2c0 * (short)new_alpha / 1000);
  fade_quad->Render();
  return;
}

// Shows the photograph for a while, then sets off the next ambush in the last level.
void Level::UpdatePhotograph() {
  int frames_left;
  App *app;
  Entity *trigger;
  App *app2;

  frames_left = photograph_timer - 1;
  photograph_timer = frames_left;
  if (frames_left <= 0) {
    photograph_timer = 0;
  } else {
    pause_menu->DrawPhotograph();
    if (photograph_timer != 1) {
      return;
    }
    if (pause_menu->sister_sprite != NULL) {
      delete pause_menu->sister_sprite;
      pause_menu->sister_sprite = NULL;
      if (GetApp()->game->level_number == 5) {
        app = GetApp();
        switch (app->game->level->difficulty_step) {
        case 3:
          trigger = GetApp()->game->FindEntityByName("zTRIGGER_12");
          if (trigger == NULL) {
            break;
          }
          app2 = GetApp();
          SendEntityEvent((int)app2->game->dispatcher, player, trigger, 0, 38, NULL);
          break;
        case 1:
          trigger = GetApp()->game->FindEntityByName("zTRIGGER_9");
          if (trigger == NULL) {
            break;
          }
          app2 = GetApp();
          SendEntityEvent((int)app2->game->dispatcher, player, trigger, 0, 38, NULL);
          break;
        case 2:
          trigger = GetApp()->game->FindEntityByName("zTRIGGER_11");
          if (trigger == NULL) {
            break;
          }
          app2 = GetApp();
          SendEntityEvent((int)app2->game->dispatcher, player, trigger, 0, 38, NULL);
          break;
        }
      }
    }
    GetApp()->game->ClearPauseOverride();
  }
}

void Level::UpdateSparkTrail(int reverse_only) {
  Vec3 point;
  Vec3 next_point;
  Flame *spark;
  OilSlick *source;
  short trail_index;
  int point_count;
  Flame *next_spark;

  if (reverse_only == 0 && this->trail_index > -1) {
    this->trail_index--;
  }
  if (this->trail_index >= 0) {
    point.Copy2((Vec3 *)((int)trail_source->patches + this->trail_index * 12));
    spark = new Flame(&point);
    GetApp()->game->level->effects->Add(7, &point, 50, spark);
  }
  if (reverse_only == 0) {
    source = trail_source;
    trail_index = trail_forward_index;
    if (trail_index < *(int *)&source->path_points) {
      trail_forward_index = trail_index + 1;
      point_count = *(int *)&source->path_points;
      if ((short)(trail_index + 1) < point_count) {
        next_point.Copy2((Vec3 *)((int)source->patches + (short)(trail_index + 1) * 12));
        next_spark = new Flame(&next_point);
        GetApp()->game->level->effects->Add(7, &next_point, 50, next_spark);
      }
    }
  }
}

// Updates everything in the level for one tick: sectors, entities, collisions and effects.
int Level::UpdateWorld(int elapsed) {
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
  Level *nearest_distance;
  int point_index;
  Level *distance;
  Level *best_distance;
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
    app->game->input->ClearKey(KEY_0);
  }
  (*(PendingSectorList *)&GetApp()->game->list_5).count = 0;
  (*(PendingSectorList *)&GetApp()->game->list_6).count = 0;
  if (((Function)Level_Update)(this) != 0) {
    return 1;
  }
  frame_count = *(signed char *)&frame;
  frame = (signed char)(frame_count + 1);
  if ((unsigned int)((frame_count + 1) & 255) > 127) {
    frame = 0;
  }
  messages->Update();
  tutorial->Update();
  if (player == NULL) {
    return 0;
  }
  GetApp()->game->IsEntityInWater(player);
  ApplySectorChanges();
  player_position[3] = 0;
  if ((*(Sectors *)&GetApp()->game->list_4).count == 0) {
    for (i = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > i; i = (i + 1) & 255) {
      first_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[i];
      sector_data = first_sector->sector;
      GET_POSITION(player, (Vec3 *)player_position);
      player_position[1] += 0x30000;
      if (((TriggerZone *)((int)sector_data + 624))->ContainsPoint((Vec3 *)player_position) != 0) {
        sector_data->SetVisible(1);
      }
    }
  }
  Checkpoints_Update(checkpoints);
  if (is_sector_change_pending != 0) {
    is_rebuild = 0;
    if (new_sector != NULL) {
      (*(Sectors *)&GetApp()->game->list_4).count = 0;
      renderer->FreeLevel();
      is_rebuild = 1;
      for (j = 0; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_3).count > j; j = (j + 1) & 255) {
        reset_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[j];
        reset_sector->sector->Deactivate();
      }
      GET_POSITION(player, (Vec3 *)player_position);
      player_position[1] += 0x50000;
      if (((TriggerZone *)new_sector->bounds)->ContainsPoint((Vec3 *)player_position) == 0) {
        LoadNearbySectors();
      }
      for (k = 0; new_sector->unknown_4f0 > k; k = (k + 1) & 255) {
        neighbour = (Neighbour *)&new_sector->sector[k];
        if (neighbour->sector != NULL && neighbour->sector->is_active == 0) {
          neighbour->sector->Activate();
        }
      }
      new_sector->unknown_4fc = 1;
    }
    is_sector_change_pending = 0;
  } else if (sectors_changed != 0 && unknown_148 == 0) {
    (*(Sectors *)&GetApp()->game->list_4).count = 0;
    renderer->FreeLevel();
    is_rebuild = 1;
    LoadNearbySectors();
  } else {
    player_sector = *(signed char *)&player->sector_index;
    is_player_sector_listed = 0;
    active_index = 0;
    GetApp()->game->list_7.entities_2.count = 0;
    for (; *(unsigned int *)&(*(Sectors *)&GetApp()->game->list_4).count > active_index;
         active_index = (active_index + 1) & 255) {
      active_entry = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[active_index];
      active_sector = active_entry->area;
      player_sector_entry = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[player_sector];
      if ((int)active_sector == (int)player_sector_entry->sector) {
        is_player_sector_listed = 1;
      }
      update_sector = (Group *)&(*(Sectors *)&GetApp()->game->list_4).items[active_index];
      ((Sector *)update_sector->area)->Update(elapsed);
    }
    for (m = 0; *(unsigned int *)&(*(PendingSectorList *)&props).count > m; m = (m + 1) & 255) {
      object_slot = (ObjectSlot *)&(*(PendingSectorList *)&props).items[m];
      if (object_slot->unknown_0->unknown_74 != 0) {
        object_methods = object_slot->unknown_0->object_methods;
        object_offset = object_methods->object_offset;
        METHOD(METHOD_ADDRESS(object_offset, object_methods))(object_slot->unknown_0, elapsed);
      }
    }
    is_rebuild = 0;
    if (is_player_sector_listed == 0) {
      own_sector = (SectorSlot *)&(*(Sectors *)&GetApp()->game->list_3).items[player_sector];
      own_sector->sector->Update(elapsed);
    }
  }
  index = 0;
  entity_count = (*(PendingSectorList *)&GetApp()->game->list_2).count & 255;
  for (; index < entity_count; index = (index + 1) & 255) {
    update_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
    updated_entity = update_entry->entity;
    if (updated_entity->is_solid != 0) {
      call_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[index];
      call_entry->entity->Update((BaseEngine *)elapsed);
      if (updated_entity->is_dead == NULL && updated_entity->is_active != 0) {
        is_targetable = updated_entity->is_hidden;
        if (is_targetable != 0 && updated_entity->is_dying == 0) {
          *player_position = 0;
          player_position[1] = 0;
          player_position[2] = 0;
          if (updated_entity->position->Equals((Vec3 *)player_position) == 0) {
            EntityList_Append((PendingSectorList *)&GetApp()->game->list_6, updated_entity);
          }
        }
      }
    }
  }
  for (n = 0; n < entity_count; n = (n + 1) & 255) {
    entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[n];
    type = *(signed char *)&entry->entity->type;
    is_skipped = type == 24;
    entities = (*(PendingSectorList *)&GetApp()->game->list_2).items;
    if (type != 24) {
      is_skipped = type == 20;
    }
    chosen_entry = (EntityEntry *)&entities[n];
    entity = chosen_entry->entity;
    if (!is_skipped && type != 25) {
      if (entity->is_active_2 != 0) {
        solid_entry = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[n];
        collision->UpdateEntitySector(solid_entry->entity);
      }
      if (entity->is_moving != 0) {
        is_solid_moving = entity->is_active_2;
        if (is_solid_moving != 0) {
          CheckEntityMove(entity);
        }
      }
      if ((type != 14 || entity->is_defeated == 0) && type < 17 && type != 5 && type != 6) {
        is_solid_standing = entity->is_active_2;
        if (is_solid_standing != 0) {
          CheckEntityFloor((EntityView2 *)entity);
        }
      }
    }
  }
  if (is_rebuild != 0) {
    renderer->BuildDrawLists();
    if (player_position[3] == 0) {
      sectors_changed = player_position[3];
    } else {
      sectors_changed = 1;
    }
  }
  loot_window->UpdateEnemyHealthBar(elapsed);
  hud->Update();
  hints->Update();
  if (trail_timer < 0) {
    return 0;
  }
  trail_origin = &trail_position;
  if (trail_timer == 50) {
    nearest_distance =
        (Level *)((int)GetApp()->game->level->collision->GetDistance(trail_origin, (Vec3 *)trail_source->patches) +
                  0x320000);
    point_index = 0;
    while (*(int *)&trail_source->path_points > point_index) {
      distance = GetApp()->game->level->collision->GetDistance(trail_origin,
                                                               (Vec3 *)((int)trail_source->patches + point_index * 12));
      best_distance = nearest_distance;
      if ((int)distance < (int)nearest_distance) {
        trail_index = point_index;
        trail_forward_index = point_index;
        best_distance = distance;
        trail_start_index = point_index;
      }
      point_index = (point_index + 1) & 255;
      nearest_distance = best_distance;
    }
    is_reverse = 1;
    UpdateSparkTrail(is_reverse);
  } else if (trail_index >= 0 || trail_forward_index < *(int *)&trail_source->path_points - 1) {
    is_reverse = 0;
    UpdateSparkTrail(is_reverse);
  }
  trail_timer--;
  return 0;
}

Level::~Level() {
  char time_text[16];
  char count_text[16];
  int index_text;
  int index;

  Unload();
  if (hints != NULL) {
    delete hints;
    hints = NULL;
  }
  if (reward_dialog != NULL) {
    delete reward_dialog;
    reward_dialog = NULL;
  }
  if (countdown_icon != NULL) {
    delete countdown_icon;
    countdown_icon = NULL;
  }
  if (slot_screen != NULL) {
    slot_screen->Destroy(1);
    slot_screen = NULL;
  }
  if (quad != NULL) {
    delete quad;
    quad = NULL;
  }
  if (quad_2 != NULL) {
    delete quad_2;
    quad_2 = NULL;
  }
  if (fade_quad != NULL) {
    delete fade_quad;
    fade_quad = NULL;
  }
  if (fade_position != NULL) {
    operator delete((void *)(int)fade_position);
    fade_position = NULL;
  }
  if (cutscene_camera != NULL) {
    delete cutscene_camera;
    cutscene_camera = NULL;
  }
  GetApp()->game->engine->log->Print("\n Aadeesh", 0);
  index = 0;
  do {
    SPRINTF(&index_text, "%d", index);
    SPRINTF(time_text, "%d", *(int *)((int)GetApp()->game + index * 12 + 160));
    SPRINTF(count_text, "%d", *(int *)((int)GetApp()->game + index * 12 + 164));
    GetApp()->game->engine->log->Print("\nindex = ", 0);
    GetApp()->game->engine->log->Print((char *)&index_text, 0);
    GetApp()->game->engine->log->Print(" Time =", 0);
    GetApp()->game->engine->log->Print(time_text, 0);
    GetApp()->game->engine->log->Print(" No Of Calls =", 0);
    GetApp()->game->engine->log->Print(count_text, 0);
    index++;
  } while (index < 23);
  ((List4 *)&props)->Destroy(0);
  unknown_254 = (int)List14_methods;
  if (pending_sectors != NULL) {
    FREE(pending_sectors);
    pending_sectors = NULL;
  }
  ((List4 *)&pending_sector_list)->Destroy(0);
  Array_Destruct((int)this + 228, (int)&unknown_84, -12, (int)PointSlot_Destroy);
}

Sector::Sector(char *name) {
  PtrList_Create(&entities_2);
  PtrList_Create(&doors);
  *(int *)&neighbors = (int)IntList_methods2;
  (*(Sectors *)&neighbors).capacity = 0;
  (*(Sectors *)&neighbors).growth = 16;
  (*(Sectors *)&neighbors).items = (Sector **)MALLOC(0);
  (*(Sectors *)&neighbors).count = 0;
  Array_Construct((int)this + 624, (int)this + 720, 12, (int)Vec3_Create);
  AT(int, this, 780) = (int)IntList_methods;
  unknown_30c.nav_node_capacity = 0;
  unknown_30c.nav_node_growth = 16;
  AT(int *, this, 784) = (int *)MALLOC(0);
  unknown_30c.nav_node_count = 0;
  SetName(name);
  model = NULL;
  GetApp()->game->engine->log->Print((char *)blank_log_text, 1);
  GetApp()->game->engine->log->Print((char *)blank_log_text, 1);
  player = GetApp()->game->FindEntityByName("player");
  visible = 0;
  is_active = 0;
  neighbor_count = 0;
  GetApp()->game->engine->log->Print((char *)blank_log_text, 1);
  vita_chamber = NULL;
  is_current = 0;
  SectorList_Append((Sectors *)&GetApp()->game->list_3, this);
  mode = 0;
}

void Sector::Activate() {
  GetApp()->game->renderer->AddLevelMeshes(model);
  SectorList_Append((Sectors *)&GetApp()->game->list_4, this);
  is_active = 1;
}

int PivotAnimator::AddEntity(int entity) {
  unsigned int needed;
  unsigned int capacity;
  int count;

  needed = event_array.count + 1;
  if (*(unsigned int *)&event_array.capacity < needed) {
    capacity = event_array.capacity + event_array.grow_by;
    event_array.capacity = capacity;
    if (capacity < needed) {
      event_array.capacity = needed;
    }
    event_array.entity = (int *)REALLOC(event_array.entity, event_array.capacity * 4);
  }
  count = event_array.count;
  event_array.count = count + 1;
  event_array.entity[count] = entity;
  return 1;
}

// Gathers everything standing inside this part of the level and wakes it up.
int Sector::CollectEntities() {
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

  unknown_30c.nav_node_count = 0;
  for (i = 0; *(unsigned int *)&GetApp()->game->list.entities_2.count > i; i = (i + 1) & 255) {
    GetApp();
    first_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
    if (first_slot->entity->type != 24) {
      second_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      if (second_slot->entity->type != 25) {
        third_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
        if (third_slot->entity->type != 26) {
          fourth_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
          if (fourth_slot->entity->type != 27) {
            fifth_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
            if (fifth_slot->entity->type != 28) {
              sixth_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
              if (sixth_slot->entity->type != 29) {
                seventh_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
                if (seventh_slot->entity->type != 30) {
                  eighth_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
                  if (eighth_slot->entity->type != 23) {
                    ninth_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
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
    check_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
    if (check_slot->entity->type == 25) {
      awake_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      if (awake_slot->entity->is_stunned != 0) {
        goto next_entity;
      }
    }
    position_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
    GET_POSITION(position_slot->entity, &position);
    if (((TriggerZone *)((int)this + 624))->ContainsPoint(&position) != 0) {
      wake_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      wake_slot->entity->GetName();
      add_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      EntityList_Append((PendingSectorList *)&entities_2, add_slot->entity);
      door_check_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
      if (door_check_slot->entity->type == 26) {
        door_slot = (EntitySlot *)&GetApp()->game->list.entities_2.items[i];
        EntityList_Append((PendingSectorList *)&doors, door_slot->entity);
      }
    }
  next_entity:;
  }
  for (j = 0; neighbor_count > j; j = (j + 1) & 255) {
    SectorList_Append((Sectors *)&neighbors, GetApp()->game->FindSectorByName((char *)((int)this + 25 * j * 4 + 121)));
  }
  player = GetApp()->game->FindEntityByName("player");
  this->player = player;
  if (player != NULL) {
    player_position = player->position;
  }
  return 1;
}

void Sector::Deactivate() {
  visible = 0;
  is_active = 0;
}

Model *Sector::LoadModel(Sector **sectors) {
  char file_name[100];

  if (model != NULL) {
    return NULL;
  }
  model = (Model *)(Level *)new Model(GetApp()->game->engine);
  STRCPY(file_name, ((char *)((int)this + 4)));
  STRCAT(file_name, ".m3d");
  Model_Load((ModelView *)model, file_name);
  GetApp()->game->engine->log->Print((char *)blank_log_text, 1);
  model->SetScale(0, 0, 0);
  model->SetRotation(0, 0, 0);
  return SetupSpecialMeshes();
}

int Sector::OpenDoorsFor(AnimatedEntity *visitor) {
  unsigned int i;
  Slot13 *slot;

  for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&doors).count > i; i = (i + 1) & 255) {
    slot = (Slot13 *)&(*(PendingSectorList *)&doors).items[i];
    slot->door->HandleVisitor(visitor);
  }
  return 0;
}

int Sector::SetName(char *name) {
  STRLEN(name);
  return STRCPY(((char *)((int)this + 4)), name);
}

int Sector::SetVisible(int visible) {
  int one;
  BrewHelpers *helpers;
  int was_active;
  App *app;

  one = 1;
  helpers = (BrewHelpers *)GET_HELPER();
  was_active = is_active;
  if (visible != 0) {
    if (was_active == 0) {
      app = helpers->GetAppInstance();
      app->game->level->sectors_changed = one;
    }
  } else if (was_active != 0) {
    app = helpers->GetAppInstance();
    app->game->level->sectors_changed = one;
  }
  this->visible = visible;
  return 0;
}

// Hides or changes particular pieces of scenery in the few rooms that have scripted moments.
Model *Sector::SetupSpecialMeshes() {
  Model *result;
  char *name;
  unsigned int q;
  unsigned int p;
  Model *model;
  unsigned int mesh_index;
  unsigned int k;
  unsigned int m;
  unsigned int n;
  unsigned int i;
  unsigned int j;
  Level *sector_mode;
  signed char mode;
  signed char sector13_mode;
  signed char sector16_mode;

  result = (Model *)(Level *)GetApp()->game->level_number;
  name = ((char *)((int)this + 4));
  switch ((unsigned int)result) {
  default:
    break;
  case 0:
    if (STRCMP(name, "01_welcome_to_rapture_a_sector01") == 0) {
      for (i = 0; this->model->part_count > i; i++) {
        if (STRCMP(((String *)((int)this->model->meshes + 123 * i * 4 + 128))->GetText(), "jonycutscene") == 0) {
          ((AnimatedModel *)this->model)->PauseAnimation(2, i);
          ((AnimatedModel *)this->model)->PauseAnimation(4, i);
        }
      }
      sector_mode = (Level *)1;
      this->mode = (signed char)(int)sector_mode;
      return (Model *)sector_mode;
    }
    result = (Model *)(Level *)STRCMP(name, "01_welcome_to_rapture_a_sector09");
    if ((unsigned int)result != 0) {
      break;
    }
    for (j = 0; this->model->part_count > j; j++) {
      if (STRCMP(((String *)((int)this->model->meshes + 123 * j * 4 + 128))->GetText(), "air_lock_area") == 0) {
        ((AnimatedModel *)this->model)->SetKeyEventValue(2, 1, j);
        ((AnimatedModel *)this->model)->PauseAnimation(2, j);
      }
    }
    sector_mode = (Level *)5;
    this->mode = (signed char)(int)sector_mode;
    return (Model *)sector_mode;
  case 1:
    mode = 4;
    sector13_mode = 4;
    sector16_mode = 4;
    if (STRCMP(name, "01_welcome_to_rapture_b_sector14") == 0) {
      for (k = 0; (model = this->model)->part_count > k; k++) {
        if (STRCMP(((String *)((int)model->meshes + 123 * k * 4 + 128))->GetText(), "waterfalllighting") == 0) {
          ((AnimatedModel *)this->model)->PauseAnimation(2, k);
        }
      }
      *(signed char *)&this->mode = mode;
      return model;
    }
    if (STRCMP(name, "01_welcome_to_rapture_b_sector13") == 0) {
      for (m = 0; (model = this->model)->part_count > m; m++) {
        if (STRCMP(((String *)((int)model->meshes + 123 * m * 4 + 128))->GetText(), "waterfalllighting") == 0) {
          ((AnimatedModel *)this->model)->PauseAnimation(2, m);
        }
      }
      mode = sector13_mode;
      *(signed char *)&this->mode = mode;
      return model;
    }
    result = (Model *)(Level *)STRCMP(name, "01_welcome_to_rapture_b_sector16");
    if ((unsigned int)result != 0) {
      break;
    }
    for (n = 0; (model = this->model)->part_count > n; n++) {
      if (STRCMP(((String *)((int)model->meshes + 123 * n * 4 + 128))->GetText(), "waterfalllighting") == 0) {
        ((AnimatedModel *)this->model)->PauseAnimation(2, n);
      }
    }
    mode = sector16_mode;
    *(signed char *)&this->mode = mode;
    return model;
  case 2:
    result = (Model *)(Level *)STRCMP(name, "02_medical_pevilion_a_sector03");
    if ((unsigned int)result != 0) {
      break;
    }
    mesh_index = 0;
    for (;;) {
      model = this->model;
      mode = 3;
      if (model->part_count <= mesh_index) {
        break;
      }
      if (STRCMP(((String *)((int)model->meshes + 123 * mesh_index * 4 + 128))->GetText(), "01_leveractivation") == 0) {
        ((AnimatedModel *)this->model)->PauseAnimation(2, mesh_index);
        ((AnimatedModel *)this->model)->PauseAnimation(4, mesh_index);
        this->model->OpenPrompt(0, mesh_index);
      }
      mesh_index++;
    }
    *(signed char *)&this->mode = mode;
    return model;
  case 3:
    result = (Model *)(Level *)STRCMP(name, "02_medical_pevilion_b_sector13");
    if ((unsigned int)result == 0) {
      for (p = 0; (result = this->model)->part_count > p; p++) {
        ((AnimatedModel *)result)->PauseAnimation(2, p);
        this->model->OpenPrompt(0, p);
      }
      this->mode = 3;
    } else {
    clear_mode:;
      this->mode = 0;
    }
    break;
  case 6:
    if (STRCMP(name, "04_smugglers_hideout_sector10") != 0 && STRCMP(name, "04_smugglers_hideout_sector08") != 0 &&
        STRCMP(name, "04_smugglers_hideout_sector14") != 0) {
      result = (Model *)(Level *)STRCMP(name, "04_smugglers_hideout_sector14");
      if ((unsigned int)result != 0) {
        goto clear_mode;
      }
    }
    for (q = 0; (result = this->model)->part_count > q; q++) {
      ((AnimatedModel *)result)->PauseAnimation(2, q);
      this->model->OpenPrompt(0, q);
    }
    this->mode = 3;
  case 4:
  case 5:
    break;
  }
  this->mode = 0;
  return (Model *)(Level *)(unsigned int)result;
}

// Runs everything in a room each frame, wakes the rooms next door and hints at a nearby revival chamber.
int Sector::Update(int elapsed) {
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
    name = ((char *)((int)this + 4));
    if (STRCMP(name, "01_welcome_to_rapture_a_sector10") == 0 && GetApp()->game->level->unknown_84 == 0) {
      first_oil = GetApp()->game->FindEntityByName("oil_1");
      if (first_oil != NULL) {
        GetApp()->game->level->trail_source = (OilSlick *)first_oil;
        GetApp()->game->level->trail_timer = 50;
        GetApp()->game->level->unknown_84 = 1;
        (&GetApp()->game->level->trail_position)->Copy2((Vec3 *)AT(int, first_oil, 440));
      }
    }
    if (STRCMP(name, "01_welcome_to_rapture_a_sector06") == 0 && *(int *)&GetApp()->game->level->unknown_88 == 0) {
      oil = GetApp()->game->FindEntityByName("oil_2");
      if (oil != NULL) {
        GetApp()->game->level->trail_source = (OilSlick *)oil;
        GetApp()->game->level->trail_timer = 50;
        *(int *)&GetApp()->game->level->unknown_88 = 1;
        app = GetApp();
        app->game->level->trail_position.Copy2((Vec3 *)AT(int, oil, 440));
      }
    }
  } else if (level_number == 6 && GetApp()->game->level->unknown_84 != 0) {
    oil = GetApp()->game->FindEntityByName("oil_1");
    GetApp()->game->level->trail_source = (OilSlick *)oil;
    GetApp()->game->level->trail_timer = 50;
    GetApp()->game->level->unknown_84 = 0;
    app = GetApp();
    app->game->level->trail_position.Copy2((Vec3 *)AT(int, oil, 440));
  }
  model->Update(0, 1);
  if (is_active != 0) {
    for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&entities_2).count > i; i++) {
      slot = (Match *)&(*(PendingSectorList *)&entities_2).items[i];
      entity = slot->entity;
      if (entity->is_solid != 0) {
        type = *(signed char *)&entity->type;
        if (type != 25 || entity->is_stunned == 0) {
          if (entity->is_dead != NULL && type == 25) {
            kind = *(signed char *)(unsigned char *)((int)entity + 380);
            if (kind == 41) {
              EntityList_Append((PendingSectorList *)&GetApp()->game->list_5, entity);
            }
          }
          moving_slot = (Match *)&(*(PendingSectorList *)&entities_2).items[i];
          moving_entity = moving_slot->entity;
          if (moving_entity->is_hidden != 0) {
            EntityList_Append((PendingSectorList *)&GetApp()->game->list_6, moving_entity);
          }
          update_slot = (Match *)&(*(PendingSectorList *)&entities_2).items[i];
          update_slot->entity->Update(NULL);
        }
      }
    }
  }
  if (((TriggerZone *)((int)this + 624))->ContainsPoint(player_position) != 0) {
    if (vita_chamber != NULL) {
      if (GetApp()->game->level->revive_point != vita_chamber) {
        AT(int, vita_chamber, 144) = 0;
      check_chamber:;
        if (((TriggerZone *)vita_chamber->bounds)->ContainsPoint(player_position) != 0) {
          GetApp()->game->level->revive_point = vita_chamber;
          AT(int, vita_chamber, 144) = 1;
        }
      } else if (AT(int, vita_chamber, 144) == 0) {
        goto check_chamber;
      }
      chamber = vita_chamber;
      GET_POSITION(player, &work);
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
      borrow = (unsigned int)((int)z_low + (int)x_low) < *&table_42;
      if (distance_high - (*&table_43 + borrow) < 0 !=
          (distance_high < *&table_43 != distance_high - *&table_43 < 0 !=
           (distance_high - *&table_43 < borrow != distance_high - *&table_43 - borrow < 0))) {
        to_chamber.y = 0;
        to_chamber.Normalize();
        player_facing = player->facing;
        work.x = player_facing->x;
        work.y = player_facing->y;
        work.z = player_facing->z;
        facing = to_chamber.GetSignedAngle(&work);
        if (facing < 0) {
          facing = -facing;
        }
        if (facing < 0xa0000) {
          hints = GetApp()->game->level->hints;
          work.x = 16;
          work.y = 1;
          hints->Show((Prop *)"Vita-Chamber", 100, 100, 2, work.x, work.y);
        }
      }
    }
    is_current = 1;
    SetVisible(1);
    neighbor_index = 0;
    active_count = (*(Sectors *)&GetApp()->game->list_4).count;
    for (; neighbor_count > neighbor_index; neighbor_index = (neighbor_index + 1) & 255) {
      neighbor_slot = (NeighbourEntry *)&(*(Sectors *)&neighbors).items[neighbor_index];
      neighbor_slot->sector->SetVisible(1);
    }
    if (neighbor_count + 1 != (active_count & 255)) {
      GetApp()->game->level->sectors_changed = 1;
    }
  }
  return 0;
}

// Takes a sector out of the game's list and frees everything it holds.
Sector::~Sector() {
  Game *game;
  unsigned int sector_count;
  unsigned int index;
  RevivePoint *chamber;

  (*(PendingSectorList *)&entities_2).count = 0;
  (*(Sectors *)&neighbors).count = 0;
  if (model != NULL) {
    delete model;
    model = NULL;
  }
  game = GetApp()->game;
  sector_count = (*(Sectors *)&game->list_3).count;
  index = 0;
  while (sector_count > index) {
    if ((*(Sectors *)&game->list_3).items[index] != this) {
      index++;
      continue;
    }
  next_step:;
    if (index != -1) {
      for (;;) {
        index++;
        if (*(unsigned int *)&(*(Sectors *)&game->list_3).count <= index) {
          break;
        }
        *(int *)((int)&(*(Sectors *)&game->list_3).items[index] - 4) = (int)(*(Sectors *)&game->list_3).items[index];
      }
      (*(Sectors *)&game->list_3).count = (*(Sectors *)&game->list_3).count - 1;
    }
    chamber = vita_chamber;
    if (chamber != NULL) {
      ((BoundingBox *)(TriggerZone *)chamber->bounds)->Destroy(0);
      operator delete((void *)(int)chamber);
      vita_chamber = NULL;
    }
    unknown_30c.nav_node_count = 0;
    AT(int, this, 780) = (int)IntList_methods;
    if (AT(int *, this, 784) != NULL) {
      FREE(AT(int *, this, 784));
      AT(int *, this, 784) = NULL;
    }
    ((BoundingBox *)((int)this + 624))->Destroy(0);
    *(int *)&neighbors = (int)IntList_methods2;
    if ((*(Sectors *)&neighbors).items != NULL) {
      FREE((*(Sectors *)&neighbors).items);
      (*(Sectors *)&neighbors).items = NULL;
    }
    ((List4 *)&doors)->Destroy(0);
    ((List4 *)&entities_2)->Destroy(0);
    return;
  }
  index = -1;
  goto next_step;
}
