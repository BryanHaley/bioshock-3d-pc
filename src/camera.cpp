// The player's camera: following, looking, shaking and zooming.

#include "bioshock.h"

Camera::Camera(GameEngine *engine) {
  BoneAnimation *animator;

  this->engine = engine;
  this->animator = NULL;
  animator = (BoneAnimation *)operator new(124);
  if (animator != NULL) {
    animator->engine = engine;
    animator->is_paused = 0;
    animator->is_looping = 0;
    animator->clip_index = -1;
    animator->unknown_c = 0;
    animator->time = 0;
    animator->unknown_18 = 0;
    AT(int *, animator, 0) = (int *)BoneAnimation_methods;
    animator->is_finished = 0;
    Matrix_Create((Matrix *)((int)animator + 36));
    animator->unknown_68 = (int)List13_methods;
    animator->unknown_78 = 16;
    animator->unknown_74 = 0;
    animator->unknown_6c = (Block151 *)MALLOC(0);
    animator->unknown_70 = 0;
    animator->is_finished = 0;
  }
  this->animator = animator;
}

// Eases the camera a little towards where it should be looking from.
void Camera::Follow(Vec3 *target_position, TurnData *turn) {
  Vec3 target;
  Quaternion turn_y;
  Quaternion turn_x;
  Quaternion turn_z;
  Quaternion facing;
  Quaternion rotation;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int step[2];
    int rotation_z[1];
    Vec3 offset;
  } together;
  auto &step = together.step;
  auto &rotation_z = together.rotation_z;
  auto &offset = together.offset;
#else
  Vec3 offset;
  int rotation_z[1];
  int step[2];
#endif
  Vec3 new_position;
  char *angle_x;
  char *angle_z;
  char *duration;
  int target_y;
  int camera_y;
  int target_z;
  int camera_z;
  Camera *camera_object;
  Camera *camera_object2;
  Camera *camera_object3;

  target.x = target_position->x;
  target.y = target_position->y;
  target.z = target_position->z;
  angle_x = turn->angle_x;
  angle_z = turn->angle_z;
  duration = turn->duration;
  Quaternion_Create(&turn_y, 0, (int)turn->unknown_4, 0, (int)duration);
  Quaternion_Create(&turn_x, (int)angle_x, 0, 0, (int)duration);
  Quaternion_Create(&turn_z, 0, 0, (int)angle_z, (int)duration);
  facing.x = forward.x;
  facing.y = forward.y;
  facing.z = forward.z;
  facing.w = 0x10000;
  rotation.Slerp((Quaternion *)((int)this + 228), &facing, &turn_y, (int)engine);
  ((Quaternion *)((int)this + 228))->Copy(&rotation);
  camera_object = this;
  camera_object->Yaw((CameraNode *)AT(Quaternion, this, 228).w);
  rotation.Slerp((Quaternion *)((int)this + 228), &facing, &turn_x, (int)engine);
  ((Quaternion *)((int)this + 228))->Copy(&rotation);
  camera_object2 = this;
  camera_object2->Pitch((CameraNode *)AT(Quaternion, this, 228).w);
  rotation.x = forward.x;
  rotation.y = forward.y;
  rotation.z = forward.z;
  rotation.w = 0x10000;
  ((Quaternion *)rotation_z)->Slerp((Quaternion *)((int)this + 228), &rotation, &turn_z, (int)engine);
  ((Quaternion *)((int)this + 228))->Copy((Quaternion *)rotation_z);
  camera_object3 = this;
  camera_object3->Roll((CameraNode *)AT(Quaternion, this, 228).w);
  if (position.Equals(&target) == 0) {
    target_y = target.y;
    camera_y = position.y;
    target_z = target.z;
    camera_z = position.z;
    offset.x = target.x - position.x;
    offset.y = target_y - camera_y;
    offset.z = target_z - camera_z;
    ((Vec3 *)step)->Scale(&offset, 16384);
    new_position.Add(&position, (Vec3 *)step);
    position.Copy2(&new_position);
  }
}

int Camera::GetAnimation() { return AnimatedModel_GetCurrentAnimation((int)animator); }

void Vec3::GetDirection(PlayerCamera *camera) {
  Vec3 *source;

  source = &camera->forward;
  x = source->x;
  y = source->y;
  z = source->z;
}

void Vec3::GetForwardVector(CameraPath *camera) {
  Vec3 *source;

  camera->source = -camera->unknown_74;
  camera->unknown_bc = -camera->unknown_84;
  camera->unknown_c0 = -camera->unknown_94;
  source = (Vec3 *)&camera->source;
  x = source->x;
  y = source->y;
  z = source->z;
}

CameraNode *PlayerCamera::GetPitch() {
  CameraNode *pitch;

  pitch = (CameraNode *)((int)ArcCos(forward.y) - 0x5a0000);
  this->pitch = (int)pitch;
  return pitch;
}

