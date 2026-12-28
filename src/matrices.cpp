// Matrix and quaternion maths.

#include "bioshock.h"

Matrix *Matrix_Create(Matrix *matrix) {
  if (matrix == NULL) {
    return (Matrix *)operator new(64);
  }
  return matrix;
}

void Matrix_CreateCopy(Matrix *matrix, MatrixData *source) {
  if (matrix == NULL) {
    matrix = (Matrix *)operator new(64);
  }
  if (matrix != NULL) {
    AT(int, matrix, 0) = source->unknown_0;
    matrix->m = source->unknown_4;
    matrix->m_2 = source->unknown_8;
    matrix->w = source->unknown_c;
    matrix->m_3 = source->unknown_10;
    matrix->scale_y = source->unknown_14;
    matrix->sin_x = source->unknown_18;
    matrix->unknown_1c = source->unknown_1c;
    matrix->last_row = source->unknown_20;
    matrix->m_4 = source->unknown_24;
    matrix->depth_scale = source->unknown_28;
    matrix->camera_node = source->unknown_2c;
    matrix->x = source->unknown_30;
    matrix->m_5 = source->unknown_34;
    matrix->z = source->unknown_38;
    matrix->camera_node_2 = source->unknown_3c;
  }
}

Matrix *Matrix::Apply(int other) {
  Multiply((Matrix *)other);
  return this;
}

void Matrix::Assign(Matrix *source) {
  AT(int, this, 0) = AT(int, source, 0);
  m = source->m;
  m_2 = source->m_2;
  w = source->w;
  m_3 = source->m_3;
  scale_y = source->scale_y;
  sin_x = source->sin_x;
  unknown_1c = source->unknown_1c;
  last_row = source->last_row;
  m_4 = source->m_4;
  depth_scale = source->depth_scale;
  camera_node = source->camera_node;
  x = source->x;
  m_5 = source->m_5;
  z = source->z;
  camera_node_2 = source->camera_node_2;
}

int Matrix_Copy(int matrix, Matrix *source) {
  MEMMOVE(matrix, source, 64);
  return matrix;
}

void Matrix::GetEulerAngles(Matrix8 *matrix) {
  CameraNode *pitch;
  int clamped_cosine;
  int sine_of_yaw;
  CameraNode *yaw;
  int clamped_cosine_2;
  int sine_of_roll;
  CameraNode *roll;

  pitch = Math_ArcSineDegrees(-matrix->unknown_8);
  if (pitch->FixedCos() == NULL) {
    sine_of_yaw = 0x10000;
  } else {
    if ((int)pitch->FixedCos() < 4096) {
      clamped_cosine = 4096;
    } else {
      clamped_cosine = (int)pitch->FixedCos();
    }
    sine_of_yaw = matrix->unknown_18 * 16 / (clamped_cosine >> 12);
  }
  yaw = Math_ArcSineDegrees(sine_of_yaw);
  if (pitch->FixedCos() == NULL) {
    sine_of_roll = 0x10000;
  } else {
    if ((int)pitch->FixedCos() < 4096) {
      clamped_cosine_2 = 4096;
    } else {
      clamped_cosine_2 = (int)pitch->FixedCos();
    }
    sine_of_roll = matrix->unknown_4 * 16 / (clamped_cosine_2 >> 12);
  }
  roll = Math_ArcSineDegrees(sine_of_roll);
  if (matrix->unknown_4 <= 0) {
    roll = (CameraNode *)-((int)roll + 0xb40000);
  }
  m_2 = (int)roll;
  m = (int)pitch;
  AT(CameraNode *, this, 0) = yaw;
}

void Matrix_GetTranslation(Vec3 *position, Matrix *matrix, int unused) {
  int y;
  int z;

  y = matrix->m_5;
  z = matrix->z;
  position->x = matrix->x;
  position->y = y;
  position->z = z;
}

