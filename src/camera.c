// The player's camera: following, looking, shaking and zooming.

#include "bioshock.h"

Camera *Camera_Create(Camera *camera, Engine *engine) {
  Animator2 *animator;

  if (camera == NULL) {
    camera = (Camera *)operator_new(228);
    if (camera == NULL) {
      camera = NULL;
    } else {
      goto initialise;
    }
  } else {
  initialise:;
    SceneNode_Create((SceneNode *)camera);
    camera->methods = (MethodOffsets *)Camera_methods;
    camera->engine = engine;
    camera->animator = NULL;
    animator = (Animator2 *)operator_new(124);
    if (animator != NULL) {
      animator->engine = engine;
      animator->unknown_14 = 0;
      animator->speed = 0;
      animator->unknown_10 = -1;
      animator->unknown_c = 0;
      animator->unknown_8 = 0;
      animator->unknown_18 = 0;
      animator->unknown_0 = (int *)BoneAnimation_methods;
      animator->unknown_1c = 0;
      Matrix_Create((Matrix *)((int)animator + 36));
      animator->unknown_68 = (int)List13_methods;
      animator->unknown_78 = 16;
      animator->unknown_74 = 0;
      animator->unknown_6c = MALLOC(0);
      animator->unknown_70 = 0;
      animator->unknown_1c = 0;
    }
    camera->animator = animator;
  }
  return camera;
}

// Eases the camera a little towards where it should be looking from.
void Camera_Follow(CameraObject *camera, Vec3 *target_position, Turn *turn) {
  Vec3 target;
  Quaternion turn_y;
  Quaternion turn_x;
  Quaternion turn_z;
  Quaternion facing;
  Quaternion rotation;
  Vec3 offset;
  int rotation_z[1];
  int step[2];
  Vec3 new_position;
  char *angle_x;
  char *angle_z;
  char *duration;
  int target_y;
  int camera_y;
  int target_z;
  int camera_z;
  CameraObject *camera_object;
  CameraObject *camera_object2;
  CameraObject *camera_object3;

  target.x = target_position->x;
  target.y = target_position->y;
  target.z = target_position->z;
  angle_x = turn->angle_x;
  angle_z = turn->angle_z;
  duration = turn->duration;
  Quaternion_Create(&turn_y, 0, (int)turn->unknown_4, 0, (int)duration);
  Quaternion_Create(&turn_x, (int)angle_x, 0, 0, (int)duration);
  Quaternion_Create(&turn_z, 0, 0, (int)angle_z, (int)duration);
  facing.x = camera->unknown_b8;
  facing.y = camera->unknown_bc;
  facing.z = camera->unknown_c0;
  facing.w = 0x10000;
  Quaternion_Slerp(&rotation, &camera->quaternion, &facing, &turn_y, camera->unknown_e0);
  Quaternion_Copy(&camera->quaternion, &rotation);
  camera_object = camera;
  VCALL(camera_object, CAMERA_UPDATE_VIEW)(camera_object, camera->quaternion.w);
  Quaternion_Slerp(&rotation, &camera->quaternion, &facing, &turn_x, camera->unknown_e0);
  Quaternion_Copy(&camera->quaternion, &rotation);
  camera_object2 = camera;
  VCALL(camera_object2, CAMERA_LOOK_AT)(camera_object2, camera->quaternion.w);
  rotation.x = camera->unknown_b8;
  rotation.y = camera->unknown_bc;
  rotation.z = camera->unknown_c0;
  rotation.w = 0x10000;
  Quaternion_Slerp((Quaternion *)rotation_z, &camera->quaternion, &rotation, &turn_z, camera->unknown_e0);
  Quaternion_Copy(&camera->quaternion, (Quaternion *)rotation_z);
  camera_object3 = camera;
  VCALL(camera_object3, CAMERA_SET_TARGET)(camera_object3, camera->quaternion.w);
  if (Vec3_Equals(&camera->offset, &target) == 0) {
    target_y = target.y;
    camera_y = camera->offset.y;
    target_z = target.z;
    camera_z = camera->offset.z;
    offset.x = target.x - camera->offset.x;
    offset.y = target_y - camera_y;
    offset.z = target_z - camera_z;
    Vec3_Scale((Vec3 *)step, &offset, 16384);
    Vec3_Add(&new_position, &camera->offset, (Vec3 *)step);
    Vec3_Copy(&camera->offset, &new_position);
  }
}

int Camera_GetAnimation(Camera *camera) { return AnimatedModel_GetCurrentAnimation((int)camera->animator); }

void Camera_GetDirection(Vec3 *direction, Camera *camera) {
  Vec3 *source;

  source = &camera->forward;
  direction->x = source->x;
  direction->y = source->y;
  direction->z = source->z;
}

void Camera_GetForwardVector(Vec3 *result, CameraPath *camera) {
  Vec3 *source;

  camera->source = -camera->unknown_74;
  camera->unknown_bc = -camera->unknown_84;
  camera->unknown_c0 = -camera->unknown_94;
  source = (Vec3 *)&camera->source;
  result->x = source->x;
  result->y = source->y;
  result->z = source->z;
}

CameraNode *Camera_GetPitch(Camera *camera) {
  CameraNode *pitch;

  pitch = (CameraNode *)((int)ArcCos(camera->forward.y) - 0x5a0000);
  camera->pitch = pitch;
  return pitch;
}

void Camera_GetPosition(Vec3 *position, PlayerCamera *camera) {
  Vec3 *source;

  source = &camera->position;
  position->x = source->x;
  position->y = source->y;
  position->z = source->z;
}

void Camera_GetViewPosition(Vec3 *position, Camera *camera) {
  Vec3 *offset;
  int offset_y;
  char *base_y;
  char *base_z;
  int offset_z;

  offset = &camera->eye_offset;
  offset_y = offset->y;
  base_y = (char *)camera->position.y;
  base_z = (char *)camera->position.z;
  offset_z = offset->z;
  position->x = camera->position.x + offset->x;
  position->y = (int)&base_y[offset_y];
  position->z = (int)&base_z[offset_z];
}

