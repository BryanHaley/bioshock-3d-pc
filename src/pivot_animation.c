// Animations that move whole parts of a model.

#include "bioshock.h"

PivotAnimation *PivotAnimation_Create(PivotAnimation *animation, Engine *engine) {
  if (animation == NULL) {
    animation = (PivotAnimation *)operator_new(100);
    if (animation == NULL) {
      animation = NULL;
      return animation;
    }
  }
  Animator_Create((Animator *)animation);
  animation->methods = (int)PivotAnimation_methods;
  animation->engine = engine;
  animation->unknown_54 = -1;
  animation->unknown_58 = -1;
  String_AssignText((String *)((int)animation + 8), (char *)default_text);
  animation->animation_type = 0;
  animation->keys = NULL;
  return animation;
}

int PivotAnimation_Apply(PivotAnimation *animation, int unused, Part2 *part) {
  PivotTrack_Advance(animation->keys, part);
  return 1;
}

int PivotAnimation_LoadById(PivotAnimation *animation, AnyData *resource_id) {
  char message[256];
  char *data;
  BrewHelpers *helpers;

  data = ResourceManager_LoadById(animation->engine->resources, resource_id, NULL);
  helpers = GET_HELPER();
  if (data == NULL) {
    helpers->sprintf(message, "> Could Not Read Pivot Animation Data %d...\n", resource_id);
    return 0;
  }
  helpers->sprintf(message, "> Loading Pivot Animation Resource ID %d...\n", resource_id);
  PivotAnimation_Parse(animation, (int)unnamed_animation, resource_id, data);
  ResourceManager_UnloadById(animation->engine->resources, resource_id);
  return 1;
}

char *PivotAnimation_LoadByName(PivotAnimation *animation, NameBuffer *name) {
  char message[256];
  char *data;
  AnyData *resource_id;

  data = ResourceManager_Load(animation->engine->resources, name, NULL);
  if (data == NULL) {
    SPRINTF(message, "> Could Not Read Pivot Animation Data %s...\n", name);
    return NULL;
  }
  resource_id = (AnyData *)ResourceManager_FindIdByName(animation->engine->resources, name);
  SPRINTF(message, "> Loading Pivot Animation Resource ID %s...\n", name);
  PivotAnimation_Parse(animation, (int)name, resource_id, data);
  ResourceManager_Unload(animation->engine->resources, (char *)name);
  return (char *)1;
}