void Matrix::Multiply(Matrix *other) {
  Product product;

  product.unknown_0 =
      (((AT(int, this, 0) >> 6) * (AT(int, other, 0) >> 6) >> 10) + ((m_3 >> 6) * (other->m >> 6) >> 10) +
       ((last_row >> 6) * (other->m_2 >> 6) >> 10) + ((x >> 6) * (other->w >> 6) >> 10)) *
      64;
  product.unknown_4 = (((m >> 6) * (AT(int, other, 0) >> 6) >> 10) + ((scale_y >> 6) * (other->m >> 6) >> 10) +
                       ((m_4 >> 6) * (other->m_2 >> 6) >> 10) + ((m_5 >> 6) * (other->w >> 6) >> 10)) *
                      64;
  product.unknown_8 = (((m_2 >> 6) * (AT(int, other, 0) >> 6) >> 10) + ((sin_x >> 6) * (other->m >> 6) >> 10) +
                       ((depth_scale >> 6) * (other->m_2 >> 6) >> 10) + ((z >> 6) * (other->w >> 6) >> 10)) *
                      64;
  product.unknown_c =
      (((w >> 6) * (AT(int, other, 0) >> 6) >> 10) + ((unknown_1c >> 6) * (other->m >> 6) >> 10) +
       ((camera_node >> 6) * (other->m_2 >> 6) >> 10) + ((camera_node_2 >> 6) * (other->w >> 6) >> 10)) *
      64;
  product.unknown_10 =
      (((AT(int, this, 0) >> 6) * (other->m_3 >> 6) >> 10) + ((m_3 >> 6) * (other->scale_y >> 6) >> 10) +
       ((last_row >> 6) * (other->sin_x >> 6) >> 10) + ((x >> 6) * (other->unknown_1c >> 6) >> 10)) *
      64;
  product.unknown_14 = (((m >> 6) * (other->m_3 >> 6) >> 10) + ((scale_y >> 6) * (other->scale_y >> 6) >> 10) +
                        ((m_4 >> 6) * (other->sin_x >> 6) >> 10) + ((m_5 >> 6) * (other->unknown_1c >> 6) >> 10)) *
                       64;
  product.unknown_18 =
      (((m_2 >> 6) * (other->m_3 >> 6) >> 10) + ((sin_x >> 6) * (other->scale_y >> 6) >> 10) +
       ((depth_scale >> 6) * (other->sin_x >> 6) >> 10) + ((z >> 6) * (other->unknown_1c >> 6) >> 10)) *
      64;
  product.unknown_1c =
      (((w >> 6) * (other->m_3 >> 6) >> 10) + ((unknown_1c >> 6) * (other->scale_y >> 6) >> 10) +
       ((camera_node >> 6) * (other->sin_x >> 6) >> 10) + ((camera_node_2 >> 6) * (other->unknown_1c >> 6) >> 10)) *
      64;
  product.unknown_20 =
      (((AT(int, this, 0) >> 6) * (other->last_row >> 6) >> 10) + ((m_3 >> 6) * (other->m_4 >> 6) >> 10) +
       ((last_row >> 6) * (other->depth_scale >> 6) >> 10) + ((x >> 6) * (other->camera_node >> 6) >> 10)) *
      64;
  product.unknown_24 =
      (((m >> 6) * (other->last_row >> 6) >> 10) + ((scale_y >> 6) * (other->m_4 >> 6) >> 10) +
       ((m_4 >> 6) * (other->depth_scale >> 6) >> 10) + ((m_5 >> 6) * (other->camera_node >> 6) >> 10)) *
      64;
  product.unknown_28 =
      (((m_2 >> 6) * (other->last_row >> 6) >> 10) + ((sin_x >> 6) * (other->m_4 >> 6) >> 10) +
       ((depth_scale >> 6) * (other->depth_scale >> 6) >> 10) + ((z >> 6) * (other->camera_node >> 6) >> 10)) *
      64;
  product.unknown_2c = (((w >> 6) * (other->last_row >> 6) >> 10) + ((unknown_1c >> 6) * (other->m_4 >> 6) >> 10) +
                        ((camera_node >> 6) * (other->depth_scale >> 6) >> 10) +
                        ((camera_node_2 >> 6) * (other->camera_node >> 6) >> 10)) *
                       64;
  product.unknown_30 = (((AT(int, this, 0) >> 6) * (other->x >> 6) >> 10) + ((m_3 >> 6) * (other->m_5 >> 6) >> 10) +
                        ((last_row >> 6) * (other->z >> 6) >> 10) + ((x >> 6) * (other->camera_node_2 >> 6) >> 10)) *
                       64;
  product.unknown_34 = (((m >> 6) * (other->x >> 6) >> 10) + ((scale_y >> 6) * (other->m_5 >> 6) >> 10) +
                        ((m_4 >> 6) * (other->z >> 6) >> 10) + ((m_5 >> 6) * (other->camera_node_2 >> 6) >> 10)) *
                       64;
  product.unknown_38 = (((m_2 >> 6) * (other->x >> 6) >> 10) + ((sin_x >> 6) * (other->m_5 >> 6) >> 10) +
                        ((depth_scale >> 6) * (other->z >> 6) >> 10) + ((z >> 6) * (other->camera_node_2 >> 6) >> 10)) *
                       64;
  product.unknown_3c =
      (((w >> 6) * (other->x >> 6) >> 10) + ((unknown_1c >> 6) * (other->m_5 >> 6) >> 10) +
       ((camera_node >> 6) * (other->z >> 6) >> 10) + ((camera_node_2 >> 6) * (other->camera_node_2 >> 6) >> 10)) *
      64;
  MEMMOVE(this, &product, 64);
}

