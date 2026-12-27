// 3D vectors and angles.

#include "bioshock.h"

Vec3 *Vec3_Create(Vec3 *vector) {
  if (vector == NULL) {
    return (Vec3 *)operator_new(12);
  }
  return vector;
}

void Vec3_CreateEmpty(Vec3 *vector) {
  if (vector == NULL) {
    vector = (Vec3 *)operator_new(12);
  }
  if (vector != NULL) {
    vector->x = 0;
    vector->y = 0;
    vector->z = 0;
  }
}

void Vec3_Add(Vec3 *out, Vec3 *left, Vec3 *right) {
  int right_y;
  int left_y;
  int left_z;
  int right_z;

  right_y = right->y;
  left_y = left->y;
  left_z = left->z;
  right_z = right->z;
  out->x = left->x + right->x;
  out->y = left_y + right_y;
  out->z = left_z + right_z;
}

Vec3 *Vec3_Copy(Vec3 *out, Vec3 *source) {
  out->x = source->x;
  out->y = source->y;
  out->z = source->z;
  return out;
}

void Vec3_CopyConstruct(Vec3 *destination, Vec3 *source) {
  if (destination == NULL) {
    destination = (Vec3 *)operator_new(12);
  }
  if (destination != NULL) {
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
  }
}

void Vec3_Cross(Vec3 *result, Vec3 *left, Vec3 *right) {
  int left_y;
  int right_z;
  int left_z;
  int left_x;
  int right_y;
  int right_x;

  left_y = left->y >> 6;
  right_z = right->z >> 6;
  left_z = left->z >> 6;
  left_x = left->x >> 6;
  right_y = right->y >> 6;
  right_x = right->x >> 6;
  result->x = (left_y * right_z >> 10) * 64 - (left_z * right_y >> 10) * 64;
  result->y = (left_z * right_x >> 10) * 64 - (left_x * right_z >> 10) * 64;
  result->z = (left_x * right_y >> 10) * 64 - (left_y * right_x >> 10) * 64;
}

Vec3 *Vec3_DivideFixed(Vec3 *vector, int divisor) {
  int clamped;
  int scaled;
  int x;
  int y;
  int z;

  if (divisor < 4096) {
    clamped = 4096;
  } else {
    clamped = divisor;
  }
  scaled = clamped >> 12;
  if (divisor == 0) {
    x = 0x10000;
  } else {
    x = vector->x * 16 / scaled;
  }
  vector->x = x;
  if (divisor == 0) {
    y = 0x10000;
  } else {
    y = vector->y * 16 / scaled;
  }
  vector->y = y;
  if (divisor == 0) {
    z = 0x10000;
  } else {
    z = vector->z * 16 / scaled;
  }
  vector->z = z;
  return vector;
}

char *Vec3_Dot(Vec3 *first, Vec3 *second) {
  return (char *)((((first->x >> 6) * (second->x >> 6) >> 10) + ((first->y >> 6) * (second->y >> 6) >> 10) +
                   ((first->z >> 6) * (second->z >> 6) >> 10)) *
                  64);
}

int Vec3_Equals(Vec3 *left, Vec3 *right) {
  int left_y;
  int right_y;
  int left_z;
  int right_z;

  if (left->x == right->x) {
    left_y = left->y;
    right_y = right->y;
    if (left_y == right_y) {
      left_z = left->z;
      right_z = right->z;
      if (left_z == right_z) {
        return 1;
      }
    }
  }
  return 0;
}

int Vec3_IsWithinCircles(Vec3 *point, Other *other, int radius, int other_radius) {
  int dx;
  int dz;
  int reach;

  dx = (point->x >> 16) - (other->unknown_0 >> 16);
  dz = (point->z >> 16) - (other->unknown_8 >> 16);
  reach = (radius >> 16) + (other_radius >> 16);
  if (reach * reach >= dz * dz + dx * dx) {
    return 1;
  }
  return 0;
}