int PivotAnimation_Parse(PivotAnimation *animation, int name, AnyData *resource_id, char *data) {
  int text[64];
  int offset;
  UnusedVersion unused_version;
  unsigned char name_length;
  short last_frame;
  unsigned short node_count;
  UnusedVersion name_holder;
  UnusedVersion old_text;
  UnusedVersion name_text;
  short scale_x;
  short scale_y;
  UnusedVersion scale_z;
  unsigned char header_length;
  int index;
  PivotAnimation *node;
  TrackEntries *keys;
  short key_count;
  int key;
  String **manager;
  unsigned int new_count;
  unsigned int grown_capacity;
  int old_count;

  offset = 0;
  header_length = *(signed char *)&*data;
  offset = 1;
  ReadCursor_ReadString((int)data, (char *)text, header_length, (PngImage *)&offset);
  *(unsigned char *)((int)text + header_length) = 0;
  SPRINTF(text, "> Reading Pivot Animation %s...\n", name);
  ReadBytes((int)data, (FileSignature *)&animation->format, 1, (PngImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_version, (PngImage *)&offset);
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)text, name_length, (PngImage *)&offset);
  *(unsigned char *)((int)text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)((int)animation + 94), 1, (PngImage *)&offset);
  last_frame = 0;
  ReadUint16((int)data, (OutValue *)&last_frame, (Position4 *)&offset);
  ReadUint16((int)data, (OutValue *)&node_count, (Position4 *)&offset);
  index = 0;
  while (index < node_count) {
    node = PivotAnimation_Create(NULL, animation->engine);
    *(signed char *)&node->format = *(signed char *)&animation->format;
    old_text.name = 0;
    name_text.name = name;
    name_holder.name = name;
    StringBuffer_Assign((String3 *)((int)node + 8), (int *)&name_holder);
    if (old_text.name != 0) {
      operator_delete_array(name_text.name);
    }
    node->group = animation->group;
    node->animation_type = animation->animation_type;
    scale_z.name = 0;
    keys = (TrackEntries *)Array_New(1, 36, 1, (int)TextEntry_Create, scale_z.name);
    node->keys = keys;
    AT(short, keys, 10) = last_frame;
    ReadInt16((int)data, &node->node_id, (PngImage *)&offset);
    ReadInt16((int)data, &node->keys->node_id, (PngImage *)&offset);
    key_count = node->keys->node_id.node_id;
    scale_z.name = 0;
    node->keys->node_id.unknown_c = (Block97 *)Array_New(key_count, 12, 1, (int)Vec3_Create, scale_z.name);
    scale_z.name = 0;
    node->keys->node_id.unknown_10 = (Block98 *)Array_New(key_count, 12, 1, (int)Vec3_Create, scale_z.name);
    scale_z.name = 0;
    node->keys->offset_2 = (Vec3 *)Array_New(key_count, 12, 1, (int)Vec3_Create, scale_z.name);
    key = 0;
    node->keys->node_id.unknown_8 = (Block96 *)operator_new_array(key_count * 4);
    for (; key < key_count; key++) {
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_8 + key * 4), (PngImage *)&offset);
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_c + key * 12), (PngImage *)&offset);
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_c + key * 12 + 4), (PngImage *)&offset);
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_c + key * 12 + 8), (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&name_holder, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&old_text, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&name_text, (PngImage *)&offset);
      *(int *)((int)node->keys->node_id.unknown_10 + key * 12) = 360 * *(short *)&name_holder;
      *(int *)((int)node->keys->node_id.unknown_10 + key * 12 + 4) = 360 * *(short *)&old_text;
      *(int *)((int)node->keys->node_id.unknown_10 + key * 12 + 8) = 360 * *(short *)&name_text;
      ReadInt16((int)data, (NodeId *)&scale_x, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&scale_y, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&scale_z, (PngImage *)&offset);
      node->keys->offset_2[key].x = scale_x * 257;
      node->keys->offset_2[key].y = scale_y * 257;
      node->keys->offset_2[key].z = *(short *)&scale_z * 257;
    }
    manager = (String **)animation->engine->animations;
    new_count = (int)manager[3] + 1;
    if (*(unsigned int *)&manager[4] < new_count) {
      grown_capacity = (int)manager[4] + (int)manager[5];
      manager[4] = (String *)grown_capacity;
      if (grown_capacity < new_count) {
        manager[4] = (String *)new_count;
      }
      manager[2] = REALLOC(manager[2], (int)manager[4] * 4);
    }
    old_count = (int)manager[3];
    index++;
    manager[3] = (String *)(old_count + 1);
    manager[2][old_count].data = (char *)node;
  }
  return 1;
}

void PivotAnimation_SetupSegment(Track *track, Keys *keys, Frames3 *frames, int first_frame, int last_frame) {
  Frames3 *first;
  int start_time;
  Frames3 *last;
  int duration;
  int end_time;
  int begin_time;
  int start_value;
  int end_value;
  int step;
  Key4 *key;
  int step_small;

  first = &frames[first_frame];
  start_time = first->start_time;
  last = &frames[last_frame];
  track->list.frame = start_time;
  duration = last->start_time - start_time;
  track->list.duration = duration;
  if (duration == 0) {
    return;
  }
  end_time = last->start_time;
  begin_time = first->start_time;
  start_value = frames[first_frame].unknown_0;
  end_value = frames[last_frame].unknown_0;
  track->byte_keys = (ByteKeys *)(start_value * 0x10000);
  step = (end_value - start_value) * 0x10000 / (end_time - begin_time);
  key = (Key4 *)((int)keys + first_frame * 4);
  track->unknown_4.data = (char *)step;
  step_small = step >> 6;
  track->unknown_10 = key->unknown_4 * 0x10000;
  track->unknown_14 = (int)&keys->unknown_38[step_small * (keys->unknown_34 >> 6) >> 10];
  track->entries = (TrackEntries *)(key->unknown_10 * 0x10000);
  track->list_2.frame = (int)&keys->unknown_40[step_small * (keys->unknown_3c >> 6) >> 10];
}

