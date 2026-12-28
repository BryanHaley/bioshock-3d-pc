// Position, rotation and scale of anything drawn in 3D.

#include "bioshock.h"

SceneNode::SceneNode() {
  Vec3 vector;
  Vec3 *up;
  Vec3 *right;

  Matrix_Create((Matrix *)((int)this + 4));
  Matrix_Create((Matrix *)((int)this + 108));
  position.z = 0;
  position.y = 0;
  position.x = 0;
  roll = 0;
  pitch = 0;
  yaw = NULL;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0x10000;
  up = &this->up;
  right = &this->right;
  forward.Copy2(&vector);
  vector.x = 0;
  vector.y = 0x10000;
  vector.z = 0;
  up->Copy2(&vector);
  vector.y = 0;
  vector.x = 0x10000;
  vector.z = 0;
  right->Copy2(&vector);
  roll_sin = 0;
  roll_cos = 0x10000;
  yaw_cos = 0x10000;
  pitch_sin = 0;
  pitch_cos = (unsigned int *)0x10000;
  projection = (MatrixGroup *)(Matrix *)new MatrixGroup();
}

SceneNode::SceneNode(int x, int y, int z, int yaw, int pitch, int roll) {
  Vec3 vector;
  Vec3 *up;
  Vec3 *right;

  Matrix_Create((Matrix *)((int)this + 4));
  Matrix_Create((Matrix *)((int)this + 108));
  position.x = x;
  up = &this->up;
  position.y = y;
  position.z = z;
  this->yaw = (SceneNode *)yaw;
  this->pitch = pitch;
  this->roll = roll;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0x10000;
  right = &this->right;
  forward.Copy2(&vector);
  vector.x = 0;
  vector.y = 0x10000;
  vector.z = 0;
  up->Copy2(&vector);
  vector.Cross(&forward, up);
  right->Copy2(&vector);
  ((PlayerCamera *)(int *)this)->SetThreeValues(pitch, yaw, roll);
  projection = (MatrixGroup *)(Matrix *)new MatrixGroup();
  ((CameraNode *)this)->SceneNode::SetRoll(0);
}

SceneNode *SceneNode_CreateWithAngles(SceneNode *node, Vec3 *position, int yaw, int pitch, int roll) {
  Vec3 position_copy;
  Vec3 vector;
  Vec3 *forward;
  Vec3 *up;
  Vec3 *right;

  position_copy.x = position->x;
  position_copy.y = position->y;
  position_copy.z = position->z;
  if (node == NULL) {
    node = (SceneNode *)operator new(220);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  AT(int, node, 0) = (int)SceneNode_methods;
  Matrix_Create((Matrix *)((int)node + 4));
  Matrix_Create((Matrix *)((int)node + 108));
  forward = &node->forward;
  up = &node->up;
  right = &node->right;
  node->position.Copy2(&position_copy);
  node->roll = roll;
  node->yaw = (SceneNode *)yaw;
  node->pitch = pitch;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0x10000;
  forward->Copy2(&vector);
  vector.x = 0;
  vector.y = 0x10000;
  vector.z = 0;
  up->Copy2(&vector);
  vector.Cross(forward, up);
  right->Copy2(&vector);
  node->roll_sin = 0;
  node->roll_cos = 0x10000;
  ((PlayerCamera *)(int *)node)->SetThreeValues(pitch, yaw, roll);
  node->projection = (MatrixGroup *)(Matrix *)new MatrixGroup();
  return node;
}

void BoneNode::AddChild(Children *child) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  child->parent = this;
  needed = children.count + 1;
  if (*(unsigned int *)&children.capacity < needed) {
    new_capacity = children.capacity + children.grow_by;
    children.capacity = new_capacity;
    if (new_capacity < needed) {
      children.capacity = needed;
    }
    children.children = (int)REALLOC(children.children, children.capacity * 4);
  }
  index = children.count;
  children.count = index + 1;
  ((Children **)children.children)[index] = child;
}

void Vec3::GetFacing(NitroSplicer *node) {
  Vec3 *facing;

  facing = node->right;
  x = facing->x;
  y = facing->y;
  z = facing->z;
}

