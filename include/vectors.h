#ifndef VECTORS_H
#define VECTORS_H

#include "common.h"

struct Vector {
  AnyData *x;
  AnyData *y;
  int z;
  int w;
};

struct UnusedValue {
  int reserved_0[16];
};

struct Delta {
  int unknown_0;
  char pad_4[4];
  int unknown_8;
};

struct Matrix4 {
  int x_of_x;
  int y_of_x;
  int z_of_x;
  int unknown_c;
  int x_of_y;
  int y_of_y;
  int z_of_y;
  int unknown_1c;
  int x_of_z;
  int y_of_z;
  int z_of_z;
  int unknown_2c;
  XOfW *xof_w;
  YOfW *yof_w;
  ZOfW *zof_w;
  S4956 *unknown_3c;
};

struct Point5 {
  int unknown_0;
  int unknown_4;
};

struct ResultTail {
  int unknown_0;
  int unknown_4;
};

struct XOfW {
  int reserved_0[16];
};

struct YOfW {
  int reserved_0[16];
};

struct ZOfW {
  int reserved_0[16];
};

struct Second {
  int unknown_0;
  int unknown_4;
};

extern const char table_20[];

Vec3 *Vec3_Create(Vec3 *);
void Vec3_CreateEmpty(Vec3 *);
void Vec3_Add(Vec3 *, Vec3 *, Vec3 *);
Vec3 *Vec3_Copy(Vec3 *, Vec3 *);
void Vec3_CopyConstruct(Vec3 *, Vec3 *);
void Vec3_Cross(Vec3 *, Vec3 *, Vec3 *);
Vec3 *Vec3_DivideFixed(Vec3 *, int);
char *Vec3_Dot(Vec3 *, Vec3 *);
int Vec3_Equals(Vec3 *, Vec3 *);
int Vec3_IsWithinCircles(Vec3 *, Other *, int, int);
int Vec3_Length(Vec3 *);
long long Vec3_Normalize(Vec3 *);
void Vec3_Scale(Vec3 *, Vec3 *, int);
void Vec3_Subtract(Vec3 *, Vec3 *, Vec3 *);
Vec3 *Vec3_Destroy(Vec3 *, int);
void Vector_CrossProduct(Result *, Vec3 *, Vec3 *);
int Vector_Distance(Vec3 *, Vec3 *);
int Vector_DotFlat(int, First *, Second *);
int Vector_GetLength(Vec3 *, Node **, AnyData *);
int Vector_GetLength2(Vec3 *, int, Vec3 *, UnusedValue *);
int Vector_GetLengthSquared(Vec3 *);
void Vector_GetNormalised(Vec3 *, int, Vec3 *, UnusedValue *);
void Vector_Normalise(Vec3 *, int, UnusedValue *, UnusedValue *);
void Vector_NormaliseInPlace(Vec3 *, int, UnusedValue *, UnusedValue *);
long long Vector_Normalize(Lighting *, int);
void Vector_Transform(Vector *, Matrix4 *);
CameraNode *Math_ArcCosSigned(int, Value *);
CameraNode *Math_ArcSineDegrees(int);
int Math_ArcTangentDegrees(int);
int Math_HeadingBetweenPoints(int, int, int, int);
int Math_IsInRange(int, int, Entity *, char *);
int Vec4_Dot(LeftSpanEdge *, FirstPoint *);
void Vec4_Normalize(Vector *);
void Vec4_Subtract(FirstPoint *, PlanePoint *, PlanePoint *);
int Distance3D(int, int, int, int, int, int);
int GetPitchFromVector(int, Vector *);
int GetSignedAngle(Vec3 *, Vec3 *);
int MeasureFlatDistance(Viewer *, Vec3 *, Vec3 *);
void Vec2_Create(Point5 *);

#endif
