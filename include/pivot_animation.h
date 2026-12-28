#ifndef PIVOT_ANIMATION_H
#define PIVOT_ANIMATION_H

#include "common.h"
#include "animation_player.h"
#include "bone_animation.h"
#include "lists.h"
#include "matrices.h"
#include "strings.h"

class PivotAnimator : public Animator {
public:
  PivotAnimator(BaseEngine *engine);
  PivotAnimator();
  virtual char *LoadByName(NameBuffer *name);
  virtual int LoadById(AnyData *resource_id);
  virtual int Accept();
  virtual int Apply(Mesh *mesh, AnimationState *state);
  virtual int AddEntity(int entity);
  virtual ~PivotAnimator();

  int FireFrameEvents(AnimationState *state, int unused);
  int Parse(NameBuffer *name, AnyData *resource_id, char *data);

  int duration;
  unsigned char frame_rate;
  char reserved_59[1];
  unsigned short frame_count;
  short unknown_5c;
  char reserved_5e[2];
  int is_loaded;
  unsigned short track_count;
  char reserved_66[2];
  TrackEntries *tracks;
  LabelList labels;
  Matrix unknown_80;
  EventList event_array;
};

class PivotAnimation : public Animator {
public:
  PivotAnimation(BaseEngine *engine);
  virtual char *LoadByName(NameBuffer *name);
  virtual int LoadById(AnyData *resource_id);
  virtual int Accept();
  virtual int Apply(Mesh *mesh, AnimationState *state);
  virtual ~PivotAnimation();

  int Parse(int name, AnyData *resource_id, char *data);
  void SetupSegmentSmooth(Keys *keys, Frames2 *frames, int first_frame, int last_frame);

  int unknown_54;
  int unknown_58;
  short animation_type;
  char reserved_5e[2];
  TrackEntries *keys;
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

struct Sequence {
  int unknown_0;
  int unknown_4;
  int reserved_8[2];
  int unknown_10;
  int unknown_14;
};

struct Position3 {
  PngImage *bytes;
};

struct Position4 {
  PngImage *bytes;
};

class PivotTrack {
public:
  int Advance(Part2 *state);

  int reserved_0;
  int unknown_4;
  char reserved_8[2];
  short unknown_a;
  NodeId node_id;
  int offset_2;
  int reserved_24;
};

struct LabelSlot {
  Vec3 *label;
};

struct Track {
  ByteKeys *byte_keys;
  String unknown_4;
  int list[2];
  int unknown_10;
  int unknown_14;
  TrackEntries *entries;
  int list_2[2];
  int unknown_24;
  String unknown_28;
  int reserved_2c[2];
  String unknown_34;
  int reserved_38[2];
  int unknown_40;
  int unknown_44;
  int reserved_48[12];
  int bone_list[2];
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

#ifndef PC
extern const char sequence_methods[];
extern const char PivotAnimator_methods[];
extern const char PivotAnimation_methods[];
extern const char unnamed_animation[];
extern const char unnamed_pivot_animation[];
extern const char default_text[];
extern const char table_65[];
#endif

void PivotAnimation_SetupSegment(PivotAnimation *, Keys *, Frames3 *, int, int);
void PivotTrack_Initialise(PivotTrack *);
void PivotTrack_Destroy(PivotTrack *, int);
int KeyTrack_ApplyNextFrame(KeyTrack *, Matrix *, int, int);
void PivotAnimatorTrack_Destroy(Track *, int);
void PivotTrackList_Destroy(int, int);

#endif
