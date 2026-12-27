// What blocks movement, sight and shots.

#include "bioshock.h"

void CollisionMap_AddEntityToSector(CollisionMap *map, int sector_index, Entity *entity) {
  Sector *sector;
  unsigned int capacity;
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  if (sector_index != -1) {
    sector = (Sector *)((int)map->sectors + sector_index * 40);
    capacity = sector->entity_capacity;
    needed = sector->entity_count + 1;
    if (capacity < needed) {
      new_capacity = capacity + sector->entity_grow_by;
      sector->entity_capacity = new_capacity;
      if (new_capacity < needed) {
        sector->entity_capacity = needed;
      }
      sector->entities = REALLOC(sector->entities, sector->entity_capacity * 4);
    }
    index = sector->entity_count;
    sector->entity_count = index + 1;
    sector->entities[index] = entity;
  }
}

int CollisionMap_EntitiesOverlap(CollisionMap *map, Mover4 *mover, Destination *destination, Entity *other) {
  Vec3 mover_position;
  Vec3 other_position;
  int mover_radius;
  int other_radius_units;
  int other_height;
  int mover_radius_units;
  int mover_height;
  int other_y;
  int mover_y;
  int other_base_y;
  int dx;
  int dx_small;
  int dz;
  int dz_small;
  int distance_squared;
  int reach;
  int reach_small;

  if (other->radius != 0) {
    mover_radius = mover->mover_radius;
    if (mover_radius != 0) {
      other_radius_units = other->radius >> 8;
      other_height = (int)other->height;
      mover_radius_units = mover->mover_radius >> 8;
      mover_height = mover->mover_height;
      Vec3_Copy(&mover_position, mover->offset);
      Vec3_Copy(&other_position, other->position);
      mover_position.x >>= 8;
      mover_position.y >>= 8;
      mover_position.z >>= 8;
      other_position.x >>= 8;
      other_position.y >>= 8;
      other_y = other_position.y;
      other_position.z >>= 8;
      if (mover_position.y <= other_y + (other_height >> 8) + 20) {
        mover_y = mover_position.y;
        other_base_y = other_position.y;
        if (other_base_y <= mover_y + (mover_height >> 8) + 20) {
          dx = mover_position.x - other_position.x;
          dx_small = dx >> 6;
          dz = mover_position.z - other_position.z;
          dz_small = dz >> 6;
          distance_squared = (dx_small * dx_small >> 10) * 64 + (dz_small * dz_small >> 10) * 64;
          if (distance_squared < 2000) {
            reach = mover_radius_units + other_radius_units;
            if (reach * reach >= dz * dz + dx * dx) {
              return 1;
            }
          } else {
            reach_small = (mover_radius_units + other_radius_units) >> 6;
            if (distance_squared <= (reach_small * reach_small >> 10) * 64) {
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

int CollisionMap_FindSector(Map *map, Point *point, int start_sector) {
  unsigned int i;
  short *child_list;
  int first_child;

  i = start_sector;
descend:;
  for (;;) {
    child_list = map->unknown_14[i].unknown_c;
    if (child_list == NULL) {
      first_child = -1;
    } else {
      first_child = *child_list;
    }
    for (i = first_child; i < (unsigned int)(first_child + 8); i++) {
      if (CollisionMap_IsPointInSector(map, point, i) != 0) {
        if (map->unknown_14[i].unknown_c != NULL) {
          goto descend;
        }
        return i;
      }
    }
    break;
  }
  return -1;
}

int CollisionMap_GetAbsolute(CollisionMap *map, int value) {
  if (value < 0) {
    return -value;
  }
  return value;
}

// Distance between two points using a whole-number square root.
char *CollisionMap_GetDistance(CollisionMap *map, Vec3 *from, Vec3 *to) {
  Vec3 from_copy;
  Vec3 to_copy;
  int dx;
  int dy;
  int dz;
  int square;
  int high_bit;
  int middle_bit;
  unsigned int low_bit;
  int root;
  int correction;

  Vec3_Copy(&from_copy, from);
  Vec3_Copy(&to_copy, to);
  dx = (to->x - from->x) >> 10;
  dy = (to->y - from->y) >> 10;
  dz = (to->z - from->z) >> 10;
  square = dx * dx + dy * dy + dz * dz;
  if (square >> 16 != 0) {
    high_bit = 24;
  } else {
    high_bit = 8;
  }
  if (square >> high_bit != 0) {
    middle_bit = high_bit + 4;
  } else {
    middle_bit = high_bit - 4;
  }
  if (square >> middle_bit != 0) {
    low_bit = middle_bit + 2;
  } else {
    low_bit = middle_bit - 2;
  }
  if (square >> low_bit != 0) {
    low_bit += 2;
  }
  root = 1 << ((int)(low_bit + (low_bit >> 31)) >> 1);
  for (;;) {
    correction = (square - root * root) / (root * 2);
    if (correction == 0) {
      break;
    }
    root += correction;
  }
  return (char *)((root - 1) << 10);
}

int CollisionMap_GetSign(CollisionMap *map, int value) {
  if (value == 0) {
    return 0;
  }
  if (value > 0) {
    return 1;
  }
  return -1;
}

void CollisionMap_GetTriangleCornerA(Vec3 *corner, CollisionMap *map, int triangle_index) {
  Vec3 *vertex;

  vertex = &map->vertices[map->triangles[triangle_index].vertex_a];
  corner->x = vertex->x;
  corner->y = vertex->y;
  corner->z = vertex->z;
}

void CollisionMap_GetTriangleCornerB(Vec3 *corner, CollisionMap *map, int triangle_index) {
  Vec3 *vertex;

  vertex = &map->vertices[map->triangles[triangle_index].vertex_b];
  corner->x = vertex->x;
  corner->y = vertex->y;
  corner->z = vertex->z;
}

void CollisionMap_GetTriangleCornerC(Vec3 *corner, CollisionMap *map, int triangle_index) {
  Vec3 *vertex;

  vertex = &map->vertices[map->triangles[triangle_index].vertex_c];
  corner->x = vertex->x;
  corner->y = vertex->y;
  corner->z = vertex->z;
}

void CollisionMap_GetTriangleNormal(Vec3 *normal, CollisionMap *map, int triangle_index) {
  int *stored;

  stored = &map->triangles[triangle_index].normal;
  normal->x = *stored;
  normal->y = stored[1];
  normal->z = stored[2];
}

// True when no wall or closed door stands between the point and the target.
int CollisionMap_HasLineOfSight(CollisionMap *map, Vec3 *from, Target3 *target) {
  int cell_list[8];
  Vec3 target_position;
  Vec3 target_copy;
  Ray ray;
  Vec3 segment_start;
  Vec3 segment_end;
  Vec3 direction;
  Vec3 sample;
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_temp;
  Vec3 hit_point;
  Vec3 intersection;
  int target_y;
  int target_height;
  unsigned int cell;
  int start_sector;
  int length;
  int length_units;
  int steps;
  int j;
  int base_x;
  int fraction;
  int sector_at_sample;
  unsigned int sector_total;
  int walked;
  unsigned int i;
  unsigned int sector_slot;
  int sector_id;
  Sector *sector;
  unsigned int slot;
  SectorEntry *entry;
  Entity *entity;
  unsigned char target_type;
  int not_special_kind;
  int is_closed;
  SectorEntry *bounds_min_entry;
  SectorEntry *bounds_max_entry;
  int max_z;
  int dir_z;
  int dir_y;
  int dir_x;
  int march;
  int march_small;
  int march_x;
  int march_y;
  char *march_z;
  int door_max_z;
  int triangle_sector;
  Sector *triangle_cell;
  unsigned int triangle_slot;
  short triangle_index;
  int hit_y;
  int hit_z;
  int blocked;
  int origin_x;
  int walk_fraction;
  int sector_at_step;
  Target3 *target_self;

  target_self = target;
  VCALL(target_self, ENTITY_GET_POSITION)(&target_position, target_self);
  if (target->unknown_4 != 5) {
    target_y = target_position.y;
    target_height = target->target_height;
    target_position.y = target_y + target_height;
  } else {
    target_position.x += ((target->unknown_70->unknown_0 >> 6) * 4096 >> 10) * 64;
    target_position.z += ((target->unknown_70->unknown_8 >> 6) * 4096 >> 10) * 64;
  }
  Vec3_Copy(&target_copy, &target_position);
  map->trace_hit->kind = 0;
  map->trace_hit->entity = NULL;
  Vec3_Copy(&map->trace_hit->point, from);
  Vec3_Subtract((Vec3 *)&ray, &target_position, from);
  ray.dir_x >>= 3;
  ray.dir_y >>= 3;
  ray.dir_z >>= 3;
  Vec3_Normalize((Vec3 *)&ray);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = CollisionMap_FindSector((Map *)map, (Point *)from, 0);
  if (start_sector == -1) {
    return 0;
  }
  if (start_sector == CollisionMap_FindSector((Map *)map, (Point *)&target_position, 0)) {
    Vec3_Copy(&segment_start, from);
    Vec3_Copy(&segment_end, &target_position);
    length = (int)CollisionMap_GetDistance(map, &segment_start, &segment_end);
    *cell_list = start_sector;
    ray.length = length;
    sector_total = 1;
  test_sectors:;
    cell_list[7] = (int)&direction;
    for (i = 0; i < sector_total; i++) {
      if (cell_list[i] != -1) {
        triangle_slot = 0;
        for (;;) {
          triangle_sector = cell_list[i];
          triangle_cell = (Sector *)((int)map->sectors + triangle_sector * 40);
          if (*(unsigned int *)&*triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)map->sectors + triangle_sector * 40 + 4) + triangle_slot * 2);
          CollisionMap_GetTriangleCornerA(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_a, &corner_temp);
          CollisionMap_GetTriangleCornerB(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_b, &corner_temp);
          CollisionMap_GetTriangleCornerC(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_c, &corner_temp);
          CollisionMap_GetTriangleNormal(&hit_point, map, triangle_index);
          Vec3_Copy(&corner_temp, &hit_point);
          Vec3_Copy(&sample, &corner_a);
          Vec3_Copy((Vec3 *)cell_list[7], &corner_b);
          Vec3_Copy(&segment_end, &corner_c);
          Vec3_Copy(&segment_start, &corner_temp);
          CollisionMap_IntersectSegmentTriangle(&intersection, map, (Triangle *)&sample, from, &target_position,
                                                (Vec3 *)&ray);
          Vec3_Copy(&hit_point, &intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                blocked = 0;
                Vec3_Destroy(&sample, 0);
                return blocked;
              }
            }
          }
          Vec3_Destroy(&sample, 0);
          triangle_slot++;
        }
      }
    }
    sector_slot = 0;
    while (sector_slot < sector_total) {
      if (cell_list[sector_slot] == -1) {
        sector_slot = (sector_slot + 1) & 255;
        continue;
      }
      slot = 0;
      for (;;) {
        sector_id = cell_list[sector_slot];
        sector = (Sector *)((int)map->sectors + sector_id * 40);
        if (*(unsigned int *)&sector->entity_count <= slot) {
          break;
        }
        entry = (SectorEntry *)&sector->entities[slot];
        entity = entry->entity;
        if (entity == NULL || entity->type != 26 || entity->is_solid == 0) {
          slot = (slot + 1) & 255;
          continue;
        }
        target_type = *(signed char *)&target->unknown_4;
        if (entity->unknown_174 == 0 || entity->unknown_174 == 2) {
          is_closed = 1;
        } else {
          is_closed = 0;
        }
        not_special_kind = target_type - 30;
        if (not_special_kind != 0) {
          not_special_kind = 1;
        }
        if (is_closed == 0 || not_special_kind == 0) {
          slot = (slot + 1) & 255;
          continue;
        }
        bounds_min_entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_id * 40 + 20) + slot * 4);
        Vec3_Copy(&segment_start, (Vec3 *)&bounds_min_entry->entity->offset.z);
        bounds_max_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[sector_slot] * 40 + 20) + slot * 4);
        Vec3_Copy(&segment_end, (Vec3 *)&bounds_max_entry->entity->unknown_20c);
        segment_start.x -= 0x20000;
        segment_start.y -= 0x20000;
        segment_start.z += 0x20000;
        segment_end.x += 0x20000;
        segment_end.y += 0x20000;
        max_z = segment_end.z;
        direction.z = ray.length;
        dir_z = ray.dir_z;
        dir_y = ray.dir_y;
        segment_end.z = max_z - 0x20000;
        dir_x = ray.dir_x;
        march = 0;
        while (march <= direction.z) {
          march_small = march >> 6;
          march_x = from->x + ((dir_x >> 6) * march_small >> 10) * 64;
          march_y = from->y + ((dir_y >> 6) * march_small >> 10) * 64;
          march_z = (char *)(from->z + ((dir_z >> 6) * march_small >> 10) * 64);
          if (march_x < segment_start.x || march_x > segment_end.x || march_y < segment_start.y ||
              march_y > segment_end.y) {
            march += 16384;
            continue;
          }
          door_max_z = segment_start.z;
          if ((int)march_z <= door_max_z && (int)march_z >= segment_end.z) {
            return 0;
          }
          march += 16384;
        }
        slot = (slot + 1) & 255;
      }
      sector_slot = (sector_slot + 1) & 255;
    }
    return 1;
  }
  Vec3_Copy(&segment_start, from);
  Vec3_Copy(&segment_end, &target_position);
  ray.length = (int)CollisionMap_GetDistance(map, &segment_start, &segment_end);
  Vec3_Subtract(&direction, &segment_end, &segment_start);
  direction.x >>= 3;
  direction.y >>= 3;
  direction.z >>= 3;
  Vec3_Normalize(&direction);
  length_units = (unsigned int)ray.length >> 16;
  steps = length_units / 20;
  walked = 0;
  sector_total = 0;
  if (steps == 0) {
    for (j = 0; j <= length_units; j++) {
      sample.x = segment_start.x;
      base_x = sample.x;
      sample.y = segment_start.y;
      sample.z = segment_start.z;
      fraction = j * 0x10000 >> 6;
      sample.x = base_x + ((direction.x >> 6) * fraction >> 10) * 64;
      sample.y += ((direction.y >> 6) * fraction >> 10) * 64;
      sample.z += ((direction.z >> 6) * fraction >> 10) * 64;
      sector_at_sample = CollisionMap_FindSector((Map *)map, (Point *)&sample, 0);
      if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_sample && sector_at_sample != -1) {
        cell_list[sector_total] = sector_at_sample;
        sector_total++;
        if (sector_total >= 7) {
          return 0;
        }
      }
    }
    goto test_sectors;
  }
  for (; walked <= length_units; walked += steps) {
    sample.x = segment_start.x;
    origin_x = sample.x;
    sample.y = segment_start.y;
    sample.z = segment_start.z;
    walk_fraction = walked * 0x10000 >> 6;
    sample.x = origin_x + ((direction.x >> 6) * walk_fraction >> 10) * 64;
    sample.y += ((direction.y >> 6) * walk_fraction >> 10) * 64;
    sample.z += ((direction.z >> 6) * walk_fraction >> 10) * 64;
    sector_at_step = CollisionMap_FindSector((Map *)map, (Point *)&sample, 0);
    if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_step && sector_at_step != -1) {
      cell_list[sector_total] = sector_at_step;
      sector_total++;
      if (sector_total >= 7) {
        return 0;
      }
    }
  }
  goto test_sectors;
}

