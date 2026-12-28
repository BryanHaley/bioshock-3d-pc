// Plays key-framed animations on animated models and fires their timed events.

#include "bioshock.h"

AnimatedModel::AnimatedModel(GameEngine *engine) : Model(engine) {
  int empty_name;
  unsigned int index;

  Array_Construct((int)(BoundingBox *)((int)this + 236), (int)this + 1260, 4, (int)Pointer_Create);
  index = 0;
  do {
    empty_name = (int)text_anager_heap_used_d;
    StringBuffer_Assign((String3 *)((int)this + index * 4 + 236), &empty_name);
    if (!1) {
      operator delete[]((void *)(int)text_anager_heap_used_d);
    }
    index = (index + 1) & 255;
  } while (index < 255);
  AT(int, this, 1260) = 0;
  AT(int, this, 1264) = 0;
}

int AnimatedModel::AddAnimationName(String *name) {
  int name_copy;
  int empty_name;
  int count;
  int empty_count;
  int empty_text_data;
  int name_data;
  int result;

  String_CopyConstruct((String *)&name_copy, name);
  if (engine->animations->Load((String *)&name_copy) != 0) {
    count = AT(int, this, 1260);
    AT(int, this, 1260) = count + 1;
    ((BoundingBox *)((int)this + count * 4 + 236))->StringAssign(&name_copy);
  } else {
    String_Create2((String *)&empty_name, (char *)table_51, NULL);
    empty_count = AT(int, this, 1260);
    AT(int, this, 1260) = empty_count + 1;
    ((BoundingBox *)((int)this + empty_count * 4 + 236))->StringAssign(&empty_name);
    empty_text_data = empty_name;
    FREE(empty_text_data);
  }
  name_data = name_copy;
  result = 1;
  FREE(name_data);
  return result;
}

// Walks the skeleton to find a bone and hangs another model on it.
int AnimatedModel::AttachToBone(Bone *bone, Attachment *attachment, int bone_id) {
  SkeletalModel *part;
  unsigned int needed;
  unsigned int new_capacity;
  int index;
  int visit_index;
  unsigned int i;
  SkeletalModel *attachment_part;
  int part_value;
  unsigned int j;
  BoneLink *child;
  Bone *found_bone;
  Attachment *node;

  if (*(short *)&bone->bone_id == bone_id) {
    found_bone = bone;
    found_bone->AddChild((Children *)attachment);
    part = (SkeletalModel *)meshes;
    needed = part->bones.count + 1;
    if (*(unsigned int *)&part->bones.capacity < needed) {
      new_capacity = part->bones.capacity + part->bones.grow_by;
      part->bones.capacity = new_capacity;
      if (new_capacity < needed) {
        part->bones.capacity = needed;
      }
      part->bones.children = (int)REALLOC(part->bones.children, part->bones.capacity * 4);
    }
    index = part->bones.count;
    part->bones.count = index + 1;
    *(int *)(part->bones.children + index * 4) = (int)attachment;
    visit_index = 0;
    do {
      *(int *)((int)this + visit_index * 4 + 1268) = 0;
      visit_index++;
    } while (visit_index < 256);
    node = attachment;
    if (VCALL(node, 16)(node) == 2) {
      for (i = 0; attachment->unknown_88 > i; i++) {
        attachment_part = (SkeletalModel *)((int)attachment->skeletal_model + 123 * i * 4);
        part_value = attachment_part->has_animated_mesh;
        if (part_value == 0) {
          attachment_part->CreateAnimatedMesh((Sprite *)(int *)part_value);
        }
      }
    }
    return 1;
  }
  *(int *)((int)this + *(short *)&bone->bone_id * 4 + 1268) = 1;
  for (j = 0; *(unsigned int *)&bone->children.count > j; j++) {
    child = (BoneLink *)&((Bone **)bone->children.children)[j];
    if (*(int *)((int)this + *(short *)&child->bone->bone_id * 4 + 1268) == 0 &&
        AttachToBone(child->bone, attachment, bone_id) != 0) {
      break;
    }
  }
  return 0;
}

void AnimatedModel_CopyForward(Vec3 *result, AnimatedModel *model) {
  Vec3 *axis;

  axis = &model->right;
  result->x = axis->x;
  result->y = axis->y;
  result->z = axis->z;
}

void AnimatedModel::FaceDirection(Vec3 *direction) {
  Vec3 axis;
  Vec3 cross;
  int y;
  int z;
  Vec3 *forward;
  int sign;

  y = direction->y;
  z = direction->z;
  this->forward.x = direction->x;
  this->forward.y = y;
  forward = &this->forward;
  this->forward.z = z;
  forward->Normalize();
  forward->Normalize();
  right.x = this->forward.x;
  right.y = this->forward.y;
  right.z = this->forward.z;
  axis.x = up.x;
  axis.y = up.y;
  axis.z = up.z;
  cross.Cross(&right, &axis);
  right.x = cross.x;
  right.y = cross.y;
  right.z = cross.z;
  right.Normalize();
  axis.z = 0x10000;
  axis.x = 0;
  axis.y = 0;
  if (((this->forward.x >> 6) * 1024 >> 10) * 64 >= 0) {
    sign = 1;
  } else {
    sign = -1;
  }
  yaw = (CameraNode *)((int)ArcCos((int)forward->Dot(&axis)) * sign);
}

int AnimatedModel::GetAnimationSlot() { return AT(int, this, 1264); }

Bone *AnimatedModel::GetBone(int bone_id) { return (Bone *)Skeleton_GetBone((int)meshes, bone_id); }

int Model::GetCurrentFrame(int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)meshes + 123 * part_index * 4);
  current = part->current_3;
  if (animation_type != 1) {
    if (animation_type == 2) {
      current = part->current_2;
    } else if (animation_type == 4) {
      current = part->current;
    }
  }
  if (part->unknown_1a8 >= current && current != -1) {
    entry = (Entry *)((int)part->unknown_1a4 + current * 4);
    track = (AnimationTrack *)entry->message;
    return track->time;
  }
  return 0;
}

