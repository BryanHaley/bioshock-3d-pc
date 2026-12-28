#ifndef BONE_ANIMATION_H
#define BONE_ANIMATION_H

#include "common.h"
#include "animation_player.h"
#include "collision.h"
#include "lists.h"
#include "matrices.h"
#include "scene_node.h"
#include "strings.h"

class BoneClipBase {
public:
  virtual ~BoneClipBase();

  int duration;
  int reserved_8[3];
  int name_text;
  int unknown_18;
  int reserved_1c;
  S4966 *track;
  unsigned int unknown_24;
  int reserved_28[4];
  int unknown_38;
  int reserved_3c[10];
  char reserved_64[2];
  short unknown_66;
  short rounds_slot;
  char reserved_6a[2];
};

class BoneClip : public BoneClipBase {
public:
  virtual ~BoneClip();
};

struct NodeId {
  short node_id;
  short unknown_2;
  NodeId *node_id_2;
  Block96 *unknown_8;
  Block97 *unknown_c;
  Block98 *unknown_10;
};

class BoneAnimation {
public:
  virtual ~BoneAnimation();
  virtual int Load(int *path);
  virtual int Method2();
  virtual int Method3();
  virtual int Method4();
  virtual int Method5(unsigned int argument1, int argument2, int argument3, int argument4);
  virtual void Update(int elapsed);
  virtual void Show();
  virtual int Method8();
  virtual int Method9();

  int is_looping;
  int time;
  int unknown_c;
  int clip_index;
  int is_paused;
  int unknown_18;
  int is_finished;
  GameEngine *engine;
  Matrix bone_matrix;
  Camera *camera;
  int unknown_68;
  Block151 *unknown_6c;
  int unknown_70;
  int unknown_74;
  int unknown_78;
};

class BoneAnimator : public Animator {
public:
  BoneAnimator(BaseEngine *engine);
  BoneAnimator();
  virtual char *LoadByName(NameBuffer *name);
  virtual int LoadById(AnyData *resource_id);
  virtual int Accept();
  virtual int Apply(Mesh *mesh, AnimationState *state);
  virtual ~BoneAnimator();

  void AddEvent(int frame, int callback, String *name);
  int Parse(NameBuffer *name, AnyData *resource_id, char *data);

  int unknown_54;
  int unknown_58;
  TrackEntries *vector_channel;
  TrackEntries *byte_channel;
  TrackEntries *packed_channel;
};

class Bone : public BoneNode {
public:
  virtual ~Bone();
  virtual int GetKind();

  Matrix unknown_88;
  int reserved_c8;
};

class SkeletalModel : public BoneNode {
public:
  int CreateAnimatedMesh(Sprite *ready_flag);
  int AttachBone(BoneTreeNode *root, Bone *bone, int parent_id);
  int AttachBoneSearch(BoneTreeNode *node, Bone *bone, int parent_id, unsigned char *visited);
  void Clear();
  void LoadBones(char *data, BufferedImage *cursor);
  int PlayAnimationById(int animation_id, int flags);
  int PlayAnimationByName(String *name, int flags);
  void SetEngine(GameEngine *engine);

  GameEngine *engine;
  BoundingBox unknown_8c;
  Vec3 clear_list;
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
  int position_y_2;
  int position_z_2;
  int rotation_x;
  int rotation_y;
  int rotation_z;
  int scale_x_2;
  int scale_y_2;
  int scale_z_2;
  int reserved_19c;
  TrackList tracks;
  int full_body_track;
  int upper_body_track;
  int lower_body_track;
  BoneAnimator *full_body_controller;
  BoneAnimator *upper_body_controller;
  BoneAnimator *lower_body_controller;
  VertexBindings *vertex_bindings;
  BoneList bones;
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

#ifdef PC
struct alignas(4) Key {
#else
struct Key {
#endif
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
  BoneKeyList rotation_keys;
  BoneKeyList translation_keys;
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

class BoneKey {
public:
  BoneKey();

  int unknown_0;
  unsigned short frame;
  char reserved_6[2];
  int time;
  int x_field;
  int reserved_10[6];
};

struct PackedLoopFlags {
  int reserved_0;
};

struct Slot16 {
  BoneClipBase *clip;
};

struct Slot3 {
  FullTrack *full_track;
};

struct FullTrack {
  int reserved_0[5];
  int unknown_14;
  int reserved_18[5];
  int unknown_2c;
  int matrix[160856];
};

struct BoneSlot {
  Node *node;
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

class BoneTrack {
public:
  int GetMatrix(Matrix *matrix, unsigned int frame, int unused);
  int Step(Matrix *transform, int unused_value);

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
  PositionKeys3 **position_keys_2;
  int position_count;
  int name_methods;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int rotation_index;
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

class PackedKeys {
public:
  PackedKeys();
  ~PackedKeys();

  char reserved_0[2];
  short unknown_2;
  int node_id_2;
  Block96 *packed_keys;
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

struct TrackSlot {
  Track *track;
};

struct TranslationSlot {
  int *unknown_0;
};

struct RotationSlot {
  int *unknown_0;
};

class VectorKeys {
public:
  VectorKeys();
  ~VectorKeys();

  char reserved_0[2];
  short unknown_2;
  int node_id_2;
  int unknown_8;
  int unknown_c;
  Block98 *vector_keys;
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

class ByteKeys {
public:
  ByteKeys();
  ~ByteKeys();

  char reserved_0[2];
  short unknown_2;
  int node_id_2;
  Block96 *byte_keys;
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
  int matrix[160856];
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

#ifdef PC
struct alignas(4) Block96 {
#else
struct Block96 {
#endif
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

struct RotationKey {
  RotationKeys3 *rotation_keys;
};

#ifndef PC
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
#endif

SkeletalModel *SkeletalModel_Create(SkeletalModel *, BaseEngine *);
SkeletalModel *SkeletalModel_CreateCopy(SkeletalModel *, Source5 *);
SkeletalModel *SkeletalModel_CreateEmpty(SkeletalModel *);
int SkeletalModel_Update(int, int);
void SkeletalModel_Destroy(SkeletalModel *, int);
BoneTrack *BoneTrack_Create(BoneTrack *);
Bone *Bone_Create(Bone *, int, String *);
BoneClip *BoneClip_Create(BoneClip *);
void ByteChannel_Destroy(ByteChannel *, int);
void PackedChannel_Destroy(PackedChannel *, int);
void SkeletonNode_Destroy(Node *, int);
void VectorChannel_Destroy(VectorChannel *, int);

#endif
