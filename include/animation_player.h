#ifndef ANIMATION_PLAYER_H
#define ANIMATION_PLAYER_H

#include "common.h"
#include "collision.h"
#include "lists.h"
#include "matrices.h"

struct Animator {
  int methods;
  int reserved_4;
  String name;
  int unknown_c;
  int reserved_10;
  unsigned short unknown_14;
  char reserved_16[2];
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  int unknown_3c;
  int unknown_40;
  String **items;
  int item_count;
  int unknown_4c;
  int unknown_50;
};

struct AnimationManager {
  int engine;
  PointerList animations;
};

struct AnimatedModel {
  Block31 *methods;
  BigDaddy *owner;
  BigDaddy *current_state;
  BigDaddy *previous_state;
  int states;
  int reserved_14[12];
  Position11 *position;
  char *position_y;
  PositionZ3 *position_z;
  Vec3 offset;
  char *scale_x;
  char *scale_y;
  char *scale_z;
  int reserved_68[8];
  unsigned int part_count;
  Mesh *mesh;
  SkeletalModel *parts;
  Engine *engine;
  int reserved_98;
  Log *log;
  int unknown_a0;
  int reserved_a4;
  AnyData *file_name;
  CameraNode *yaw;
  CameraNode *pitch;
  CameraNode *roll;
  int reserved_b8;
  unsigned char unknown_bc;
  char reserved_bd[7];
  int animation_speed;
  Vec3 forward;
  Vec3 right;
  Vec3 up;
  BoundingBox coder;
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

struct AnimationTrack {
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

struct Forward {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct AnimationSlot {
  Animation *animation;
};

struct FrameEntry {
  FrameData *frame_data;
};

struct Data {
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
  Matrix matrix;
};

struct Entry {
  Message *message;
  int unknown_4;
  unsigned char unknown_8;
  char reserved_9[3];
  Media *media;
  int reserved_10;
  Fallback *fallback;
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

struct VertexAnimator {
  int reserved_0[4];
  unsigned char unknown_10;
  char reserved_11[3];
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
  Animation *animation;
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

AnimatedModel *AnimatedModel_Create(AnimatedModel *, Engine *);
int AnimatedModel_AddAnimationName(AnimatedModel *, String *);
int AnimatedModel_AttachToBone(AnimatedModel *, Bone *, Attachment *, int);
void AnimatedModel_CopyForward(Vec3 *, AnimatedModel *);
void AnimatedModel_FaceDirection(AnimatedModel *, Vec3 *);
int AnimatedModel_GetAnimationSlot(AnimatedModel *);
Bone *AnimatedModel_GetBone(AnimatedModel *, int);
int AnimatedModel_GetCurrentFrame(AnimatedModel *, int, int);
void AnimatedModel_GetForward(Vec3 *, AnimatedModel *);
int AnimatedModel_GetFrameCount(AnimatedModel *, int, int);
int AnimatedModel_IsAnimationFinished(AnimatedModel *, int, int);
int AnimatedModel_Load(AnimatedModel *, char *);
int AnimatedModel_LoadAnimationByName(AnimatedModel *, String *);
int AnimatedModel_LoadFromResources(AnimatedModel *, AnyData *);
int AnimatedModel_LoadResource(AnimatedModel *, AnyData *);
void AnimatedModel_MoveBackward(AnimatedModel *, int);
void AnimatedModel_MoveForward(AnimatedModel *, int);
void AnimatedModel_MoveLeft(AnimatedModel *, int);
void AnimatedModel_MoveRight(AnimatedModel *, int);
int AnimatedModel_PauseAnimation(AnimatedModel *, int, int);
Enemy *AnimatedModel_PlayAnimationSlot(AnimatedModel *, int, int);
int AnimatedModel_ResumeAnimation(AnimatedModel *, int, int);
void AnimatedModel_Roll(AnimatedModel *, int);
int AnimatedModel_SetAnimation(AnimatedModel *, AnyData *);
int AnimatedModel_SetAnimationName(AnimatedModel *, char *, int);
int AnimatedModel_SetAnimationSpeed(AnimatedModel *, int);
void AnimatedModel_SetCurrentFrame(AnimatedModel *, int);
void AnimatedModel_SetForward(AnimatedModel *, Vec3 *);
int AnimatedModel_SetKeyEventValue(AnimatedModel *, int, int, int);
void AnimatedModel_SetRight(AnimatedModel *, Vec3 *);
void AnimatedModel_SetTexture(AnimatedModel *, char *);
void AnimatedModel_SetUp(AnimatedModel *, Vec3 *);
void AnimatedModel_SetYaw(AnimatedModel *, CameraNode *);
void AnimatedModel_SetYaw2(AnimatedModel *, CameraNode *);
int AnimatedModel_WrapFrameToRange(AnimatedModel *, int, int);
Matrix *AnimatedModel_Destroy(AnimatedModel *, int);
Manager *AnimationManager_Create(Manager *);
char *AnimationManager_CreateFromData(AnimationManager *, String *, Header2 *);
Animation **AnimationManager_Delete(AnimationManager *, int);
void AnimationManager_DeleteAll(AnimationManager *);
Animation *AnimationManager_FindById(AnimationManager *, AnyData *, int);
Animation *AnimationManager_FindByName(AnimationManager *, String *);
Animation *AnimationManager_FindByName2(AnimationManager *, String *, int);
int AnimationManager_FindKindById(AnimationManager *, AnyData *, int);
int AnimationManager_FindKindByName(AnimationManager *, String *, int);
int AnimationManager_Load(AnimationManager *, String *);
int AnimationManager_Destroy(AnimationManager *, int);
int VertexAnimation_ApplyColours(Colours *, AnimationState *);
int VertexAnimation_ApplyPositions(Positions2 *, AnimationState *);
int VertexAnimation_ApplyTexCoords(TextureCoords *, AnimationState *);
int VertexAnimation_Update(Animation *, Mesh *, AnimationState *);
Animator *Animator_Create(Animator *);
int Animator_Destroy(Animator *, int);
int AnimatorList_CreateFromData(List *, AnyData *, Data *);
int AnimatorList_Load(List *, AnyData *);
void AllocateUnusedAnimationTrack(int, String *);
void Animation_AddEvent(Animation *, int, int, String *);
AnimationTrack *AnimationTrack_Create(AnimationTrack *);

#endif
