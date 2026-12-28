// Animations that move whole parts of a model.

#include "bioshock.h"

PivotAnimation::PivotAnimation(BaseEngine *engine) {
  this->engine = engine;
  unknown_54 = -1;
  unknown_58 = -1;
  ((String *)((int)this + 8))->AssignText((char *)default_text);
  animation_type = 0;
  keys = NULL;
}

int PivotAnimation::Apply(Mesh *unused, AnimationState *part) {
  ((PivotTrack *)keys)->Advance((Part2 *)part);
  return 1;
}

int PivotAnimation::LoadById(AnyData *resource_id) {
  char message[256];
  char *data;
  BrewHelpers *helpers;

  data = engine->resources->LoadById(resource_id, NULL);
  helpers = (BrewHelpers *)GET_HELPER();
  if (data == NULL) {
    helpers->sprintf(message, "> Could Not Read Pivot Animation Data %d...\n", resource_id);
    return 0;
  }
  helpers->sprintf(message, "> Loading Pivot Animation Resource ID %d...\n", resource_id);
  Parse((int)unnamed_animation, resource_id, data);
  engine->resources->UnloadById(resource_id);
  return 1;
}

char *PivotAnimation::LoadByName(NameBuffer *name) {
  char message[256];
  char *data;
  AnyData *resource_id;

  data = engine->resources->Load(name, NULL);
  if (data == NULL) {
    SPRINTF(message, "> Could Not Read Pivot Animation Data %s...\n", name);
    return NULL;
  }
  resource_id = (AnyData *)engine->resources->FindIdByName(name);
  SPRINTF(message, "> Loading Pivot Animation Resource ID %s...\n", name);
  Parse((int)name, resource_id, data);
  engine->resources->Unload((char *)name);
  return (char *)1;
}

int PivotAnimation::Parse(int name, AnyData *resource_id, char *data) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    UnusedVersion scale_z;
    alignas(4) short scale_y;
    alignas(4) short scale_x;
    UnusedVersion name_text;
    UnusedVersion old_text;
    UnusedVersion name_holder;
    alignas(4) unsigned short node_count;
    alignas(4) short last_frame;
    alignas(4) unsigned char name_length;
    UnusedVersion unused_version;
    int offset;
    int text[64];
  } together;
  auto &scale_z = together.scale_z;
  auto &scale_y = together.scale_y;
  auto &scale_x = together.scale_x;
  auto &name_text = together.name_text;
  auto &old_text = together.old_text;
  auto &name_holder = together.name_holder;
  auto &node_count = together.node_count;
  auto &last_frame = together.last_frame;
  auto &name_length = together.name_length;
  auto &unused_version = together.unused_version;
  auto &offset = together.offset;
  auto &text = together.text;
