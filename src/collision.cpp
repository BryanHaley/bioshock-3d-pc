// What blocks movement, sight and shots.

#include "bioshock.h"

void Octree::AddEntityToSector(int sector_index, Entity *entity) {
  Sector *sector;
  unsigned int capacity;
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  if (sector_index != -1) {
    sector = (Sector *)((int)sectors + sector_index * 40);
    capacity = sector->entity_capacity;
    needed = sector->entity_count + 1;
    if (capacity < needed) {
      new_capacity = capacity + sector->entity_grow_by;
      sector->entity_capacity = new_capacity;
      if (new_capacity < needed) {
        sector->entity_capacity = needed;
      }
      sector->entities = (Entity **)REALLOC(sector->entities, sector->entity_capacity * 4);
    }
    index = sector->entity_count;
    sector->entity_count = index + 1;
    sector->entities[index] = entity;
  }
}

int Octree::EntitiesOverlap(Entity *mover, Destination *destination, Entity *other) {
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
    mover_radius = mover->radius;
    if (mover_radius != 0) {
      other_radius_units = other->radius >> 8;
      other_height = (int)other->height;
      mover_radius_units = mover->radius >> 8;
      mover_height = mover->height;
      mover_position.Copy2(mover->position);
      other_position.Copy2(other->position);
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

int Octree::FindSector(Vec3 *point, int start_sector) {
  unsigned int i;
  short *child_list;
  int first_child;

  i = start_sector;
descend:;
  for (;;) {
    child_list = ((Block178 *)sectors)[i].unknown_c;
    if (child_list == NULL) {
      first_child = -1;
    } else {
      first_child = *child_list;
    }
    for (i = first_child; i < (unsigned int)(first_child + 8); i++) {
      if (IsPointInSector(point, i) != 0) {
        if (((Block178 *)sectors)[i].unknown_c != NULL) {
          goto descend;
        }
        return i;
      }
    }
    break;
  }
  return -1;
}

int Octree::GetAbsolute(int value) {
  if (value < 0) {
    return -value;
  }
  return value;
}

// Distance between two points using a whole-number square root.
char *Octree::GetDistance(Vec3 *from, Vec3 *to) {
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

  from_copy.Copy2(from);
  to_copy.Copy2(to);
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

int Octree::GetSign(int value) {
  if (value == 0) {
    return 0;
  }
  if (value > 0) {
    return 1;
  }
  return -1;
}

void Vec3::GetTriangleCornerA(Octree *map, int triangle_index) {
  Vec3 *vertex;

  vertex = &((Vec3 *)map->vertices)[((CollisionTriangle *)map->triangles)[triangle_index].vertex_a];
  x = vertex->x;
  y = vertex->y;
  z = vertex->z;
}

void Vec3::GetTriangleCornerB(Octree *map, int triangle_index) {
  Vec3 *vertex;

  vertex = &((Vec3 *)map->vertices)[((CollisionTriangle *)map->triangles)[triangle_index].vertex_b];
  x = vertex->x;
  y = vertex->y;
  z = vertex->z;
}

void Vec3::GetTriangleCornerC(Octree *map, int triangle_index) {
  Vec3 *vertex;

  vertex = &((Vec3 *)map->vertices)[((CollisionTriangle *)map->triangles)[triangle_index].vertex_c];
  x = vertex->x;
  y = vertex->y;
  z = vertex->z;
}

void Vec3::GetTriangleNormal(Octree *map, int triangle_index) {
  int *stored;

  stored = &((CollisionTriangle *)map->triangles)[triangle_index].normal;
  x = *stored;
  y = stored[1];
  z = stored[2];
}

// True when no wall or closed door stands between the point and the target.
int Octree::HasLineOfSight(Vec3 *from, Target3 *target) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 intersection;
    Vec3 hit_point;
    Vec3 corner_temp;
    Vec3 corner_c;
    Vec3 corner_b;
    Vec3 corner_a;
    Vec3 sample;
    Vec3 direction;
    Vec3 segment_end;
    Vec3 segment_start;
    Ray ray;
    Vec3 target_copy;
    Vec3 target_position;
    int cell_list[8];
  } together;
  auto &intersection = together.intersection;
  auto &hit_point = together.hit_point;
  auto &corner_temp = together.corner_temp;
  auto &corner_c = together.corner_c;
  auto &corner_b = together.corner_b;
  auto &corner_a = together.corner_a;
  auto &sample = together.sample;
  auto &direction = together.direction;
  auto &segment_end = together.segment_end;
  auto &segment_start = together.segment_start;
  auto &ray = together.ray;
  auto &target_copy = together.target_copy;
  auto &target_position = together.target_position;
  auto &cell_list = together.cell_list;
#else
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
#endif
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
  GET_POSITION(target_self, &target_position);
  if (target->unknown_4 != 5) {
    target_y = target_position.y;
    target_height = target->target_height;
    target_position.y = target_y + target_height;
  } else {
    target_position.x += ((target->unknown_70->unknown_0 >> 6) * 4096 >> 10) * 64;
    target_position.z += ((target->unknown_70->unknown_8 >> 6) * 4096 >> 10) * 64;
  }
  target_copy.Copy2(&target_position);
  trace_hit->kind = 0;
  trace_hit->entity = NULL;
  trace_hit->point.Copy2(from);
  ((Vec3 *)&ray)->Subtract(&target_position, from);
  ray.dir_x >>= 3;
  ray.dir_y >>= 3;
  ray.dir_z >>= 3;
  ((Vec3 *)&ray)->Normalize();
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = FindSector(from, 0);
  if (start_sector == -1) {
    return 0;
  }
  if (start_sector == FindSector(&target_position, 0)) {
    segment_start.Copy2(from);
    segment_end.Copy2(&target_position);
    length = (int)GetDistance(&segment_start, &segment_end);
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
          triangle_cell = (Sector *)((int)sectors + triangle_sector * 40);
          if (*(unsigned int *)triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)sectors + triangle_sector * 40 + 4) + triangle_slot * 2);
          corner_temp.GetTriangleCornerA(this, triangle_index);
          corner_a.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerB(this, triangle_index);
          corner_b.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerC(this, triangle_index);
          corner_c.Copy2(&corner_temp);
          hit_point.GetTriangleNormal(this, triangle_index);
          corner_temp.Copy2(&hit_point);
          sample.Copy2(&corner_a);
          ((Vec3 *)cell_list[7])->Copy2(&corner_b);
          segment_end.Copy2(&corner_c);
          segment_start.Copy2(&corner_temp);
          intersection.IntersectSegmentTriangle(this, (Triangle *)&sample, from, &target_position, (Vec3 *)&ray);
          hit_point.Copy2(&intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                blocked = 0;
                sample.Destroy(0);
                return blocked;
              }
            }
          }
          sample.Destroy(0);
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
        sector = (Sector *)((int)sectors + sector_id * 40);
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
        if (AT(unsigned char, entity, 372) == 0 || AT(unsigned char, entity, 372) == 2) {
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
        bounds_min_entry = (SectorEntry *)(*(int *)((int)sectors + sector_id * 40 + 20) + slot * 4);
        segment_start.Copy2((Vec3 *)&AT(Vec3, bounds_min_entry->entity, 504).z);
        bounds_max_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[sector_slot] * 40 + 20) + slot * 4);
        segment_end.Copy2((Vec3 *)(int *)((int)bounds_max_entry->entity + 524));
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
  segment_start.Copy2(from);
  segment_end.Copy2(&target_position);
  ray.length = (int)GetDistance(&segment_start, &segment_end);
  direction.Subtract(&segment_end, &segment_start);
  direction.x >>= 3;
  direction.y >>= 3;
  direction.z >>= 3;
  direction.Normalize();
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
      sector_at_sample = FindSector(&sample, 0);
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
    sector_at_step = FindSector(&sample, 0);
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
void Vec3::IntersectSegmentTriangle(Octree *map, Triangle *triangle, Vec3 *start, Vec3 *end, Vec3 *direction) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Hit hit;
    Scratch scratch;
    MethodOwner *direction_x;
    Scratch difference;
    Scratch result;
    Scratch to_end;
    ToStart to_start;
  } together;
  auto &hit = together.hit;
  auto &scratch = together.scratch;
  auto &direction_x = together.direction_x;
  auto &difference = together.difference;
  auto &result = together.result;
  auto &to_end = together.to_end;
  auto &to_start = together.to_start;
#else
  ToStart to_start;
  Scratch to_end;
  Scratch result;
  Scratch difference;
  MethodOwner *direction_x;
  Scratch scratch;
  Hit hit;
