// Puddles of water and oil.

#include "bioshock.h"

Water *Water_Create(Water *water, char *name) {
  int corners;

  if (water == NULL) {
    water = (Water *)operator_new(512);
    if (water == NULL) {
      water = NULL;
      return water;
    }
  }
  EntityBase_Create((EntityBase *)water, name);
  water->methods = (int)Water_methods;
  water->unknown_140 = (int)List4_methods;
  water->touching_grow = 16;
  water->touching_capacity = 0;
  water->touching = MALLOC(0);
  water->touching_count = 0;
  Array_Construct((int)water + 344, (int)&water->min_x, 12, (int)Vec3_Create);
  corners = (int)water + 500;
  Entity_SetType((EntityView5 *)water, 27);
  water->position = corners;
  water->is_stunned = 0;
  water->electrified_time = 0;
  return water;
}

void Water_AllocateVertices(Water *water, int count) {
  water->vertex_count = count;
  water->vertices = (TrackEntries *)Array_New(count, 12, 1, (int)Vec3_Create, 0);
}

int Water_HandleMessage(Water *water, EntityMessage *event) {
  Vec3 position;
  int i;
  Entity *target;
  int activity;
  int stun_time;

  if (*(unsigned char *)&event->kind == 2) {
    water->electrified_time = 70;
    water->is_stunned = 1;
    Effects_Add(GetApp()->game->level->effects, 21, &position, 70, (OwnerObject *)water);
    for (i = 0; (unsigned int)water->touching_count > (unsigned int)i; i = (unsigned int)i + 1 & 255) {
      target = water->touching[(unsigned int)i];
      if (target->is_stunned == 0 && target->is_solid != 0) {
        activity = target->is_active_2;
        if (activity != 0 && target->is_dead == NULL) {
          stun_time = target->is_dying;
          if (stun_time == 0) {
            SendEntityEvent(GetApp()->game->dispatcher, (Entity *)water, target, 0, 50, NULL);
          }
        }
      }
    }
  }
  return 0;
}

int Water_Render(void) { return 0; }

int Water_Reset(void) { return 0; }

void Water_SetMaxCorner(Water *water, Corner *corner) {
  AnyData *y;
  int z;

  y = corner->y;
  z = (int)corner->z;
  water->max_x_corner = corner->x;
  water->max_y_corner = y;
  water->max_z_corner = z;
}

void Water_SetMinCorner(Water *water, Vec3 *corner) {
  int y;
  int z;

  y = corner->y;
  z = corner->z;
  water->min_x_corner = corner->x;
  water->min_y_corner = y;
  water->min_z_corner = z;
}

int Water_Update(Water *water) {
  Vec3 position;
  int time_left;
  Player *player;
  unsigned int i;
  EntityEntry *slot;
  Entity *entity;
  int activity;
  int stun_time;
  unsigned int new_count;
  unsigned int new_capacity;
  int index;
  short water_id;
  Entity *target;

  if (water->electrified_time != 0) {
    time_left = water->electrified_time - 1;
    water->electrified_time = (signed char)time_left;
    if ((time_left & 255) == 0) {
      player = (Player *)Game_FindEntityByName(GetApp()->game, "player");
      water->player = player;
      water->is_stunned = 0;
      player->is_stunned = 0;
    }
  }
  water->touching_count = 0;
  for (i = 0; *(unsigned int *)&GetApp()->game->pending_sector_list.count > i; i++) {
    slot = (EntityEntry *)&GetApp()->game->pending_sector_list.items[i];
    entity = slot->entity;
    if (((unsigned int)(entity->type - 14) < 3 || entity->type == 0) && entity->is_dead == NULL &&
        entity->is_active_2 != 0) {
      activity = entity->is_solid;
      if (activity != 0 && entity->is_stunned == 0) {
        stun_time = entity->is_dying;
        if (stun_time == 0) {
          target = entity;
          VCALL(target, ENTITY_GET_POSITION)(&position, target);
          if (position.x >= water->min_x && position.x <= water->max_x && position.y >= water->min_y &&
              position.y <= water->max_y && position.z >= water->min_z && position.z <= water->max_z) {
            new_count = water->touching_count + 1;
            if (*(unsigned int *)&water->touching_capacity < new_count) {
              new_capacity = water->touching_capacity + water->touching_grow;
              water->touching_capacity = new_capacity;
              if (new_capacity < new_count) {
                water->touching_capacity = new_count;
              }
              water->touching = REALLOC(water->touching, water->touching_capacity * 4);
            }
            index = water->touching_count;
            water->touching_count = index + 1;
            water->touching[index] = entity;
            if (entity->is_in_hazard == 0) {
              entity->is_in_hazard = 1;
              water_id = water->id;
              entity->water_id = water_id;
            }
            if (water->is_stunned != 0) {
              SendEntityEvent(GetApp()->game->dispatcher, (Entity *)water, entity, 0, 50, NULL);
            }
          } else if (*(unsigned short *)&water->id == entity->water_id) {
            entity->is_in_hazard = 0;
          }
        }
      }
    }
  }
  return 0;
}

