// Fixed-point arithmetic. 0x10000 stands for 1.

#include "bioshock.h"

int Fixed_Power(int value, int exponent) {
  int index;
  int result;

  index = 0;
  result = 0x10000;
  for (; index < exponent; index++) {
    result = ((result >> 6) * (value >> 6) >> 10) * 64;
  }
  return result;
}

long long Fixed_Reciprocal(unsigned int value) {
  int one_bit;
  int top_bit;
  int estimate;
  int estimate_sign;
  long long first_product;
  unsigned int first_error;
  long long first_correction;
  long long second_estimate;
  long long second_product;
  unsigned int second_error;
  long long second_correction;
  long long third_estimate;
  long long third_product;
  unsigned int third_error;
  long long third_correction;
  long long fourth_estimate;
  long long fourth_product;
  unsigned int fourth_error;
  long long fourth_correction;

  one_bit = 31;
  do {
    if (((1 << one_bit) & 0x1000000) != 0) {
      break;
    }
    one_bit--;
  } while (one_bit >= 0);
  top_bit = 31;
  do {
    if ((value & (1 << top_bit)) != 0) {
    refine:;
      estimate = 0x1000000 >> top_bit;
      estimate_sign = estimate >> 31;
      first_product = (unsigned long long)value * (unsigned long long)(unsigned int)estimate;
      first_error = 0x2000000 - (int)first_product;
      first_correction = (unsigned long long)first_error * (unsigned long long)(unsigned int)estimate;
      second_estimate = (unsigned long long)((long long)(first_error * estimate_sign +
                                                         (-(estimate_sign * value + (int)(first_product >> 32) +
                                                            (0x2000000 < (unsigned int)first_product)) *
                                                              estimate +
                                                          (int)(first_correction >> 32)) +
                                                         ((unsigned int)first_correction >= 0xff000000))
                                                 << 32 |
                                             (unsigned int)((int)first_correction + 0x1000000)) >>
                        24;
      second_product = (unsigned long long)value * (unsigned long long)(unsigned int)second_estimate;
      second_error = 0x2000000 - (int)second_product;
      second_correction = (unsigned long long)second_error * (unsigned long long)(unsigned int)second_estimate;
      third_estimate =
          (unsigned long long)((long long)(second_error * (int)(second_estimate >> 32) +
                                           (-((int)(second_estimate >> 32) * value + (int)(second_product >> 32) +
                                              (0x2000000 < (unsigned int)second_product)) *
                                                (int)second_estimate +
                                            (int)(second_correction >> 32)) +
                                           ((unsigned int)second_correction >= 0xff000000))
                                   << 32 |
                               (unsigned int)((int)second_correction + 0x1000000)) >>
          24;
      third_product = (unsigned long long)value * (unsigned long long)(unsigned int)third_estimate;
      third_error = 0x2000000 - (int)third_product;
      third_correction = (unsigned long long)third_error * (unsigned long long)(unsigned int)third_estimate;
      fourth_estimate =
          (unsigned long long)((long long)(third_error * (int)(third_estimate >> 32) +
                                           (-((int)(third_estimate >> 32) * value + (int)(third_product >> 32) +
                                              (0x2000000 < (unsigned int)third_product)) *
                                                (int)third_estimate +
                                            (int)(third_correction >> 32)) +
                                           ((unsigned int)third_correction >= 0xff000000))
                                   << 32 |
                               (unsigned int)((int)third_correction + 0x1000000)) >>
          24;
      fourth_product = (unsigned long long)value * (unsigned long long)(unsigned int)fourth_estimate;
      fourth_error = 0x2000000 - (int)fourth_product;
      fourth_correction = (unsigned long long)fourth_error * (unsigned long long)(unsigned int)fourth_estimate;
      return (unsigned long long)((long long)(fourth_error * (int)(fourth_estimate >> 32) +
                                              (-((int)(fourth_estimate >> 32) * value + (int)(fourth_product >> 32) +
                                                 (0x2000000 < (unsigned int)fourth_product)) *
                                                   (int)fourth_estimate +
                                               (int)(fourth_correction >> 32)) +
                                              ((unsigned int)fourth_correction >= 0xff000000))
                                      << 32 |
                                  (unsigned int)((int)fourth_correction + 0x1000000)) >>
             24;
    }
    top_bit--;
  } while (top_bit >= 0);
  top_bit = 0;
  goto refine;
}

