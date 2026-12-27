#ifndef SCENE_NODE_H
#define SCENE_NODE_H

#include "common.h"
#include "lists.h"
#include "matrices.h"

struct OrientedNode {
  int methods;
  int reserved_4[42];
  Vec3 position;
  Vec3 forward;
  Vec3 up;
  Vec3 right;
  int reserved_dc;
  int unknown_e0;
  Quaternion rotation;
};

struct Parent {
  int reserved_0[28];
  Children **children;
  int child_count;
  int child_capacity;
  int child_growth;
};

struct BoneNode {
  int methods;
  int reserved_4[16];
  Vec3 position;
  Vec3 rotation;
  Vec3 scale;
  short bone_id;
  char reserved_6a[2];
  PointerArray children;
  String name;
  int parent;
};

struct SceneNode {
  int methods;
  int reserved_4[16];
  int yaw;
  int pitch;
  int roll;
  int yaw_cos;
  int reserved_54;
  int pitch_cos;
  int pitch_sin;
  int roll_cos;
  int roll_sin;
  Matrix *projection;
  int reserved_6c[16];
  Vec3 position;
  Vec3 forward;
  Vec3 up;
  Vec3 right;
};

struct Items2 {
  Block113 *unknown_0;
};

struct SceneNode2 {
  int reserved_0[6];
  Block114 *unknown_18;
  int reserved_1c[8];
  SortedChild **sorted_child;
  SortedChild **sorted_child_2;
  unsigned short unknown_44;
  char reserved_46[30];
  unsigned int unknown_64;
  int reserved_68[4];
  unsigned int unknown_78;
};

struct SortedChild {
  int unknown_0;
  Vec3 offset;
};

struct Node {
  int zero_child;
  Node *one_child;
  int symbol;
  int z;
  int unknown_10;
  int result;
  int unknown_18;
  int reserved_1c[3];
  Vec3 offset;
  int reserved_34[5];
  int total_angle;
  int angle;
  int reserved_50[13];
  int unknown_84;
  unsigned int unknown_88;
  int reserved_8c;
  Block29 *unknown_90;
  int reserved_94;
  int *parent;
  int reserved_9c[4];
  CameraNode *camera_node;
  CameraNode *camera_node_2;
  CameraNode *camera_node_3;
  Vec3 offset_2;
  Vec3 offset_3;
  Vec3 offset_4;
  int unknown_dc;
  int unknown_e0;
  int unknown_e4;
  int unknown_e8;
};

struct UpVector {
  int unknown_0;
  int reserved_4;
  int unknown_8;
};

struct Rotation2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
};

struct Slot9 {
  Block153 *unknown_0;
};

struct Children {
  int reserved_0[33];
  Parent *parent;
};

struct Block113 {
  int reserved_0[77];
  int unknown_134;
};

struct Block114 {
  int reserved_0[8];
  int unknown_20;
};

struct Block153 {
  int *unknown_0;
};

extern const char OrientedNode_methods[];
extern const char BoneNode_methods[];
extern const char SceneNode_methods[];

SceneNode *SceneNode_Create(SceneNode *);
SceneNode *SceneNode_CreateAtPoint(SceneNode *, int, int, int, int, int, int);
SceneNode *SceneNode_CreateWithAngles(SceneNode *, Vec3 *, int, int, int);
void SceneNode_AddChild(Parent *, Children *);
void SceneNode_GetFacing(Vec3 *, Node3 *);
void SceneNode_GetPosition(Vec3 *, CameraPath *);
int SceneNode_PartitionByDepth(SceneNode2 *, SortedChild **, int, int);
int SceneNode_PartitionByOrder(int, Items2 **, int, int);
void SceneNode_Pitch(CameraNode *, CameraNode *);
void SceneNode_PitchByAngle(Node *, int);
void SceneNode_Render(SceneNode2 *);
void SceneNode_ResetState(Node *);
void SceneNode_Roll(CameraNode *, CameraNode *);
void SceneNode_SetAngles(CameraNode *, CameraNode *, int, int);
void SceneNode_SetPitch(CameraNode *, int);
void SceneNode_SetRoll(CameraNode *, int);
void SceneNode_SetRollAngle(Node *, CameraNode *);
void SceneNode_SetTranslation(int, Vec3 *);
void SceneNode_SetYaw(CameraNode *, CameraNode *);
void SceneNode_SortByDepth(SceneNode2 *, SortedChild **, int, int);
void SceneNode_SortByOrder(int, Items2 **, int, int);
void SceneNode_SortChildren(SceneNode2 *, int);
void SceneNode_TurnRoll(Node *, int);
void SceneNode_Yaw(CameraNode *, CameraNode *);
Matrix *SceneNode_Destroy(SceneNode *, int);
BoneNode *BoneNode_Create(BoneNode *, int, String *);
BoneNode *BoneNode_CreateDefault(BoneNode *);
int BoneNode_GetParent(Node *);
Matrix *BoneNode_Destroy(BoneNode *, int);
OrientedNode *OrientedNode_Create(OrientedNode *, Vec3 *, Rotation2 *);
OrientedNode *OrientedNode_CreateDefault(OrientedNode *);
OrientedNode *OrientedNode_CreateWithAngles(OrientedNode *, Vec3 *, int, int, int);
Matrix *OrientedNode_Destroy(OrientedNode *, int);
void Node_AttachTo(Node *, int *);

#endif