void Matrix::PreMultiply(Matrix *left) {
  Product product;

  product.unknown_0 =
      FIXED_MUL(x, left->w) +
      (FIXED_MUL(last_row, left->m_2) + (FIXED_MUL(m_3, left->m) + FIXED_MUL(AT(int, this, 0), AT(int, left, 0))));
  product.unknown_4 = FIXED_MUL(m_5, left->w) +
                      (FIXED_MUL(m_4, left->m_2) + (FIXED_MUL(scale_y, left->m) + FIXED_MUL(m, AT(int, left, 0))));
  product.unknown_8 = FIXED_MUL(z, left->w) + (FIXED_MUL(depth_scale, left->m_2) +
                                               (FIXED_MUL(sin_x, left->m) + FIXED_MUL(m_2, AT(int, left, 0))));
  product.unknown_c =
      FIXED_MUL(camera_node_2, left->w) +
      (FIXED_MUL(camera_node, left->m_2) + (FIXED_MUL(unknown_1c, left->m) + FIXED_MUL(w, AT(int, left, 0))));
  product.unknown_10 =
      FIXED_MUL(x, left->unknown_1c) +
      (FIXED_MUL(last_row, left->sin_x) + (FIXED_MUL(m_3, left->scale_y) + FIXED_MUL(AT(int, this, 0), left->m_3)));
  product.unknown_14 = FIXED_MUL(m_5, left->unknown_1c) +
                       (FIXED_MUL(m_4, left->sin_x) + (FIXED_MUL(scale_y, left->scale_y) + FIXED_MUL(m, left->m_3)));
  product.unknown_18 = FIXED_MUL(z, left->unknown_1c) + (FIXED_MUL(depth_scale, left->sin_x) +
                                                         (FIXED_MUL(sin_x, left->scale_y) + FIXED_MUL(m_2, left->m_3)));
  product.unknown_1c =
      FIXED_MUL(camera_node_2, left->unknown_1c) +
      (FIXED_MUL(camera_node, left->sin_x) + (FIXED_MUL(unknown_1c, left->scale_y) + FIXED_MUL(w, left->m_3)));
  product.unknown_20 =
      FIXED_MUL(x, left->camera_node) + (FIXED_MUL(last_row, left->depth_scale) +
                                         (FIXED_MUL(m_3, left->m_4) + FIXED_MUL(AT(int, this, 0), left->last_row)));
  product.unknown_24 =
      FIXED_MUL(m_5, left->camera_node) +
      (FIXED_MUL(m_4, left->depth_scale) + (FIXED_MUL(scale_y, left->m_4) + FIXED_MUL(m, left->last_row)));
  product.unknown_28 =
      FIXED_MUL(z, left->camera_node) +
      (FIXED_MUL(depth_scale, left->depth_scale) + (FIXED_MUL(sin_x, left->m_4) + FIXED_MUL(m_2, left->last_row)));
  product.unknown_2c =
      FIXED_MUL(camera_node_2, left->camera_node) +
      (FIXED_MUL(camera_node, left->depth_scale) + (FIXED_MUL(unknown_1c, left->m_4) + FIXED_MUL(w, left->last_row)));
  product.unknown_30 =
      FIXED_MUL(x, left->camera_node_2) +
      (FIXED_MUL(last_row, left->z) + (FIXED_MUL(m_3, left->m_5) + FIXED_MUL(AT(int, this, 0), left->x)));
  product.unknown_34 = FIXED_MUL(m_5, left->camera_node_2) +
                       (FIXED_MUL(m_4, left->z) + (FIXED_MUL(scale_y, left->m_5) + FIXED_MUL(m, left->x)));
  product.unknown_38 = FIXED_MUL(z, left->camera_node_2) +
                       (FIXED_MUL(depth_scale, left->z) + (FIXED_MUL(sin_x, left->m_5) + FIXED_MUL(m_2, left->x)));
  product.unknown_3c = FIXED_MUL(camera_node_2, left->camera_node_2) +
                       (FIXED_MUL(camera_node, left->z) + (FIXED_MUL(unknown_1c, left->m_5) + FIXED_MUL(w, left->x)));
  MEMMOVE(this, &product, 64);
}