void AnimatedModel_GetForward(Vec3 *forward, AnimatedModel *model) {
  Vec3 *source;

  source = &model->forward;
  forward->x = source->x;
  forward->y = source->y;
  forward->z = source->z;
}

int Model::GetFrameCount(int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)meshes + 123 * part_index * 4);
  current = part->current_3;
  if (animation_type != 1) {
    if (animation_type == 2) {
      current = part->current_2;
    } else if (animation_type == 4) {
      current = part->current;
    }
  }
  if (part->unknown_1a8 >= current && current != -1) {
    entry = (Entry *)((int)part->unknown_1a4 + current * 4);
    track = (AnimationTrack *)entry->message;
    return track->frame_count;
  }
  return 0;
}

int AnimatedModel::IsAnimationFinished(int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)meshes + 123 * part_index * 4);
  current = part->current_3;
  if (animation_type != 1) {
    if (animation_type == 2) {
      current = part->current_2;
    } else if (animation_type == 4) {
      current = part->current;
    }
  }
  if (part->unknown_1a8 >= current && current != -1) {
    entry = (Entry *)((int)part->unknown_1a4 + current * 4);
    track = (AnimationTrack *)entry->message;
    return track->is_finished;
  }
  return 0;
}

int Model::Load(char *file_name) { return Model_Load((ModelView *)this, file_name); }

int AnimatedModel::LoadAnimationByName(String *name) {
  int name_copy;
  int result;
  int name_data;

  String_CopyConstruct((String *)&name_copy, name);
  result = SetAnimation((AnyData *)engine->resources->FindIdByName((NameBuffer *)((String *)&name_copy)->GetText()));
  name_data = name_copy;
  FREE(name_data);
  return result;
}

int AnimatedModel::LoadFromResources(AnyData *name) {
  char *data;

  data = engine->resources->LoadById(name, NULL);
  file_name = name;
  if (data != NULL) {
    Parse(data);
    engine->resources->UnloadById(name);
  }
  return 1;
}

int AnimatedModel::LoadResource(AnyData *name) { return LoadFromResources(name); }

void AnimatedModel::MoveBackward(int distance) {
  int amount;

  amount = distance >> 6;
  position = &position[amount * (-forward.x >> 6) >> 10];
  position_z = &position_z[amount * (-forward.z >> 6) >> 10];
}

void AnimatedModel::MoveForward(int distance) {
  int amount;

  amount = distance >> 6;
  position = &position[amount * (forward.x >> 6) >> 10];
  position_z = &position_z[amount * (forward.z >> 6) >> 10];
}

void AnimatedModel::MoveLeft(int distance) {
  int amount;

  amount = distance >> 6;
  position = &position[amount * (-right.x >> 6) >> 10];
  position_z = &position_z[amount * (-right.z >> 6) >> 10];
}

void AnimatedModel::MoveRight(int distance) {
  int amount;

  amount = distance >> 6;
  position = &position[amount * (right.x >> 6) >> 10];
  position_z = &position_z[amount * (right.z >> 6) >> 10];
}

int Model::PauseAnimation(int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)meshes + 123 * part_index * 4);
  current = part->current_3;
  if (animation_type != 1) {
    if (animation_type == 2) {
      current = part->current_2;
    } else if (animation_type == 4) {
      current = part->current;
    }
  }
  if (part->unknown_1a8 > current && current != -1) {
    entry = (Entry *)((int)part->unknown_1a4 + current * 4);
    track = (AnimationTrack *)entry->message;
    track->is_paused = 1;
  }
  return 1;
}

Enemy *AnimatedModel::PlayAnimationSlot(int slot, int loop) {
  String *name;
  Enemy *result;

  name = (String *)((int)this + slot * 4 + 236);
  result = (Enemy *)STRCMP(name->GetText(), table_51);
  if (result != NULL) {
    AT(int, this, 1264) = slot;
    SetAnimationSpeed(animation_speed);
    return (Enemy *)((SkeletalModel *)meshes)->PlayAnimationByName(name, loop);
  }
  return result;
}

int AnimatedModel::ResumeAnimation(int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)meshes + 123 * part_index * 4);
  current = part->current_3;
  if (animation_type != 1) {
    if (animation_type == 2) {
      current = part->current_2;
    } else if (animation_type == 4) {
      current = part->current;
    }
  }
  if (part->unknown_1a8 > current && current != -1) {
    entry = (Entry *)((int)part->unknown_1a4 + current * 4);
    track = (AnimationTrack *)entry->message;
    track->is_paused = 0;
  }
  return 1;
}

void AnimatedModel::Roll(int angle) {
  Quaternion rotation;
  Quaternion vector;
  Quaternion result;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int product[1];
    Vec3 side;
  } together;
  auto &product = together.product;
  auto &side = together.side;
#else
  Vec3 side;
  int product[1];
#endif
  Quaternion rotated;
  int total;
  signed char is_within_turn;
  AnimatedModel *self_model;

  rotation.w = 0x10000;
  rotation.x = 0;
  rotation.y = 0;
  rotation.z = 0;
  result.z = 0;
  result.y = 0;
  result.x = 0;
  result.w = 0x10000;
  vector.w = 0x10000;
  vector.x = 0;
  vector.y = 0;
  vector.z = 0;
  total = (int)position_z + angle;
  is_within_turn = total <= 0x1000000;
  if (total >= 0x1000000) {
    is_within_turn = total - 0x1000000 <= 0x670000;
  }
  position_z = (PositionZ3 *)total;
  if (!is_within_turn) {
    position_z = (PositionZ3 *)(total - 0x1680000);
  }
  rotation.FromAxisAngle(angle, (Vec3 *)((int)this + 184));
  vector.x = forward.z;
  vector.y = right.x;
  vector.z = right.y;
  vector.w = 0;
  ((Quaternion *)product)->Multiply(&rotation, &vector);
  result.Copy((Quaternion *)product);
  ((Quaternion *)product)->Conjugate(&rotation);
  rotated.Multiply(&result, (Quaternion *)product);
  result.Copy(&rotated);
  forward.z = result.x;
  right.x = result.y;
  right.y = result.z;
  ((Vec3 *)&forward.z)->Normalize();
  side.Cross((Vec3 *)&forward.z, (Vec3 *)((int)this + 184));
  ((Vec3 *)&animation_speed)->Copy2(&side);
  self_model = this;
  self_model->LoadMeshes(NULL);
}