int Fixed_Sqrt(int value) {
  int high_shift;
  int middle_shift;
  unsigned int bit_position;
  int root;
  int correction;

  if (value >> 16 != 0) {
    high_shift = 24;
  } else {
    high_shift = 8;
  }
  if (value >> high_shift != 0) {
    middle_shift = high_shift + 4;
  } else {
    middle_shift = high_shift - 4;
  }
  if (value >> middle_shift != 0) {
    bit_position = middle_shift + 2;
  } else {
    bit_position = middle_shift - 2;
  }
  if (value >> bit_position != 0) {
    bit_position += 2;
  }
  root = 1 << ((int)(bit_position + (bit_position >> 31)) >> 1);
  for (;;) {
    correction = (value - root * root) / (root * 2);
    if (correction == 0) {
      break;
    }
    root += correction;
  }
  return (root - 1) << 8;
}

int Fixed_Square(int value) {
  int whole;

  whole = value;
  if (value >= 0x1e0000) {
    whole = value >> 16;
    return whole * whole * 0x10000;
  }
  return FIXED_MUL(whole, whole);
}

int AbsInt(int value) {
  if (value < 0) {
    return -value;
  }
  return value;
}

CameraNode *ArcCos(int cosine) {
  if (cosine < -65536) {
    cosine = -65536;
  }
  if (cosine > 0x10000) {
    cosine = 0x10000;
  }
  return (CameraNode *)*(int *)((int)arccos_table + ((cosine * 512 + 0x2000000) >> 16) * 4);
}

int CountLeadingZeros(int value) {
  int bit;
  int count;

  bit = 31;
  count = 0;
  do {
    if ((value & (1 << bit)) != 0) {
      return count;
    }
    count++;
    bit--;
  } while (bit >= 0);
  return count;
}

unsigned int *FixedCos(CameraNode *angle) { return (unsigned int *)FixedSin((CameraNode *)(0x5a0000 - (int)angle)); }

char *FixedSin(CameraNode *angle) {
  int step;
  int table_index;
  char *magnitude;

  step = (int)angle / 360 >> 4;
  table_index = step - ((int)(step + ((unsigned int)(step >> 31) >> 20)) >> 12) * 4096;
  if (table_index < 0) {
    table_index += 4096;
  }
  if ((unsigned int)table_index < 1024) {
    return (char *)*(int *)((int)sine_table + table_index * 4);
  }
  if ((unsigned int)(table_index - 1024) < 1024) {
    table_index = 2048 - table_index;
    return (char *)*(int *)((int)sine_table + table_index * 4);
  }
  if ((unsigned int)(table_index - 2048) < 1024) {
    magnitude = (char *)*(int *)((int)sine_table + table_index * 4 - 8192);
  } else {
    if ((unsigned int)(table_index - 3072) >= 1024) {
      return (char *)-1;
    }
    magnitude = (char *)*(int *)((int)sine_table + (4096 - table_index) * 4);
  }
  return (char *)-(int)magnitude;
}

int FixedTan(CameraNode *angle) {
  CameraNode *complement;
  int sine;
  int safe_cosine;

  complement = (CameraNode *)(0x5a0000 - (int)angle);
  if (FixedSin(complement) == NULL) {
    return 0x10000;
  }
  sine = (int)FixedSin(angle);
  if ((int)FixedSin(complement) < 4096) {
    safe_cosine = 4096;
  } else {
    safe_cosine = (int)FixedSin(complement);
  }
  return sine * 16 / (safe_cosine >> 12);
}

int SquareRoot(int value, UnusedValue *unused_first, UnusedValue *unused_second, UnusedValue *unused_third) {
  int shift;
  int finer_shift;
  unsigned int top_bit;
  int guess;
  int correction;

  if (value >> 16 != 0) {
    shift = 24;
  } else {
    shift = 8;
  }
  if (value >> shift != 0) {
    finer_shift = shift + 4;
  } else {
    finer_shift = shift - 4;
  }
  if (value >> finer_shift != 0) {
    top_bit = finer_shift + 2;
  } else {
    top_bit = finer_shift - 2;
  }
  if (value >> top_bit != 0) {
    top_bit += 2;
  }
  guess = 1 << ((int)(top_bit + (top_bit >> 31)) >> 1);
  for (;;) {
    correction = (value - guess * guess) / (guess * 2);
    if (correction == 0) {
      break;
    }
    guess += correction;
  }
  return guess - 1;
}