// Fixed-point test of where a line segment crosses a triangle; returns zero when it misses.
void CollisionMap_IntersectSegmentTriangle(Vec3 *hit_point, CollisionMap *map, Triangle *triangle, Vec3 *start,
                                           Vec3 *end, Vec3 *direction) {
  ToStart to_start;
  Scratch to_end;
  Scratch result;
  Scratch difference;
  MethodOwner *direction_x;
  Scratch scratch;
  Hit hit;
  int start_distance;
  int end_distance;
  int start_side;
  int normal_x;
  long long dot_x;
  NegatedY *negated_y;
  int normal_y;
  long long dot_y;
  SumLow *sum_low;
  int sum_high;
  SumLow *negated_z;
  int normal_z;
  MethodOwner *along_x;
  long long facing_x;
  MethodOwner *along_y;
  unsigned int normal_y_copy;
  long long facing_y;
  NegatedY *along_z;
  int facing_total;
  SumLow *numerator;
  long long ratio;
  int ratio_sign;
  long long facing_y_fixed;
  long long facing_x_fixed;
  long long dot_y_fixed;
  result.sum_high = 0;
  result.negated_y = 0;
  result.sum_low = 0;
  Vec3_Subtract((Vec3 *)&difference, (Vec3 *)start, (Vec3 *)triangle);
  ((void (*)(MethodOwner *, MethodOwner *))Vec3_Copy)((MethodOwner *)&to_start, (MethodOwner *)&difference);
  Vec3_Subtract((Vec3 *)&difference, (Vec3 *)end, (Vec3 *)triangle);
  ((void (*)(MethodOwner *, MethodOwner *))Vec3_Copy)((MethodOwner *)&to_end, (MethodOwner *)&difference);
  start_distance = (int)Vec3_Dot((Vec3 *)&to_start, (Vec3 *)((int)(MethodOwner *)triangle + 36));
  end_distance = (int)Vec3_Dot((Vec3 *)&to_end, (Vec3 *)((int)(MethodOwner *)triangle + 36));
  start_side = CollisionMap_GetSign((CollisionMap *)(int)map, start_distance);
  if (start_side != CollisionMap_GetSign((CollisionMap *)(int)map, end_distance)) {
    ((void (*)(MethodOwner *, MethodOwner *))Vec3_Copy)((MethodOwner *)(int)&direction_x, (MethodOwner *)direction);
    normal_x = ((MethodOwner *)triangle)->unknown_24;
    dot_x = ((long long)-to_start.methods >> 1) * ((long long)normal_x >> 1);
    hit.sum_low = (SumLow *)(dot_x >> 14);
    scratch.sum_high = (int)(dot_x >> 32) >> 14;
    negated_y = to_start.negated_y;
    normal_y = ((MethodOwner *)triangle)->unknown_28;
    to_start.normal_y_copy = normal_y;
    to_start.unknown_24 = normal_y >> 31;
    dot_y = ((long long)-(int)negated_y >> 1) * ((long long)normal_y >> 1);
    dot_y_fixed = dot_y >> 14;
    sum_low = hit.sum_low;
    sum_high = scratch.sum_high;
    scratch.negated_y = (NegatedY *)((int)dot_y_fixed + (int)sum_low);
    scratch.sum_low = (SumLow *)(sum_high + ((int)(dot_y >> 32) >> 14) +
                                 ((unsigned int)((int)dot_y_fixed + (int)sum_low) < (unsigned int)dot_y_fixed));
    negated_z = to_start.sum_low;
    normal_z = ((MethodOwner *)triangle)->unknown_2c;
    to_start.normal_z = normal_z;
    to_start.unknown_1c = normal_z >> 31;
    difference.sum_low = (SumLow *)((int)(((long long)-(int)negated_z >> 1) * ((long long)normal_z >> 1) >> 14) +
                                    (int)scratch.negated_y);
    along_x = direction_x;
    to_start.along_x = (int)along_x;
    to_start.unknown_14 = (int)along_x >> 31;
    facing_x = ((long long)(int)along_x >> 1) * ((long long)normal_x >> 1);
    facing_x_fixed = facing_x >> 14;
    along_y = (MethodOwner *)difference.sum_high;
    to_start.direction_x = along_y;
    normal_y_copy = to_start.normal_y_copy;
    to_start.two_zsign = (TwoZSign *)((int)along_y >> 31);
    facing_y = ((long long)(int)along_y >> 1) *
               ((long long)(to_start.unknown_24 >> 1) << 32 | ((to_start.unknown_24 << 31) | (normal_y_copy >> 1)));
    facing_y_fixed = facing_y >> 14;
    scratch.negated_y = (NegatedY *)((int)facing_y_fixed + (int)facing_x_fixed);
    scratch.sum_low =
        (SumLow *)(((int)(facing_x >> 32) >> 14) + ((int)(facing_y >> 32) >> 14) +
                   ((unsigned int)((int)facing_y_fixed + (int)facing_x_fixed) < (unsigned int)facing_y_fixed));
    along_z = difference.negated_y;
    facing_total = (int)(((long long)(int)along_z >> 1) *
                             ((long long)(to_start.unknown_1c >> 1) << 32 |
                              ((*(unsigned int *)&to_start.normal_z >> 1) | (to_start.unknown_1c << 31))) >>
                         14) +
                   (int)scratch.negated_y;
    numerator = difference.sum_low;
    scratch.sum_low = (SumLow *)((int)numerator >> 31 << 16 | (unsigned int)(int)numerator >> 16);
    if (facing_total == 0) {
      facing_total = 0x10000;
    }
    ratio =
        ((long long)(int)scratch.sum_low << 32 | (unsigned int)((int)numerator * 0x10000)) / (long long)facing_total;
    ratio_sign = (int)ratio >> 31;
    hit.negated_y = (NegatedY *)((long long)(int)ratio >> 1);
    hit.sum_low = (SumLow *)(ratio_sign >> 1);
    scratch.sum_high = (int)(*(long long *)&hit.negated_y *
                                 ((long long)(to_start.unknown_14 >> 1) << 32 |
                                  ((*(unsigned int *)&to_start.along_x >> 1) | (to_start.unknown_14 << 31))) >>
                             14) +
                       ((MethodOwner *)start)->methods;
    hit.negated_y = (NegatedY *)((long long)(int)ratio >> 1);
    hit.sum_low = (SumLow *)(ratio_sign >> 1);
    scratch.negated_y =
        (NegatedY *)((int)(*(long long *)&hit.negated_y *
                               ((long long)((int)to_start.two_zsign >> 1) << 32 |
                                ((unsigned int)to_start.direction_x >> 1 | (int)to_start.two_zsign << 31)) >>
                           14) +
                     (int)((MethodOwner *)start)->negated_y);
    scratch.sum_low = (SumLow *)((int)(((long long)(int)ratio >> 1) * ((long long)(int)along_z >> 1) >> 14) +
                                 (int)((MethodOwner *)start)->sum_low);
    hit.methods = scratch.sum_high;
    hit.negated_y = scratch.negated_y;
    hit.sum_low = scratch.sum_low;
    if (CollisionMap_IsPointInTriangle((CollisionMap *)(int)map, (Triangle *)triangle, (Point6 *)&hit) != 0) {
      ((void (*)(MethodOwner *, MethodOwner *))Vec3_Copy)((MethodOwner *)&result, (MethodOwner *)&scratch);
    }
  }
  ((MethodOwner *)hit_point)->methods = result.sum_high;
  ((MethodOwner *)hit_point)->negated_y = result.negated_y;
  ((MethodOwner *)hit_point)->sum_low = result.sum_low;
}

int CollisionMap_IsPointInSector(Map *map, Point *point, int sector_index) {
  Vec3 max_corner;
  Vec3 min_corner;
  Vec3 corner;
  Vec3 *max_bounds;
  Vec3 *min_bounds;
  int point_z;
  int min_z;

  max_bounds = &map->unknown_14[sector_index].offset[1];
  corner.x = max_bounds->x;
  corner.y = max_bounds->y;
  corner.z = max_bounds->z;
  Vec3_Copy(&max_corner, &corner);
  min_bounds = map->unknown_14[sector_index].offset;
  corner.x = min_bounds->x;
  corner.y = min_bounds->y;
  corner.z = min_bounds->z;
  Vec3_Copy(&min_corner, &corner);
  if (point->box_min_z >= min_corner.x && point->box_min_z <= max_corner.x && point->unknown_4 >= min_corner.y &&
      point->unknown_4 <= max_corner.y) {
    point_z = point->point_z;
    min_z = min_corner.z;
    if (point_z <= min_z && point_z >= max_corner.z) {
      return 1;
    }
  }
  return 0;
}

// Scales numbers down as needed so the whole-number math does not overflow.
int CollisionMap_IsPointInTriangle(CollisionMap *map, Triangle *triangle, Point6 *point) {
  Vec3 edge_b;
  Vec3 edge_c;
  Vec3 to_point;
  Vec3 difference;
  int difference_temp[3];
  int edge_b_x;
  int edge_c_x;
  int edge_b_y;
  int edge_c_y;
  int edge_b_z;
  int edge_c_z;
  char *size_x;
  char *size_x_again;
  char *size_y;
  int dot_bb;
  int dot_bc;
  int dot_cc;
  int point_y;
  int point_z;
  int dot_pb;
  int dot_pc;
  int denominator;
  int s_numerator;
  int cross_left;
  int cross_right;
  int t_numerator;
  signed char is_s_negative;
  signed char is_s_zero;
  signed char is_t_negative;
  int numerator_sum;
  int limit;

  triangle->unknown_0 >>= 6;
  triangle->first_y >>= 6;
  triangle->first_word >>= 6;
  triangle->corner_b.x >>= 6;
  triangle->corner_b.y >>= 6;
  triangle->corner_b.z >>= 6;
  triangle->corner_c.x >>= 6;
  triangle->corner_c.y >>= 6;
  triangle->corner_c.z >>= 6;
  triangle->normal.x >>= 6;
  triangle->normal.y >>= 6;
  triangle->normal.z >>= 6;
  point->unknown_0 >>= 6;
  point->point_y >>= 6;
  point->point_z >>= 6;
  Vec3_Subtract(&difference, &triangle->corner_b, (Vec3 *)triangle);
  Vec3_Copy(&edge_b, &difference);
  Vec3_Subtract(&difference, &triangle->corner_c, (Vec3 *)triangle);
  Vec3_Copy(&edge_c, &difference);
  edge_b_x = CollisionMap_GetAbsolute(map, edge_b.x);
  edge_c_x = CollisionMap_GetAbsolute(map, edge_c.x);
  edge_b_y = CollisionMap_GetAbsolute(map, edge_b.y);
  edge_c_y = CollisionMap_GetAbsolute(map, edge_c.y);
  edge_b_z = CollisionMap_GetAbsolute(map, edge_b.z);
  edge_c_z = CollisionMap_GetAbsolute(map, edge_c.z);
  CollisionMap_GetAbsolute(map, edge_b_x - edge_c_x);
  CollisionMap_GetAbsolute(map, edge_b_y - edge_c_y);
  CollisionMap_GetAbsolute(map, edge_b_z - edge_c_z);
  size_x = (char *)CollisionMap_GetAbsolute(map, edge_b.x);
  if ((int)size_x >= CollisionMap_GetAbsolute(map, edge_b.y)) {
    size_x_again = (char *)CollisionMap_GetAbsolute(map, edge_b.x);
    if ((int)size_x_again >= CollisionMap_GetAbsolute(map, edge_b.z)) {
      if (CollisionMap_GetAbsolute(map, edge_b.x) < 2000) {
      scale_up:;
        edge_b.x *= 8;
        edge_b.y *= 8;
        edge_b.z *= 8;
        edge_c.x *= 8;
        edge_c.y *= 8;
        edge_c.z *= 8;
      }
    } else {
    check_z:;
      if (CollisionMap_GetAbsolute(map, edge_b.z) < 2000) {
        goto scale_up;
      }
    }
  } else {
    size_y = (char *)CollisionMap_GetAbsolute(map, edge_b.y);
    if ((int)size_y >= CollisionMap_GetAbsolute(map, edge_b.z)) {
      if (CollisionMap_GetAbsolute(map, edge_b.y) < 2000) {
        goto scale_up;
      }
    } else {
      goto check_z;
    }
  }
  dot_bb = (int)Vec3_Dot(&edge_b, &edge_b);
  dot_bc = (int)Vec3_Dot(&edge_b, &edge_c);
  dot_cc = (int)Vec3_Dot(&edge_c, &edge_c);
  point_y = point->point_y;
  point_z = point->point_z;
  difference.x = point->unknown_0;
  difference.y = point_y;
  difference.z = point_z;
  Vec3_Subtract((Vec3 *)difference_temp, &difference, (Vec3 *)triangle);
  Vec3_Copy(&to_point, (Vec3 *)difference_temp);
  dot_pb = (int)Vec3_Dot(&to_point, &edge_b);
  dot_pc = (int)Vec3_Dot(&to_point, &edge_c);
  if (CollisionMap_GetAbsolute(map, dot_bb) > 10000 || CollisionMap_GetAbsolute(map, dot_bc) > 10000 ||
      CollisionMap_GetAbsolute(map, dot_cc) > 10000 || CollisionMap_GetAbsolute(map, dot_pb) > 10000 ||
      CollisionMap_GetAbsolute(map, dot_pc) > 10000) {
    dot_bb >>= 6;
    dot_bc >>= 6;
    dot_cc >>= 6;
    dot_pb >>= 6;
    dot_pc >>= 6;
  }
  denominator = dot_bc * dot_bc - dot_bb * dot_cc;
  if (denominator == 0) {
    edge_b.x *= 4;
    edge_b.y *= 4;
    edge_b.z *= 4;
    edge_c.x *= 4;
    edge_c.y *= 4;
    edge_c.z *= 4;
    to_point.x *= 4;
    to_point.y *= 4;
    to_point.z *= 4;
    dot_bb = (int)Vec3_Dot(&edge_b, &edge_b);
    dot_bc = (int)Vec3_Dot(&edge_b, &edge_c);
    dot_cc = (int)Vec3_Dot(&edge_c, &edge_c);
    dot_pb = (int)Vec3_Dot(&to_point, &edge_b);
    dot_pc = (int)Vec3_Dot(&to_point, &edge_c);
    denominator = dot_bc * dot_bc - dot_bb * dot_cc;
    if (denominator == 0) {
      denominator = 1;
    }
  }
  s_numerator = dot_bc * dot_pc - dot_cc * dot_pb;
  cross_left = dot_bc * dot_pb;
  cross_right = dot_bb * dot_pc;
  t_numerator = cross_left - cross_right;
  is_s_negative = s_numerator < 0;
  is_s_zero = s_numerator == 0;
  if (is_s_negative) {
    if (denominator > 0) {
      return 0;
    }
    if (denominator < 0 && s_numerator < denominator) {
      return 0;
    }
  } else if (!is_s_zero && !is_s_negative) {
    if (denominator < 0) {
      return 0;
    }
    if (denominator > 0 && s_numerator > denominator) {
      return 0;
    }
  }
  is_t_negative = t_numerator < 0;
  if (is_t_negative) {
    if (denominator > 0) {
      return 0;
    }
  } else if (cross_left != cross_right && !is_t_negative && denominator < 0) {
    return 0;
  }
  numerator_sum = (s_numerator >> 6) + (t_numerator >> 6);
  limit = denominator >> 6;
  if (numerator_sum > 0) {
    if (limit > 0 && numerator_sum > limit) {
      return 0;
    }
  } else if (numerator_sum < 0 && limit < 0 && numerator_sum < limit) {
    return 0;
  }
  return 1;
}

int CollisionMap_SegmentHitsCylinder(CollisionMap *map, Vec3 *start, Vec3 *end, Vec3 *center, int mover_radius,
                                     int target_radius, int mode) {
  int start_x;
  int start_z;
  int center_x;
  int end_z;
  int start_y;
  int end_x;
  int radius_units;
  int target_radius_units;
  int center_z;
  int center_y;
  int center_bottom;
  int end_y;
  int center_tile_x;
  int start_tile_x;
  int start_tile_z;
  int end_tile_z;
  int end_tile_x;
  int center_tile_z;
  int dx;
  int dz;
  int along;
  int offset_x;
  int offset_z;
  int distance_squared;
  int reach_squared;

  start_x = start->x;
  start_z = start->z;
  center_x = center->x;
  end_z = end->z;
  start_y = start->y >> 16;
  end_x = end->x;
  radius_units = mover_radius >> 16;
  target_radius_units = target_radius >> 16;
  center_z = center->z;
  center_y = center->y >> 16;
  center_bottom = center_y - 8;
  end_y = end->y >> 16;
  center_tile_x = center_x >> 16;
  start_tile_x = start_x >> 16;
  start_tile_z = start_z >> 16;
  end_tile_z = end_z >> 16;
  end_tile_x = end_x >> 16;
  center_tile_z = center_z >> 16;
  if (!(start_y < center_bottom && end_y < center_bottom) && (center_y + 10 >= start_y || center_y + 10 >= end_y) &&
      (start_tile_x != end_tile_x || start_tile_z != end_tile_z)) {
    dx = end_tile_x - start_tile_x;
    dz = end_tile_z - start_tile_z;
    along = ((center_tile_z - start_tile_z) * dz + (center_tile_x - start_tile_x) * dx) * 64 / (dz * dz + dx * dx);
    if (along >= 0 && along <= 64) {
      offset_x = center_tile_x - (start_tile_x + (dx * along >> 6));
      offset_z = center_tile_z - (start_tile_z + (dz * along >> 6));
      distance_squared = offset_z * offset_z + offset_x * offset_x;
      reach_squared = target_radius_units * target_radius_units + radius_units * radius_units;
      if (mode == 5) {
        if (distance_squared <= reach_squared * 4) {
          return 1;
        }
      } else if (distance_squared <= reach_squared) {
        return 1;
      }
    }
  }
  return 0;
}

