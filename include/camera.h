#ifndef CAMERA_H
#define CAMERA_H

#include "common.h"
#include "scene_node.h"

class PlayerCamera : public OrientedNode {
public:
  PlayerCamera(GameEngine *engine);
  virtual ~PlayerCamera();
  virtual int SetView(int value);

  CameraNode *GetPitch();
  void Move(Vec3 *velocity, Vec3 *rotation);
  void MoveForward(int distance);
  void ResetForward(int angle);
  void ResetUp(int angle);
  void SetVelocity(Vec3 *velocity);
  void StartShake(int kind);
  void ApplyView();
  void ApplyViewTurned();
  void ClearShake();
  void SetPose(int offset_x, int offset_y, int offset_z, int yaw, int roll, int pitch);
  void SetPosition(int x, int y, int z);
  int SetRotation(int pitch, int yaw, int roll);
  void UpdateFollow();
  void UpdateShake();
  void UpdateView();
  void UpdateViewTurned();
  int SetThreeValues(int first, int second, int third);

  Vec3 left;
  Vec3 eye_offset;
  Vec3 view_offset;
  unsigned char animation_state;
  unsigned char animation_frame;
  unsigned char animation_length;
  char reserved_11b[1];
};

class Camera : public SceneNode {
public:
  Camera(GameEngine *engine);
  virtual ~Camera();
  virtual int Yaw(CameraNode *angle);
  virtual int Pitch(CameraNode *angle);
  virtual int Roll(CameraNode *angle);
  virtual int SetView(int value);
  virtual int Method12();
  virtual void ApplyStoredView();

  void Follow(Vec3 *target_position, TurnData *turn);
  int GetAnimation();
  int GetYaw();
  int LoadAnimation(int *file_name);
  int PlayAnimation(unsigned int animation, int speed, int is_looping);
  void Reposition(int step_back);
  void Rotate(int angle, Vec3 *axis);
  void SetDirectionByAngle(int angle);
  void SetForward(int x, int y, int z);
  void SetUp(int x, int y, int z);
  void SetYaw2(int angle);
  void Turn(int angle);
  char *UpdateAxes(int changed_axis);
  char *UpdateRoll();
  int TestBox(Vec3 *corners);

  BoneAnimation *animator;
  GameEngine *engine;
};

class CameraNode : public SceneNode {
public:
  CameraNode(int engine);
  virtual ~CameraNode();
  virtual int Update();

  int FixedTan();
  void Rotate(CameraNode *angle_y, CameraNode *angle_z);

  int unknown_dc;
  int unknown_e0;
  int unknown_e4;
  int unknown_e8;
  int engine;
};

struct TurnData {
  char *angle_x;
  char *unknown_4;
  char *angle_z;
  char *duration;
};

struct FollowTarget {
  int reserved_0[18];
  int target_y;
  int target_z;
};

struct Planes2 {
  int reserved_0[8];
};

struct Block64 {
  int reserved_0[14];
  int unknown_38;
  int unknown_3c;
};

struct Point8 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int reserved_c[2];
};

struct Plane {
  int normal_x;
  int normal_y;
  int normal_z;
  int offset;
};

struct Turn {
  char *angle_x;
  char *unknown_4;
  char *angle_z;
  char *duration;
};

#ifndef PC
extern const char PlayerCamera_methods[];
extern const char Camera_methods[];
extern const char CameraNode_methods[];
extern const char table_26[];
extern const int table_27;
extern const double pi_value;
extern const double table_33;
extern const double table_34;
extern const double table_35;
extern const double table_36;
extern const char view_template_follow[];
extern const char view_template_from[];
extern const char view_template_turned[];
extern const char view_template[];
#endif

void Camera_GetViewPosition(Vec3 *, Camera *);
void CameraNode_GetOrbitOffset(Vec3 *, CameraNode *, int, int);
int Plane_ClassifyPoint(Plane *, Vec3 *);
int Plane_DistanceToPoint(Plane *, Point8 *);

#endif