int Camera_GetYaw(Camera *camera) {
  CameraNode *yaw;

  if (camera->forward.x >= 0) {
    yaw = ArcCos(camera->forward.z);
  } else {
    yaw = (CameraNode *)(0xb40000 - (int)ArcCos(camera->forward.z) + 0xb40000);
  }
  camera->yaw = yaw;
  return -(int)yaw;
}

int Camera_LoadAnimation(Camera *camera, int *file_name) {
  int path;
  int failed_path;
  int loaded;
  int *transform;
  int loaded_path;

  path = 0;
  String_CreateFromPrefix((PrefixString *)&path, file_name, 0);
  camera->animator->camera = camera;
  if (VCALL(camera->animator, 4)(camera->animator, &path) == 0) {
    failed_path = path;
    loaded = 0;
    FREE(failed_path);
  } else {
    transform = (int *)((int)camera + 108);
    MEMSET(transform, 0, 64);
    camera->unknown_a8 = 0x10000;
    camera->unknown_94 = 0x10000;
    camera->unknown_80 = 0x10000;
    *transform = 0x10000;
    loaded_path = path;
    loaded = 1;
    FREE(loaded_path);
  }
  return loaded;
}

void Camera_Move(Camera *camera, Vec3 *velocity, Vec3 *rotation) {
  Vec3 velocity_copy;
  int turn_z;
  BrewHelpers *helpers;
  int turn_x;
  int turn_y;
  int zero;
  Camera *moved_camera;

  velocity_copy.x = velocity->x;
  velocity_copy.y = velocity->y;
  velocity_copy.z = velocity->z;
  turn_z = rotation->z;
  helpers = GET_HELPER();
  turn_x = rotation->x;
  turn_y = rotation->y;
  zero = 0;
  if (turn_z != 0) {
    helpers->GetAppInstance()->game->level->player->needs_axis_update = zero;
  } else {
    helpers->GetAppInstance()->game->level->player->needs_axis_update = 1;
  }
  Vec3_Copy(&camera->velocity, &velocity_copy);
  moved_camera = camera;
  VCALL(moved_camera, CAMERA_SET_ANGLES)(moved_camera, turn_x, turn_y, turn_z);
}

void Camera_MoveForward(Camera *camera, int distance) {
  int step;

  step = distance >> 6;
  camera->position.x += ((camera->forward.x >> 6) * step >> 10) * 64;
  camera->position.z += ((camera->forward.z >> 6) * step >> 10) * 64;
}

void Camera_Pitch(Camera *camera, int angle) {
  Quaternion rotation;
  Quaternion forward;
  Quaternion result;
  Quaternion product;

  rotation.w = 0x10000;
  result.w = 0x10000;
  forward.w = 0x10000;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  result.z = 0;
  result.y = 0;
  result.x = 0;
  forward.x = 0;
  forward.y = 0;
  forward.z = 0;
  Quaternion_FromAxisAngle(&rotation, angle, &camera->right_2);
  forward.x = camera->forward.x;
  forward.y = camera->forward.y;
  forward.z = camera->forward.z;
  forward.w = 0;
  Quaternion_Multiply(&product, &forward, &rotation);
  Quaternion_Copy(&result, &product);
  camera->forward.x = result.x;
  camera->forward.y = result.y;
  camera->forward.z = result.z;
  Camera_UpdateAxes(camera, 2);
}

int Camera_PlayAnimation(Camera *camera, unsigned int animation, int speed, int is_looping) {
  Track *track;
  unsigned int part_index;
  Track *end_track;
  unsigned int event_index;
  Part2 *part;
  Track *track_again;
  Part2 *part_again;

  if (*(unsigned int *)&camera->animator->unknown_70 < animation) {
    return 0;
  }
  VCALL(camera->animator, 20)(camera->animator, animation, is_looping, 0, 0);
  camera->animator->speed = speed;
  part_index = 0;
  while (AT(unsigned int, (track = (Track *)((int)camera->animator->unknown_6c + animation * 4))->byte_keys, 36) >
         part_index) {
    part = (Part2 *)(AT(int, track->byte_keys, 32) + part_index * 4);
    part->unknown_0->unknown_3c = 0;
    track_again = (Track *)((int)camera->animator->unknown_6c + animation * 4);
    part_again = (Part2 *)(AT(int, track_again->byte_keys, 32) + part_index * 4);
    part_index++;
    part_again->unknown_0->unknown_38 = 0;
  }
  event_index = 0;
  for (;;) {
    end_track = (Track *)((int)camera->animator->unknown_6c + animation * 4);
    if (AT(unsigned int, end_track->byte_keys, 56) <= event_index) {
      break;
    }
    event_index++;
    AT(int, end_track->byte_keys, 24) = 0;
  }
  return 1;
}

void Camera_Reposition(Entity *object, int step_back) {
  Vec3 position;
  Vec3 stepped_position;
  Vec3 *camera_position;
  int camera;
  Vec3 *source;

  if (step_back == 0) {
    Entity_GetPreviousPosition(&position, object);
    camera_position = &object->camera->position;
    source = &position;
  } else {
    camera = (int)object->camera;
    Vec3_Scale(&position, (Vec3 *)(camera + 196), -327680);
    camera_position = (Vec3 *)(camera + 172);
    Vec3_Add(&stepped_position, camera_position, &position);
    source = &stepped_position;
  }
  Vec3_Copy(camera_position, source);
}

void Camera_ResetForward(Camera *camera, int angle) {
  Quaternion rotation;
  Quaternion axis;
  Quaternion result;
  Quaternion product;

  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  rotation.w = 0x10000;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0;
  axis.w = 0x10000;
  result.x = 0;
  result.y = 0;
  result.z = 0;
  result.w = 0x10000;
  Quaternion_FromAxisAngle(&rotation, angle, &camera->right_2);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  axis.w = 0;
  Quaternion_Multiply(&product, &axis, &rotation);
  Quaternion_Copy(&result, &product);
  camera->forward.x = result.x;
  camera->forward.y = result.y;
  camera->forward.z = result.z;
  Camera_UpdateAxes2(camera);
}