#endif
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
  result.negated_y = NULL;
  result.sum_low = NULL;
  ((Vec3 *)&difference)->Subtract(start, (Vec3 *)triangle);
  ((Vec3 *)(MethodOwner *)&to_start)->Copy2((Vec3 *)(MethodOwner *)&difference);
  ((Vec3 *)&difference)->Subtract(end, (Vec3 *)triangle);
  ((Vec3 *)(MethodOwner *)&to_end)->Copy2((Vec3 *)(MethodOwner *)&difference);
  start_distance = (int)((Vec3 *)&to_start)->Dot((Vec3 *)((int)(MethodOwner *)triangle + 36));
  end_distance = (int)((Vec3 *)&to_end)->Dot((Vec3 *)((int)(MethodOwner *)triangle + 36));
  start_side = ((Octree *)(int)map)->GetSign(start_distance);
  if (start_side != ((Octree *)(int)map)->GetSign(end_distance)) {
    ((Vec3 *)(MethodOwner *)(int)&direction_x)->Copy2(direction);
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
                       start->x;
    hit.negated_y = (NegatedY *)((long long)(int)ratio >> 1);
    hit.sum_low = (SumLow *)(ratio_sign >> 1);
    scratch.negated_y =
        (NegatedY *)((int)(*(long long *)&hit.negated_y *
                               ((long long)((int)to_start.two_zsign >> 1) << 32 |
                                ((unsigned int)to_start.direction_x >> 1 | (int)to_start.two_zsign << 31)) >>
                           14) +
                     (int)start->y);
    scratch.sum_low =
        (SumLow *)((int)(((long long)(int)ratio >> 1) * ((long long)(int)along_z >> 1) >> 14) + (int)start->z);
    hit.methods = scratch.sum_high;
    hit.negated_y = scratch.negated_y;
    hit.sum_low = scratch.sum_low;
    if (((Octree *)(int)map)->IsPointInTriangle(triangle, (Point6 *)&hit) != 0) {
      ((Vec3 *)(MethodOwner *)&result)->Copy2((Vec3 *)(MethodOwner *)&scratch);
    }
  }
  x = result.sum_high;
  y = (int)result.negated_y;
  z = (int)result.sum_low;
}

int Octree::IsPointInSector(Vec3 *point, int sector_index) {
  Vec3 max_corner;
  Vec3 min_corner;
  Vec3 corner;
  Vec3 *max_bounds;
  Vec3 *min_bounds;
  int point_z;
  int min_z;

  max_bounds = &((Block178 *)sectors)[sector_index].offset[1];
  corner.x = max_bounds->x;
  corner.y = max_bounds->y;
  corner.z = max_bounds->z;
  max_corner.Copy2(&corner);
  min_bounds = ((Block178 *)sectors)[sector_index].offset;
  corner.x = min_bounds->x;
  corner.y = min_bounds->y;
  corner.z = min_bounds->z;
  min_corner.Copy2(&corner);
  if (point->x >= min_corner.x && point->x <= max_corner.x && point->y >= min_corner.y && point->y <= max_corner.y) {
    point_z = point->z;
    min_z = min_corner.z;
    if (point_z <= min_z && point_z >= max_corner.z) {
      return 1;
    }
  }
  return 0;
}

// Scales numbers down as needed so the whole-number math does not overflow.
int Octree::IsPointInTriangle(Triangle *triangle, Point6 *point) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int difference_temp[3];
    Vec3 difference;
    Vec3 to_point;
    Vec3 edge_c;
    Vec3 edge_b;
  } together;
  auto &difference_temp = together.difference_temp;
  auto &difference = together.difference;
  auto &to_point = together.to_point;
  auto &edge_c = together.edge_c;
  auto &edge_b = together.edge_b;
#else
  Vec3 edge_b;
  Vec3 edge_c;
  Vec3 to_point;
  Vec3 difference;
  int difference_temp[3];
#endif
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
  difference.Subtract(&triangle->corner_b, (Vec3 *)triangle);
  edge_b.Copy2(&difference);
  difference.Subtract(&triangle->corner_c, (Vec3 *)triangle);
  edge_c.Copy2(&difference);
  edge_b_x = GetAbsolute(edge_b.x);
  edge_c_x = GetAbsolute(edge_c.x);
  edge_b_y = GetAbsolute(edge_b.y);
  edge_c_y = GetAbsolute(edge_c.y);
  edge_b_z = GetAbsolute(edge_b.z);
  edge_c_z = GetAbsolute(edge_c.z);
  GetAbsolute(edge_b_x - edge_c_x);
  GetAbsolute(edge_b_y - edge_c_y);
  GetAbsolute(edge_b_z - edge_c_z);
  size_x = (char *)GetAbsolute(edge_b.x);
  if ((int)size_x >= GetAbsolute(edge_b.y)) {
    size_x_again = (char *)GetAbsolute(edge_b.x);
    if ((int)size_x_again >= GetAbsolute(edge_b.z)) {
      if (GetAbsolute(edge_b.x) < 2000) {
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
      if (GetAbsolute(edge_b.z) < 2000) {
        goto scale_up;
      }
    }
  } else {
    size_y = (char *)GetAbsolute(edge_b.y);
    if ((int)size_y >= GetAbsolute(edge_b.z)) {
      if (GetAbsolute(edge_b.y) < 2000) {
        goto scale_up;
      }
    } else {
      goto check_z;
    }
  }
  dot_bb = (int)edge_b.Dot(&edge_b);
  dot_bc = (int)edge_b.Dot(&edge_c);
  dot_cc = (int)edge_c.Dot(&edge_c);
  point_y = point->point_y;
  point_z = point->point_z;
  difference.x = point->unknown_0;
  difference.y = point_y;
  difference.z = point_z;
  ((Vec3 *)difference_temp)->Subtract(&difference, (Vec3 *)triangle);
  to_point.Copy2((Vec3 *)difference_temp);
  dot_pb = (int)to_point.Dot(&edge_b);
  dot_pc = (int)to_point.Dot(&edge_c);
  if (GetAbsolute(dot_bb) > 10000 || GetAbsolute(dot_bc) > 10000 || GetAbsolute(dot_cc) > 10000 ||
      GetAbsolute(dot_pb) > 10000 || GetAbsolute(dot_pc) > 10000) {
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
    dot_bb = (int)edge_b.Dot(&edge_b);
    dot_bc = (int)edge_b.Dot(&edge_c);
    dot_cc = (int)edge_c.Dot(&edge_c);
    dot_pb = (int)to_point.Dot(&edge_b);
    dot_pc = (int)to_point.Dot(&edge_c);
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

int Octree::SegmentHitsCylinder(Vec3 *start, Vec3 *end, Vec3 *center, int mover_radius, int target_radius, int mode) {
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
RayHit *Octree::TraceGround(Vec3 *start, Vec3 *end, Mover *mover) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 intersection;
    Vec3 hit_point;
    Vec3 normal;
    Vec3 corner_c_temp;
    Vec3 corner_b;
    Vec3 corner_a_temp;
    Vec3 corner_a;
    Vec3 corner_c;
    Vec3 mover_position;
    Vec3 up;
    Vec3 direction;
    Vec3 best_normal;
    BestHit best_hit;
    int sector_list[3];
  } together;
  auto &intersection = together.intersection;
  auto &hit_point = together.hit_point;
  auto &normal = together.normal;
  auto &corner_c_temp = together.corner_c_temp;
  auto &corner_b = together.corner_b;
  auto &corner_a_temp = together.corner_a_temp;
  auto &corner_a = together.corner_a;
  auto &corner_c = together.corner_c;
  auto &mover_position = together.mover_position;
  auto &up = together.up;
  auto &direction = together.direction;
  auto &best_normal = together.best_normal;
  auto &best_hit = together.best_hit;
  auto &sector_list = together.sector_list;
#else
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
#endif
  int start_sector;
  RayHit *result;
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

  direction.Subtract(end, start);
  direction.Normalize();
  end->y -= 0x20000;
  ((Vec3 *)&best_hit)->Copy2(end);
  up.y = 0x10000;
  up.x = 0;
  up.z = 0;
  best_normal.Copy2(&up);
  start_sector = FindSector(start, 0);
  if (start_sector == -1) {
    result = trace_hit;
    result->kind = 1;
    trace_hit->entity = NULL;
    destination = &trace_hit->point;
  } else {
    end_sector = FindSector(end, 0);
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
        sector = (Sector *)((int)sectors + sector_id * 40);
        if (*(unsigned int *)sector <= slot) {
          break;
        }
        triangle_index = *(short *)(*(int *)((int)sectors + sector_id * 40 + 4) + slot * 2);
        normal.GetTriangleCornerA(this, triangle_index);
        corner_a_temp.Copy2(&normal);
        normal.GetTriangleCornerB(this, triangle_index);
        corner_b.Copy2(&normal);
        normal.GetTriangleCornerC(this, triangle_index);
        corner_c_temp.Copy2(&normal);
        hit_point.GetTriangleNormal(this, triangle_index);
        normal.Copy2(&hit_point);
        if (direction.Dot(&normal) != NULL) {
          corner_a.Copy2(&corner_a_temp);
          corner_c.Copy2(&corner_b);
          mover_position.Copy2(&corner_c_temp);
          ((Vec3 *)sector_list[2])->Copy2(&normal);
          intersection.IntersectSegmentTriangle(this, (Triangle *)&corner_a, start, end, &direction);
          hit_point.Copy2(&intersection);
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
            ((Vec3 *)&best_hit)->Copy2(&hit_point);
            best_normal.Copy2(&normal);
          }
        }
      next_triangle:;
        corner_a.Destroy(0);
        slot++;
      }
    }
    self_ledge = mover;
    GET_POSITION(self_ledge, &up);
    ledge_y = up.y - 0x20000;
    self_height = mover;
    GET_POSITION(self_height, &mover_position);
    self_other = mover;
    GET_POSITION(self_other, &up);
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
      trace_hit->kind = 1;
      trace_hit->entity = NULL;
      trace_hit->point.Copy2((Vec3 *)&best_hit);
      destination = &trace_hit->normal;
      start = &best_normal;
    } else {
      trace_hit->kind = 0;
      trace_hit->entity = NULL;
      destination = &trace_hit->point;
    }
  }
  destination->Copy2(start);
  return trace_hit;
}