void Vec3::SceneNodeGetPosition(CameraPath *node) {
  Vec3 *cached;

  node->cached = node->unknown_70;
  node->unknown_c8 = node->unknown_80;
  node->unknown_cc = node->unknown_90;
  cached = (Vec3 *)&node->cached;
  x = cached->x;
  y = cached->y;
  z = cached->z;
}

int RendererBase::PartitionByDepth(SortedChild **items, int first, int last) {
  SortedChild *pivot;
  int pivot_depth;
  int low;
  int high;
  SortedChild *high_item;
  SortedChild *low_item;

  pivot = items[first];
  low = first;
  high = last;
  do {
    pivot_depth = pivot->offset.z;
    for (; items[low]->offset.z <= pivot_depth && low < last; low++) {
    }
    for (; items[high]->offset.z > pivot_depth; high--) {
    }
    if (low >= high) {
      continue;
    }
    high_item = items[high];
    low_item = items[low];
    items[low] = high_item;
    items[high] = low_item;
  } while (high > low);
  items[first] = items[high];
  items[high] = pivot;
  return high;
}

int SceneNode_PartitionByOrder(int unused, Items2 **items, int first, int last) {
  Items2 *pivot;
  int pivot_order;
  int low;
  int high;
  Items2 *high_item;
  Items2 *low_item;

  pivot = items[first];
  low = first;
  high = last;
  do {
    pivot_order = pivot->unknown_0->unknown_134;
    for (; items[low]->unknown_0->unknown_134 <= pivot_order && low < last; low++) {
    }
    for (; items[high]->unknown_0->unknown_134 > pivot_order; high--) {
    }
    if (low >= high) {
      continue;
    }
    high_item = items[high];
    low_item = items[low];
    items[low] = high_item;
    items[high] = low_item;
  } while (high > low);
  items[first] = items[high];
  items[high] = pivot;
  return high;
}

int SceneNode::Pitch(CameraNode *angle) {
  Vec3 forward_part;
  Vec3 up_part;
  Vec3 new_forward;

  pitch += (int)angle;
  forward_part.Scale(&forward, (int)((CameraNode *)(0x5a0000 - (int)angle))->FixedSin());
  up_part.Scale(&up, (int)angle->FixedSin());
  new_forward.Add(&forward_part, &up_part);
  forward.Copy2(&new_forward);
  forward.Normalize();
  forward_part.Cross(&forward, &right);
  up_part.Scale(&forward_part, -65536);
  up.Copy2(&up_part);
}

void SceneNode_PitchByAngle(Node *node, int angle) {
  Quaternion rotation;
  Quaternion forward;
  Quaternion result;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int temporary[1];
    Vec3 up;
  } together;
  auto &temporary = together.temporary;
  auto &up = together.up;
#else
  Vec3 up;
  int temporary[1];
#endif
  Quaternion product;
  int total_angle;
  signed char is_in_range;
  Node *moved_node;

  rotation.w = 0x10000;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  result.z = 0;
  result.y = 0;
  result.x = 0;
  result.w = 0x10000;
  forward.w = 0x10000;
  forward.x = 0;
  forward.y = 0;
  forward.z = 0;
  total_angle = node->total_angle + angle;
  is_in_range = total_angle <= 0x1000000;
  if (total_angle >= 0x1000000) {
    is_in_range = total_angle - 0x1000000 <= 0x670000;
  }
  node->total_angle = total_angle;
  if (!is_in_range) {
    node->total_angle = total_angle - 0x1680000;
  }
  rotation.FromAxisAngle(angle, &node->offset_4);
  forward.x = node->offset_2.x;
  forward.y = node->offset_2.y;
  forward.z = node->offset_2.z;
  forward.w = 0;
  ((Quaternion *)temporary)->Multiply(&rotation, &forward);
  result.Copy((Quaternion *)temporary);
  ((Quaternion *)temporary)->Conjugate(&rotation);
  product.Multiply(&result, (Quaternion *)temporary);
  result.Copy(&product);
  result.Normalize();
  node->offset_2.x = result.x;
  node->offset_2.y = result.y;
  node->offset_2.z = result.z;
  node->offset_2.Normalize();
  up.Cross(&node->offset_4, &node->offset_2);
  node->offset_3.Copy2(&up);
  node->offset_3.Normalize();
  moved_node = node;
  VCALL(moved_node, 24)(moved_node, 0);
}