// Finds the floor or surface under a move and reports where it was hit and which way it faces.
TraceHit *CollisionMap_TraceGround(CollisionMap *map, Vec3 *start, Vec3 *end, Mover *mover) {
  int sector_list[3];
  BestHit best_hit;
  Vec3 best_normal;
  Vec3 direction;
  Vec3 up;
  Vec3 mover_position;
  Vec3 corner_c;
  Vec3 corner_a;
  Vec3 corner_a_temp;
  Vec3 corner_b;
  Vec3 corner_c_temp;
  Vec3 normal;
  Vec3 hit_point;
  Vec3 intersection;
  int start_sector;
  TraceHit *result;
  int end_sector;
  int sector_total;
  unsigned int i;
  int ledge_y;
  int height_to_best;
  int best_to_ledge;
  int ledge_to_floor;
  int is_blocked;
  Vec3 *destination;
  int sector_id;
  Sector *sector;
  unsigned int slot;
  short triangle_index;
  int hit_y;
  int hit_z;
  int new_drop;
  int best_drop;
  Mover *self_ledge;
  Mover *self_height;
  Mover *self_other;

  Vec3_Subtract(&direction, end, start);
  Vec3_Normalize(&direction);
  end->y -= 0x20000;
  Vec3_Copy((Vec3 *)&best_hit, end);
  up.y = 0x10000;
  up.x = 0;
  up.z = 0;
  Vec3_Copy(&best_normal, &up);
  start_sector = CollisionMap_FindSector((Map *)map, (Point *)start, 0);
  if (start_sector == -1) {
    result = map->trace_hit;
    result->kind = 1;
    map->trace_hit->entity = NULL;
    destination = &map->trace_hit->point;
  } else {
    end_sector = CollisionMap_FindSector((Map *)map, (Point *)end, 0);
    if (end_sector == -1) {
      end_sector = start_sector;
    }
    if (start_sector != end_sector) {
      sector_list[1] = end_sector;
      sector_total = 2;
    } else {
      sector_total = 1;
    }
    best_hit.sector_total = sector_total;
    sector_list[2] = (int)&up;
    *sector_list = start_sector;
    for (i = 0; i < (unsigned int)best_hit.sector_total; i++) {
      slot = 0;
      for (;;) {
        sector_id = sector_list[i];
        sector = (Sector *)((int)map->sectors + sector_id * 40);
        if (*(unsigned int *)&*sector <= slot) {
          break;
        }
        triangle_index = *(short *)(*(int *)((int)map->sectors + sector_id * 40 + 4) + slot * 2);
        CollisionMap_GetTriangleCornerA(&normal, map, triangle_index);
        Vec3_Copy(&corner_a_temp, &normal);
        CollisionMap_GetTriangleCornerB(&normal, map, triangle_index);
        Vec3_Copy(&corner_b, &normal);
        CollisionMap_GetTriangleCornerC(&normal, map, triangle_index);
        Vec3_Copy(&corner_c_temp, &normal);
        CollisionMap_GetTriangleNormal(&hit_point, map, triangle_index);
        Vec3_Copy(&normal, &hit_point);
        if (Vec3_Dot(&direction, &normal) != NULL) {
          Vec3_Copy(&corner_a, &corner_a_temp);
          Vec3_Copy(&corner_c, &corner_b);
          Vec3_Copy(&mover_position, &corner_c_temp);
          Vec3_Copy((Vec3 *)sector_list[2], &normal);
          CollisionMap_IntersectSegmentTriangle(&intersection, map, (Triangle *)&corner_a, start, end, &direction);
          Vec3_Copy(&hit_point, &intersection);
          if (hit_point.x == 0) {
            hit_y = hit_point.y;
            if (hit_y == 0) {
              hit_z = hit_point.z;
              if (hit_z == 0) {
                goto next_triangle;
              }
            }
          }
          new_drop = (start->y - hit_point.y) >> 6;
          best_drop = (start->y - best_hit.unknown_4) >> 6;
          if ((new_drop * new_drop >> 10) * 64 <= (best_drop * best_drop >> 10) * 64) {
            Vec3_Copy((Vec3 *)&best_hit, &hit_point);
            Vec3_Copy(&best_normal, &normal);
          }
        }
      next_triangle:;
        Vec3_Destroy(&corner_a, 0);
        slot++;
      }
    }
    self_ledge = mover;
    VCALL(self_ledge, 28)(&up, self_ledge);
    ledge_y = up.y - 0x20000;
    self_height = mover;
    VCALL(self_height, 28)(&mover_position, self_height);
    self_other = mover;
    VCALL(self_other, 28)(&up, self_other);
    height_to_best = (start->y - best_hit.unknown_4) >> 6;
    if ((((start->y - (mover_position.y - 0x20000)) >> 6) * ((start->y - (up.y - 0x20000)) >> 6) >> 10) * 64 <
        (height_to_best * height_to_best >> 10) * 64) {
      best_to_ledge = (ledge_y - best_hit.unknown_4) >> 6;
      ledge_to_floor = (ledge_y - mover->unknown_9c) >> 6;
      if ((best_to_ledge * best_to_ledge >> 10) * 64 >= (ledge_to_floor * ledge_to_floor >> 10) * 64) {
        is_blocked = 0;
      } else {
        is_blocked = 1;
      }
    } else {
      is_blocked = 1;
    }
    if (is_blocked != 0) {
      map->trace_hit->kind = 1;
      map->trace_hit->entity = NULL;
      Vec3_Copy(&map->trace_hit->point, (Vec3 *)&best_hit);
      destination = &map->trace_hit->normal;
      start = &best_normal;
    } else {
      map->trace_hit->kind = 0;
      map->trace_hit->entity = NULL;
      destination = &map->trace_hit->point;
    }
  }
  Vec3_Copy(destination, start);
  return map->trace_hit;
}

// Checks a walk from one spot to another with several rays, at different heights and sides, to cover the body's width.
TraceHit *CollisionMap_TraceMovement(CollisionMap *map, Vec3 *from, Vec3 *to, Mover5 *mover, int mode) {
  Vec3 start;
  Vec3 end;
  Vec3 facing;
  Vec3 direction;
  Vec3 *forward;
  int right_x;
  int right_z;
  int direction_z;
  TraceHit *hit;
  TraceHit *second_hit;
  int alignment;
  int back_x;
  int back_z;
  int shifted_z;
  int side_x;
  int side_z;
  TraceHit *third_hit;
  int ahead_x;
  int ahead_z;
  int other_z;
  int wide_x;
  int wide_z;

  start.x = from->x;
  start.y = from->y;
  start.z = from->z;
  end.x = to->x;
  end.y = to->y;
  end.z = to->z;
  forward = mover->forward;
  facing.x = forward->x;
  facing.y = forward->y;
  facing.z = forward->z;
  right_x = mover->unknown_6c->unknown_0;
  right_z = mover->unknown_6c->unknown_8;
  Vec3_Subtract(&direction, &end, &start);
  Vec3_Normalize(&direction);
  direction_z = direction.z;
  end.x += (direction.x * 16 >> 10) * 64;
  end.z += (direction_z * 16 >> 10) * 64;
  hit = CollisionMap_TraceMovementRay(map, &start, &end, (Mover2 *)mover, mode);
  if (hit->kind != 0 && hit->kind != 3) {
    return hit;
  }
  start.y = mover->unknown_90 / 3 + start.y;
  end.y = mover->unknown_90 / 3 + end.y;
  second_hit = CollisionMap_TraceMovementRay(map, &start, &end, (Mover2 *)mover, mode);
  if (second_hit->kind != 0 && second_hit->kind != 3) {
    return second_hit;
  }
  alignment = (int)Vec3_Dot(&facing, &direction);
  if (alignment > 64 || alignment < -64) {
    side_x = right_x * 8 >> 10;
    start.x += side_x * 64;
    side_z = right_z * 8 >> 10;
    start.z += side_z * 64;
    end.x += side_x * 64;
    shifted_z = end.z + side_z * 64;
  } else {
    back_x = facing.x * 8 >> 10;
    start.x -= back_x * 64;
    back_z = facing.z * 8 >> 10;
    start.z -= back_z * 64;
    end.x -= back_x * 64;
    shifted_z = end.z - back_z * 64;
  }
  end.z = shifted_z;
  start.y = mover->unknown_90 / 3 + start.y;
  end.y = mover->unknown_90 / 3 + end.y;
  third_hit = CollisionMap_TraceMovementRay(map, &start, &end, (Mover2 *)mover, mode);
  if (third_hit->kind != 0 && third_hit->kind != 3) {
    return third_hit;
  }
  if (alignment > 64 || alignment < -64) {
    wide_x = right_x * 16 >> 10;
    start.x -= wide_x * 64;
    wide_z = right_z * 16 >> 10;
    start.z -= wide_z * 64;
    end.x -= wide_x * 64;
    other_z = end.z - wide_z * 64;
  } else {
    ahead_x = facing.x * 16 >> 10;
    start.x += ahead_x * 64;
    ahead_z = facing.z * 16 >> 10;
    start.z += ahead_z * 64;
    end.x += ahead_x * 64;
    other_z = end.z + ahead_z * 64;
  }
  end.z = other_z;
  start.y = mover->unknown_90 / 3 + start.y;
  end.y = mover->unknown_90 / 3 + end.y;
  return CollisionMap_TraceMovementRay(map, &start, &end, (Mover2 *)mover, mode);
}