void Vec3::GetPosition(PlayerCamera *camera) {
  Vec3 *source;

  source = &camera->position;
  x = source->x;
  y = source->y;
  z = source->z;
}

void Camera_GetViewPosition(Vec3 *position, Camera *camera) {
  Vec3 *offset;
  int offset_y;
  char *base_y;
  char *base_z;
  int offset_z;

  offset = (Vec3 *)((int)camera + 256);
  offset_y = offset->y;
  base_y = (char *)camera->position.y;
  base_z = (char *)camera->position.z;
  offset_z = offset->z;
  position->x = camera->position.x + offset->x;
  position->y = (int)&base_y[offset_y];
  position->z = (int)&base_z[offset_z];
}

int Camera::GetYaw() {
  CameraNode *yaw;

  if (forward.x >= 0) {
    yaw = ArcCos(forward.z);
  } else {
    yaw = (CameraNode *)(0xb40000 - (int)ArcCos(forward.z) + 0xb40000);
  }
  this->yaw = yaw;
  return -(int)yaw;
}

int Camera::LoadAnimation(int *file_name) {
  int path;
  int failed_path;
  int loaded;
  Matrix *transform;
  int loaded_path;

  path = 0;
  String_CreateFromPrefix((PrefixString *)&path, file_name, 0);
  animator->camera = this;
  if (animator->Load(&path) == 0) {
    failed_path = path;
    loaded = 0;
    FREE(failed_path);
  } else {
    transform = (Matrix *)(int *)((int)this + 108);
    MEMSET(transform, 0, 64);
    unknown_6c.camera_node_2 = 0x10000;
    unknown_6c.depth_scale = 0x10000;
    unknown_6c.scale_y = 0x10000;
    *(int *)transform = 0x10000;
    loaded_path = path;
    loaded = 1;
    FREE(loaded_path);
  }
  return loaded;
}

void PlayerCamera::Move(Vec3 *velocity, Vec3 *rotation) {
  Vec3 velocity_copy;
  int turn_z;
  BrewHelpers *helpers;
  int turn_x;
  int turn_y;
  int zero;
  PlayerCamera *moved_camera;

  velocity_copy.x = velocity->x;
  velocity_copy.y = velocity->y;
  velocity_copy.z = velocity->z;
  turn_z = rotation->z;
  helpers = (BrewHelpers *)GET_HELPER();
  turn_x = rotation->x;
  turn_y = rotation->y;
  zero = 0;
  if (turn_z != 0) {
    helpers->GetAppInstance()->game->level->player->needs_axis_update = zero;
  } else {
    helpers->GetAppInstance()->game->level->player->needs_axis_update = 1;
  }
  view_offset.Copy2(&velocity_copy);
  moved_camera = this;
  moved_camera->SetAngles((SceneNode *)turn_x, turn_y, turn_z);
}

void PlayerCamera::MoveForward(int distance) {
  int step;

  step = distance >> 6;
  position.x += ((forward.x >> 6) * step >> 10) * 64;
  position.z += ((forward.z >> 6) * step >> 10) * 64;
}

int OrientedNode::Pitch(CameraNode *angle) {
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
  rotation.FromAxisAngle((unsigned int)angle, &right);
  forward.x = this->forward.x;
  forward.y = this->forward.y;
  forward.z = this->forward.z;
  forward.w = 0;
  product.Multiply(&forward, &rotation);
  result.Copy(&product);
  this->forward.x = result.x;
  this->forward.y = result.y;
  this->forward.z = result.z;
  ((Camera *)this)->UpdateAxes(2);
}

int Camera::PlayAnimation(unsigned int animation, int speed, int is_looping) {
  Track *track;
  unsigned int part_index;
  Track *end_track;
  unsigned int event_index;
  Part2 *part;
  Track *track_again;
  Part2 *part_again;

  if (*(unsigned int *)&animator->unknown_70 < animation) {
    return 0;
  }
  animator->Method5(animation, is_looping, 0, 0);
  animator->is_looping = speed;
  part_index = 0;
  while (AT(unsigned int, (track = (Track *)((int)animator->unknown_6c + animation * 4))->byte_keys, 36) > part_index) {
    part = (Part2 *)(AT(int, track->byte_keys, 32) + part_index * 4);
    part->unknown_0->unknown_3c = 0;
    track_again = (Track *)((int)animator->unknown_6c + animation * 4);
    part_again = (Part2 *)(AT(int, track_again->byte_keys, 32) + part_index * 4);
    part_index++;
    part_again->unknown_0->unknown_38 = 0;
  }
  event_index = 0;
  for (;;) {
    end_track = (Track *)((int)animator->unknown_6c + animation * 4);
    if (AT(unsigned int, end_track->byte_keys, 56) <= event_index) {
      break;
    }
    event_index++;
    AT(int, end_track->byte_keys, 24) = 0;
  }
  return 1;
}