void RendererBase::RenderNode() {
  RendererBase *self;
  RendererBase *self_again;

  if (unknown_44 == 6) {
    SortChildren(0);
    *(short *)&unknown_44 = 0;
  }
  Renderer_SetShadeMode(0, 1);
  self = this;
  self->DrawOpaqueMeshes();
  self_again = this;
  self_again->DrawBlendedMeshes();
  *(short *)&unknown_44 = unknown_44 + 1;
}

void RendererBase::ResetState() {
  RendererBase *first_self;
  RendererBase *second_self;
  RendererBase *third_self;
  RendererBase *fourth_self;
  RendererBase *fifth_self;

  first_self = this;
  first_self->SetBlendMode(0);
  second_self = this;
  second_self->SetLighting(0);
  third_self = this;
  third_self->SetDepthWrite(0);
  fourth_self = this;
  fourth_self->SetNormals(1);
  fifth_self = this;
  fifth_self->SetVertices(0);
  (*(Vec3 *)&offset).z = -1;
}

int SceneNode::Roll(CameraNode *angle) {
  Vec3 right_part;
  Vec3 up_part;
  Vec3 new_right;

  roll += (int)angle;
  right_part.Scale(&right, (int)((CameraNode *)(0x5a0000 - (int)angle))->FixedSin());
  up_part.Scale(&up, (int)angle->FixedSin());
  new_right.Add(&right_part, &up_part);
  right.Copy2(&new_right);
  right.Normalize();
  right_part.Cross(&forward, &right);
  up_part.Scale(&right_part, -65536);
  up.Copy2(&up_part);
}

void SceneNode::SetAngles(SceneNode *yaw, int pitch, int roll) {
  SceneNode *wrapped_yaw;
  int roll_sin;
  int yaw_sin;
  int pitch_sin_small;
  int yaw_sin_small;
  int roll_sin_small;
  int pitch_cos_small;
  int sin_sin;
  int yaw_cos_small;
  int roll_cos_small;
  int cos_sin;
  Vec3 *forward;

  wrapped_yaw = this;
  if ((int)yaw >= 0x1680000) {
    wrapped_yaw = (CameraNode *)((int)yaw - 0x1680000);
  }
  this->yaw = yaw;
  this->pitch = pitch;
  this->roll = roll;
  if ((int)yaw >= 0x1680000) {
    this->yaw = wrapped_yaw;
  }
  if ((int)this->yaw < 0) {
    this->yaw = (CameraNode *)((int)this->yaw + 0x1680000);
  }
  if (pitch >= 0x1680000) {
    this->pitch = pitch - 0x1680000;
  }
  if (this->pitch < 0) {
    this->pitch += 0x1680000;
  }
  if (roll >= 0x1680000) {
    this->roll = roll - 0x1680000;
  }
  if (this->roll < 0) {
    this->roll += 0x1680000;
  }
  pitch_cos = ((CameraNode *)this->pitch)->FixedCos();
  pitch_sin = (int)((CameraNode *)this->pitch)->FixedSin();
  yaw_cos = (int)this->yaw->FixedCos();
  this->yaw_sin = (int)this->yaw->FixedSin();
  roll_cos = (int)((CameraNode *)this->roll)->FixedCos();
  roll_sin = (int)((CameraNode *)this->roll)->FixedSin();
  this->roll_sin = roll_sin;
  yaw_sin = this->yaw_sin;
  pitch_sin_small = pitch_sin >> 6;
  yaw_sin_small = yaw_sin >> 6;
  roll_sin_small = roll_sin >> 6;
  pitch_cos_small = (int)pitch_cos >> 6;
  sin_sin = (pitch_sin_small * yaw_sin_small >> 10) * 64 >> 6;
  yaw_cos_small = yaw_cos >> 6;
  roll_cos_small = roll_cos >> 6;
  right.x = -((yaw_cos_small * roll_cos_small >> 10) * 64);
  right.z = yaw_sin;
  right.y = -((yaw_cos_small * roll_sin_small >> 10) * 64);
  up.x = (sin_sin * roll_cos_small >> 10) * 64 - (pitch_cos_small * roll_sin_small >> 10) * 64;
  up.y = ((sin_sin * roll_sin_small >> 10) + (pitch_cos_small * roll_cos_small >> 10)) * 64;
  up.z = (pitch_sin_small * yaw_cos_small >> 10) * 64;
  cos_sin = (pitch_cos_small * yaw_sin_small >> 10) * 64 >> 6;
  this->forward.y = (cos_sin * roll_sin_small >> 10) * 64 - (pitch_sin_small * roll_cos_small >> 10) * 64;
  forward = &this->forward;
  forward->x = ((cos_sin * roll_cos_small >> 10) + (pitch_sin_small * roll_sin_small >> 10)) * 64;
  forward->z = (pitch_cos_small * yaw_cos_small >> 10) * 64;
}