TraceHit *CollisionMap_TraceMovementRay(CollisionMap *map, Vec3 *start, Vec3 *end, Mover2 *mover, int mode) {
  int cell_list[13];
  Ray2 ray;
  Destination from;
  Vec3 to;
  Vec3 box_min;
  char *min_z;
  int box_max[2];
  Vec3 corner_a;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_temp;
  Vec3 hit_point;
  Vec3 intersection;
  Vec3 wall_direction;
  Vec3 slide_direction;
  Vec3 slide_end;
  unsigned int cell;
  int start_sector;
  int end_sector;
  int length;
  int dir_y;
  int walked;
  unsigned int sector_total;
  unsigned int i;
  int sector_id;
  Sector *triangle_cell;
  unsigned int triangle_slot;
  short triangle_index;
  int hit_y;
  int hit_z;
  char *facing_dot;
  signed char is_back_face;
  int normal_y_size;
  int normal_y_again;
  int ray_z;
  char *height_ab;
  char *height_ac;
  char *height_bc;
  Vec3 *edge_start;
  Vec3 *edge_end;
  int old_x;
  int old_z;
  int slide_length;
  int *slide_count;
  SlideHit *slide_result;
  unsigned char slide_kind;
  App *app;
  int direction_x;
  int end_x;
  BrewHelpers *helpers;
  TraceHit *result;
  unsigned int j;
  unsigned int k;
  int target_sector;
  Sector *sector;
  unsigned int slot;
  SectorEntry *entry;
  Entity *entity;
  unsigned char entity_type;
  int is_solid;
  SectorEntry *position_entry;
  char *mover_radius;
  SectorEntry *radius_entry;
  int other_radius;
  int hit;
  SectorEntry *hit_entry;
  int door_sector;
  Sector *door_cell;
  unsigned int door_slot;
  SectorEntry *door_entry;
  Entity *door;
  SectorEntry *door_position_entry;
  int is_door_near;
  SectorEntry *bounds_min_entry;
  SectorEntry *bounds_max_entry;
  int ray_dir_y;
  int ray_dir_x;
  int march;
  int march_small;
  char *march_x;
  char *march_y;
  char *march_z;
  int max_z;
  char *origin_x;
  int fraction;
  int sector_at_step;
  Mover2 *mover_self;

  Vec3_Subtract((Vec3 *)&ray, end, start);
  ray.ray_dir_x >>= 3;
  ray.ray_dir_y >>= 3;
  ray.ray_z >>= 3;
  Vec3_Normalize((Vec3 *)&ray);
  from.unknown_c = 0;
  map->trace_hit->kind = 0;
  map->trace_hit->entity = NULL;
  Vec3_Copy(&map->trace_hit->point, start);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = CollisionMap_FindSector((Map *)map, (Point *)start, 0);
  if (start_sector == -1) {
  blocked:;
    map->trace_hit->kind = 1;
  } else {
    end_sector = CollisionMap_FindSector((Map *)map, (Point *)end, 0);
    if (end_sector == -1) {
      end_sector = start_sector;
    }
    if (start_sector == end_sector) {
      Vec3_Copy((Vec3 *)&from, start);
      Vec3_Copy(&to, end);
      *cell_list = start_sector;
      sector_total = 1;
      ray.length = (int)CollisionMap_GetDistance(map, (Vec3 *)&from, &to);
    test_sectors:;
      cell_list[11] = (int)&box_min;
      cell_list[9] = (int)&to;
      cell_list[10] = (int)&from;
      for (i = 0; i < sector_total; i++) {
        triangle_slot = 0;
        for (;;) {
          sector_id = cell_list[i];
          triangle_cell = (Sector *)((int)map->sectors + sector_id * 40);
          if (*(unsigned int *)&*triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)map->sectors + sector_id * 40 + 4) + triangle_slot * 2);
          CollisionMap_GetTriangleCornerA(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_a, &corner_temp);
          CollisionMap_GetTriangleCornerB(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_b, &corner_temp);
          CollisionMap_GetTriangleCornerC(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_c, &corner_temp);
          CollisionMap_GetTriangleNormal(&hit_point, map, triangle_index);
          Vec3_Copy(&corner_temp, &hit_point);
          Vec3_Copy((Vec3 *)box_max, &corner_a);
          Vec3_Copy((Vec3 *)cell_list[11], &corner_b);
          Vec3_Copy((Vec3 *)cell_list[9], &corner_c);
          Vec3_Copy((Vec3 *)cell_list[10], &corner_temp);
          CollisionMap_IntersectSegmentTriangle(&intersection, map, (Triangle *)box_max, start, end, (Vec3 *)&ray);
          Vec3_Copy(&hit_point, &intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                facing_dot = Vec3_Dot((Vec3 *)&ray, &corner_temp);
                is_back_face = mode >= 1;
                if (mode != 1) {
                  is_back_face = (int)facing_dot >= 0;
                }
                if (!is_back_face) {
                  normal_y_size = CollisionMap_GetAbsolute(map, corner_temp.y);
                  if (normal_y_size > CollisionMap_GetAbsolute(map, corner_temp.x)) {
                    normal_y_again = CollisionMap_GetAbsolute(map, corner_temp.y);
                    if (normal_y_again > CollisionMap_GetAbsolute(map, corner_temp.z)) {
                      if ((unsigned int)(((int)ArcCos((int)facing_dot) >> 16) - 95) <= 45) {
                        map->trace_hit->kind = 3;
                        ray_z = ray.ray_z;
                        hit_point.x -= (ray.ray_dir_x * 8 >> 10) * 64;
                        hit_point.z -= (ray_z * 8 >> 10) * 64;
                        hit_point.y += 0x20000;
                        Vec3_Copy(&map->trace_hit->normal, &corner_temp);
                        Vec3_Copy(&map->trace_hit->point, &hit_point);
                        result = map->trace_hit;
                        Vec3_Destroy((Vec3 *)box_max, 0);
                        return result;
                      }
                    stop_at_wall:;
                      helpers = GET_HELPER();
                      if (from.unknown_c == 0) {
                        helpers->GetAppInstance()->game->level->unknown_44 = 0;
                        map->trace_hit->kind = 1;
                        result = map->trace_hit;
                        Vec3_Destroy((Vec3 *)box_max, 0);
                        return result;
                      }
                      helpers->GetAppInstance()->game->level->unknown_44 = 0;
                      Vec3_Destroy((Vec3 *)box_max, 0);
                      GetApp()->game->level->unknown_44 = 0;
                      goto test_doors;
                    }
                  }
                }
                if (mover->unknown_4 == 0 && GetApp()->game->level->unknown_3c == 0 &&
                    GetApp()->game->level->unknown_40 == 0 && GetApp()->game->level->unknown_48 != 0) {
                  if (mode != 5) {
                    height_ab = (char *)AbsInt(corner_a.y - corner_b.y);
                    height_ac = (char *)AbsInt(corner_a.y - corner_c.y);
                    height_bc = (char *)AbsInt(corner_b.y - corner_c.y);
                    if ((int)height_ab <= (int)height_ac) {
                      if ((int)height_ab <= (int)height_bc) {
                        Vec3_Subtract(&slide_direction, &corner_a, &corner_b);
                        Vec3_Copy(&wall_direction, &slide_direction);
                        if (AbsInt(wall_direction.x) < 0x10000 && AbsInt(wall_direction.z) < 0x10000) {
                        use_second_edge:;
                          edge_start = &corner_b;
                          edge_end = &corner_c;
                          Vec3_Subtract(&slide_direction, edge_start, edge_end);
                          Vec3_Copy(&wall_direction, &slide_direction);
                        }
                      finish_slide_direction:;
                        wall_direction.y = 0;
                        Vec3_Normalize(&wall_direction);
                        Vec3_Copy(&intersection, (Vec3 *)&ray);
                        intersection.y = 0;
                        if ((int)Vec3_Dot(&wall_direction, &intersection) < -64) {
                          old_x = wall_direction.x;
                          wall_direction.x = -old_x;
                          old_z = wall_direction.z;
                          wall_direction.z = -old_z;
                        }
                        Vec3_Copy(&slide_direction, &wall_direction);
                        slide_direction.y = ray.ray_dir_y;
                        Vec3_Copy(&slide_end, start);
                        slide_length = ray.length >> 6;
                        slide_end.x += ((wall_direction.x >> 6) * slide_length >> 10) * 64;
                        slide_end.y += ((wall_direction.y >> 6) * slide_length >> 10) * 64;
                        slide_end.z += ((wall_direction.z >> 6) * slide_length >> 10) * 64;
                        slide_count = &GetApp()->game->level->unknown_44;
                        (*slide_count)++;
                        slide_result = CollisionMap_TraceSlideRay(map, start, &slide_end, (Mover3 *)mover, mode);
                        map->slide_hit = slide_result;
                        slide_kind = *(signed char *)&*slide_result;
                        switch (slide_kind) {
                        case 2:
                          if (slide_result->entity->is_dead != NULL) {
                          apply_slide:;
                            Vec3_Copy(end, &slide_end);
                            Vec3_Copy(&slide_end, start);
                            direction_x = wall_direction.x;
                            end_x = slide_end.x;
                            ray.length = 0x30000;
                            slide_end.x = end_x + (3072 * (direction_x >> 6) >> 10) * 64;
                            slide_end.y += (3072 * (wall_direction.y >> 6) >> 10) * 64;
                            slide_end.z += (3072 * (wall_direction.z >> 6) >> 10) * 64;
                            Camera_SetForward(mover->camera, wall_direction.x, wall_direction.y, wall_direction.z);
                            Camera_UpdateAxes(mover->camera, 1);
                            Vec3_Copy(mover->offset, &slide_end);
                            from.unknown_c = 1;
                            GetApp()->game->level->unknown_3c = 1;
                            app = GetApp();
                          clear_slide_count:;
                            app->game->level->unknown_44 = 0;
                            goto stop_at_wall;
                          }
                        default:
                          if (slide_kind != 3) {
                            app = GetApp();
                            goto clear_slide_count;
                          }
                        case 0:
                          goto apply_slide;
                        }
                      }
                      Vec3_Subtract(&slide_direction, &corner_b, &corner_c);
                      Vec3_Copy(&wall_direction, &slide_direction);
                      if (AbsInt(wall_direction.x) < 0x10000) {
                        if (AbsInt(wall_direction.z) < 0x10000) {
                          edge_end = &corner_b;
                        use_first_edge:;
                          edge_start = &corner_a;
                          Vec3_Subtract(&slide_direction, edge_start, edge_end);
                          Vec3_Copy(&wall_direction, &slide_direction);
                        }
                      }
                      goto finish_slide_direction;
                    }
                    if ((int)height_ac <= (int)height_bc) {
                      Vec3_Subtract(&slide_direction, &corner_a, &corner_c);
                      Vec3_Copy(&wall_direction, &slide_direction);
                      if (AbsInt(wall_direction.x) < 0x10000) {
                        if (AbsInt(wall_direction.z) < 0x10000) {
                          goto use_second_edge;
                        }
                      }
                      goto finish_slide_direction;
                    }
                    Vec3_Subtract(&slide_direction, &corner_b, &corner_c);
                    Vec3_Copy(&wall_direction, &slide_direction);
                    if (AbsInt(wall_direction.x) < 0x10000 && AbsInt(wall_direction.z) < 0x10000) {
                      edge_end = &corner_c;
                      goto use_first_edge;
                    }
                    goto finish_slide_direction;
                  }
                }
                goto stop_at_wall;
              }
            }
          }
          Vec3_Destroy((Vec3 *)box_max, 0);
          triangle_slot++;
        }
        if (from.unknown_c != 0) {
          GetApp()->game->level->unknown_44 = 0;
          break;
        }
      }
    test_doors:;
      for (j = 0; j < sector_total; j = (j + 1) & 255) {
        if (cell_list[j] != -1) {
          door_slot = 0;
          for (;;) {
            door_sector = cell_list[j];
            door_cell = (Sector *)((int)map->sectors + door_sector * 40);
            if (*(unsigned int *)&door_cell->entity_count <= door_slot) {
              break;
            }
            door_entry = (SectorEntry *)&door_cell->entities[door_slot];
            door = door_entry->entity;
            if (door != NULL && door->type == 26 && door->is_solid != 0 &&
                (door->unknown_174 == 0 || door->unknown_174 == 2)) {
              door_position_entry =
                  (SectorEntry *)(*(int *)((int)map->sectors + door_sector * 40 + 20) + door_slot * 4);
              VCALL(door_position_entry->entity, ENTITY_GET_POSITION)(&to, door_position_entry->entity);
              mover_self = mover;
              VCALL(mover_self, 28)(&from, mover_self);
              if ((int)CollisionMap_GetDistance(map, &to, (Vec3 *)&from) <= 0x960000) {
                is_door_near = 1;
              } else {
                is_door_near = 0;
              }
              if (is_door_near != 0) {
                bounds_min_entry =
                    (SectorEntry *)(*(int *)((int)map->sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                Vec3_Copy(&box_min, (Vec3 *)&bounds_min_entry->entity->offset.z);
                bounds_max_entry =
                    (SectorEntry *)(*(int *)((int)map->sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                Vec3_Copy((Vec3 *)box_max, (Vec3 *)&bounds_max_entry->entity->unknown_20c);
                box_min.x -= 0x20000;
                box_min.y -= 0x20000;
                box_min.z += 0x20000;
                *box_max += 0x20000;
                box_max[1] += 0x20000;
                min_z = (char *)((int)min_z - 0x20000);
                corner_a.z = ray.length;
                ray_dir_y = ray.ray_dir_y;
                cell_list[8] = ray.ray_z >> 6;
                ray_dir_x = ray.ray_dir_x;
                cell_list[7] = ray_dir_y >> 6;
                for (march = 0; march <= corner_a.z; march += 16384) {
                  march_small = march >> 6;
                  march_x = (char *)(start->x + ((ray_dir_x >> 6) * march_small >> 10) * 64);
                  march_y = (char *)(start->y + (cell_list[7] * march_small >> 10) * 64);
                  march_z = (char *)(start->z + (cell_list[8] * march_small >> 10) * 64);
                  if ((int)march_x >= box_min.x && (int)march_x <= *box_max && (int)march_y >= box_min.y &&
                      (int)march_y <= box_max[1]) {
                    max_z = box_min.z;
                    if ((int)march_z <= max_z && (int)march_z >= (int)min_z) {
                      goto blocked;
                    }
                  }
                }
              }
            }
            door_slot = (door_slot + 1) & 255;
          }
        }
      }
      from.min_z = (char *)(end->x + (end->x - start->x) * 2);
      from.unknown_8 = end->z + (end->z - start->z) * 2;
      from.unknown_4 = end->y;
      for (k = 0; k < sector_total; k++) {
        slot = 0;
        for (;;) {
          target_sector = cell_list[k];
          sector = (Sector *)((int)map->sectors + target_sector * 40);
          if (*(unsigned int *)&sector->entity_count <= slot) {
            break;
          }
          entry = (SectorEntry *)&sector->entities[slot];
          entity = entry->entity;
          if (entity != NULL) {
            entity_type = *(signed char *)&entity->type;
            if ((entry->entity->is_dead == NULL || (mode != 5 && mover->unknown_4 == 0)) && entity->is_solid != 0) {
              is_solid = entity->is_active_2;
              if (is_solid != 0 && (int)entity != (int)mover && (entity_type <= 19 || entity_type == 23) &&
                  entity_type != 4 && entity_type != 5 && (mover->unknown_4 == 0 || entity_type != 23)) {
                if (mode == 5) {
                  position_entry = (SectorEntry *)(*(int *)((int)map->sectors + target_sector * 40 + 20) + slot * 4);
                  VCALL(position_entry->entity, ENTITY_GET_POSITION)(&box_min, position_entry->entity);
                  Vec3_Copy(&to, &box_min);
                  mover_radius = mover->mover_radius;
                  radius_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[k] * 40 + 20) + slot * 4);
                  other_radius = radius_entry->entity->radius;
                  slide_end.x = 5;
                  hit = CollisionMap_SegmentHitsCylinder(map, start, (Vec3 *)&from, &to, (int)mover_radius,
                                                         other_radius, slide_end.x);
                } else {
                  hit = CollisionMap_EntitiesOverlap(map, (Mover4 *)mover, &from, entity);
                }
                if (hit != 0) {
                  map->trace_hit->kind = 2;
                  hit_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[k] * 40 + 20) + slot * 4);
                  map->trace_hit->entity = hit_entry->entity;
                  Vec3_Copy(&map->trace_hit->point, (Vec3 *)&from);
                  return map->trace_hit;
                }
              }
            }
          }
          slot++;
        }
      }
    } else {
      Vec3_Copy((Vec3 *)&from, start);
      Vec3_Copy(&to, end);
      ray.length = (int)CollisionMap_GetDistance(map, (Vec3 *)&from, &to);
      box_min.z = ray.ray_dir_x;
      length = ray.length;
      dir_y = ray.ray_dir_y;
      cell_list[12] = ray.ray_z >> 6;
      walked = 0;
      sector_total = 0;
      for (; walked <= length >> 16; walked++) {
        min_z = from.min_z;
        origin_x = min_z;
        box_min.x = from.unknown_4;
        box_min.y = from.unknown_8;
        fraction = walked * 0x10000 >> 6;
        min_z = (char *)((int)origin_x + ((box_min.z >> 6) * fraction >> 10) * 64);
        box_min.x += ((dir_y >> 6) * fraction >> 10) * 64;
        box_min.y += (cell_list[12] * fraction >> 10) * 64;
        sector_at_step = CollisionMap_FindSector((Map *)map, (Point *)&min_z, 0);
        if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_step && sector_at_step != -1) {
          cell_list[sector_total] = sector_at_step;
          sector_total++;
          if (sector_total >= 7) {
            goto blocked;
          }
        }
      }
      goto test_sectors;
    }
  }
  return map->trace_hit;
}

TraceHit *CollisionMap_TraceProps(CollisionMap *map, Vec3 *start, Vec3 *end, int mode, char *radius) {
  int sector_list[4];
  Vec3 prop_position;
  int start_sector;
  int end_sector;
  unsigned int sector_total;
  unsigned int i;
  int sector_id;
  unsigned int slot;
  SectorEntry *entry;
  SectorEntry *hit_entry;
  int prop_radius;
  SectorEntry *position_entry;
  SectorEntry *result_entry;

  map->trace_hit->kind = 0;
  start_sector = CollisionMap_FindSector((Map *)map, (Point *)start, 0);
  if (start_sector == -1) {
    return NULL;
  }
  end_sector = CollisionMap_FindSector((Map *)map, (Point *)end, 0);
  if (end_sector == -1) {
    end_sector = start_sector;
  }
  if (start_sector != end_sector) {
    sector_list[1] = end_sector;
    sector_total = 2;
  } else {
    sector_total = 1;
  }
  *sector_list = start_sector;
  for (i = 0; i < sector_total; i = (i + 1) & 255) {
    slot = 0;
    do {
      sector_id = sector_list[i];
      entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_id * 40 + 20) + slot * 4);
      if (entry->entity != NULL && entry->entity->type == 25) {
        hit_entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_id * 40 + 20) + slot * 4);
        prop_radius = hit_entry->entity->radius;
        VCALL(hit_entry->entity, ENTITY_GET_POSITION)(&prop_position, hit_entry->entity);
        if (CollisionMap_SegmentHitsCylinder(map, start, end, &prop_position, (int)radius, prop_radius, 0) != 0) {
          map->trace_hit->kind = 4;
          position_entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_list[i] * 40 + 20) + slot * 4);
          VCALL(position_entry->entity, ENTITY_GET_POSITION)(&prop_position, position_entry->entity);
          Vec3_Copy(&map->trace_hit->point, &prop_position);
          result_entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_list[i] * 40 + 20) + slot * 4);
          map->trace_hit->entity = result_entry->entity;
          return map->trace_hit;
        }
      }
      slot++;
    } while (slot < 10);
  }
  return map->trace_hit;
}