void Camera::Reposition(int step_back) {
  Vec3 position;
  Vec3 stepped_position;
  Vec3 *camera_position;
  int camera;
  Vec3 *source;

  if (step_back == 0) {
    Entity_GetPreviousPosition(&position, (Entity *)this);
    camera_position = &AT(Camera *, this, 696)->position;
    source = &position;
  } else {
    camera = (int)AT(Camera *, this, 696);
    position.Scale((Vec3 *)(camera + 196), -327680);
    camera_position = (Vec3 *)(camera + 172);
    stepped_position.Add(camera_position, &position);
    source = &stepped_position;
  }
  camera_position->Copy2(source);
}

void PlayerCamera::ResetForward(int angle) {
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
  rotation.FromAxisAngle(angle, &right);
  axis.y = 0;
  axis.x = 0x10000;
  axis.z = 0;
  axis.w = 0;
  product.Multiply(&axis, &rotation);
  result.Copy(&product);
  forward.x = result.x;
  forward.y = result.y;
  forward.z = result.z;
  UpdateAxes2();
}

void PlayerCamera::ResetUp(int angle) {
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
  rotation.FromAxisAngle(angle, &forward);
  axis.x = 0;
  axis.y = 0;
  axis.z = 0x10000;
  axis.w = 0;
  product.Multiply(&axis, &rotation);
  result.Copy(&product);
  up.x = result.x;
  up.y = result.y;
  up.z = result.z;
  UpdateAxes2();
}

int OrientedNode::Roll(CameraNode *angle) {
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
  rotation.FromAxisAngle((unsigned int)angle, &forward);
  up.x = this->up.x;
  up.y = this->up.y;
  up.z = this->up.z;
  up.w = 0;
  product.Multiply(&up, &rotation);
  result.Copy(&product);
  this->up.x = result.x;
  this->up.y = result.y;
  this->up.z = result.z;
  ((Camera *)this)->UpdateAxes(3);
}

void Camera::Rotate(int angle, Vec3 *axis) {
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
  rotation.FromAxisAngle(angle, &axis_copy);
  direction.x = forward.x;
  direction.y = forward.y;
  direction.z = forward.z;
  direction.w = 0;
  product.Multiply(&direction, &rotation);
  rotated.Copy(&product);
  product.Multiply(&rotation, &direction);
  Quaternion_Create(&conjugate, -rotation.x, -rotation.y, -rotation.z, rotation.w);
  conjugate.w = rotation.w;
  inverse.x = conjugate.x;
  inverse.y = conjugate.y;
  inverse.z = conjugate.z;
  inverse.w = conjugate.w;
  result.Multiply(&product, &inverse);
  ((Quaternion *)((int)this + 228))->Copy(&result);
  forward.x = rotated.x;
  forward.y = rotated.y;
  forward.z = rotated.z;
  UpdateAxes2();
}

void Camera::SetDirectionByAngle(int angle) {
  Quaternion rotation;

  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  rotation.w = 0x10000;
  rotation.FromAxisAngle(angle, &up);
  forward.x = rotation.x;
  forward.y = rotation.y;
  forward.z = rotation.z;
  UpdateAxes2();
}

void Camera::SetForward(int x, int y, int z) {
  forward.x = x;
  forward.y = y;
  forward.z = z;
}

void Camera::SetUp(int x, int y, int z) {
  up.x = x;
  up.y = y;
  up.z = z;
}

void PlayerCamera::SetVelocity(Vec3 *velocity) {
  Vec3 copy;

  copy.x = velocity->x;
  copy.y = velocity->y;
  copy.z = velocity->z;
  view_offset.Copy2(&copy);
}

void Camera::SetYaw2(int angle) {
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
  yaw = (CameraNode *)angle;
  if (!is_within_turn) {
    yaw = (CameraNode *)(angle - 0x1680000);
  }
  rotation.FromAxisAngle(angle, &up);
  vector.x = forward.x;
  vector.y = forward.y;
  vector.z = forward.z;
  vector.w = 0;
  product.Multiply(&rotation, &vector);
  result.Copy(&product);
  product.Conjugate(&rotation);
  rotated.Multiply(&result, &product);
  result.Copy(&rotated);
  result.Normalize();
  forward.x = result.x;
  forward.y = result.y;
  forward.z = result.z;
  self_camera = this;
  self_camera->SetView(0);
}

void PlayerCamera::StartShake(int kind) {
  if (animation_state != 6) {
    animation_state = (signed char)kind;
  }
  animation_length = 100;
  animation_frame = 0;
}

void Camera::Turn(int angle) {
  Quaternion turn;
  Quaternion facing;
  Quaternion turned;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int scratch[1];
    Vec3 side;
  } together;
  auto &scratch = together.scratch;
  auto &side = together.side;
#else
  Vec3 side;
  int scratch[1];