#else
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
#endif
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
  header_length = *(signed char *)data;
  offset = 1;
  ReadCursor_ReadString((int)data, (char *)text, header_length, (BufferedImage *)&offset);
  *(unsigned char *)((int)text + header_length) = 0;
  SPRINTF(text, "> Reading Pivot Animation %s...\n", name);
  ReadBytes((int)data, (FileSignature *)&format, 1, (BufferedImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_version, (BufferedImage *)&offset);
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)text, name_length, (BufferedImage *)&offset);
  *(unsigned char *)((int)text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)((int)this + 94), 1, (BufferedImage *)&offset);
  last_frame = 0;
  ReadUint16((int)data, (OutValue *)&last_frame, (Position4 *)&offset);
  ReadUint16((int)data, (OutValue *)&node_count, (Position4 *)&offset);
  index = 0;
  while (index < node_count) {
    node = new PivotAnimation(engine);
    *(signed char *)&node->format = *(signed char *)&format;
    old_text.name = 0;
    name_text.name = name;
    name_holder.name = name;
    StringBuffer_Assign((String3 *)((int)node + 8), (int *)&name_holder);
    if (old_text.name != 0) {
      operator delete[]((void *)name_text.name);
    }
    node->group = group;
    node->animation_type = animation_type;
    scale_z.name = 0;
    keys = (TrackEntries *)Array_New(1, 36, 1, (int)TextEntry_Create, scale_z.name);
    node->keys = keys;
    AT(short, keys, 10) = last_frame;
    ReadInt16((int)data, (NodeId *)&node->node_id, (BufferedImage *)&offset);
    ReadInt16((int)data, &node->keys->node_id, (BufferedImage *)&offset);
    key_count = node->keys->node_id.node_id;
    scale_z.name = 0;
    node->keys->node_id.unknown_c = (Block97 *)Array_New(key_count, 12, 1, (int)Vec3_Create, scale_z.name);
    scale_z.name = 0;
    node->keys->node_id.unknown_10 = (Block98 *)Array_New(key_count, 12, 1, (int)Vec3_Create, scale_z.name);
    scale_z.name = 0;
    node->keys->offset_2 = (Vec3 *)Array_New(key_count, 12, 1, (int)Vec3_Create, scale_z.name);
    key = 0;
    node->keys->node_id.unknown_8 = (Block96 *)operator new[](key_count * 4);
    for (; key < key_count; key++) {
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_8 + key * 4), (BufferedImage *)&offset);
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_c + key * 12), (BufferedImage *)&offset);
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_c + key * 12 + 4), (BufferedImage *)&offset);
      ReadInt32((int)data, (OutValue *)((int)node->keys->node_id.unknown_c + key * 12 + 8), (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&name_holder, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&old_text, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&name_text, (BufferedImage *)&offset);
      *(int *)((int)node->keys->node_id.unknown_10 + key * 12) = 360 * *(short *)&name_holder;
      *(int *)((int)node->keys->node_id.unknown_10 + key * 12 + 4) = 360 * *(short *)&old_text;
      *(int *)((int)node->keys->node_id.unknown_10 + key * 12 + 8) = 360 * *(short *)&name_text;
      ReadInt16((int)data, (NodeId *)&scale_x, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&scale_y, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&scale_z, (BufferedImage *)&offset);
      node->keys->offset_2[key].x = scale_x * 257;
      node->keys->offset_2[key].y = scale_y * 257;
      node->keys->offset_2[key].z = *(short *)&scale_z * 257;
    }
    manager = (String **)engine->animations;
    new_count = (int)manager[3] + 1;
    if (*(unsigned int *)&manager[4] < new_count) {
      grown_capacity = (int)manager[4] + (int)manager[5];
      manager[4] = (String *)grown_capacity;
      if (grown_capacity < new_count) {
        manager[4] = (String *)new_count;
      }
      manager[2] = (String *)REALLOC(manager[2], (int)manager[4] * 4);
    }
    old_count = (int)manager[3];
    index++;
    manager[3] = (String *)(old_count + 1);
    manager[2][old_count].data = (char *)node;
  }
  return 1;
}

void PivotAnimation_SetupSegment(PivotAnimation *track, Keys *keys, Frames3 *frames, int first_frame, int last_frame) {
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
  (*(List10 *)&track->name.data).frame = start_time;
  duration = last->start_time - start_time;
  (*(List10 *)&track->name.data).duration = duration;
  if (duration == 0) {
    return;
  }
  end_time = last->start_time;
  begin_time = first->start_time;
  start_value = frames[first_frame].unknown_0;
  end_value = frames[last_frame].unknown_0;
  AT(ByteKeys *, track, 0) = (ByteKeys *)(start_value * 0x10000);
  step = (end_value - start_value) * 0x10000 / (end_time - begin_time);
  key = (Key4 *)((int)keys + first_frame * 4);
  (*(String *)&track->engine).data = (char *)step;
  step_small = step >> 6;
  *(int *)&track->format = key->unknown_4 * 0x10000;
  *(int *)&track->node_id = (int)&keys->unknown_38[step_small * (keys->unknown_34 >> 6) >> 10];
  track->entries = (int)(TrackEntries *)(key->unknown_10 * 0x10000);
  (*(List10 *)&track->event_callbacks).frame = (int)&keys->unknown_40[step_small * (keys->unknown_3c >> 6) >> 10];
}

