#ifndef FIXED_MATH_H
#define FIXED_MATH_H

#include "common.h"

#ifndef PC
extern const char sine_table[];
extern const char arccos_table[];
#endif

int Fixed_Power(int, int);
long long Fixed_Reciprocal(unsigned int);
int Fixed_Sqrt(int);
int Fixed_Square(int);
int AbsInt(int);
CameraNode *ArcCos(int);
int CountLeadingZeros(int);
int SquareRoot(int, UnusedValue *, UnusedValue *, UnusedValue *);

#endif
