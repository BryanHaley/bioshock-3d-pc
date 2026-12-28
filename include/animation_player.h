#ifndef ANIMATION_PLAYER_H
#define ANIMATION_PLAYER_H

#include "common.h"
#include "lists.h"
#include "matrices.h"
#include "model.h"
#include "strings.h"

class Animator {
public:
  Animator();
  virtual char *LoadByName(NameBuffer *name);
  virtual int LoadById(AnyData *resource_id);
  virtual int Accept();
  virtual int Apply(Mesh *mesh, AnimationState *state);
  virtual int AddEntity(int entity);
  virtual ~Animator();

  BaseEngine *engine;
  String name;
  AnyData *group;
  unsigned char format;
  char reserved_11[1];
  short channel_flags;
  short node_id;
  char reserved_16[2];
  int entries;
  int *event_callbacks;
  int event_callback_count;
  int event_callback_capacity;
  int event_callback_growth;
  BoneList unknown_2c;
  int unknown_40;
  String **items;
  int event_name_count;
  int event_name_capacity;
  int event_name_growth;
};

class AnimationManager {
public:
  AnimationManager();
  ~AnimationManager();

  char *CreateFromData(String *name, Header2 *header);
  void Delete(int free_memory);
  void DeleteAll();
  BoneAnimator *FindById(AnyData *id, int variant);
  BoneAnimator *FindByName(String *name);
  BoneAnimator *FindByName2(String *name, int variant);
  int FindKindById(AnyData *id, int variant);
  int FindKindByName(String *name, int variant);
  int Load(String *name);

  int engine;
  int reserved_4;
  int unknown_8;
  Log *log;
  int unknown_10;
  int unknown_14;
};

class AnimatedModel : public Model {
public:
  AnimatedModel(GameEngine *engine);
  virtual ~AnimatedModel();
  virtual int GetKind();
  virtual int Update(int unused0, int copy_transform);

  int AddAnimationName(String *name);
  int AttachToBone(Bone *bone, Attachment *attachment, int bone_id);
  void FaceDirection(Vec3 *direction);
  int GetAnimationSlot();
  Bone *GetBone(int bone_id);
  int IsAnimationFinished(int animation_type, int part_index);
  int LoadAnimationByName(String *name);
  int LoadFromResources(AnyData *name);
  int LoadResource(AnyData *name);
  void MoveBackward(int distance);
  void MoveForward(int distance);
  void MoveLeft(int distance);
  void MoveRight(int distance);
  Enemy *PlayAnimationSlot(int slot, int loop);
  int ResumeAnimation(int animation_type, int part_index);
  void Roll(int angle);
  int SetAnimation(AnyData *animation);
  int SetAnimationName(char *name, int slot);
  int SetAnimationSpeed(int speed);
  void SetCurrentFrame(int frame);
  void SetForward(Vec3 *direction);
  int SetKeyEventValue(int event_kind, int value, int animation);
  void SetRight(Vec3 *direction);
  void SetTexture(char *texture_name);
  void SetUp(Vec3 *direction);
  void SetYaw(CameraNode *angle);
  void SetYaw2(CameraNode *yaw);
  int WrapFrameToRange(int first_frame, int last_frame);
  int Parse(char *data);
  BigDaddy *ChangeState(int state_id, int force);
  BigDaddy *ForceState(int state_id);
  int BigDaddyStateMachineUpdate(BaseEngine *engine);
  BigDaddy *SplicerStateMachineChangeState(int state_id, int force);
  BigDaddy *SplicerStateMachineForceState(int state_id);
  int SplicerStateMachineUpdate(BaseEngine *engine);

  Vec3 forward;
  Vec3 right;
  Vec3 up;
  int reserved_ec[8];
  Vec3 unknown_10c;
  Vec3 unknown_118;
  Vec3 unknown_124;
  int reserved_130[142];
  Vec3 unknown_368;
  int reserved_374[352];
};

struct Positions2 {
  char reserved_0[10];
  short frame_count;
  int reserved_c[5];
  short *key_times;
  short *key_frames;
  int reserved_28;
  Frames **frames;
};

struct Slot12 {
  Frames *frames;
};

struct Frames {
  char reserved_0[2];
  short unknown_2;
  short *unknown_4;
  int *unknown_8;
  int *unknown_c;
  int *unknown_10;
  int reserved_14;
  int unknown_18;
};

class AnimationTrack {
public:
  AnimationTrack();