void PivotAnimation::SetupSegmentSmooth(Keys *keys, Frames2 *frames, int first_frame, int last_frame) {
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
  (*(List10 *)&name.data).frame = start_time;
  duration = last->start_time - start_time;
  (*(List10 *)&name.data).duration = duration;
  if (duration == 0) {
    return;
  }
  end_time = last->start_time;
  begin_time = first->start_time;
  end_value = frames[last_frame].unknown_0;
  start_value = frames[first_frame].unknown_0;
  AT(ByteKeys *, this, 0) = (ByteKeys *)(start_value * 0x10000);
  AT(ByteKeys *, this, 0) = (ByteKeys *)((*(unsigned int *)(reciprocal_table + (end_time - begin_time) * 4) >> 15) *
                                             ((end_value - start_value) * 0x10000) >>
                                         16);
  key = (Key3 *)((int)keys + first_frame * 4);
  *(int *)&format = key->unknown_4 * 0x10000;
  step = (int)(*(String *)&engine).data;
  step_small = step >> 6;
  *(int *)&node_id = (int)&keys->unknown_38[step_small * (keys->unknown_34 >> 6) >> 10];
  entries = (int)(TrackEntries *)(key->unknown_10 * 0x10000);
  (*(List10 *)&event_callbacks).frame = (int)&keys->unknown_40[step_small * (keys->unknown_3c >> 6) >> 10];
  unknown_40 = key->unknown_28 * 0x10000;
  items = (String **)(step * keys->unknown_64 + keys->unknown_68);
}

PivotAnimation::~PivotAnimation() {
  if (keys != NULL) {
    Array_Delete((int)keys, 36, (int)PivotTrack_Destroy, 0);
  }
  keys = NULL;
}

PivotAnimator::PivotAnimator(BaseEngine *engine) {
  LabelList_Create(&labels);
  Matrix_Create((Matrix *)((int)this + 128));
  EventList_Create(&event_array);
  duration = 0;
  this->engine = engine;
  frame_rate = 0;
  *(short *)&frame_count = 0;
  unknown_5c = 0;
  is_loaded = 1;
}

PivotAnimator::PivotAnimator() {
  LabelList_Create(&labels);
  Matrix_Create((Matrix *)((int)this + 128));
  EventList_Create(&event_array);
  duration = 0;
  frame_rate = 0;
  *(short *)&frame_count = 0;
  unknown_5c = 0;
  is_loaded = 1;
}

int PivotAnimator::LoadById(AnyData *resource_id) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %d...\n", resource_id);
  data = engine->resources->LoadById(resource_id, NULL);
  if (data != NULL) {
    Parse((NameBuffer *)unnamed_pivot_animation, resource_id, data);
    engine->resources->UnloadById(resource_id);
    return 1;
  }
  return 0;
}

char *PivotAnimator::LoadByName(NameBuffer *name) {
  char message[256];
  char *data;

  SPRINTF(message, "\t>\tLoad animation %s...\n", name);
  data = engine->resources->Load(name, NULL);
  if (data != NULL) {
    Parse(name, (AnyData *)engine->resources->FindIdByName(name), data);
    engine->resources->Unload((char *)name);
    return (char *)1;
  }
  return data;
}

// Reads the tracks of moving parts and the named sequences from an animation file.
int PivotAnimator::Parse(NameBuffer *name, AnyData *resource_id, char *data) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    alignas(4) short z;
    alignas(4) short y;
    UnusedVersion x;
    UnusedVersion unused_version;
    alignas(4) unsigned char name_length;
    int offset;
    int text[64];
  } together;
  auto &z = together.z;
  auto &y = together.y;
  auto &x = together.x;
  auto &unused_version = together.unused_version;
  auto &name_length = together.name_length;
  auto &offset = together.offset;
  auto &text = together.text;
#else
  int text[64];
  int offset;
  unsigned char name_length;
  UnusedVersion unused_version;
  UnusedVersion x;
  short y;
  short z;