void SceneNode::SetPitch(int angle) {
  int pitch_sin;
  int sin_small;
  int yaw_sin_small;
  int sin_sin;
  int cos_small;
  int roll_cos_small;
  int cos_sin;
  int roll_sin_small;
  int yaw_cos_small;
  Vec3 *forward;

  pitch = angle;
  if (angle >= 0x1680000) {
    pitch = angle - 0x1680000;
  }
  if (pitch < 0) {
    pitch += 0x1680000;
  }
  pitch_cos = ((CameraNode *)pitch)->FixedCos();
  pitch_sin = (int)((CameraNode *)pitch)->FixedSin();
  this->pitch_sin = pitch_sin;
  sin_small = pitch_sin >> 6;
  yaw_sin_small = yaw_sin >> 6;
  sin_sin = (sin_small * yaw_sin_small >> 10) * 64 >> 6;
  cos_small = (int)pitch_cos >> 6;
  roll_cos_small = roll_cos >> 6;
  cos_sin = (cos_small * yaw_sin_small >> 10) * 64 >> 6;
  roll_sin_small = roll_sin >> 6;
  up.x = (sin_sin * roll_cos_small >> 10) * 64 - (cos_small * roll_sin_small >> 10) * 64;
  up.y = ((sin_sin * roll_sin_small >> 10) + (cos_small * roll_cos_small >> 10)) * 64;
  yaw_cos_small = yaw_cos >> 6;
  up.z = (sin_small * yaw_cos_small >> 10) * 64;
  this->forward.y = (cos_sin * roll_sin_small >> 10) * 64 - (sin_small * roll_cos_small >> 10) * 64;
  forward = &this->forward;
  forward->x = ((sin_small * roll_sin_small >> 10) + (cos_sin * roll_cos_small >> 10)) * 64;
  forward->z = (cos_small * yaw_cos_small >> 10) * 64;
}

void SceneNode::SetRoll(int angle) {
  int roll_sin;
  int yaw_cos_small;
  int roll_cos_small;
  int roll_sin_small;
  int yaw_sin;
  int pitch_sin_small;
  int sin_sin;
  int pitch_cos_small;
  Vec3 *up;

  roll = angle;
  if (angle >= 0x1680000) {
    roll = angle - 0x1680000;
  }
  if (roll < 0) {
    roll += 0x1680000;
  }
  roll_cos = (int)((CameraNode *)roll)->FixedCos();
  roll_sin = (int)((CameraNode *)roll)->FixedSin();
  this->roll_sin = roll_sin;
  yaw_cos_small = yaw_cos >> 6;
  roll_cos_small = roll_cos >> 6;
  right.x = -((yaw_cos_small * roll_cos_small >> 10) * 64);
  roll_sin_small = roll_sin >> 6;
  right.y = -((yaw_cos_small * roll_sin_small >> 10) * 64);
  yaw_sin = this->yaw_sin;
  right.z = yaw_sin;
  pitch_sin_small = pitch_sin >> 6;
  sin_sin = (pitch_sin_small * (yaw_sin >> 6) >> 10) * 64 >> 6;
  pitch_cos_small = (int)pitch_cos >> 6;
  this->up.y = ((sin_sin * roll_sin_small >> 10) + (pitch_cos_small * roll_cos_small >> 10)) * 64;
  up = &this->up;
  up->x = (sin_sin * roll_cos_small >> 10) * 64 - (pitch_cos_small * roll_sin_small >> 10) * 64;
  up->z = (pitch_sin_small * yaw_cos_small >> 10) * 64;
}

