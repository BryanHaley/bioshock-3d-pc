// Plays key-framed animations on animated models and fires their timed events.

#include "bioshock.h"

AnimatedModel *AnimatedModel_Create(AnimatedModel *model, Engine *engine) {
  int empty_name;
  unsigned int index;

  if (model == NULL) {
    model = (AnimatedModel *)operator_new(2292);
    if (model != NULL) {
      goto next_step;
    }
  } else {
  next_step:;
    Model_Create((Model *)model, engine);
    model->methods = (Block31 *)AnimatedModel_methods;
    Array_Construct((int)&model->coder, (int)model + 1260, 4, (int)Pointer_Create);
    index = 0;
    do {
      empty_name = (int)text_anager_heap_used_d;
      StringBuffer_Assign((String3 *)((int)model + index * 4 + 236), &empty_name);
      if (!1) {
        operator_delete_array((int)text_anager_heap_used_d);
      }
      index = (index + 1) & 255;
    } while (index < 255);
    AT(int, model, 1260) = 0;
    AT(int, model, 1264) = 0;
  }
  return model;
}

int AnimatedModel_AddAnimationName(AnimatedModel *model, String *name) {
  int name_copy;
  int empty_name;
  int count;
  int empty_count;
  int empty_text_data;
  int name_data;
  int result;

  String_CopyConstruct((String *)&name_copy, name);
  if (AnimationManager_Load(model->engine->animations, (String *)&name_copy) != 0) {
    count = AT(int, model, 1260);
    AT(int, model, 1260) = count + 1;
    String_Assign((BoundingBox *)((int)model + count * 4 + 236), &name_copy);
  } else {
    String_Create2((String *)&empty_name, (char *)table_51, NULL);
    empty_count = AT(int, model, 1260);
    AT(int, model, 1260) = empty_count + 1;
    String_Assign((BoundingBox *)((int)model + empty_count * 4 + 236), &empty_name);
    empty_text_data = empty_name;
    FREE(empty_text_data);
  }
  name_data = name_copy;
  result = 1;
  FREE(name_data);
  return result;
}

// Walks the skeleton to find a bone and hangs another model on it.
int AnimatedModel_AttachToBone(AnimatedModel *model, Bone *bone, Attachment *attachment, int bone_id) {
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

  if (bone->bone_id == bone_id) {
    found_bone = bone;
    VCALL(found_bone, 4)(found_bone, attachment);
    part = model->parts;
    needed = part->bones.count + 1;
    if (*(unsigned int *)&part->bones.capacity < needed) {
      new_capacity = part->bones.capacity + part->bones.grow_by;
      part->bones.capacity = new_capacity;
      if (new_capacity < needed) {
        part->bones.capacity = needed;
      }
      part->bones.items = (int)REALLOC(part->bones.items, part->bones.capacity * 4);
    }
    index = part->bones.count;
    part->bones.count = index + 1;
    *(int *)(part->bones.items + index * 4) = (int)attachment;
    visit_index = 0;
    do {
      *(int *)((int)model + visit_index * 4 + 1268) = 0;
      visit_index++;
    } while (visit_index < 256);
    node = attachment;
    if (VCALL(node, 16)(node) == 2) {
      for (i = 0; attachment->unknown_88 > i; i++) {
        attachment_part = (SkeletalModel *)((int)attachment->skeletal_model + 123 * i * 4);
        part_value = attachment_part->has_animated_mesh;
        if (part_value == 0) {
          SkeletalModel_CreateAnimatedMesh(attachment_part, (int *)part_value);
        }
      }
    }
    return 1;
  }
  *(int *)((int)model + bone->bone_id * 4 + 1268) = 1;
  for (j = 0; bone->child_count > j; j++) {
    child = (BoneLink *)&bone->children[j];
    if (*(int *)((int)model + child->bone->bone_id * 4 + 1268) == 0 &&
        AnimatedModel_AttachToBone(model, child->bone, attachment, bone_id) != 0) {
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

void AnimatedModel_FaceDirection(AnimatedModel *model, Vec3 *direction) {
  Vec3 axis;
  Vec3 cross;
  int y;
  int z;
  Vec3 *forward;
  int sign;

  y = direction->y;
  z = direction->z;
  model->forward.x = direction->x;
  model->forward.y = y;
  forward = &model->forward;
  model->forward.z = z;
  Vec3_Normalize(forward);
  Vec3_Normalize(forward);
  model->right.x = model->forward.x;
  model->right.y = model->forward.y;
  model->right.z = model->forward.z;
  axis.x = model->up.x;
  axis.y = model->up.y;
  axis.z = model->up.z;
  Vec3_Cross(&cross, &model->right, &axis);
  model->right.x = cross.x;
  model->right.y = cross.y;
  model->right.z = cross.z;
  Vec3_Normalize(&model->right);
  axis.z = 0x10000;
  axis.x = 0;
  axis.y = 0;
  if (((model->forward.x >> 6) * 1024 >> 10) * 64 >= 0) {
    sign = 1;
  } else {
    sign = -1;
  }
  model->yaw = (CameraNode *)((int)ArcCos((int)Vec3_Dot(forward, &axis)) * sign);
}

int AnimatedModel_GetAnimationSlot(AnimatedModel *model) { return AT(int, model, 1264); }

Bone *AnimatedModel_GetBone(AnimatedModel *model, int bone_id) {
  return (Bone *)Skeleton_GetBone((int)model->parts, bone_id);
}

int AnimatedModel_GetCurrentFrame(AnimatedModel *model, int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)model->parts + 123 * part_index * 4);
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

int AnimatedModel_GetFrameCount(AnimatedModel *model, int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)model->parts + 123 * part_index * 4);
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

int AnimatedModel_IsAnimationFinished(AnimatedModel *model, int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)model->parts + 123 * part_index * 4);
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