int AnimatedModel::SetAnimation(AnyData *animation) {
  int result;

  result = ((SkeletalModel *)meshes)->PlayAnimationById((int)animation, 1);
  SetAnimationSpeed(animation_speed);
  return result;
}

int AnimatedModel::SetAnimationName(char *name, int slot) {
  int name_string;
  char *temp_text;
  int source[2];
  AnimationManager *animations;
  char *animation;
  int name_string_data;
  String *slot_string;
  int length;
  int *old_data;
  char *empty_data;

  animations = engine->animations;
  name_string = 0;
  source[1] = (int)name;
  temp_text = NULL;
  *source = (int)name;
  ((String *)&name_string)->AssignLimited((ImageSource *)source, 0);
  if (temp_text != NULL) {
    operator delete[]((void *)source[1]);
  }
  animation = (char *)animations->Load((String *)&name_string);
  name_string_data = name_string;
  FREE(name_string_data);
  slot_string = (String *)((int)this + slot * 4 + 236);
  if (animation != NULL) {
    *source = (int)name;
    source[1] = 0;
    temp_text = name;
    length = (int)slot_string->TextLength(name);
    if (slot_string->data == NULL || (unsigned int)slot_string->Capacity() < (unsigned int)length) {
      old_data = (int *)slot_string->data;
      FREE(old_data);
      if (slot_string->Allocate(length) == NULL) {
        goto next_step;
      }
    }
    *(int *)slot_string->data = length;
    slot_string->CopyChars(temp_text);
  next_step:;
    if (source[1] != 0) {
      operator delete[]((void *)*source);
    }
  } else {
    String_Create2((String *)&temp_text, (char *)table_51, NULL);
    ((BoundingBox *)slot_string)->StringAssign((int *)&temp_text);
    empty_data = temp_text;
    FREE(empty_data);
  }
  return 1;
}

int AnimatedModel::SetAnimationSpeed(int speed) {
  unsigned int part_index;
  int offset;
  Material *part;
  int current;
  FrameEntry *entry;
  Track *track;
  Material *second_part;
  int second_current;
  FrameEntry *second_entry;
  Track *second_track;
  Material *third_part;
  int third_current;
  FrameEntry *third_entry;
  Track *third_track;

  animation_speed = speed;
  part_index = 0;
  while (part_count > part_index) {
    offset = 123 * part_index;
    part = (Material *)((int)meshes + offset * 4);
    current = part->current;
    part_index++;
    if (current >= 0) {
      entry = (FrameEntry *)&part->frame_data[current];
      track = (Track *)entry->frame_data;
      track->unknown_24 = animation_speed;
    }
    second_part = (Material *)((int)meshes + offset * 4);
    second_current = second_part->second_current;
    if (second_current >= 0) {
      second_entry = (FrameEntry *)&second_part->frame_data[second_current];
      second_track = (Track *)second_entry->frame_data;
      second_track->unknown_24 = animation_speed;
    }
    third_part = (Material *)((int)meshes + offset * 4);
    third_current = third_part->third_current;
    if (third_current < 0) {
      continue;
    }
    third_entry = (FrameEntry *)&third_part->frame_data[third_current];
    third_track = (Track *)third_entry->frame_data;
    third_track->unknown_24 = animation_speed;
  }
  return 1;
}

void AnimatedModel::SetCurrentFrame(int frame) {
  SkeletalModel *part;
  Slot *entry;

  part = (SkeletalModel *)meshes;
  if (*(unsigned int *)&part->tracks.count >= *(unsigned int *)&part->upper_body_track &&
      part->upper_body_track != -1) {
    entry = (Slot *)(part->tracks.items + part->upper_body_track * 4);
    (*(List10 *)entry->track->list).frame = frame;
    return;
  }
}

void AnimatedModel::SetForward(Vec3 *direction) {
  Vec3 value;

  value.x = direction->x;
  value.y = direction->y;
  value.z = direction->z;
  forward.Copy2(&value);
}

int AnimatedModel::SetKeyEventValue(int event_kind, int value, int animation) {
  Track2 *track;
  unsigned int key_index;
  Key2 *key;

  track = (Track2 *)((int)meshes + 123 * animation * 4);
  key_index = track->key_index_3;
  if (event_kind != 1) {
    if (event_kind == 2) {
      key_index = track->key_index_2;
    } else if (event_kind == 4) {
      key_index = track->key_index;
    }
  }
  if (track->unknown_1a8 < key_index || key_index == -1) {
    return 0;
  }
  key = (Key2 *)&track->unknown_1a4[key_index];
  if (key->unknown_0 != NULL) {
    key->unknown_0->value = value;
  }
  return 1;
}

void AnimatedModel::SetRight(Vec3 *direction) {
  Vec3 value;

  value.x = direction->x;
  value.y = direction->y;
  value.z = direction->z;
  right.Copy2(&value);
}

void AnimatedModel::SetTexture(char *texture_name) {
  Name *name;
  TextureManager *textures;
  NameBuffer *length;
  Name *name_data;

  if (texture_name != NULL) {
    length = NULL;
    textures = GetApp()->game->engine->textures;
    name = NULL;
    if (texture_name != NULL) {
      length = (NameBuffer *)STRLEN(texture_name);
    }
    if (((String *)&name)->Allocate((int)length) != NULL) {
      name->length = (Buffer *)length;
      ((String *)&name)->CopyChars(texture_name);
    }
    if (!1) {
      operator delete[]((void *)(int)texture_name);
    }
    ((Mesh *)materials)->texture = (int *)textures->Load((String *)&name, 0, 1);
    name_data = name;
    FREE(name_data);
  }
}