void SceneNode_SetRollAngle(Node *node, CameraNode *angle) {
  int cos_yaw;
  int sin_yaw;
  int cos_pitch;
  int sin_pitch;
  int cos_roll;
  int sin_roll;
  int pitch_cos_part;
  int roll_cos_part;
  int roll_sin_part;
  int yaw_sin_part;
  int pitch_sin_part;
  int yaw_cos_part;
  int sin_product;
  int cos_product;
  UpVector *up_vector;

  node->camera_node_3 = angle;
  if ((int)angle >= 0x1680000) {
    node->camera_node_3 = (CameraNode *)((int)angle - 0x1680000);
  }
  if ((int)node->camera_node_3 < 0) {
    node->camera_node_3 = (CameraNode *)((int)node->camera_node_3 + 0x1680000);
  }
  cos_yaw = (int)node->camera_node_2->FixedCos();
  sin_yaw = (int)node->camera_node_2->FixedSin();
  cos_pitch = (int)node->camera_node->FixedCos();
  sin_pitch = (int)node->camera_node->FixedSin();
  cos_roll = (int)node->camera_node_3->FixedCos();
  sin_roll = (int)node->camera_node_3->FixedSin();
  pitch_cos_part = cos_pitch >> 6;
  roll_cos_part = cos_roll >> 6;
  node->offset_4.y = (pitch_cos_part * roll_cos_part >> 10) * 64;
  roll_sin_part = sin_roll >> 6;
  node->offset_4.z = (pitch_cos_part * roll_sin_part >> 10) * 64;
  node->unknown_dc = -sin_pitch;
  yaw_sin_part = sin_yaw >> 6;
  pitch_sin_part = sin_pitch >> 6;
  yaw_cos_part = cos_yaw >> 6;
  sin_product = (yaw_sin_part * pitch_sin_part >> 10) * 64 >> 6;
  node->unknown_e0 = (sin_product * roll_cos_part >> 10) * 64 - (yaw_cos_part * roll_sin_part >> 10) * 64;
  node->unknown_e4 = ((sin_product * roll_sin_part >> 10) + (yaw_cos_part * roll_cos_part >> 10)) * 64;
  cos_product = (yaw_cos_part * pitch_sin_part >> 10) * 64 >> 6;
  node->unknown_e8 = (yaw_sin_part * pitch_cos_part >> 10) * 64;
  node->offset_3.z = (cos_product * roll_sin_part >> 10) * 64 - (yaw_sin_part * roll_cos_part >> 10) * 64;
  up_vector = (UpVector *)&node->offset_3.y;
  up_vector->unknown_0 = ((cos_product * roll_cos_part >> 10) + (yaw_sin_part * roll_sin_part >> 10)) * 64;
  up_vector->unknown_8 = (yaw_cos_part * pitch_cos_part >> 10) * 64;
}

void Model::SetTranslation(Vec3 *translation) {
  Vec3 copy;

  copy.x = translation->x;
  copy.y = translation->y;
  copy.z = translation->z;
  ((Vec3 *)((int)this + 68))->Copy2(&copy);
}