// Checks a walk from one spot to another with several rays, at different heights and sides, to cover the body's width.
RayHit *Octree::TraceMovement(Vec3 *from, Vec3 *to, AnimatedEntity *mover, int mode) {
  Vec3 start;
  Vec3 end;
  Vec3 facing;
  Vec3 direction;
  Vec3 *forward;
  int right_x;
  int right_z;
  int direction_z;
  RayHit *hit;
  RayHit *second_hit;
  int alignment;
  int back_x;
  int back_z;
  int shifted_z;
  int side_x;
  int side_z;
  RayHit *third_hit;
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
  forward = mover->facing;
  facing.x = forward->x;
  facing.y = forward->y;
  facing.z = forward->z;
  right_x = mover->right->x;
  right_z = mover->right->z;
  direction.Subtract(&end, &start);
  direction.Normalize();
  direction_z = direction.z;
  end.x += (direction.x * 16 >> 10) * 64;
  end.z += (direction_z * 16 >> 10) * 64;
  hit = TraceMovementRay(&start, &end, mover, mode);
  if (hit->kind != 0 && hit->kind != 3) {
    return hit;
  }
  start.y = mover->height / 3 + start.y;
  end.y = mover->height / 3 + end.y;
  second_hit = TraceMovementRay(&start, &end, mover, mode);
  if (second_hit->kind != 0 && second_hit->kind != 3) {
    return second_hit;
  }
  alignment = (int)facing.Dot(&direction);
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
  start.y = mover->height / 3 + start.y;
  end.y = mover->height / 3 + end.y;
  third_hit = TraceMovementRay(&start, &end, mover, mode);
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
  start.y = mover->height / 3 + start.y;
  end.y = mover->height / 3 + end.y;
  return TraceMovementRay(&start, &end, mover, mode);
}

RayHit *Octree::TraceMovementRay(Vec3 *start, Vec3 *end, Entity *mover, int mode) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 slide_end;
    Vec3 slide_direction;
    Vec3 wall_direction;
    Vec3 intersection;
    Vec3 hit_point;
    Vec3 corner_temp;
    Vec3 corner_c;
    Vec3 corner_b;
    Vec3 corner_a;
    int box_max[2];
    char *min_z;
    Vec3 box_min;
    Vec3 to;
    Destination from;
    Ray2 ray;
    int cell_list[13];
  } together;
  auto &slide_end = together.slide_end;
  auto &slide_direction = together.slide_direction;
  auto &wall_direction = together.wall_direction;
  auto &intersection = together.intersection;
  auto &hit_point = together.hit_point;
  auto &corner_temp = together.corner_temp;
  auto &corner_c = together.corner_c;
  auto &corner_b = together.corner_b;
  auto &corner_a = together.corner_a;
  auto &box_max = together.box_max;
  auto &min_z = together.min_z;
  auto &box_min = together.box_min;
  auto &to = together.to;
  auto &from = together.from;
  auto &ray = together.ray;
  auto &cell_list = together.cell_list;
