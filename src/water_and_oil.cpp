// Puddles of water and oil.

#include "bioshock.h"

Water::Water(char *name) : Entity(name) {
  int corners;

  unknown_140 = (int)List4_methods;
  touching_grow = 16;
  touching_capacity = 0;
  touching = (Entity **)MALLOC(0);
  touching_count = 0;
  Array_Construct((int)this + 344, (int)&unknown_158.min_x, 12, (int)Vec3_Create);
  corners = (int)this + 500;
  SetType(27);
  position = (Vec3 *)corners;
  is_stunned = 0;
  electrified_time = 0;
}

void Water::AllocateVertices(int count) {
  vertex_count = count;
  vertices = (TrackEntries *)Array_New(count, 12, 1, (int)Vec3_Create, 0);
}

int Water::HandleMessage(EntityMessage *event, int) {
  Vec3 position;
  int i;
  Entity *target;
  int activity;
  int stun_time;

  if (*(unsigned char *)&event->kind == 2) {
    electrified_time = 70;
    is_stunned = 1;
    GetApp()->game->level->effects->Add(21, &position, 70, this);
    for (i = 0; (unsigned int)touching_count > (unsigned int)i; i = (unsigned int)i + 1 & 255) {
      target = touching[(unsigned int)i];
      if (target->is_stunned == 0 && target->is_solid != 0) {
        activity = target->is_active_2;
        if (activity != 0 && target->is_dead == NULL) {
          stun_time = target->is_dying;
          if (stun_time == 0) {
            SendEntityEvent((int)GetApp()->game->dispatcher, this, target, 0, 50, NULL);
          }
        }
      }
    }
  }
  return 0;
}

int Water::Render() { return 0; }

int Water::Reset() { return 0; }

void Water::SetMaxCorner(Corner *corner) {
  AnyData *y;
  int z;

  y = corner->y;
  z = (int)corner->z;
  max_x_corner = corner->x;
  max_y_corner = y;
  max_z_corner = z;
}

void Water::SetMinCorner(Vec3 *corner) {
  int y;
  int z;

  y = corner->y;
  z = corner->z;
  min_x_corner = corner->x;
  min_y_corner = y;
  min_z_corner = z;
}

int Water::Update(BaseEngine *) {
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

  if (electrified_time != 0) {
    time_left = electrified_time - 1;
    electrified_time = (signed char)time_left;
    if ((time_left & 255) == 0) {
      player = (Player *)GetApp()->game->FindEntityByName("player");
      this->player = player;
      is_stunned = 0;
      player->is_stunned = 0;
    }
  }
  touching_count = 0;
  for (i = 0; *(unsigned int *)&(*(PendingSectorList *)&GetApp()->game->list_2).count > i; i++) {
    slot = (EntityEntry *)&(*(PendingSectorList *)&GetApp()->game->list_2).items[i];
    entity = slot->entity;
    if (((unsigned int)(entity->type - 14) < 3 || entity->type == 0) && entity->is_dead == NULL &&
        entity->is_active_2 != 0) {
      activity = entity->is_solid;
      if (activity != 0 && entity->is_stunned == 0) {
        stun_time = entity->is_dying;
        if (stun_time == 0) {
          target = entity;
          GET_POSITION(target, &position);
          if (position.x >= unknown_158.min_x && position.x <= (int)unknown_158.max_x &&
              position.y >= (int)unknown_158.min_y && position.y <= (int)unknown_158.max_y &&
              position.z >= (int)unknown_158.min_z && position.z <= (int)unknown_158.max_z) {
            new_count = touching_count + 1;
            if (*(unsigned int *)&touching_capacity < new_count) {
              new_capacity = touching_capacity + touching_grow;
              touching_capacity = new_capacity;
              if (new_capacity < new_count) {
                touching_capacity = new_count;
              }
              touching = (Entity **)REALLOC(touching, touching_capacity * 4);
            }
            index = touching_count;
            touching_count = index + 1;
            touching[index] = entity;
            if (entity->is_in_hazard == 0) {
              entity->is_in_hazard = 1;
              water_id = *(short *)&id;
              *(short *)&entity->water_id = water_id;
            }
            if (is_stunned != 0) {
              SendEntityEvent((int)GetApp()->game->dispatcher, this, entity, 0, 50, NULL);
            }
          } else if (*&id == *(short *)&entity->water_id) {
            entity->is_in_hazard = 0;
          }
        }
      }
    }
  }
  return 0;
}

int Water::UpdateFloorHeight() {}

Water::~Water() {
  touching_count = 0;
  if (vertices != NULL) {
    Array_Delete((int)vertices, 12, (int)PointSlot_Destroy, 0);
  }
  Array_Destruct((int)this + 428, (int)&touching_capacity, -12, (int)PointSlot_Destroy);
  unknown_140 = (int)List4_methods;
  if (touching != NULL) {
    FREE(touching);
    touching = NULL;
  }
}

OilSlick::OilSlick(char *name) : Entity(name) {
  int position;

  Array_Construct((int)this + 320, (int)this + 416, 12, (int)Vec3_Create);
  position = (int)this + 476;
  SetType(28);
  this->position = (Vec3 *)position;
}

void OilSlick::CreatePatches(int count) {
  path_points.reserved_0 = count;
  patches = (TrackEntries *)Array_New(count, 12, 1, (int)Vec3_Create, 0);
}

void OilSlick::SetAreaEnd2(EndPoint *point) {
  AnyData *y;
  int z;

  y = point->angle_x_2;
  z = point->low_z;
  angle_x = point->angle_x;
  angle_x_2 = y;
  z_2 = z;
}

void OilSlick::SetAreaStart2(Vec3 *point) {
  int y;
  int z;

  y = point->y;
  z = point->z;
  unknown_1c4 = point->x;
  this->y = y;
  this->z = z;
}

OilSlick::~OilSlick() {
  TrackEntries *empty;

  empty = NULL;
  if (patches != NULL) {
    Array_Delete((int)patches, 12, (int)PointSlot_Destroy, 0);
    patches = empty;
  }
  Array_Destruct((int)this + 404, (int)this + 308, -12, (int)PointSlot_Destroy);
}