void MatrixGroup::SetFrustum(int left, int right, int bottom, int top, int near_z, int far_z) {
  int twice_near;
  int width;
  int width_units;
  int scale_x;
  int height;
  int height_units;
  int scale_y;
  int depth;
  int depth_units;
  int depth_scale;
  int skew_x;
  int skew_y;
  int depth_offset;

  ((Matrix *)this)->SetIdentity();
  unknown_0.camera_node_2 = 0;
  twice_near = ((near_z >> 6) * 2048 >> 10) * 1024;
  width = right - left;
  if (width < 4096) {
    width = 4096;
  }
  width_units = width >> 12;
  if (right == left) {
    scale_x = 0x10000;
  } else {
    scale_x = twice_near / width_units;
  }
  AT(int, this, 0) = scale_x;
  height = top - bottom;
  if (height < 4096) {
    height = 4096;
  }
  height_units = height >> 12;
  if (top == bottom) {
    scale_y = 0x10000;
  } else {
    scale_y = twice_near / height_units;
  }
  depth = far_z - near_z;
  unknown_0.scale_y = scale_y;
  if (depth < 4096) {
    depth = 4096;
  }
  depth_units = depth >> 12;
  if (far_z == near_z) {
    depth_scale = 0x10000;
  } else {
    depth_scale = -(far_z + near_z) * 16 / depth_units;
  }
  unknown_0.depth_scale = depth_scale;
  if (right == left) {
    skew_x = 0x10000;
  } else {
    skew_x = (left + right) * 16 / width_units;
  }
  unknown_0.last_row = skew_x;
  if (top == bottom) {
    skew_y = 0x10000;
  } else {
    skew_y = (bottom + top) * 16 / height_units;
  }
  unknown_0.m_4 = skew_y;
  if (far_z == near_z) {
    depth_offset = 0x10000;
  } else {
    depth_offset = (((-(far_z >> 6) * 2048 >> 10) * 64 >> 6) * (near_z >> 6) >> 10) * 1024 / depth_units;
  }
  unknown_0.z = depth_offset;
  unknown_0.camera_node = -65536;
  ((Matrix *)this)->MultMatrix();
  return;
}

void Matrix::SetIdentity() {
  MEMSET(this, 0, 64);
  camera_node_2 = 0x10000;
  depth_scale = 0x10000;
  scale_y = 0x10000;
  AT(int, this, 0) = 0x10000;
}

void Matrix::SetRotation(CameraNode *angle_x, CameraNode *angle_y, CameraNode *angle_z) {
  int cos_x;
  int sin_x;
  int cos_y;
  int sin_y;
  int cos_z;
  int sin_z;
  int cos_y_small;
  int cos_z_small;
  int sin_z_small;
  int sin_x_small;
  int sin_y_small;
  int cos_x_small;
  int sin_x_sin_y;
  int cos_x_sin_y;
  LastRow *last_row;

  cos_x = (int)angle_x->FixedCos();
  sin_x = (int)angle_x->FixedSin();
  cos_y = (int)angle_y->FixedCos();
  sin_y = (int)angle_y->FixedSin();
  cos_z = (int)angle_z->FixedCos();
  sin_z = (int)angle_z->FixedSin();
  cos_y_small = cos_y >> 6;
  cos_z_small = cos_z >> 6;
  AT(int, this, 0) = (cos_y_small * cos_z_small >> 10) * 64;
  sin_z_small = sin_z >> 6;
  m = (cos_y_small * sin_z_small >> 10) * 64;
  m_2 = -sin_y;
  sin_x_small = sin_x >> 6;
  sin_y_small = sin_y >> 6;
  cos_x_small = cos_x >> 6;
  sin_x_sin_y = (sin_x_small * sin_y_small >> 10) * 64 >> 6;
  m_3 = (sin_x_sin_y * cos_z_small >> 10) * 64 - (cos_x_small * sin_z_small >> 10) * 64;
  scale_y = ((sin_x_sin_y * sin_z_small >> 10) + (cos_x_small * cos_z_small >> 10)) * 64;
  cos_x_sin_y = (cos_x_small * sin_y_small >> 10) * 64 >> 6;
  this->sin_x = (sin_x_small * cos_y_small >> 10) * 64;
  m_4 = (cos_x_sin_y * sin_z_small >> 10) * 64 - (sin_x_small * cos_z_small >> 10) * 64;
  last_row = (LastRow *)&this->last_row;
  last_row->unknown_0 = ((cos_x_sin_y * cos_z_small >> 10) + (sin_x_small * sin_z_small >> 10)) * 64;
  last_row->unknown_8 = (cos_x_small * cos_y_small >> 10) * 64;
}