// Follows a shot from start to end and reports the first wall, enemy or object it hits.
TraceHit *CollisionMap_TraceShot(CollisionMap *map, Vec3 *start, Vec3 *end, Entity *shooter, int mode) {
  int cell_list[13];
  Vec3 hit_end;
  Point trace;
  Vec3 end_copy;
  Vec3 direction;
  Vec3 from;
  Vec3 to;
  int box_min_z;
  int box_max[2];
  Vec3 sample;
  Vec3 corner_a;
  Vec3 corner_a_temp;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_temp;
  Vec3 hit_point;
  Vec3 intersection;
  int hit;
  unsigned int cell;
  int start_sector;
  TraceHit *miss_hit;
  int step_x;
  int length_units;
  int step_count;
  int step_z_small;
  int step_y;
  int distance;
  int base_x;
  int fraction;
  int sector_at_sample;
  unsigned int sector_total;
  int single_step_y;
  int step_index;
  unsigned int i;
  int sector_id;
  Sector *sector;
  unsigned int slot;
  SectorEntry *entry;
  Entity *entity;
  unsigned char entity_type;
  int is_solid;
  int is_live;
  unsigned char prop_kind;
  signed char is_past_kind;
  int is_holding;
  SectorEntry *aim_entry;
  int aim_sector;
  SectorEntry *height_entry;
  int base_height;
  Entity **entity_list;
  SectorEntry *target_entry;
  Entity *target;
  int hit_radius;
  SectorEntry *hit_entry;
  SectorEntry *point_entry;
  int *point_y;
  unsigned int clear_index;
  int new_start_sector;
  int dir_x;
  int dir_y;
  int ray_length_units;
  int steps;
  int dir_z;
  int walked;
  int origin_x;
  int walk_fraction;
  int sector_at_step;
  int unit_step;
  int origin_x_unit;
  int unit_fraction;
  int sector_at_unit;
  unsigned int j;
  unsigned int k;
  int triangle_sector;
  Sector *triangle_cell;
  unsigned int triangle_slot;
  short triangle_index;
  int hit_y;
  int hit_z;
  char *hit_distance;
  int door_sector;
  Sector *door_cell;
  unsigned int door_slot;
  SectorEntry *door_entry;
  Entity *door;
  SpriteSheet *linked_entity;
  SectorEntry *bounds_min_entry;
  SectorEntry *bounds_max_entry;
  int ray_length;
  int march;
  int march_small;
  char *march_x;
  char *march_y;
  char *march_z;
  int max_z;
  SectorEntry *blocking_entry;
  int back_x;
  int back_z;
  int sample_x;
  int sample_fraction;
  int sector_at_point;

  hit = 0;
  Vec3_Copy(&hit_end, end);
  trace.shooter = shooter;
  Vec3_Copy((Vec3 *)&trace, start);
  Vec3_Copy(&end_copy, end);
  Vec3_Subtract(&direction, end, start);
  direction.x >>= 3;
  direction.y >>= 3;
  direction.z >>= 3;
  Vec3_Normalize(&direction);
  map->trace_hit->kind = 0;
  map->trace_hit->entity = NULL;
  Vec3_Copy(&map->trace_hit->point, start);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = CollisionMap_FindSector((Map *)map, &trace, 0);
  if (start_sector == -1) {
    miss_hit = map->trace_hit;
    miss_hit->kind = 1;
    map->trace_hit->entity = NULL;
    Vec3_Copy(&map->trace_hit->point, start);
  } else if (start_sector == CollisionMap_FindSector((Map *)map, (Point *)&end_copy, 0)) {
    *cell_list = start_sector;
    sector_total = 1;
    Vec3_Copy(&from, start);
    Vec3_Copy(&to, end);
    trace.ray_length = (int)CollisionMap_GetDistance(map, &from, &to);
  walk_sectors:;
    Vec3_Copy(&from, end);
    for (i = 0; i < sector_total; i = (i + 1) & 255) {
      if (cell_list[i] != -1) {
        slot = 0;
        for (;;) {
          sector_id = cell_list[i];
          sector = (Sector *)((int)map->sectors + sector_id * 40);
          if (*(unsigned int *)&sector->entity_count <= slot) {
            break;
          }
          entry = (SectorEntry *)&sector->entities[slot];
          entity = entry->entity;
          if (entity != NULL) {
            entity_type = *(signed char *)&entity->type;
            if (entry->entity != trace.shooter && (entity_type < 17 || entity_type == 23) && entity->is_dead == NULL &&
                mode != 1) {
              is_solid = entity->is_active_2;
              if (is_solid != 0) {
                is_live = entity->is_solid;
                if (is_live != 0) {
                test_entity:;
                  if (entity_type == 25) {
                    prop_kind = *(signed char *)&entity->unknown_17c;
                    is_past_kind = prop_kind >= 44;
                    if (prop_kind != 44) {
                      is_past_kind = prop_kind >= 20;
                      if (prop_kind != 20) {
                        is_past_kind = prop_kind >= 47;
                        if (prop_kind != 47) {
                          is_past_kind = prop_kind >= 46;
                          if (prop_kind != 46) {
                            is_past_kind = prop_kind >= 11;
                            if (prop_kind != 11) {
                              is_past_kind = prop_kind >= 22;
                              if (prop_kind != 22) {
                                is_past_kind = prop_kind >= 14;
                                if (prop_kind != 14) {
                                  is_past_kind = prop_kind >= 45;
                                  if (prop_kind != 45) {
                                    is_past_kind = prop_kind >= 9;
                                    if (prop_kind != 9) {
                                      is_past_kind = prop_kind >= 43;
                                      if (prop_kind != 43) {
                                        is_past_kind = prop_kind >= 40;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                    if (is_past_kind || entity->is_active == 0) {
                      slot = (slot + 1) & 255;
                      continue;
                    }
                  }
                  if (entity_type == 30) {
                    is_holding = entity->sprite_sheet->unknown_74;
                    if (is_holding == 0) {
                      slot = (slot + 1) & 255;
                      continue;
                    }
                  }
                  if (entity_type != 8) {
                    aim_entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_id * 40 + 20) + slot * 4);
                    VCALL(aim_entry->entity, ENTITY_GET_POSITION)(box_max, aim_entry->entity);
                    Vec3_Copy(&to, (Vec3 *)box_max);
                    aim_sector = cell_list[i];
                    height_entry = (SectorEntry *)(*(int *)((int)map->sectors + aim_sector * 40 + 20) + slot * 4);
                    if ((int)height_entry->entity->height > 0) {
                      base_height = to.y;
                      to.y = base_height + ((int)height_entry->entity->height >> 1);
                    }
                    entity_list = (Entity **)*(int *)((int)map->sectors + aim_sector * 40 + 20);
                    target_entry = (SectorEntry *)&entity_list[slot];
                    target = target_entry->entity;
                    if (!(mode == 2 || mode == 1)) {
                      hit_radius = 0x20000;
                    } else {
                      hit_radius = 0x50000;
                    }
                    hit = CollisionMap_SegmentHitsCylinder(map, start, &from, &to, hit_radius, target->radius, 2);
                    if (hit != 0) {
                      map->trace_hit->kind = 2;
                      hit_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[i] * 40 + 20) + slot * 4);
                      map->trace_hit->entity = hit_entry->entity;
                      point_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[i] * 40 + 20) + slot * 4);
                      VCALL(point_entry->entity, ENTITY_GET_POSITION)(box_max, point_entry->entity);
                      Vec3_Copy(&map->trace_hit->point, (Vec3 *)box_max);
                      Vec3_Copy(&hit_end, &map->trace_hit->point);
                      Vec3_Copy((Vec3 *)box_max, &direction);
                      point_y = &map->trace_hit->point.y;
                      *point_y += 0x30000;
                      map->trace_hit->normal.x = -*box_max;
                      map->trace_hit->normal.y = -box_max[1];
                      map->trace_hit->normal.z = -box_min_z;
                      goto after_entities;
                    }
                    slot = (slot + 1) & 255;
                    continue;
                  }
                  slot = (slot + 1) & 255;
                  continue;
                }
              }
            }
            if ((entity_type == 25 || entity_type == 32) && mode == 1 && entity->is_solid != 0 ||
                (entity_type == 30 && mode != 1)) {
              goto test_entity;
            }
          }
          if (hit == 0) {
            slot = (slot + 1) & 255;
            continue;
          }
          goto after_entities;
        }
      }
      if (hit != 0) {
        break;
      }
    }
  after_entities:;
    if (mode != 1) {
      if (map->trace_hit->kind == 2) {
        clear_index = 0;
        do {
          cell_list[clear_index] = -1;
          clear_index = (clear_index + 1) & 255;
        } while (clear_index < 7);
        Vec3_Copy(end, &map->trace_hit->point);
        Vec3_Subtract(&to, end, start);
        Vec3_Copy(&direction, &to);
        direction.x >>= 3;
        direction.y >>= 3;
        direction.z >>= 3;
        Vec3_Normalize(&direction);
        new_start_sector = CollisionMap_FindSector((Map *)map, (Point *)start, 0);
        if (new_start_sector != -1) {
          if (new_start_sector == CollisionMap_FindSector((Map *)map, (Point *)end, 0)) {
            sector_total = 1;
            *cell_list = new_start_sector;
            trace.ray_length = (int)CollisionMap_GetDistance(map, start, end);
          } else {
            trace.ray_length = (int)CollisionMap_GetDistance(map, start, end);
            dir_x = direction.x;
            dir_y = direction.y;
            to.z = direction.z;
            ray_length_units = (unsigned int)trace.ray_length >> 16;
            steps = ray_length_units / 20;
            dir_z = to.z;
            if (steps != 0) {
              cell_list[8] = dir_z >> 6;
              walked = 0;
              sector_total = 0;
              for (; walked <= ray_length_units; walked += steps) {
                box_min_z = trace.box_min_z;
                origin_x = box_min_z;
                to.x = trace.unknown_4;
                to.y = trace.point_z;
                walk_fraction = walked * 0x10000 >> 6;
                box_min_z = origin_x + ((dir_x >> 6) * walk_fraction >> 10) * 64;
                to.x += ((dir_y >> 6) * walk_fraction >> 10) * 64;
                to.y += (cell_list[8] * walk_fraction >> 10) * 64;
                sector_at_step = CollisionMap_FindSector((Map *)map, (Point *)&box_min_z, 0);
                if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_step && sector_at_step != -1) {
                  cell_list[sector_total] = sector_at_step;
                  sector_total++;
                  if (sector_total >= 7) {
                  too_many_sectors:;
                    map->trace_hit->kind = 0;
                    map->trace_hit->entity = NULL;
                    Vec3_Copy(&map->trace_hit->point, start);
                    return map->trace_hit;
                  }
                }
              }
            } else {
              unit_step = 0;
              sector_total = 0;
              for (; unit_step <= ray_length_units; unit_step++) {
                box_min_z = trace.box_min_z;
                origin_x_unit = box_min_z;
                to.x = trace.unknown_4;
                to.y = trace.point_z;
                unit_fraction = unit_step * 0x10000 >> 6;
                box_min_z = origin_x_unit + ((dir_x >> 6) * unit_fraction >> 10) * 64;
                to.x += ((dir_y >> 6) * unit_fraction >> 10) * 64;
                to.y += ((dir_z >> 6) * unit_fraction >> 10) * 64;
                sector_at_unit = CollisionMap_FindSector((Map *)map, (Point *)&box_min_z, 0);
                if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_unit && sector_at_unit != -1) {
                  cell_list[sector_total] = sector_at_unit;
                  sector_total++;
                  if (sector_total >= 7) {
                    goto too_many_sectors;
                  }
                }
              }
            }
          }
        } else {
          goto done;
        }
      }
      for (j = 0; j < sector_total; j = (j + 1) & 255) {
        if (cell_list[j] != -1) {
          door_slot = 0;
          for (;;) {
            door_sector = cell_list[j];
            door_cell = (Sector *)((int)map->sectors + door_sector * 40);
            if (*(unsigned int *)&door_cell->entity_count <= door_slot) {
              break;
            }
            door_entry = (SectorEntry *)&door_cell->entities[door_slot];
            door = door_entry->entity;
            if (door != NULL && door->type == 26 && door->is_solid != 0 &&
                (door->unknown_174 == 0 || door->unknown_174 == 2)) {
              if (map->trace_hit->entity != NULL && map->trace_hit->entity->type == 30) {
                linked_entity = map->trace_hit->entity->sprite_sheet;
                if ((int)door == (int)linked_entity) {
                  goto next_door_entry;
                }
              }
              bounds_min_entry = (SectorEntry *)(*(int *)((int)map->sectors + door_sector * 40 + 20) + door_slot * 4);
              Vec3_Copy(&to, (Vec3 *)&bounds_min_entry->entity->offset.z);
              bounds_max_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[j] * 40 + 20) + door_slot * 4);
              Vec3_Copy((Vec3 *)box_max, (Vec3 *)&bounds_max_entry->entity->unknown_20c);
              to.x -= 0x20000;
              ray_length = trace.ray_length;
              to.y -= 0x20000;
              to.z += 0x20000;
              *box_max += 0x20000;
              box_max[1] += 0x20000;
              box_min_z -= 0x20000;
              for (march = 0; march <= ray_length; march += 16384) {
                march_small = march >> 6;
                march_x = (char *)(start->x + ((direction.x >> 6) * march_small >> 10) * 64);
                march_y = (char *)(start->y + ((direction.y >> 6) * march_small >> 10) * 64);
                march_z = (char *)(start->z + ((direction.z >> 6) * march_small >> 10) * 64);
                if ((int)march_x >= to.x && (int)march_x <= *box_max && (int)march_y >= to.y &&
                    (int)march_y <= box_max[1]) {
                  max_z = to.z;
                  if ((int)march_z <= max_z && (int)march_z >= box_min_z) {
                    blocking_entry =
                        (SectorEntry *)(*(int *)((int)map->sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                    Vec3_Copy(&hit_end, blocking_entry->entity->position);
                    back_x = direction.x;
                    hit_end.y = start->y;
                    back_z = direction.z;
                    hit_end.x += (-back_x * 16 >> 10) * 64;
                    hit_end.z += (-back_z * 16 >> 10) * 64;
                    Vec3_Copy(&map->trace_hit->point, &hit_end);
                    map->trace_hit->kind = 1;
                    map->trace_hit->normal.x = -direction.x;
                    map->trace_hit->normal.y = -direction.y;
                    map->trace_hit->normal.z = -direction.z;
                  }
                }
              }
            }
          next_door_entry:;
            door_slot = (door_slot + 1) & 255;
          }
        }
      }
      cell_list[7] = (int)&to;
      for (k = 0; k < sector_total; k++) {
        triangle_slot = 0;
        for (;;) {
          triangle_sector = cell_list[k];
          triangle_cell = (Sector *)((int)map->sectors + triangle_sector * 40);
          if (*(unsigned int *)&*triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)map->sectors + triangle_sector * 40 + 4) + triangle_slot * 2);
          CollisionMap_GetTriangleCornerA(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_a_temp, &corner_temp);
          CollisionMap_GetTriangleCornerB(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_b, &corner_temp);
          CollisionMap_GetTriangleCornerC(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_c, &corner_temp);
          CollisionMap_GetTriangleNormal(&hit_point, map, triangle_index);
          Vec3_Copy(&corner_temp, &hit_point);
          Vec3_Copy(&corner_a, &corner_a_temp);
          Vec3_Copy(&sample, &corner_b);
          Vec3_Copy((Vec3 *)box_max, &corner_c);
          Vec3_Copy((Vec3 *)cell_list[7], &corner_temp);
          CollisionMap_IntersectSegmentTriangle(&intersection, map, (Triangle *)&corner_a, start, end, &direction);
          Vec3_Copy(&hit_point, &intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                hit_distance = CollisionMap_GetDistance(map, start, &hit_point);
                if ((int)hit_distance <= (int)CollisionMap_GetDistance(map, start, &hit_end)) {
                  Vec3_Copy(&hit_end, &hit_point);
                  Vec3_Copy(&map->trace_hit->point, &hit_end);
                  Vec3_Copy(&map->trace_hit->normal, &corner_temp);
                  map->trace_hit->kind = 1;
                }
              }
            }
          }
          Vec3_Destroy(&corner_a, 0);
          triangle_slot++;
        }
      }
    }
  } else {
    Vec3_Copy(&from, start);
    Vec3_Copy(&to, end);
    trace.ray_length = (int)CollisionMap_GetDistance(map, &from, &to);
    step_x = direction.x;
    box_max[1] = direction.y;
    box_min_z = direction.z;
    length_units = (unsigned int)trace.ray_length >> 16;
    step_count = length_units / 20;
    *box_max = step_count;
    step_z_small = box_min_z >> 6;
    if (step_count != 0) {
      cell_list[10] = step_z_small;
      step_y = box_max[1];
      cell_list[9] = step_y >> 6;
      distance = 0;
      sector_total = 0;
      for (; distance <= length_units; distance += *box_max) {
        sample.x = from.x;
        base_x = sample.x;
        sample.y = from.y;
        sample.z = from.z;
        fraction = distance * 0x10000 >> 6;
        sample.x = base_x + ((step_x >> 6) * fraction >> 10) * 64;
        sample.y += (cell_list[9] * fraction >> 10) * 64;
        sample.z += (cell_list[10] * fraction >> 10) * 64;
        sector_at_sample = CollisionMap_FindSector((Map *)map, (Point *)&sample, 0);
        if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_sample && sector_at_sample != -1) {
          cell_list[sector_total] = sector_at_sample;
          sector_total++;
          if (sector_total >= 7) {
            goto too_many_sectors;
          }
        }
      }
      goto walk_sectors;
    }
    single_step_y = box_max[1];
    cell_list[12] = step_z_small;
    cell_list[11] = single_step_y >> 6;
    step_index = 0;
    sector_total = 0;
    for (; step_index <= length_units; step_index++) {
      sample.x = from.x;
      sample_x = sample.x;
      sample.y = from.y;
      sample.z = from.z;
      sample_fraction = step_index * 0x10000 >> 6;
      sample.x = sample_x + ((step_x >> 6) * sample_fraction >> 10) * 64;
      sample.y += (cell_list[11] * sample_fraction >> 10) * 64;
      sample.z += (cell_list[12] * sample_fraction >> 10) * 64;
      sector_at_point = CollisionMap_FindSector((Map *)map, (Point *)&sample, 0);
      if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_point && sector_at_point != -1) {
        cell_list[sector_total] = sector_at_point;
        sector_total++;
        if (sector_total >= 7) {
          goto too_many_sectors;
        }
      }
    }
    goto walk_sectors;
  }