void PivotAnimation_SetupSegmentSmooth(Track *track, Keys *keys, Frames2 *frames, int first_frame, int last_frame) {
  Frames2 *first;
  int start_time;
  Frames2 *last;
  int duration;
  int end_time;
  int begin_time;
  int end_value;
  int start_value;
  Key3 *key;
  int step;
  int step_small;

  first = &frames[first_frame];
  start_time = first->start_time;
  last = &frames[last_frame];
  track->list.frame = start_time;
  duration = last->start_time - start_time;
  track->list.duration = duration;
  if (duration == 0) {
    return;
  }
  end_time = last->start_time;
  begin_time = first->start_time;
  end_value = frames[last_frame].unknown_0;
  start_value = frames[first_frame].unknown_0;
  track->byte_keys = (ByteKeys *)(start_value * 0x10000);
  track->byte_keys = (ByteKeys *)((*(unsigned int *)(reciprocal_table + (end_time - begin_time) * 4) >> 15) *
                                      ((end_value - start_value) * 0x10000) >>
                                  16);
  key = (Key3 *)((int)keys + first_frame * 4);
  track->unknown_10 = key->unknown_4 * 0x10000;
  step = (int)track->unknown_4.data;
  step_small = step >> 6;
  track->unknown_14 = (int)&keys->unknown_38[step_small * (keys->unknown_34 >> 6) >> 10];
  track->entries = (TrackEntries *)(key->unknown_10 * 0x10000);
  track->list_2.frame = (int)&keys->unknown_40[step_small * (keys->unknown_3c >> 6) >> 10];
  track->unknown_40 = key->unknown_28 * 0x10000;
  track->unknown_44 = step * keys->unknown_64 + keys->unknown_68;
}

int PivotAnimation_Destroy(PivotAnimation *animation, int free_memory) {
  int result;

  animation->methods = (int)PivotAnimation_methods;
  if (animation->keys != NULL) {
    Array_Delete((int)animation->keys, 36, (int)PivotTrack_Destroy, 0);
  }
  animation->keys = NULL;
  result = Animator_Destroy((Animator *)animation, 0);
  if (free_memory != 0) {
    return operator_delete((int)animation);
  }
  return result;
}

PivotAnimator *PivotAnimator_Create(PivotAnimator *animator, Engine *engine) {
  if (animator == NULL) {
    animator = (PivotAnimator *)operator_new(212);
    if (animator == NULL) {
      animator = NULL;
      return animator;
    }
  }
  Animator_Create((Animator *)animator);
  animator->methods = (int)PivotAnimator_methods;
  LabelList_Create(&animator->labels);
  Matrix_Create((Matrix *)((int)animator + 128));
  EventList_Create(&animator->event_array);
  animator->duration = 0;
  animator->engine = engine;
  animator->frame_rate = 0;
  animator->frame_count = 0;
  animator->unknown_5c = 0;
  animator->is_loaded = 1;
  return animator;
}

PivotAnimator *PivotAnimator_CreateDefault(PivotAnimator *animator) {
  if (animator == NULL) {
    animator = (PivotAnimator *)operator_new(212);
    if (animator == NULL) {
      animator = NULL;
      return animator;
    }
  }
  Animator_Create((Animator *)animator);
  animator->methods = (int)PivotAnimator_methods;
  LabelList_Create(&animator->labels);
  Matrix_Create((Matrix *)((int)animator + 128));
  EventList_Create(&animator->event_array);
  animator->duration = 0;
  animator->frame_rate = 0;
  animator->frame_count = 0;
  animator->unknown_5c = 0;
  animator->is_loaded = 1;
  return animator;
}

int PivotAnimator_LoadById(PivotAnimator *animator, AnyData *resource_id) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %d...\n", resource_id);
  data = ResourceManager_LoadById(animator->engine->resources, resource_id, NULL);
  if (data != NULL) {
    PivotAnimator_Parse(animator, (NameBuffer *)unnamed_pivot_animation, resource_id, data);
    ResourceManager_UnloadById(animator->engine->resources, resource_id);
    return 1;
  }
  return 0;
}