int Vec3_Length(Vec3 *vector) {
  int x;
  int y;
  int z;

  x = vector->x >> 6;
  y = vector->y >> 6;
  z = vector->z >> 6;
  return Fixed_Sqrt(((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64);
}

long long Vec3_Normalize(Vec3 *vector) {
  int length;
  long long z;
  long long unset_result;

  length =
      Fixed_Sqrt(FIXED_MUL(vector->z, vector->z) + (FIXED_MUL(vector->y, vector->y) + FIXED_MUL(vector->x, vector->x)));
  if (length != 0) {
    vector->x = (long long)vector->x * 65536LL / (long long)length;
    vector->y = (long long)vector->y * 65536LL / (long long)length;
    z = (long long)vector->z * 65536LL / (long long)length;
    vector->z = z;
    return z;
  }
  return unset_result;
}

void Vec3_Scale(Vec3 *out, Vec3 *vector, int scale) {
  int scale_small;
  int y;
  int z;

  scale_small = scale >> 6;
  y = vector->y;
  z = vector->z;
  out->x = ((vector->x >> 6) * scale_small >> 10) * 64;
  out->y = ((y >> 6) * scale_small >> 10) * 64;
  out->z = ((z >> 6) * scale_small >> 10) * 64;
}

void Vec3_Subtract(Vec3 *out, Vec3 *left, Vec3 *right) {
  int right_y;
  int left_y;
  int left_z;
  int right_z;

  right_y = right->y;
  left_y = left->y;
  left_z = left->z;
  right_z = right->z;
  out->x = left->x - right->x;
  out->y = left_y - right_y;
  out->z = left_z - right_z;
}

Vec3 *Vec3_Destroy(Vec3 *vector, int free_memory) {
  if (free_memory == 0) {
    return vector;
  }
  return (Vec3 *)operator_delete((int)vector);
}

void Vector_CrossProduct(Result *result, Vec3 *first, Vec3 *second) {
  int first_y;
  int second_z;
  int first_z;
  int second_y;
  int second_x;
  int first_x;
  ResultTail *result_tail;

  first_y = first->y;
  second_z = second->z;
  first_z = first->z;
  second_y = second->y;
  second_x = second->x;
  first_x = first->x;
  result->index = FIXED_MUL(first_y, second_z) - FIXED_MUL(first_z, second_y);
  result->position = FIXED_MUL(first_z, second_x) - FIXED_MUL(first_x, second_z);
  result_tail = (ResultTail *)&result->result_tail;
  result_tail->unknown_0 = FIXED_MUL(first_x, second_y) - FIXED_MUL(first_y, second_x);
  result_tail->unknown_4 = 0x10000;
}

int Vector_Distance(Vec3 *point, Vec3 *other) {
  int y;
  int z;
  int other_y;
  int other_z;
  int x_squared;
  int y_squared;

  y = point->y;
  z = point->z;
  other_y = other->y;
  other_z = other->z;
  x_squared = Fixed_Square(point->x - other->x);
  y_squared = Fixed_Square(y - other_y);
  return Fixed_Sqrt(x_squared + y_squared + Fixed_Square(z - other_z));
}

int Vector_DotFlat(int unused, First *first, Second *second) {
  return FIXED_MUL(first->unknown_4, second->unknown_4) +
         (FIXED_MUL(first->unknown_4, second->unknown_4) + FIXED_MUL(first->unknown_0, second->unknown_0));
}

int Vector_GetLength(Vec3 *vector, Node **unused_point, AnyData *unused) {
  int x;
  int y;
  int z;
  int length_squared;
  int shift_high;
  int shift_middle;
  unsigned int shift_low;
  int root;
  int step;

  x = vector->x >> 6;
  y = vector->y >> 6;
  z = vector->z >> 6;
  length_squared = ((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64;
  if (length_squared >> 16 != 0) {
    shift_high = 24;
  } else {
    shift_high = 8;
  }
  if (length_squared >> shift_high != 0) {
    shift_middle = shift_high + 4;
  } else {
    shift_middle = shift_high - 4;
  }
  if (length_squared >> shift_middle != 0) {
    shift_low = shift_middle + 2;
  } else {
    shift_low = shift_middle - 2;
  }
  if (length_squared >> shift_low != 0) {
    shift_low += 2;
  }
  root = 1 << ((int)(shift_low + (shift_low >> 31)) >> 1);
  for (;;) {
    step = (length_squared - root * root) / (root * 2);
    if (step == 0) {
      break;
    }
    root += step;
  }
  return (root - 1) << 8;
}

int Vector_GetLength2(Vec3 *vector, int unused_value, Vec3 *unused_vector, UnusedValue *unused_extra) {
  UnusedValue *partial_square;
  UnusedValue *length_squared;

  partial_square = (UnusedValue *)(vector->y * vector->y + vector->x * vector->x);
  length_squared = (UnusedValue *)(vector->z * vector->z + (int)partial_square);
  return SquareRoot((int)length_squared, length_squared, partial_square, unused_extra);
}

int Vector_GetLengthSquared(Vec3 *vector) {
  int x;
  int y;
  int z;

  x = vector->x >> 6;
  y = vector->y >> 6;
  z = vector->z >> 6;
  return ((x * x >> 10) + (y * y >> 10) + (z * z >> 10)) * 64;
}

void Vector_GetNormalised(Vec3 *result, int unused_value, Vec3 *vector, UnusedValue *unused_extra) {
  int length;
  int x;
  int z;
  int divisor;
  int y;

  length = Vector_GetLength2(vector, unused_value, vector, unused_extra);
  x = vector->x;
  if (length == 0) {
    result->x = x;
    result->y = vector->y;
    z = vector->z;
  } else {
    if (length < 4096) {
      length = 4096;
    }
    divisor = length >> 12;
    y = vector->y;
    z = vector->z * 16 / divisor;
    result->x = x * 16 / divisor;
    result->y = y * 16 / divisor;
  }
  result->z = z;
}

void Vector_Normalise(Vec3 *vector, int unused_value, UnusedValue *unused_first, UnusedValue *unused_second) {
  UnusedValue *length_squared;
  int length;

  length_squared = (UnusedValue *)(vector->z * vector->z + (vector->y * vector->y + vector->x * vector->x));
  length = SquareRoot((int)length_squared, length_squared, unused_first, unused_second);
  vector->x /= length;
  vector->y /= length;
  vector->z /= length;
}

void Vector_NormaliseInPlace(Vec3 *vector, int unused_value, UnusedValue *unused_first, UnusedValue *unused_second) {
  UnusedValue *length_squared;
  int length;

  length_squared = (UnusedValue *)(vector->z * vector->z + (vector->y * vector->y + vector->x * vector->x));
  length = SquareRoot((int)length_squared, length_squared, unused_first, unused_second);
  vector->x /= length;
  vector->y /= length;
  vector->z /= length;
}

long long Vector_Normalize(Lighting *vector, int remainder) {
  int scaled_x;
  int scaled_y;
  int scaled_z;
  int length;
  long long new_z;
  long long no_result;

  scaled_x = vector->unknown_0 >> 6;
  scaled_y = vector->unknown_4 >> 6;
  scaled_z = vector->new_z >> 6;
  length = Fixed_Sqrt(((scaled_x * scaled_x >> 10) + (scaled_y * scaled_y >> 10) + (scaled_z * scaled_z >> 10)) * 64);
  if (length != 0) {
    vector->unknown_0 = (long long)vector->unknown_0 * 65536LL / (long long)length;
    vector->unknown_4 = (long long)vector->unknown_4 * 65536LL / (long long)length;
    new_z = (long long)vector->new_z * 65536LL / (long long)length;
    vector->new_z = new_z;
    return new_z;
  }
  return no_result;
}

void Vector_Transform(Vector *vector, Matrix4 *matrix) {
  int x_of_x;
  int x;
  int x_of_y;
  int y;
  int x_of_z;
  int z;
  XOfW *x_of_w;
  int y_of_x;
  int y_of_y;
  int y_of_z;
  YOfW *y_of_w;
  int z_of_x;
  int z_of_y;
  int z_of_z;
  ZOfW *z_of_w;

  x_of_x = matrix->x_of_x;
  x = (int)vector->x >> 6;
  x_of_y = matrix->x_of_y;
  y = (int)vector->y >> 6;
  x_of_z = matrix->x_of_z;
  z = vector->z >> 6;
  x_of_w = matrix->xof_w;
  y_of_x = matrix->y_of_x;
  y_of_y = matrix->y_of_y;
  y_of_z = matrix->y_of_z;
  y_of_w = matrix->yof_w;
  z_of_x = matrix->z_of_x;
  z_of_y = matrix->z_of_y;
  z_of_z = matrix->z_of_z;
  z_of_w = matrix->zof_w;
  vector->w = (int)&matrix->unknown_3c[(x * (matrix->unknown_c >> 6) >> 10) + (y * (matrix->unknown_1c >> 6) >> 10) +
                                       (z * (matrix->unknown_2c >> 6) >> 10)];
  vector->y = (AnyData *)&y_of_w[(x * (y_of_x >> 6) >> 10) + (y * (y_of_y >> 6) >> 10) + (z * (y_of_z >> 6) >> 10)];
  vector->z = (int)&z_of_w[(x * (z_of_x >> 6) >> 10) + (y * (z_of_y >> 6) >> 10) + (z * (z_of_z >> 6) >> 10)];
  vector->x = (AnyData *)&x_of_w[(x * (x_of_x >> 6) >> 10) + (y * (x_of_y >> 6) >> 10) + (z * (x_of_z >> 6) >> 10)];
}

CameraNode *Math_ArcCosSigned(int unused, Value *value) {
  char *magnitude;

  magnitude = value->magnitude;
  if ((int)value->angle_x >= 0) {
    return ArcCos((int)magnitude);
  }
  return (CameraNode *)(0xb40000 - (int)ArcCos((int)magnitude) + 0xb40000);
}

CameraNode *Math_ArcSineDegrees(int value) {
  int cubed;
  int fifth_power;
  int seventh_power;

  if (value < 0x10000) {
    cubed = Fixed_Power(value, 3);
    fifth_power = Fixed_Power(value, 5);
    seventh_power = Fixed_Power(value, 7);
    return (CameraNode *)(180 *
                          (cubed / 6 + value + fifth_power * 3 / 40 + (seventh_power * 16 - seventh_power) / 336) * 16 /
                          50);
  }
  if (value == 0x10000) {
    return (CameraNode *)0x5a0000;
  }
  return NULL;
}

// Angle from a slope, worked out as a series.
int Math_ArcTangentDegrees(int value) {
  int magnitude;
  int cubed;
  int sum;
  int seventh_power;
  int large_base;
  int third_divisor;
  int third_term;
  int fifth_divisor;
  int fifth_term;
  int seventh_check;
  int seventh_again;
  int seventh_last;
  int seventh_divisor;
  int seventh_term;
  int negative_third_divisor;
  int negative_third_term;
  int negative_fifth_divisor;
  int negative_fifth_term;
  int negative_seventh_check;
  int negative_seventh_again;
  int negative_seventh_last;
  int negative_seventh_divisor;
  int negative_seventh_term;
  int ninth_divisor;
  int divisor;
  int quotient;
  int radians;

  if (value >= 0) {
    magnitude = value;
  } else {
    magnitude = -value;
  }
  if (magnitude < 0x10000) {
    cubed = Fixed_Power(value, 3);
    sum = value - cubed / 3 + Fixed_Power(value, 5) / 5;
    seventh_power = Fixed_Power(value, 7);
    divisor = 7;
    quotient = seventh_power / divisor;
  subtract_last:;
    radians = sum - quotient;
  } else {
    if (value >= 0x10000) {
      large_base = 78 - 0x100000 / (value >> 12) + 0x19200;
      if (Fixed_Power(value, 3) * 3 == 0) {
        third_term = 0x10000;
      } else {
        if (Fixed_Power(value, 3) * 3 < 4096) {
          third_divisor = 4096;
        } else {
          third_divisor = Fixed_Power(value, 3) * 3;
        }
        third_term = 0x100000 / (third_divisor >> 12);
      }
      if (Fixed_Power(value, 5) * 5 == 0) {
        fifth_term = 0x10000;
      } else {
        if (Fixed_Power(value, 5) * 5 < 4096) {
          fifth_divisor = 4096;
        } else {
          fifth_divisor = Fixed_Power(value, 5) * 5;
        }
        fifth_term = 0x100000 / (fifth_divisor >> 12);
      }
      seventh_check = Fixed_Power(value, 7);
      if (seventh_check * 8 == seventh_check) {
        seventh_term = 0x10000;
      } else {
        seventh_again = Fixed_Power(value, 7);
        if (seventh_again * 8 - seventh_again < 4096) {
          seventh_divisor = 4096;
        } else {
          seventh_last = Fixed_Power(value, 7);
          seventh_divisor = seventh_last * 8 - seventh_last;
        }
        seventh_term = 0x100000 / (seventh_divisor >> 12);
      }
      sum = large_base + third_term - fifth_term + seventh_term;
      if (Fixed_Power(value, 9) * 9 == 0) {
      no_ninth:;
        quotient = 0x10000;
      } else {
        if (Fixed_Power(value, 9) * 9 < 4096) {
        clamp_ninth:;
          ninth_divisor = 4096;
        } else {
        scale_ninth:;
          ninth_divisor = Fixed_Power(value, 9) * 9;
        }
        divisor = ninth_divisor >> 12;
        seventh_power = 0x100000;
        quotient = seventh_power / divisor;
      }
      goto subtract_last;
    }
    radians = 0;
    if (value <= -65536) {
      if (Fixed_Power(value, 3) * 3 == 0) {
        negative_third_term = 0x10000;
      } else {
        if (Fixed_Power(value, 3) * 3 < 4096) {
          negative_third_divisor = 4096;
        } else {
          negative_third_divisor = Fixed_Power(value, 3) * 3;
        }
        negative_third_term = 0x100000 / (negative_third_divisor >> 12);
      }
      if (Fixed_Power(value, 5) * 5 == 0) {
        negative_fifth_term = 0x10000;
      } else {
        if (Fixed_Power(value, 5) * 5 < 4096) {
          negative_fifth_divisor = 4096;
        } else {
          negative_fifth_divisor = Fixed_Power(value, 5) * 5;
        }
        negative_fifth_term = 0x100000 / (negative_fifth_divisor >> 12);
      }
      negative_seventh_check = Fixed_Power(value, 7);
      if (negative_seventh_check * 8 == negative_seventh_check) {
        negative_seventh_term = 0x10000;
      } else {
        negative_seventh_again = Fixed_Power(value, 7);
        if (negative_seventh_again * 8 - negative_seventh_again < 4096) {
          negative_seventh_divisor = 4096;
        } else {
          negative_seventh_last = Fixed_Power(value, 7);
          negative_seventh_divisor = negative_seventh_last * 8 - negative_seventh_last;
        }
        negative_seventh_term = 0x100000 / (negative_seventh_divisor >> 12);
      }
      sum = negative_third_term - 0x11924e - negative_fifth_term + negative_seventh_term;
      if (Fixed_Power(value, 9) * 9 != 0) {
        if (Fixed_Power(value, 9) * 9 < 4096) {
          goto clamp_ninth;
        }
        goto scale_ninth;
      }
      goto no_ninth;
    }
  }
  return (0x2d000 * (radians >> 6) >> 10) * 1024 / 50;
}

// Compass angle in degrees from one point to another.
int Math_HeadingBetweenPoints(int to_x, int to_z, int from_x, int from_z) {
  int delta_x;
  int small_x;
  int small_z;
  int distance_squared;
  int bits;
  int bits_2;
  unsigned int bits_3;
  int root;
  int correction;
  int distance;
  int whole_distance;
  int sine;
  int angle;

  delta_x = to_x - from_x;
  small_x = delta_x >> 6;
  small_z = (to_z - from_z) >> 6;
  distance_squared = ((small_x * small_x >> 10) + (small_z * small_z >> 10)) * 64;
  if (distance_squared >> 16 != 0) {
    bits = 24;
  } else {
    bits = 8;
  }
  if (distance_squared >> bits != 0) {
    bits_2 = bits + 4;
  } else {
    bits_2 = bits - 4;
  }
  if (distance_squared >> bits_2 != 0) {
    bits_3 = bits_2 + 2;
  } else {
    bits_3 = bits_2 - 2;
  }
  if (distance_squared >> bits_3 != 0) {
    bits_3 += 2;
  }
  root = 1 << ((int)(bits_3 + (bits_3 >> 31)) >> 1);
  for (;;) {
    correction = (distance_squared - root * root) / (root * 2);
    if (correction == 0) {
      break;
    }
    root += correction;
  }
  distance = (root - 1) << 8;
  if (distance < 3000) {
    return 0;
  }
  if (distance < 4096) {
    distance = 4096;
  }
  whole_distance = distance >> 12;
  sine = delta_x * 16 / whole_distance;
  CheckDivisor(whole_distance);
  if (sine < 0) {
    sine = -sine;
  }
  if (sine > 65535) {
    sine = 65530;
  }
  angle = (int)Math_ArcSineDegrees(sine) >> 16;
  if (from_x >= to_x) {
    if (from_z < to_z) {
      return 90 - angle + 90;
    }
    return angle;
  }
  if (from_z < to_z) {
    return angle + 180;
  }
  return 90 - angle + 270;
}

int Math_IsInRange(int low, int high, Entity *value, char *unused_value) {
  if ((int)value >= low && (int)value < high) {
    return 1;
  }
  return 0;
}

int Vec4_Dot(LeftSpanEdge *left, FirstPoint *right) {
  return (((left->left_x >> 6) * (right->first_x >> 6) >> 10) +
          ((left->left_step >> 6) * (right->unknown_4 >> 6) >> 10) +
          ((left->unknown_8 >> 6) * (right->unknown_8 >> 6) >> 10)) *
         64;
}

void Vec4_Normalize(Vector *vector) {
  int x;
  int y;
  int x_part;
  int y_part;
  int z;
  int z_part;
  int length_squared;
  int first_shift;
  int second_shift;
  unsigned int third_shift;
  int root;
  int correction;
  int length;

  x = (int)vector->x;
  y = (int)vector->y;
  x_part = x >> 6;
  y_part = y >> 6;
  z = vector->z;
  z_part = z >> 6;
  length_squared = ((x_part * x_part >> 10) + (y_part * y_part >> 10) + (z_part * z_part >> 10)) * 64;
  if (length_squared >> 16 != 0) {
    first_shift = 24;
  } else {
    first_shift = 8;
  }
  if (length_squared >> first_shift != 0) {
    second_shift = first_shift + 4;
  } else {
    second_shift = first_shift - 4;
  }
  if (length_squared >> second_shift != 0) {
    third_shift = second_shift + 2;
  } else {
    third_shift = second_shift - 2;
  }
  if (length_squared >> third_shift != 0) {
    third_shift += 2;
  }
  root = 1 << ((int)(third_shift + (third_shift >> 31)) >> 1);
  for (;;) {
    correction = (length_squared - root * root) / (root * 2);
    if (correction == 0) {
      break;
    }
    root += correction;
  }
  length = root - 1;
  if (length != 0) {
    vector->x = (AnyData *)(x * 256 / length);
    vector->y = (AnyData *)(y * 256 / length);
    vector->z = z * 256 / length;
    vector->w = vector->w * 256 / length;
  }
}

void Vec4_Subtract(FirstPoint *result, PlanePoint *left, PlanePoint *right) {
  int right_y;
  int left_y;
  int left_z;
  int right_z;
  int unset_w;

  right_y = right->right_y;
  left_y = left->right_y;
  left_z = left->left_z;
  right_z = right->left_z;
  result->first_x = left->unknown_0 - right->unknown_0;
  result->unknown_4 = left_y - right_y;
  result->unknown_8 = left_z - right_z;
  result->unset_w = unset_w;
}

int Distance3D(int x, int y, int z, int other_x, int other_y, int other_z) {
  int delta_x;
  int delta_y;
  int delta_z;

  delta_x = (x - other_x) >> 6;
  delta_y = (y - other_y) >> 6;
  delta_z = (z - other_z) >> 6;
  return Fixed_Sqrt(((delta_x * delta_x >> 10) + (delta_y * delta_y >> 10) + (delta_z * delta_z >> 10)) * 64);
}

int GetPitchFromVector(int unused_owner, Vector *vector) { return (int)ArcCos((int)vector->y) - 0x5a0000; }

int GetSignedAngle(Vec3 *from, Vec3 *to) {
  Vec3 second;
  Vec3 first;
  int sign;

  first.x = from->x;
  first.y = from->y;
  first.z = from->z;
  second.x = to->x;
  second.y = to->y;
  second.z = to->z;
  Vec3_Normalize(&first);
  Vec3_Normalize(&second);
  if (((first.z >> 6) * (second.x >> 6) >> 10) * 64 - ((first.x >> 6) * (second.z >> 6) >> 10) * 64 >= 0) {
    sign = 1;
  } else {
    sign = -1;
  }
  return (int)ArcCos((int)Vec3_Dot(&first, &second)) * sign;
}

// Distance between two points on the ground, ignoring height.
int MeasureFlatDistance(Viewer *viewer, Vec3 *from_position, Vec3 *to_position) {
  Vec3 from;
  Vec3 to;
  Delta delta;
  int sum;
  int shift_high;
  int shift_middle;
  unsigned int shift_low;
  int root;
  int step;
  long long z_squared;
  long long x_squared;

  to.x = from_position->x;
  to.y = from_position->y;
  to.z = from_position->z;
  from.x = to_position->x;
  from.y = to_position->y;
  from.z = to_position->z;
  Vec3_Subtract((Vec3 *)&delta, &from, &to);
  x_squared = ((long long)delta.unknown_0 >> 1) * ((long long)delta.unknown_0 >> 1) >> 14;
  z_squared = ((long long)delta.unknown_8 >> 1) * ((long long)delta.unknown_8 >> 1) >> 14;
  sum = (int)z_squared + (int)x_squared;
  if (*(long long *)table_20 < z_squared + x_squared) {
    sum = *(int *)table_20;
  }
  if (sum >> 16 != 0) {
    shift_high = 24;
  } else {
    shift_high = 8;
  }
  if (sum >> shift_high != 0) {
    shift_middle = shift_high + 4;
  } else {
    shift_middle = shift_high - 4;
  }
  if (sum >> shift_middle != 0) {
    shift_low = shift_middle + 2;
  } else {
    shift_low = shift_middle - 2;
  }
  if (sum >> shift_low != 0) {
    shift_low += 2;
  }
  root = 1 << ((int)(shift_low + (shift_low >> 31)) >> 1);
  for (;;) {
    step = (sum - root * root) / (root * 2);
    if (step == 0) {
      break;
    }
    root += step;
  }
  return (root - 1) << 8 >> 16;
}

void Vec2_Create(Point5 *point) {
  if (point == NULL) {
    point = (Point5 *)operator_new(8);
  }
  if (point != NULL) {
    point->unknown_0 = 0;
    point->unknown_4 = 0;
  }
}