void Matrix::SetRotationFromAngles(Vec3 *angles, int unused, int unused2) {
  int angle_x;
  OtherAngles *other_angles;
  CameraNode *angle_y;
  CameraNode *angle_z;
  int cos_x;
  int sin_x;
  int cos_y;
  int sin_y;
  int cos_z;
  int sin_z;
  int cos_y_small;
  int cos_z_small;
  int sin_z_small;
  int sin_x_small;
  int sin_y_small;
  int cos_x_small;
  int sin_x_sin_y;
  int cos_x_sin_y;
  LastRow *last_row;

  angle_x = angles->x;
  other_angles = (OtherAngles *)&angles->y;
  angle_y = other_angles->camera_node;
  angle_z = other_angles->camera_node_2;
  cos_x = (int)((CameraNode *)angle_x)->FixedCos();
  sin_x = (int)((CameraNode *)angle_x)->FixedSin();
  cos_y = (int)angle_y->FixedCos();
  sin_y = (int)angle_y->FixedSin();
  cos_z = (int)angle_z->FixedCos();
  sin_z = (int)angle_z->FixedSin();
  cos_y_small = cos_y >> 6;
  cos_z_small = cos_z >> 6;
  AT(int, this, 0) = (cos_y_small * cos_z_small >> 10) * 64;
  sin_z_small = sin_z >> 6;
  m = (cos_y_small * sin_z_small >> 10) * 64;
  m_2 = -sin_y;
  sin_x_small = sin_x >> 6;
  sin_y_small = sin_y >> 6;
  cos_x_small = cos_x >> 6;
  sin_x_sin_y = (sin_x_small * sin_y_small >> 10) * 64 >> 6;
  m_3 = (sin_x_sin_y * cos_z_small >> 10) * 64 - (cos_x_small * sin_z_small >> 10) * 64;
  scale_y = ((sin_x_sin_y * sin_z_small >> 10) + (cos_x_small * cos_z_small >> 10)) * 64;
  cos_x_sin_y = (cos_x_small * sin_y_small >> 10) * 64 >> 6;
  this->sin_x = (sin_x_small * cos_y_small >> 10) * 64;
  m_4 = (cos_x_sin_y * sin_z_small >> 10) * 64 - (sin_x_small * cos_z_small >> 10) * 64;
  last_row = (LastRow *)&this->last_row;
  last_row->unknown_0 = ((cos_x_sin_y * cos_z_small >> 10) + (sin_x_small * sin_z_small >> 10)) * 64;
  last_row->unknown_8 = (cos_x_small * cos_y_small >> 10) * 64;
}

void Matrix::SetRotationTranslation(Matrix *angles, Vec3 *position) {
  int cos_x;
  int sin_x;
  int cos_y;
  int sin_y;
  int cos_z;
  int sin_z;
  int small_cos_y;
  int small_cos_z;
  int small_sin_z;
  int small_sin_x;
  int small_sin_y;
  int small_cos_x;
  int sin_x_sin_y;
  int cos_x_sin_y;

  cos_x = (int)AT(CameraNode *, angles, 0)->FixedCos();
  sin_x = (int)AT(CameraNode *, angles, 0)->FixedSin();
  cos_y = (int)((SceneNode *)angles->m)->FixedCos();
  sin_y = (int)((SceneNode *)angles->m)->FixedSin();
  cos_z = (int)((SceneNode *)angles->m_2)->FixedCos();
  sin_z = (int)((SceneNode *)angles->m_2)->FixedSin();
  small_cos_y = cos_y >> 6;
  small_cos_z = cos_z >> 6;
  AT(int, this, 0) = (small_cos_y * small_cos_z >> 10) * 64;
  small_sin_z = sin_z >> 6;
  m = (small_cos_y * small_sin_z >> 10) * 64;
  m_2 = -sin_y;
  small_sin_x = sin_x >> 6;
  small_sin_y = sin_y >> 6;
  small_cos_x = cos_x >> 6;
  sin_x_sin_y = (small_sin_x * small_sin_y >> 10) * 64 >> 6;
  m_3 = (sin_x_sin_y * small_cos_z >> 10) * 64 - (small_cos_x * small_sin_z >> 10) * 64;
  scale_y = ((sin_x_sin_y * small_sin_z >> 10) + (small_cos_x * small_cos_z >> 10)) * 64;
  cos_x_sin_y = (small_cos_x * small_sin_y >> 10) * 64 >> 6;
  this->sin_x = (small_sin_x * small_cos_y >> 10) * 64;
  m_4 = (cos_x_sin_y * small_sin_z >> 10) * 64 - (small_sin_x * small_cos_z >> 10) * 64;
  depth_scale = (small_cos_x * small_cos_y >> 10) * 64;
  last_row = ((cos_x_sin_y * small_cos_z >> 10) + (small_sin_x * small_sin_z >> 10)) * 64;
  x = position->x;
  m_5 = position->y;
  z = position->z;
}

void Matrix::SetTranslation(int x, int y, int z) {
  this->x = x;
  m_5 = y;
  this->z = z;
}

void Matrix::SetTranslationFromVector(Vec3 *position) {
  x = position->x;
  m_5 = position->y;
  z = position->z;
}