char *PivotAnimator_LoadByName(PivotAnimator *animator, NameBuffer *name) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %s...\n", name);
  data = ResourceManager_Load(animator->engine->resources, name, NULL);
  if (data != NULL) {
    PivotAnimator_Parse(animator, name, (AnyData *)ResourceManager_FindIdByName(animator->engine->resources, name),
                        data);
    ResourceManager_Unload(animator->engine->resources, (char *)name);
    return (char *)1;
  }
  return data;
}

// Reads the tracks of moving parts and the named sequences from an animation file.
int PivotAnimator_Parse(PivotAnimator *animator, NameBuffer *name, AnyData *resource_id, char *data) {
  int text[64];
  int offset;
  unsigned char name_length;
  UnusedVersion unused_version;
  UnusedVersion x;
  short y;
  short z;
  unsigned char rate;
  unsigned short frames;
  int safe_rate;
  int seconds;
  int checked_rate;
  unsigned int track;
  int m;
  Label *label;
  unsigned int label_total;
  unsigned int grown_capacity;
  int label_index;
  Sequence *sequence;
  unsigned short rotation_count;
  ResourceEntry *rotation_track;
  unsigned int i;
  unsigned short position_count;
  ResourceEntry *position_track;
  unsigned int j;
  unsigned short scale_count;
  ResourceEntry *scale_track;
  unsigned int k;
  PivotAnimator *owner;

  offset = 0;
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)text, name_length, (PngImage *)&offset);
  *(unsigned char *)((int)text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)&animator->format, 1, (PngImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_version, (PngImage *)&offset);
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)text, name_length, (PngImage *)&offset);
  *(unsigned char *)((int)text + name_length) = 0;
  animator->time = 0;
  ReadBytes((int)data, (FileSignature *)&animator->frame_rate, 1, (PngImage *)&offset);
  ReadUint16((int)data, (OutValue *)&animator->frame_count, (Position4 *)&offset);
  rate = *(signed char *)&animator->frame_rate;
  if (rate * 0x10000 == 0) {
    seconds = 0x10000;
  } else {
    frames = animator->frame_count;
    if ((unsigned int)(rate * 0x10000) >= 4096) {
      safe_rate = rate * 0x10000;
    } else {
      safe_rate = 4096;
    }
    seconds = frames * 0x100000 / (safe_rate >> 12);
  }
  animator->duration = 1000 * seconds;
  if (rate * 0x10000 != 0) {
    if ((unsigned int)(rate * 0x10000) < 4096) {
      checked_rate = 4096;
    } else {
      checked_rate = rate * 0x10000;
    }
    CheckDivisor(checked_rate >> 12);
  }
  ReadUint16((int)data, (OutValue *)&animator->track_count, (Position4 *)&offset);
  track = 0;
  animator->tracks = (TrackEntries *)Array_New(animator->track_count, 40, 1, (int)PivotTrack_Initialise, 0);
  for (; animator->track_count > track; track++) {
    *(short *)((int)animator->tracks + track * 40) = track;
    ReadUint16((int)data, (OutValue *)((int)animator->tracks + track * 40 + 2), (Position4 *)&offset);
    ReadUint16((int)data, (OutValue *)((int)animator->tracks + track * 40 + 10), (Position4 *)&offset);
    rotation_count = *(short *)((int)animator->tracks + track * 40 + 10);
    if (rotation_count != 0) {
      *(int *)((int)animator->tracks + track * 40 + 16) = (int)operator_new_array(rotation_count * 8);
    }
    for (i = 0; AT(unsigned short, rotation_track = (ResourceEntry *)((int)animator->tracks + track * 40), 10) > i;
         i++) {
      ReadUint16((int)data, (OutValue *)((int)rotation_track->rotation_keys + i * 8), (Position4 *)&offset);
      ReadInt16((int)data, (NodeId *)&x, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&y, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&z, (PngImage *)&offset);
      *(short *)(*(int *)((int)animator->tracks + track * 40 + 16) + i * 8 + 2) = *(short *)&x;
      *(short *)(*(int *)((int)animator->tracks + track * 40 + 16) + i * 8 + 4) = y;
      *(short *)(*(int *)((int)animator->tracks + track * 40 + 16) + i * 8 + 6) = z;
    }
    ReadUint16((int)data, (OutValue *)((int)animator->tracks + track * 40 + 12), (Position4 *)&offset);
    position_count = *(short *)((int)animator->tracks + track * 40 + 12);
    if (position_count != 0) {
      *(int *)((int)animator->tracks + track * 40 + 20) = Array_New(position_count, 16, 1, (int)PivotKey_Create, 0);
    }
    for (j = 0; AT(unsigned short, position_track = (ResourceEntry *)((int)animator->tracks + track * 40), 12) > j;
         j++) {
      ReadUint16((int)data, (OutValue *)((int)position_track->packed_size + j * 16), (Position4 *)&offset);
      ReadInt32((int)data, (OutValue *)(*(int *)((int)animator->tracks + track * 40 + 20) + j * 16 + 4),
                (PngImage *)&offset);
      ReadInt32((int)data, (OutValue *)(*(int *)((int)animator->tracks + track * 40 + 20) + j * 16 + 8),
                (PngImage *)&offset);
      ReadInt32((int)data, (OutValue *)(*(int *)((int)animator->tracks + track * 40 + 20) + j * 16 + 12),
                (PngImage *)&offset);
    }
    ReadUint16((int)data, (OutValue *)((int)animator->tracks + track * 40 + 14), (Position4 *)&offset);
    scale_count = *(short *)((int)animator->tracks + track * 40 + 14);
    if (scale_count != 0) {
      *(int *)((int)animator->tracks + track * 40 + 24) = Array_New(scale_count, 16, 1, (int)PivotKey_Create, 0);
    }
    for (k = 0; AT(unsigned short, scale_track = (ResourceEntry *)((int)animator->tracks + track * 40), 14) > k; k++) {
      ReadUint16((int)data, (OutValue *)((int)scale_track->is_compressed + k * 16), (Position4 *)&offset);
      ReadInt16((int)data, (NodeId *)&x, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&y, (PngImage *)&offset);
      ReadInt16((int)data, (NodeId *)&z, (PngImage *)&offset);
      *(int *)(*(int *)((int)animator->tracks + track * 40 + 24) + k * 16 + 4) = *(short *)&x * 257;
      *(int *)(*(int *)((int)animator->tracks + track * 40 + 24) + k * 16 + 8) = y * 257;
      *(int *)(*(int *)((int)animator->tracks + track * 40 + 24) + k * 16 + 12) = z * 257;
    }
  }
  ReadUint32((int)data, (Label *)&x, (Position3 *)&offset);
  for (m = 0; (unsigned int)m < (unsigned int)x.name; m = (unsigned int)m + 1) {
    label = (Label *)operator_new(8);
    if (label != NULL) {
      label->unknown_4.data = NULL;
    }
    ReadUint32((int)data, label, (Position3 *)&offset);
    ReadBytes((int)data, (FileSignature *)&name_length, 1, (PngImage *)&offset);
    ReadCursor_ReadString((int)data, (char *)text, name_length, (PngImage *)&offset);
    String_AssignText(&label->unknown_4, (char *)text);
    label_total = animator->labels.count + 1;
    if (*(unsigned int *)&animator->labels.capacity < label_total) {
      grown_capacity = animator->labels.capacity + animator->labels.grow_by;
      animator->labels.capacity = grown_capacity;
      if (grown_capacity < label_total) {
        animator->labels.capacity = label_total;
      }
      animator->labels.items = (int)REALLOC(animator->labels.items, animator->labels.capacity * 4);
    }
    label_index = animator->labels.count;
    animator->labels.count = label_index + 1;
    *(int *)(animator->labels.items + label_index * 4) = (int)label;
    sequence = (Sequence *)operator_new(24);
    if (sequence != NULL) {
      sequence->unknown_10 = (int)sequence_methods;
      sequence->unknown_4 = 0;
      sequence->unknown_14 = 0;
      sequence->unknown_0 = 3;
    }
    VCALL(&sequence->unknown_10, OBJECT_DESTROY)(sequence, *(int *)&*label);
    VCALL(&sequence->unknown_10, 4)(sequence, text);
    owner = animator;
    VCALL(owner, 16)(owner, sequence);
  }
  animator->is_loaded = 1;
  ResourceManager_Unload(animator->engine->resources, (char *)text);
  return 1;
}