void Water_UpdateFloorHeight(void) {}

Quad *Water_Destroy(Water *water, int free_memory) {
  Quad *result;

  water->methods = (int)Water_methods;
  water->touching_count = 0;
  if (water->vertices != NULL) {
    Array_Delete((int)water->vertices, 12, (int)PointSlot_Destroy, 0);
  }
  Array_Destruct((int)water + 428, (int)&water->touching_capacity, -12, (int)PointSlot_Destroy);
  water->unknown_140 = (int)List4_methods;
  if (water->touching != NULL) {
    FREE(water->touching);
    water->touching = NULL;
  }
  result = EntityBase_Destroy((EntityBase *)water, 0);
  if (free_memory != 0) {
    return (Quad *)operator_delete((int)water);
  }
  return result;
}

OilSlick *OilSlick_Create(OilSlick *slick, char *name) {
  int position;

  if (slick == NULL) {
    slick = (OilSlick *)operator_new(488);
    if (slick == NULL) {
      slick = NULL;
      return slick;
    }
  }
  EntityBase_Create((EntityBase *)slick, name);
  slick->methods = (int)OilSlick_methods;
  Array_Construct((int)slick + 320, (int)slick + 416, 12, (int)Vec3_Create);
  position = (int)slick + 476;
  Entity_SetType((EntityView5 *)slick, 28);
  slick->position = position;
  return slick;
}

void OilSlick_CreatePatches(OilSlick *slick, int count) {
  slick->patch_count = count;
  slick->patches = (TrackEntries *)Array_New(count, 12, 1, (int)Vec3_Create, 0);
}

void OilSlick_SetAreaEnd(OilSlick *slick, EndPoint *point) {
  AnyData *y;
  int z;

  y = point->angle_x_2;
  z = point->low_z;
  slick->angle_x = point->angle_x;
  slick->angle_x_2 = y;
  slick->z_2 = z;
}

void OilSlick_SetAreaStart(OilSlick *slick, Vec3 *point) {
  int y;
  int z;

  y = point->y;
  z = point->z;
  slick->unknown_1c4 = point->x;
  slick->y = y;
  slick->z = z;
}

Quad *OilSlick_Destroy(OilSlick *slick, int should_free) {
  TrackEntries *empty;
  Quad *result;

  slick->methods = (int)OilSlick_methods;
  empty = NULL;
  if (slick->patches != NULL) {
    Array_Delete((int)slick->patches, 12, (int)PointSlot_Destroy, 0);
    slick->patches = empty;
  }
  Array_Destruct((int)slick + 404, (int)slick + 308, -12, (int)PointSlot_Destroy);
  result = EntityBase_Destroy((EntityBase *)slick, 0);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)slick);
  }
  return result;
}