void Matrix::TransformDepthPoint(Matrix *matrix, Vec3 *point) {
  int m00;
  int m11;
  int x;
  int m10;
  int y;
  int m20;
  int z;
  int m30;
  int m01;
  int m21;
  int m31;

  m00 = AT(int, matrix, 0);
  m11 = matrix->scale_y;
  x = point->x >> 6;
  m10 = matrix->m_3;
  y = point->y >> 6;
  m20 = matrix->last_row;
  z = point->z >> 6;
  m30 = matrix->x;
  m01 = matrix->m;
  m21 = matrix->m_4;
  m31 = matrix->m_5;
  m_2 = (int)(char *)(matrix->z + (((matrix->m_2 >> 6) * x >> 10) + ((matrix->sin_x >> 6) * y >> 10) +
                                   ((matrix->depth_scale >> 6) * z >> 10)) *
                                      64);
  m = (int)(char *)(m31 + (((m11 >> 6) * y >> 10) + ((m01 >> 6) * x >> 10) + ((m21 >> 6) * z >> 10)) * 64);
  AT(CameraNode *, this, 0) =
      (CameraNode *)(m30 + (((m00 >> 6) * x >> 10) + ((m10 >> 6) * y >> 10) + ((m20 >> 6) * z >> 10)) * 64);
}

void Matrix::TransformNormal(Matrix *matrix, Vec3 *point) { TransformDepthPoint(matrix, point); }

void Vec3::TransformPoint(Matrix5 *matrix) {
  int m00;
  int x;
  int m01;
  int y;
  int m02;
  int z;
  M *m03;
  int m10;
  int m11;
  int m12;
  M2 *m13;

  m00 = matrix->m;
  x = this->x >> 6;
  m01 = matrix->m_3;
  y = this->y >> 6;
  m02 = matrix->m_5;
  z = this->z >> 6;
  m03 = matrix->m_7;
  m10 = matrix->m_2;
  m11 = matrix->m_4;
  m12 = matrix->m_6;
  m13 = matrix->m_8;
  this->z = (int)matrix->unknown_38 + ((x * (matrix->unknown_8 >> 6) >> 10) + (y * (matrix->unknown_18 >> 6) >> 10) +
                                       (z * (matrix->unknown_28 >> 6) >> 10)) *
                                          64;
  this->y = (int)m13 + ((x * (m10 >> 6) >> 10) + (y * (m11 >> 6) >> 10) + (z * (m12 >> 6) >> 10)) * 64;
  this->x = (int)m03 + ((x * (m00 >> 6) >> 10) + (y * (m01 >> 6) >> 10) + (z * (m02 >> 6) >> 10)) * 64;
}

void Matrix::TransformVector(Matrix3 *matrix) {
  int xx;
  int x;
  int yx;
  int y;
  int zx;
  int z;
  int xy;
  int yy;
  int zy;

  xx = matrix->xx;
  x = (int)AT(AnyData *, this, 0) >> 6;
  yx = matrix->yx;
  y = (int)m >> 6;
  zx = matrix->zx;
  z = m_2 >> 6;
  xy = matrix->xy;
  yy = matrix->yy;
  zy = matrix->zy;
  m_2 = ((x * (matrix->unknown_8 >> 6) >> 10) + (y * (matrix->unknown_18 >> 6) >> 10) +
         (z * (matrix->unknown_28 >> 6) >> 10)) *
        64;
  w = 0x10000;
  m = (int)(AnyData *)(((x * (xy >> 6) >> 10) + (y * (yy >> 6) >> 10) + (z * (zy >> 6) >> 10)) * 64);
  AT(AnyData *, this, 0) = (AnyData *)(((x * (xx >> 6) >> 10) + (y * (yx >> 6) >> 10) + (z * (zx >> 6) >> 10)) * 64);
}

void Matrix_Destroy(Matrix *matrix, int free_memory) {
  if (free_memory == 0) {
    return;
  }
  operator delete((void *)(int)matrix);
  return;
}

Quaternion *Quaternion_Create(Quaternion *quaternion, int x, int y, int z, int degrees) {
  if (quaternion == NULL) {
    quaternion = (Quaternion *)operator new(16);
    if (quaternion == NULL) {
      quaternion = NULL;
      return quaternion;
    }
  }
  quaternion->x = x;
  quaternion->y = y;
  quaternion->z = z;
  quaternion->w = (3218 * (degrees >> 6) >> 10) * 1024 / 2880;
  return quaternion;
}

void Quaternion::Conjugate(Quaternion *source) {
  int x;
  int y;
  int z;
  int w;

  x = source->x;
  y = source->y;
  z = source->z;
  w = source->w;
  CheckDivisor(2880);
  this->x = -x;
  this->y = -y;
  this->z = -z;
  this->w = w;
}

void Quaternion::Copy(Quaternion *source) {
  x = source->x;
  y = source->y;
  z = source->z;
  w = source->w;
}

void Quaternion::FromAxisAngle(unsigned int angle, Vec3 *axis) {
  Vec3 unit_axis;
  CameraNode *half_angle;
  int sine;

  unit_axis.x = axis->x;
  unit_axis.y = axis->y;
  unit_axis.z = axis->z;
  unit_axis.Normalize();
  half_angle = (CameraNode *)((int)(angle + (angle >> 31)) >> 1);
  sine = (int)half_angle->FixedSin();
  w = (int)((CameraNode *)(0x5a0000 - (int)half_angle))->FixedSin();
  x = ((long long)unit_axis.x >> 1) * ((long long)sine >> 1) >> 14;
  y = ((long long)unit_axis.y >> 1) * ((long long)sine >> 1) >> 14;
  z = ((long long)unit_axis.z >> 1) * ((long long)sine >> 1) >> 14;
  Normalize();
}

