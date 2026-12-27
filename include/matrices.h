#ifndef MATRICES_H
#define MATRICES_H

#include "common.h"
#include "collision.h"
#include "vectors.h"

struct Quaternion {
  int x;
  int y;
  int z;
  int w;
};

struct Matrix {
  int scale_x;
  int m;
  int m_2;
  int unknown_c;
  int m_3;
  int scale_y;
  int sin_x;
  int unknown_1c;
  int last_row;
  int m_4;
  int depth_scale;
  int unknown_2c;
  int x;
  int m_5;
  int z;
  int unknown_3c;
  Vector vector;
  unsigned int *new_clip_capacity;
  int unknown_54;
  int reserved_58;
  int unknown_5c;
  Vector vector_2;
  int reserved_70[4];
  Vector vector_3;
  int reserved_90[4];
  Vector vector_4;
  int reserved_b0[4];
  Vector vector_5;
  int reserved_d0[2];
  BoundingBox coder;
};

struct Matrix9 {
  int reserved_0[12];
  int unknown_30;
  int y;
  int z;
};

struct MatrixStack {
  TrackEntries *matrices;
  int depth;
  int row_z_of_x;
  int reserved_c;
  int unknown_10;
  int row_y_of_y;
  int row_z_of_y;
  int reserved_1c;
  int unknown_20;
  int row_y_of_z;
  int row_z_of_z;
  int reserved_2c;
  S5363 *unknown_30;
  RowW *row_w;
  RowLast *row_last;
  int reserved_3c;
};

struct Matrix4x4 {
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

struct Matrix2 {
  int unknown_0;
  int unknown_4;
  int unknown_8;
  int reserved_c;
  int unknown_10;
  int unknown_14;
  int unknown_18;
  int reserved_1c;
  int unknown_20;
  int unknown_24;
  int unknown_28;
  int reserved_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
};

struct Angles {
  CameraNode *camera_node;
  CameraNode *camera_node_2;
  CameraNode *camera_node_3;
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

Matrix *Matrix_Create(Matrix *);
void Matrix_CreateCopy(Matrix *, MatrixData *);
Matrix *Matrix_Apply(Matrix *, int);
void Matrix_Assign(Matrix *, Matrix *);
int Matrix_Copy(int, Matrix *);
void Matrix_GetEulerAngles(Angles *, Matrix8 *);
void Matrix_GetTranslation(Vec3 *, Matrix9 *, int);
void Matrix_Multiply(Matrix *, Matrix *);
void Matrix_PreMultiply(Matrix4x4 *, Matrix *);
Matrix *Matrix_SetFrustum(Matrix *, int, int, int, int, int, int);
void Matrix_SetIdentity(Matrix *);
void Matrix_SetRotation(Matrix *, CameraNode *, CameraNode *, CameraNode *);
void Matrix_SetRotationFromAngles(Matrix *, Vec3 *, int, int);
void Matrix_SetRotationTranslation(Matrix2 *, Angles *, Vec3 *);
void Matrix_SetTranslation(Matrix *, int, int, int);
void Matrix_SetTranslationFromVector(Matrix *, Vec3 *);
void Matrix_TransformDepthPoint(TransformedPoint *, Matrix *, Vec3 *);
void Matrix_TransformNormal(TransformedPoint *, Matrix *, Vec3 *);
void Matrix_TransformPoint(Vec3 *, Matrix5 *);
void Matrix_TransformVector(Vector *, Matrix3 *);
Matrix *Matrix_Destroy(Matrix *, int);
Quaternion *Quaternion_Create(Quaternion *, int, int, int, int);
void Quaternion_Conjugate(Quaternion *, Quaternion *);
void Quaternion_Copy(Quaternion *, Quaternion *);
void Quaternion_FromAxisAngle(Quaternion *, unsigned int, Vec3 *);
int Quaternion_Length(Quaternion *);
void Quaternion_Multiply(Quaternion *, Quaternion *, Quaternion *);
void Quaternion_Normalize(Quaternion *);
void Quaternion_Slerp(Quaternion *, Quaternion *, Quaternion *, Quaternion *, int);
void Quaternion_ToAxisAngle(Quaternion *, Vec3 *, int *);
void Quaternion_ToMatrix(Quaternion *, Matrix6 *);
TrackEntries *MatrixArray_Destroy(Array7 *, int);
BoundingBox *MatrixGroup_Create(BoundingBox *);
MatrixStack *MatrixStack_Create(MatrixStack *);

#endif