done:;
  return map->trace_hit;
}

SlideHit *CollisionMap_TraceSlideRay(CollisionMap *map, Vec3 *start, Vec3 *end, Mover3 *mover, int mode) {
  int cell_list[10];
  Ray3 ray;
  Vec3 from;
  Vec3 to;
  Vec3 box_min;
  int min_z;
  int box_max[2];
  Vec3 ray_extra;
  Vec3 corner_b;
  Vec3 corner_c;
  Vec3 corner_temp;
  Vec3 hit_point;
  Vec3 intersection;
  unsigned int cell;
  int start_sector;
  int end_sector;
  int length;
  int dir_y;
  int dir_z;
  int walked;
  unsigned int sector_total;
  unsigned int i;
  unsigned int j;
  unsigned int k;
  int sector_id;
  Sector *sector;
  unsigned int slot;
  SectorEntry *entry;
  Entity *entity;
  unsigned char entity_type;
  int is_solid;
  SectorEntry *position_entry;
  SectorEntry *radius_entry;
  int hit;
  SectorEntry *hit_entry;
  int door_sector;
  Sector *door_cell;
  unsigned int door_slot;
  SectorEntry *door_entry;
  Entity *door;
  SectorEntry *door_position_entry;
  int is_door_near;
  SectorEntry *bounds_min_entry;
  SectorEntry *bounds_max_entry;
  int ray_dir_z;
  int ray_dir_y;
  int ray_dir_x;
  int march;
  int march_small;
  char *march_x;
  char *march_y;
  char *march_z;
  int max_z;
  int triangle_sector;
  Sector *triangle_cell;
  unsigned int triangle_slot;
  short triangle_index;
  int hit_y;
  int hit_z;
  char *facing_dot;
  signed char is_back_face;
  int normal_y_size;
  int normal_y_again;
  int ray_z;
  SlideHit *result;
  int origin_x;
  int fraction;
  int sector_at_step;
  Mover3 *mover_self;

  Vec3_Subtract((Vec3 *)&ray, end, start);
  ray.ray_dir_x >>= 3;
  ray.ray_dir_y >>= 3;
  ray.ray_z >>= 3;
  Vec3_Normalize((Vec3 *)&ray);
  map->slide_hit->kind = 0;
  map->slide_hit->entity = NULL;
  Vec3_Copy(&map->slide_hit->point, start);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = CollisionMap_FindSector((Map *)map, (Point *)start, 0);
  if (start_sector == -1) {
  blocked:;
    map->slide_hit->kind = 1;
  } else {
    end_sector = CollisionMap_FindSector((Map *)map, (Point *)end, 0);
    if (end_sector == -1) {
      if (mode != 0) {
        end_sector = start_sector;
      } else {
        goto blocked;
      }
    }
    if (start_sector == end_sector) {
      Vec3_Copy(&from, start);
      Vec3_Copy(&to, end);
      *cell_list = start_sector;
      sector_total = 1;
      ray.length = (int)CollisionMap_GetDistance(map, &from, &to);
    test_sectors:;
      cell_list[8] = (int)&box_min;
      cell_list[9] = (int)&to;
      for (i = 0; i < sector_total; i++) {
        triangle_slot = 0;
        for (;;) {
          triangle_sector = cell_list[i];
          triangle_cell = (Sector *)((int)map->sectors + triangle_sector * 40);
          if (*(unsigned int *)&*triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)map->sectors + triangle_sector * 40 + 4) + triangle_slot * 2);
          CollisionMap_GetTriangleCornerA(&corner_temp, map, triangle_index);
          Vec3_Copy(&ray_extra, &corner_temp);
          CollisionMap_GetTriangleCornerB(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_b, &corner_temp);
          CollisionMap_GetTriangleCornerC(&corner_temp, map, triangle_index);
          Vec3_Copy(&corner_c, &corner_temp);
          CollisionMap_GetTriangleNormal(&hit_point, map, triangle_index);
          Vec3_Copy(&corner_temp, &hit_point);
          Vec3_Copy((Vec3 *)box_max, &ray_extra);
          Vec3_Copy((Vec3 *)cell_list[8], &corner_b);
          Vec3_Copy((Vec3 *)cell_list[9], &corner_c);
          Vec3_Copy(&from, &corner_temp);
          CollisionMap_IntersectSegmentTriangle(&intersection, map, (Triangle *)box_max, start, end, (Vec3 *)&ray);
          Vec3_Copy(&hit_point, &intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                facing_dot = Vec3_Dot((Vec3 *)&ray, &corner_temp);
                is_back_face = mode >= 1;
                if (mode != 1) {
                  is_back_face = (int)facing_dot >= 0;
                }
                if (!is_back_face) {
                  normal_y_size = CollisionMap_GetAbsolute(map, corner_temp.y);
                  if (normal_y_size > CollisionMap_GetAbsolute(map, corner_temp.x)) {
                    normal_y_again = CollisionMap_GetAbsolute(map, corner_temp.y);
                    if (normal_y_again > CollisionMap_GetAbsolute(map, corner_temp.z) &&
                        (unsigned int)(((int)ArcCos((int)facing_dot) >> 16) - 95) <= 45) {
                      map->slide_hit->kind = 3;
                      ray_z = ray.ray_z;
                      hit_point.x -= (ray.ray_dir_x * 8 >> 10) * 64;
                      hit_point.z -= (ray_z * 8 >> 10) * 64;
                      hit_point.y += 0x20000;
                      Vec3_Copy(&map->slide_hit->normal, &corner_temp);
                      Vec3_Copy(&map->slide_hit->point, &hit_point);
                      result = map->slide_hit;
                      Vec3_Destroy((Vec3 *)box_max, 0);
                      return result;
                    }
                  }
                }
                map->slide_hit->kind = 1;
                result = map->slide_hit;
                Vec3_Destroy((Vec3 *)box_max, 0);
                return result;
              }
            }
          }
          Vec3_Destroy((Vec3 *)box_max, 0);
          triangle_slot++;
        }
      }
      for (j = 0; j < sector_total; j = (j + 1) & 255) {
        if (cell_list[j] != -1) {
          door_slot = 0;
          for (;;) {
            door_sector = cell_list[j];
            door_cell = (Sector *)((int)map->sectors + door_sector * 40);
            if (*(unsigned int *)&door_cell->entity_count <= door_slot) {
              break;
            }
            door_entry = (SectorEntry *)&door_cell->entities[door_slot];
            door = door_entry->entity;
            if (door != NULL && door->type == 26 && door->is_solid != 0 &&
                (door->unknown_174 == 0 || door->unknown_174 == 2)) {
              door_position_entry =
                  (SectorEntry *)(*(int *)((int)map->sectors + door_sector * 40 + 20) + door_slot * 4);
              VCALL(door_position_entry->entity, ENTITY_GET_POSITION)(&to, door_position_entry->entity);
              mover_self = mover;
              VCALL(mover_self, 28)(&from, mover_self);
              if ((int)CollisionMap_GetDistance(map, &to, &from) <= 0x960000) {
                is_door_near = 1;
              } else {
                is_door_near = 0;
              }
              if (is_door_near != 0) {
                bounds_min_entry =
                    (SectorEntry *)(*(int *)((int)map->sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                Vec3_Copy(&box_min, (Vec3 *)&bounds_min_entry->entity->offset.z);
                bounds_max_entry =
                    (SectorEntry *)(*(int *)((int)map->sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                Vec3_Copy((Vec3 *)box_max, (Vec3 *)&bounds_max_entry->entity->unknown_20c);
                ray_dir_z = ray.ray_z;
                box_min.x -= 0x20000;
                box_min.y -= 0x20000;
                box_min.z += 0x20000;
                ray_dir_y = ray.ray_dir_y;
                *box_max += 0x20000;
                box_max[1] += 0x20000;
                ray_dir_x = ray.ray_dir_x;
                min_z -= 0x20000;
                ray_extra.z = ray.length;
                cell_list[7] = ray_dir_z >> 6;
                for (march = 0; march <= ray_extra.z; march += 16384) {
                  march_small = march >> 6;
                  march_x = (char *)(start->x + ((ray_dir_x >> 6) * march_small >> 10) * 64);
                  march_y = (char *)(start->y + ((ray_dir_y >> 6) * march_small >> 10) * 64);
                  march_z = (char *)(start->z + (cell_list[7] * march_small >> 10) * 64);
                  if ((int)march_x >= box_min.x && (int)march_x <= *box_max && (int)march_y >= box_min.y &&
                      (int)march_y <= box_max[1]) {
                    max_z = box_min.z;
                    if ((int)march_z <= max_z && (int)march_z >= min_z) {
                      goto blocked;
                    }
                  }
                }
              }
            }
            door_slot = (door_slot + 1) & 255;
          }
        }
      }
      from.x = end->x + (end->x - start->x) * 2;
      from.z = end->z + (end->z - start->z) * 2;
      from.y = end->y;
      for (k = 0; k < sector_total; k++) {
        slot = 0;
        for (;;) {
          sector_id = cell_list[k];
          sector = (Sector *)((int)map->sectors + sector_id * 40);
          if (*(unsigned int *)&sector->entity_count <= slot) {
            break;
          }
          entry = (SectorEntry *)&sector->entities[slot];
          entity = entry->entity;
          if (entity != NULL) {
            entity_type = *(signed char *)&entity->type;
            if ((entry->entity->is_dead == NULL || (mode != 5 && mover->unknown_4 == 0)) && entity->is_solid != 0) {
              is_solid = entity->is_active_2;
              if (is_solid != 0 && (int)entity != (int)mover && entity_type <= 19 && entity_type != 4 &&
                  entity_type != 5) {
                if (mode == 5) {
                  position_entry = (SectorEntry *)(*(int *)((int)map->sectors + sector_id * 40 + 20) + slot * 4);
                  VCALL(position_entry->entity, ENTITY_GET_POSITION)(&box_min, position_entry->entity);
                  Vec3_Copy(&to, &box_min);
                  radius_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[k] * 40 + 20) + slot * 4);
                  hit = CollisionMap_SegmentHitsCylinder(map, start, &from, &to, (int)mover->unknown_a0,
                                                         radius_entry->entity->radius, 5);
                } else {
                  hit = CollisionMap_EntitiesOverlap(map, (Mover4 *)mover, (Destination *)&from, entity);
                }
                if (hit != 0) {
                  map->slide_hit->kind = 2;
                  hit_entry = (SectorEntry *)(*(int *)((int)map->sectors + cell_list[k] * 40 + 20) + slot * 4);
                  map->slide_hit->entity = hit_entry->entity;
                  Vec3_Copy(&map->slide_hit->point, &from);
                  return map->slide_hit;
                }
              }
            }
          }
          slot++;
        }
      }
    } else {
      Vec3_Copy(&from, start);
      Vec3_Copy(&to, end);
      ray.length = (int)CollisionMap_GetDistance(map, &from, &to);
      box_min.z = ray.ray_dir_x;
      length = ray.length;
      dir_y = ray.ray_dir_y;
      dir_z = ray.ray_z;
      walked = 0;
      sector_total = 0;
      for (; walked <= length >> 16; walked++) {
        min_z = from.x;
        origin_x = min_z;
        box_min.x = from.y;
        box_min.y = from.z;
        fraction = walked * 0x10000 >> 6;
        min_z = origin_x + ((box_min.z >> 6) * fraction >> 10) * 64;
        box_min.x += ((dir_y >> 6) * fraction >> 10) * 64;
        box_min.y += ((dir_z >> 6) * fraction >> 10) * 64;
        sector_at_step = CollisionMap_FindSector((Map *)map, (Point *)&min_z, 0);
        if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_step && sector_at_step != -1) {
          cell_list[sector_total] = sector_at_step;
          sector_total++;
          if (sector_total >= 7) {
            goto blocked;
          }
        }
      }
      goto test_sectors;
    }
  }
  return map->slide_hit;
}