int PivotAnimator_Destroy(PivotAnimator *animator, int free_memory) {
  int label_count;
  int i;
  int sequence_count;
  int j;
  int result;
  int *sequence_slot;
  int sequence;
  int *sequence_clear;
  LabelSlot *label_slot;
  Label *label;
  LabelSlot *label_clear;

  animator->methods = (int)PivotAnimator_methods;
  if (animator->tracks != NULL) {
    Array_Delete((int)animator->tracks, 40, (int)PivotAnimatorTrack_Destroy, 0);
  }
  animator->tracks = NULL;
  label_count = animator->labels.count;
  for (i = 0; i < label_count; i++) {
    label_slot = (LabelSlot *)(animator->labels.items + i * 4);
    label = label_slot->label;
    if (label != NULL) {
      String_AssignText(&label->unknown_4, (char *)table_65);
      String_Destroy(&label->unknown_4, 0);
      operator_delete((int)label);
    }
    label_clear = (LabelSlot *)(animator->labels.items + i * 4);
    label_clear->label = NULL;
  }
  animator->labels.count = 0;
  sequence_count = animator->event_array.count;
  for (j = 0; j < sequence_count; j++) {
    sequence_slot = (int *)(animator->event_array.items + j * 4);
    sequence = *sequence_slot;
    if (sequence != 0) {
      String_Destroy((String *)(sequence + 4), 0);
      operator_delete(sequence);
    }
    sequence_clear = (int *)(animator->event_array.items + j * 4);
    *sequence_clear = 0;
  }
  animator->event_array.count = 0;
  animator->event_array.methods = (int)EventList_methods;
  if (animator->event_array.items != 0) {
    FREE(animator->event_array.items);
    animator->event_array.items = 0;
  }
  Matrix_Destroy((Matrix *)((int)animator + 128), 0);
  animator->labels.methods = (int)LabelList_methods;
  if (animator->labels.items != 0) {
    FREE(animator->labels.items);
    animator->labels.items = 0;
  }
  result = Animator_Destroy((Animator *)animator, 0);
  if (free_memory != 0) {
    return operator_delete((int)animator);
  }
  return result;
}