void Camera_ResetUp(Camera *camera, int angle) {
  Quaternion rotation;
  Quaternion axis;
  Quaternion result;
  Quaternion product;

  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  rotation.w = 0x10000;
  axis.x = 0;
  axis.y = 0;
  axis.z = 0;
  axis.w = 0x10000;
  result.x = 0;
  result.y = 0;
  result.z = 0;
  result.w = 0x10000;
  Quaternion_FromAxisAngle(&rotation, angle, &camera->forward);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  axis.w = 0;
  Quaternion_Multiply(&product, &axis, &rotation);
  Quaternion_Copy(&result, &product);
  camera->up.x = result.x;
  camera->up.y = result.y;
  camera->up.z = result.z;
  Camera_UpdateAxes2(camera);
}

void Camera_Roll(Camera *camera, int angle) {
  Quaternion rotation;
  Quaternion up;
  Quaternion result;
  Quaternion product;

  rotation.w = 0x10000;
  result.w = 0x10000;
  up.w = 0x10000;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  result.z = 0;
  result.y = 0;
  result.x = 0;
  up.x = 0;
  up.y = 0;
  up.z = 0;
  Quaternion_FromAxisAngle(&rotation, angle, &camera->forward);
  up.x = camera->up.x;
  up.y = camera->up.y;
  up.z = camera->up.z;
  up.w = 0;
  Quaternion_Multiply(&product, &up, &rotation);
  Quaternion_Copy(&result, &product);
  camera->up.x = result.x;
  camera->up.y = result.y;
  camera->up.z = result.z;
  Camera_UpdateAxes(camera, 3);
}

void Camera_Rotate(Camera6 *camera, int angle, Vec3 *axis) {
  Vec3 axis_copy;
  Quaternion rotation;
  Quaternion direction;
  Quaternion rotated;
  Quaternion product;
  Quaternion inverse;
  Quaternion result;
  Quaternion conjugate;
  int axis_z;

  axis_copy.x = axis->x;
  axis_copy.y = axis->y;
  axis_z = axis->z;
  rotation.x = 0;
  axis_copy.z = axis_z;
  rotation.w = 0x10000;
  rotated.w = 0x10000;
  direction.w = 0x10000;
  rotation.y = 0;
  rotation.z = 0;
  rotated.z = 0;
  rotated.y = 0;
  direction.z = 0;
  rotated.x = 0;
  direction.x = 0;
  direction.y = 0;
  Quaternion_FromAxisAngle(&rotation, angle, &axis_copy);
  direction.x = camera->unknown_b8;
  direction.y = camera->unknown_bc;
  direction.z = camera->unknown_c0;
  direction.w = 0;
  Quaternion_Multiply(&product, &direction, &rotation);
  Quaternion_Copy(&rotated, &product);
  Quaternion_Multiply(&product, &rotation, &direction);
  Quaternion_Create(&conjugate, -rotation.x, -rotation.y, -rotation.z, rotation.w);
  conjugate.w = rotation.w;
  inverse.x = conjugate.x;
  inverse.y = conjugate.y;
  inverse.z = conjugate.z;
  inverse.w = conjugate.w;
  Quaternion_Multiply(&result, &product, &inverse);
  Quaternion_Copy(&camera->quaternion, &result);
  camera->unknown_b8 = rotated.x;
  camera->unknown_bc = rotated.y;
  camera->unknown_c0 = rotated.z;
  Camera_UpdateAxes2((Camera *)camera);
}

void Camera_SetDirectionByAngle(Camera7 *camera, int angle) {
  Quaternion rotation;

  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  rotation.w = 0x10000;
  Quaternion_FromAxisAngle(&rotation, angle, &camera->offset);
  camera->unknown_b8 = rotation.x;
  camera->unknown_bc = rotation.y;
  camera->unknown_c0 = rotation.z;
  Camera_UpdateAxes2((Camera *)camera);
}

void Camera_SetForward(Camera *camera, int x, int y, int z) {
  camera->forward.x = x;
  camera->forward.y = y;
  camera->forward.z = z;
}

void Camera_SetUp(Camera *camera, int x, int y, int z) {
  camera->up.x = x;
  camera->up.y = y;
  camera->up.z = z;
}

void Camera_SetVelocity(Camera *camera, Vec3 *velocity) {
  Vec3 copy;

  copy.x = velocity->x;
  copy.y = velocity->y;
  copy.z = velocity->z;
  Vec3_Copy(&camera->velocity, &copy);
}

void Camera_SetYaw(Camera *camera, int angle) {
  Quaternion rotation;
  Quaternion vector;
  Quaternion result;
  Quaternion product;
  Quaternion rotated;
  signed char is_within_turn;
  Camera *self_camera;

  rotation.w = 0x10000;
  result.w = 0x10000;
  vector.w = 0x10000;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  is_within_turn = angle <= 0x1000000;
  if (angle >= 0x1000000) {
    is_within_turn = angle - 0x1000000 <= 0x670000;
  }
  result.z = 0;
  result.y = 0;
  result.x = 0;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  camera->yaw = (CameraNode *)angle;
  if (!is_within_turn) {
    camera->yaw = (CameraNode *)(angle - 0x1680000);
  }
  Quaternion_FromAxisAngle(&rotation, angle, &camera->up);
  vector.x = camera->forward.x;
  vector.y = camera->forward.y;
  vector.z = camera->forward.z;
  vector.w = 0;
  Quaternion_Multiply(&product, &rotation, &vector);
  Quaternion_Copy(&result, &product);
  Quaternion_Conjugate(&product, &rotation);
  Quaternion_Multiply(&rotated, &result, &product);
  Quaternion_Copy(&result, &rotated);
  Quaternion_Normalize(&result);
  camera->forward.x = result.x;
  camera->forward.y = result.y;
  camera->forward.z = result.z;
  self_camera = camera;
  VCALL(self_camera, CAMERA_SET_VIEW)(self_camera, 0);
}

void Camera_StartShake(Camera *camera, int kind) {
  if (camera->shake_kind != 6) {
    camera->shake_kind = (signed char)kind;
  }
  camera->shake_strength = 100;
  camera->shake_step = 0;
}