#endif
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
  new_heading = (int)yaw + angle;
  is_within_range = new_heading <= 0x1000000;
  if (new_heading >= 0x1000000) {
    is_within_range = new_heading - 0x1000000 <= 0x670000;
  }
  yaw = (CameraNode *)new_heading;
  if (!is_within_range) {
    yaw = (CameraNode *)(new_heading - 0x1680000);
  }
  turn.FromAxisAngle(angle, &up);
  turn.Normalize();
  facing.x = forward.x;
  facing.y = forward.y;
  facing.z = forward.z;
  facing.w = 0;
  ((Quaternion *)scratch)->Multiply(&turn, &facing);
  turned.Copy((Quaternion *)scratch);
  ((Quaternion *)scratch)->Conjugate(&turn);
  product.Multiply(&turned, (Quaternion *)scratch);
  turned.Copy(&product);
  turned.Normalize();
  forward.x = turned.x;
  forward.y = turned.y;
  forward.z = turned.z;
  side.Cross(&forward, &up);
  right.Copy2(&side);
  right.Normalize();
  camera_object = this;
  camera_object->SetView(0);
}

char *Camera::UpdateAxes(int changed_axis) {
  Vec3 product;
  Vec3 *up;
  Vec3 *forward;
  Vec3 *right;
  Vec3 *destination;

  up = &this->up;
  forward = &this->forward;
  right = &this->right;
  switch (changed_axis) {
  case 1:
  case 3:
    product.Cross(forward, up);
    destination = right;
    destination->Copy2(&product);
    break;
  case 2:
    product.Cross(right, forward);
    destination = up;
    destination->Copy2(&product);
    break;
  }
  up->Normalize();
  forward->Normalize();
  return (char *)right->Normalize();
}

void SceneNode::UpdateAxes2() {
  Vec3 up;
  Vec3 cross;

  up.x = this->up.x;
  up.y = this->up.y;
  up.z = this->up.z;
  up.Normalize();
  forward.Normalize();
  cross.Cross(&forward, &up);
  right.Copy2(&cross);
  right.Normalize();
  cross.Cross(&right, &forward);
  this->up.Copy2(&cross);
  this->up.Normalize();
}

char *Camera::UpdateRoll() {
  CameraNode *roll;

  if (up.y >= 0) {
    roll = ArcCos(right.y);
  } else {
    roll = (CameraNode *)(0xb40000 - (int)ArcCos(right.y) + 0xb40000);
  }
  this->roll = (int)roll;
  return NULL;
}

int OrientedNode::Yaw(CameraNode *angle) {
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
  rotation.FromAxisAngle((unsigned int)angle, &up);
  forward.x = this->forward.x;
  forward.y = this->forward.y;
  forward.z = this->forward.z;
  forward.w = 0;
  product.Multiply(&forward, &rotation);
  result.Copy(&product);
  this->forward.x = result.x;
  this->forward.y = result.y;
  this->forward.z = result.z;
  ((Camera *)this)->UpdateAxes(1);
}

Camera::~Camera() { delete animator; }

PlayerCamera::PlayerCamera(GameEngine *engine) {
  Vec3 offset;
  Vec3 *view_offset;

  offset.y = 0xb0000;
  offset.x = 0;
  offset.z = 0;
  view_offset = &this->view_offset;
  eye_offset.Copy2(&offset);
  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  view_offset->Copy2(&offset);
}

void Camera::ApplyStoredView() {
  int world[16];

  Renderer_SetMatrixMode(0)->LoadIdentity();
  Matrix_Create((Matrix *)world);
  ((Matrix *)world)->Assign((Matrix *)projection);
  ((Matrix *)((int)this + 4))->Assign(((Matrix *)world)->Apply((int)this + 108));
  ((Matrix *)((int)this + 108))->MultMatrix();
  projection->ExtractPlanes((Matrix *)((int)this + 4), 0);
  Matrix_Destroy((Matrix *)world, 0);
}

void PlayerCamera::ApplyView() {
  Renderer_SetMatrixMode(0)->LoadIdentity();
  UpdateView();
  projection->ExtractPlanes((Matrix *)((int)this + 4), 0);
}

void PlayerCamera::ApplyViewTurned() {
  Renderer_SetMatrixMode(0)->LoadIdentity();
  UpdateViewTurned();
  projection->ExtractPlanes((Matrix *)((int)this + 4), 0);
}

void PlayerCamera::ClearShake() {
  Vec3 offset;

  SetRotation(0, 0, 0);
  offset.x = 0;
  offset.y = 0;
  offset.z = 0;
  view_offset.Copy2(&offset);
}

void PlayerCamera::SetPose(int offset_x, int offset_y, int offset_z, int yaw, int roll, int pitch) {
  Vec3 offset;
  int zero;
  App *(*get_app)(...);

  offset.x = offset_x;
  offset.y = offset_y;
  offset.z = offset_z;
  zero = 0;
  get_app = (App * (*)(...)) GET_HELPER()->GetAppInstance;
  if (roll != 0) {
    get_app()->game->level->player->needs_axis_update = zero;
  } else {
    get_app()->game->level->player->needs_axis_update = 1;
  }
  view_offset.Copy2(&offset);
  SetRotation(pitch, yaw, roll);
}