int PivotTrack_Advance(TrackEntries *track, Part2 *state) {
  int frame;
  int extra;
  int new_frame;
  KeyTimes *key_times;
  int key;
  int passed_key;

  if (state->unknown_20 == 0 || state->unknown_18 != 0) {
    state->unknown_20 = 0;
    state->unknown_4 = AT(short, track, 10);
    frame = state->frame;
    extra = 1 - state->unknown_1c;
    if (1 < *(unsigned int *)&state->unknown_1c) {
      extra = 0;
    }
    new_frame = frame + extra;
    state->frame = new_frame;
    key_times = (KeyTimes *)track->node_id.unknown_8;
    key = 0;
    passed_key = 0;
    while (*(int *)((int)key_times + key * 4) <= new_frame && track->node_id.node_id > key) {
      key++;
      passed_key = 1;
    }
    if (passed_key != 0) {
      key--;
    }
    Vec3_Copy(state->offset, (Vec3 *)((int)track->node_id.unknown_c + key * 12));
    Vec3_Copy(state->offset_2, (Vec3 *)((int)track->node_id.unknown_10 + key * 12));
    Vec3_Copy(state->offset_3, &track->offset_2[key]);
    if (state->frame >= AT(short, track, 10)) {
      state->unknown_20 = 1;
      if (state->unknown_18 != 0) {
        state->frame = 0;
      }
    }
  }
  return 1;
}

void PivotTrack_Initialise(PivotTrack *track) {
  if (track == NULL) {
    track = (PivotTrack *)operator_new(40);
  }
  if (track != NULL) {
    track->unknown_4 = 0;
    track->unknown_a = 0;
    track->unknown_c = 0;
    track->unknown_1c = 0;
    track->unknown_20 = 0;
  }
}