void AnimatedModel::SetUp(Vec3 *direction) {
  Vec3 value;

  value.x = direction->x;
  value.y = direction->y;
  value.z = direction->z;
  up.Copy2(&value);
}

void AnimatedModel::SetYaw(CameraNode *angle) {
  int yaw_cos;
  int yaw_sin;
  int pitch_cos;
  int pitch_sin;
  int roll_cos;
  int roll_sin;
  int pitch_cos_small;
  int roll_cos_small;
  int roll_sin_small;
  int yaw_sin_small;
  int pitch_sin_small;
  int yaw_cos_small;
  int sin_product;
  int cos_product;
  Vec3 *forward;

  pitch = angle;
  if ((int)angle >= 0x1680000) {
    pitch = (CameraNode *)((int)angle - 0x1680000);
  }
  if ((int)pitch < 0) {
    pitch = (CameraNode *)((int)pitch + 0x1680000);
  }
  yaw_cos = (int)pitch->FixedCos();
  yaw_sin = (int)pitch->FixedSin();
  pitch_cos = (int)yaw->FixedCos();
  pitch_sin = (int)yaw->FixedSin();
  roll_cos = (int)roll->FixedCos();
  roll_sin = (int)roll->FixedSin();
  pitch_cos_small = pitch_cos >> 6;
  roll_cos_small = roll_cos >> 6;
  right.x = (pitch_cos_small * roll_cos_small >> 10) * 64;
  roll_sin_small = roll_sin >> 6;
  right.y = (pitch_cos_small * roll_sin_small >> 10) * 64;
  right.z = -pitch_sin;
  yaw_sin_small = yaw_sin >> 6;
  pitch_sin_small = pitch_sin >> 6;
  yaw_cos_small = yaw_cos >> 6;
  sin_product = (yaw_sin_small * pitch_sin_small >> 10) * 64 >> 6;
  up.x = (sin_product * roll_cos_small >> 10) * 64 - (yaw_cos_small * roll_sin_small >> 10) * 64;
  up.y = ((sin_product * roll_sin_small >> 10) + (yaw_cos_small * roll_cos_small >> 10)) * 64;
  cos_product = (yaw_cos_small * pitch_sin_small >> 10) * 64 >> 6;
  up.z = (yaw_sin_small * pitch_cos_small >> 10) * 64;
  this->forward.y = (cos_product * roll_sin_small >> 10) * 64 - (yaw_sin_small * roll_cos_small >> 10) * 64;
  forward = &this->forward;
  forward->x = ((cos_product * roll_cos_small >> 10) + (yaw_sin_small * roll_sin_small >> 10)) * 64;
  forward->z = (yaw_cos_small * pitch_cos_small >> 10) * 64;
}

void AnimatedModel::SetYaw2(CameraNode *yaw) {
  int cos_pitch;
  int sin_pitch;
  int cos_yaw;
  int sin_yaw;
  int cos_roll;
  int sin_roll;
  int cos_yaw_small;
  int cos_roll_small;
  int sin_roll_small;
  int sin_pitch_small;
  int sin_yaw_small;
  int cos_pitch_small;
  int pitch_yaw_small;
  int cos_pitch_yaw_small;
  Vec3 *forward;

  this->yaw = yaw;
  if ((int)yaw >= 0x1680000) {
    this->yaw = (CameraNode *)((int)yaw - 0x1680000);
  }
  if ((int)this->yaw < 0) {
    this->yaw = (CameraNode *)((int)this->yaw + 0x1680000);
  }
  cos_pitch = (int)pitch->FixedCos();
  sin_pitch = (int)pitch->FixedSin();
  cos_yaw = (int)this->yaw->FixedCos();
  sin_yaw = (int)this->yaw->FixedSin();
  cos_roll = (int)roll->FixedCos();
  sin_roll = (int)roll->FixedSin();
  cos_yaw_small = cos_yaw >> 6;
  cos_roll_small = cos_roll >> 6;
  right.x = (cos_yaw_small * cos_roll_small >> 10) * 64;
  sin_roll_small = sin_roll >> 6;
  right.y = (cos_yaw_small * sin_roll_small >> 10) * 64;
  right.z = -sin_yaw;
  sin_pitch_small = sin_pitch >> 6;
  sin_yaw_small = sin_yaw >> 6;
  cos_pitch_small = cos_pitch >> 6;
  pitch_yaw_small = (sin_pitch_small * sin_yaw_small >> 10) * 64 >> 6;
  up.x = (pitch_yaw_small * cos_roll_small >> 10) * 64 - (cos_pitch_small * sin_roll_small >> 10) * 64;
  up.y = ((pitch_yaw_small * sin_roll_small >> 10) + (cos_pitch_small * cos_roll_small >> 10)) * 64;
  cos_pitch_yaw_small = (cos_pitch_small * sin_yaw_small >> 10) * 64 >> 6;
  up.z = (sin_pitch_small * cos_yaw_small >> 10) * 64;
  this->forward.y = (cos_pitch_yaw_small * sin_roll_small >> 10) * 64 - (sin_pitch_small * cos_roll_small >> 10) * 64;
  forward = &this->forward;
  forward->x = ((cos_pitch_yaw_small * cos_roll_small >> 10) + (sin_pitch_small * sin_roll_small >> 10)) * 64;
  forward->z = (cos_pitch_small * cos_yaw_small >> 10) * 64;
}

int AnimatedModel::WrapFrameToRange(int first_frame, int last_frame) {
  SkeletalModel *part;
  Slot *entry;
  int frame;

  part = (SkeletalModel *)meshes;
  if (*(unsigned int *)&part->tracks.count < *(unsigned int *)&part->upper_body_track || part->upper_body_track == -1) {
    return 0;
  }
  entry = (Slot *)(part->tracks.items + part->upper_body_track * 4);
  frame = ((*(List10 *)entry->track->list).frame - first_frame) % (last_frame - first_frame + 1) + first_frame;
  (*(List10 *)entry->track->list).frame = frame;
  return frame;
}

