#ifndef BONE_ANIMATION_H
#define BONE_ANIMATION_H

#include "common.h"
#include "lists.h"
#include "matrices.h"

struct BoneClip {
  int *methods;
  int duration;
  unsigned char frames_per_second;
  char reserved_9[1];
  unsigned short frame_count;
  short unknown_c;
  short unknown_e;
  int unknown_10;
  int name;
  int unknown_18;
  int tracks;
  Track **track;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int markers;
  int *unknown_34;
  int unknown_38;
  int unknown_3c;
  int unknown_40;
};

struct NodeId {
  short node_id;
  short unknown_2;
  NodeId *node_id_2;
  Block96 *unknown_8;
  Block97 *unknown_c;
  Block98 *unknown_10;
};

struct BoneAnimation {
  int *methods;
  int is_looping;
  int time;
  int reserved_c;
  int clip_index;
  int is_paused;
  int reserved_18;
  int is_finished;
  Engine *engine;
  Matrix bone_matrix;
};

struct BoneAnimator {
  int methods;
  Engine *engine;
  int reserved_8;
  AnyData *group;
  unsigned char format;
  char reserved_11[1];
  short channel_flags;
  NodeId node_id;
  int reserved_28[11];
  int unknown_54;
  int unknown_58;
  TrackEntries *vector_channel;
  TrackEntries *byte_channel;
  TrackEntries *packed_channel;
};

struct Bone {
  int methods;
  int reserved_4[12];
  int world_x;
  int world_y;
  int world_z;
  int reserved_40[10];
  short bone_id;
  char reserved_6a[6];
  Bone **children;
  unsigned int child_count;
  int reserved_78[3];
  int unknown_84;
  int reserved_88[16];
  NodeId vertex_range;
};

struct TrackArray {
  int methods;
  int items;
  int count;
  int capacity;
  int grow_by;
};

struct SkeletalModel {
  int methods;
  int reserved_4[31];
  String name;
  int reserved_84;
  Engine *engine;
  int reserved_8c[24];
  int unknown_ec;
  int unknown_f0;
  int unknown_f4;
  int box_low_z;
  int box_high_x;
  int box_high_y;
  int clear_list;
  int unknown_108;
  int unknown_10c;
  int sphere_radius;
  MeshBuffers *base_mesh;
  MeshBuffers *animated_mesh;
  int has_animated_mesh;
  OutValue *indices;
  TrackEntries *rest_positions;
  int vertex_count;
  NodeId node_id;
  int reserved_140[2];
  NodeId unused_id;
  int reserved_15c[7];
  int position_x;
  int position_y;
  int position_z;
  int rotation_x;
  int rotation_y;
  int rotation_z;
  int scale_x;
  int scale_y;
  int scale_z;
  int reserved_19c;
  TrackArray tracks;
  int full_body_track;
  int upper_body_track;
  int lower_body_track;
  Animation *full_body_controller;
  Animation *upper_body_controller;
  Animation *lower_body_controller;
  VertexBindings *vertex_bindings;
  PointerArray bones;
  int bone_count;
  unsigned char unknown_1e8;
  char reserved_1e9[3];
};

struct Text2 {
  int reserved_0[64];
  int byte_green;
  int byte_alpha;
};

struct LastKeyX {
  PositionKeys3 *position_keys;
};

struct TrackEntries {
  Vec3 offset[1];
  NodeId node_id;
  Vec3 *offset_2;
  short *unknown_24;
  NodeId **node_id_2;
  NodeId **node_id_3;
  int byte_slot;
  int byte_capacity;
  int unknown_38;
};

struct Key {
  short key_time;
  char reserved_2[6];
  unsigned short unknown_8;
};

struct PositionKey {
  short position_time;
  char pad_2[2];
  int unknown_4;
  int unknown_8;
  char pad_c[4];
  unsigned short unknown_10;
};

struct KeyData {
  Block172 *unknown_0;
  int reserved_4[2];
  int unknown_c;
};