void Camera_Turn(Camera *camera, int angle) {
  Quaternion turn;
  Quaternion facing;
  Quaternion turned;
  Vec3 side;
  int scratch[1];
  Quaternion product;
  int new_heading;
  signed char is_within_range;
  Camera *camera_object;

  turn.w = 0x10000;
  turn.x = 0;
  turn.y = 0;
  turn.z = 0;
  turned.z = 0;
  turned.y = 0;
  turned.x = 0;
  turned.w = 0x10000;
  facing.w = 0x10000;
  facing.x = 0;
  facing.y = 0;
  facing.z = 0;
  new_heading = (int)camera->yaw + angle;
  is_within_range = new_heading <= 0x1000000;
  if (new_heading >= 0x1000000) {
    is_within_range = new_heading - 0x1000000 <= 0x670000;
  }
  camera->yaw = (CameraNode *)new_heading;
  if (!is_within_range) {
    camera->yaw = (CameraNode *)(new_heading - 0x1680000);
  }
  Quaternion_FromAxisAngle(&turn, angle, &camera->up);
  Quaternion_Normalize(&turn);
  facing.x = camera->forward.x;
  facing.y = camera->forward.y;
  facing.z = camera->forward.z;
  facing.w = 0;
  Quaternion_Multiply((Quaternion *)scratch, &turn, &facing);
  Quaternion_Copy(&turned, (Quaternion *)scratch);
  Quaternion_Conjugate((Quaternion *)scratch, &turn);
  Quaternion_Multiply(&product, &turned, (Quaternion *)scratch);
  Quaternion_Copy(&turned, &product);
  Quaternion_Normalize(&turned);
  camera->forward.x = turned.x;
  camera->forward.y = turned.y;
  camera->forward.z = turned.z;
  Vec3_Cross(&side, &camera->forward, &camera->up);
  Vec3_Copy(&camera->right_2, &side);
  Vec3_Normalize(&camera->right_2);
  camera_object = camera;
  VCALL(camera_object, CAMERA_SET_VIEW)(camera_object, 0);
}

char *Camera_UpdateAxes(Camera *camera, int changed_axis) {
  Vec3 product;
  Vec3 *up;
  Vec3 *forward;
  Vec3 *right;
  Vec3 *destination;

  up = &camera->up;
  forward = &camera->forward;
  right = &camera->right_2;
  switch (changed_axis) {
  case 1:
  case 3:
    Vec3_Cross(&product, forward, up);
    destination = right;
    Vec3_Copy(destination, &product);
    break;
  case 2:
    Vec3_Cross(&product, right, forward);
    destination = up;
    Vec3_Copy(destination, &product);
    break;
  }
  Vec3_Normalize(up);
  Vec3_Normalize(forward);
  return (char *)Vec3_Normalize(right);
}

void Camera_UpdateAxes2(Camera *camera) {
  Vec3 up;
  Vec3 cross;

  up.x = camera->up.x;
  up.y = camera->up.y;
  up.z = camera->up.z;
  Vec3_Normalize(&up);
  Vec3_Normalize(&camera->forward);
  Vec3_Cross(&cross, &camera->forward, &up);
  Vec3_Copy(&camera->right_2, &cross);
  Vec3_Normalize(&camera->right_2);
  Vec3_Cross(&cross, &camera->right_2, &camera->forward);
  Vec3_Copy(&camera->up, &cross);
  Vec3_Normalize(&camera->up);
}

char *Camera_UpdateRoll(Camera *camera) {
  CameraNode *roll;

  if (camera->up.y >= 0) {
    roll = ArcCos(camera->right_2.y);
  } else {
    roll = (CameraNode *)(0xb40000 - (int)ArcCos(camera->right_2.y) + 0xb40000);
  }
  camera->roll = roll;
  return NULL;
}

void Camera_Yaw(Camera *camera, int angle) {
  Quaternion rotation;
  Quaternion forward;
  Quaternion result;
  Quaternion product;

  rotation.w = 0x10000;
  result.w = 0x10000;
  forward.w = 0x10000;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  result.z = 0;
  result.y = 0;
  result.x = 0;
  forward.x = 0;
  forward.y = 0;
  forward.z = 0;
  Quaternion_FromAxisAngle(&rotation, angle, &camera->up);
  forward.x = camera->forward.x;
  forward.y = camera->forward.y;
  forward.z = camera->forward.z;
  forward.w = 0;
  Quaternion_Multiply(&product, &forward, &rotation);
  Quaternion_Copy(&result, &product);
  camera->forward.x = result.x;
  camera->forward.y = result.y;
  camera->forward.z = result.z;
  Camera_UpdateAxes(camera, 1);
}

Matrix *Camera_Destroy(Camera *camera, int should_free) {
  int *animator_methods;
  int destructor_offset;
  Matrix *result;

  camera->methods = (MethodOffsets *)Camera_methods;
  if (camera->animator != NULL) {
    animator_methods = camera->animator->unknown_0;
    destructor_offset = *animator_methods;
    ((Function)(destructor_offset + (int)animator_methods))(camera->animator, 1);
  }
  result = SceneNode_Destroy((SceneNode *)camera, 0);
  if (should_free != 0) {
    return (Matrix *)operator_delete((int)camera);
  }
  return result;
}

PlayerCamera *PlayerCamera_Create(PlayerCamera *camera, Engine *engine) {
  Vec3 offset;
  Vec3 *view_offset;

  if (camera == NULL) {
    camera = (PlayerCamera *)operator_new(284);
    if (camera == NULL) {
      camera = NULL;
      return camera;
    }
  }
  OrientedNode_CreateDefault((OrientedNode *)camera);
  camera->methods = (int)PlayerCamera_methods;
  offset.y = 0xb0000;
  offset.x = 0;
  offset.z = 0;
  view_offset = &camera->view_offset;
  Vec3_Copy(&camera->eye_offset, &offset);
  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  Vec3_Copy(view_offset, &offset);
  return camera;
}

void PlayerCamera_ApplyStoredView(PlayerCamera *camera) {
  int world[16];

  Renderer_LoadIdentity(Renderer_SetMatrixMode(0));
  Matrix_Create((Matrix *)world);
  Matrix_Assign((Matrix *)world, camera->projection);
  Matrix_Assign((Matrix *)((int)camera + 4), Matrix_Apply((Matrix *)world, (int)camera + 108));
  Renderer_MultMatrix((Matrix *)((int)camera + 108));
  Frustum_ExtractPlanes(camera->projection, (Matrix7 *)((int)camera + 4), 0);
  Matrix_Destroy((Matrix *)world, 0);
}