AnimatedModel::~AnimatedModel() { Array_Destruct((int)this + 1256, (int)&up.z, -4, (int)String_Destroy); }

AnimationManager::AnimationManager() {
  AT(int, this, 4) = (int)AnimationManager_methods;
  unknown_14 = 16;
  unknown_10 = 0;
  unknown_8 = (int)MALLOC(0);
  log = NULL;
}

char *AnimationManager::CreateFromData(String *name, Header2 *header) {
  int path;
  PivotAnimator *vertex_animator;
  char *result;
  int vertex_path;
  PivotAnimation *pivot_animator;
  int pivot_path;
  BoneAnimator *bone_animator;
  int bone_path;
  int unknown_path;
  PivotAnimation *finished_pivot_animator;
  BoneAnimator *finished_bone_animator;

  String_CopyConstruct((String *)&path, name);
  if (header->unknown_0 == 3) {
    if (header->unknown_2 == 51) {
      vertex_animator = new PivotAnimator((BaseEngine *)engine);
      ((BoundingBox *)((int)vertex_animator + 8))->StringAssign(&path);
      vertex_animator->format = 1;
      ((PointerList *)((int)this + 4))->Append(vertex_animator);
      result = vertex_animator->LoadByName((NameBuffer *)((String *)&path)->CStr());
      vertex_path = path;
      FREE(vertex_path);
    } else if (header->unknown_1 == 97) {
      bone_animator = new BoneAnimator((BaseEngine *)engine);
      ((BoundingBox *)((int)bone_animator + 8))->StringAssign(&path);
      bone_animator->format = 2;
      result = bone_animator->LoadByName((NameBuffer *)((String *)&path)->CStr());
      if (bone_animator != NULL) {
        finished_bone_animator = bone_animator;
        delete finished_bone_animator;
      }
      bone_path = path;
      FREE(bone_path);
    done:;
    } else {
    unknown_format:;
      unknown_path = path;
      result = NULL;
      FREE(unknown_path);
    }
  } else {
    if (header->unknown_0 == 5) {
      if (header->unknown_1 == 112) {
        pivot_animator = new PivotAnimation((BaseEngine *)engine);
        ((BoundingBox *)((int)pivot_animator + 8))->StringAssign(&path);
        pivot_animator->format = 4;
        result = pivot_animator->LoadByName((NameBuffer *)((String *)&path)->CStr());
        if (pivot_animator != NULL) {
          finished_pivot_animator = pivot_animator;
          delete finished_pivot_animator;
        }
        pivot_path = path;
        FREE(pivot_path);
        goto done;
      }
    }
    goto unknown_format;
  }
  return result;
}

void AnimationManager::Delete(int free_memory) {
  BoneAnimator **result;

  DeleteAll();
  AT(PointerList, this, 4).unknown_0 = (int)AnimationManager_methods;
  result = (BoneAnimator **)AT(PointerList, this, 4).items;
  if (result != NULL) {
    FREE(result);
    AT(PointerList, this, 4).items = 0;
    result = NULL;
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void AnimationManager::DeleteAll() {
  int count;
  int i;
  Slot4 *slot;
  Slot4 *cleared_slot;

  count = AT(PointerList, this, 4).count;
  for (i = 0; i < count; i++) {
    slot = (Slot4 *)(AT(PointerList, this, 4).items + i * 4);
    delete slot->animation;
    cleared_slot = (Slot4 *)(AT(PointerList, this, 4).items + i * 4);
    cleared_slot->animation = NULL;
  }
  AT(PointerList, this, 4).count = 0;
}

BoneAnimator *AnimationManager::FindById(AnyData *id, int variant) {
  int animation_count;
  int i;
  int index;
  AnimationSlot *id_slot;
  AnimationSlot *match_slot;
  AnimationSlot *slot;
  short found_variant;

  animation_count = AT(PointerList, this, 4).count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
    if ((int)slot->animation->group == (int)id) {
      found_variant = slot->animation->node_id;
      if (found_variant == variant) {
        match_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
        return match_slot->animation;
      }
    }
  }
  index = 0;
  while (index < animation_count) {
    id_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + index * 4);
    if ((int)id_slot->animation->group != (int)id) {
      index++;
      continue;
    }
    match_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + index * 4);
    return match_slot->animation;
  }
  return NULL;
}

BoneAnimator *AnimationManager::FindByName(String *name) {
  int wanted_name;
  int entry_name;
  int count;
  int i;
  int missing_chars;
  BoneAnimator *animation;
  Slot4 *slot;
  Slot4 *compared_slot;
  Slot4 *found_slot;
  int entry_chars;
  int wanted_chars;
  int old_chars;

  String_CopyConstruct((String *)&wanted_name, name);
  count = AT(PointerList, this, 4).count;
  for (i = 0; i < count; i++) {
    slot = (Slot4 *)(AT(PointerList, this, 4).items + i * 4);
    String_CopyConstruct((String *)&entry_name, &slot->animation->name);
    compared_slot = (Slot4 *)(AT(PointerList, this, 4).items + i * 4);
    if (compared_slot->animation->name.Equals((String *)&wanted_name) != 0) {
      found_slot = (Slot4 *)(AT(PointerList, this, 4).items + i * 4);
      animation = found_slot->animation;
      entry_chars = entry_name;
      FREE(entry_chars);
      wanted_chars = wanted_name;
      FREE(wanted_chars);
      return animation;
    }
    old_chars = entry_name;
    FREE(old_chars);
  }
  missing_chars = wanted_name;
  animation = NULL;
  FREE(missing_chars);
  return animation;
}