#else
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
#endif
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
  Vec3 *slide_count;
  RayHit *slide_result;
  unsigned char slide_kind;
  App *app;
  int direction_x;
  int end_x;
  BrewHelpers *helpers;
  RayHit *result;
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
  Entity *mover_self;

  ((Vec3 *)&ray)->Subtract(end, start);
  ray.ray_dir_x >>= 3;
  ray.ray_dir_y >>= 3;
  ray.ray_z >>= 3;
  ((Vec3 *)&ray)->Normalize();
  from.unknown_c = 0;
  trace_hit->kind = 0;
  trace_hit->entity = NULL;
  trace_hit->point.Copy2(start);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = FindSector(start, 0);
  if (start_sector == -1) {
  blocked:;
    trace_hit->kind = 1;
  } else {
    end_sector = FindSector(end, 0);
    if (end_sector == -1) {
      end_sector = start_sector;
    }
    if (start_sector == end_sector) {
      ((Vec3 *)&from)->Copy2(start);
      to.Copy2(end);
      *cell_list = start_sector;
      sector_total = 1;
      ray.length = (int)GetDistance((Vec3 *)&from, &to);
    test_sectors:;
      cell_list[11] = (int)&box_min;
      cell_list[9] = (int)&to;
      cell_list[10] = (int)&from;
      for (i = 0; i < sector_total; i++) {
        triangle_slot = 0;
        for (;;) {
          sector_id = cell_list[i];
          triangle_cell = (Sector *)((int)sectors + sector_id * 40);
          if (*(unsigned int *)triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)sectors + sector_id * 40 + 4) + triangle_slot * 2);
          corner_temp.GetTriangleCornerA(this, triangle_index);
          corner_a.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerB(this, triangle_index);
          corner_b.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerC(this, triangle_index);
          corner_c.Copy2(&corner_temp);
          hit_point.GetTriangleNormal(this, triangle_index);
          corner_temp.Copy2(&hit_point);
          ((Vec3 *)box_max)->Copy2(&corner_a);
          ((Vec3 *)cell_list[11])->Copy2(&corner_b);
          ((Vec3 *)cell_list[9])->Copy2(&corner_c);
          ((Vec3 *)cell_list[10])->Copy2(&corner_temp);
          intersection.IntersectSegmentTriangle(this, (Triangle *)box_max, start, end, (Vec3 *)&ray);
          hit_point.Copy2(&intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                facing_dot = (char *)((Vec3 *)&ray)->Dot(&corner_temp);
                is_back_face = mode >= 1;
                if (mode != 1) {
                  is_back_face = (int)facing_dot >= 0;
                }
                if (!is_back_face) {
                  normal_y_size = GetAbsolute(corner_temp.y);
                  if (normal_y_size > GetAbsolute(corner_temp.x)) {
                    normal_y_again = GetAbsolute(corner_temp.y);
                    if (normal_y_again > GetAbsolute(corner_temp.z)) {
                      if ((unsigned int)(((int)ArcCos((int)facing_dot) >> 16) - 95) <= 45) {
                        trace_hit->kind = 3;
                        ray_z = ray.ray_z;
                        hit_point.x -= (ray.ray_dir_x * 8 >> 10) * 64;
                        hit_point.z -= (ray_z * 8 >> 10) * 64;
                        hit_point.y += 0x20000;
                        trace_hit->normal.Copy2(&corner_temp);
                        trace_hit->point.Copy2(&hit_point);
                        result = trace_hit;
                        ((Vec3 *)box_max)->Destroy(0);
                        return result;
                      }
                    stop_at_wall:;
                      helpers = (BrewHelpers *)GET_HELPER();
                      if (from.unknown_c == 0) {
                        helpers->GetAppInstance()->game->level->unknown_44.x = 0;
                        trace_hit->kind = 1;
                        result = trace_hit;
                        ((Vec3 *)box_max)->Destroy(0);
                        return result;
                      }
                      helpers->GetAppInstance()->game->level->unknown_44.x = 0;
                      ((Vec3 *)box_max)->Destroy(0);
                      GetApp()->game->level->unknown_44.x = 0;
                      goto test_doors;
                    }
                  }
                }
                if (mover->type == 0 && GetApp()->game->level->unknown_3c == 0 &&
                    GetApp()->game->level->unknown_40 == 0 && GetApp()->game->level->unknown_44.y != 0) {
                  if (mode != 5) {
                    height_ab = (char *)AbsInt(corner_a.y - corner_b.y);
                    height_ac = (char *)AbsInt(corner_a.y - corner_c.y);
                    height_bc = (char *)AbsInt(corner_b.y - corner_c.y);
                    if ((int)height_ab <= (int)height_ac) {
                      if ((int)height_ab <= (int)height_bc) {
                        slide_direction.Subtract(&corner_a, &corner_b);
                        wall_direction.Copy2(&slide_direction);
                        if (AbsInt(wall_direction.x) < 0x10000 && AbsInt(wall_direction.z) < 0x10000) {
                        use_second_edge:;
                          edge_start = &corner_b;
                          edge_end = &corner_c;
                          slide_direction.Subtract(edge_start, edge_end);
                          wall_direction.Copy2(&slide_direction);
                        }
                      finish_slide_direction:;
                        wall_direction.y = 0;
                        wall_direction.Normalize();
                        intersection.Copy2((Vec3 *)&ray);
                        intersection.y = 0;
                        if ((int)wall_direction.Dot(&intersection) < -64) {
                          old_x = wall_direction.x;
                          wall_direction.x = -old_x;
                          old_z = wall_direction.z;
                          wall_direction.z = -old_z;
                        }
                        slide_direction.Copy2(&wall_direction);
                        slide_direction.y = ray.ray_dir_y;
                        slide_end.Copy2(start);
                        slide_length = ray.length >> 6;
                        slide_end.x += ((wall_direction.x >> 6) * slide_length >> 10) * 64;
                        slide_end.y += ((wall_direction.y >> 6) * slide_length >> 10) * 64;
                        slide_end.z += ((wall_direction.z >> 6) * slide_length >> 10) * 64;
                        slide_count = &GetApp()->game->level->unknown_44;
                        (*(int *)slide_count) = (*(int *)slide_count) + 1;
                        slide_result = TraceSlideRay(start, &slide_end, mover, mode);
                        slide_hit = slide_result;
                        slide_kind = *(signed char *)slide_result;
                        switch (slide_kind) {
                        case 2:
                          if (slide_result->entity->is_dead != NULL) {
                          apply_slide:;
                            end->Copy2(&slide_end);
                            slide_end.Copy2(start);
                            direction_x = wall_direction.x;
                            end_x = slide_end.x;
                            ray.length = 0x30000;
                            slide_end.x = end_x + (3072 * (direction_x >> 6) >> 10) * 64;
                            slide_end.y += (3072 * (wall_direction.y >> 6) >> 10) * 64;
                            slide_end.z += (3072 * (wall_direction.z >> 6) >> 10) * 64;
                            AT(Camera *, mover, 696)->SetForward(wall_direction.x, wall_direction.y, wall_direction.z);
                            AT(Camera *, mover, 696)->UpdateAxes(1);
                            mover->position->Copy2(&slide_end);
                            from.unknown_c = 1;
                            GetApp()->game->level->unknown_3c = 1;
                            app = GetApp();
                          clear_slide_count:;
                            app->game->level->unknown_44.x = 0;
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
                      slide_direction.Subtract(&corner_b, &corner_c);
                      wall_direction.Copy2(&slide_direction);
                      if (AbsInt(wall_direction.x) < 0x10000) {
                        if (AbsInt(wall_direction.z) < 0x10000) {
                          edge_end = &corner_b;
                        use_first_edge:;
                          edge_start = &corner_a;
                          slide_direction.Subtract(edge_start, edge_end);
                          wall_direction.Copy2(&slide_direction);
                        }
                      }
                      goto finish_slide_direction;
                    }
                    if ((int)height_ac <= (int)height_bc) {
                      slide_direction.Subtract(&corner_a, &corner_c);
                      wall_direction.Copy2(&slide_direction);
                      if (AbsInt(wall_direction.x) < 0x10000) {
                        if (AbsInt(wall_direction.z) < 0x10000) {
                          goto use_second_edge;
                        }
                      }
                      goto finish_slide_direction;
                    }
                    slide_direction.Subtract(&corner_b, &corner_c);
                    wall_direction.Copy2(&slide_direction);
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
          ((Vec3 *)box_max)->Destroy(0);
          triangle_slot++;
        }
        if (from.unknown_c != 0) {
          GetApp()->game->level->unknown_44.x = 0;
          break;
        }
      }
    test_doors:;
      for (j = 0; j < sector_total; j = (j + 1) & 255) {
        if (cell_list[j] != -1) {
          door_slot = 0;
          for (;;) {
            door_sector = cell_list[j];
            door_cell = (Sector *)((int)sectors + door_sector * 40);
            if (*(unsigned int *)&door_cell->entity_count <= door_slot) {
              break;
            }
            door_entry = (SectorEntry *)&door_cell->entities[door_slot];
            door = door_entry->entity;
            if (door != NULL && door->type == 26 && door->is_solid != 0 &&
                (AT(unsigned char, door, 372) == 0 || AT(unsigned char, door, 372) == 2)) {
              door_position_entry = (SectorEntry *)(*(int *)((int)sectors + door_sector * 40 + 20) + door_slot * 4);
              GET_POSITION(door_position_entry->entity, &to);
              mover_self = mover;
              GET_POSITION(mover_self, (Vec3 *)&from);
              if ((int)GetDistance(&to, (Vec3 *)&from) <= 0x960000) {
                is_door_near = 1;
              } else {
                is_door_near = 0;
              }
              if (is_door_near != 0) {
                bounds_min_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                box_min.Copy2((Vec3 *)&AT(Vec3, bounds_min_entry->entity, 504).z);
                bounds_max_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                ((Vec3 *)box_max)->Copy2((Vec3 *)(int *)((int)bounds_max_entry->entity + 524));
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
          sector = (Sector *)((int)sectors + target_sector * 40);
          if (*(unsigned int *)&sector->entity_count <= slot) {
            break;
          }
          entry = (SectorEntry *)&sector->entities[slot];
          entity = entry->entity;
          if (entity != NULL) {
            entity_type = *(signed char *)&entity->type;
            if ((entry->entity->is_dead == NULL || (mode != 5 && mover->type == 0)) && entity->is_solid != 0) {
              is_solid = entity->is_active_2;
              if (is_solid != 0 && (int)entity != (int)mover && (entity_type <= 19 || entity_type == 23) &&
                  entity_type != 4 && entity_type != 5 && (mover->type == 0 || entity_type != 23)) {
                if (mode == 5) {
                  position_entry = (SectorEntry *)(*(int *)((int)sectors + target_sector * 40 + 20) + slot * 4);
                  GET_POSITION(position_entry->entity, &box_min);
                  to.Copy2(&box_min);
                  mover_radius = (char *)mover->radius;
                  radius_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[k] * 40 + 20) + slot * 4);
                  other_radius = radius_entry->entity->radius;
                  slide_end.x = 5;
                  hit = SegmentHitsCylinder(start, (Vec3 *)&from, &to, (int)mover_radius, other_radius, slide_end.x);
                } else {
                  hit = EntitiesOverlap(mover, &from, entity);
                }
                if (hit != 0) {
                  trace_hit->kind = 2;
                  hit_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[k] * 40 + 20) + slot * 4);
                  trace_hit->entity = hit_entry->entity;
                  trace_hit->point.Copy2((Vec3 *)&from);
                  return trace_hit;
                }
              }
            }
          }
          slot++;
        }
      }
    } else {
      ((Vec3 *)&from)->Copy2(start);
      to.Copy2(end);
      ray.length = (int)GetDistance((Vec3 *)&from, &to);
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
        sector_at_step = FindSector((Vec3 *)(Point *)&min_z, 0);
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
  return trace_hit;
}

RayHit *Octree::TraceProps(Vec3 *start, Vec3 *end, int mode, char *radius) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 prop_position;
    int sector_list[4];
  } together;
  auto &prop_position = together.prop_position;
  auto &sector_list = together.sector_list;
#else
  int sector_list[4];
  Vec3 prop_position;
#endif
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

  trace_hit->kind = 0;
  start_sector = FindSector(start, 0);
  if (start_sector == -1) {
    return NULL;
  }
  end_sector = FindSector(end, 0);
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
      entry = (SectorEntry *)(*(int *)((int)sectors + sector_id * 40 + 20) + slot * 4);
      if (entry->entity != NULL && entry->entity->type == 25) {
        hit_entry = (SectorEntry *)(*(int *)((int)sectors + sector_id * 40 + 20) + slot * 4);
        prop_radius = hit_entry->entity->radius;
        GET_POSITION(hit_entry->entity, &prop_position);
        if (SegmentHitsCylinder(start, end, &prop_position, (int)radius, prop_radius, 0) != 0) {
          trace_hit->kind = 4;
          position_entry = (SectorEntry *)(*(int *)((int)sectors + sector_list[i] * 40 + 20) + slot * 4);
          GET_POSITION(position_entry->entity, &prop_position);
          trace_hit->point.Copy2(&prop_position);
          result_entry = (SectorEntry *)(*(int *)((int)sectors + sector_list[i] * 40 + 20) + slot * 4);
          trace_hit->entity = result_entry->entity;
          return trace_hit;
        }
      }
      slot++;
    } while (slot < 10);
  }
  return trace_hit;
}

// Follows a shot from start to end and reports the first wall, enemy or object it hits.
RayHit *Octree::TraceShot(Vec3 *start, Vec3 *end, Entity *shooter, int mode) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 intersection;
    Vec3 hit_point;
    Vec3 corner_temp;
    Vec3 corner_c;
    Vec3 corner_b;
    Vec3 corner_a_temp;
    Vec3 corner_a;
    Vec3 sample;
    int box_max[2];
    int box_min_z;
    Vec3 to;
    Vec3 from;
    Vec3 direction;
    Vec3 end_copy;
    Point trace;
    Vec3 hit_end;
    int cell_list[13];
  } together;
  auto &intersection = together.intersection;
  auto &hit_point = together.hit_point;
  auto &corner_temp = together.corner_temp;
  auto &corner_c = together.corner_c;
  auto &corner_b = together.corner_b;
  auto &corner_a_temp = together.corner_a_temp;
  auto &corner_a = together.corner_a;
  auto &sample = together.sample;
  auto &box_max = together.box_max;
  auto &box_min_z = together.box_min_z;
  auto &to = together.to;
  auto &from = together.from;
  auto &direction = together.direction;
  auto &end_copy = together.end_copy;
  auto &trace = together.trace;
  auto &hit_end = together.hit_end;
  auto &cell_list = together.cell_list;