void PlayerCamera::SetPosition(int x, int y, int z) {
  position.x = x;
  position.y = y;
  position.z = z;
}

int PlayerCamera::SetRotation(int pitch, int yaw, int roll) {
  return ((PlayerCamera *)(int *)this)->SetThreeValues(pitch, yaw, roll);
}

int PlayerCamera::SetView(int) {
  Vec3 vector;

  UpdateShake();
  vector.Add(&position, &eye_offset);
  position.Copy2(&vector);
  vector.Add(&position, &view_offset);
  position.Copy2(&vector);
  vector.Scale(&right, -65536);
  left.Copy2(&vector);
  position.y += 0x10000;
  OrientedNode::SetView(0);
  position.y -= 0x10000;
  vector.Subtract(&position, &view_offset);
  position.Copy2(&vector);
  vector.Subtract(&position, &eye_offset);
  position.Copy2(&vector);
  GetApp()->game->level->player->needs_axis_update = 1;
}

void PlayerCamera::UpdateFollow() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int view[10];
    Vec3 position;
    Vec3 offset;
  } together;
  auto &view = together.view;
  auto &position = together.position;
  auto &offset = together.offset;
#else
  Vec3 offset;
  Vec3 position;
  int view[10];
#endif
  int world[16];
  FollowTarget *target;
  int *target_position;
  int target_y;
  int offset_y;
  int target_z;
  int offset_z;
  PlayerCamera *self;

  self = this;
  self->SetAngles(yaw, pitch, roll);
  target = follow_target;
  target_position = (int *)((int)target + 68);
  offset.Scale(&forward, -left.x);
  target_y = target->target_y;
  offset_y = offset.y;
  target_z = target->target_z;
  offset_z = offset.z;
  position.x = *target_position + offset.x;
  position.y = target_y + offset_y;
  position.z = target_z + offset_z;
  this->position.Copy2(&position);
  memcpy(view, (void *)view_template_follow, 64);
  *view = right.x;
  view[1] = up.x;
  view[2] = -forward.x;
  view[4] = right.y;
  view[5] = up.y;
  view[6] = -forward.y;
  view[8] = right.z;
  view[9] = up.z;
  position.x = -forward.z;
  position.z = -(FIXED_MUL(right.z, this->position.z) +
                 (FIXED_MUL(right.y, this->position.y) + FIXED_MUL(right.x, this->position.x)));
  offset.x =
      -(FIXED_MUL(up.z, this->position.z) + (FIXED_MUL(up.y, this->position.y) + FIXED_MUL(up.x, this->position.x)));
  offset.y = FIXED_MUL(forward.z, this->position.z) +
             (FIXED_MUL(forward.y, this->position.y) + FIXED_MUL(forward.x, this->position.x));
  Renderer_SetMatrixMode(0)->LoadIdentity();
  Matrix_Copy((int)this + 108, (Matrix *)view);
  Matrix_Create((Matrix *)world);
  ((Matrix *)world)->Assign((Matrix *)projection);
  ((Matrix *)((int)this + 4))->Assign(((Matrix *)((int)this + 108))->Apply((int)world));
  ((Matrix *)view)->MultMatrix();
  projection->ExtractPlanes((Matrix *)((int)this + 4), 0);
  Matrix_Destroy((Matrix *)world, 0);
}