BoneAnimator *AnimationManager::FindByName2(String *name, int variant) {
  int path;
  int slot_name;
  int animation_count;
  int i;
  int name_count;
  int j;
  int missing_path;
  BoneAnimator *animation;
  AnimationSlot *name_slot;
  AnimationSlot *compare_slot;
  AnimationSlot *found_name_slot;
  int name_slot_name;
  int name_path;
  int skipped_name;
  AnimationSlot *slot;
  AnimationSlot *variant_compare_slot;
  AnimationSlot *variant_slot;
  AnimationSlot *match_slot;
  int match_slot_name;
  int match_path;
  int skipped_slot_name;

  String_CopyConstruct((String *)&path, name);
  animation_count = AT(PointerList, this, 4).count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
    String_CopyConstruct((String *)&slot_name, &slot->animation->name);
    variant_compare_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
    if (variant_compare_slot->animation->name.Equals((String *)&path) != 0) {
      variant_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
      if (variant_slot->animation->node_id == variant) {
        match_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
        animation = match_slot->animation;
        match_slot_name = slot_name;
        FREE(match_slot_name);
        match_path = path;
        FREE(match_path);
        return animation;
      }
    }
    skipped_slot_name = slot_name;
    FREE(skipped_slot_name);
  }
  name_count = AT(PointerList, this, 4).count;
  for (j = 0; j < name_count; j++) {
    name_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + j * 4);
    String_CopyConstruct((String *)&slot_name, &name_slot->animation->name);
    compare_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + j * 4);
    if (compare_slot->animation->name.Equals((String *)&path) != 0) {
      found_name_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + j * 4);
      animation = found_name_slot->animation;
      name_slot_name = slot_name;
      FREE(name_slot_name);
      name_path = path;
      FREE(name_path);
      return animation;
    }
    skipped_name = slot_name;
    FREE(skipped_name);
  }
  missing_path = path;
  animation = NULL;
  FREE(missing_path);
  return animation;
}

int AnimationManager::FindKindById(AnyData *id, int variant) {
  int animation_count;
  int i;
  int index;
  AnimationSlot *id_slot;
  AnimationSlot *match_slot;
  AnimationSlot *slot;
  short found_variant;

  animation_count = AT(PointerList, this, 4).count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
    if ((int)slot->animation->group == (int)id) {
      found_variant = slot->animation->node_id;
      if (found_variant == variant) {
        match_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
        return match_slot->animation->format;
      }
    }
  }
  index = 0;
  while (index < animation_count) {
    id_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + index * 4);
    if ((int)id_slot->animation->group != (int)id) {
      index++;
      continue;
    }
    match_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + index * 4);
    return match_slot->animation->format;
  }
  return 0;
}

int AnimationManager::FindKindByName(String *name, int variant) {
  int path;
  int animation_count;
  int i;
  int j;
  int missing_path;
  int kind;
  AnimationSlot *name_slot;
  AnimationSlot *found_name_slot;
  int name_path;
  AnimationSlot *slot;
  AnimationSlot *variant_slot;
  AnimationSlot *match_slot;
  int match_path;

  String_CopyConstruct((String *)&path, name);
  animation_count = AT(PointerList, this, 4).count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
    if (slot->animation->name.Equals((String *)&path) != 0) {
      variant_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
      if (variant_slot->animation->node_id == variant) {
        match_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
        kind = match_slot->animation->format;
        match_path = path;
        FREE(match_path);
        return kind;
      }
    }
  }
  for (j = 0; j < animation_count; j++) {
    name_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + j * 4);
    if (name_slot->animation->name.Equals((String *)&path) != 0) {
      found_name_slot = (AnimationSlot *)(AT(PointerList, this, 4).items + j * 4);
      kind = found_name_slot->animation->format;
      name_path = path;
      FREE(name_path);
      return kind;
    }
  }
  missing_path = path;
  kind = 0;
  FREE(missing_path);
  return kind;
}

int AnimationManager::Load(String *name) {
  int path;
  Header2 *data;
  int animation_count;
  int i;
  int result;
  int finished_path;
  AnimationSlot *slot;
  int found_path;
  int missing_path;

  String_CopyConstruct((String *)&path, name);
  data = (Header2 *)((ResourceManager *)AT(int, engine, 20))->Load((NameBuffer *)((String *)&path)->CStr(), NULL);
  if (data != NULL) {
    animation_count = AT(PointerList, this, 4).count;
    for (i = 0; i < animation_count; i++) {
      slot = (AnimationSlot *)(AT(PointerList, this, 4).items + i * 4);
      if (slot->animation->name.Equals((String *)&path) != 0) {
        found_path = path;
        result = 1;
        FREE(found_path);
        return result;
      }
    }
    result = (int)CreateFromData((String *)&path, data);
    finished_path = path;
    FREE(finished_path);
  } else {
    missing_path = path;
    result = 0;
    FREE(missing_path);
  }
  return result;
}

AnimationManager::~AnimationManager() {
  int result;

  engine = (int)AnimationManager_methods;
  result = AT(PointerList, this, 4).unknown_0;
  if (result != 0) {
    FREE(result);
    AT(PointerList, this, 4).unknown_0 = 0;
    result = 0;
  }
}

int VertexAnimation_ApplyColours(Colours *track, AnimationState *state) {
  short *key_times;
  int time;
  int key;
  int has_passed;
  short *key_frames;
  short frame_number;
  Slot28 *slot;
  Frames *frame;
  int i;

  if (state->is_finished == 0 || state->is_looping != 0) {
    state->is_finished = 0;
    if (state->time >= track->frame_count) {
      state->is_finished = 1;
      if (state->is_looping != 0) {
        state->time = 0;
      }
    }
    key_times = track->key_times;
    time = state->time;
    key = 0;
    has_passed = 0;
    while (key_times[key] <= time) {
      key++;
      has_passed = 1;
    }
    key_frames = track->key_frames;
    if (has_passed != 0) {
      key--;
    }
    frame_number = key_frames[key];
    if (frame_number != 0) {
      slot = (Slot28 *)&track->frames[frame_number - 1];
      frame = slot->frames;
      for (i = 0; frame->unknown_2 > i; i++) {
        *(int *)((int)state->target[1] + frame->unknown_4[i] * 4) = frame->unknown_8[i];
      }
    }
  }
  return 1;
}