void PlayerCamera_ApplyView(PlayerCamera *camera) {
  Renderer_LoadIdentity(Renderer_SetMatrixMode(0));
  PlayerCamera_UpdateView(camera);
  Frustum_ExtractPlanes(camera->projection, (Matrix7 *)((int)camera + 4), 0);
}

void PlayerCamera_ApplyViewTurned(PlayerCamera *camera) {
  Renderer_LoadIdentity(Renderer_SetMatrixMode(0));
  PlayerCamera_UpdateViewTurned(camera);
  Frustum_ExtractPlanes(camera->projection, (Matrix7 *)((int)camera + 4), 0);
}

void PlayerCamera_ClearShake(PlayerCamera *camera) {
  Vec3 offset;

  PlayerCamera_SetRotation(camera, 0, 0, 0);
  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  Vec3_Copy(&camera->view_offset, &offset);
}

void PlayerCamera_SetPose(PlayerCamera *camera, int offset_x, int offset_y, int offset_z, int yaw, int roll,
                          int pitch) {
  Vec3 offset;
  int zero;
  App *(*get_app)();

  offset.x = offset_x;
  offset.y = offset_y;
  offset.z = offset_z;
  zero = 0;
  get_app = GET_HELPER()->GetAppInstance;
  if (roll != 0) {
    get_app()->game->level->player->needs_axis_update = zero;
  } else {
    get_app()->game->level->player->needs_axis_update = 1;
  }
  Vec3_Copy(&camera->view_offset, &offset);
  PlayerCamera_SetRotation(camera, pitch, yaw, roll);
}

void PlayerCamera_SetPosition(PlayerCamera *camera, int x, int y, int z) {
  camera->position.x = x;
  camera->position.y = y;
  camera->position.z = z;
}

int PlayerCamera_SetRotation(PlayerCamera *camera, int pitch, int yaw, int roll) {
  return SetThreeValues((int *)camera, pitch, yaw, roll);
}

void PlayerCamera_Update(PlayerCamera *camera) {
  Vec3 vector;

  PlayerCamera_UpdateShake(camera);
  Vec3_Add(&vector, &camera->position, &camera->eye_offset);
  Vec3_Copy(&camera->position, &vector);
  Vec3_Add(&vector, &camera->position, &camera->view_offset);
  Vec3_Copy(&camera->position, &vector);
  Vec3_Scale(&vector, &camera->right, -65536);
  Vec3_Copy(&camera->left, &vector);
  camera->position.y += 0x10000;
  PlayerCamera_UpdateViewLevel(camera, 0);
  camera->position.y -= 0x10000;
  Vec3_Subtract(&vector, &camera->position, &camera->view_offset);
  Vec3_Copy(&camera->position, &vector);
  Vec3_Subtract(&vector, &camera->position, &camera->eye_offset);
  Vec3_Copy(&camera->position, &vector);
  GetApp()->game->level->player->needs_axis_update = 1;
}

void PlayerCamera_UpdateFollow(PlayerCamera *camera) {
  Vec3 offset;
  Vec3 position;
  int view[10];
  int world[16];
  FollowTarget *target;
  int *target_position;
  int target_y;
  int offset_y;
  int target_z;
  int offset_z;
  PlayerCamera *self;

  self = camera;
  VCALL(self, CAMERA_SET_ANGLES)(self, camera->unknown_44, camera->unknown_48, camera->unknown_4c);
  target = camera->follow_target;
  target_position = (int *)((int)target + 68);
  Vec3_Scale(&offset, &camera->forward, -camera->left.x);
  target_y = target->target_y;
  offset_y = offset.y;
  target_z = target->target_z;
  offset_z = offset.z;
  position.x = *target_position + offset.x;
  position.y = target_y + offset_y;
  position.z = target_z + offset_z;
  Vec3_Copy(&camera->position, &position);
  memcpy(view, view_template_follow, 64);
  *view = camera->right.x;
  view[1] = camera->up.x;
  view[2] = -camera->forward.x;
  view[4] = camera->right.y;
  view[5] = camera->up.y;
  view[6] = -camera->forward.y;
  view[8] = camera->right.z;
  view[9] = camera->up.z;
  position.x = -camera->forward.z;
  position.z = -(FIXED_MUL(camera->right.z, camera->position.z) +
                 (FIXED_MUL(camera->right.y, camera->position.y) + FIXED_MUL(camera->right.x, camera->position.x)));
  offset.x = -(FIXED_MUL(camera->up.z, camera->position.z) +
               (FIXED_MUL(camera->up.y, camera->position.y) + FIXED_MUL(camera->up.x, camera->position.x)));
  offset.y = FIXED_MUL(camera->forward.z, camera->position.z) +
             (FIXED_MUL(camera->forward.y, camera->position.y) + FIXED_MUL(camera->forward.x, camera->position.x));
  Renderer_LoadIdentity(Renderer_SetMatrixMode(0));
  Matrix_Copy((int)camera + 108, (Matrix *)view);
  Matrix_Create((Matrix *)world);
  Matrix_Assign((Matrix *)world, camera->projection);
  Matrix_Assign((Matrix *)((int)camera + 4), Matrix_Apply((Matrix *)((int)camera + 108), (int)world));
  Renderer_MultMatrix((Matrix *)view);
  Frustum_ExtractPlanes(camera->projection, (Matrix7 *)((int)camera + 4), 0);
  Matrix_Destroy((Matrix *)world, 0);
}

