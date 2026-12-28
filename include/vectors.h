#ifndef VECTORS_H
#define VECTORS_H

#include "common.h"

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

// A position handed back by a function.
struct PointValue : public Vec3 {
  PointValue(const Vec3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
  }
  PointValue(const PointValue &v) {
    x = v.x;
    y = v.y;
    z = v.z;
  }
};

class Vec2 {
public:
  int unknown_0;
  int unknown_4;
};

#ifndef PC
extern const char table_20[];
#endif

Vec3 *Vec3_Create(Vec3 *);
void Vec3_CreateEmpty(Vec3 *);
void Vec3_CopyConstruct(Vec3 *, Vec3 *);
void Vector_CrossProduct(Result *, Vec3 *, Vec3 *);
int Vector_DotFlat(int, First *, Second *);
long long Vector_Normalize(Lighting *, int);
CameraNode *Math_ArcCosSigned(int, Value *);
CameraNode *Math_ArcSineDegrees(int);
int Math_ArcTangentDegrees(int);
int Math_HeadingBetweenPoints(int, int, int, int);
int Math_IsInRange(int, int, Entity *, char *);
int Vec4_Dot(LeftSpanEdge *, FirstPoint *);
void Vec4_Subtract(FirstPoint *, PlanePoint *, PlanePoint *);
int Distance3D(int, int, int, int, int, int);
int GetPitchFromVector(int, Matrix *);
void Vec2_Create(Vec2 *);

#endif