int Quaternion::Length() { return Fixed_Sqrt(FIXED_MUL(x, x) + FIXED_MUL(y, y) + FIXED_MUL(z, z) + FIXED_MUL(w, w)); }

void Quaternion::Multiply(Quaternion *left, Quaternion *right) {
  int left_w;
  int right_x;
  int left_x;
  int right_w;
  int left_y;
  int right_z;
  int left_z;
  int right_y;
  HighPart *high_part;

  left_w = left->w;
  right_x = right->x;
  left_x = left->x;
  right_w = right->w;
  left_y = left->y;
  right_z = right->z;
  left_z = left->z;
  right_y = right->y;
  x = FIXED_MUL(left_y, right_z) + (FIXED_MUL(left_x, right_w) + FIXED_MUL(left_w, right_x)) -
      FIXED_MUL(left_z, right_y);
  y = FIXED_MUL(left_z, right_x) +
      (FIXED_MUL(left_y, right_w) + (FIXED_MUL(left_w, right_y) - FIXED_MUL(left_x, right_z)));
  high_part = (HighPart *)&z;
  high_part->unknown_0 = FIXED_MUL(left_z, right_w) +
                         (FIXED_MUL(left_x, right_y) + FIXED_MUL(left_w, right_z) - FIXED_MUL(left_y, right_x));
  high_part->unknown_4 =
      FIXED_MUL(left_w, right_w) - FIXED_MUL(left_x, right_x) - FIXED_MUL(left_y, right_y) - FIXED_MUL(left_z, right_z);
}

void Quaternion::Normalize() {
  int length;
  int x_value;
  int x_divisor;
  int new_x;
  int y_value;
  int y_divisor;
  int new_y;
  int z_value;
  int z_divisor;
  int new_z;
  int w_value;
  int new_w;

  length = Length();
  if (length == 0) {
    new_x = 0x10000;
  } else {
    x_value = x;
    if (length >= 4096) {
      x_divisor = length;
    } else {
      x_divisor = 4096;
    }
    new_x = x_value * 16 / (x_divisor >> 12);
  }
  x = new_x;
  if (length == 0) {
    new_y = 0x10000;
  } else {
    y_value = y;
    if (length >= 4096) {
      y_divisor = length;
    } else {
      y_divisor = 4096;
    }
    new_y = y_value * 16 / (y_divisor >> 12);
  }
  y = new_y;
  if (length == 0) {
    new_z = 0x10000;
  } else {
    z_value = z;
    if (length >= 4096) {
      z_divisor = length;
    } else {
      z_divisor = 4096;
    }
    new_z = z_value * 16 / (z_divisor >> 12);
  }
  z = new_z;
  if (length == 0) {
    new_w = 0x10000;
  } else {
    w_value = w;
    if (length < 4096) {
      length = 4096;
    }
    new_w = w_value * 16 / (length >> 12);
  }
  w = new_w;
}

void Quaternion::Slerp(Quaternion *unused, Quaternion *from, Quaternion *to, int fraction) {
  CameraNode *angle;
  int sine;
  int angle_part;
  int divisor;
  int from_weight;
  int to_weight;
  int from_scale;
  int to_scale;
  int from_y;
  int to_y;
  int from_z;
  int to_z;
  int from_w;
  int to_w;

  from->Normalize();
  to->Normalize();
  angle = ArcCos((((from->x >> 6) * (to->x >> 6) >> 10) + ((from->y >> 6) * (to->y >> 6) >> 10) +
                  ((from->z >> 6) * (to->z >> 6) >> 10) + ((from->w >> 6) * (to->w >> 6) >> 10)) *
                 64);
  sine = (int)angle->FixedSin();
  if (sine <= 0) {
    from_weight = 0x10000;
    to_weight = 0;
  } else {
    angle_part = (int)angle >> 6;
    if (sine < 4096) {
      divisor = 4096;
    } else {
      divisor = sine;
    }
    from_weight =
        (int)((CameraNode *)((((0x10000 - fraction) >> 6) * angle_part >> 10) * 1024 / (divisor >> 12)))->FixedSin();
    if (sine < 4096) {
      sine = 4096;
    }
    to_weight = (int)((CameraNode *)(((fraction >> 6) * angle_part >> 10) * 1024 / (sine >> 12)))->FixedSin();
  }
  from_scale = from_weight >> 6;
  to_scale = to_weight >> 6;
  from_y = from->y;
  to_y = to->y;
  from_z = from->z;
  to_z = to->z;
  from_w = from->w;
  to_w = to->w;
  x = ((from_scale * (from->x >> 6) >> 10) + (to_scale * (to->x >> 6) >> 10)) * 64;
  y = ((from_scale * (from_y >> 6) >> 10) + (to_scale * (to_y >> 6) >> 10)) * 64;
  z = ((from_scale * (from_z >> 6) >> 10) + (to_scale * (to_z >> 6) >> 10)) * 64;
  w = ((from_scale * (from_w >> 6) >> 10) + (to_scale * (to_w >> 6) >> 10)) * 64;
}