#else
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
#endif
  int hit;
  unsigned int cell;
  int start_sector;
  RayHit *miss_hit;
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
  hit_end.Copy2(end);
  trace.shooter = shooter;
  ((Vec3 *)&trace)->Copy2(start);
  end_copy.Copy2(end);
  direction.Subtract(end, start);
  direction.x >>= 3;
  direction.y >>= 3;
  direction.z >>= 3;
  direction.Normalize();
  trace_hit->kind = 0;
  trace_hit->entity = NULL;
  trace_hit->point.Copy2(start);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = FindSector((Vec3 *)&trace, 0);
  if (start_sector == -1) {
    miss_hit = trace_hit;
    miss_hit->kind = 1;
    trace_hit->entity = NULL;
    trace_hit->point.Copy2(start);
  } else if (start_sector == FindSector(&end_copy, 0)) {
    *cell_list = start_sector;
    sector_total = 1;
    from.Copy2(start);
    to.Copy2(end);
    trace.ray_length = (int)GetDistance(&from, &to);
  walk_sectors:;
    from.Copy2(end);
    for (i = 0; i < sector_total; i = (i + 1) & 255) {
      if (cell_list[i] != -1) {
        slot = 0;
        for (;;) {
          sector_id = cell_list[i];
          sector = (Sector *)((int)sectors + sector_id * 40);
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
                    prop_kind = *(signed char *)(unsigned char *)((int)entity + 380);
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
                    is_holding = AT(SpriteSheet *, entity, 572)->unknown_74;
                    if (is_holding == 0) {
                      slot = (slot + 1) & 255;
                      continue;
                    }
                  }
                  if (entity_type != 8) {
                    aim_entry = (SectorEntry *)(*(int *)((int)sectors + sector_id * 40 + 20) + slot * 4);
                    GET_POSITION(aim_entry->entity, (Vec3 *)box_max);
                    to.Copy2((Vec3 *)box_max);
                    aim_sector = cell_list[i];
                    height_entry = (SectorEntry *)(*(int *)((int)sectors + aim_sector * 40 + 20) + slot * 4);
                    if ((int)height_entry->entity->height > 0) {
                      base_height = to.y;
                      to.y = base_height + ((int)height_entry->entity->height >> 1);
                    }
                    entity_list = (Entity **)*(int *)((int)sectors + aim_sector * 40 + 20);
                    target_entry = (SectorEntry *)&entity_list[slot];
                    target = target_entry->entity;
                    if (!(mode == 2 || mode == 1)) {
                      hit_radius = 0x20000;
                    } else {
                      hit_radius = 0x50000;
                    }
                    hit = SegmentHitsCylinder(start, &from, &to, hit_radius, target->radius, 2);
                    if (hit != 0) {
                      trace_hit->kind = 2;
                      hit_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[i] * 40 + 20) + slot * 4);
                      trace_hit->entity = hit_entry->entity;
                      point_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[i] * 40 + 20) + slot * 4);
                      GET_POSITION(point_entry->entity, (Vec3 *)box_max);
                      trace_hit->point.Copy2((Vec3 *)box_max);
                      hit_end.Copy2(&trace_hit->point);
                      ((Vec3 *)box_max)->Copy2(&direction);
                      point_y = &trace_hit->point.y;
                      *point_y += 0x30000;
                      trace_hit->normal.x = -*box_max;
                      trace_hit->normal.y = -box_max[1];
                      trace_hit->normal.z = -box_min_z;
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
      if (trace_hit->kind == 2) {
        clear_index = 0;
        do {
          cell_list[clear_index] = -1;
          clear_index = (clear_index + 1) & 255;
        } while (clear_index < 7);
        end->Copy2(&trace_hit->point);
        to.Subtract(end, start);
        direction.Copy2(&to);
        direction.x >>= 3;
        direction.y >>= 3;
        direction.z >>= 3;
        direction.Normalize();
        new_start_sector = FindSector(start, 0);
        if (new_start_sector != -1) {
          if (new_start_sector == FindSector(end, 0)) {
            sector_total = 1;
            *cell_list = new_start_sector;
            trace.ray_length = (int)GetDistance(start, end);
          } else {
            trace.ray_length = (int)GetDistance(start, end);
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
                sector_at_step = FindSector((Vec3 *)(Point *)&box_min_z, 0);
                if (*(int *)((int)&cell_list[sector_total] - 4) != sector_at_step && sector_at_step != -1) {
                  cell_list[sector_total] = sector_at_step;
                  sector_total++;
                  if (sector_total >= 7) {
                  too_many_sectors:;
                    trace_hit->kind = 0;
                    trace_hit->entity = NULL;
                    trace_hit->point.Copy2(start);
                    return trace_hit;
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
                sector_at_unit = FindSector((Vec3 *)(Point *)&box_min_z, 0);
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
            door_cell = (Sector *)((int)sectors + door_sector * 40);
            if (*(unsigned int *)&door_cell->entity_count <= door_slot) {
              break;
            }
            door_entry = (SectorEntry *)&door_cell->entities[door_slot];
            door = door_entry->entity;
            if (door != NULL && door->type == 26 && door->is_solid != 0 &&
                (AT(unsigned char, door, 372) == 0 || AT(unsigned char, door, 372) == 2)) {
              if (trace_hit->entity != NULL && trace_hit->entity->type == 30) {
                linked_entity = AT(SpriteSheet *, trace_hit->entity, 572);
                if ((int)door == (int)linked_entity) {
                  goto next_door_entry;
                }
              }
              bounds_min_entry = (SectorEntry *)(*(int *)((int)sectors + door_sector * 40 + 20) + door_slot * 4);
              to.Copy2((Vec3 *)&AT(Vec3, bounds_min_entry->entity, 504).z);
              bounds_max_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[j] * 40 + 20) + door_slot * 4);
              ((Vec3 *)box_max)->Copy2((Vec3 *)(int *)((int)bounds_max_entry->entity + 524));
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
                    blocking_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                    hit_end.Copy2(blocking_entry->entity->position);
                    back_x = direction.x;
                    hit_end.y = start->y;
                    back_z = direction.z;
                    hit_end.x += (-back_x * 16 >> 10) * 64;
                    hit_end.z += (-back_z * 16 >> 10) * 64;
                    trace_hit->point.Copy2(&hit_end);
                    trace_hit->kind = 1;
                    trace_hit->normal.x = -direction.x;
                    trace_hit->normal.y = -direction.y;
                    trace_hit->normal.z = -direction.z;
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
          triangle_cell = (Sector *)((int)sectors + triangle_sector * 40);
          if (*(unsigned int *)triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)sectors + triangle_sector * 40 + 4) + triangle_slot * 2);
          corner_temp.GetTriangleCornerA(this, triangle_index);
          corner_a_temp.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerB(this, triangle_index);
          corner_b.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerC(this, triangle_index);
          corner_c.Copy2(&corner_temp);
          hit_point.GetTriangleNormal(this, triangle_index);
          corner_temp.Copy2(&hit_point);
          corner_a.Copy2(&corner_a_temp);
          sample.Copy2(&corner_b);
          ((Vec3 *)box_max)->Copy2(&corner_c);
          ((Vec3 *)cell_list[7])->Copy2(&corner_temp);
          intersection.IntersectSegmentTriangle(this, (Triangle *)&corner_a, start, end, &direction);
          hit_point.Copy2(&intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                hit_distance = GetDistance(start, &hit_point);
                if ((int)hit_distance <= (int)GetDistance(start, &hit_end)) {
                  hit_end.Copy2(&hit_point);
                  trace_hit->point.Copy2(&hit_end);
                  trace_hit->normal.Copy2(&corner_temp);
                  trace_hit->kind = 1;
                }
              }
            }
          }
          corner_a.Destroy(0);
          triangle_slot++;
        }
      }
    }
  } else {
    from.Copy2(start);
    to.Copy2(end);
    trace.ray_length = (int)GetDistance(&from, &to);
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
        sector_at_sample = FindSector(&sample, 0);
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
      sector_at_point = FindSector(&sample, 0);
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
  return trace_hit;
}

RayHit *Octree::TraceSlideRay(Vec3 *start, Vec3 *end, Entity *mover, int mode) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    Vec3 intersection;
    Vec3 hit_point;
    Vec3 corner_temp;
    Vec3 corner_c;
    Vec3 corner_b;
    Vec3 ray_extra;
    int box_max[2];
    int min_z;
    Vec3 box_min;
    Vec3 to;
    Vec3 from;
    Ray3 ray;
    int cell_list[10];
  } together;
  auto &intersection = together.intersection;
  auto &hit_point = together.hit_point;
  auto &corner_temp = together.corner_temp;
  auto &corner_c = together.corner_c;
  auto &corner_b = together.corner_b;
  auto &ray_extra = together.ray_extra;
  auto &box_max = together.box_max;
  auto &min_z = together.min_z;
  auto &box_min = together.box_min;
  auto &to = together.to;
  auto &from = together.from;
  auto &ray = together.ray;
  auto &cell_list = together.cell_list;
