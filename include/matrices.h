#ifndef MATRICES_H
#define MATRICES_H

#include "common.h"

class Quaternion {
public:
  void Conjugate(Quaternion *source);
  void Copy(Quaternion *source);
  void FromAxisAngle(unsigned int angle, Vec3 *axis);
  int Length();
  void Multiply(Quaternion *left, Quaternion *right);
  void Normalize();
  void Slerp(Quaternion *unused, Quaternion *from, Quaternion *to, int fraction);
  void ToAxisAngle(Vec3 *axis, int *angle);
  void ToMatrix(Matrix6 *matrix);

  int x;
  int y;
  int z;
  int w;
};

class Matrix {
public:
  Matrix *Apply(int other);
  void Assign(Matrix *source);
  void GetEulerAngles(Matrix8 *matrix);
  void Multiply(Matrix *other);
  void PreMultiply(Matrix *left);
  void SetIdentity();
  void SetRotation(CameraNode *angle_x, CameraNode *angle_y, CameraNode *angle_z);
  void SetRotationFromAngles(Vec3 *angles, int unused, int unused2);
  void SetRotationTranslation(Matrix *angles, Vec3 *position);
  void SetTranslation(int x, int y, int z);
  void SetTranslationFromVector(Vec3 *position);
  void TransformDepthPoint(Matrix *matrix, Vec3 *point);
  void TransformNormal(Matrix *matrix, Vec3 *point);
  void TransformVector(Matrix3 *matrix);
  void MultMatrix();
  void Transform(Matrix4 *matrix);
  void Normalize();

  int reserved_0;
  int m;
  int m_2;
  int w;
  int m_3;
  int scale_y;
  int sin_x;
  int unknown_1c;
  int last_row;
  int m_4;
  int depth_scale;
  int camera_node;
  int x;
  int m_5;
  int z;
  int camera_node_2;
};

class MatrixStack {
public:
  MatrixStack();

  void Destroy(int free_memory);

  Stack *modelview_stack;
  int stack_data;
};

struct Product {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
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
};

struct OtherAngles {
  CameraNode *camera_node;
  CameraNode *camera_node_2;
};

struct LastRow {
  int unknown_0;
  int reserved_4;
  int unknown_8;
  int reserved_c[9];
  int unknown_30;
};

struct Matrix3 {
  int xx;
  int xy;
  int unknown_8;
  int reserved_c;
  int yx;
  int yy;
  int unknown_18;
  int reserved_1c;
  int zx;
  int zy;
  int unknown_28;
};

struct Matrix5 {
  int m;
  int m_2;
  int unknown_8;
  int reserved_c;
  int m_3;
  int m_4;
  int unknown_18;
  int reserved_1c;
  int m_5;
  int m_6;
  int unknown_28;
  int reserved_2c;
  M *m_7;
  M2 *m_8;
  S4961 *unknown_38;
};

struct M {
  int reserved_0;
};

struct M2 {
  int reserved_0;
};

struct MatrixData {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int unknown_c;
  int unknown_10;
  int unknown_14;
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
};

struct HighPart {
  int unknown_0;
  int unknown_4;
};

struct Matrix6 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int reserved_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int unknown_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
};

struct Matrix8 {
  int reserved_0;
  int unknown_4;
  int unknown_8;
  int reserved_c[3];
  int unknown_18;
};

struct TransformedPoint {
  CameraNode *camera_node;
  char *unknown_4;
  char *unknown_8;
};

class MatrixGroup {
public:
  MatrixGroup();

  void ExtractPlanes(Matrix *matrix, int normalize);
  void SetFrustum(int left, int right, int bottom, int top, int near_z, int far_z);

  Matrix unknown_0;
  Matrix vector;
  Matrix vector_3;
  Matrix vector_5;
  int unknown_100;
  int reserved_104[4];
};

Matrix *Matrix_Create(Matrix *);
void Matrix_CreateCopy(Matrix *, MatrixData *);
int Matrix_Copy(int, Matrix *);
void Matrix_GetTranslation(Vec3 *, Matrix *, int);
void Matrix_Destroy(Matrix *, int);
Quaternion *Quaternion_Create(Quaternion *, int, int, int, int);

#endif