int VertexAnimation_ApplyPositions(Positions2 *track, AnimationState *state) {
  short *key_times;
  int time;
  int key;
  int has_passed;
  short *key_frames;
  short frame_number;
  Slot12 *slot;
  Frames *frame;
  int i;
  short vertex;

  if (state->is_finished == 0 || state->is_looping != 0) {
    state->is_finished = 0;
    if (state->time >= track->frame_count) {
      state->is_finished = 1;
      if (state->is_looping != 0) {
        state->time = 0;
      }
    }
    key_times = track->key_times;
    time = state->time;
    key = 0;
    has_passed = 0;
    while (key_times[key] <= time) {
      key++;
      has_passed = 1;
    }
    key_frames = track->key_frames;
    if (has_passed != 0) {
      key--;
    }
    frame_number = key_frames[key];
    if (frame_number != 0) {
      slot = (Slot12 *)&track->frames[frame_number - 1];
      frame = slot->frames;
      for (i = 0; frame->unknown_2 > i; i++) {
        vertex = frame->unknown_4[i];
        (*state->target)[vertex].x = frame->unknown_8[i];
        (*state->target)[vertex].y = frame->unknown_c[i];
        (*state->target)[vertex].z = frame->unknown_10[i];
      }
    }
  }
  return 1;
}

int VertexAnimation_ApplyTexCoords(TextureCoords *track, AnimationState *state) {
  short *key_times;
  int time;
  int i;
  short frame_number;
  Frames **frames;
  Slot27 *slot;
  Frames *frame;
  int j;
  short vertex;

  if (state->is_finished == 0 || state->is_looping != 0) {
    state->is_finished = 0;
    if (state->time > track->frame_count) {
      state->is_finished = 1;
      if (state->is_looping != 0) {
        state->time = 0;
      }
    }
    key_times = track->key_times;
    time = state->time;
    for (i = 0; key_times[i] < time; i++) {
    }
    frame_number = track->key_frames[i];
    if (frame_number != 0) {
      frames = track->frames;
      slot = (Slot27 *)&frames[frame_number - 1];
      frame = slot->frames;
      if (frame != NULL) {
        for (j = 0; frame->unknown_2 > j; j++) {
          vertex = frame->unknown_4[j];
          *(signed char *)((int)state->target[2] + vertex * 2) = *(signed char *)((int)frame->unknown_8 + j * 2);
          *(signed char *)((int)state->target[2] + vertex * 2 + 1) =
              *(signed char *)((int)frame->unknown_8 + j * 2 + 1);
        }
      }
    }
  }
  return 1;
}

int BoneAnimator::Apply(Mesh *mesh, AnimationState *state) {
  int has_changed;
  int time;
  int step;

  has_changed = 0;
  if ((*(unsigned short *)&channel_flags & 1) != 0) {
    MEMMOVE(mesh->vertex_data->byte_texture_coords, mesh->base_vertex_data[2], mesh->vertex_count * 2);
    VertexAnimation_ApplyTexCoords((TextureCoords *)byte_channel, state);
    has_changed = 1;
  }
  if ((*(unsigned short *)&channel_flags & 2) != 0) {
    MEMMOVE(mesh->vertex_data->unknown_4, mesh->base_vertex_data[1], mesh->vertex_count * 4);
    VertexAnimation_ApplyColours((Colours *)packed_channel, state);
    has_changed = 1;
  }
  if ((*(unsigned short *)&channel_flags & 4) != 0) {
    MEMMOVE(mesh->vertex_data->unknown_0, *mesh->base_vertex_data, 12 * mesh->vertex_count);
    VertexAnimation_ApplyPositions((Positions2 *)vector_channel, state);
  advance_time:;
    time = state->time;
    step = 1 - state->is_paused;
    if (1 < *(unsigned int *)&state->is_paused) {
      step = 0;
    }
    state->time = time + step;
  } else if (has_changed != 0) {
    goto advance_time;
  }
  return 1;
}

Animator::Animator() {
  (*(String *)&name.data).data = NULL;
  entries = (int)Array4_methods;
  event_callback_capacity = 0;
  event_callback_growth = 16;
  event_callbacks = (int *)(int)MALLOC(0);
  event_callback_count = 0;
  AT(int, this, 44) = (int)BoneList_methods;
  unknown_2c.capacity = 0;
  unknown_2c.grow_by = 16;
  unknown_2c.children = (int)MALLOC(0);
  unknown_2c.count = 0;
  unknown_40 = (int)Array5_methods;
  event_name_capacity = 0;
  event_name_growth = 16;
  items = (String **)MALLOC(0);
  event_name_count = 0;
  name.AssignText((char *)table_64);
  group = (AnyData *)-1;
  *(unsigned short *)&node_id = 65535;
}

Animator::~Animator() {
  unsigned int i;
  ItemSlot *item;
  ItemSlot *item_slot;

  group = (AnyData *)-1;
  for (i = 0; *(unsigned int *)&event_name_count > i; i++) {
    item = (ItemSlot *)&items[i];
    if (item->unknown_0 != NULL) {
      String_Destroy(item->unknown_0, 1);
      item_slot = (ItemSlot *)&items[i];
      item_slot->unknown_0 = NULL;
    }
  }
  unknown_40 = (int)Array5_methods;
  if (items != NULL) {
    FREE(items);
    items = NULL;
  }
  AT(int, this, 44) = (int)BoneList_methods;
  if (unknown_2c.children != 0) {
    FREE(unknown_2c.children);
    unknown_2c.children = 0;
  }
  entries = (int)Array4_methods;
  if (event_callbacks != NULL) {
    FREE(event_callbacks);
    event_callbacks = NULL;
  }
  String_Destroy(&name, 0);
}