#else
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
#endif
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
  RayHit *result;
  int origin_x;
  int fraction;
  int sector_at_step;
  Entity *mover_self;

  ((Vec3 *)&ray)->Subtract(end, start);
  ray.ray_dir_x >>= 3;
  ray.ray_dir_y >>= 3;
  ray.ray_z >>= 3;
  ((Vec3 *)&ray)->Normalize();
  slide_hit->kind = 0;
  slide_hit->entity = NULL;
  slide_hit->point.Copy2(start);
  cell = 0;
  do {
    cell_list[cell] = -1;
    cell = (cell + 1) & 255;
  } while (cell < 7);
  start_sector = FindSector(start, 0);
  if (start_sector == -1) {
  blocked:;
    slide_hit->kind = 1;
  } else {
    end_sector = FindSector(end, 0);
    if (end_sector == -1) {
      if (mode != 0) {
        end_sector = start_sector;
      } else {
        goto blocked;
      }
    }
    if (start_sector == end_sector) {
      from.Copy2(start);
      to.Copy2(end);
      *cell_list = start_sector;
      sector_total = 1;
      ray.length = (int)GetDistance(&from, &to);
    test_sectors:;
      cell_list[8] = (int)&box_min;
      cell_list[9] = (int)&to;
      for (i = 0; i < sector_total; i++) {
        triangle_slot = 0;
        for (;;) {
          triangle_sector = cell_list[i];
          triangle_cell = (Sector *)((int)sectors + triangle_sector * 40);
          if (*(unsigned int *)triangle_cell <= triangle_slot) {
            break;
          }
          triangle_index = *(short *)(*(int *)((int)sectors + triangle_sector * 40 + 4) + triangle_slot * 2);
          corner_temp.GetTriangleCornerA(this, triangle_index);
          ray_extra.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerB(this, triangle_index);
          corner_b.Copy2(&corner_temp);
          corner_temp.GetTriangleCornerC(this, triangle_index);
          corner_c.Copy2(&corner_temp);
          hit_point.GetTriangleNormal(this, triangle_index);
          corner_temp.Copy2(&hit_point);
          ((Vec3 *)box_max)->Copy2(&ray_extra);
          ((Vec3 *)cell_list[8])->Copy2(&corner_b);
          ((Vec3 *)cell_list[9])->Copy2(&corner_c);
          from.Copy2(&corner_temp);
          intersection.IntersectSegmentTriangle(this, (Triangle *)box_max, start, end, (Vec3 *)&ray);
          hit_point.Copy2(&intersection);
          if (hit_point.x != 0) {
            hit_y = hit_point.y;
            if (hit_y != 0) {
              hit_z = hit_point.z;
              if (hit_z != 0) {
                facing_dot = (char *)((Vec3 *)&ray)->Dot(&corner_temp);
                is_back_face = mode >= 1;
                if (mode != 1) {
                  is_back_face = (int)facing_dot >= 0;
                }
                if (!is_back_face) {
                  normal_y_size = GetAbsolute(corner_temp.y);
                  if (normal_y_size > GetAbsolute(corner_temp.x)) {
                    normal_y_again = GetAbsolute(corner_temp.y);
                    if (normal_y_again > GetAbsolute(corner_temp.z) &&
                        (unsigned int)(((int)ArcCos((int)facing_dot) >> 16) - 95) <= 45) {
                      slide_hit->kind = 3;
                      ray_z = ray.ray_z;
                      hit_point.x -= (ray.ray_dir_x * 8 >> 10) * 64;
                      hit_point.z -= (ray_z * 8 >> 10) * 64;
                      hit_point.y += 0x20000;
                      slide_hit->normal.Copy2(&corner_temp);
                      slide_hit->point.Copy2(&hit_point);
                      result = slide_hit;
                      ((Vec3 *)box_max)->Destroy(0);
                      return result;
                    }
                  }
                }
                slide_hit->kind = 1;
                result = slide_hit;
                ((Vec3 *)box_max)->Destroy(0);
                return result;
              }
            }
          }
          ((Vec3 *)box_max)->Destroy(0);
          triangle_slot++;
        }
      }
      for (j = 0; j < sector_total; j = (j + 1) & 255) {
        if (cell_list[j] != -1) {
          door_slot = 0;
          for (;;) {
            door_sector = cell_list[j];
            door_cell = (Sector *)((int)sectors + door_sector * 40);
            if (*(unsigned int *)&door_cell->entity_count <= door_slot) {
              break;
            }
            door_entry = (SectorEntry *)&door_cell->entities[door_slot];
            door = door_entry->entity;
            if (door != NULL && door->type == 26 && door->is_solid != 0 &&
                (AT(unsigned char, door, 372) == 0 || AT(unsigned char, door, 372) == 2)) {
              door_position_entry = (SectorEntry *)(*(int *)((int)sectors + door_sector * 40 + 20) + door_slot * 4);
              GET_POSITION(door_position_entry->entity, &to);
              mover_self = mover;
              GET_POSITION(mover_self, &from);
              if ((int)GetDistance(&to, &from) <= 0x960000) {
                is_door_near = 1;
              } else {
                is_door_near = 0;
              }
              if (is_door_near != 0) {
                bounds_min_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                box_min.Copy2((Vec3 *)&AT(Vec3, bounds_min_entry->entity, 504).z);
                bounds_max_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[j] * 40 + 20) + door_slot * 4);
                ((Vec3 *)box_max)->Copy2((Vec3 *)(int *)((int)bounds_max_entry->entity + 524));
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
          sector = (Sector *)((int)sectors + sector_id * 40);
          if (*(unsigned int *)&sector->entity_count <= slot) {
            break;
          }
          entry = (SectorEntry *)&sector->entities[slot];
          entity = entry->entity;
          if (entity != NULL) {
            entity_type = *(signed char *)&entity->type;
            if ((entry->entity->is_dead == NULL || (mode != 5 && mover->type == 0)) && entity->is_solid != 0) {
              is_solid = entity->is_active_2;
              if (is_solid != 0 && (int)entity != (int)mover && entity_type <= 19 && entity_type != 4 &&
                  entity_type != 5) {
                if (mode == 5) {
                  position_entry = (SectorEntry *)(*(int *)((int)sectors + sector_id * 40 + 20) + slot * 4);
                  GET_POSITION(position_entry->entity, &box_min);
                  to.Copy2(&box_min);
                  radius_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[k] * 40 + 20) + slot * 4);
                  hit = SegmentHitsCylinder(start, &from, &to, (int)mover->radius, radius_entry->entity->radius, 5);
                } else {
                  hit = EntitiesOverlap(mover, (Destination *)&from, entity);
                }
                if (hit != 0) {
                  slide_hit->kind = 2;
                  hit_entry = (SectorEntry *)(*(int *)((int)sectors + cell_list[k] * 40 + 20) + slot * 4);
                  slide_hit->entity = hit_entry->entity;
                  slide_hit->point.Copy2(&from);
                  return slide_hit;
                }
              }
            }
          }
          slot++;
        }
      }
    } else {
      from.Copy2(start);
      to.Copy2(end);
      ray.length = (int)GetDistance(&from, &to);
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
        sector_at_step = FindSector((Vec3 *)(Point *)&min_z, 0);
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
  return slide_hit;
}

CollisionWorld::CollisionWorld() {
  Quad *quad;
  int index;
  Slot2 *slot;
  Quad *coloured_quad;
  int red;
  int green;
  Quad *last_quad;

  index = 0;
  do {
    quad = new Quad(GetApp()->game->engine);
    slot = (Slot2 *)((int)this + index * 4);
    slot->quad = quad;
    quad->SetTranslation(0, 0, 0);
    slot->quad->SetScale(0x10000, 0x10000, 0x10000);
    slot->quad->is_blended = 0;
    coloured_quad = slot->quad;
    if ((index & 1) != 0) {
      red = 0;
      green = 0x10000;
    } else {
      red = 0x10000;
      green = 0;
    }
    coloured_quad->SetColour(red, green, 0, 0);
    index++;
  } while (index < 12);
  this->quad = NULL;
  last_quad = new Quad(GetApp()->game->engine);
  this->quad = last_quad;
  last_quad->SetTranslation(0, 0, 0);
  this->quad->SetScale(0x10000, 0x10000, 0x10000);
  this->quad->is_blended = 0;
  this->quad->SetColour(0, 0, 0x10000, 0);
}

int CollisionWorld::CanSeeEntity(Vec3 *from, Target3 *entity) { return tree->HasLineOfSight(from, entity); }

void CollisionWorld::DrawDebugLine(Vec3 *first, Vec3 *second, int flags) {}

void CollisionWorld::DrawDebugShape(Vec3 *from, Vec3 *to) {}

int CollisionWorld::DrawMarkers() {
  Vec3 minimum;
  Vec3 maximum;
  int i;
  GoalMarker *marker;
  int x;
  int y;
  int z;
  CollisionWorld *world;

  for (i = 0; *(int *)tree > i; i++) {
    marker = (GoalMarker *)((int)tree + i * 16);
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
    world->DrawDebugShape(&minimum, &maximum);
  }
  return 0;
}

Level *CollisionWorld::GetDistance(Vec3 *from, Vec3 *to) { return (Level *)tree->GetDistance(from, to); }