int PivotTrack_Destroy(Track *track, int free_self) {
  int result;

  if (track->unknown_14 != 0) {
    operator_delete_array(track->unknown_14);
  }
  track->unknown_14 = 0;
  if (track->entries != NULL) {
    Array_Delete((int)track->entries, 12, (int)PointSlot_Destroy, 0);
  }
  track->entries = NULL;
  if (track->list_2.frame != 0) {
    Array_Delete(track->list_2.frame, 12, (int)PointSlot_Destroy, 0);
  }
  track->list_2.frame = 0;
  if (track->list_2.duration != 0) {
    Array_Delete(track->list_2.duration, 12, (int)PointSlot_Destroy, 0);
  }
  track->list_2.duration = 0;
  result = String_Destroy(&track->unknown_4, 0);
  if (free_self != 0) {
    return operator_delete((int)track);
  }
  return result;
}

int KeyTrack_ApplyNextFrame(KeyTrack *track, Matrix *matrix, int third, int fourth) {
  Vec3 values;
  unsigned short rotation_count;
  int rotation_frame;
  unsigned short position_count;
  RotationKeys *rotation_keys;
  int last_angle;
  unsigned int next_rotation;
  int position_frame;
  PositionKeys *position_keys;
  int last_position;
  unsigned int next_position;

  rotation_count = track->rotation_count;
  rotation_frame = track->rotation_frame;
  position_count = track->position_count;
  if (rotation_count != 0) {
    rotation_keys = track->rotation_keys;
    if (rotation_frame == rotation_count) {
      values.x = 360 * *(short *)((int)rotation_keys + rotation_count * 8 - 6);
      values.y = 360 * *(short *)((int)track->rotation_keys + rotation_count * 8 - 4);
      last_angle = *(short *)((int)track->rotation_keys + rotation_count * 8 - 2);
    } else {
      values.x = 360 * *(short *)((int)rotation_keys + rotation_frame * 8 + 2);
      values.y = 360 * *(short *)((int)track->rotation_keys + rotation_frame * 8 + 4);
      last_angle = *(short *)((int)track->rotation_keys + rotation_frame * 8 + 6);
    }
    values.z = 360 * last_angle;
    Matrix_SetRotationFromAngles(matrix, &values, third, fourth);
  }
  next_rotation = rotation_frame + 1;
  if (next_rotation > rotation_count) {
    next_rotation = 0;
  }
  track->rotation_frame = next_rotation;
  position_frame = track->position_frame;
  if (position_count != 0) {
    position_keys = track->position_keys;
    if (position_frame == position_count) {
      values.x = *(int *)((int)position_keys + position_count * 16 - 12);
      values.y = *(int *)((int)track->position_keys + position_count * 16 - 8);
      last_position = *(int *)((int)track->position_keys + position_count * 16 - 4);
    } else {
      values.x = *(int *)((int)position_keys + position_frame * 16 + 4);
      values.y = *(int *)((int)track->position_keys + position_frame * 16 + 8);
      last_position = *(int *)((int)track->position_keys + position_frame * 16 + 12);
    }
    values.z = last_position;
    Matrix_SetTranslationFromVector(matrix, &values);
  }
  next_position = position_frame + 1;
  if (next_position > position_count) {
    next_position = 0;
  }
  track->position_frame = next_position;
  return 1;
}

int PivotAnimatorTrack_Destroy(Track *track, int free_self) {
  int result;

  if (track->unknown_10 != 0) {
    operator_delete_array(track->unknown_10);
  }
  track->unknown_10 = 0;
  if (track->unknown_14 != 0) {
    Array_Delete(track->unknown_14, 16, (int)PivotTrackList_Destroy, 0);
  }
  track->unknown_14 = 0;
  if (track->entries != NULL) {
    Array_Delete((int)track->entries, 16, (int)PivotTrackList_Destroy, 0);
  }
  track->entries = NULL;
  result = String_Destroy(&track->unknown_4, 0);
  if (free_self != 0) {
    return operator_delete((int)track);
  }
  return result;
}

int PivotTrackList_Destroy(int list, int free_self) {
  if (free_self == 0) {
    return list;
  }
  return operator_delete(list);
}
