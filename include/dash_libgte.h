#ifndef DASH_LIBGTE_H
#define DASH_LIBGTE_H

#include "ultra64.h"

// PSX Structs
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy;
    s32 vz, pad;
} VECTOR;

typedef struct {
    s16 vx, vy;
    s16 vz, pad;
} SVECTOR;

MATRIX* MulMatrix(MATRIX*, MATRIX*, MATRIX*);
MATRIX* MulMatrix2(MATRIX*, MATRIX*);
MATRIX* MulMatrix3(MATRIX*, MATRIX*);
VECTOR* ApplyMatrix(MATRIX*, SVECTOR*, VECTOR*);
VECTOR* ApplyMatrixLV(MATRIX*, VECTOR*, VECTOR*);
SVECTOR* ApplyMatrixSV(MATRIX*, SVECTOR*, SVECTOR*);
MATRIX* RotMatrix(SVECTOR*, MATRIX*);
MATRIX* RotMatrixYXZ(SVECTOR*, MATRIX*);
MATRIX* RotMatrixX(s32, MATRIX*);
MATRIX* RotMatrixY(s32, MATRIX*);
MATRIX* RotMatrixZ(s32, MATRIX*);
MATRIX* ScaleMatrix(MATRIX*, VECTOR*);
MATRIX* TransposeMatrix(MATRIX*, MATRIX*);
void SetRotMatrix(s16[3][3]);
void SetTransMatrix(MATRIX*);
s32 func_80031F0C(SVECTOR*, SVECTOR*, void*, void*);
void func_80032068(SVECTOR*, VECTOR*, void*);
void CrossProductSV(VECTOR*, VECTOR*, VECTOR*);
void CrossProduct(VECTOR*, VECTOR*, VECTOR*);
s32 normalize(VECTOR*, VECTOR*);
s32 normalizeSV(VECTOR*, SVECTOR*);
s32 sqrt(s32);
s32 rcos(s32);
s32 rsin(s32);
s32 func_80032554(s32);

#endif