// Plays the scripted camera jolts, one step per frame.
void PlayerCamera_UpdateShake(PlayerCamera *camera) {
  unsigned char frame;
  int shake_yaw;
  int shake_roll;
  int shake_pitch;
  unsigned char old_frame;

  if (camera->animation_state != 1 && camera->animation_state != 2) {
    frame = *(signed char *)&camera->animation_frame;
    switch (camera->animation_state) {
    case 6:
      if (frame != 14) {
        if (frame + 1 <= 15) {
          if (frame == 0) {
            camera->animation_length = 19;
            camera->animation_frame = 10;
            shake_roll = 46340;
          apply_roll:;
            shake_yaw = 0;
            shake_pitch = 0;
            PlayerCamera_SetPose(camera, 0, 0, 0, shake_yaw, shake_roll, shake_pitch);
          } else if (frame == 11 || frame == 12 || frame == 13) {
            shake_roll = 0;
            goto apply_roll;
          }
        } else if (frame != 15) {
          if (frame == 16) {
            shake_yaw = 0x5004f;
            shake_roll = -1200613;
            shake_pitch = -244046;
            PlayerCamera_SetPose(camera, 0, 0, 0, shake_yaw, shake_roll, shake_pitch);
          } else if (frame == 17) {
            shake_yaw = 0x5990cb;
            shake_roll = -5706804;
            shake_pitch = -4623945;
            PlayerCamera_SetPose(camera, 0, 0, 0, shake_yaw, shake_roll, shake_pitch);
          }
        } else {
          shake_roll = 0;
          goto apply_roll;
        }
      } else {
        shake_roll = 0;
        goto apply_roll;
      }
      break;
    case 4:
      if (frame != 0) {
        break;
      }
      camera->animation_length = 1;
      PlayerCamera_SetRotation(camera, 0, -131072, 0);
      break;
    }
  }
  old_frame = *(signed char *)&camera->animation_frame;
  camera->animation_frame = (signed char)(old_frame + 1);
  if ((unsigned int)((old_frame + 1) & 255) >= camera->animation_length) {
    camera->animation_state = 0;
    camera->animation_frame = 100;
  }
}

void PlayerCamera_UpdateView(PlayerCamera *camera) {
  int view[16];
  int world[16];

  memcpy(view, view_template, 64);
  *view = camera->right.x;
  view[1] = camera->up.x;
  view[2] = -camera->forward.x;
  view[4] = camera->right.y;
  view[5] = camera->up.y;
  view[6] = -camera->forward.y;
  view[8] = camera->right.z;
  view[9] = camera->up.z;
  view[10] = -camera->forward.z;
  view[12] = -((((camera->right.x >> 6) * (camera->position.x >> 6) >> 10) +
                ((camera->right.y >> 6) * (camera->position.y >> 6) >> 10) +
                ((camera->right.z >> 6) * (camera->position.z >> 6) >> 10)) *
               64);
  view[13] = -((((camera->up.x >> 6) * (camera->position.x >> 6) >> 10) +
                ((camera->up.y >> 6) * (camera->position.y >> 6) >> 10) +
                ((camera->up.z >> 6) * (camera->position.z >> 6) >> 10)) *
               64);
  view[14] = (((camera->forward.x >> 6) * (camera->position.x >> 6) >> 10) +
              ((camera->forward.y >> 6) * (camera->position.y >> 6) >> 10) +
              ((camera->forward.z >> 6) * (camera->position.z >> 6) >> 10)) *
             64;
  Matrix_Copy((int)camera + 108, (Matrix *)view);
  Matrix_Create((Matrix *)world);
  Matrix_SetIdentity((Matrix *)world);
  Matrix_Assign((Matrix *)world, camera->projection);
  Matrix_Assign((Matrix *)((int)camera + 4), Matrix_Apply((Matrix *)world, (int)camera + 108));
  Renderer_MultMatrix((Matrix *)view);
  Matrix_Destroy((Matrix *)world, 0);
}

void PlayerCamera_UpdateViewFrom(PlayerCamera *camera, Vec3 *unused, Vec3 *eye, Vec3 *up) {
  int view[16];
  int world[16];

  memcpy(view, view_template_from, 64);
  *view = camera->right.x;
  view[1] = up->x;
  view[2] = -camera->forward.x;
  view[4] = camera->right.y;
  view[5] = up->y;
  view[6] = -camera->forward.y;
  view[8] = camera->right.z;
  view[9] = up->z;
  view[10] = -camera->forward.z;
  view[12] =
      -(FIXED_MUL(camera->right.z, eye->z) + (FIXED_MUL(camera->right.y, eye->y) + FIXED_MUL(camera->right.x, eye->x)));
  view[13] = -(FIXED_MUL(up->z, eye->z) + (FIXED_MUL(up->y, eye->y) + FIXED_MUL(up->x, eye->x)));
  view[14] = FIXED_MUL(camera->forward.z, eye->z) +
             (FIXED_MUL(camera->forward.y, eye->y) + FIXED_MUL(camera->forward.x, eye->x));
  Renderer_LoadIdentity(Renderer_SetMatrixMode(0));
  Matrix_Copy((int)camera + 108, (Matrix *)view);
  Matrix_Create((Matrix *)world);
  Matrix_Assign((Matrix *)world, camera->projection);
  Matrix_Assign((Matrix *)((int)camera + 4), Matrix_Apply((Matrix *)world, (int)camera + 108));
  Renderer_MultMatrix((Matrix *)view);
  Frustum_ExtractPlanes(camera->projection, (Matrix7 *)((int)camera + 4), 0);
  Matrix_Destroy((Matrix *)world, 0);
}

void PlayerCamera_UpdateViewLevel(PlayerCamera *camera, int unused) {
  Vec3 target;
  int z;

  target.x = camera->position.x;
  target.y = camera->position.y;
  z = camera->position.z;
  target.z = z;
  target.z = z + 0x10000;
  PlayerCamera_UpdateViewFrom(camera, &target, &camera->position, &camera->up);
}