int AnimatedModel_Load(AnimatedModel *model, char *file_name) { return Model_Load((ModelView *)model, file_name); }

int AnimatedModel_LoadAnimationByName(AnimatedModel *model, String *name) {
  int name_copy;
  int result;
  int name_data;

  String_CopyConstruct((String *)&name_copy, name);
  result = AnimatedModel_SetAnimation(
      model, (AnyData *)ResourceManager_FindIdByName(model->engine->resources,
                                                     (NameBuffer *)String_GetText((String *)&name_copy)));
  name_data = name_copy;
  FREE(name_data);
  return result;
}

int AnimatedModel_LoadFromResources(AnimatedModel *model, AnyData *name) {
  char *data;

  data = ResourceManager_LoadById(model->engine->resources, name, NULL);
  model->file_name = name;
  if (data != NULL) {
    ModelLoader_Parse(model, data);
    ResourceManager_UnloadById(model->engine->resources, name);
  }
  return 1;
}

int AnimatedModel_LoadResource(AnimatedModel *model, AnyData *name) {
  return AnimatedModel_LoadFromResources(model, name);
}

void AnimatedModel_MoveBackward(AnimatedModel *model, int distance) {
  int amount;

  amount = distance >> 6;
  model->position = &model->position[amount * (-model->forward.x >> 6) >> 10];
  model->position_z = &model->position_z[amount * (-model->forward.z >> 6) >> 10];
}

void AnimatedModel_MoveForward(AnimatedModel *model, int distance) {
  int amount;

  amount = distance >> 6;
  model->position = &model->position[amount * (model->forward.x >> 6) >> 10];
  model->position_z = &model->position_z[amount * (model->forward.z >> 6) >> 10];
}

void AnimatedModel_MoveLeft(AnimatedModel *model, int distance) {
  int amount;

  amount = distance >> 6;
  model->position = &model->position[amount * (-model->right.x >> 6) >> 10];
  model->position_z = &model->position_z[amount * (-model->right.z >> 6) >> 10];
}

void AnimatedModel_MoveRight(AnimatedModel *model, int distance) {
  int amount;

  amount = distance >> 6;
  model->position = &model->position[amount * (model->right.x >> 6) >> 10];
  model->position_z = &model->position_z[amount * (model->right.z >> 6) >> 10];
}

int AnimatedModel_PauseAnimation(AnimatedModel *model, int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)model->parts + 123 * part_index * 4);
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

Enemy *AnimatedModel_PlayAnimationSlot(AnimatedModel *model, int slot, int loop) {
  String *name;
  Enemy *result;

  name = (String *)((int)model + slot * 4 + 236);
  result = (Enemy *)STRCMP(String_GetText(name), table_51);
  if (result != NULL) {
    AT(int, model, 1264) = slot;
    AnimatedModel_SetAnimationSpeed(model, model->animation_speed);
    return (Enemy *)SkeletalModel_PlayAnimationByName(model->parts, name, loop);
  }
  return result;
}