Collision *CollisionWorld_Create(Collision *collision) {
  Quad *quad;
  int index;
  Slot2 *slot;
  Quad *coloured_quad;
  int red;
  int green;
  Quad *last_quad;

  if (collision == NULL) {
    collision = (Collision *)operator_new(56);
    if (collision == NULL) {
      collision = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    index = 0;
    do {
      quad = Quad_Create(NULL, GetApp()->game->engine);
      slot = (Slot2 *)((int)collision + index * 4);
      slot->quad = quad;
      Quad_SetTranslation(quad, 0, 0, 0);
      Quad_SetScale(slot->quad, 0x10000, 0x10000, 0x10000);
      slot->quad->is_blended = 0;
      coloured_quad = slot->quad;
      if ((index & 1) != 0) {
        red = 0;
        green = 0x10000;
      } else {
        red = 0x10000;
        green = 0;
      }
      Quad_SetColour(coloured_quad, red, green, 0, 0);
      index++;
    } while (index < 12);
    collision->quad = NULL;
    last_quad = Quad_Create(NULL, GetApp()->game->engine);
    collision->quad = last_quad;
    Quad_SetTranslation(last_quad, 0, 0, 0);
    Quad_SetScale(collision->quad, 0x10000, 0x10000, 0x10000);
    collision->quad->is_blended = 0;
    Quad_SetColour(collision->quad, 0, 0, 0x10000, 0);
  }
  return collision;
}

int CollisionWorld_CanSeeEntity(CollisionWorld *world, Vec3 *from, Target3 *entity) {
  return CollisionMap_HasLineOfSight((CollisionMap *)world->tree, from, entity);
}

void CollisionWorld_DrawDebugLine(CollisionWorld *world, EdgePoint *first, EdgePoint *second, int flags) {}

void CollisionWorld_DrawDebugShape(CollisionWorld *world, Vec3 *from, Vec3 *to) {}

int CollisionWorld_DrawMarkers(Markers *markers) {
  Vec3 minimum;
  Vec3 maximum;
  int i;
  Marker *marker;
  int x;
  int y;
  int z;
  CollisionWorld *world;

  for (i = 0; *markers->unknown_0 > i; i++) {
    marker = (Marker *)((int)markers->unknown_0 + i * 16);
    x = marker->x;
    y = marker->y;
    z = marker->z;
    world = GetApp()->game->level->collision;
    minimum.x = x - 0x10000;
    minimum.y = y - 0x10000;
    minimum.z = z - 0x10000;
    maximum.x = x + 0x10000;
    maximum.y = y + 0x10000;
    maximum.z = z + 0x10000;
    CollisionWorld_DrawDebugShape(world, &minimum, &maximum);
  }
  return 0;
}

LevelView *CollisionWorld_GetDistance(CollisionWorld *world, Vec3 *from, Vec3 *to) {
  return (LevelView *)CollisionMap_GetDistance((CollisionMap *)world->tree, from, to);
}

void CollisionWorld_LoadBinary(Mesh *mesh, int *reader, int stream) {
  int work[4];
  Vec3 normal;
  unsigned int vertex_count;
  unsigned int triangle_count;
  unsigned int vertex_index;
  unsigned int i;
  int j;
  int node_type;
  unsigned int leaf_count;
  unsigned int k;
  int first_vertex;
  int second_vertex;
  int normal_x;
  int normal_z;
  AnyData *x;
  int z;
  int *reader_copy;
  int *reader_copy2;
  int *reader_copy3;
  int *reader_copy4;
  int *reader_copy5;
  int *reader_copy6;
  int *reader_copy7;
  int *reader_copy8;
  int *reader_copy9;
  int *reader_copy10;
  int *reader_copy11;
  int *reader_copy12;
  int *reader_copy13;
  int *reader_copy14;
  int *reader_copy15;
  int *reader_copy16;
  int *reader_copy17;
  int *reader_copy18;
  int *reader_copy19;
  int *reader_copy20;
  int *reader_copy21;
  int *reader_copy22;

  reader_copy = reader;
  work[3] = VCALL(reader_copy, 36)(reader_copy, stream);
  reader_copy2 = reader;
  vertex_count = VCALL(reader_copy2, 36)(reader_copy2, stream);
  reader_copy3 = reader;
  triangle_count = VCALL(reader_copy3, 36)(reader_copy3, stream);
  vertex_index = 0;
  mesh->octree = Octree_Create(NULL, (AnyData *)work[3], (AnyData *)vertex_count, (AnyData *)triangle_count);
  for (; vertex_index < vertex_count; vertex_index++) {
    reader_copy20 = reader;
    x = (AnyData *)VCALL(reader_copy20, 36)(reader_copy20, stream);
    reader_copy21 = reader;
    z = VCALL(reader_copy21, 36)(reader_copy21, stream);
    reader_copy22 = reader;
    Octree_SetVertex(mesh->octree, vertex_index, x, (AnyData *)VCALL(reader_copy22, 36)(reader_copy22, stream), -z);
  }
  for (i = 0; i < triangle_count; i++) {
    reader_copy14 = reader;
    first_vertex = VCALL(reader_copy14, 36)(reader_copy14, stream);
    reader_copy15 = reader;
    second_vertex = VCALL(reader_copy15, 36)(reader_copy15, stream);
    reader_copy16 = reader;
    Octree_SetTriangle(mesh->octree, i, first_vertex - 1, second_vertex - 1,
                       VCALL(reader_copy16, 36)(reader_copy16, stream) - 1);
    reader_copy17 = reader;
    normal_x = VCALL(reader_copy17, 36)(reader_copy17, stream);
    reader_copy18 = reader;
    normal_z = VCALL(reader_copy18, 36)(reader_copy18, stream);
    reader_copy19 = reader;
    normal.y = VCALL(reader_copy19, 36)(reader_copy19, stream);
    normal.z = -normal_z;
    normal.x = normal_x;
    Vec3_Copy((Vec3 *)work, &normal);
    Octree_SetTriangleNormal(mesh->octree, i, (Vec3 *)work);
  }
  for (j = 0; (unsigned int)j < (unsigned int)work[3]; j = (unsigned int)j + 1) {
    reader_copy4 = reader;
    *work = VCALL(reader_copy4, 36)(reader_copy4, stream);
    reader_copy5 = reader;
    work[2] = -VCALL(reader_copy5, 36)(reader_copy5, stream);
    reader_copy6 = reader;
    work[1] = VCALL(reader_copy6, 36)(reader_copy6, stream);
    reader_copy7 = reader;
    normal.x = VCALL(reader_copy7, 36)(reader_copy7, stream);
    reader_copy8 = reader;
    normal.z = -VCALL(reader_copy8, 36)(reader_copy8, stream);
    reader_copy9 = reader;
    normal.y = VCALL(reader_copy9, 36)(reader_copy9, stream);
    reader_copy10 = reader;
    node_type = VCALL(reader_copy10, 36)(reader_copy10, stream);
    if (node_type == 1) {
      Octree_SetBranchNode(mesh->octree, (unsigned int)j, (Corner *)work, &normal);
      reader_copy11 = reader;
      Octree_SetNodeChildren(mesh->octree, (unsigned int)j,
                             (AnyData *)(VCALL(reader_copy11, 36)(reader_copy11, stream) - 1));
    } else if (node_type == 0) {
      reader_copy12 = reader;
      leaf_count = VCALL(reader_copy12, 36)(reader_copy12, stream);
      Octree_SetLeafNode(mesh->octree, (unsigned int)j, leaf_count, (Corner *)work, &normal);
      for (k = 0; k < leaf_count; k++) {
        reader_copy13 = reader;
        Octree_SetLeafTriangle(mesh->octree, (unsigned int)j, k, VCALL(reader_copy13, 36)(reader_copy13, stream) - 1);
      }
    }
  }
}

// Reads the level's walls and floors, sorted into boxes for quick hit testing.
void CollisionWorld_LoadText(Collision *collision, TextFile *file) {
  Vec3 corner;
  Vec3 work;
  int node_count;
  int vertex_count;
  int triangle_count;
  int vertex_index;
  int i;
  int j;
  int node_type;
  int leaf_count;
  int k;
  AnyData *first_vertex;
  AnyData *second_vertex;
  int normal_x;
  AnyData *normal_z;
  AnyData *x;
  AnyData *y;

  node_count = (int)TextFile_ReadInt(file);
  vertex_count = (int)TextFile_ReadInt(file);
  triangle_count = (int)TextFile_ReadInt(file);
  vertex_index = 0;
  collision->octree = Octree_Create(NULL, (AnyData *)(unsigned int)node_count, (AnyData *)(unsigned int)vertex_count,
                                    (AnyData *)(unsigned int)triangle_count);
  for (; (unsigned int)vertex_index < (unsigned int)vertex_count; vertex_index = (unsigned int)vertex_index + 1) {
    x = TextFile_ReadInt(file);
    y = TextFile_ReadInt(file);
    Octree_SetVertex(collision->octree, (unsigned int)vertex_index, x, TextFile_ReadInt(file), -(int)y);
  }
  for (i = 0; (unsigned int)i < (unsigned int)triangle_count; i = (unsigned int)i + 1) {
    first_vertex = TextFile_ReadInt(file);
    second_vertex = TextFile_ReadInt(file);
    Octree_SetTriangle(collision->octree, (unsigned int)i, (int)first_vertex - 1, (int)second_vertex - 1,
                       (int)TextFile_ReadInt(file) - 1);
    normal_x = (int)TextFile_ReadInt(file);
    normal_z = TextFile_ReadInt(file);
    work.y = (int)TextFile_ReadInt(file);
    work.z = -(int)normal_z;
    work.x = normal_x;
    Vec3_Copy(&corner, &work);
    Octree_SetTriangleNormal(collision->octree, (unsigned int)i, &corner);
  }
  for (j = 0; (unsigned int)j < (unsigned int)node_count; j = (unsigned int)j + 1) {
    corner.x = (int)TextFile_ReadInt(file);
    corner.z = -(int)TextFile_ReadInt(file);
    corner.y = (int)TextFile_ReadInt(file);
    work.x = (int)TextFile_ReadInt(file);
    work.z = -(int)TextFile_ReadInt(file);
    work.y = (int)TextFile_ReadInt(file);
    node_type = (int)TextFile_ReadInt(file);
    if (node_type == 1) {
      Octree_SetBranchNode(collision->octree, (unsigned int)j, (Corner *)&corner, &work);
      Octree_SetNodeChildren(collision->octree, (unsigned int)j, (AnyData *)((int)TextFile_ReadInt(file) - 1));
    } else if (node_type == 0) {
      leaf_count = (int)TextFile_ReadInt(file);
      Octree_SetLeafNode(collision->octree, (unsigned int)j, (unsigned int)leaf_count, (Corner *)&corner, &work);
      for (k = 0; (unsigned int)k < (unsigned int)leaf_count; k = (unsigned int)k + 1) {
        Octree_SetLeafTriangle(collision->octree, (unsigned int)j, (unsigned int)k, (int)TextFile_ReadInt(file) - 1);
      }
    }
  }
}

// Takes an entity out of the list of the map area it was in.
int CollisionWorld_RemoveFromSector(CollisionWorld *world, EntityView7 *entity) {
  CollisionMap *tree;
  Sector *sector;
  unsigned int count;
  unsigned int index;
  Entity **entities;

  tree = (CollisionMap *)world->tree;
  if (*(short *)&entity->sector != -1) {
    sector = (Sector *)((int)tree->sectors + *(short *)&entity->sector * 40);
    count = sector->entity_count;
    index = 0;
    while (count > index) {
      if ((int)sector->entities[index] != (int)entity) {
        index++;
        continue;
      }
    remove_found:;
      if (index != -1) {
        for (;;) {
          index++;
          if (*(unsigned int *)&sector->entity_count <= index) {
            break;
          }
          entities = sector->entities;
          *(int *)((int)&entities[index] - 4) = (int)entities[index];
        }
        sector->entity_count--;
      }
      entity->sector = 65535;
      return -1;
    }
    index = -1;
    goto remove_found;
  }
  entity->sector = 65535;
  return -1;
}

int CollisionWorld_TouchesCylinder(int unused, Vec3 *start, Vec3 *end, Vec3 *center, int radius, int other_radius,
                                   int unused_too, int height) {
  int start_x;
  int start_y;
  int start_z;
  int end_z;
  int end_y;
  int center_x;
  int end_x;
  int cylinder_radius;
  int center_z;
  int center_y;
  int bottom;
  int start_height;
  int end_height;
  int center_x_units;
  int other_radius_units;
  int start_x_units;
  int start_z_units;
  int end_z_units;
  int center_z_units;
  int top;
  int delta_x;
  int delta_z;
  int ratio;
  int distance_x;
  int distance_z;

  start_x = start->x;
  start_y = start->y;
  start_z = start->z;
  end_z = end->z;
  end_y = end->y;
  center_x = center->x;
  end_x = end->x >> 16;
  cylinder_radius = radius >> 16;
  center_z = center->z;
  center_y = center->y >> 16;
  bottom = center_y - 3;
  if (height < 0x10000) {
    height = 0x20000;
  }
  start_height = start_y >> 16;
  end_height = end_y >> 16;
  center_x_units = center_x >> 16;
  other_radius_units = other_radius >> 16;
  start_x_units = start_x >> 16;
  start_z_units = start_z >> 16;
  end_z_units = end_z >> 16;
  center_z_units = center_z >> 16;
  if (!(start_height < bottom && end_height < bottom)) {
    top = center_y + (height >> 16);
    if ((top >= start_height || top >= end_height) && (start_x_units != end_x || start_z_units != end_z_units)) {
      delta_x = end_x - start_x_units;
      delta_z = end_z_units - start_z_units;
      ratio = ((center_z_units - start_z_units) * delta_z + (center_x_units - start_x_units) * delta_x) * 64 /
              (delta_z * delta_z + delta_x * delta_x);
      if (ratio >= 0 && ratio <= 64) {
        distance_x = center_x_units - (start_x_units + (delta_x * ratio >> 6));
        distance_z = center_z_units - (start_z_units + (delta_z * ratio >> 6));
        if (distance_z * distance_z + distance_x * distance_x <=
            other_radius_units * other_radius_units + cylinder_radius * cylinder_radius) {
          return 1;
        }
      }
    }
  }
  return 0;
}

char *CollisionWorld_TraceGround(CollisionWorld *world, Vec3 *from, Vec3 *to, EntityView2 *mover) {
  return (char *)CollisionMap_TraceGround((CollisionMap *)world->tree, from, to, (Mover *)mover);
}

TraceHit *CollisionWorld_TraceMovement(CollisionWorld *world, Vec3 *from, Vec3 *to, Entity *mover, char *flags) {
  return CollisionMap_TraceMovementRay((CollisionMap *)world->tree, from, to, (Mover2 *)mover, (int)flags);
}

TraceHit *CollisionWorld_TraceShot(CollisionWorld *world, Vec3 *from, Vec3 *to, Shooter *shooter, char *flags) {
  return CollisionMap_TraceShot((CollisionMap *)world->tree, from, to, (Entity *)shooter, (int)flags);
}

TraceHit *CollisionWorld_TraceSight(CollisionWorld *world, Vec3 *from, Vec3 *to, Entity *viewer, int flags) {
  return CollisionMap_TraceMovement((CollisionMap *)world->tree, from, to, (Mover5 *)viewer, flags);
}

// Keeps track of which map area each entity is in as it moves.
void CollisionWorld_UpdateEntitySector(CollisionWorld *world, Entity *entity) {
  Vec3 middle;
  Vec3 first_end;
  Vec3 second_end;
  Vec3 position;
  int first_sector;
  CollisionMap *tree;
  int second_sector;
  CollisionMap *other_tree;
  int new_sector;
  Sector *old_sector;
  unsigned int count;
  unsigned int index;
  Entity **entities;
  Entity *object;

  object = entity;
  VCALL(object, ENTITY_GET_POSITION)(&position, object);
  Vec3_Copy(&middle, &position);
  if ((int)entity->height < 0) {
    entity->height = NULL;
  }
  middle.y += (int)entity->height >> 1;
  if (entity->type == 26) {
    Vec3_Copy(&first_end, (Vec3 *)&entity->offset.z);
    first_sector = CollisionMap_FindSector((Map *)world->tree, (Point *)&first_end, 0);
    if (first_sector != -1) {
      entity->sector = first_sector;
      tree = (CollisionMap *)world->tree;
      CollisionMap_AddEntityToSector(tree, first_sector, entity);
    }
    Vec3_Copy(&second_end, (Vec3 *)&entity->unknown_20c);
    second_sector = CollisionMap_FindSector((Map *)world->tree, (Point *)&second_end, 0);
    if (entity->sector != second_sector && second_sector != -1) {
      entity->sector = second_sector;
      other_tree = (CollisionMap *)world->tree;
      CollisionMap_AddEntityToSector(other_tree, second_sector, entity);
    }
    new_sector = CollisionMap_FindSector((Map *)world->tree, (Point *)&middle, 0);
    if (entity->sector == new_sector || new_sector == -1) {
      return;
    }
  } else {
    new_sector = CollisionMap_FindSector((Map *)world->tree, (Point *)&middle, 0);
    if (entity->sector == new_sector || new_sector == -1) {
      return;
    }
    if (entity->sector != -1) {
      old_sector = (Sector *)((int)world->tree->entries_3 + entity->sector * 40);
      count = old_sector->entity_count;
      index = 0;
      while (count > index) {
        if (old_sector->entities[index] != entity) {
          index++;
          continue;
        }
      remove_found:;
        if (index != -1) {
          for (;;) {
            index++;
            if (*(unsigned int *)&old_sector->entity_count <= index) {
              break;
            }
            entities = old_sector->entities;
            *(int *)((int)&entities[index] - 4) = (int)entities[index];
          }
          old_sector->entity_count--;
          entity->sector = new_sector;
          CollisionMap_AddEntityToSector((CollisionMap *)world->tree, new_sector, entity);
          return;
        }
        entity->sector = new_sector;
        CollisionMap_AddEntityToSector((CollisionMap *)world->tree, new_sector, entity);
        return;
      }
      index = -1;
      goto remove_found;
    }
  }
  entity->sector = new_sector;
  CollisionMap_AddEntityToSector((CollisionMap *)world->tree, new_sector, entity);
}

Octree *Octree_Create(Octree *octree, AnyData *node_count, AnyData *vertex_count, AnyData *triangle_count) {
  FirstHit *first_hit;
  FirstHit *second_hit;

  if (octree == NULL) {
    octree = (Octree *)operator_new(32);
    if (octree == NULL) {
      octree = NULL;
      return octree;
    }
  }
  octree->node_count = node_count;
  octree->nodes = (TrackEntries *)Array_New((int)node_count, 40, 1, (int)ColourArray_Create, 0);
  octree->vertex_count = vertex_count;
  octree->vertices = (TrackEntries *)Array_New((int)vertex_count, 12, 1, (int)Vec3_Create, 0);
  octree->triangle_count = triangle_count;
  octree->triangles = (TrackEntries *)Array_New((int)triangle_count, 24, 1, (int)OctreeTriangle_Create, 0);
  first_hit = RayHit_Create(NULL);
  octree->first_hit = first_hit;
  first_hit->unknown_0 = 0;
  octree->first_hit->unknown_4 = 0;
  second_hit = RayHit_Create(NULL);
  octree->second_hit = second_hit;
  second_hit->unknown_0 = 0;
  octree->second_hit->unknown_4 = 0;
  return octree;
}

void Octree_SetBranchNode(Octree *octree, int node_index, Corner *corner, Vec3 *opposite_corner) {
  ResourceEntry *node;

  node = (ResourceEntry *)((int)octree->nodes + node_index * 40);
  node->triangle_count = 0;
  node->offset = (AnyData *)operator_new_array(16);
  node->name_length = (int)Segment_Create(NULL, (Vec3 *)corner, opposite_corner);
}

void Octree_SetLeafNode(Octree *octree, int node_index, int triangle_count, Corner *corner, Vec3 *opposite_corner) {
  ResourceEntry *node;

  node = (ResourceEntry *)((int)octree->nodes + node_index * 40);
  node->offset = NULL;
  node->triangle_count = triangle_count;
  node->size = (AnyData *)operator_new_array(triangle_count * 2);
  node->name_length = (int)Segment_Create(NULL, (Vec3 *)corner, opposite_corner);
}

void Octree_SetLeafTriangle(Octree *octree, int node_index, int slot, int triangle_index) {
  *(short *)(*(int *)((int)octree->nodes + node_index * 40 + 4) + slot * 2) = triangle_index;
}

void Octree_SetNodeChildren(Octree *octree, int node_index, AnyData *first_child) {
  TrackEntries *nodes;
  int child;

  nodes = octree->nodes;
  child = 0;
  do {
    *(short *)(*(int *)((int)nodes + node_index * 40 + 12) + child * 2) = (int)first_child + child;
    child = (child + 1) & 255;
  } while (child < 8);
}

void Octree_SetTriangle(Octree *octree, int triangle_index, int first_vertex, int second_vertex, int third_vertex) {
  OctreeTriangle *triangle;

  triangle = (OctreeTriangle *)((int)octree->triangles + triangle_index * 24);
  triangle->first_vertex = first_vertex;
  triangle->second_vertex = second_vertex;
  triangle->third_vertex = third_vertex;
}

char *Octree_SetTriangleNormal(Octree *octree, int triangle_index, Vec3 *normal) {
  OctreeTriangle *triangle;

  triangle = (OctreeTriangle *)((int)octree->triangles + triangle_index * 24);
  Vec3_Copy(&triangle->normal, normal);
  triangle->normal.x >>= 3;
  triangle->normal.y >>= 3;
  triangle->normal.z >>= 3;
  return (char *)Vec3_Normalize(&triangle->normal);
}

void Octree_SetVertex(Octree *octree, int vertex_index, AnyData *x, AnyData *y, int z) {
  Vertex3 vertex;

  vertex.angle_x = x;
  vertex.angle_x_2 = y;
  vertex.z = z;
  Vec3_Copy(&octree->vertices->offset[vertex_index], (Vec3 *)&vertex);
}

BoundingBox *BoundingBox_Create(BoundingBox *box, AnyData *min_x, AnyData *min_y, AnyData *min_z, AnyData *max_x,
                                AnyData *max_y, AnyData *max_z) {
  if (box == NULL) {
    box = operator_new(120);
    if (box == NULL) {
      box = NULL;
      return box;
    }
  }
  ((void (*)())Array_Construct)((int)box, (int)&box->min_x, 12, (int)Vec3_Create);
  box->max_x = max_x;
  box->max_y = max_y;
  box->max_z = max_z;
  box->min_x = min_x;
  box->min_y = min_y;
  box->min_z = min_z;
  BoundingBox_BuildCorners(box);
  return box;
}

BoundingBox *BoundingBox_Assign(BoundingBox *box, BoundingBox *source) {
  box->min_x = source->min_x;
  box->min_y = source->min_y;
  box->min_z = source->min_z;
  box->max_x = source->max_x;
  box->max_y = source->max_y;
  box->max_z = source->max_z;
  BoundingBox_BuildCorners(box);
  return box;
}

void BoundingBox_BuildCorners(BoundingBox *box) {
  int corner[3];
  AnyData *max_y;
  AnyData *min_z;
  AnyData *min_y_1;
  AnyData *min_z_1;
  AnyData *min_y_2;
  AnyData *min_z_2;
  AnyData *max_y_3;
  AnyData *min_z_3;
  AnyData *max_y_4;
  AnyData *max_z_4;
  AnyData *min_y_5;
  AnyData *max_z_5;
  AnyData *min_y_6;
  AnyData *max_z_6;
  AnyData *max_y_7;
  AnyData *max_z_7;

  max_y = box->max_y;
  min_z = box->min_z;
  *corner = (int)box->min_x;
  corner[1] = (int)max_y;
  corner[2] = (int)min_z;
  Vec3_Copy((Vec3 *)box, (Vec3 *)corner);
  min_y_1 = box->min_y;
  min_z_1 = box->min_z;
  *corner = (int)box->min_x;
  corner[1] = (int)min_y_1;
  corner[2] = (int)min_z_1;
  Vec3_Copy(&box->link, (Vec3 *)corner);
  min_y_2 = box->min_y;
  min_z_2 = box->min_z;
  *corner = (int)box->max_x;
  corner[1] = (int)min_y_2;
  corner[2] = (int)min_z_2;
  Vec3_Copy(&box->offset, (Vec3 *)corner);
  max_y_3 = box->max_y;
  min_z_3 = box->min_z;
  *corner = (int)box->max_x;
  corner[1] = (int)max_y_3;
  corner[2] = (int)min_z_3;
  Vec3_Copy(&box->offset_2, (Vec3 *)corner);
  max_y_4 = box->max_y;
  max_z_4 = box->max_z;
  *corner = (int)box->min_x;
  corner[1] = (int)max_y_4;
  corner[2] = (int)max_z_4;
  Vec3_Copy(&box->offset_3, (Vec3 *)corner);
  min_y_5 = box->min_y;
  max_z_5 = box->max_z;
  *corner = (int)box->min_x;
  corner[1] = (int)min_y_5;
  corner[2] = (int)max_z_5;
  Vec3_Copy(&box->offset_4, (Vec3 *)corner);
  min_y_6 = box->min_y;
  max_z_6 = box->max_z;
  *corner = (int)box->max_x;
  corner[1] = (int)min_y_6;
  corner[2] = (int)max_z_6;
  Vec3_Copy(&box->offset_5, (Vec3 *)corner);
  max_y_7 = box->max_y;
  max_z_7 = box->max_z;
  *corner = (int)box->max_x;
  corner[1] = (int)max_y_7;
  corner[2] = (int)max_z_7;
  Vec3_Copy(&box->offset_6, (Vec3 *)corner);
}

void BoundingBox_Set(BoundingBox *box, AnyData *min_x, AnyData *min_y, AnyData *min_z, AnyData *max_x, AnyData *max_y,
                     AnyData *max_z) {
  box->min_x = min_x;
  box->min_y = min_y;
  box->min_z = min_z;
  box->max_x = max_x;
  box->max_y = max_y;
  box->max_z = max_z;
  BoundingBox_BuildCorners(box);
}

Quad *BoundingBox_Destroy(BoundingBox *box, int should_free) {
  Quad *result;

  result = (Quad *)Array_Destruct((int)&box->offset_6, (int)box - 12, -12, (int)PointSlot_Destroy);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)box);
  }
  return result;
}