void SceneNode::SetYaw(CameraNode *angle) {
  int yaw_sin;
  int yaw_cos_small;
  int roll_cos_small;
  int roll_sin_small;
  int pitch_cos_small;
  int cos_sin;
  int pitch_sin_small;
  Vec3 *forward;

  yaw = angle;
  if ((int)angle >= 0x1680000) {
    yaw = (CameraNode *)((int)angle - 0x1680000);
  }
  if ((int)yaw < 0) {
    yaw = (CameraNode *)((int)yaw + 0x1680000);
  }
  yaw_cos = (int)yaw->FixedCos();
  yaw_sin = (int)yaw->FixedSin();
  this->yaw_sin = yaw_sin;
  yaw_cos_small = yaw_cos >> 6;
  roll_cos_small = roll_cos >> 6;
  right.x = -((yaw_cos_small * roll_cos_small >> 10) * 64);
  right.z = yaw_sin;
  roll_sin_small = roll_sin >> 6;
  right.y = -((yaw_cos_small * roll_sin_small >> 10) * 64);
  pitch_cos_small = (int)pitch_cos >> 6;
  cos_sin = (pitch_cos_small * (yaw_sin >> 6) >> 10) * 64 >> 6;
  pitch_sin_small = pitch_sin >> 6;
  forward = &this->forward;
  forward->x = ((cos_sin * roll_cos_small >> 10) + (pitch_sin_small * roll_sin_small >> 10)) * 64;
  forward->y = (cos_sin * roll_sin_small >> 10) * 64 - (pitch_sin_small * roll_cos_small >> 10) * 64;
  forward->z = (pitch_cos_small * yaw_cos_small >> 10) * 64;
}

void RendererBase::SortByDepth(SortedChild **items, int first, int last) {
  int low;
  int pivot;

  low = first;
  while (low < last) {
    pivot = PartitionByDepth(items, low, last);
    SortByDepth(items, low, pivot - 1);
    low = pivot + 1;
  }
}

void SceneNode_SortByOrder(int unused, Items2 **items, int first, int last) {
  int low;
  int pivot;

  low = first;
  while (low < last) {
    pivot = SceneNode_PartitionByOrder(unused, items, low, last);
    SceneNode_SortByOrder(unused, items, low, pivot - 1);
    low = pivot + 1;
  }
}

void RendererBase::SortChildren(int skip_second_list) {
  TransformedPoint position;
  Matrix *matrix;
  unsigned int i;
  unsigned int j;

  matrix = (Matrix *)((int)engine->camera + 4);
  for (i = 0; unknown_48.unknown_14.opaque_mesh_count > i; i++) {
    ((Matrix *)&position)->TransformDepthPoint(matrix, (Vec3 *)(blended_draw_entries[i]->mesh + 260));
    blended_draw_entries[i]->view_position.Copy2((Vec3 *)&position);
  }
  SortByDepth((SortedChild **)blended_draw_entries, 0, *(int *)&unknown_48.unknown_14.opaque_mesh_count - 1);
  if (skip_second_list == 0) {
    for (j = 0; string_array_2.opaque_mesh_count > j; j++) {
      ((Matrix *)&position)->TransformDepthPoint(matrix, (Vec3 *)(opaque_draw_entries[j]->mesh + 260));
      opaque_draw_entries[j]->view_position.Copy2((Vec3 *)&position);
    }
    SortByDepth((SortedChild **)opaque_draw_entries, 0, *(int *)&string_array_2.opaque_mesh_count - 1);
  }
}

void SceneNode_TurnRoll(Node *node, int angle) {
  Quaternion rotation;
  Quaternion side;
  Quaternion result;
  Quaternion product;
  Quaternion rotated;
  int wrapped_angle;
  signed char is_in_range;
  Node *moved_node;

  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  rotation.w = 0x10000;
  side.x = 0;
  side.y = 0;
  side.z = 0;
  side.w = 0x10000;
  result.x = 0;
  result.y = 0;
  result.z = 0;
  result.w = 0x10000;
  is_in_range = angle <= 0x1000000;
  wrapped_angle = 0;
  if (angle >= 0x1000000) {
    is_in_range = angle - 0x1000000 <= 0x670000;
    if (angle - 0x1000000 > 0x670000) {
      wrapped_angle = angle - 0x1680000;
      is_in_range = angle - 0x1000000 <= 0x670000;
    }
  }
  node->angle = angle;
  if (!is_in_range) {
    node->angle = wrapped_angle;
  }
  rotation.FromAxisAngle(angle, &node->offset_2);
  side.x = node->offset_4.x;
  side.y = node->offset_4.y;
  side.z = node->offset_4.z;
  side.w = 0x10000;
  product.Multiply(&rotation, &side);
  result.Copy(&product);
  product.Conjugate(&rotation);
  rotated.Multiply(&result, &product);
  result.Copy(&rotated);
  node->offset_4.x = result.x;
  node->offset_4.y = result.y;
  node->offset_4.z = result.z;
  moved_node = node;
  VCALL(moved_node, 24)(moved_node, 0);
}

