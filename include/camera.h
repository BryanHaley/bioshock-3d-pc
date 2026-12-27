#ifndef CAMERA_H
#define CAMERA_H

#include "common.h"
#include "matrices.h"

struct PlayerCamera {
  int methods;
  int reserved_4[16];
  int unknown_44;
  int unknown_48;
  int unknown_4c;
  int reserved_50[6];
  Matrix *projection;
  int reserved_6c[16];
  Vec3 position;
  Vec3 forward;
  Vec3 up;
  Vec3 right;
  FollowTarget *follow_target;
  int reserved_e0[5];
  Vec3 left;
  Vec3 eye_offset;
  Vec3 view_offset;
  unsigned char animation_state;
  unsigned char animation_frame;
  unsigned char animation_length;
  char reserved_11b[1];
};

struct Camera {
  MethodOffsets *methods;
  int reserved_4[2];
  unsigned char unknown_c;
  char reserved_d[3];
  Quad *quad;
  int left;
  int top;
  int right;
  int bottom;
  short unknown_24;
  short unknown_26;
  SubtitleBlock *subtitle_block;
  int reserved_2c[6];
  CameraNode *yaw;
  CameraNode *pitch;
  CameraNode *roll;
  int reserved_50[6];
  Planes *planes;
  int reserved_6c[5];
  int unknown_80;
  int reserved_84[4];
  int unknown_94;
  int reserved_98[4];
  int unknown_a8;
  Vec3 position;
  Vec3 forward;
  Vec3 up;
  Vec3 right_2;
  Animator2 *animator;
  Engine *engine;
  int reserved_e4[7];
  Vec3 eye_offset;
  Vec3 velocity;
  unsigned char shake_kind;
  unsigned char shake_step;
  unsigned char shake_strength;
  char reserved_11b[37];
  AnimatedModel *animated_model;
  int reserved_144[4];
  int unknown_154;
  int reserved_158[96];
  Target6 *target;
};

struct CameraNode {
  int *methods[1];
  int reserved_4[16];
  CameraNode *yaw;
  int pitch;
  int roll;
  int yaw_cos;
  int yaw_sin;
  unsigned int *pitch_cos;
  int pitch_sin;
  int roll_cos;
  int roll_sin;
  Matrix *projection;
  int reserved_6c[19];
  Vec3 forward;
  Vec3 up;
  Vec3 right;
  int unknown_dc;
  int unknown_e0;
  int unknown_e4;
  int unknown_e8;
  int engine;
  int reserved_f0[458692];
  char unknown_1c0000[1];
  char reserved_1c0001[3];
};

struct CameraObject {
  int reserved_0[43];
  Vec3 offset;
  int unknown_b8;
  int unknown_bc;
  int unknown_c0;
  int reserved_c4[7];
  int unknown_e0;
  Quaternion quaternion;
};

struct Turn {
  char *angle_x;
  char *unknown_4;
  char *angle_z;
  char *duration;
};

struct Camera6 {
  int reserved_0[46];
  int unknown_b8;
  int unknown_bc;
  int unknown_c0;
  int reserved_c4[8];
  Quaternion quaternion;
};

struct Camera7 {
  int reserved_0[46];
  int unknown_b8;
  int unknown_bc;
  int unknown_c0;
  Vec3 offset;
};

struct FollowTarget {
  int reserved_0[18];
  int target_y;
  int target_z;
};

struct Animator2 {
  int *unknown_0;
  int speed;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  Engine *engine;
  int reserved_24[16];
  Camera *camera;
  int unknown_68;
  Block151 *unknown_6c;
  int unknown_70;
  int unknown_74;
  int unknown_78;
};

struct Frustum {
  int reserved_0[26];
  Planes2 *planes;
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

struct Matrix7 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  char *unknown_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  char *unknown_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  CameraNode *camera_node;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  CameraNode *camera_node_2;
};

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

Camera *Camera_Create(Camera *, Engine *);
void Camera_Follow(CameraObject *, Vec3 *, Turn *);
int Camera_GetAnimation(Camera *);
void Camera_GetDirection(Vec3 *, Camera *);
void Camera_GetForwardVector(Vec3 *, CameraPath *);
CameraNode *Camera_GetPitch(Camera *);
void Camera_GetPosition(Vec3 *, PlayerCamera *);
void Camera_GetViewPosition(Vec3 *, Camera *);
int Camera_GetYaw(Camera *);
int Camera_LoadAnimation(Camera *, int *);
void Camera_Move(Camera *, Vec3 *, Vec3 *);
void Camera_MoveForward(Camera *, int);
void Camera_Pitch(Camera *, int);
int Camera_PlayAnimation(Camera *, unsigned int, int, int);
void Camera_Reposition(Entity *, int);
void Camera_ResetForward(Camera *, int);
void Camera_ResetUp(Camera *, int);
void Camera_Roll(Camera *, int);
void Camera_Rotate(Camera6 *, int, Vec3 *);
void Camera_SetDirectionByAngle(Camera7 *, int);
void Camera_SetForward(Camera *, int, int, int);
void Camera_SetUp(Camera *, int, int, int);
void Camera_SetVelocity(Camera *, Vec3 *);
void Camera_SetYaw(Camera *, int);
void Camera_StartShake(Camera *, int);
void Camera_Turn(Camera *, int);
char *Camera_UpdateAxes(Camera *, int);
void Camera_UpdateAxes2(Camera *);
char *Camera_UpdateRoll(Camera *);
void Camera_Yaw(Camera *, int);
Matrix *Camera_Destroy(Camera *, int);
PlayerCamera *PlayerCamera_Create(PlayerCamera *, Engine *);
void PlayerCamera_ApplyStoredView(PlayerCamera *);
void PlayerCamera_ApplyView(PlayerCamera *);
void PlayerCamera_ApplyViewTurned(PlayerCamera *);
void PlayerCamera_ClearShake(PlayerCamera *);
void PlayerCamera_SetPose(PlayerCamera *, int, int, int, int, int, int);
void PlayerCamera_SetPosition(PlayerCamera *, int, int, int);
int PlayerCamera_SetRotation(PlayerCamera *, int, int, int);
void PlayerCamera_Update(PlayerCamera *);
void PlayerCamera_UpdateFollow(PlayerCamera *);
void PlayerCamera_UpdateShake(PlayerCamera *);
void PlayerCamera_UpdateView(PlayerCamera *);
void PlayerCamera_UpdateViewFrom(PlayerCamera *, Vec3 *, Vec3 *, Vec3 *);
void PlayerCamera_UpdateViewLevel(PlayerCamera *, int);
void PlayerCamera_UpdateViewTurned(PlayerCamera *);
Matrix *PlayerCamera_Destroy(PlayerCamera *, int);
CameraNode *CameraNode_Create(CameraNode *, int);
void CameraNode_GetOrbitOffset(Vec3 *, CameraNode *, int, int);
int CameraNode_SetPerspective(CameraNode *, int, int, int, int, int);
void CameraNode_SetPerspectiveAndRefresh(CameraNode *, int, int, int, int, int);
Matrix *CameraNode_Destroy(CameraNode *, int);
void Frustum_ExtractPlanes(Matrix *, Matrix7 *, int);
int Frustum_TestBox(Frustum *, Vec3 *);
int Plane_ClassifyPoint(Plane *, Vec3 *);
int Plane_DistanceToPoint(Plane *, Point8 *);
int SetThreeValues(int *, int, int, int);

#endif