void PlayerCamera_UpdateViewTurned(PlayerCamera *camera) {
  int view[16];
  int turn[16];
  int world[16];

  memcpy(view, view_template_turned, 64);
  *view = camera->right.x;
  view[1] = camera->up.x;
  view[2] = -camera->forward.x;
  view[4] = camera->right.y;
  view[5] = camera->up.y;
  view[6] = -camera->forward.y;
  view[8] = camera->right.z;
  view[9] = camera->up.z;
  view[10] = -camera->forward.z;
  view[12] = -((((camera->right.x >> 6) * (camera->position.x >> 6) >> 10) +
                ((camera->right.y >> 6) * (camera->position.y >> 6) >> 10) +
                ((camera->right.z >> 6) * (camera->position.z >> 6) >> 10)) *
               64);
  view[13] = -((((camera->up.x >> 6) * (camera->position.x >> 6) >> 10) +
                ((camera->up.y >> 6) * (camera->position.y >> 6) >> 10) +
                ((camera->up.z >> 6) * (camera->position.z >> 6) >> 10)) *
               64);
  view[14] = (((camera->forward.x >> 6) * (camera->position.x >> 6) >> 10) +
              ((camera->forward.y >> 6) * (camera->position.y >> 6) >> 10) +
              ((camera->forward.z >> 6) * (camera->position.z >> 6) >> 10)) *
             64;
  Matrix_Create((Matrix *)turn);
  Matrix_SetIdentity((Matrix *)turn);
  turn[1] = 0x10000;
  turn[4] = -65536;
  *turn = 0;
  turn[5] = 0;
  Matrix_Copy((int)camera + 108, (Matrix *)view);
  Matrix_Assign((Matrix *)((int)camera + 108), Matrix_Apply((Matrix *)turn, (int)camera + 108));
  Matrix_Create((Matrix *)world);
  Matrix_SetIdentity((Matrix *)world);
  Matrix_Assign((Matrix *)world, camera->projection);
  Matrix_Assign((Matrix *)((int)camera + 4), Matrix_Apply((Matrix *)world, (int)camera + 108));
  Renderer_MultMatrix((Matrix *)((int)camera + 108));
  Matrix_Destroy((Matrix *)world, 0);
  Matrix_Destroy((Matrix *)turn, 0);
}

Matrix *PlayerCamera_Destroy(PlayerCamera *camera, int free_memory) {
  Matrix *result;

  camera->methods = (int)PlayerCamera_methods;
  result = SceneNode_Destroy((SceneNode *)camera, 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)camera);
  }
  return result;
}

CameraNode *CameraNode_Create(CameraNode *camera, int engine) {
  if (camera == NULL) {
    camera = (CameraNode *)operator_new(240);
    if (camera == NULL) {
      camera = NULL;
      return camera;
    }
  }
  SceneNode_Create((SceneNode *)camera);
  camera->methods[0] = (int *)CameraNode_methods;
  camera->unknown_e4 = 2;
  camera->unknown_dc = 0;
  camera->unknown_e0 = 2;
  camera->unknown_e8 = 0;
  camera->engine = engine;
  return camera;
}

void CameraNode_GetOrbitOffset(Vec3 *offset, CameraNode *angle, int angle_offset, int distance) {
  CameraNode *total_angle;
  int sine;
  int small_distance;
  int height;
  int cosine;

  total_angle = (CameraNode *)((int)angle + angle_offset);
  sine = (int)FixedSin(total_angle);
  small_distance = distance >> 6;
  height = 0;
  cosine = (int)FixedSin((CameraNode *)(0x5a0000 - (int)total_angle));
  offset->x = ((sine >> 6) * small_distance >> 10) * 64;
  offset->y = height;
  offset->z = ((cosine >> 6) * small_distance >> 10) * 64;
}

int CameraNode_SetPerspective(CameraNode *camera, int width, int height, int field_of_view, int near_z, int far_z) {
  int view_angle;
  double half_angle;
  int safe_height;
  int aspect;
  int top;
  int right;
  double radians;
  int pixel_width;
  double sine;
  double cosine;

  view_angle = field_of_view + 0x1e0000;
  half_angle = (double)((float)((double)view_angle * *(const double *)&pi_value / *(const double *)&table_33) * 0.5f);
  sine = sin(*(int *)&half_angle, AT(int, &half_angle, 4));
  cosine = cos(*(int *)&half_angle, AT(int, &half_angle, 4));
  if (height == 0) {
    aspect = 0x10000;
  } else {
    if (height < 4096) {
      safe_height = 4096;
    } else {
      safe_height = height;
    }
    aspect = width * 16 / (safe_height >> 12);
  }
  FixedTan((CameraNode *)((int)(field_of_view + ((unsigned int)(field_of_view + 0x3c0000) >> 31) + 0x3c0000) >> 1));
  top = (int)((float)near_z * (float)sine / (float)cosine);
  right = ((aspect >> 6) * (top >> 6) >> 10) * 64;
  Renderer_LoadIdentity(Renderer_SetMatrixMode(1));
  Matrix_SetFrustum(camera->projection, -right, right, -top, top, near_z, far_z);
  camera->projection->coder.offset_2.y = view_angle;
  radians = (double)field_of_view * *(const double *)&table_34 * *(const double *)&pi_value *
            *(const double *)&table_35 * *(double *)degrees_to_half_radians;
  pixel_width = width >> 16;
  focal_length = (int)(*(const double *)&table_34 / tan(*(int *)&radians, AT(int, &radians, 4)) * (double)pixel_width *
                       *(const double *)&table_35 * *(const double *)&table_36);
  clip_right = pixel_width;
  clip_bottom = height >> 16;
  return Renderer_SetViewSize(near_z >> 16, far_z >> 16);
}

void CameraNode_SetPerspectiveAndRefresh(CameraNode *camera, int width, int height, int field_of_view, int near_z,
                                         int far_z) {
  CameraNode_SetPerspective(camera, width, height, field_of_view, near_z, far_z);
  Camera_UpdateAxes2((Camera *)camera);
}

Matrix *CameraNode_Destroy(CameraNode *camera, int free_memory) {
  Matrix *result;

  camera->methods[0] = (int *)CameraNode_methods;
  result = SceneNode_Destroy((SceneNode *)camera, 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)camera);
  }
  return result;
}