void Quaternion::ToAxisAngle(Vec3 *axis, int *angle) {
  int w;
  int sine;
  int x_value;
  int x_divisor;
  int axis_x;
  int y_value;
  int y_divisor;
  int axis_y;
  int z_value;
  int axis_z;

  Normalize();
  *angle = ((long long)(int)ArcCos(this->w) >> 1) * 65536LL >> 14;
  w = this->w >> 6;
  sine = Fixed_Sqrt(0x10000 - (w * w >> 10) * 64);
  if (sine == 0) {
    axis_x = 0x10000;
  } else {
    x_value = x;
    if (sine >= 4096) {
      x_divisor = sine;
    } else {
      x_divisor = 4096;
    }
    axis_x = x_value * 16 / (x_divisor >> 12);
  }
  axis->x = axis_x;
  if (sine == 0) {
    axis_y = 0x10000;
  } else {
    y_value = y;
    if (sine >= 4096) {
      y_divisor = sine;
    } else {
      y_divisor = 4096;
    }
    axis_y = y_value * 16 / (y_divisor >> 12);
  }
  axis->y = axis_y;
  if (sine == 0) {
    axis_z = 0x10000;
  } else {
    z_value = z;
    if (sine < 4096) {
      sine = 4096;
    }
    axis_z = z_value * 16 / (sine >> 12);
  }
  axis->z = axis_z;
}

void Quaternion::ToMatrix(Matrix6 *matrix) {
  int x;
  int y;
  int z;
  LastRow *last_row;
  long long wz;
  long long wy;
  long long wx;
  long long zz;
  long long yz;
  long long yy;
  long long xz;
  long long xy;
  long long xx;

  if (matrix != NULL) {
    x = this->x;
    xx = ((long long)x >> 1) * ((long long)x >> 1) >> 14;
    y = this->y;
    xy = ((long long)x >> 1) * ((long long)y >> 1) >> 14;
    z = this->z;
    xz = ((long long)x >> 1) * ((long long)z >> 1) >> 14;
    yy = ((long long)y >> 1) * ((long long)y >> 1) >> 14;
    yz = ((long long)y >> 1) * ((long long)z >> 1) >> 14;
    zz = ((long long)z >> 1) * ((long long)z >> 1) >> 14;
    wx = ((long long)w >> 1) * ((long long)x >> 1) >> 14;
    wy = ((long long)w >> 1) * ((long long)y >> 1) >> 14;
    wz = ((long long)w >> 1) * ((long long)z >> 1) >> 14;
    matrix->unknown_0 = 0x10000 - ((int)yy + (int)zz) * 2;
    matrix->unknown_4 = ((int)xy + (int)wz) * 2;
    matrix->unknown_8 = ((int)xz - (int)wy) * 2;
    matrix->unknown_10 = ((int)xy - (int)wz) * 2;
    matrix->unknown_14 = 0x10000 - ((int)xx + (int)zz) * 2;
    matrix->unknown_18 = ((int)yz + (int)wx) * 2;
    matrix->unknown_20 = ((int)xz + (int)wy) * 2;
    matrix->unknown_24 = ((int)yz - (int)wx) * 2;
    matrix->unknown_28 = 0x10000 - ((int)xx + (int)yy) * 2;
    matrix->unknown_38 = 0;
    matrix->unknown_34 = 0;
    matrix->unknown_30 = 0;
    matrix->unknown_2c = 0;
    matrix->unknown_1c = 0;
    last_row = (LastRow *)((int)matrix + 12);
    last_row->unknown_0 = 0;
    last_row->unknown_30 = 0x10000;
  }
}

void MatrixStack::Destroy(int free_memory) {
  TrackEntries *result;

  result = (TrackEntries *)modelview_stack;
  if (result != NULL) {
    result = (TrackEntries *)Array_Delete((int)result, 64, (int)Matrix_Destroy, 0);
  }
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

MatrixGroup::MatrixGroup() {
  Matrix_Create((Matrix *)this);
  Array_Construct((int)&(*(Vec3 *)&unknown_0.camera_node_2).y, (int)this + 256, 32, (int)SevenValues_Create);
}

MatrixStack::MatrixStack() {
  modelview_stack = (Stack *)(TrackEntries *)Array_New(16, 64, 1, (int)Matrix_Create, 0);
  stack_data = 0;
}
