// Position, rotation and scale of anything drawn in 3D.

#include "bioshock.h"

SceneNode *SceneNode_Create(SceneNode *node) {
  Vec3 vector;
  Vec3 *up;
  Vec3 *right;

  if (node == NULL) {
    node = (SceneNode *)operator_new(220);
    if (node == NULL) {
      node = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    node->methods = (int)SceneNode_methods;
    ((void (*)())Matrix_Create)((Matrix *)((int)node + 4));
    ((void (*)())Matrix_Create)((Matrix *)((int)node + 108));
    node->position.z = 0;
    node->position.y = 0;
    node->position.x = 0;
    node->roll = 0;
    node->pitch = 0;
    node->yaw = 0;
    vector.x = 0;
    vector.y = 0;
    vector.z = 0x10000;
    up = &node->up;
    right = &node->right;
    ((void (*)())Vec3_Copy)(&node->forward, &vector);
    vector.x = 0;
    vector.y = 0x10000;
    vector.z = 0;
    ((void (*)())Vec3_Copy)(up, &vector);
    vector.y = 0;
    vector.x = 0x10000;
    vector.z = 0;
    ((void (*)())Vec3_Copy)(right, &vector);
    node->roll_sin = 0;
    node->roll_cos = 0x10000;
    node->yaw_cos = 0x10000;
    node->pitch_sin = 0;
    node->pitch_cos = 0x10000;
    node->projection = (Matrix *)MatrixGroup_Create(NULL);
  }
  return node;
}

SceneNode *SceneNode_CreateAtPoint(SceneNode *node, int x, int y, int z, int yaw, int pitch, int roll) {
  Vec3 vector;
  Vec3 *up;
  Vec3 *right;

  if (node == NULL) {
    node = (SceneNode *)operator_new(220);
    if (node == NULL) {
      node = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    node->methods = (int)SceneNode_methods;
    ((void (*)())Matrix_Create)((Matrix *)((int)node + 4));
    ((void (*)())Matrix_Create)((Matrix *)((int)node + 108));
    node->position.x = x;
    up = &node->up;
    node->position.y = y;
    node->position.z = z;
    node->yaw = yaw;
    node->pitch = pitch;
    node->roll = roll;
    vector.x = 0;
    vector.y = 0;
    vector.z = 0x10000;
    right = &node->right;
    ((void (*)())Vec3_Copy)(&node->forward, &vector);
    vector.x = 0;
    vector.y = 0x10000;
    vector.z = 0;
    ((void (*)())Vec3_Copy)(up, &vector);
    Vec3_Cross(&vector, &node->forward, up);
    ((void (*)())Vec3_Copy)(right, &vector);
    ((void (*)())SetThreeValues)((int *)node, pitch, yaw, roll);
    node->projection = (Matrix *)MatrixGroup_Create(NULL);
    SceneNode_SetRoll((CameraNode *)node, 0);
  }
  return node;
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
    node = (SceneNode *)operator_new(220);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  node->methods = (int)SceneNode_methods;
  ((void (*)())Matrix_Create)((Matrix *)((int)node + 4));
  ((void (*)())Matrix_Create)((Matrix *)((int)node + 108));
  forward = &node->forward;
  up = &node->up;
  right = &node->right;
  ((void (*)())Vec3_Copy)(&node->position, &position_copy);
  node->roll = roll;
  node->yaw = yaw;
  node->pitch = pitch;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0x10000;
  ((void (*)())Vec3_Copy)(forward, &vector);
  vector.x = 0;
  vector.y = 0x10000;
  vector.z = 0;
  ((void (*)())Vec3_Copy)(up, &vector);
  Vec3_Cross(&vector, forward, up);
  ((void (*)())Vec3_Copy)(right, &vector);
  node->roll_sin = 0;
  node->roll_cos = 0x10000;
  ((void (*)())SetThreeValues)((int *)node, pitch, yaw, roll);
  node->projection = (Matrix *)MatrixGroup_Create(NULL);
  return node;
}

void SceneNode_AddChild(Parent *node, Children *child) {
  unsigned int needed;
  unsigned int new_capacity;
  int index;

  child->parent = node;
  needed = node->child_count + 1;
  if (*(unsigned int *)&node->child_capacity < needed) {
    new_capacity = node->child_capacity + node->child_growth;
    node->child_capacity = new_capacity;
    if (new_capacity < needed) {
      node->child_capacity = needed;
    }
    node->children = REALLOC(node->children, node->child_capacity * 4);
  }
  index = node->child_count;
  node->child_count = index + 1;
  node->children[index] = child;
}

void SceneNode_GetFacing(Vec3 *out, Node3 *node) {
  Vec3 *facing;

  facing = node->facing;
  out->x = facing->x;
  out->y = facing->y;
  out->z = facing->z;
}

void SceneNode_GetPosition(Vec3 *position, CameraPath *node) {
  Vec3 *cached;

  node->cached = node->unknown_70;
  node->unknown_c8 = node->unknown_80;
  node->unknown_cc = node->unknown_90;
  cached = (Vec3 *)&node->cached;
  position->x = cached->x;
  position->y = cached->y;
  position->z = cached->z;
}

int SceneNode_PartitionByDepth(SceneNode2 *node, SortedChild **items, int first, int last) {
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

void SceneNode_Pitch(CameraNode *camera, CameraNode *angle) {
  Vec3 forward_part;
  Vec3 up_part;
  Vec3 new_forward;

  camera->pitch += (int)angle;
  Vec3_Scale(&forward_part, &camera->forward, (int)FixedSin((CameraNode *)(0x5a0000 - (int)angle)));
  Vec3_Scale(&up_part, &camera->up, (int)FixedSin(angle));
  Vec3_Add(&new_forward, &forward_part, &up_part);
  Vec3_Copy(&camera->forward, &new_forward);
  Vec3_Normalize(&camera->forward);
  Vec3_Cross(&forward_part, &camera->forward, &camera->right);
  Vec3_Scale(&up_part, &forward_part, -65536);
  Vec3_Copy(&camera->up, &up_part);
}

void SceneNode_PitchByAngle(Node *node, int angle) {
  Quaternion rotation;
  Quaternion forward;
  Quaternion result;
  Vec3 up;
  int temporary[1];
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
  Quaternion_FromAxisAngle(&rotation, angle, &node->offset_4);
  forward.x = node->offset_2.x;
  forward.y = node->offset_2.y;
  forward.z = node->offset_2.z;
  forward.w = 0;
  Quaternion_Multiply((Quaternion *)temporary, &rotation, &forward);
  Quaternion_Copy(&result, (Quaternion *)temporary);
  Quaternion_Conjugate((Quaternion *)temporary, &rotation);
  Quaternion_Multiply(&product, &result, (Quaternion *)temporary);
  Quaternion_Copy(&result, &product);
  Quaternion_Normalize(&result);
  node->offset_2.x = result.x;
  node->offset_2.y = result.y;
  node->offset_2.z = result.z;
  Vec3_Normalize(&node->offset_2);
  Vec3_Cross(&up, &node->offset_4, &node->offset_2);
  Vec3_Copy(&node->offset_3, &up);
  Vec3_Normalize(&node->offset_3);
  moved_node = node;
  VCALL(moved_node, 24)(moved_node, 0);
}

void SceneNode_Render(SceneNode2 *node) {
  SceneNode2 *self;
  SceneNode2 *self_again;

  if (node->unknown_44 == 6) {
    SceneNode_SortChildren(node, 0);
    *(short *)&node->unknown_44 = 0;
  }
  Renderer_SetShadeMode(0, 1);
  self = node;
  VCALL(self, 48)(self);
  self_again = node;
  VCALL(self_again, 52)(self_again);
  *(short *)&node->unknown_44 = node->unknown_44 + 1;
}

void SceneNode_ResetState(Node *node) {
  Node *first_self;
  Node *second_self;
  Node *third_self;
  Node *fourth_self;
  Node *fifth_self;

  first_self = node;
  VCALL(first_self, 96)(first_self, 0);
  second_self = node;
  VCALL(second_self, 80)(second_self, 0);
  third_self = node;
  VCALL(third_self, 76)(third_self, 0);
  fourth_self = node;
  VCALL(fourth_self, 84)(fourth_self, 1);
  fifth_self = node;
  VCALL(fifth_self, 88)(fifth_self, 0);
  node->offset.z = -1;
}

void SceneNode_Roll(CameraNode *camera, CameraNode *angle) {
  Vec3 right_part;
  Vec3 up_part;
  Vec3 new_right;

  camera->roll += (int)angle;
  Vec3_Scale(&right_part, &camera->right, (int)FixedSin((CameraNode *)(0x5a0000 - (int)angle)));
  Vec3_Scale(&up_part, &camera->up, (int)FixedSin(angle));
  Vec3_Add(&new_right, &right_part, &up_part);
  Vec3_Copy(&camera->right, &new_right);
  Vec3_Normalize(&camera->right);
  Vec3_Cross(&right_part, &camera->forward, &camera->right);
  Vec3_Scale(&up_part, &right_part, -65536);
  Vec3_Copy(&camera->up, &up_part);
}

void SceneNode_SetAngles(CameraNode *camera, CameraNode *yaw, int pitch, int roll) {
  CameraNode *wrapped_yaw;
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
  Forward *forward;

  wrapped_yaw = camera;
  if ((int)yaw >= 0x1680000) {
    wrapped_yaw = (CameraNode *)((int)yaw - 0x1680000);
  }
  camera->yaw = yaw;
  camera->pitch = pitch;
  camera->roll = roll;
  if ((int)yaw >= 0x1680000) {
    camera->yaw = wrapped_yaw;
  }
  if ((int)camera->yaw < 0) {
    camera->yaw = (CameraNode *)((int)camera->yaw + 0x1680000);
  }
  if (pitch >= 0x1680000) {
    camera->pitch = pitch - 0x1680000;
  }
  if (camera->pitch < 0) {
    camera->pitch += 0x1680000;
  }
  if (roll >= 0x1680000) {
    camera->roll = roll - 0x1680000;
  }
  if (camera->roll < 0) {
    camera->roll += 0x1680000;
  }
  camera->pitch_cos = FixedCos((CameraNode *)camera->pitch);
  camera->pitch_sin = (int)FixedSin((CameraNode *)camera->pitch);
  camera->yaw_cos = (int)FixedCos(camera->yaw);
  camera->yaw_sin = (int)FixedSin(camera->yaw);
  camera->roll_cos = (int)FixedCos((CameraNode *)camera->roll);
  roll_sin = (int)FixedSin((CameraNode *)camera->roll);
  camera->roll_sin = roll_sin;
  yaw_sin = camera->yaw_sin;
  pitch_sin_small = camera->pitch_sin >> 6;
  yaw_sin_small = yaw_sin >> 6;
  roll_sin_small = roll_sin >> 6;
  pitch_cos_small = (int)camera->pitch_cos >> 6;
  sin_sin = (pitch_sin_small * yaw_sin_small >> 10) * 64 >> 6;
  yaw_cos_small = camera->yaw_cos >> 6;
  roll_cos_small = camera->roll_cos >> 6;
  camera->right.x = -((yaw_cos_small * roll_cos_small >> 10) * 64);
  camera->right.z = yaw_sin;
  camera->right.y = -((yaw_cos_small * roll_sin_small >> 10) * 64);
  camera->up.x = (sin_sin * roll_cos_small >> 10) * 64 - (pitch_cos_small * roll_sin_small >> 10) * 64;
  camera->up.y = ((sin_sin * roll_sin_small >> 10) + (pitch_cos_small * roll_cos_small >> 10)) * 64;
  camera->up.z = (pitch_sin_small * yaw_cos_small >> 10) * 64;
  cos_sin = (pitch_cos_small * yaw_sin_small >> 10) * 64 >> 6;
  camera->forward.y = (cos_sin * roll_sin_small >> 10) * 64 - (pitch_sin_small * roll_cos_small >> 10) * 64;
  forward = (Forward *)&camera->forward;
  forward->unknown_0 = ((cos_sin * roll_cos_small >> 10) + (pitch_sin_small * roll_sin_small >> 10)) * 64;
  forward->unknown_8 = (pitch_cos_small * yaw_cos_small >> 10) * 64;
}

void SceneNode_SetPitch(CameraNode *camera, int angle) {
  int pitch_sin;
  int sin_small;
  int yaw_sin_small;
  int sin_sin;
  int cos_small;
  int roll_cos_small;
  int cos_sin;
  int roll_sin_small;
  int yaw_cos_small;
  Forward *forward;

  camera->pitch = angle;
  if (angle >= 0x1680000) {
    camera->pitch = angle - 0x1680000;
  }
  if (camera->pitch < 0) {
    camera->pitch += 0x1680000;
  }
  camera->pitch_cos = FixedCos((CameraNode *)camera->pitch);
  pitch_sin = (int)FixedSin((CameraNode *)camera->pitch);
  camera->pitch_sin = pitch_sin;
  sin_small = pitch_sin >> 6;
  yaw_sin_small = camera->yaw_sin >> 6;
  sin_sin = (sin_small * yaw_sin_small >> 10) * 64 >> 6;
  cos_small = (int)camera->pitch_cos >> 6;
  roll_cos_small = camera->roll_cos >> 6;
  cos_sin = (cos_small * yaw_sin_small >> 10) * 64 >> 6;
  roll_sin_small = camera->roll_sin >> 6;
  camera->up.x = (sin_sin * roll_cos_small >> 10) * 64 - (cos_small * roll_sin_small >> 10) * 64;
  camera->up.y = ((sin_sin * roll_sin_small >> 10) + (cos_small * roll_cos_small >> 10)) * 64;
  yaw_cos_small = camera->yaw_cos >> 6;
  camera->up.z = (sin_small * yaw_cos_small >> 10) * 64;
  camera->forward.y = (cos_sin * roll_sin_small >> 10) * 64 - (sin_small * roll_cos_small >> 10) * 64;
  forward = (Forward *)&camera->forward;
  forward->unknown_0 = ((sin_small * roll_sin_small >> 10) + (cos_sin * roll_cos_small >> 10)) * 64;
  forward->unknown_8 = (cos_small * yaw_cos_small >> 10) * 64;
}

void SceneNode_SetRoll(CameraNode *camera, int angle) {
  int roll_sin;
  int yaw_cos_small;
  int roll_cos_small;
  int roll_sin_small;
  int yaw_sin;
  int pitch_sin_small;
  int sin_sin;
  int pitch_cos_small;
  Up *up;

  camera->roll = angle;
  if (angle >= 0x1680000) {
    camera->roll = angle - 0x1680000;
  }
  if (camera->roll < 0) {
    camera->roll += 0x1680000;
  }
  camera->roll_cos = (int)FixedCos((CameraNode *)camera->roll);
  roll_sin = (int)FixedSin((CameraNode *)camera->roll);
  camera->roll_sin = roll_sin;
  yaw_cos_small = camera->yaw_cos >> 6;
  roll_cos_small = camera->roll_cos >> 6;
  camera->right.x = -((yaw_cos_small * roll_cos_small >> 10) * 64);
  roll_sin_small = roll_sin >> 6;
  camera->right.y = -((yaw_cos_small * roll_sin_small >> 10) * 64);
  yaw_sin = camera->yaw_sin;
  camera->right.z = yaw_sin;
  pitch_sin_small = camera->pitch_sin >> 6;
  sin_sin = (pitch_sin_small * (yaw_sin >> 6) >> 10) * 64 >> 6;
  pitch_cos_small = (int)camera->pitch_cos >> 6;
  camera->up.y = ((sin_sin * roll_sin_small >> 10) + (pitch_cos_small * roll_cos_small >> 10)) * 64;
  up = (Up *)&camera->up;
  up->unknown_0 = (sin_sin * roll_cos_small >> 10) * 64 - (pitch_cos_small * roll_sin_small >> 10) * 64;
  up->unknown_8 = (pitch_sin_small * yaw_cos_small >> 10) * 64;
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
  cos_yaw = (int)FixedCos(node->camera_node_2);
  sin_yaw = (int)FixedSin(node->camera_node_2);
  cos_pitch = (int)FixedCos(node->camera_node);
  sin_pitch = (int)FixedSin(node->camera_node);
  cos_roll = (int)FixedCos(node->camera_node_3);
  sin_roll = (int)FixedSin(node->camera_node_3);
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

void SceneNode_SetTranslation(int node, Vec3 *translation) {
  Vec3 copy;

  copy.x = translation->x;
  copy.y = translation->y;
  copy.z = translation->z;
  Vec3_Copy((Vec3 *)(node + 68), &copy);
}

void SceneNode_SetYaw(CameraNode *camera, CameraNode *angle) {
  int yaw_sin;
  int yaw_cos_small;
  int roll_cos_small;
  int roll_sin_small;
  int pitch_cos_small;
  int cos_sin;
  int pitch_sin_small;
  Vec3 *forward;

  camera->yaw = angle;
  if ((int)angle >= 0x1680000) {
    camera->yaw = (CameraNode *)((int)angle - 0x1680000);
  }
  if ((int)camera->yaw < 0) {
    camera->yaw = (CameraNode *)((int)camera->yaw + 0x1680000);
  }
  camera->yaw_cos = (int)FixedCos(camera->yaw);
  yaw_sin = (int)FixedSin(camera->yaw);
  camera->yaw_sin = yaw_sin;
  yaw_cos_small = camera->yaw_cos >> 6;
  roll_cos_small = camera->roll_cos >> 6;
  camera->right.x = -((yaw_cos_small * roll_cos_small >> 10) * 64);
  camera->right.z = yaw_sin;
  roll_sin_small = camera->roll_sin >> 6;
  camera->right.y = -((yaw_cos_small * roll_sin_small >> 10) * 64);
  pitch_cos_small = (int)camera->pitch_cos >> 6;
  cos_sin = (pitch_cos_small * (yaw_sin >> 6) >> 10) * 64 >> 6;
  pitch_sin_small = camera->pitch_sin >> 6;
  forward = &camera->forward;
  forward->x = ((cos_sin * roll_cos_small >> 10) + (pitch_sin_small * roll_sin_small >> 10)) * 64;
  forward->y = (cos_sin * roll_sin_small >> 10) * 64 - (pitch_sin_small * roll_cos_small >> 10) * 64;
  forward->z = (pitch_cos_small * yaw_cos_small >> 10) * 64;
}

void SceneNode_SortByDepth(SceneNode2 *node, SortedChild **items, int first, int last) {
  int low;
  int pivot;

  low = first;
  while (low < last) {
    pivot = SceneNode_PartitionByDepth(node, items, low, last);
    SceneNode_SortByDepth(node, items, low, pivot - 1);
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

void SceneNode_SortChildren(SceneNode2 *node, int skip_second_list) {
  TransformedPoint position;
  Matrix *matrix;
  unsigned int i;
  unsigned int j;

  matrix = (Matrix *)(node->unknown_18->unknown_20 + 4);
  for (i = 0; node->unknown_64 > i; i++) {
    Matrix_TransformDepthPoint(&position, matrix, (Vec3 *)(node->sorted_child[i]->unknown_0 + 260));
    Vec3_Copy(&node->sorted_child[i]->offset, (Vec3 *)&position);
  }
  SceneNode_SortByDepth(node, node->sorted_child, 0, *(int *)&node->unknown_64 - 1);
  if (skip_second_list == 0) {
    for (j = 0; node->unknown_78 > j; j++) {
      Matrix_TransformDepthPoint(&position, matrix, (Vec3 *)(node->sorted_child_2[j]->unknown_0 + 260));
      Vec3_Copy(&node->sorted_child_2[j]->offset, (Vec3 *)&position);
    }
    SceneNode_SortByDepth(node, node->sorted_child_2, 0, *(int *)&node->unknown_78 - 1);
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
  Quaternion_FromAxisAngle(&rotation, angle, &node->offset_2);
  side.x = node->offset_4.x;
  side.y = node->offset_4.y;
  side.z = node->offset_4.z;
  side.w = 0x10000;
  Quaternion_Multiply(&product, &rotation, &side);
  Quaternion_Copy(&result, &product);
  Quaternion_Conjugate(&product, &rotation);
  Quaternion_Multiply(&rotated, &result, &product);
  Quaternion_Copy(&result, &rotated);
  node->offset_4.x = result.x;
  node->offset_4.y = result.y;
  node->offset_4.z = result.z;
  moved_node = node;
  VCALL(moved_node, 24)(moved_node, 0);
}

void SceneNode_Yaw(CameraNode *camera, CameraNode *angle) {
  Vec3 forward_part;
  Vec3 right_part;
  Vec3 new_forward;
  int right_y;
  int forward_y;
  int right_z;
  int forward_z;

  camera->yaw = (CameraNode *)((int)camera->yaw + (int)angle);
  Vec3_Scale(&forward_part, &camera->forward, (int)FixedSin((CameraNode *)(0x5a0000 - (int)angle)));
  Vec3_Scale(&right_part, &camera->right, (int)FixedSin(angle));
  right_y = right_part.y;
  forward_y = forward_part.y;
  right_z = right_part.z;
  forward_z = forward_part.z;
  new_forward.x = forward_part.x - right_part.x;
  new_forward.y = forward_y - right_y;
  new_forward.z = forward_z - right_z;
  Vec3_Copy(&camera->forward, &new_forward);
  Vec3_Normalize(&camera->forward);
  Vec3_Cross(&forward_part, &camera->forward, &camera->up);
  Vec3_Copy(&camera->right, &forward_part);
}

Matrix *SceneNode_Destroy(SceneNode *node, int free_memory) {
  Matrix *projection;
  Matrix *result;

  node->methods = (int)SceneNode_methods;
  projection = node->projection;
  if (projection != NULL) {
    Array_Destruct((int)&projection->coder.range_step, (int)&projection->last_row, -32, (int)MatrixSlot_Destroy);
    Matrix_Destroy(projection, 0);
    operator_delete((int)projection);
  }
  Matrix_Destroy((Matrix *)((int)node + 108), 0);
  result = Matrix_Destroy((Matrix *)((int)node + 4), 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)node);
  }
  return result;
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
    node = (BoneNode *)operator_new(136);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  node->methods = (int)BoneNode_methods;
  Matrix_Create((Matrix *)((int)node + 4));
  position = &node->position;
  rotation = &node->rotation;
  scale = &node->scale;
  node->bone_id = bone_id;
  BoneList_Create(&node->children);
  String_CopyConstruct(&node->name, (String *)&name_copy);
  node->parent = 0;
  Matrix_SetIdentity((Matrix *)((int)node + 4));
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  Vec3_Copy(position, &vector);
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  Vec3_Copy(rotation, &vector);
  vector.x = 0x10000;
  vector.y = 0x10000;
  vector.z = 0x10000;
  Vec3_Copy(scale, &vector);
  old_text = name_copy;
  FREE(old_text);
  return node;
}

BoneNode *BoneNode_CreateDefault(BoneNode *node) {
  Vec3 vector;
  Vec3 *position;
  Vec3 *rotation;
  Vec3 *scale;

  if (node == NULL) {
    node = (BoneNode *)operator_new(136);
  }
  if (node != NULL) {
    node->methods = (int)BoneNode_methods;
    Matrix_Create((Matrix *)((int)node + 4));
    position = &node->position;
    rotation = &node->rotation;
    scale = &node->scale;
    BoneList_Create(&node->children);
    node->name.data = NULL;
    node->parent = 0;
    Matrix_SetIdentity((Matrix *)((int)node + 4));
    vector.x = 0;
    vector.y = 0;
    vector.z = 0;
    Vec3_Copy(position, &vector);
    vector.x = 0;
    vector.y = 0;
    vector.z = 0;
    Vec3_Copy(rotation, &vector);
    vector.x = 0x10000;
    vector.y = 0x10000;
    vector.z = 0x10000;
    Vec3_Copy(scale, &vector);
  }
  return node;
}

int BoneNode_GetParent(Node *node) { return Skeleton_GetRootBone((int)node->unknown_90); }

Matrix *BoneNode_Destroy(BoneNode *node, int free_memory) {
  unsigned int i;
  Matrix *result;
  Slot9 *slot;
  int *methods;
  int destructor_offset;
  Slot9 *clear_slot;

  node->methods = (int)BoneNode_methods;
  for (i = 0; *(unsigned int *)&node->children.count > i; i++) {
    slot = (Slot9 *)(node->children.items + i * 4);
    if (slot->unknown_0 != NULL) {
      methods = slot->unknown_0->unknown_0;
      destructor_offset = *methods;
      ((Function)(destructor_offset + (int)methods))(slot->unknown_0, 1);
    }
    clear_slot = (Slot9 *)(node->children.items + i * 4);
    clear_slot->unknown_0 = NULL;
  }
  node->children.count = 0;
  node->parent = 0;
  String_Destroy(&node->name, 0);
  BoneList_Destroy((BoneList *)&node->children, 0);
  result = Matrix_Destroy((Matrix *)((int)node + 4), 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)node);
  }
  return result;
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
    node = (OrientedNode *)operator_new(244);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  SceneNode_Create((SceneNode *)node);
  node->methods = (int)OrientedNode_methods;
  node->rotation.x = 0;
  node->rotation.y = 0;
  node->rotation.z = 0;
  node->rotation.w = 0x10000;
  Vec3_Copy(&node->position, &position_copy);
  Quaternion_Copy(&node->rotation, &rotation_copy);
  return node;
}

OrientedNode *OrientedNode_CreateDefault(OrientedNode *node) {
  Vec3 vector;
  int rotation[1];
  Quaternion *node_rotation;

  if (node == NULL) {
    node = (OrientedNode *)operator_new(244);
    if (node == NULL) {
      node = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    ((void (*)())SceneNode_Create)((SceneNode *)node);
    node->methods = (int)OrientedNode_methods;
    node->rotation.x = 0;
    node->rotation.y = 0;
    node->rotation.z = 0;
    node->rotation.w = 0x10000;
    vector.x = 0;
    vector.y = 0;
    vector.z = 0;
    node_rotation = &node->rotation;
    ((void (*)())Vec3_Copy)(&node->position, &vector);
    ((void (*)())Quaternion_Create)((Quaternion *)rotation, 0, 0, 0x10000, 0x10000);
    Quaternion_Copy(node_rotation, (Quaternion *)rotation);
    vector.x = 0;
    vector.y = 0;
    vector.z = 0x10000;
    ((void (*)())Vec3_Copy)(&node->forward, &vector);
    vector.x = 0;
    vector.y = 0x10000;
    vector.z = 0;
    ((void (*)())Vec3_Copy)(&node->up, &vector);
    vector.y = 0;
    vector.x = 0x10000;
    vector.z = 0;
    ((void (*)())Vec3_Copy)(&node->right, &vector);
    node->unknown_e0 = 1024;
  }
  return node;
}

OrientedNode *OrientedNode_CreateWithAngles(OrientedNode *node, Vec3 *position, int angle_x, int angle_y, int angle_z) {
  Vec3 position_copy;
  int *rotation_w;

  position_copy.x = position->x;
  position_copy.y = position->y;
  position_copy.z = position->z;
  if (node == NULL) {
    node = (OrientedNode *)operator_new(244);
    if (node == NULL) {
      node = NULL;
      return node;
    }
  }
  ((void (*)())SceneNode_Create)((SceneNode *)node);
  node->methods = (int)OrientedNode_methods;
  node->rotation.x = 0;
  node->rotation.y = 0;
  rotation_w = &node->rotation.w;
  *rotation_w = 0x10000;
  node->rotation.z = 0;
  ((void (*)())Vec3_Copy)(&node->position, &position_copy);
  node->rotation.w = 0;
  node->rotation.z = angle_z;
  node->rotation.x = angle_x;
  node->rotation.y = angle_y;
  return node;
}

Matrix *OrientedNode_Destroy(OrientedNode *node, int free_memory) {
  Matrix *result;

  result = SceneNode_Destroy((SceneNode *)node, 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)node);
  }
  return result;
}

void Node_AttachTo(Node *node, int *parent) {
  int position[3];
  int *parent_object;

  node->parent = parent;
  parent_object = parent;
  VCALL(parent_object, 28)(position, parent_object);
  Vec3_Copy(&node->offset, (Vec3 *)position);
}