int SceneNode::Yaw(CameraNode *angle) {
  Vec3 forward_part;
  Vec3 right_part;
  Vec3 new_forward;
  int right_y;
  int forward_y;
  int right_z;
  int forward_z;

  yaw = (CameraNode *)((int)yaw + (int)angle);
  forward_part.Scale(&forward, (int)((CameraNode *)(0x5a0000 - (int)angle))->FixedSin());
  right_part.Scale(&right, (int)angle->FixedSin());
  right_y = right_part.y;
  forward_y = forward_part.y;
  right_z = right_part.z;
  forward_z = forward_part.z;
  new_forward.x = forward_part.x - right_part.x;
  new_forward.y = forward_y - right_y;
  new_forward.z = forward_z - right_z;
  forward.Copy2(&new_forward);
  forward.Normalize();
  forward_part.Cross(&forward, &up);
  right.Copy2(&forward_part);
}

SceneNode::~SceneNode() {
  MatrixGroup *projection;

  projection = this->projection;
  if (projection != NULL) {
    Array_Destruct((int)&(*(BoundingBox *)&projection->vector_5.sin_x).range_step, (int)&projection->unknown_0.last_row,
                   -32, (int)MatrixSlot_Destroy);
    Matrix_Destroy((Matrix *)projection, 0);
    operator delete((void *)(int)projection);
  }
  Matrix_Destroy((Matrix *)((int)this + 108), 0);
  Matrix_Destroy((Matrix *)((int)this + 4), 0);
}