int IntList::CreateFromData(AnyData *resource, Data *data) {
  unsigned char kind;
  unsigned char pivot_kind;
  PivotAnimator *pivot_animator;
  unsigned char animation_kind;
  PivotAnimation *pivot_animation;
  int result;
  unsigned char bone_kind;
  BoneAnimator *bone_animator;
  PivotAnimator *created_animator;
  PivotAnimation *created_animation;
  PivotAnimation *released_animation;
  BoneAnimator *created_bone;
  BoneAnimator *released_bone;

  kind = *(signed char *)data;
  if (kind == 3) {
    pivot_kind = data->pivot_kind;
    if (pivot_kind == 51) {
      pivot_animator = new PivotAnimator((BaseEngine *)AT(int, this, 0));
      pivot_animator->group = resource;
      pivot_animator->format = 1;
      ((PointerList *)((int)this + 4))->Append(pivot_animator);
      created_animator = pivot_animator;
      return created_animator->LoadById(resource);
    }
  }
  if (kind == 5) {
    animation_kind = data->animation_kind;
    if (animation_kind == 112) {
      pivot_animation = new PivotAnimation((BaseEngine *)AT(int, this, 0));
      pivot_animation->group = resource;
      pivot_animation->format = 4;
      created_animation = pivot_animation;
      result = created_animation->LoadById(resource);
      if (pivot_animation != NULL) {
        released_animation = pivot_animation;
        delete released_animation;
      }
    } else {
      goto try_bone;
    }
  } else {
  try_bone:;
    if (kind != 3) {
      return 0;
    }
    bone_kind = data->animation_kind;
    if (bone_kind != 97) {
      return 0;
    }
    bone_animator = new BoneAnimator((BaseEngine *)AT(int, this, 0));
    bone_animator->group = resource;
    bone_animator->format = 2;
    created_bone = bone_animator;
    result = created_bone->LoadById(resource);
    if (bone_animator != NULL) {
      released_bone = bone_animator;
      delete released_bone;
    }
  }
  return result;
}

int IntList::Load(AnyData *resource) {
  Data *data;
  int animator_count;
  int index;
  Animator *animator;

  data = (Data *)((ResourceManager *)AT(int, AT(int, this, 0), 20))->LoadById(resource, NULL);
  if (data != NULL) {
    animator_count = AT(PointerList, this, 4).count;
    index = 0;
    while (index < animator_count) {
      animator = (Animator *)(AT(PointerList, this, 4).items + index * 4);
      if (AT(int, AT(int, animator, 0), 12) != (int)resource) {
        index++;
        continue;
      }
      return 1;
    }
    return CreateFromData(resource, data);
  }
  ((Log *)AT(int, AT(int, this, 0), 12))->Print("\t> ERROR: Failed to open file!\n", 0);
  return 0;
}

void AllocateUnusedAnimationTrack(int unused, String *name) {
  int name_copy;
  int old_text;

  String_CopyConstruct((String *)&name_copy, name);
  new AnimationTrack();
  old_text = name_copy;
  FREE(old_text);
}

void BoneAnimator::AddEvent(int frame, int callback, String *name) {
  NameCopy *name_copy;
  NameBuffer *length;
  int name_data;
  unsigned int needed_callbacks;
  unsigned int new_callback_capacity;
  int callback_index;
  unsigned int needed_frames;
  unsigned int new_frame_capacity;
  int frame_index;
  int *frames;
  Pointer *event_name;
  unsigned int needed_names;
  unsigned int new_name_capacity;
  int name_index;
  NameCopy *old_name;

  name_copy = NULL;
  length = (NameBuffer *)((String *)&name_copy)->GetTextLength(name);
  if (((String *)&name_copy)->Allocate((int)length) != NULL) {
    name_copy->max_length = length;
    name_data = (int)name->data;
    ((String *)&name_copy)->CopyChars((char *)(name_data + 8));
  }
  needed_callbacks = event_callback_count + 1;
  if (*(unsigned int *)&event_callback_capacity < needed_callbacks) {
    new_callback_capacity = event_callback_capacity + event_callback_growth;
    event_callback_capacity = new_callback_capacity;
    if (new_callback_capacity < needed_callbacks) {
      event_callback_capacity = needed_callbacks;
    }
    event_callbacks = (int *)REALLOC(event_callbacks, event_callback_capacity * 4);
  }
  callback_index = event_callback_count;
  event_callback_count = callback_index + 1;
  event_callbacks[callback_index] = callback;
  needed_frames = unknown_2c.count + 1;
  if (*(unsigned int *)&unknown_2c.capacity < needed_frames) {
    new_frame_capacity = unknown_2c.capacity + unknown_2c.grow_by;
    unknown_2c.capacity = new_frame_capacity;
    if (new_frame_capacity < needed_frames) {
      unknown_2c.capacity = needed_frames;
    }
    unknown_2c.children = (int)REALLOC(unknown_2c.children, unknown_2c.capacity * 4);
  }
  frame_index = unknown_2c.count;
  unknown_2c.count = frame_index + 1;
  frames = (int *)unknown_2c.children;
  frames[frame_index] = frame;
  event_name = Pointer_Create(NULL, frames);
  ((BoundingBox *)event_name)->StringAssign((int *)&name_copy);
  needed_names = event_name_count + 1;
  if (*(unsigned int *)&event_name_capacity < needed_names) {
    new_name_capacity = event_name_capacity + event_name_growth;
    event_name_capacity = new_name_capacity;
    if (new_name_capacity < needed_names) {
      event_name_capacity = needed_names;
    }
    items = (String **)REALLOC(items, event_name_capacity * 4);
  }
  name_index = event_name_count;
  event_name_count = name_index + 1;
  items[name_index] = (String *)event_name;
  old_name = name_copy;
  FREE(old_name);
}

AnimationTrack::AnimationTrack() {
  name = 0;
  Matrix_Create(&transform);
  BoneList_Create((BoneList *)&AT(Matrix, &transform, 64).m_2);
  animation_id = -1;
  time = 0;
  is_playing = 0;
  flags = 0;
  is_paused = 0;
  is_finished = 0;
  unknown_24 = 1;
  mesh = NULL;
  transform.SetIdentity();
}