void Area_AddCollisionEdges(Area2 *area) {
  int index;
  short count;
  EdgePoint *points;
  int next;
  EdgePoint *points_again;

  if (area->count > 1) {
    index = 0;
    while (area->count - 1 > index) {
      next = index + 1;
      points_again = area->points;
      CollisionWorld_DrawDebugLine(GetApp()->game->level->collision, &points_again[index], &points_again[next], 0);
      index = next;
    }
    count = area->count;
    points = area->points;
    CollisionWorld_DrawDebugLine(GetApp()->game->level->collision, &points[count - 1], points, 0);
  }
}

// Updates only the things in an area that are on screen or moving.
int Area_UpdateVisibleEntities(Area *area) {
  int bounds[4];
  int position[3];
  unsigned int i;
  GroupEntry *entry;
  GroupEntry *entry2;
  GroupEntry *entry3;
  GroupEntry *entry4;
  int radius;
  GroupEntry *entry5;
  Entity *entity;
  int motion_y;
  int motion_z;
  Planes *planes;
  int plane;
  int distance;
  int radius_check;
  int inside_kind;
  int is_inside;
  int is_moving;
  GroupEntry *entry6;
  Entity *found_entity;
  Entity *entity_object;

  for (i = 0; area->entity_count > i; i++) {
    entry = (GroupEntry *)&area->entities[i];
    if (entry->entity != NULL) {
      entry2 = (GroupEntry *)&area->entities[i];
      VCALL(entry2->entity, ENTITY_GET_POSITION)(position, entry2->entity);
      Vec3_Copy((Vec3 *)bounds, (Vec3 *)position);
      entry3 = (GroupEntry *)&area->entities[i];
      bounds[3] = entry3->entity->radius;
      entry4 = (GroupEntry *)&area->entities[i];
      if (entry4->entity->type == 26) {
        radius = bounds[3];
        bounds[3] = radius + 0x140000;
      }
      entry5 = (GroupEntry *)&area->entities[i];
      entity = entry5->entity;
      if (entity->is_defeated == 0) {
        is_moving = 0;
        if (entity->position->x == 0) {
          motion_y = entity->position->y;
          if (motion_y == 0) {
            motion_z = entity->position->z;
            if (motion_z != 0) {
              goto check_view;
            }
          } else {
            goto check_view;
          }
        } else {
          goto check_view;
        }
      }
      is_moving = 1;
    check_view:;
      if (entity->is_solid != 0) {
        plane = 0;
        planes = GetApp()->game->engine->camera->planes;
        do {
          distance = Plane_DistanceToPoint((Plane *)&planes->unknown_0[plane + 2], (Point8 *)bounds);
          if (-bounds[3] > distance) {
            inside_kind = 0;
          apply_result:;
            if (inside_kind == 0) {
              is_inside = 0;
            } else {
              is_inside = 1;
            }
            if ((is_inside | is_moving) != 0) {
              entry6 = (GroupEntry *)&area->entities[i];
              found_entity = entry6->entity;
              if (found_entity->type != 25 || found_entity->is_stunned == 0) {
                entity_object = found_entity;
                VCALL(entity_object, ENTITY_RENDER)(entity_object);
              }
            }
            goto next_entity;
          }
          radius_check = bounds[3];
          if (distance < 0) {
            distance = -distance;
          }
          if (distance >= radius_check) {
            plane++;
            continue;
          }
          inside_kind = 1;
          goto apply_result;
        } while (plane < 6);
        inside_kind = 2;
        goto apply_result;
      }
    }
  next_entity:;
  }
  return 0;
}

BoundingBox *BoxPair_Create(BoundingBox *pair) {
  if (pair == NULL) {
    pair = operator_new(244);
    if (pair == NULL) {
      pair = NULL;
      return pair;
    }
  }
  Array_Construct((int)pair, (int)&pair->min_x, 12, (int)Vec3_Create);
  Array_Construct((int)pair + 120, (int)pair + 216, 12, (int)Vec3_Create);
  return pair;
}

Quad *BoxPair_Destroy(BoundingBox *pair, int should_free) {
  Quad *result;

  BoundingBox_Destroy((BoundingBox *)((int)pair + 120), 0);
  result = BoundingBox_Destroy(pair, 0);
  if (should_free != 0) {
    return (Quad *)operator_delete((int)pair);
  }
  return result;
}

int Bounds_ContainsPoint(Bounds2 *bounds, Vec3 *point) {
  if (point->x >= bounds->min_x && point->x <= bounds->max_x && point->y >= bounds->min_y &&
      point->y <= bounds->max_y && point->z >= bounds->min_z && point->z <= bounds->max_z) {
    return 1;
  }
  return 0;
}

int Boxes_Overlap(int first_x, int first_y, int first_half_width, int first_half_height, int second_x, int second_y,
                  int second_half_width, int second_half_height) {
  int distance_x;
  int distance_y;
  int reach_x;

  distance_x = first_x - second_x;
  if (distance_x < 0) {
    distance_x = -distance_x;
  }
  distance_y = first_y - second_y;
  reach_x = first_half_width + second_half_width;
  if (distance_y < 0) {
    distance_y = -distance_y;
  }
  if (reach_x > distance_x && first_half_height + second_half_height > distance_y) {
    return 1;
  }
  return 0;
}

int Circles_Overlap(int unused, Vec3 *first, Vec3 *second, int first_radius, int second_radius) {
  Vec3 second_point;
  Vec3 first_point;
  Vec3 offset;
  int reach;

  first_point.x = first->x;
  first_point.y = first->y;
  first_point.z = first->z;
  second_point.x = second->x;
  second_point.y = second->y;
  second_point.z = second->z;
  first_point.x >>= 16;
  first_point.y >>= 16;
  first_point.z >>= 16;
  second_point.x >>= 16;
  second_point.y >>= 16;
  second_point.z >>= 16;
  Vec3_Subtract(&offset, &first_point, &second_point);
  offset.y = 0;
  reach = (first_radius >> 16) + (second_radius >> 16);
  if (reach * reach >= offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x)) {
    return 1;
  }
  return 0;
}

void Collision_UpdateEntityBox(int object) {
  CollisionWorld_DrawDebugShape(GetApp()->game->level->collision, (Vec3 *)(object + 4404), (Vec3 *)(object + 4416));
}

// Traces a line from an entity, offset to one side, at head, middle or low height
void HitTrace_FireAt(Trace *trace, int entity, int height_kind) {
  Vec3 start;
  Vec3 end;
  Vec3 side;
  Vec3 direction;
  int facing_x;
  int facing_z;
  int side_dot;
  int forward_z;
  int offset_x;
  int offset_z;
  int end_z;
  int left_x;
  int left_z;
  int other_dot;
  int other_forward_z;
  int other_offset_x;
  int other_offset_z;
  int other_end_z;
  int right_x;
  int right_z;
  Entity *self;

  start.x = AT(int, entity, 72);
  start.y = AT(int, entity, 76);
  start.z = AT(int, entity, 80);
  self = (Entity *)entity;
  VCALL(self, ENTITY_GET_POSITION)(&end, self);
  Entity_GetFacing(&side, (Entity *)entity);
  facing_x = *(int *)AT(int, entity, 108);
  facing_z = AT(int, AT(int, entity, 108), 8);
  Vec3_Subtract(&direction, &end, &start);
  Vec3_Normalize(&direction);
  end.x += ((end.x - start.x) * 16 >> 10) * 64;
  end.z += ((end.z - start.z) * 16 >> 10) * 64;
  trace->unknown_40 = 0;
  switch (height_kind) {
  case 3:
    side_dot = (int)Vec3_Dot(&side, &direction);
    if (side_dot > 64 || side_dot < -64) {
      left_x = 3072 * (facing_x >> 6) >> 10;
      start.x -= left_x * 64;
      left_z = 3072 * (facing_z >> 6) >> 10;
      start.z -= left_z * 64;
      end.x -= left_x * 64;
      end_z = end.z - left_z * 64;
    } else {
      forward_z = side.z;
      offset_x = 3072 * (side.x >> 6) >> 10;
      start.x += offset_x * 64;
      offset_z = 3072 * (forward_z >> 6) >> 10;
      start.z += offset_z * 64;
      end.x += offset_x * 64;
      end_z = end.z + offset_z * 64;
    }
    end.z = end_z;
    start.y += AT(int, entity, 144);
    end.y += AT(int, entity, 144);
    trace->unknown_40 = 3;
    break;
  case 1:
    start.y = AT(int, entity, 144) / 3 + start.y;
    end.y = AT(int, entity, 144) / 3 + end.y;
    trace->unknown_40 = 1;
    break;
  case 2:
    other_dot = (int)Vec3_Dot(&side, &direction);
    if (other_dot > 64 || other_dot < -64) {
      right_x = 3072 * (facing_x >> 6) >> 10;
      start.x += right_x * 64;
      right_z = 3072 * (facing_z >> 6) >> 10;
      start.z += right_z * 64;
      end.x += right_x * 64;
      other_end_z = end.z + right_z * 64;
    } else {
      other_forward_z = side.z;
      other_offset_x = 3072 * (side.x >> 6) >> 10;
      start.x -= other_offset_x * 64;
      other_offset_z = 3072 * (other_forward_z >> 6) >> 10;
      start.z -= other_offset_z * 64;
      end.x -= other_offset_x * 64;
      other_end_z = end.z - other_offset_z * 64;
    }
    end.z = other_end_z;
    start.y = AT(int, entity, 144) * 2 / 3 + start.y;
    end.y = AT(int, entity, 144) * 2 / 3 + end.y;
    trace->unknown_40 = 2;
    break;
  }
  CollisionWorld_TraceMovement(trace->collision_world, &start, &end, (Entity *)entity, NULL);
}

FirstHit *RayHit_Create(FirstHit *hit) {
  if (hit == NULL) {
    return (FirstHit *)operator_new(32);
  }
  return hit;
}

BoundingBox *Segment_Create(BoundingBox *segment, Vec3 *start, Vec3 *end) {
  Vec3 *end_slot;

  if (segment == NULL) {
    segment = operator_new(24);
    if (segment == NULL) {
      segment = NULL;
      return segment;
    }
  }
  end_slot = &segment->link;
  Vec3_Copy((Vec3 *)segment, start);
  Vec3_Copy(end_slot, end);
  return segment;
}