void Frustum_ExtractPlanes(Matrix *frustum, Matrix7 *matrix, int normalize) {
  frustum->vector.x = (AnyData *)&matrix->unknown_c[matrix->unknown_0];
  frustum->vector.y = (AnyData *)&matrix->unknown_1c[matrix->unknown_10];
  frustum->vector.z = (int)matrix->camera_node + matrix->unknown_20;
  frustum->vector.w = (int)matrix->camera_node_2 + matrix->unknown_30;
  frustum->vector_2.x = (AnyData *)((int)matrix->unknown_c - matrix->unknown_0);
  frustum->vector_2.y = (AnyData *)((int)matrix->unknown_1c - matrix->unknown_10);
  frustum->vector_2.z = (int)matrix->camera_node - matrix->unknown_20;
  frustum->vector_2.w = (int)matrix->camera_node_2 - matrix->unknown_30;
  frustum->vector_3.x = (AnyData *)((int)matrix->unknown_c - matrix->unknown_4);
  frustum->vector_3.y = (AnyData *)((int)matrix->unknown_1c - matrix->unknown_14);
  frustum->vector_3.z = (int)matrix->camera_node - matrix->unknown_24;
  frustum->vector_3.w = (int)matrix->camera_node_2 - matrix->unknown_34;
  frustum->vector_4.x = (AnyData *)&matrix->unknown_c[matrix->unknown_4];
  frustum->vector_4.y = (AnyData *)&matrix->unknown_1c[matrix->unknown_14];
  frustum->vector_4.z = (int)matrix->camera_node + matrix->unknown_24;
  frustum->vector_4.w = (int)matrix->camera_node_2 + matrix->unknown_34;
  frustum->vector_5.x = (AnyData *)&matrix->unknown_c[matrix->unknown_8];
  frustum->vector_5.y = (AnyData *)&matrix->unknown_1c[matrix->unknown_18];
  frustum->vector_5.z = (int)matrix->camera_node + matrix->unknown_28;
  frustum->vector_5.w = (int)matrix->camera_node_2 + matrix->unknown_38;
  frustum->coder.range_step = (int)matrix->unknown_c - matrix->unknown_8;
  frustum->coder.link.x = (int)matrix->unknown_1c - matrix->unknown_18;
  frustum->coder.link.y = (int)matrix->camera_node - matrix->unknown_28;
  frustum->coder.link.z = (int)matrix->camera_node_2 - matrix->unknown_38;
  if (normalize == 1) {
    Vec4_Normalize(&frustum->vector);
    Vec4_Normalize(&frustum->vector_2);
    Vec4_Normalize(&frustum->vector_3);
    Vec4_Normalize(&frustum->vector_4);
    Vec4_Normalize(&frustum->vector_5);
    Vec4_Normalize((Vector *)&frustum->coder.range_step);
    return;
  }
}

// Says whether a box is outside the view, partly in it or wholly in it.
int Frustum_TestBox(Frustum *frustum, Vec3 *corners) {
  Planes2 *planes;
  int plane_index;
  int corner_index;
  int side;
  int inside_corners;
  int fully_inside_planes;
  int is_all_inside;
  int result;

  planes = frustum->planes;
  plane_index = 0;
  fully_inside_planes = 0;
  do {
    corner_index = 0;
    inside_corners = 8;
    is_all_inside = 1;
    do {
      side = Plane_ClassifyPoint((Plane *)&planes[plane_index + 2], &corners[corner_index]);
      corner_index = (short)(corner_index + 1);
      if (side == -1) {
        inside_corners = (inside_corners - 1) << 16;
      } else {
        continue;
      }
      inside_corners >>= 16;
      is_all_inside = 0;
    } while (corner_index < 8);
    if (inside_corners != 0) {
      plane_index = (short)(plane_index + 1);
      fully_inside_planes += is_all_inside;
      continue;
    }
    result = 0;
  report:;
    if (result != 0) {
      return 1;
    }
    return 0;
  } while (plane_index < 6);
  if (fully_inside_planes == 6) {
    result = 1;
  } else {
    result = 2;
  }
  goto report;
}

int Plane_ClassifyPoint(Plane *plane, Vec3 *point) {
  long long product_x;
  long long product_y;
  long long product_z;
  int high_sum;
  unsigned char carry;
  long long term_z;
  long long term_y;
  long long term_x;

  product_x = ((long long)plane->normal_x >> 1) * ((long long)point->x >> 1);
  term_x = product_x >> 14;
  product_y = ((long long)plane->normal_y >> 1) * ((long long)point->y >> 1);
  term_y = product_y >> 14;
  product_z = ((long long)plane->normal_z >> 1) * ((long long)point->z >> 1);
  term_z = product_z >> 14;
  high_sum = ((int)(product_x >> 32) >> 14) + ((int)(product_y >> 32) >> 14) +
             ((unsigned int)((int)term_y + (int)term_x) < (unsigned int)term_y) + ((int)(product_z >> 32) >> 14) +
             ((unsigned int)((int)term_z + ((int)term_y + (int)term_x)) < (unsigned int)term_z) +
             (plane->offset >> 31) +
             ((unsigned int)((int)term_z + ((int)term_y + (int)term_x) + plane->offset) <
              (unsigned int)((int)term_z + ((int)term_y + (int)term_x)));
  if (term_z + (term_y + term_x) + (long long)plane->offset < *(long long *)table_26) {
    return -1;
  }
  carry = *(unsigned int *)table_26 < (unsigned int)((int)term_z + ((int)term_y + (int)term_x) + plane->offset);
  if (*(const int *)&table_27 - (high_sum + carry) < 0 !=
      (*(const int *)&table_27 < high_sum != *(const int *)&table_27 - high_sum < 0 !=
       (*(const int *)&table_27 - high_sum < carry != *(const int *)&table_27 - high_sum - carry < 0))) {
    return 1;
  }
  return 0;
}

int Plane_DistanceToPoint(Plane *plane, Point8 *point) {
  return FIXED_MUL(plane->normal_z, point->unknown_8) +
         (FIXED_MUL(plane->normal_y, point->unknown_4) + FIXED_MUL(plane->normal_x, point->unknown_0)) + plane->offset;
}

int SetThreeValues(int *object, int first, int second, int third) {
  int *first_target;
  int *second_target;
  int *third_target;

  first_target = object;
  VCALL(first_target, ENTITY_HANDLE_MESSAGE)(first_target, first);
  second_target = object;
  VCALL(second_target, ENTITY_UPDATE_FLOOR_HEIGHT)(second_target, second);
  third_target = object;
  return VCALL(third_target, ENTITY_SET_NAME)(third_target, third);
}
