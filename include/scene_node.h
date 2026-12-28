#ifndef SCENE_NODE_H
#define SCENE_NODE_H

#include "common.h"
#include "lists.h"
#include "matrices.h"
#include "strings.h"

class SceneNode {
public:
  SceneNode();
  SceneNode(int x, int y, int z, int yaw, int pitch, int roll);
  virtual ~SceneNode();
  virtual int Update();
  virtual int SetPerspective(int width, int height, int field_of_view, int near_z, int far_z);
  virtual int Yaw(CameraNode *angle);
  virtual int Pitch(CameraNode *angle);
  virtual int Roll(CameraNode *angle);
  virtual int SetView(int value);
  virtual void SetYaw(CameraNode *angle);
  virtual void SetPitch(int angle);
  virtual void SetRoll(int angle);
  virtual void SetAngles(SceneNode *yaw, int pitch, int roll);
  virtual void MoveAlongDirection(char *distance);

  void UpdateAxes2();
  unsigned int *FixedCos();
  char *FixedSin();

  Matrix unknown_4;
  SceneNode *yaw;
  int pitch;
  int roll;
  int yaw_cos;
  int yaw_sin;
  unsigned int *pitch_cos;
  int pitch_sin;
  int roll_cos;
  int roll_sin;
  MatrixGroup *projection;
  Matrix unknown_6c;
  Vec3 position;
  Vec3 forward;
  Vec3 up;
  Vec3 right;
};

class OrientedNode : public SceneNode {
public:
  OrientedNode();
  virtual int SetPerspective(int width, int height, int field_of_view, int near_z, int far_z);
  virtual int Yaw(CameraNode *angle);
  virtual int Pitch(CameraNode *angle);
  virtual int Roll(CameraNode *angle);
  virtual int SetView(int value);
  virtual void MoveAlongDirection(char *distance);

  void UpdateViewFrom(Vec3 *unused, Vec3 *eye, Vec3 *up);

  FollowTarget *follow_target;
  int unknown_e0;
  Quaternion rotation;
};

class BoneNode {
public:
  BoneNode();
  virtual ~BoneNode();
  virtual void AddChild(Children *child);
#ifdef PC
  virtual int Method2(int unused, Bone *bone);
#else
  virtual int Method2();
#endif
  virtual int Method3();
  virtual int GetKind();
  virtual int Update(int unused0, int copy_transform);

  BigDaddy *owner;
  BigDaddy *current_state;
  BigDaddy *previous_state;
  int states;
  int reserved_14[8];
  int world_x;
  int world_y;
  int world_z;
  int reserved_40;
  Position11 *position;
  char *position_y;
  PositionZ3 *position_z;
  Vec3 rotation;
  int scale_x;
  int scale_y;
  int scale_z;
  int bone_id;
  BoneList children;
  String name;
  int parent;
};

struct Items2 {
  Block113 *unknown_0;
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
  BoneNode *parent;
};

struct Block113 {
  int reserved_0[77];
  int unknown_134;
};

struct Block153 {
  int *unknown_0;
};

#ifndef PC
extern const char OrientedNode_methods[];
extern const char BoneNode_methods[];
extern const char SceneNode_methods[];
#endif

SceneNode *SceneNode_CreateWithAngles(SceneNode *, Vec3 *, int, int, int);
int SceneNode_PartitionByOrder(int, Items2 **, int, int);
void SceneNode_PitchByAngle(Node *, int);
void SceneNode_SetRollAngle(Node *, CameraNode *);
void SceneNode_SortByOrder(int, Items2 **, int, int);
void SceneNode_TurnRoll(Node *, int);
BoneNode *BoneNode_Create(BoneNode *, int, String *);
int BoneNode_GetParent(Node *);
OrientedNode *OrientedNode_Create(OrientedNode *, Vec3 *, Rotation2 *);
OrientedNode *OrientedNode_CreateWithAngles(OrientedNode *, Vec3 *, int, int, int);
void Node_AttachTo(Node *, int *);

#endif