// Plays the scripted camera jolts, one step per frame.
void PlayerCamera::UpdateShake() {
  unsigned char frame;
  int shake_yaw;
  int shake_roll;
  int shake_pitch;
  unsigned char old_frame;

  if (animation_state != 1 && animation_state != 2) {
    frame = *(signed char *)&animation_frame;
    switch (animation_state) {
    case 6:
      if (frame != 14) {
        if (frame + 1 <= 15) {
          if (frame == 0) {
            animation_length = 19;
            animation_frame = 10;
            shake_roll = 46340;
          apply_roll:;
            shake_yaw = 0;
            shake_pitch = 0;
            SetPose(0, 0, 0, shake_yaw, shake_roll, shake_pitch);
          } else if (frame == 11 || frame == 12 || frame == 13) {
            shake_roll = 0;
            goto apply_roll;
          }
        } else if (frame != 15) {
          if (frame == 16) {
            shake_yaw = 0x5004f;
            shake_roll = -1200613;
            shake_pitch = -244046;
            SetPose(0, 0, 0, shake_yaw, shake_roll, shake_pitch);
          } else if (frame == 17) {
            shake_yaw = 0x5990cb;
            shake_roll = -5706804;
            shake_pitch = -4623945;
            SetPose(0, 0, 0, shake_yaw, shake_roll, shake_pitch);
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
      animation_length = 1;
      SetRotation(0, -131072, 0);
      break;
    }
  }
  old_frame = *(signed char *)&animation_frame;
  animation_frame = (signed char)(old_frame + 1);
  if ((unsigned int)((old_frame + 1) & 255) >= animation_length) {
    animation_state = 0;
    animation_frame = 100;
  }
}

void PlayerCamera::UpdateView() {
  int view[16];
  int world[16];

  memcpy(view, (void *)view_template, 64);
  *view = right.x;
  view[1] = up.x;
  view[2] = -forward.x;
  view[4] = right.y;
  view[5] = up.y;
  view[6] = -forward.y;
  view[8] = right.z;
  view[9] = up.z;
  view[10] = -forward.z;
  view[12] = -((((right.x >> 6) * (position.x >> 6) >> 10) + ((right.y >> 6) * (position.y >> 6) >> 10) +
                ((right.z >> 6) * (position.z >> 6) >> 10)) *
               64);
  view[13] = -((((up.x >> 6) * (position.x >> 6) >> 10) + ((up.y >> 6) * (position.y >> 6) >> 10) +
                ((up.z >> 6) * (position.z >> 6) >> 10)) *
               64);
  view[14] = (((forward.x >> 6) * (position.x >> 6) >> 10) + ((forward.y >> 6) * (position.y >> 6) >> 10) +
              ((forward.z >> 6) * (position.z >> 6) >> 10)) *
             64;
  Matrix_Copy((int)this + 108, (Matrix *)view);
  Matrix_Create((Matrix *)world);
  ((Matrix *)world)->SetIdentity();
  ((Matrix *)world)->Assign((Matrix *)projection);
  ((Matrix *)((int)this + 4))->Assign(((Matrix *)world)->Apply((int)this + 108));
  ((Matrix *)view)->MultMatrix();
  Matrix_Destroy((Matrix *)world, 0);
}

void OrientedNode::UpdateViewFrom(Vec3 *unused, Vec3 *eye, Vec3 *up) {
  int view[16];
  int world[16];

  memcpy(view, (void *)view_template_from, 64);
  *view = right.x;
  view[1] = up->x;
  view[2] = -forward.x;
  view[4] = right.y;
  view[5] = up->y;
  view[6] = -forward.y;
  view[8] = right.z;
  view[9] = up->z;
  view[10] = -forward.z;
  view[12] = -(FIXED_MUL(right.z, eye->z) + (FIXED_MUL(right.y, eye->y) + FIXED_MUL(right.x, eye->x)));
  view[13] = -(FIXED_MUL(up->z, eye->z) + (FIXED_MUL(up->y, eye->y) + FIXED_MUL(up->x, eye->x)));
  view[14] = FIXED_MUL(forward.z, eye->z) + (FIXED_MUL(forward.y, eye->y) + FIXED_MUL(forward.x, eye->x));
  Renderer_SetMatrixMode(0)->LoadIdentity();
  Matrix_Copy((int)this + 108, (Matrix *)view);
  Matrix_Create((Matrix *)world);
  ((Matrix *)world)->Assign((Matrix *)projection);
  ((Matrix *)((int)this + 4))->Assign(((Matrix *)world)->Apply((int)this + 108));
  ((Matrix *)view)->MultMatrix();
  projection->ExtractPlanes((Matrix *)((int)this + 4), 0);
  Matrix_Destroy((Matrix *)world, 0);
}

int OrientedNode::SetView(int unused) {
  Vec3 target;
  int z;

  target.x = position.x;
  target.y = position.y;
  z = position.z;
  target.z = z;
  target.z = z + 0x10000;
  UpdateViewFrom(&target, &position, &up);
}

void PlayerCamera::UpdateViewTurned() {
  int view[16];
  int turn[16];
  int world[16];

  memcpy(view, (void *)view_template_turned, 64);
  *view = right.x;
  view[1] = up.x;
  view[2] = -forward.x;
  view[4] = right.y;
  view[5] = up.y;
  view[6] = -forward.y;
  view[8] = right.z;
  view[9] = up.z;
  view[10] = -forward.z;
  view[12] = -((((right.x >> 6) * (position.x >> 6) >> 10) + ((right.y >> 6) * (position.y >> 6) >> 10) +
                ((right.z >> 6) * (position.z >> 6) >> 10)) *
               64);
  view[13] = -((((up.x >> 6) * (position.x >> 6) >> 10) + ((up.y >> 6) * (position.y >> 6) >> 10) +
                ((up.z >> 6) * (position.z >> 6) >> 10)) *
               64);
  view[14] = (((forward.x >> 6) * (position.x >> 6) >> 10) + ((forward.y >> 6) * (position.y >> 6) >> 10) +
              ((forward.z >> 6) * (position.z >> 6) >> 10)) *
             64;
  Matrix_Create((Matrix *)turn);
  ((Matrix *)turn)->SetIdentity();
  turn[1] = 0x10000;
  turn[4] = -65536;
  *turn = 0;
  turn[5] = 0;
  Matrix_Copy((int)this + 108, (Matrix *)view);
  ((Matrix *)((int)this + 108))->Assign(((Matrix *)turn)->Apply((int)this + 108));
  Matrix_Create((Matrix *)world);
  ((Matrix *)world)->SetIdentity();
  ((Matrix *)world)->Assign((Matrix *)projection);
  ((Matrix *)((int)this + 4))->Assign(((Matrix *)world)->Apply((int)this + 108));
  ((Matrix *)((int)this + 108))->MultMatrix();
  Matrix_Destroy((Matrix *)world, 0);
  Matrix_Destroy((Matrix *)turn, 0);
}

PlayerCamera::~PlayerCamera() {}

CameraNode::CameraNode(int engine) {
  unknown_e4 = 2;
  unknown_dc = 0;
  unknown_e0 = 2;
  unknown_e8 = 0;
  this->engine = engine;
}

void CameraNode_GetOrbitOffset(Vec3 *offset, CameraNode *angle, int angle_offset, int distance) {
  CameraNode *total_angle;
  int sine;
  int small_distance;
  int height;
  int cosine;

  total_angle = (CameraNode *)((int)angle + angle_offset);
  sine = (int)total_angle->FixedSin();
  small_distance = distance >> 6;
  height = 0;
  cosine = (int)((CameraNode *)(0x5a0000 - (int)total_angle))->FixedSin();
  offset->x = ((sine >> 6) * small_distance >> 10) * 64;
  offset->y = height;
  offset->z = ((cosine >> 6) * small_distance >> 10) * 64;
}

#ifdef PC
// What the last camera was set up with, to set it up again after the options change.
static int last_perspective[5];

void Camera_RefreshPerspective(Camera *camera) {
  const int *last = last_perspective;
  if (last[0] != 0) {
    camera->SetPerspective(last[0], last[1], last[2], last[3], last[4]);
  }
}
#endif

int SceneNode::SetPerspective(int width, int height, int field_of_view, int near_z, int far_z) {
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

#ifdef PC
  const int settings[] = {width, height, field_of_view, near_z, far_z};
  memcpy(last_perspective, settings, sizeof(settings));

  // The player sees 60 degrees unless the options say otherwise; cutscenes stay as they were made.
  if (field_of_view == 0x3c0000) {
    field_of_view += extra_field_of_view << 16;
  }
#endif
#ifdef PC
  // The view fills the whole picture: a wide one shows more at the sides, a high one more above and below.
  width = picture_width << 16;
  height = picture_height << 16;
#endif
  view_angle = field_of_view + 0x1e0000;
  half_angle = (double)((float)((double)view_angle * *&pi_value / *&table_33) * 0.5f);
#ifdef PC
  sine = sin(half_angle);
  cosine = cos(half_angle);
#else
  sine = sin(*(int *)&half_angle, AT(int, &half_angle, 4));
  cosine = cos(*(int *)&half_angle, AT(int, &half_angle, 4));
#endif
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
  ((CameraNode *)((int)(field_of_view + ((unsigned int)(field_of_view + 0x3c0000) >> 31) + 0x3c0000) >> 1))->FixedTan();
  top = (int)((float)near_z * (float)sine / (float)cosine);
#ifdef PC
  if (picture_height * SCREEN_WIDTH > picture_width * SCREEN_HEIGHT) {
    top = (int)((long long)top * picture_height * SCREEN_WIDTH / (picture_width * SCREEN_HEIGHT));
  }
#endif
  right = ((aspect >> 6) * (top >> 6) >> 10) * 64;
  Renderer_SetMatrixMode(1)->LoadIdentity();
  projection->SetFrustum(-right, right, -top, top, near_z, far_z);
  (*(BoundingBox *)&projection->vector_5.sin_x).offset_2.y = view_angle;
#ifdef PC
  radians = (double)field_of_view * table_34 * pi_value * table_35 * degrees_to_half_radians;
#else
  radians = (double)field_of_view * *&table_34 * *&pi_value * *&table_35 * *(double *)degrees_to_half_radians;
#endif
  pixel_width = width >> 16;
  focal_length =
#ifdef PC
      (int)(table_34 / tan(radians) * (double)(SCREEN_WIDTH * picture_scale) * table_35 * table_36);
  const double NORMAL_VIEW = 0x3c0000;
  View_PlaceHands((float)(tan(radians * NORMAL_VIEW / field_of_view) / tan(radians)));
#else
      (int)(*&table_34 / tan(*(int *)&radians, AT(int, &radians, 4)) * (double)pixel_width * *&table_35 * *&table_36);
#endif
  clip_right = pixel_width;
  clip_bottom = height >> 16;
  return Renderer_SetViewSize(near_z >> 16, far_z >> 16);
}

int OrientedNode::SetPerspective(int width, int height, int field_of_view, int near_z, int far_z) {
  SceneNode::SetPerspective(width, height, field_of_view, near_z, far_z);
  ((Camera *)this)->UpdateAxes2();
}

CameraNode::~CameraNode() {}

void MatrixGroup::ExtractPlanes(Matrix *matrix, int normalize) {
  AT(AnyData *, &vector, 0) = (AnyData *)&((char *)matrix->w)[AT(int, matrix, 0)];
  vector.m = (int)(AnyData *)&((char *)matrix->unknown_1c)[matrix->m_3];
  vector.m_2 = (int)matrix->camera_node + matrix->last_row;
  vector.w = (int)matrix->camera_node_2 + matrix->x;
  AT(AnyData *, &(*(Matrix *)&vector.last_row), 0) = (AnyData *)((int)matrix->w - AT(int, matrix, 0));
  (*(Matrix *)&vector.last_row).m = (int)(AnyData *)((int)matrix->unknown_1c - matrix->m_3);
  (*(Matrix *)&vector.last_row).m_2 = (int)matrix->camera_node - matrix->last_row;
  (*(Matrix *)&vector.last_row).w = (int)matrix->camera_node_2 - matrix->x;
  AT(AnyData *, &vector_3, 0) = (AnyData *)((int)matrix->w - matrix->m);
  vector_3.m = (int)(AnyData *)((int)matrix->unknown_1c - matrix->scale_y);
  vector_3.m_2 = (int)matrix->camera_node - matrix->m_4;
  vector_3.w = (int)matrix->camera_node_2 - matrix->m_5;
  AT(AnyData *, &(*(Matrix *)&vector_3.last_row), 0) = (AnyData *)&((char *)matrix->w)[matrix->m];
  (*(Matrix *)&vector_3.last_row).m = (int)(AnyData *)&((char *)matrix->unknown_1c)[matrix->scale_y];
  (*(Matrix *)&vector_3.last_row).m_2 = (int)matrix->camera_node + matrix->m_4;
  (*(Matrix *)&vector_3.last_row).w = (int)matrix->camera_node_2 + matrix->m_5;
  AT(AnyData *, &vector_5, 0) = (AnyData *)&((char *)matrix->w)[matrix->m_2];
  vector_5.m = (int)(AnyData *)&((char *)matrix->unknown_1c)[matrix->sin_x];
  vector_5.m_2 = (int)matrix->camera_node + matrix->depth_scale;
  vector_5.w = (int)matrix->camera_node_2 + matrix->z;
  (*(BoundingBox *)&vector_5.sin_x).range_step = (int)matrix->w - matrix->m_2;
  (*(BoundingBox *)&vector_5.sin_x).link.x = (int)matrix->unknown_1c - matrix->sin_x;
  (*(BoundingBox *)&vector_5.sin_x).link.y = (int)matrix->camera_node - matrix->depth_scale;
  (*(BoundingBox *)&vector_5.sin_x).link.z = (int)matrix->camera_node_2 - matrix->z;
  if (normalize == 1) {
    vector.Normalize();
    ((Matrix *)&vector.last_row)->Normalize();
    vector_3.Normalize();
    ((Matrix *)&vector_3.last_row)->Normalize();
    vector_5.Normalize();
    ((Matrix *)&(*(BoundingBox *)&vector_5.sin_x).range_step)->Normalize();
    return;
  }
}

// Says whether a box is outside the view, partly in it or wholly in it.
int Camera::TestBox(Vec3 *corners) {
  MatrixGroup *planes;
  int plane_index;
  int corner_index;
  int side;
  int inside_corners;
  int fully_inside_planes;
  int is_all_inside;
  int result;

  planes = projection;
  plane_index = 0;
  fully_inside_planes = 0;
  do {
    corner_index = 0;
    inside_corners = 8;
    is_all_inside = 1;
    do {
      side = Plane_ClassifyPoint((Plane *)&((Planes2 *)planes)[plane_index + 2], &corners[corner_index]);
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
  if (*&table_27 - (high_sum + carry) < 0 != (*&table_27 < high_sum != *&table_27 - high_sum < 0 !=
                                              (*&table_27 - high_sum < carry != *&table_27 - high_sum - carry < 0))) {
    return 1;
  }
  return 0;
}

int Plane_DistanceToPoint(Plane *plane, Point8 *point) {
  return FIXED_MUL(plane->normal_z, point->unknown_8) +
         (FIXED_MUL(plane->normal_y, point->unknown_4) + FIXED_MUL(plane->normal_x, point->unknown_0)) + plane->offset;
}

int PlayerCamera::SetThreeValues(int first, int second, int third) {
  PlayerCamera *first_target;
  PlayerCamera *second_target;
  PlayerCamera *third_target;

  first_target = this;
  first_target->Yaw((CameraNode *)first);
  second_target = this;
  second_target->Pitch((CameraNode *)second);
  third_target = this;
  return third_target->Roll((CameraNode *)third);
}