#endif
  unsigned char rate;
  unsigned short frames;
  int safe_rate;
  int seconds;
  int checked_rate;
  unsigned int track;
  int m;
  Vec3 *label;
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
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)text, name_length, (BufferedImage *)&offset);
  *(unsigned char *)((int)text + name_length) = 0;
  ReadBytes((int)data, (FileSignature *)&format, 1, (BufferedImage *)&offset);
  ReadInt16((int)data, (NodeId *)&unused_version, (BufferedImage *)&offset);
  ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
  ReadCursor_ReadString((int)data, (char *)text, name_length, (BufferedImage *)&offset);
  *(unsigned char *)((int)text + name_length) = 0;
  node_id = 0;
  ReadBytes((int)data, (FileSignature *)&frame_rate, 1, (BufferedImage *)&offset);
  ReadUint16((int)data, (OutValue *)&frame_count, (Position4 *)&offset);
  rate = *(signed char *)&frame_rate;
  if (rate * 0x10000 == 0) {
    seconds = 0x10000;
  } else {
    frames = *(short *)&frame_count;
    if ((unsigned int)(rate * 0x10000) >= 4096) {
      safe_rate = rate * 0x10000;
    } else {
      safe_rate = 4096;
    }
    seconds = frames * 0x100000 / (safe_rate >> 12);
  }
  duration = 1000 * seconds;
  if (rate * 0x10000 != 0) {
    if ((unsigned int)(rate * 0x10000) < 4096) {
      checked_rate = 4096;
    } else {
      checked_rate = rate * 0x10000;
    }
    CheckDivisor(checked_rate >> 12);
  }
  ReadUint16((int)data, (OutValue *)&track_count, (Position4 *)&offset);
  track = 0;
  tracks = (TrackEntries *)Array_New(track_count, 40, 1, (int)PivotTrack_Initialise, 0);
  for (; track_count > track; track++) {
    *(short *)((int)tracks + track * 40) = track;
    ReadUint16((int)data, (OutValue *)((int)tracks + track * 40 + 2), (Position4 *)&offset);
    ReadUint16((int)data, (OutValue *)((int)tracks + track * 40 + 10), (Position4 *)&offset);
    rotation_count = *(short *)((int)tracks + track * 40 + 10);
    if (rotation_count != 0) {
      *(int *)((int)tracks + track * 40 + 16) = (int)operator new[](rotation_count * 8);
    }
    for (i = 0; AT(unsigned short, rotation_track = (ResourceEntry *)((int)tracks + track * 40), 10) > i; i++) {
      ReadUint16((int)data, (OutValue *)((int)AT(RotationKeys5 *, rotation_track, 16) + i * 8), (Position4 *)&offset);
      ReadInt16((int)data, (NodeId *)&x, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&y, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&z, (BufferedImage *)&offset);
      *(short *)(*(int *)((int)tracks + track * 40 + 16) + i * 8 + 2) = *(short *)&x;
      *(short *)(*(int *)((int)tracks + track * 40 + 16) + i * 8 + 4) = y;
      *(short *)(*(int *)((int)tracks + track * 40 + 16) + i * 8 + 6) = z;
    }
    ReadUint16((int)data, (OutValue *)((int)tracks + track * 40 + 12), (Position4 *)&offset);
    position_count = *(short *)((int)tracks + track * 40 + 12);
    if (position_count != 0) {
      *(int *)((int)tracks + track * 40 + 20) = Array_New(position_count, 16, 1, (int)PivotKey_Create, 0);
    }
    for (j = 0; AT(unsigned short, position_track = (ResourceEntry *)((int)tracks + track * 40), 12) > j; j++) {
      ReadUint16((int)data, (OutValue *)((int)AT(AnyData *, position_track, 20) + j * 16), (Position4 *)&offset);
      ReadInt32((int)data, (OutValue *)(*(int *)((int)tracks + track * 40 + 20) + j * 16 + 4),
                (BufferedImage *)&offset);
      ReadInt32((int)data, (OutValue *)(*(int *)((int)tracks + track * 40 + 20) + j * 16 + 8),
                (BufferedImage *)&offset);
      ReadInt32((int)data, (OutValue *)(*(int *)((int)tracks + track * 40 + 20) + j * 16 + 12),
                (BufferedImage *)&offset);
    }
    ReadUint16((int)data, (OutValue *)((int)tracks + track * 40 + 14), (Position4 *)&offset);
    scale_count = *(short *)((int)tracks + track * 40 + 14);
    if (scale_count != 0) {
      *(int *)((int)tracks + track * 40 + 24) = Array_New(scale_count, 16, 1, (int)PivotKey_Create, 0);
    }
    for (k = 0; AT(unsigned short, scale_track = (ResourceEntry *)((int)tracks + track * 40), 14) > k; k++) {
      ReadUint16((int)data, (OutValue *)((int)AT(IsCompressed *, scale_track, 24) + k * 16), (Position4 *)&offset);
      ReadInt16((int)data, (NodeId *)&x, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&y, (BufferedImage *)&offset);
      ReadInt16((int)data, (NodeId *)&z, (BufferedImage *)&offset);
      *(int *)(*(int *)((int)tracks + track * 40 + 24) + k * 16 + 4) = *(short *)&x * 257;
      *(int *)(*(int *)((int)tracks + track * 40 + 24) + k * 16 + 8) = y * 257;
      *(int *)(*(int *)((int)tracks + track * 40 + 24) + k * 16 + 12) = z * 257;
    }
  }
  ReadUint32((int)data, (Vec3 *)&x, (Position3 *)&offset);
  for (m = 0; (unsigned int)m < (unsigned int)x.name; m = (unsigned int)m + 1) {
    label = (Vec3 *)operator new(8);
    if (label != NULL) {
      (*(String *)&label->y).data = NULL;
    }
    ReadUint32((int)data, label, (Position3 *)&offset);
    ReadBytes((int)data, (FileSignature *)&name_length, 1, (BufferedImage *)&offset);
    ReadCursor_ReadString((int)data, (char *)text, name_length, (BufferedImage *)&offset);
    ((String *)&label->y)->AssignText((char *)text);
    label_total = labels.count + 1;
    if (*(unsigned int *)&labels.capacity < label_total) {
      grown_capacity = labels.capacity + labels.grow_by;
      labels.capacity = grown_capacity;
      if (grown_capacity < label_total) {
        labels.capacity = label_total;
      }
      labels.items = (int)REALLOC(labels.items, labels.capacity * 4);
    }
    label_index = labels.count;
    labels.count = label_index + 1;
    *(int *)(labels.items + label_index * 4) = (int)label;
    sequence = (Sequence *)operator new(24);
    if (sequence != NULL) {
      sequence->unknown_10 = (int)sequence_methods;
      sequence->unknown_4 = 0;
      sequence->unknown_14 = 0;
      sequence->unknown_0 = 3;
    }
    VCALL(&sequence->unknown_10, OBJECT_DESTROY)(sequence, *(int *)label);
    VCALL(&sequence->unknown_10, 4)(sequence, text);
    owner = this;
    owner->AddEntity((int)sequence);
  }
  is_loaded = 1;
  engine->resources->Unload((char *)text);
  return 1;
}