int AnimatedModel_ResumeAnimation(AnimatedModel *model, int animation_type, int part_index) {
  Part *part;
  unsigned int current;
  Entry *entry;
  AnimationTrack *track;

  part = (Part *)((int)model->parts + 123 * part_index * 4);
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

void AnimatedModel_Roll(AnimatedModel *model, int angle) {
  Quaternion rotation;
  Quaternion vector;
  Quaternion result;
  Vec3 side;
  int product[1];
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
  total = (int)model->position_z + angle;
  is_within_turn = total <= 0x1000000;
  if (total >= 0x1000000) {
    is_within_turn = total - 0x1000000 <= 0x670000;
  }
  model->position_z = (PositionZ3 *)total;
  if (!is_within_turn) {
    model->position_z = (PositionZ3 *)(total - 0x1680000);
  }
  Quaternion_FromAxisAngle(&rotation, angle, (Vec3 *)((int)model + 184));
  vector.x = model->forward.z;
  vector.y = model->right.x;
  vector.z = model->right.y;
  vector.w = 0;
  Quaternion_Multiply((Quaternion *)product, &rotation, &vector);
  Quaternion_Copy(&result, (Quaternion *)product);
  Quaternion_Conjugate((Quaternion *)product, &rotation);
  Quaternion_Multiply(&rotated, &result, (Quaternion *)product);
  Quaternion_Copy(&result, &rotated);
  model->forward.z = result.x;
  model->right.x = result.y;
  model->right.y = result.z;
  Vec3_Normalize((Vec3 *)&model->forward.z);
  Vec3_Cross(&side, (Vec3 *)&model->forward.z, (Vec3 *)((int)model + 184));
  Vec3_Copy((Vec3 *)&model->animation_speed, &side);
  self_model = model;
  VCALL(self_model, MODEL_LOAD_MESHES)(self_model, 0);
}

int AnimatedModel_SetAnimation(AnimatedModel *model, AnyData *animation) {
  int result;

  result = SkeletalModel_PlayAnimationById(model->parts, (int)animation, 1);
  AnimatedModel_SetAnimationSpeed(model, model->animation_speed);
  return result;
}

int AnimatedModel_SetAnimationName(AnimatedModel *model, char *name, int slot) {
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

  animations = model->engine->animations;
  name_string = 0;
  source[1] = (int)name;
  temp_text = NULL;
  *source = (int)name;
  String_AssignLimited((String *)&name_string, (ImageSource *)source, 0);
  if (temp_text != NULL) {
    operator_delete_array(source[1]);
  }
  animation = (char *)AnimationManager_Load(animations, (String *)&name_string);
  name_string_data = name_string;
  FREE(name_string_data);
  slot_string = (String *)((int)model + slot * 4 + 236);
  if (animation != NULL) {
    *source = (int)name;
    source[1] = 0;
    temp_text = name;
    length = (int)String_TextLength(slot_string, name);
    if (slot_string->data == NULL || (unsigned int)String_Capacity(slot_string) < (unsigned int)length) {
      old_data = (int *)slot_string->data;
      FREE(old_data);
      if (String_Allocate(slot_string, length) == NULL) {
        goto next_step;
      }
    }
    *(int *)slot_string->data = length;
    String_CopyChars(slot_string, temp_text);
  next_step:;
    if (source[1] != 0) {
      operator_delete_array(*source);
    }
  } else {
    String_Create2((String *)&temp_text, (char *)table_51, NULL);
    String_Assign((BoundingBox *)slot_string, (int *)&temp_text);
    empty_data = temp_text;
    FREE(empty_data);
  }
  return 1;
}

int AnimatedModel_SetAnimationSpeed(AnimatedModel *model, int speed) {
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

  model->animation_speed = speed;
  part_index = 0;
  while (model->part_count > part_index) {
    offset = 123 * part_index;
    part = (Material *)((int)model->parts + offset * 4);
    current = part->current;
    part_index++;
    if (current >= 0) {
      entry = (FrameEntry *)&part->frame_data[current];
      track = (Track *)entry->frame_data;
      track->unknown_24 = model->animation_speed;
    }
    second_part = (Material *)((int)model->parts + offset * 4);
    second_current = second_part->second_current;
    if (second_current >= 0) {
      second_entry = (FrameEntry *)&second_part->frame_data[second_current];
      second_track = (Track *)second_entry->frame_data;
      second_track->unknown_24 = model->animation_speed;
    }
    third_part = (Material *)((int)model->parts + offset * 4);
    third_current = third_part->third_current;
    if (third_current < 0) {
      continue;
    }
    third_entry = (FrameEntry *)&third_part->frame_data[third_current];
    third_track = (Track *)third_entry->frame_data;
    third_track->unknown_24 = model->animation_speed;
  }
  return 1;
}

void AnimatedModel_SetCurrentFrame(AnimatedModel *model, int frame) {
  SkeletalModel *part;
  Slot *entry;

  part = model->parts;
  if (*(unsigned int *)&part->tracks.count >= *(unsigned int *)&part->upper_body_track &&
      part->upper_body_track != -1) {
    entry = (Slot *)(part->tracks.items + part->upper_body_track * 4);
    entry->track->list.frame = frame;
    return;
  }
}

void AnimatedModel_SetForward(AnimatedModel *model, Vec3 *direction) {
  Vec3 value;

  value.x = direction->x;
  value.y = direction->y;
  value.z = direction->z;
  Vec3_Copy(&model->forward, &value);
}

int AnimatedModel_SetKeyEventValue(AnimatedModel *model, int event_kind, int value, int animation) {
  Track2 *track;
  unsigned int key_index;
  Key2 *key;

  track = (Track2 *)((int)model->parts + 123 * animation * 4);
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

void AnimatedModel_SetRight(AnimatedModel *model, Vec3 *direction) {
  Vec3 value;

  value.x = direction->x;
  value.y = direction->y;
  value.z = direction->z;
  Vec3_Copy(&model->right, &value);
}

void AnimatedModel_SetTexture(AnimatedModel *model, char *texture_name) {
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
    if (String_Allocate((String *)&name, (int)length) != NULL) {
      name->length = (Buffer *)length;
      String_CopyChars((String *)&name, texture_name);
    }
    if (!1) {
      operator_delete_array((int)texture_name);
    }
    model->mesh->texture = TextureManager_Load(textures, (String *)&name, 0, 1);
    name_data = name;
    FREE(name_data);
  }
}

void AnimatedModel_SetUp(AnimatedModel *model, Vec3 *direction) {
  Vec3 value;

  value.x = direction->x;
  value.y = direction->y;
  value.z = direction->z;
  Vec3_Copy(&model->up, &value);
}

void AnimatedModel_SetYaw(AnimatedModel *model, CameraNode *angle) {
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
  Forward *forward;

  model->pitch = angle;
  if ((int)angle >= 0x1680000) {
    model->pitch = (CameraNode *)((int)angle - 0x1680000);
  }
  if ((int)model->pitch < 0) {
    model->pitch = (CameraNode *)((int)model->pitch + 0x1680000);
  }
  yaw_cos = (int)FixedCos(model->pitch);
  yaw_sin = (int)FixedSin(model->pitch);
  pitch_cos = (int)FixedCos(model->yaw);
  pitch_sin = (int)FixedSin(model->yaw);
  roll_cos = (int)FixedCos(model->roll);
  roll_sin = (int)FixedSin(model->roll);
  pitch_cos_small = pitch_cos >> 6;
  roll_cos_small = roll_cos >> 6;
  model->right.x = (pitch_cos_small * roll_cos_small >> 10) * 64;
  roll_sin_small = roll_sin >> 6;
  model->right.y = (pitch_cos_small * roll_sin_small >> 10) * 64;
  model->right.z = -pitch_sin;
  yaw_sin_small = yaw_sin >> 6;
  pitch_sin_small = pitch_sin >> 6;
  yaw_cos_small = yaw_cos >> 6;
  sin_product = (yaw_sin_small * pitch_sin_small >> 10) * 64 >> 6;
  model->up.x = (sin_product * roll_cos_small >> 10) * 64 - (yaw_cos_small * roll_sin_small >> 10) * 64;
  model->up.y = ((sin_product * roll_sin_small >> 10) + (yaw_cos_small * roll_cos_small >> 10)) * 64;
  cos_product = (yaw_cos_small * pitch_sin_small >> 10) * 64 >> 6;
  model->up.z = (yaw_sin_small * pitch_cos_small >> 10) * 64;
  model->forward.y = (cos_product * roll_sin_small >> 10) * 64 - (yaw_sin_small * roll_cos_small >> 10) * 64;
  forward = (Forward *)&model->forward;
  forward->unknown_0 = ((cos_product * roll_cos_small >> 10) + (yaw_sin_small * roll_sin_small >> 10)) * 64;
  forward->unknown_8 = (yaw_cos_small * pitch_cos_small >> 10) * 64;
}

void AnimatedModel_SetYaw2(AnimatedModel *model, CameraNode *yaw) {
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
  Forward *forward;

  model->yaw = yaw;
  if ((int)yaw >= 0x1680000) {
    model->yaw = (CameraNode *)((int)yaw - 0x1680000);
  }
  if ((int)model->yaw < 0) {
    model->yaw = (CameraNode *)((int)model->yaw + 0x1680000);
  }
  cos_pitch = (int)FixedCos(model->pitch);
  sin_pitch = (int)FixedSin(model->pitch);
  cos_yaw = (int)FixedCos(model->yaw);
  sin_yaw = (int)FixedSin(model->yaw);
  cos_roll = (int)FixedCos(model->roll);
  sin_roll = (int)FixedSin(model->roll);
  cos_yaw_small = cos_yaw >> 6;
  cos_roll_small = cos_roll >> 6;
  model->right.x = (cos_yaw_small * cos_roll_small >> 10) * 64;
  sin_roll_small = sin_roll >> 6;
  model->right.y = (cos_yaw_small * sin_roll_small >> 10) * 64;
  model->right.z = -sin_yaw;
  sin_pitch_small = sin_pitch >> 6;
  sin_yaw_small = sin_yaw >> 6;
  cos_pitch_small = cos_pitch >> 6;
  pitch_yaw_small = (sin_pitch_small * sin_yaw_small >> 10) * 64 >> 6;
  model->up.x = (pitch_yaw_small * cos_roll_small >> 10) * 64 - (cos_pitch_small * sin_roll_small >> 10) * 64;
  model->up.y = ((pitch_yaw_small * sin_roll_small >> 10) + (cos_pitch_small * cos_roll_small >> 10)) * 64;
  cos_pitch_yaw_small = (cos_pitch_small * sin_yaw_small >> 10) * 64 >> 6;
  model->up.z = (sin_pitch_small * cos_yaw_small >> 10) * 64;
  model->forward.y = (cos_pitch_yaw_small * sin_roll_small >> 10) * 64 - (sin_pitch_small * cos_roll_small >> 10) * 64;
  forward = (Forward *)&model->forward;
  forward->unknown_0 = ((cos_pitch_yaw_small * cos_roll_small >> 10) + (sin_pitch_small * sin_roll_small >> 10)) * 64;
  forward->unknown_8 = (cos_pitch_small * cos_yaw_small >> 10) * 64;
}

int AnimatedModel_WrapFrameToRange(AnimatedModel *model, int first_frame, int last_frame) {
  SkeletalModel *part;
  Slot *entry;
  int frame;

  part = model->parts;
  if (*(unsigned int *)&part->tracks.count < *(unsigned int *)&part->upper_body_track || part->upper_body_track == -1) {
    return 0;
  }
  entry = (Slot *)(part->tracks.items + part->upper_body_track * 4);
  frame = (entry->track->list.frame - first_frame) % (last_frame - first_frame + 1) + first_frame;
  entry->track->list.frame = frame;
  return frame;
}

Matrix *AnimatedModel_Destroy(AnimatedModel *model, int free_memory) {
  Matrix *result;

  model->methods = (Block31 *)AnimatedModel_methods;
  Array_Destruct((int)model + 1256, (int)&model->up.z, -4, (int)String_Destroy);
  result = Model_Destroy((Model *)model, 0);
  if (free_memory != 0) {
    return (Matrix *)operator_delete((int)model);
  }
  return result;
}

Manager *AnimationManager_Create(Manager *manager) {
  if (manager == NULL) {
    manager = (Manager *)operator_new(24);
    if (manager == NULL) {
      manager = NULL;
      return manager;
    }
  }
  manager->unknown_4 = (int)AnimationManager_methods;
  manager->unknown_14 = 16;
  manager->unknown_10 = 0;
  manager->unknown_8 = (int)MALLOC(0);
  manager->log = NULL;
  return manager;
}

char *AnimationManager_CreateFromData(AnimationManager *manager, String *name, Header2 *header) {
  int path;
  VertexAnimator *vertex_animator;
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
      vertex_animator = (VertexAnimator *)PivotAnimator_Create(NULL, (Engine *)manager->engine);
      String_Assign((BoundingBox *)((int)vertex_animator + 8), &path);
      vertex_animator->unknown_10 = 1;
      PointerList_Append(&manager->animations, vertex_animator);
      result = (char *)VCALL(vertex_animator, OBJECT_DESTROY)(vertex_animator, String_CStr((String *)&path));
      vertex_path = path;
      FREE(vertex_path);
    } else if (header->unknown_1 == 97) {
      bone_animator = BoneAnimator_Create(NULL, (Engine *)manager->engine);
      String_Assign((BoundingBox *)((int)bone_animator + 8), &path);
      bone_animator->format = 2;
      result = (char *)VCALL(bone_animator, OBJECT_DESTROY)(bone_animator, String_CStr((String *)&path));
      if (bone_animator != NULL) {
        finished_bone_animator = bone_animator;
        VCALL(finished_bone_animator, 20)(finished_bone_animator, 1);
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
        pivot_animator = PivotAnimation_Create(NULL, (Engine *)manager->engine);
        String_Assign((BoundingBox *)((int)pivot_animator + 8), &path);
        pivot_animator->format = 4;
        result = (char *)VCALL(pivot_animator, OBJECT_DESTROY)(pivot_animator, String_CStr((String *)&path));
        if (pivot_animator != NULL) {
          finished_pivot_animator = pivot_animator;
          VCALL(finished_pivot_animator, 20)(finished_pivot_animator, 1);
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

Animation **AnimationManager_Delete(AnimationManager *animations, int free_memory) {
  Animation **result;

  AnimationManager_DeleteAll(animations);
  animations->animations.methods = (int)AnimationManager_methods;
  result = (Animation **)animations->animations.items;
  if (result != NULL) {
    FREE(result);
    animations->animations.items = 0;
    result = NULL;
  }
  if (free_memory != 0) {
    return (Animation **)operator_delete((int)animations);
  }
  return result;
}

void AnimationManager_DeleteAll(AnimationManager *animations) {
  int count;
  int i;
  Slot4 *slot;
  MethodOffsets *methods;
  int destroy_offset;
  Slot4 *cleared_slot;

  count = animations->animations.count;
  for (i = 0; i < count; i++) {
    slot = (Slot4 *)(animations->animations.items + i * 4);
    if (slot->animation != NULL) {
      methods = slot->animation->methods;
      destroy_offset = methods->animate_offset;
      ((Function)(destroy_offset + (int)methods))(slot->animation, 1);
    }
    cleared_slot = (Slot4 *)(animations->animations.items + i * 4);
    cleared_slot->animation = NULL;
  }
  animations->animations.count = 0;
}

Animation *AnimationManager_FindById(AnimationManager *manager, AnyData *id, int variant) {
  int animation_count;
  int i;
  int index;
  AnimationSlot *id_slot;
  AnimationSlot *match_slot;
  AnimationSlot *slot;
  short found_variant;

  animation_count = manager->animations.count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(manager->animations.items + i * 4);
    if (slot->animation->id == (int)id) {
      found_variant = slot->animation->variant;
      if (found_variant == variant) {
        match_slot = (AnimationSlot *)(manager->animations.items + i * 4);
        return match_slot->animation;
      }
    }
  }
  index = 0;
  while (index < animation_count) {
    id_slot = (AnimationSlot *)(manager->animations.items + index * 4);
    if (id_slot->animation->id != (int)id) {
      index++;
      continue;
    }
    match_slot = (AnimationSlot *)(manager->animations.items + index * 4);
    return match_slot->animation;
  }
  return NULL;
}

Animation *AnimationManager_FindByName(AnimationManager *animations, String *name) {
  int wanted_name;
  int entry_name;
  int count;
  int i;
  int missing_chars;
  Animation *animation;
  Slot4 *slot;
  Slot4 *compared_slot;
  Slot4 *found_slot;
  int entry_chars;
  int wanted_chars;
  int old_chars;

  String_CopyConstruct((String *)&wanted_name, name);
  count = animations->animations.count;
  for (i = 0; i < count; i++) {
    slot = (Slot4 *)(animations->animations.items + i * 4);
    String_CopyConstruct((String *)&entry_name, &slot->animation->name);
    compared_slot = (Slot4 *)(animations->animations.items + i * 4);
    if (String_Equals(&compared_slot->animation->name, (String *)&wanted_name) != 0) {
      found_slot = (Slot4 *)(animations->animations.items + i * 4);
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

Animation *AnimationManager_FindByName2(AnimationManager *manager, String *name, int variant) {
  int path;
  int slot_name;
  int animation_count;
  int i;
  int name_count;
  int j;
  int missing_path;
  Animation *animation;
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
  animation_count = manager->animations.count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(manager->animations.items + i * 4);
    String_CopyConstruct((String *)&slot_name, &slot->animation->name);
    variant_compare_slot = (AnimationSlot *)(manager->animations.items + i * 4);
    if (String_Equals(&variant_compare_slot->animation->name, (String *)&path) != 0) {
      variant_slot = (AnimationSlot *)(manager->animations.items + i * 4);
      if (variant_slot->animation->variant == variant) {
        match_slot = (AnimationSlot *)(manager->animations.items + i * 4);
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
  name_count = manager->animations.count;
  for (j = 0; j < name_count; j++) {
    name_slot = (AnimationSlot *)(manager->animations.items + j * 4);
    String_CopyConstruct((String *)&slot_name, &name_slot->animation->name);
    compare_slot = (AnimationSlot *)(manager->animations.items + j * 4);
    if (String_Equals(&compare_slot->animation->name, (String *)&path) != 0) {
      found_name_slot = (AnimationSlot *)(manager->animations.items + j * 4);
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

int AnimationManager_FindKindById(AnimationManager *manager, AnyData *id, int variant) {
  int animation_count;
  int i;
  int index;
  AnimationSlot *id_slot;
  AnimationSlot *match_slot;
  AnimationSlot *slot;
  short found_variant;

  animation_count = manager->animations.count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(manager->animations.items + i * 4);
    if (slot->animation->id == (int)id) {
      found_variant = slot->animation->variant;
      if (found_variant == variant) {
        match_slot = (AnimationSlot *)(manager->animations.items + i * 4);
        return match_slot->animation->kind;
      }
    }
  }
  index = 0;
  while (index < animation_count) {
    id_slot = (AnimationSlot *)(manager->animations.items + index * 4);
    if (id_slot->animation->id != (int)id) {
      index++;
      continue;
    }
    match_slot = (AnimationSlot *)(manager->animations.items + index * 4);
    return match_slot->animation->kind;
  }
  return 0;
}

int AnimationManager_FindKindByName(AnimationManager *manager, String *name, int variant) {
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
  animation_count = manager->animations.count;
  for (i = 0; i < animation_count; i++) {
    slot = (AnimationSlot *)(manager->animations.items + i * 4);
    if (String_Equals(&slot->animation->name, (String *)&path) != 0) {
      variant_slot = (AnimationSlot *)(manager->animations.items + i * 4);
      if (variant_slot->animation->variant == variant) {
        match_slot = (AnimationSlot *)(manager->animations.items + i * 4);
        kind = match_slot->animation->kind;
        match_path = path;
        FREE(match_path);
        return kind;
      }
    }
  }
  for (j = 0; j < animation_count; j++) {
    name_slot = (AnimationSlot *)(manager->animations.items + j * 4);
    if (String_Equals(&name_slot->animation->name, (String *)&path) != 0) {
      found_name_slot = (AnimationSlot *)(manager->animations.items + j * 4);
      kind = found_name_slot->animation->kind;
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

int AnimationManager_Load(AnimationManager *manager, String *name) {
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
  data = (Header2 *)ResourceManager_Load((ResourceManager *)AT(int, manager->engine, 20),
                                         (NameBuffer *)String_CStr((String *)&path), NULL);
  if (data != NULL) {
    animation_count = manager->animations.count;
    for (i = 0; i < animation_count; i++) {
      slot = (AnimationSlot *)(manager->animations.items + i * 4);
      if (String_Equals(&slot->animation->name, (String *)&path) != 0) {
        found_path = path;
        result = 1;
        FREE(found_path);
        return result;
      }
    }
    result = (int)AnimationManager_CreateFromData(manager, (String *)&path, data);
    finished_path = path;
    FREE(finished_path);
  } else {
    missing_path = path;
    result = 0;
    FREE(missing_path);
  }
  return result;
}

int AnimationManager_Destroy(AnimationManager *manager, int free_memory) {
  int result;

  manager->engine = (int)AnimationManager_methods;
  result = manager->animations.methods;
  if (result != 0) {
    FREE(result);
    manager->animations.methods = 0;
    result = 0;
  }
  if (free_memory != 0) {
    return operator_delete((int)manager);
  }
  return result;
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

int VertexAnimation_Update(Animation *animation, Mesh *mesh, AnimationState *state) {
  int has_changed;
  int time;
  int step;

  has_changed = 0;
  if ((animation->channels & 1) != 0) {
    MEMMOVE(mesh->vertex_data->byte_texture_coords, mesh->base_vertex_data[2], mesh->vertex_count * 2);
    VertexAnimation_ApplyTexCoords(animation->texture_coords, state);
    has_changed = 1;
  }
  if ((animation->channels & 2) != 0) {
    MEMMOVE(mesh->vertex_data->unknown_4, mesh->base_vertex_data[1], mesh->vertex_count * 4);
    VertexAnimation_ApplyColours(animation->colours, state);
    has_changed = 1;
  }
  if ((animation->channels & 4) != 0) {
    MEMMOVE(mesh->vertex_data->unknown_0, *mesh->base_vertex_data, 12 * mesh->vertex_count);
    VertexAnimation_ApplyPositions(animation->positions, state);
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

Animator *Animator_Create(Animator *animator) {
  if (animator == NULL) {
    animator = (Animator *)operator_new(84);
    if (animator == NULL) {
      animator = NULL;
      return animator;
    }
  }
  animator->methods = (int)Animator_methods;
  animator->name.data = NULL;
  animator->unknown_18 = (int)Array4_methods;
  animator->unknown_24 = 0;
  animator->unknown_28 = 16;
  animator->unknown_1c = (int)MALLOC(0);
  animator->unknown_20 = 0;
  animator->unknown_2c = (int)BoneList_methods;
  animator->unknown_38 = 0;
  animator->unknown_3c = 16;
  animator->unknown_30 = (int)MALLOC(0);
  animator->unknown_34 = 0;
  animator->unknown_40 = (int)Array5_methods;
  animator->unknown_4c = 0;
  animator->unknown_50 = 16;
  animator->items = MALLOC(0);
  animator->item_count = 0;
  String_AssignText(&animator->name, (char *)table_64);
  animator->unknown_c = -1;
  animator->unknown_14 = 65535;
  return animator;
}

int Animator_Destroy(Animator *animator, int free_memory) {
  unsigned int i;
  int result;
  ItemSlot *item;
  ItemSlot *item_slot;

  animator->methods = (int)Animator_methods;
  animator->unknown_c = -1;
  for (i = 0; *(unsigned int *)&animator->item_count > i; i++) {
    item = (ItemSlot *)&animator->items[i];
    if (item->unknown_0 != NULL) {
      String_Destroy(item->unknown_0, 1);
      item_slot = (ItemSlot *)&animator->items[i];
      item_slot->unknown_0 = NULL;
    }
  }
  animator->unknown_40 = (int)Array5_methods;
  if (animator->items != NULL) {
    FREE(animator->items);
    animator->items = NULL;
  }
  animator->unknown_2c = (int)BoneList_methods;
  if (animator->unknown_30 != 0) {
    FREE(animator->unknown_30);
    animator->unknown_30 = 0;
  }
  animator->unknown_18 = (int)Array4_methods;
  if (animator->unknown_1c != 0) {
    FREE(animator->unknown_1c);
    animator->unknown_1c = 0;
  }
  result = String_Destroy(&animator->name, 0);
  if (free_memory != 0) {
    return operator_delete((int)animator);
  }
  return result;
}

int AnimatorList_CreateFromData(List *list, AnyData *resource, Data *data) {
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

  kind = *(signed char *)&*data;
  if (kind == 3) {
    pivot_kind = data->pivot_kind;
    if (pivot_kind == 51) {
      pivot_animator = PivotAnimator_Create(NULL, (Engine *)list->methods);
      pivot_animator->angle_x = resource;
      pivot_animator->format = 1;
      PointerList_Append(&list->items, (VertexAnimator *)pivot_animator);
      created_animator = pivot_animator;
      return VCALL(created_animator, 4)(created_animator, resource);
    }
  }
  if (kind == 5) {
    animation_kind = data->animation_kind;
    if (animation_kind == 112) {
      pivot_animation = PivotAnimation_Create(NULL, (Engine *)list->methods);
      pivot_animation->group = resource;
      pivot_animation->format = 4;
      created_animation = pivot_animation;
      result = VCALL(created_animation, 4)(created_animation, resource);
      if (pivot_animation != NULL) {
        released_animation = pivot_animation;
        VCALL(released_animation, 20)(released_animation, 1);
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
    bone_animator = BoneAnimator_Create(NULL, (Engine *)list->methods);
    bone_animator->group = resource;
    bone_animator->format = 2;
    created_bone = bone_animator;
    result = VCALL(created_bone, 4)(created_bone, resource);
    if (bone_animator != NULL) {
      released_bone = bone_animator;
      VCALL(released_bone, 20)(released_bone, 1);
    }
  }
  return result;
}

int AnimatorList_Load(List *list, AnyData *resource) {
  Data *data;
  int animator_count;
  int index;
  Animator *animator;

  data = (Data *)ResourceManager_LoadById((ResourceManager *)AT(int, list->methods, 20), resource, NULL);
  if (data != NULL) {
    animator_count = list->items.count;
    index = 0;
    while (index < animator_count) {
      animator = (Animator *)(list->items.items + index * 4);
      if (AT(int, animator->methods, 12) != (int)resource) {
        index++;
        continue;
      }
      return 1;
    }
    return AnimatorList_CreateFromData(list, resource, data);
  }
  Log_Print((Log *)AT(int, list->methods, 12), "\t> ERROR: Failed to open file!\n", 0);
  return 0;
}

void AllocateUnusedAnimationTrack(int unused, String *name) {
  int name_copy;
  int old_text;

  String_CopyConstruct((String *)&name_copy, name);
  AnimationTrack_Create(NULL);
  old_text = name_copy;
  FREE(old_text);
}

void Animation_AddEvent(Animation *animation, int frame, int callback, String *name) {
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
  BoundingBox *event_name;
  unsigned int needed_names;
  unsigned int new_name_capacity;
  int name_index;
  NameCopy *old_name;

  name_copy = NULL;
  length = (NameBuffer *)String_GetTextLength((String *)&name_copy, name);
  if (String_Allocate((String *)&name_copy, (int)length) != NULL) {
    name_copy->max_length = length;
    name_data = (int)name->data;
    String_CopyChars((String *)&name_copy, (char *)(name_data + 8));
  }
  needed_callbacks = animation->event_callback_count + 1;
  if (*(unsigned int *)&animation->event_callback_capacity < needed_callbacks) {
    new_callback_capacity = animation->event_callback_capacity + animation->event_callback_growth;
    animation->event_callback_capacity = new_callback_capacity;
    if (new_callback_capacity < needed_callbacks) {
      animation->event_callback_capacity = needed_callbacks;
    }
    animation->event_callbacks = REALLOC(animation->event_callbacks, animation->event_callback_capacity * 4);
  }
  callback_index = animation->event_callback_count;
  animation->event_callback_count = callback_index + 1;
  animation->event_callbacks[callback_index] = callback;
  needed_frames = animation->event_frame_count + 1;
  if (*(unsigned int *)&animation->event_frame_capacity < needed_frames) {
    new_frame_capacity = animation->event_frame_capacity + animation->event_frame_growth;
    animation->event_frame_capacity = new_frame_capacity;
    if (new_frame_capacity < needed_frames) {
      animation->event_frame_capacity = needed_frames;
    }
    animation->event_frames = REALLOC(animation->event_frames, animation->event_frame_capacity * 4);
  }
  frame_index = animation->event_frame_count;
  animation->event_frame_count = frame_index + 1;
  frames = animation->event_frames;
  frames[frame_index] = frame;
  event_name = Pointer_Create(NULL, frames);
  String_Assign(event_name, (int *)&name_copy);
  needed_names = animation->event_name_count + 1;
  if (*(unsigned int *)&animation->event_name_capacity < needed_names) {
    new_name_capacity = animation->event_name_capacity + animation->event_name_growth;
    animation->event_name_capacity = new_name_capacity;
    if (new_name_capacity < needed_names) {
      animation->event_name_capacity = needed_names;
    }
    animation->event_names = REALLOC(animation->event_names, animation->event_name_capacity * 4);
  }
  name_index = animation->event_name_count;
  animation->event_name_count = name_index + 1;
  animation->event_names[name_index] = event_name;
  old_name = name_copy;
  FREE(old_name);
}

AnimationTrack *AnimationTrack_Create(AnimationTrack *track) {
  if (track == NULL) {
    track = (AnimationTrack *)operator_new(152);
    if (track == NULL) {
      track = NULL;
      return track;
    }
  }
  track->name = 0;
  Matrix_Create(&track->transform);
  BoneList_Create((PointerArray *)&track->transform.vector.z);
  track->animation_id = -1;
  track->time = 0;
  track->is_playing = 0;
  track->flags = 0;
  track->is_paused = 0;
  track->is_finished = 0;
  track->unknown_24 = 1;
  track->mesh = NULL;
  Matrix_SetIdentity(&track->transform);
  return track;
}