BoneNode *BoneNode_Create(BoneNode *node, int bone_id, String *name) {
  int name_copy;
  Vec3 vector;
  Vec3 *position;
  Vec3 *rotation;
  Vec3 *scale;
  int old_text;

  String_CopyConstruct((String *)&name_copy, name);
  if (node == NULL) {
    node = (BoneNode *)operator new(136);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  AT(int, node, 0) = (int)BoneNode_methods;
  Matrix_Create((Matrix *)((int)node + 4));
  position = (Vec3 *)&node->position;
  rotation = &node->rotation;
  scale = (Vec3 *)&node->scale_x;
  *(short *)&node->bone_id = bone_id;
  BoneList_Create(&node->children);
  String_CopyConstruct(&node->name, (String *)&name_copy);
  node->parent = 0;
  ((Matrix *)((int)node + 4))->SetIdentity();
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  position->Copy2(&vector);
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  rotation->Copy2(&vector);
  vector.x = 0x10000;
  vector.y = 0x10000;
  vector.z = 0x10000;
  scale->Copy2(&vector);
  old_text = name_copy;
  FREE(old_text);
  return node;
}

BoneNode::BoneNode() {
  Vec3 vector;
  Vec3 *position;
  Vec3 *rotation;
  Vec3 *scale;

  Matrix_Create((Matrix *)((int)this + 4));
  position = (Vec3 *)&this->position;
  rotation = &this->rotation;
  scale = (Vec3 *)&scale_x;
  BoneList_Create(&children);
  (*(String *)&name.data).data = NULL;
  parent = 0;
  ((Matrix *)((int)this + 4))->SetIdentity();
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  position->Copy2(&vector);
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  rotation->Copy2(&vector);
  vector.x = 0x10000;
  vector.y = 0x10000;
  vector.z = 0x10000;
  scale->Copy2(&vector);
}

int BoneNode_GetParent(Node *node) { return Skeleton_GetRootBone((int)node->unknown_90); }

BoneNode::~BoneNode() {
  unsigned int i;
  Slot9 *slot;
  int *methods;
  int destructor_offset;
  Slot9 *clear_slot;

  for (i = 0; *(unsigned int *)&children.count > i; i++) {
    slot = (Slot9 *)(children.children + i * 4);
    if (slot->unknown_0 != NULL) {
      methods = slot->unknown_0->unknown_0;
      destructor_offset = *methods;
      METHOD(METHOD_ADDRESS(destructor_offset, methods))(slot->unknown_0, 1);
    }
    clear_slot = (Slot9 *)(children.children + i * 4);
    clear_slot->unknown_0 = NULL;
  }
  children.count = 0;
  parent = 0;
  String_Destroy(&name, 0);
  children.Destroy(0);
  Matrix_Destroy((Matrix *)((int)this + 4), 0);
}

OrientedNode *OrientedNode_Create(OrientedNode *node, Vec3 *position, Rotation2 *rotation) {
  Quaternion rotation_copy;
  Vec3 position_copy;

  position_copy.x = position->x;
  position_copy.y = position->y;
  position_copy.z = position->z;
  rotation_copy.x = rotation->unknown_0;
  rotation_copy.y = rotation->unknown_4;
  rotation_copy.z = rotation->unknown_8;
  rotation_copy.w = rotation->unknown_c;
  if (node == NULL) {
    node = (OrientedNode *)operator new(244);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  CONSTRUCT(node, SceneNode, ());
  AT(int, node, 0) = (int)OrientedNode_methods;
  node->rotation.x = 0;
  node->rotation.y = 0;
  node->rotation.z = 0;
  node->rotation.w = 0x10000;
  node->position.Copy2(&position_copy);
  node->rotation.Copy(&rotation_copy);
  return node;
}

OrientedNode::OrientedNode() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int rotation[1];
    Vec3 vector;
  } together;
  auto &rotation = together.rotation;
  auto &vector = together.vector;
#else
  Vec3 vector;
  int rotation[1];
#endif
  Quaternion *node_rotation;

  this->rotation.x = 0;
  this->rotation.y = 0;
  this->rotation.z = 0;
  this->rotation.w = 0x10000;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  node_rotation = &this->rotation;
  position.Copy2(&vector);
  Quaternion_Create((Quaternion *)rotation, 0, 0, 0x10000, 0x10000);
  node_rotation->Copy((Quaternion *)rotation);
  vector.x = 0;
  vector.y = 0;
  vector.z = 0x10000;
  forward.Copy2(&vector);
  vector.x = 0;
  vector.y = 0x10000;
  vector.z = 0;
  up.Copy2(&vector);
  vector.y = 0;
  vector.x = 0x10000;
  vector.z = 0;
  right.Copy2(&vector);
  unknown_e0 = 1024;
}

OrientedNode *OrientedNode_CreateWithAngles(OrientedNode *node, Vec3 *position, int angle_x, int angle_y, int angle_z) {
  Vec3 position_copy;
  int *rotation_w;

  position_copy.x = position->x;
  position_copy.y = position->y;
  position_copy.z = position->z;
  if (node == NULL) {
    node = (OrientedNode *)operator new(244);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  CONSTRUCT(node, SceneNode, ());
  AT(int, node, 0) = (int)OrientedNode_methods;
  node->rotation.x = 0;
  node->rotation.y = 0;
  rotation_w = &node->rotation.w;
  *rotation_w = 0x10000;
  node->rotation.z = 0;
  node->position.Copy2(&position_copy);
  node->rotation.w = 0;
  node->rotation.z = angle_z;
  node->rotation.x = angle_x;
  node->rotation.y = angle_y;
  return node;
}

void Node_AttachTo(Node *node, int *parent) {
  int position[3];
  int *parent_object;

  node->parent = parent;
  parent_object = parent;
  GET_POSITION(parent_object, (Vec3 *)position);
  node->offset.Copy2((Vec3 *)position);
}
