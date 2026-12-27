#ifndef PIVOT_ANIMATION_H
#define PIVOT_ANIMATION_H

#include "common.h"
#include "bone_animation.h"
#include "lists.h"

struct LabelArray {
  int methods;
  int items;
  int count;
  int capacity;
  int grow_by;
};

struct PivotAnimator {
  int methods;
  Engine *engine;
  int reserved_8;
  AnyData *angle_x;
  unsigned char format;
  char reserved_11[3];
  short time;
  char reserved_16[62];
  int duration;
  unsigned char frame_rate;
  char reserved_59[1];
  short frame_count;
  short unknown_5c;
  char reserved_5e[2];
  int is_loaded;
  unsigned short track_count;
  char reserved_66[2];
  TrackEntries *tracks;
  LabelArray labels;
  int reserved_80[16];
  EventArray event_array;
};

struct PivotAnimation {
  int methods;
  Engine *engine;
  int reserved_8;
  AnyData *group;
  unsigned char format;
  char reserved_11[3];
  NodeId node_id;
  int reserved_28[11];
  int unknown_54;
  int unknown_58;
  short animation_type;
  char reserved_5e[2];
  TrackEntries *keys;
};

struct List10 {
  int frame;
  int duration;
};

struct UnusedVersion {
  int name;
};

struct Part2 {
  Block64 *unknown_0;
  int unknown_4;
  int frame;
  int reserved_c[3];
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int reserved_24[26];
  Vec3 *offset;
  Vec3 *offset_2;
  Vec3 *offset_3;
};

struct KeyTimes {
  int reserved_0;
};

struct KeyTrack {
  char reserved_0[10];
  short rotation_count;
  short position_count;
  char reserved_e[2];
  RotationKeys *rotation_keys;
  PositionKeys *position_keys;
  int reserved_18;
  int rotation_frame;
  int position_frame;
};

struct RotationKeys {
  int reserved_0;
};

struct PositionKeys {
  int reserved_0;
};

struct Label {
  int reserved_0;
  String unknown_4;
};

struct Sequence {
  int unknown_0;
  int unknown_4;
  int reserved_8[2];
  int unknown_10;
  int unknown_14;
};

struct Position3 {
  Bytes *bytes;
};

struct Position4 {
  Bytes *bytes;
};

struct PivotTrack {
  int reserved_0;
  int unknown_4;
  char reserved_8[2];
  short unknown_a;
  short unknown_c;
  char reserved_e[14];
  int unknown_1c;
  int unknown_20;
};

struct LabelSlot {
  Label *label;
};

struct Track {
  ByteKeys *byte_keys;
  String unknown_4;
  List10 list;
  int unknown_10;
  int unknown_14;
  TrackEntries *entries;
  List10 list_2;
  int unknown_24;
  String unknown_28;
  int reserved_2c[2];
  String unknown_34;
  int reserved_38[2];
  int unknown_40;
  int unknown_44;
  int reserved_48[12];
  BoneList bone_list;
  int unknown_80;
};

struct Keys {
  int reserved_0[13];
  int unknown_34;
  S4471 *unknown_38;
  int unknown_3c;
  S4472 *unknown_40;
  int reserved_44[8];
  int unknown_64;
  int unknown_68;
};

struct Frames2 {
  int unknown_0;
  int start_time;
  int reserved_8[10];
};

struct Key3 {
  int reserved_0;
  int unknown_4;
  int reserved_8[2];
  int unknown_10;
  int reserved_14[5];
  int unknown_28;
};

struct Frames3 {
  int unknown_0;
  int start_time;
  int reserved_8[10];
};

struct Key4 {
  int reserved_0;
  int unknown_4;
  int reserved_8[2];
  int unknown_10;
};

extern const char sequence_methods[];
extern const char PivotAnimator_methods[];
extern const char PivotAnimation_methods[];
extern const char unnamed_animation[];
extern const char unnamed_pivot_animation[];
extern const char default_text[];
extern const char table_65[];

PivotAnimation *PivotAnimation_Create(PivotAnimation *, Engine *);
int PivotAnimation_Apply(PivotAnimation *, int, Part2 *);
int PivotAnimation_LoadById(PivotAnimation *, AnyData *);
char *PivotAnimation_LoadByName(PivotAnimation *, NameBuffer *);
int PivotAnimation_Parse(PivotAnimation *, int, AnyData *, char *);
void PivotAnimation_SetupSegment(Track *, Keys *, Frames3 *, int, int);
void PivotAnimation_SetupSegmentSmooth(Track *, Keys *, Frames2 *, int, int);
int PivotAnimation_Destroy(PivotAnimation *, int);
PivotAnimator *PivotAnimator_Create(PivotAnimator *, Engine *);
PivotAnimator *PivotAnimator_CreateDefault(PivotAnimator *);
int PivotAnimator_LoadById(PivotAnimator *, AnyData *);
char *PivotAnimator_LoadByName(PivotAnimator *, NameBuffer *);
int PivotAnimator_Parse(PivotAnimator *, NameBuffer *, AnyData *, char *);
int PivotAnimator_Destroy(PivotAnimator *, int);
int PivotTrack_Advance(TrackEntries *, Part2 *);
void PivotTrack_Initialise(PivotTrack *);
int PivotTrack_Destroy(Track *, int);
int KeyTrack_ApplyNextFrame(KeyTrack *, Matrix *, int, int);
int PivotAnimatorTrack_Destroy(Track *, int);
int PivotTrackList_Destroy(int, int);

#endif