PivotAnimator::~PivotAnimator() {
  int label_count;
  int i;
  int sequence_count;
  int j;
  int *sequence_slot;
  int sequence;
  int *sequence_clear;
  LabelSlot *label_slot;
  Vec3 *label;
  LabelSlot *label_clear;

  if (tracks != NULL) {
    Array_Delete((int)tracks, 40, (int)PivotAnimatorTrack_Destroy, 0);
  }
  tracks = NULL;
  label_count = labels.count;
  for (i = 0; i < label_count; i++) {
    label_slot = (LabelSlot *)(labels.items + i * 4);
    label = label_slot->label;
    if (label != NULL) {
      ((String *)&label->y)->AssignText((char *)table_65);
      String_Destroy((String *)&label->y, 0);
      operator delete((void *)(int)label);
    }
    label_clear = (LabelSlot *)(labels.items + i * 4);
    label_clear->label = NULL;
  }
  labels.count = 0;
  sequence_count = event_array.count;
  for (j = 0; j < sequence_count; j++) {
    sequence_slot = (int *)((int)event_array.entity + j * 4);
    sequence = *sequence_slot;
    if (sequence != 0) {
      String_Destroy((String *)(sequence + 4), 0);
      operator delete((void *)sequence);
    }
    sequence_clear = (int *)((int)event_array.entity + j * 4);
    *sequence_clear = 0;
  }
  event_array.count = 0;
  AT(int, &event_array, 0) = (int)EventList_methods;
  if (event_array.entity != NULL) {
    FREE(event_array.entity);
    event_array.entity = NULL;
  }
  Matrix_Destroy((Matrix *)((int)this + 128), 0);
  AT(int, &labels, 0) = (int)LabelList_methods;
  if (labels.items != 0) {
    FREE(labels.items);
    labels.items = 0;
  }
}