struct EmptyList {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct LoadState {
  int *failed_name;
  int unknown_4;
  int unknown_8;
  BoneMarkerList *bone_marker_list;
  BoneTrackList *bone_track_list;
};

struct OutValue {
  int shifted_top;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int reserved_10[15];
};

struct BoneTrack2 {
  short index;
  short unknown_2;
  BoneClip *clip;
  RotationKeys2 rotation_keys;
  RotationKeys2 translation_keys;
  unsigned char unknown_30;
  char reserved_31[3];
  int name;
  int unknown_38;
  int unknown_3c;
};

struct BoneTrackList {
  int reserved_0;
  BoneTrack2 **bone_track;
  int track_index;
  int new_track_capacity;
  int unknown_10;
};

struct BoneMarkerList {
  int reserved_0;
  OutValue **target;
  int marker_index;
  int new_marker_capacity;
  int unknown_10;
};

struct BoneKey {
  int unknown_0;
  unsigned short frame;
  char reserved_6[2];
  int time;
  int x_field;
  OutValue target;
};

struct PackedLoopFlags {
  int reserved_0;
};

struct Slot16 {
  Clip *clip;
};

struct Slot3 {
  FullTrack *full_track;
};

struct FullTrack {
  int reserved_0[5];
  int unknown_14;
  int reserved_18[5];
  int unknown_2c;
  Matrix matrix;
};

struct BoneSlot {
  Node *node;
};

struct BoneAnimationData {
  int reserved_0[7];
  int *unknown_1c;
  int reserved_20[4];
  int *unknown_30;
  int reserved_34[4];
  HandlerName **handler_name;
  unsigned int unknown_48;
  char reserved_4c[14];
  unsigned short unknown_5a;
  int reserved_5c;
  int unknown_60;
  unsigned short unknown_64;
  char reserved_66[2];
  S4324 *unknown_68;
  int reserved_6c[10];
  int unknown_94;
  int reserved_98[4];
  int unknown_a8;
  int reserved_ac[4];
  int unknown_bc;
  int reserved_c0;
  Event **event;
  int event_count;
};

struct Sphere {
  int reserved_0[3];
  int unknown_c;
};

struct BoneListSource {
  int reserved_0;
  Bone **bones;
  unsigned int count;
};

struct EventSlot {
  Event *event;
};

struct HandlerSlot {
  HandlerName *handler_name;
};

struct HandlerName {
  OtherName *other_name;
};

struct EventName {
  int name_length;
  int reserved_4;
  char unknown_8[1];
  char reserved_9[3];
};

struct OtherName {
  int other_length;
  int reserved_4;
  char unknown_8[1];
  char reserved_9[3];
};

struct BoneTrack {
  char reserved_0[2];
  unsigned short unknown_2;
  int unknown_4;
  char reserved_8[2];
  unsigned short rotation_key_count;
  short position_key_count;
  char reserved_e[2];
  RotationKeys4 *rotation_keys;
  PositionKeys2 *position_keys;
  int reserved_18;
  int key_index;
  int unknown_20;
  int unknown_24;
  int name_methods;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
};

struct Source5 {
  int reserved_0[65];
  EmptyList empty_list;
  MeshBuffers *mesh_buffers;
  int reserved_118[2];
  OutValue *target;
  int reserved_124;
  int unknown_128;
  short unknown_12c;
  char reserved_12e[2];
  int unknown_130;
  char reserved_134[29];
  signed char unknown_151;
  char reserved_152[2];
};

struct PackedKeys {
  int reserved_0;
  int unknown_4;
  PackedKeys *packed_keys;
};

struct ByteChannel {
  int reserved_0;
  String unknown_4;
  int reserved_8[5];
  int unknown_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  S5078 *unknown_2c;
  int track_total;
};

struct PackedChannel {
  int reserved_0;
  String unknown_4;
  int reserved_8[4];
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int unknown_24;
  S5080 *unknown_28;
  int track_total;
};

struct Tree {
  int reserved_0[3];
  TrackEntries *entries;
  TrackEntries *entries_2;
  TrackEntries *entries_3;
  int unknown_18;
  int result;
};

struct TrackSlot {
  Track *track;
};

struct TranslationSlot {
  int *unknown_0;
};

struct RotationSlot {
  int *unknown_0;
};

struct VectorKeys {
  int reserved_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  VectorKeys *vector_keys;
};

struct Item2 {
  int *method_table;
};

struct VectorChannel {
  int reserved_0;
  String unknown_4;
  int reserved_8[5];
  int unknown_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  S5095 *unknown_2c;
  int track_total;
};

struct ByteKeys {
  int reserved_0;
  int unknown_4;
  ByteKeys *byte_keys;
};

struct FileSignature {
  unsigned char unknown_0;
  signed char byte_p;
  signed char byte_n;
  signed char byte_g;
  signed char byte_return;
  signed char byte_newline;
  signed char byte_end_of_file;
  unsigned char unknown_7;
};

struct Block29 {
  int reserved_0;
  Matrix matrix;
};

struct BoneTreeNode {
  int reserved_0[26];
  short bone_id;
  char reserved_6a[6];
  BoneTreeNode **children;
  unsigned int child_count;
};

struct Visited {
  int reserved_0[64];
};

struct Child {
  BoneTreeNode *bone_tree_node;
};

struct RotationKeys3 {
  int reserved_0[3];
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
};

struct PositionKeys3 {
  int reserved_0[7];
  int unknown_1c;
  int unknown_20;
  int unknown_24;
};

struct Block96 {
  char reserved_0[2];
};

struct Block97 {
  int reserved_0;
};

struct Block98 {
  int reserved_0;
};

struct Weights {
  int reserved_0;
  unsigned char unknown_4;
  char reserved_5[3];
};

struct Block172 {
  int reserved_0[3];
  int unknown_c;
};

struct BoneTrack3 {
  int reserved_0[3];
  RotationKeys3 **rotation_keys;
  int rotation_count;
  int reserved_14[3];
  PositionKeys3 **position_keys;
  int position_count;
  int reserved_28[4];
  int rotation_index;
  int position_index;
};

struct RotationKey {
  RotationKeys3 *rotation_keys;
};

extern const char Clip_methods[];
extern const char BoneClip_methods[];
extern const char table_7[];
extern const char Buffer_methods[];
extern const char BoneAnimation_methods[];
extern const char BoneAnimator_methods[];
extern const char List11_methods[];
extern const char List13_methods[];
extern const char VectorChannel_array_methods[];
extern const char Bone_methods[];
extern const char SkeletalModel_methods[];
extern const char unnamed_bone_animation[];
extern const char empty_text[];
extern const char text_rker[];
extern const char text_used_d[];

SkeletalModel *SkeletalModel_Create(SkeletalModel *, Engine *);
int SkeletalModel_CreateAnimatedMesh(SkeletalModel *, int *);
SkeletalModel *SkeletalModel_CreateCopy(SkeletalModel *, Source5 *);
SkeletalModel *SkeletalModel_CreateEmpty(SkeletalModel *);
int SkeletalModel_AttachBone(SkeletalModel *, BoneTreeNode *, Bone *, int);
int SkeletalModel_AttachBoneSearch(SkeletalModel *, BoneTreeNode *, Bone *, int, unsigned char *);
void SkeletalModel_Clear(SkeletalModel *);
void SkeletalModel_LoadBones(SkeletalModel *, char *, PngImage *);
int SkeletalModel_PlayAnimationById(SkeletalModel *, int, int);
int SkeletalModel_PlayAnimationByName(SkeletalModel *, String *, int);
void SkeletalModel_SetEngine(SkeletalModel *, Engine *);
int SkeletalModel_Update(int, int);
Matrix *SkeletalModel_Destroy(SkeletalModel *, int);
BoneAnimator *BoneAnimator_Create(BoneAnimator *, Engine *);
BoneAnimator *BoneAnimator_CreateDefault(BoneAnimator *);
int BoneAnimator_LoadById(BoneAnimator *, AnyData *);
char *BoneAnimator_LoadByName(BoneAnimator *, NameBuffer *);
int BoneAnimator_Parse(BoneAnimator *, NameBuffer *, AnyData *, char *);
int BoneAnimator_Destroy(BoneAnimator *, int);
int BoneAnimation_Apply(BoneAnimationData *, Mesh *, AnimationState *);
int BoneAnimation_FireFrameEvents(BoneAnimationData *, AnimationState *, int);
int BoneAnimation_Load(BoneAnimation *, int *);
void BoneAnimation_Update(BoneAnimation *, int);
int *BoneAnimation_Destroy(BoneAnimation *, int);
BoneTrack *BoneTrack_Create(BoneTrack *);
int BoneTrack_GetMatrix(BoneTrack *, Matrix *, unsigned int, int);
int BoneTrack_Step(BoneTrack3 *, Matrix *, int);
Bone *Bone_Create(Bone *, int, String *);
Matrix *Bone_Destroy(Bone *, int);
BoneClip *BoneClip_Create(BoneClip *);
int BoneClip_Destroy(BoneClip *, int);
NodeId *ByteKeys_Create(NodeId *);
ByteKeys *ByteKeys_Destroy(ByteKeys *, int);
NodeId *PackedKeys_Create(NodeId *);
PackedKeys *PackedKeys_Destroy(PackedKeys *, int);
NodeId *VectorKeys_Create(NodeId *);
VectorKeys *VectorKeys_Destroy(VectorKeys *, int);
int BoneClipBase_Destroy(Clip *, int);
BoneKey *BoneKey_Create(BoneKey *);
Sphere *BoundingSphere_Copy(Sphere *, EmptyList *);
int ByteChannel_Destroy(ByteChannel *, int);
int PackedChannel_Destroy(PackedChannel *, int);
int Skeleton_Destroy(Tree *, int);
int SkeletonNode_Destroy(Node *, int);
Item2 *SkeletonSet_Destroy(CollisionWorld *, int);
int VectorChannel_Destroy(VectorChannel *, int);

#endif