  int reserved_0;
  int frame_count;
  int time;
  int animation_id;
  int body_part;
  int is_playing;
  int flags;
  int is_paused;
  int is_finished;
  int unknown_24;
  int name;
  MeshBuffers *mesh;
  Matrix transform;
  int reserved_70[10];
};

struct Material {
  int reserved_0[18];
  int *unknown_48;
  int reserved_4c[86];
  FrameData **frame_data;
  unsigned int unknown_1a8;
  int reserved_1ac[2];
  int second_current;
  int third_current;
  int current;
};

struct Track2 {
  int reserved_0[105];
  Block130 **unknown_1a4;
  unsigned int unknown_1a8;
  int reserved_1ac[2];
  int key_index;
  int key_index_2;
  int key_index_3;
};

struct Key2 {
  Block130 *unknown_0;
};

struct NameCopy {
  NameBuffer *max_length;
};

struct AnimationSlot {
  BoneAnimator *animation;
};

struct FrameEntry {
  FrameData *frame_data;
};

#ifdef PC
struct alignas(4) Data {
#else
struct Data {
#endif
  char reserved_0[1];
  signed char animation_kind;
  signed char pivot_kind;
};

struct Header2 {
  unsigned char unknown_0;
  unsigned char unknown_1;
  unsigned char unknown_2;
  char pad_3[94];
  unsigned char unknown_61;
  unsigned char unknown_62;
  unsigned char unknown_63;
  int unknown_64;
  int unknown_68;
  int unknown_6c;
  int unknown_70;
};

struct AnimationState {
  int reserved_0;
  int unknown_4;
  int time;
  int reserved_c[3];
  int is_looping;
  int is_paused;
  int is_finished;
  int unknown_24;
  int reserved_28;
  Vec3 **target;
  int matrix[160856];
};

struct Entry {
  Message *message;
  int unknown_4;
  unsigned char unknown_8;
  char reserved_9[3];
  Media *media;
  int reserved_10;
  Model *fallback;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
};

struct ItemSlot {
  String *unknown_0;
};

struct Block31 {
  int reserved_0[5];
  int unknown_14;
};

struct PositionZ3 {
  int reserved_0[16];
};

struct BoneLink {
  Bone *bone;
};

struct VertexData {
  int unknown_0;
  int unknown_4;
  ByteTextureCoords *byte_texture_coords;
};

struct Block130 {
  int reserved_0[2];
  int value;
};

struct Slot4 {
  BoneAnimator *animation;
};

struct Animation {
  MethodOffsets *methods;
  int reserved_4;
  String name;
  int id;
  unsigned char kind;
  char reserved_11[1];
  unsigned short channels;
  short variant;
  char reserved_16[6];
  int *event_callbacks;
  int event_callback_count;
  int event_callback_capacity;
  int event_callback_growth;
  int reserved_2c;
  int *event_frames;
  int event_frame_count;
  int event_frame_capacity;
  int event_frame_growth;
  int reserved_40;
  BoundingBox **event_names;
  int event_name_count;
  int event_name_capacity;
  int event_name_growth;
  int reserved_54[2];
  Positions2 *positions;
  TextureCoords *texture_coords;
  Colours *colours;
};

struct Part {
  int reserved_0[105];
  S4572 *unknown_1a4;
  unsigned int unknown_1a8;
  int reserved_1ac[2];
  int current;
  int current_2;
  int current_3;
};

struct TextureCoords {
  char reserved_0[10];
  short frame_count;
  int reserved_c[5];
  short *key_times;
  short *key_frames;
  int reserved_28;
  Frames **frames;
};

struct Slot27 {
  Frames *frames;
};

struct Colours {
  char reserved_0[10];
  short frame_count;
  int reserved_c[4];
  short *key_times;
  short *key_frames;
  int reserved_24;
  Frames **frames;
};

struct Slot28 {
  Frames *frames;
};

#ifndef PC
extern const char Animator_methods[];
extern const char BoneList_methods[];
extern const char Array4_methods[];
extern const char AnimationManager_methods[];
extern const char Array5_methods[];
extern const char AnimatedModel_methods[];
extern const char table_51[];
extern const char empty_name[];
extern const char table_64[];
extern const char text_anager_heap_used_d[];
#endif

void AnimatedModel_CopyForward(Vec3 *, AnimatedModel *);
void AnimatedModel_GetForward(Vec3 *, AnimatedModel *);
int VertexAnimation_ApplyColours(Colours *, AnimationState *);
int VertexAnimation_ApplyPositions(Positions2 *, AnimationState *);
int VertexAnimation_ApplyTexCoords(TextureCoords *, AnimationState *);
void AllocateUnusedAnimationTrack(int, String *);

#endif