void CollisionWorld::LoadBinary(int *reader, int stream) {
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
  tree = new Octree((AnyData *)work[3], (AnyData *)vertex_count, (AnyData *)triangle_count);
  for (; vertex_index < vertex_count; vertex_index++) {
    reader_copy20 = reader;
    x = (AnyData *)VCALL(reader_copy20, 36)(reader_copy20, stream);
    reader_copy21 = reader;
    z = VCALL(reader_copy21, 36)(reader_copy21, stream);
    reader_copy22 = reader;
    tree->SetVertex(vertex_index, x, (AnyData *)VCALL(reader_copy22, 36)(reader_copy22, stream), -z);
  }
  for (i = 0; i < triangle_count; i++) {
    reader_copy14 = reader;
    first_vertex = VCALL(reader_copy14, 36)(reader_copy14, stream);
    reader_copy15 = reader;
    second_vertex = VCALL(reader_copy15, 36)(reader_copy15, stream);
    reader_copy16 = reader;
    tree->SetTriangle(i, first_vertex - 1, second_vertex - 1, VCALL(reader_copy16, 36)(reader_copy16, stream) - 1);
    reader_copy17 = reader;
    normal_x = VCALL(reader_copy17, 36)(reader_copy17, stream);
    reader_copy18 = reader;
    normal_z = VCALL(reader_copy18, 36)(reader_copy18, stream);
    reader_copy19 = reader;
    normal.y = VCALL(reader_copy19, 36)(reader_copy19, stream);
    normal.z = -normal_z;
    normal.x = normal_x;
    ((Vec3 *)work)->Copy2(&normal);
    tree->SetTriangleNormal(i, (Vec3 *)work);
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
      tree->SetBranchNode((unsigned int)j, (Corner *)work, &normal);
      reader_copy11 = reader;
      tree->SetNodeChildren((unsigned int)j, (AnyData *)(VCALL(reader_copy11, 36)(reader_copy11, stream) - 1));
    } else if (node_type == 0) {
      reader_copy12 = reader;
      leaf_count = VCALL(reader_copy12, 36)(reader_copy12, stream);
      tree->SetLeafNode((unsigned int)j, leaf_count, (Corner *)work, &normal);
      for (k = 0; k < leaf_count; k++) {
        reader_copy13 = reader;
        tree->SetLeafTriangle((unsigned int)j, k, VCALL(reader_copy13, 36)(reader_copy13, stream) - 1);
      }
    }
  }
}

// Reads the level's walls and floors, sorted into boxes for quick hit testing.
void CollisionWorld::LoadText(TextFile *file) {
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

  node_count = (int)file->ReadInt();
  vertex_count = (int)file->ReadInt();
  triangle_count = (int)file->ReadInt();
  vertex_index = 0;
  tree = new Octree((AnyData *)(unsigned int)node_count, (AnyData *)(unsigned int)vertex_count,
                    (AnyData *)(unsigned int)triangle_count);
  for (; (unsigned int)vertex_index < (unsigned int)vertex_count; vertex_index = (unsigned int)vertex_index + 1) {
    x = file->ReadInt();
    y = file->ReadInt();
    tree->SetVertex((unsigned int)vertex_index, x, file->ReadInt(), -(int)y);
  }
  for (i = 0; (unsigned int)i < (unsigned int)triangle_count; i = (unsigned int)i + 1) {
    first_vertex = file->ReadInt();
    second_vertex = file->ReadInt();
    tree->SetTriangle((unsigned int)i, (int)first_vertex - 1, (int)second_vertex - 1, (int)file->ReadInt() - 1);
    normal_x = (int)file->ReadInt();
    normal_z = file->ReadInt();
    work.y = (int)file->ReadInt();
    work.z = -(int)normal_z;
    work.x = normal_x;
    corner.Copy2(&work);
    tree->SetTriangleNormal((unsigned int)i, &corner);
  }
  for (j = 0; (unsigned int)j < (unsigned int)node_count; j = (unsigned int)j + 1) {
    corner.x = (int)file->ReadInt();
    corner.z = -(int)file->ReadInt();
    corner.y = (int)file->ReadInt();
    work.x = (int)file->ReadInt();
    work.z = -(int)file->ReadInt();
    work.y = (int)file->ReadInt();
    node_type = (int)file->ReadInt();
    if (node_type == 1) {
      tree->SetBranchNode((unsigned int)j, (Corner *)&corner, &work);
      tree->SetNodeChildren((unsigned int)j, (AnyData *)((int)file->ReadInt() - 1));
    } else if (node_type == 0) {
      leaf_count = (int)file->ReadInt();
      tree->SetLeafNode((unsigned int)j, (unsigned int)leaf_count, (Corner *)&corner, &work);
      for (k = 0; (unsigned int)k < (unsigned int)leaf_count; k = (unsigned int)k + 1) {
        tree->SetLeafTriangle((unsigned int)j, (unsigned int)k, (int)file->ReadInt() - 1);
      }
    }
  }
}

// Takes an entity out of the list of the map area it was in.
int CollisionWorld::RemoveFromSector(Entity *entity) {
  Octree *tree;
  Sector *sector;
  unsigned int count;
  unsigned int index;
  Entity **entities;

  tree = this->tree;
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

RayHit *CollisionWorld::TraceGround(Vec3 *from, Vec3 *to, EntityView2 *mover) {
  return (RayHit *)(char *)tree->TraceGround(from, to, (Mover *)mover);
}

RayHit *CollisionWorld::TraceMovement(Vec3 *from, Vec3 *to, Entity *mover, char *flags) {
  return tree->TraceMovementRay(from, to, mover, (int)flags);
}

RayHit *CollisionWorld::TraceShot(Vec3 *from, Vec3 *to, Shooter *shooter, char *flags) {
  return tree->TraceShot(from, to, (Entity *)shooter, (int)flags);
}

RayHit *CollisionWorld::TraceSight(Vec3 *from, Vec3 *to, AnimatedEntity *viewer, int flags) {
  return tree->TraceMovement(from, to, viewer, flags);
}

// Keeps track of which map area each entity is in as it moves.
void CollisionWorld::UpdateEntitySector(Entity *entity) {
  Vec3 middle;
  Vec3 first_end;
  Vec3 second_end;
  Vec3 position;
  int first_sector;
  Octree *tree;
  int second_sector;
  Octree *other_tree;
  int new_sector;
  Sector *old_sector;
  unsigned int count;
  unsigned int index;
  Entity **entities;
  Entity *object;

  object = entity;
  GET_POSITION(object, &position);
  middle.Copy2(&position);
  if ((int)entity->height < 0) {
    entity->height = 0;
  }
  middle.y += (int)entity->height >> 1;
  if (entity->type == 26) {
    first_end.Copy2((Vec3 *)&AT(Vec3, entity, 504).z);
    first_sector = this->tree->FindSector(&first_end, 0);
    if (first_sector != -1) {
      *(short *)&entity->sector = first_sector;
      tree = this->tree;
      tree->AddEntityToSector(first_sector, entity);
    }
    second_end.Copy2((Vec3 *)(int *)((int)entity + 524));
    second_sector = this->tree->FindSector(&second_end, 0);
    if (*(short *)&entity->sector != second_sector && second_sector != -1) {
      *(short *)&entity->sector = second_sector;
      other_tree = this->tree;
      other_tree->AddEntityToSector(second_sector, entity);
    }
    new_sector = this->tree->FindSector(&middle, 0);
    if (*(short *)&entity->sector == new_sector || new_sector == -1) {
      return;
    }
  } else {
    new_sector = this->tree->FindSector(&middle, 0);
    if (*(short *)&entity->sector == new_sector || new_sector == -1) {
      return;
    }
    if (*(short *)&entity->sector != -1) {
      old_sector = (Sector *)((int)this->tree->sectors + *(short *)&entity->sector * 40);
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
          *(short *)&entity->sector = new_sector;
          this->tree->AddEntityToSector(new_sector, entity);
          return;
        }
        *(short *)&entity->sector = new_sector;
        this->tree->AddEntityToSector(new_sector, entity);
        return;
      }
      index = -1;
      goto remove_found;
    }
  }
  *(short *)&entity->sector = new_sector;
  this->tree->AddEntityToSector(new_sector, entity);
}

Octree::Octree(AnyData *node_count, AnyData *vertex_count, AnyData *triangle_count) {
  RayHit *first_hit;
  RayHit *second_hit;

  this->node_count = node_count;
  sectors = (Sectors2 *)(TrackEntries *)Array_New((int)node_count, 40, 1, (int)ColourArray_Create, 0);
  this->vertex_count = vertex_count;
  vertices = (TrackEntries *)Array_New((int)vertex_count, 12, 1, (int)Vec3_Create, 0);
  this->triangle_count = triangle_count;
  triangles = (TrackEntries *)Array_New((int)triangle_count, 24, 1, (int)OctreeTriangle_Create, 0);
  first_hit = new RayHit();
  trace_hit = first_hit;
  first_hit->kind = 0;
  trace_hit->entity = NULL;
  second_hit = new RayHit();
  slide_hit = second_hit;
  second_hit->kind = 0;
  slide_hit->entity = NULL;
}

void Octree::SetBranchNode(int node_index, Corner *corner, Vec3 *opposite_corner) {
  ResourceEntry *node;

  node = (ResourceEntry *)((int)sectors + node_index * 40);
  AT(int, node, 0) = 0;
  AT(AnyData *, node, 12) = (AnyData *)operator new[](16);
  AT(int, node, 8) = (int)new Segment((Vec3 *)corner, opposite_corner);
}