int PivotTrack::Advance(Part2 *state) {
  int frame;
  int extra;
  int new_frame;
  KeyTimes *key_times;
  int key;
  int passed_key;

  if (state->unknown_20 == 0 || state->unknown_18 != 0) {
    state->unknown_20 = 0;
    state->unknown_4 = unknown_a;
    frame = state->frame;
    extra = 1 - state->unknown_1c;
    if (1 < *(unsigned int *)&state->unknown_1c) {
      extra = 0;
    }
    new_frame = frame + extra;
    state->frame = new_frame;
    key_times = (KeyTimes *)node_id.unknown_8;
    key = 0;
    passed_key = 0;
    while (*(int *)((int)key_times + key * 4) <= new_frame && node_id.node_id > key) {
      key++;
      passed_key = 1;
    }
    if (passed_key != 0) {
      key--;
    }
    state->offset->Copy2((Vec3 *)((int)node_id.unknown_c + key * 12));
    state->offset_2->Copy2((Vec3 *)((int)node_id.unknown_10 + key * 12));
    state->offset_3->Copy2(&((Vec3 *)offset_2)[key]);
    if (state->frame >= unknown_a) {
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
    track = (PivotTrack *)operator new(40);
  }
  if (track != NULL) {
    track->unknown_4 = 0;
    track->unknown_a = 0;
    track->node_id.node_id = 0;
    track->node_id.unknown_10 = NULL;
    track->offset_2 = 0;
  }
}

void PivotTrack_Destroy(PivotTrack *track, int free_self) {
  int result;

  if (track->node_id.unknown_8 != NULL) {
    operator delete[](track->node_id.unknown_8);
  }
  track->node_id.unknown_8 = NULL;
  if (track->node_id.unknown_c != NULL) {
    Array_Delete((int)track->node_id.unknown_c, 12, (int)PointSlot_Destroy, 0);
  }
  track->node_id.unknown_c = NULL;
  if ((*(List10 *)&track->node_id.unknown_10).frame != 0) {
    Array_Delete((*(List10 *)&track->node_id.unknown_10).frame, 12, (int)PointSlot_Destroy, 0);
  }
  (*(List10 *)&track->node_id.unknown_10).frame = 0;
  if ((*(List10 *)&track->node_id.unknown_10).duration != 0) {
    Array_Delete((*(List10 *)&track->node_id.unknown_10).duration, 12, (int)PointSlot_Destroy, 0);
  }
  (*(List10 *)&track->node_id.unknown_10).duration = 0;
  String_Destroy((String *)&track->unknown_4, 0);
  if (free_self != 0) {
    operator delete((void *)(int)track);
    return;
  }
  return;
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
    matrix->SetRotationFromAngles(&values, third, fourth);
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
    matrix->SetTranslationFromVector(&values);
  }
  next_position = position_frame + 1;
  if (next_position > position_count) {
    next_position = 0;
  }
  track->position_frame = next_position;
  return 1;
}

void PivotAnimatorTrack_Destroy(Track *track, int free_self) {
  int result;

  if (track->unknown_10 != 0) {
    operator delete[]((void *)track->unknown_10);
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
  String_Destroy(&track->unknown_4, 0);
  if (free_self != 0) {
    operator delete((void *)(int)track);
    return;
  }
  return;
}

void PivotTrackList_Destroy(int list, int free_self) {
  if (free_self == 0) {
    return;
  }
  operator delete((void *)list);
  return;
}