void Octree::SetLeafNode(int node_index, int triangle_count, Corner *corner, Vec3 *opposite_corner) {
  ResourceEntry *node;

  node = (ResourceEntry *)((int)sectors + node_index * 40);
  AT(AnyData *, node, 12) = NULL;
  AT(int, node, 0) = triangle_count;
  AT(AnyData *, node, 4) = (AnyData *)operator new[](triangle_count * 2);
  AT(int, node, 8) = (int)new Segment((Vec3 *)corner, opposite_corner);
}

void Octree::SetLeafTriangle(int node_index, int slot, int triangle_index) {
  *(short *)(*(int *)((int)sectors + node_index * 40 + 4) + slot * 2) = triangle_index;
}

void Octree::SetNodeChildren(int node_index, AnyData *first_child) {
  TrackEntries *nodes;
  int child;

  nodes = (TrackEntries *)sectors;
  child = 0;
  do {
    *(short *)(*(int *)((int)nodes + node_index * 40 + 12) + child * 2) = (int)first_child + child;
    child = (child + 1) & 255;
  } while (child < 8);
}

void Octree::SetTriangle(int triangle_index, int first_vertex, int second_vertex, int third_vertex) {
  OctreeTriangle *triangle;

  triangle = (OctreeTriangle *)((int)triangles + triangle_index * 24);
  triangle->first_vertex = first_vertex;
  triangle->second_vertex = second_vertex;
  triangle->third_vertex = third_vertex;
}

char *Octree::SetTriangleNormal(int triangle_index, Vec3 *normal) {
  OctreeTriangle *triangle;

  triangle = (OctreeTriangle *)((int)triangles + triangle_index * 24);
  triangle->normal.Copy2(normal);
  triangle->normal.x >>= 3;
  triangle->normal.y >>= 3;
  triangle->normal.z >>= 3;
  return (char *)triangle->normal.Normalize();
}

void Octree::SetVertex(int vertex_index, AnyData *x, AnyData *y, int z) {
  Vertex3 vertex;

  vertex.angle_x = x;
  vertex.angle_x_2 = y;
  vertex.z = z;
  vertices->offset[vertex_index].Copy2((Vec3 *)&vertex);
}

BoundingBox *BoundingBox_Create(BoundingBox *box, AnyData *min_x, AnyData *min_y, AnyData *min_z, AnyData *max_x,
                                AnyData *max_y, AnyData *max_z) {
  if (box == NULL) {
    box = (BoundingBox *)operator new(120);
    if (box == NULL) {
      box = NULL;
      return box;
    }
  }
  ((VoidFunction)Array_Construct)((int)box, (int)&box->min_x, 12, (int)Vec3_Create);
  box->max_x = max_x;
  box->max_y = max_y;
  box->max_z = (Model *)max_z;
  box->min_x = (int)min_x;
  box->min_y = min_y;
  box->min_z = min_z;
  box->BuildCorners();
  return box;
}

BoundingBox *BoundingBox::Assign(BoundingBox *source) {
  min_x = source->min_x;
  min_y = source->min_y;
  min_z = source->min_z;
  max_x = source->max_x;
  max_y = source->max_y;
  max_z = source->max_z;
  BuildCorners();
  return this;
}

void BoundingBox::BuildCorners() {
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

  max_y = this->max_y;
  min_z = this->min_z;
  *corner = (int)min_x;
  corner[1] = (int)max_y;
  corner[2] = (int)min_z;
  ((Vec3 *)this)->Copy2((Vec3 *)corner);
  min_y_1 = min_y;
  min_z_1 = this->min_z;
  *corner = (int)min_x;
  corner[1] = (int)min_y_1;
  corner[2] = (int)min_z_1;
  link.Copy2((Vec3 *)corner);
  min_y_2 = min_y;
  min_z_2 = this->min_z;
  *corner = (int)max_x;
  corner[1] = (int)min_y_2;
  corner[2] = (int)min_z_2;
  offset.Copy2((Vec3 *)corner);
  max_y_3 = this->max_y;
  min_z_3 = this->min_z;
  *corner = (int)max_x;
  corner[1] = (int)max_y_3;
  corner[2] = (int)min_z_3;
  offset_2.Copy2((Vec3 *)corner);
  max_y_4 = this->max_y;
  max_z_4 = (AnyData *)max_z;
  *corner = (int)min_x;
  corner[1] = (int)max_y_4;
  corner[2] = (int)max_z_4;
  offset_3.Copy2((Vec3 *)corner);
  min_y_5 = min_y;
  max_z_5 = (AnyData *)max_z;
  *corner = (int)min_x;
  corner[1] = (int)min_y_5;
  corner[2] = (int)max_z_5;
  offset_4.Copy2((Vec3 *)corner);
  min_y_6 = min_y;
  max_z_6 = (AnyData *)max_z;
  *corner = (int)max_x;
  corner[1] = (int)min_y_6;
  corner[2] = (int)max_z_6;
  offset_5.Copy2((Vec3 *)corner);
  max_y_7 = this->max_y;
  max_z_7 = (AnyData *)max_z;
  *corner = (int)max_x;
  corner[1] = (int)max_y_7;
  corner[2] = (int)max_z_7;
  offset_6.Copy2((Vec3 *)corner);
}

void BoundingBox::Set(AnyData *min_x, AnyData *min_y, AnyData *min_z, AnyData *max_x, AnyData *max_y, AnyData *max_z) {
  this->min_x = (int)min_x;
  this->min_y = min_y;
  this->min_z = min_z;
  this->max_x = max_x;
  this->max_y = max_y;
  this->max_z = (Model *)max_z;
  BuildCorners();
}

void BoundingBox::Destroy(int should_free) {
  Quad *result;

  result = (Quad *)Array_Destruct((int)&offset_6, (int)this - 12, -12, (int)PointSlot_Destroy);
  if (should_free != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Area_AddCollisionEdges(Area2 *area) {
  int index;
  short count;
  Vec3 *points;
  int next;
  Vec3 *points_again;

  if (area->count > 1) {
    index = 0;
    while (area->count - 1 > index) {
      next = index + 1;
      points_again = area->points;
      GetApp()->game->level->collision->DrawDebugLine(&points_again[index], &points_again[next], 0);
      index = next;
    }
    count = area->count;
    points = area->points;
    GetApp()->game->level->collision->DrawDebugLine(&points[count - 1], points, 0);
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
  MatrixGroup *planes;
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
      GET_POSITION(entry2->entity, (Vec3 *)position);
      ((Vec3 *)bounds)->Copy2((Vec3 *)position);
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
        planes = GetApp()->game->engine->camera->projection;
        do {
          distance = Plane_DistanceToPoint((Plane *)&((S3797 *)((int)planes + 0))[plane + 2], (Point8 *)bounds);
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
                entity_object->Render();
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

BoxPair *BoxPair_Create(BoxPair *pair) {
  if (pair == NULL) {
    pair = (BoxPair *)operator new(244);
    if (pair == NULL) {
      pair = NULL;
      return pair;
    }
  }
  Array_Construct((int)pair, (int)&pair->min_x, 12, (int)Vec3_Create);
  Array_Construct((int)pair + 120, (int)pair + 216, 12, (int)Vec3_Create);
  return pair;
}

void BoxPair_Destroy(BoundingBox *pair, int should_free) {
  Quad *result;

  ((BoundingBox *)((int)pair + 120))->Destroy(0);
  pair->Destroy(0);
  if (should_free != 0) {
    operator delete((void *)(int)pair);
    return;
  }
  return;
}

int TriggerZone::ContainsPoint(Vec3 *point) {
  if (point->x >= min_x && point->x <= (int)right && point->y >= min_y && point->y <= (int)facing &&
      point->z >= (int)position && point->z <= is_solid) {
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
  offset.Subtract(&first_point, &second_point);
  offset.y = 0;
  reach = (first_radius >> 16) + (second_radius >> 16);
  if (reach * reach >= offset.z * offset.z + (offset.y * offset.y + offset.x * offset.x)) {
    return 1;
  }
  return 0;
}

void Collision_UpdateEntityBox(int object) {
  GetApp()->game->level->collision->DrawDebugShape((Vec3 *)(object + 4404), (Vec3 *)(object + 4416));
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
  GET_POSITION(self, &end);
  Entity_GetFacing(&side, (Entity *)entity);
  facing_x = *(int *)AT(int, entity, 108);
  facing_z = AT(int, AT(int, entity, 108), 8);
  direction.Subtract(&end, &start);
  direction.Normalize();
  end.x += ((end.x - start.x) * 16 >> 10) * 64;
  end.z += ((end.z - start.z) * 16 >> 10) * 64;
  trace->unknown_40 = 0;
  switch (height_kind) {
  case 3:
    side_dot = (int)side.Dot(&direction);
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
    other_dot = (int)side.Dot(&direction);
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
  trace->collision_world->TraceMovement(&start, &end, (Entity *)entity, NULL);
}

RayHit::RayHit() {}

Segment::Segment(Vec3 *start, Vec3 *end) {
  Vec3 *end_slot;

  end_slot = &unknown_c;
  ((Vec3 *)this)->Copy2(start);
  end_slot->Copy2(end);
}
